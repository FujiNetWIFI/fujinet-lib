#include "fujinet-fuji.h"
#include "fujinet-bus-zxspectrum.h"

/* The card resets into the cartridge it fetched; it answers only if it has none. */
void fuji_enable_user_rom(void)
{
  uint8_t was_in = fn_page_in();
  uint8_t want = (uint8_t) (FN_CMDSEQ + 1);
  uint16_t spin = 0;

  FN_REGS[FNR_CARD_ARG] = FN_RESET_STAGED;
  FN_REGS[FNR_CARD_CMD] = FN_CARD_RESET;
  FN_REGS[FNR_CARD_SEQ] = want;
  while (FN_CMDSEQ != want && --spin)
    ;
  fn_page_out(was_in);
}
