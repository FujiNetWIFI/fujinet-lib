; Finding the FujiNet and its devices. Calls go one way only:
;   sp_get_*_id -> sp_get_id -> sp_init -> sp_scan -> sp_status

        .export         _sp_init, _sp_is_init
        .export         _sp_get_fuji_id, _sp_get_network_id, _sp_get_cpm_id
        .export         _sp_get_clock_id, _sp_get_printer_id, _sp_get_modem_id
        .export         _sp_fuji_id, _sp_network, _sp_cpm_id
        .export         _sp_clock_id, _sp_printer_id, _sp_modem_id

        .import         _sp_dispatch_address, _sp_payload, _sp_status
        .import         pusha, return0
        .importzp       ptr1

TYPE_FLOPPY     = $01
TYPE_FUJI       = $10
TYPE_NETWORK    = $11
TYPE_CPM        = $12
TYPE_CLOCK      = $13
TYPE_PRINTER    = $14
TYPE_MODEM      = $15

DIB_DISK_DIGIT  = _sp_payload+18        ; the digit in "DISK_0"
DIB_TYPE        = _sp_payload+21
DIB_SUBTYPE     = _sp_payload+22

_sp_get_network_id:
        lda     #TYPE_NETWORK
        bne     sp_get_id
_sp_get_cpm_id:
        lda     #TYPE_CPM
        bne     sp_get_id
_sp_get_clock_id:
        lda     #TYPE_CLOCK
        bne     sp_get_id
_sp_get_printer_id:
        lda     #TYPE_PRINTER
        bne     sp_get_id
_sp_get_modem_id:
        lda     #TYPE_MODEM
        ; fall through

; A = device type. Returns its unit in A, 0 if there is none, flags set from A.
sp_get_id:
        pha
        tax
        lda     sp_ids-TYPE_FUJI,x
        bne     done                    ; already known
        lda     _sp_is_init
        bne     scan
        jsr     _sp_init
        beq     done
scan:   pla
        pha
        jsr     sp_scan
done:   tay
        pla
        tax
        tya
        sta     sp_ids-TYPE_FUJI,x
        ldx     #$00
        cmp     #$00
        rts

_sp_get_fuji_id:
        lda     #TYPE_FUJI
        jsr     sp_get_id
        bne     :+
        lda     _sp_is_init
        beq     :+
        lda     #TYPE_FLOPPY            ; old firmware: DISK_0 is the fuji device
        jsr     sp_scan
        sta     _sp_fuji_id
        cmp     #$00
:       rts

; Find the slot whose SmartPort has a network device. Returns its unit, or 0.
_sp_init:
        lda     #$00
        sta     _sp_network
        sta     _sp_is_init
        ldx     #$c7
slot:   stx     ptr1+1
        lda     #$00
        sta     ptr1
        ldy     #$07
:       lda     (ptr1),y                ; Cn07, Cn05, Cn03, Cn01
        cmp     signature,y
        bne     next
        dey
        dey
        bpl     :-

        dec     ptr1                    ; CnFF: ProDOS entry, SmartPort is 3 past it
        ldy     #$00
        lda     (ptr1),y
        clc
        adc     #$03
        sta     _sp_dispatch_address
        stx     _sp_dispatch_address+1

        lda     #TYPE_NETWORK
        jsr     sp_scan
        bne     found
        ldx     _sp_dispatch_address+1
next:   dex
        cpx     #$c0
        bne     slot
        jmp     return0

found:  sta     _sp_network
        inc     _sp_is_init
        rts

; A = device type. Returns the first matching unit on the current SmartPort in
; A, or 0, with X = 0 and flags set from A.
sp_scan:
        sta     type
        lda     #$00
        jsr     pusha
        jsr     _sp_status              ; status(0, 0): device count
        bne     none
        lda     _sp_payload
        beq     none
        bmi     none
        sta     count
        lda     #$01
        sta     unit
check:  jsr     pusha
        lda     #$03
        jsr     _sp_status              ; status(unit, 3): DIB
        bne     skip
        lda     DIB_TYPE
        cmp     type
        bne     skip
        cmp     #TYPE_FLOPPY
        bne     match
        lda     DIB_DISK_DIGIT              ; only the floppy that is DISK_0 will do
        cmp     #$30
        bne     skip
        lda     DIB_SUBTYPE
        cmp     #$40
        bne     skip
match:  ldx     #$00
        lda     unit
        rts
skip:   inc     unit
        lda     unit
        cmp     count
        bcc     check
        beq     check
none:   jmp     return0

.rodata
signature:      .byte $ff, $20, $ff, $00, $ff, $03, $ff, $00    ; odd offsets only

.data
_sp_is_init:    .byte 0
sp_ids:                                 ; indexed by type, from TYPE_FUJI
_sp_fuji_id:    .byte 0
_sp_network:    .byte 0
_sp_cpm_id:     .byte 0
_sp_clock_id:   .byte 0
_sp_printer_id: .byte 0
_sp_modem_id:   .byte 0

.bss
type:           .res 1
count:          .res 1
unit:           .res 1
