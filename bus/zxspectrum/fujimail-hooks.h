#ifndef FUJIMAIL_HOOKS_H
#define FUJIMAIL_HOOKS_H

/* What bus/fujimail/fujimail.c needs from the card: a register write and a TX byte are plain
   stores, and a call pages the mailbox in first and restores the window after. */

#include "fujinet-bus-zxspectrum.h"

/* Plain statements: sccz80 dropped fn_commit()'s SEQ store while it was in parentheses. */
#define FN_REG_WRITE(reg, val) FN_REGS[reg] = (val)
#define FN_TX_BYTE(byte)       FN_TXDATA = (byte)
#define FN_CALL_VARS           uint8_t was_in;
#define FN_CALL_BEGIN()        was_in = fn_page_in()
#define FN_CALL_END()          fn_page_out(was_in)

#endif /* FUJIMAIL_HOOKS_H */
