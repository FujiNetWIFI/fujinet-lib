#include "fujinet-fuji.h"
#include "fujinet-bus-zxspectrum.h"

#include <arch/z80.h>
#include <string.h>

uint8_t fuji_user_rom_status(FujiUserRomProgress *progress)
{
  uint8_t was_in, state, result;

  memset(progress, 0, sizeof(*progress));
  if ((z80_inp(FN_PORT_CONTROL) & FN_STS_ID) != FN_STS_ID)
    return FUJI_USER_ROM_NO_CART;

  was_in = fn_page_in();
  result = FUJI_USER_ROM_NO_CART;
  if (FN_MAGIC0 == 'F' && FN_MAGIC1 == 'N' && FN_PROTOVER == FN_PROTO_VER) {
    state = FN_BOOTSTAT;
    progress->percent = FN_BOOTPCT;
    result = FUJI_USER_ROM_LOADING;
    if (state == FN_BOOT_READY) {
      result = FUJI_USER_ROM_READY;
    } else if (state == FN_BOOT_FAILED) {
      progress->error = FN_BOOTERR;
      result = FUJI_USER_ROM_FAILED;
    }
  }
  fn_page_out(was_in);
  return result;
}
