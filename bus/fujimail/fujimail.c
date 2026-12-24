/* The mailbox transaction of a FujiNet card or cartridge that speaks fujimail. A platform's
   fujimail-hooks.h supplies its FN_* names and the hooks used below:
     FN_REG_WRITE(reg, val)  write one mailbox register
     FN_TX_BYTE(byte)        append one byte to the TX stream
     FN_CALL_VARS            declare what the next two need (nothing, or a local)
     FN_CALL_BEGIN()         make the mailbox reachable
     FN_CALL_END()           undo FN_CALL_BEGIN() */

#include "fujimail-hooks.h"
#include "fujinet-commands.h"

uint16_t fuji_bus_call_rlen;

/* The sequence comes from the card's ACKSEQ, not a local: a host reset does not reset the card.
   Budget outlasts the card's longest (93 s network with its link wait, 60 s MOUNT/COPY): ~142 T-states per pass. A timer would need interrupts. */
uint8_t fn_commit(void)
{
  uint8_t want = (uint8_t) (FN_ACKSEQ + 1);
  uint16_t outer, inner;


  if (want == 0)
    want = 1;                   /* 0 means "never used" */
  FN_REG_WRITE(FNR_SEQ, want);

  for (outer = 0; outer < 9600u; outer++) {
    for (inner = 0; inner < 250u; inner++) {
      if (FN_ACKSEQ == want)
        return FN_ERRCODE;
    }
  }

  return FN_EWAIT;
}

/* Aux bytes are passed explicitly, not as varargs: sccz80 reads a variadic callee's named parameters from the wrong slots.
   Parameter size is numbytes / numfields (1, 2 or 4). `buf` is the payload for FUJI_FIELD_DATA or the reply target for FUJI_FIELD_REPLY. */
bool fuji_bus_call(uint8_t device, uint8_t fuji_cmd, uint8_t fields,
                   uint8_t aux1, uint8_t aux2, uint8_t aux3, uint8_t aux4,
                   const void *buf, size_t buf_length)
{
  uint8_t aux[4];
  uint8_t numbytes, numfields, size;
  uint8_t idx, field, pos;
  uint16_t rlen;
  uint8_t err;
  FN_CALL_VARS

  fuji_bus_call_rlen = 0;

  aux[0] = aux1;
  aux[1] = aux2;
  aux[2] = aux3;
  aux[3] = aux4;

  numbytes = fuji_field_numbytes(fields);
  numfields = fuji_field_numfields(fields);
  size = numfields ? (uint8_t) (numbytes / numfields) : 0;

  /* Refuse rather than truncate an oversized payload. */
  if ((fields & FUJI_FIELD_DATA)
      && (uint16_t) (numfields + numbytes) + buf_length > FN_TX_MAX) {
    return false;
  }

  FN_CALL_BEGIN();

  FN_REG_WRITE(FNR_DATA_RST, 0);    /* rewind the TX write pointer */
  FN_REG_WRITE(FNR_DEVICE, device);
  FN_REG_WRITE(FNR_CMD, fuji_cmd);
  FN_REG_WRITE(FNR_NPARAM, 0);

  idx = 0;
  for (field = 0; field < numfields; field++) {
    FN_TX_BYTE(size);
    for (pos = 0; pos < size; pos++)
      FN_TX_BYTE(aux[idx++]);
  }
  if (numfields)
    FN_REG_WRITE(FNR_NPARAM, numfields);

  if (fields & FUJI_FIELD_DATA) {
    const uint8_t *data = (const uint8_t *) buf;
    size_t left = buf_length;

    while (left--)
      FN_TX_BYTE(*data++);
  }

  err = fn_commit();
  if (err != FN_OK) {
    FN_CALL_END();
    return false;
  }

  if (FN_REPLYCMD != FUJICMD_ACK) {
    FN_CALL_END();
    return false;
  }

  rlen = (uint16_t) FN_RXLEN_LO | ((uint16_t) FN_RXLEN_HI << 8);
  if (rlen > FN_REPLY_MAX)
    rlen = FN_REPLY_MAX;

  if (fields & FUJI_FIELD_REPLY) {
    uint8_t *reply = (uint8_t *) buf;
    /* A local pointer, not FN_REPLY[i]: sccz80 reads the macro form back as zero. */
    volatile uint8_t *src = FN_REPLY;
    uint16_t left;

    if (rlen > buf_length)
      rlen = buf_length;
    for (left = rlen; left; left--)
      *reply++ = *src++;
  }

  fuji_bus_call_rlen = rlen;

  FN_CALL_END();
  return true;
}
