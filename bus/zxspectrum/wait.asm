; wait.asm -- fuji_wait_jiffies(uint16_t jiffies), a jiffy being a 50 Hz frame. With interrupts
; on, each HALT waits for the frame's own interrupt; with them off, a 26 T-state pass counted
; 2688 times makes 69888 T, one 48K frame.

    SECTION code_user
    PUBLIC  _fuji_wait_jiffies

_fuji_wait_jiffies:
    pop     bc                  ; HL = jiffies, from under the return address
    pop     hl
    push    hl
    push    bc
    ld      a,i                 ; P/V: interrupts on
    jp      po,counted
halted:
    ld      a,h
    or      l
    ret     z
    halt
    dec     hl
    jr      halted
counted:
    ld      a,h
    or      l
    ret     z
    dec     hl
    ld      bc,2688
pass:
    dec     bc
    ld      a,b
    or      c
    jr      nz,pass
    jr      counted
