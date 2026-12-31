        .export         _sp_write

        .import         _sp_cmdlist
        .import         sp_dispatch

        .import         sp_rw_common

        .include        "sp.inc"


; int8_t sp_write(uint8_t dest, uint16_t len) {
;         uintptr_t payload_address;

;         sp_cmdlist[4] = len & 0xFF;
;         sp_cmdlist[5] = (len >> 8) & 0xFF;

;         sp_cmdlist[0] = SP_WRITE_PARAM_COUNT;
;         sp_cmdlist[1] = dest;

;         payload_address = (uintptr_t)(&sp_payload[0]);
;         sp_cmdlist[2] = payload_address & 0xFF;
;         sp_cmdlist[3] = (payload_address >> 8) & 0xFF;

;         sp_dispatch(SP_CMD_WRITE);
;         return sp_error;
; }

.proc _sp_write
        jsr     sp_rw_common                    ; sp_cmdlist[1..5]

        lda     #SP_WRITE_PARAM_COUNT
        sta     _sp_cmdlist                     ; sp_cmdlist[0] = SP_WRITE_PARAM_COUNT

        ldx     #SP_CMD_WRITE
        jmp     sp_dispatch                    ; return sp_dispatch(SP_CMD_WRITE);
.endproc