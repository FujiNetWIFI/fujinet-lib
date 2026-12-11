INCLUDE "becker_pmd85.inc"

SECTION code_user

PUBLIC _dwdiscard

; extern void __FASTCALL__  dwdiscard(void);

_dwdiscard:
    ld   a,2        ; 2 = discard tx queue
    out  BECKERCTRL
    ret
