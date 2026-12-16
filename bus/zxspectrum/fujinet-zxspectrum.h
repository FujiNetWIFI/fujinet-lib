#ifndef FUJINET_ZXSPECTRUM_H
#define FUJINET_ZXSPECTRUM_H

/* The FujiNet ZX Spectrum card's own calls, beyond the FujiNet's: what it found, the image
   fuji_mount_disk_image() has it fetch, and the resets that boot it. */

#include <fujinet-int.h>

/* fuji_zx_boot_state() values. */
enum FujiZxBoot
{
  FUJI_ZX_BOOT_IDLE   = 0,
  FUJI_ZX_BOOT_XFER   = 1,
  FUJI_ZX_BOOT_READY  = 2,
  FUJI_ZX_BOOT_FAILED = 0x80
};

/* fuji_zx_model() values: the machine the card found. */
enum FujiZxModel
{
  FUJI_ZX_MODEL_UNKNOWN = 0,
  FUJI_ZX_MODEL_48K     = 1,
  FUJI_ZX_MODEL_128K    = 2,
  FUJI_ZX_MODEL_PLUS3   = 3
};

/* fuji_zx_reset() targets. */
enum FujiZxReset
{
  FUJI_ZX_RESET_BASIC  = 0,
  FUJI_ZX_RESET_CONFIG = 1,
  FUJI_ZX_RESET_BOOT   = 2          /* the cartridge the card fetched */
};

/* True if a FujiNet card with a protocol version we speak is there. */
extern bool fuji_zx_present(void);
extern uint8_t fuji_zx_model(void);

/* fuji_mount_disk_image() on slot 0 has the card fetch the image: poll boot_state until READY or
   FAILED (boot_error says why); boot_percent runs 0-100. A good MOUNT that leaves the state IDLE
   found no ROM format for the file, so there is nothing to boot. */
extern uint8_t fuji_zx_boot_state(void);
extern uint8_t fuji_zx_boot_percent(void);
extern uint8_t fuji_zx_boot_error(void);

/* What the card's commands return: 0 when it took the command, else why not. */
enum FujiZxError
{
  FUJI_ZX_ERR_NONE        = 0,
  FUJI_ZX_ERR_BAD_COMMAND = 1,
  FUJI_ZX_ERR_NO_IMAGE    = 2,      /* nothing fetched */
  FUJI_ZX_ERR_NO_ANSWER   = 0xFF    /* the card never answered (after ~65K polls) */
};

/* Reset the Spectrum to BASIC, CONFIG or the fetched image; returns only if the card refuses
   (a FujiZxError), or never answers. */
extern uint8_t fuji_zx_reset(uint8_t target);

/* The card's settings (FUJI_ZX_SET_* bits), those its DIP switches force off, and a change:
   set's bits are turned on and clear's turned off; returns a FujiZxError. */
enum FujiZxSetting
{
  FUJI_ZX_SET_STATEMENTS = 0x01,  /* % statements in BASIC */
  FUJI_ZX_SET_ZXPRINTER  = 0x02,  /* answer the ZX Printer's port */
  FUJI_ZX_SET_KEMPSTON   = 0x04,  /* the joystick port answers as a Kempston */
  FUJI_ZX_SET_SPECTRANET = 0x08   /* start the SpectraNet firmware, not FujiNet's */
};
extern uint8_t fuji_zx_settings(void);
extern uint8_t fuji_zx_forced_off(void);
extern uint8_t fuji_zx_set_settings(uint8_t set, uint8_t clear);

#endif /* FUJINET_ZXSPECTRUM_H */
