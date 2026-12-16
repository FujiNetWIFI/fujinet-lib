#include "fujinet-bus-zxspectrum.h"
#include "fujinet-zxspectrum.h"

#include <arch/z80.h>

/* Card command numbers. */
enum ZxCardCmd
{
  ZX_CMD_RESET    = 1,
  ZX_CMD_SETTINGS = 2
};

/* A painted byte of the mailbox, read with the window in. */
static uint8_t peek_mailbox(volatile uint8_t *addr)
{
  uint8_t was_in = fn_page_in();
  uint8_t value = *addr;

  fn_page_out(was_in);
  return value;
}

bool fuji_zx_present(void)
{
  uint8_t was_in, ok;

  if ((z80_inp(FN_PORT_CONTROL) & FN_STS_ID) != FN_STS_ID)
    return false;
  was_in = fn_page_in();
  ok = FN_MAGIC0 == 'F' && FN_MAGIC1 == 'N' && FN_PROTOVER == FN_PROTO_VER;
  fn_page_out(was_in);
  return ok;
}

uint8_t fuji_zx_model(void)
{
  return peek_mailbox(&FN_MODEL);
}

uint8_t fuji_zx_boot_state(void)
{
  return peek_mailbox(&FN_BOOTSTAT);
}

uint8_t fuji_zx_boot_percent(void)
{
  return peek_mailbox(&FN_BOOTPCT);
}

uint8_t fuji_zx_boot_error(void)
{
  return peek_mailbox(&FN_BOOTERR);
}

/* A card command: the card answers by echoing its sequence. */
static uint8_t card_command(uint8_t cmd, uint8_t arg0, uint8_t arg1)
{
  uint8_t was_in = fn_page_in();
  uint8_t want = (uint8_t) (FN_CMDSEQ + 1);
  uint16_t spin;
  uint8_t err = FN_EWAIT;

  FN_REGS[FNR_CARD_ARG] = arg0;
  FN_REGS[FNR_CARD_ARG + 1] = arg1;
  FN_REGS[FNR_CARD_CMD] = cmd;
  FN_REGS[FNR_CARD_SEQ] = want;
  for (spin = 0; spin != 0xFFFF; spin++) {
    if (FN_CMDSEQ == want) {
      err = FN_CMDERR;
      break;
    }
  }
  fn_page_out(was_in);
  return err;
}

uint8_t fuji_zx_reset(uint8_t target)
{
  return card_command(ZX_CMD_RESET, target, 0);
}

uint8_t fuji_zx_settings(void)
{
  return peek_mailbox(&FN_SETTINGS);
}

uint8_t fuji_zx_forced_off(void)
{
  return peek_mailbox(&FN_FORCED);
}

uint8_t fuji_zx_set_settings(uint8_t set, uint8_t clear)
{
  return card_command(ZX_CMD_SETTINGS, set, clear);
}
