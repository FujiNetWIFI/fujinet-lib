#ifndef FUJINET_BUS_ZXSPECTRUM_H
#define FUJINET_BUS_ZXSPECTRUM_H

/* Mirrors the card firmware's headers in fujinet-firmware's pico/zxspectrum/firmware/include/
   (fuji_mailbox.h, zx_card.h). The card pages its window into $0000-$3FFF; a call shows the
   mailbox page at $2000 through window slot 2. */

#include <fujinet-bus.h>

#define FN_PORT_PAGE_B  0x293B          /* window slot 2's page */
#define FN_PORT_CONTROL 0x2A3B          /* write: bit 0 pages the window in; read: status */
#define FN_PAGE_MAILBOX 0x48
#define FN_CTL_PAGED    0x01
#define FN_STS_PAGED    0x01
#define FN_STS_ID       0xA0            /* always set in the status of a card that is there */

/* ---- card -> Spectrum: painted memory ---- */
#define FN_REPLY     ((volatile uint8_t *) 0x2000)
#define FN_REPLY_MAX FUJI_NETWORK_READ_MAX

#define FN_ACKSEQ    (*(volatile uint8_t *) 0x2400)
#define FN_STATUS    (*(volatile uint8_t *) 0x2401)
#define FN_ERRCODE   (*(volatile uint8_t *) 0x2402)
#define FN_REPLYCMD  (*(volatile uint8_t *) 0x2403)
#define FN_RXLEN_LO  (*(volatile uint8_t *) 0x2404)
#define FN_RXLEN_HI  (*(volatile uint8_t *) 0x2405)
#define FN_BOOTSTAT  (*(volatile uint8_t *) 0x2406)
#define FN_BOOTPCT   (*(volatile uint8_t *) 0x2407)
#define FN_BOOTERR   (*(volatile uint8_t *) 0x2408)
#define FN_MAGIC0    (*(volatile uint8_t *) 0x2409)
#define FN_MAGIC1    (*(volatile uint8_t *) 0x240A)
#define FN_PROTOVER  (*(volatile uint8_t *) 0x240B)
#define FN_CMDSEQ    (*(volatile uint8_t *) 0x2423)  /* echoes FNR_CARD_SEQ when done */

#define FN_PROTO_VER   1

/* FN_BOOTSTAT values. */
enum FnBootState
{
  FN_BOOT_IDLE   = 0,
  FN_BOOT_XFER   = 1,
  FN_BOOT_READY  = 2,
  FN_BOOT_FAILED = 0x80
};

/* ---- Spectrum -> card: register writes and the TX stream ---- */
#define FN_REGS      ((volatile uint8_t *) 0x2500)  /* write V to +n: register n = V */
#define FN_TXDATA    (*(volatile uint8_t *) 0x2700) /* a write appends to the TX stream */

enum FnReg
{
  FNR_DEVICE   = 0x00,
  FNR_CMD      = 0x01,
  FNR_NPARAM   = 0x02,
  FNR_DATA_RST = 0x05,
  FNR_SEQ      = 0x10,
  FNR_CARD_ARG = 0x14,
  FNR_CARD_CMD = 0x1C,
  FNR_CARD_SEQ = 0x1D
};

/* A card command: its argument at FNR_CARD_ARG, the command, then a new sequence number. */
enum FnCardCmd
{
  FN_CARD_RESET = 1
};

/* FN_CARD_RESET's argument. */
enum FnResetTo
{
  FN_RESET_STAGED = 2   /* the cartridge the card fetched */
};

/* TX stream: NPARAM x { size byte (1|2|4), little-endian value }, then the raw payload. */
#define FN_TX_MAX    (FUJI_NETWORK_WRITE_MAX + 3)

enum FnCardError
{
  FN_OK        = 0,
  FN_ENOLINK   = 1,
  FN_ETIMEOUT  = 2,
  FN_EBADFRAME = 3,
  FN_ETOOBIG   = 4,
  FN_EWAIT     = 0xFF
};

/* Length of the reply the last fuji_bus_call() copied. */
extern uint16_t fuji_bus_call_rlen;

/* The window in with the mailbox at $2000; the result says whether it was in before. */
extern uint8_t fn_page_in(void);
/* The window back out, unless fn_page_in() found it in. */
extern void fn_page_out(uint8_t was_in);
/* Needs the window in. fuji_bus_call() is the only caller. */
extern uint8_t fn_commit(void);

#endif /* FUJINET_BUS_ZXSPECTRUM_H */
