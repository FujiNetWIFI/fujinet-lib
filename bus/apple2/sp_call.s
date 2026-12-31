; The four SmartPort calls, which differ only in command and parameter count.

        .export         _sp_status, _sp_control, _sp_read, _sp_write
        .export         _sp_dispatch_address
        .export         _sp_cmdlist, _sp_payload, _sp_count, _sp_error

        .import         popa
        .include        "sp.inc"

; int8_t sp_write(uint8_t dest, uint16_t len)
_sp_write:
        ldy     #SP_CMD_WRITE
        bne     rw
; int8_t sp_read(uint8_t dest, uint16_t len)
_sp_read:
        ldy     #SP_CMD_READ
rw:     stx     _sp_cmdlist+5           ; length high
        ldx     #SP_READ_PARAM_COUNT
        bne     call
; int8_t sp_control(uint8_t dest, uint8_t ctrlcode)
_sp_control:
        ldy     #SP_CMD_CONTROL
        bne     sc
; int8_t sp_status(uint8_t dest, uint8_t statcode)
_sp_status:
        ldy     #SP_CMD_STATUS
sc:     ldx     #SP_STATUS_PARAM_COUNT

call:   sty     command
        stx     _sp_cmdlist
        sta     _sp_cmdlist+4           ; code, or length low
        jsr     popa
        sta     _sp_cmdlist+1           ; unit
        jsr     $ffff                   ; returns past the three bytes below
_sp_dispatch_address = *-2              ; set by sp_init
command:        .byte 0
                .addr _sp_cmdlist
        stx     _sp_count
        sty     _sp_count+1
        ldx     #$00
        sta     _sp_error
        cmp     #$00
        rts

.data
_sp_cmdlist:    .byte 0, 0
                .addr _sp_payload
                .res 6

.bss
_sp_error:      .res 1
_sp_count:      .res 2
_sp_payload:    .res SP_PAYLOAD_SIZE
