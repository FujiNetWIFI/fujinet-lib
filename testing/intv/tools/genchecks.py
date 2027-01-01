#!/usr/bin/env python3
"""Expand CHECK/SECTION lines in tests/*.t.bas into IntyBASIC.

  CHECK "name" @cline, condition   one check; name is <= 15 chars, cline is
                                   the line of the TEST() in the C source
  SECTION "text"                   section banner on the bottom row
  RANGE "name" @cline, expr, lo, hi   check lo <= expr <= hi
  CHECKI "Net %d ok" N @cline, idx, cond   N checks named "Net 1 ok".."Net N ok";
                                   idx (1..N) picks the name at run time
  CHECKL "A ok|B ok" @cline, idx, cond   the same for a list of names
  SKIPCHK "name" @cline            log a SKIP (the mailbox cannot do this check)
  STR name "text"                  ROM string str_<name>(0) + CONST SL_<name>;
                                   \\r \\n \\xHH escapes allowed

Writes <dir>/<name>.bas for each source and <dir>/names.bas, the packed
table of check names (two characters per word, 8 words per name).
"""
import re
import sys
from pathlib import Path

CHECK = re.compile(r'^(\s*)CHECK\s+"([^"]{1,15})"\s+@(\d+)\s*,\s*(.+?)\s*$')
CHECKL = re.compile(r'^(\s*)CHECKL\s+"([^"]+\|[^"]+)"\s+@(\d+)\s*,\s*([^,]+?)\s*,\s*(.+?)\s*$')
CHECKI = re.compile(r'^(\s*)CHECKI\s+"([^"]*%d[^"]*)"\s+(\d+)\s+@(\d+)\s*,\s*([^,]+?)\s*,\s*(.+?)\s*$')
SKIPCHK = re.compile(r'^(\s*)SKIPCHK\s+"([^"]{1,15})"\s+@(\d+)\s*$')
RANGE = re.compile(r'^(\s*)RANGE\s+"([^"]{1,15})"\s+@(\d+)\s*,\s*(.+)$')
STR = re.compile(r'^(\s*)STR\s+(\w+)\s+"(.*)"\s*$')
SECTION = re.compile(r'^(\s*)SECTION\s+"([^"]{1,20})"\s*$')
NAME_WORDS = 8


def main(out, sources):
    names = []
    out = Path(out)
    out.mkdir(exist_ok=True)
    for src in sources:
        lines = []
        for lineno, line in enumerate(Path(src).read_text().splitlines(), 1):
            found = CHECK.match(line)
            if found:
                ind, name, cline, cond = found.groups()
                if name not in names:
                    names.append(name)
                lines.append(f"{ind}#t_id = {names.index(name)} : #t_cl = {cline}"
                             f" : t_ok = 0 : IF {cond} THEN t_ok = 1")
                lines.append(f"{ind}GOSUB check : IF t_abort THEN RETURN")
                continue
            found = SKIPCHK.match(line)
            if found:
                ind, name, cline = found.groups()
                if name not in names:
                    names.append(name)
                lines.append(f"{ind}#t_id = {names.index(name)} : GOSUB skip_log")
                continue
            found = CHECKL.match(line)
            if found:
                ind, lst, cline, idx, cond = found.groups()
                first = len(names)
                for label in lst.split("|"):
                    if len(label) > 15:
                        sys.exit(f"{src}:{lineno}: name too long: {label}")
                    names.append(label)
                lines.append(f"{ind}#t_id = {first} + ({idx}) - 1 : #t_cl = {cline}"
                             f" : t_ok = 0 : IF {cond} THEN t_ok = 1")
                lines.append(f"{ind}GOSUB check : IF t_abort THEN RETURN")
                continue
            found = CHECKI.match(line)
            if found:
                ind, fmt, count, cline, idx, cond = found.groups()
                first = len(names)
                for num in range(1, int(count) + 1):
                    label = fmt.replace("%d", str(num))
                    if len(label) > 15:
                        sys.exit(f"{src}:{lineno}: name too long: {label}")
                    names.append(label)
                lines.append(f"{ind}#t_id = {first} + ({idx}) - 1 : #t_cl = {cline}"
                             f" : t_ok = 0 : IF {cond} THEN t_ok = 1")
                lines.append(f"{ind}GOSUB check : IF t_abort THEN RETURN")
                continue
            found = RANGE.match(line)
            if found:
                ind, name, cline, rest = found.groups()
                expr, low, high = [part.strip() for part in rest.rsplit(",", 2)]
                if name not in names:
                    names.append(name)
                lines.append(f"{ind}#rv = {expr} : #rlo = {low} : #rhi = {high} : GOSUB in_range")
                lines.append(f"{ind}#t_id = {names.index(name)} : #t_cl = {cline} : t_ok = t_in")
                lines.append(f"{ind}GOSUB check : IF t_abort THEN RETURN")
                continue
            found = STR.match(line)
            if found:
                ind, ident, text = found.groups()
                data = list(re.sub(r"\\(r|n|x[0-9A-Fa-f]{2})", lambda esc: "\r" if esc.group(1) == "r" else "\n" if esc.group(1) == "n" else chr(int(esc.group(1)[1:], 16)), text).encode("latin-1"))
                lines.append(f"    CONST SL_{ident} = {len(data)}")
                lines.append(f"str_{ident}:")
                # A NUL word follows the text, so SL_ + 1 compares include it.
                body = data + [0]
                for pos in range(0, len(body), 12):
                    lines.append("    DATA " + ", ".join(str(byte) for byte in body[pos:pos + 12]))
                continue
            found = SECTION.match(line)
            if found:
                ind, text = found.groups()
                lines.append(f'{ind}PRINT AT 220 COLOR 6, "{text:<20}"')
                continue
            if re.match(r'^\s*(CHECK|CHECKI|CHECKL|SKIPCHK|SECTION|RANGE|STR)\b', line):
                sys.exit(f"{src}:{lineno}: bad CHECK/SECTION line")
            lines.append(line)
        name = Path(src).name.replace(".t.bas", ".bas")
        (out / name).write_text("\n".join(lines) + "\n")
    words = []
    for label in names:
        label = label.ljust(NAME_WORDS * 2)
        words += [ord(label[pos]) | (ord(label[pos + 1]) << 8) for pos in range(0, len(label), 2)]
    body = ["' generated by tools/genchecks.py", "nm_tab:"]
    for pos in range(0, len(words), 8):
        body.append("    DATA " + ", ".join(str(word) for word in words[pos:pos + 8]))
    (out / "names.bas").write_text("\n".join(body) + "\n")
    print(f"{len(names)} names", file=sys.stderr)


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2:])
