#include "fujinet-bus-zxspectrum.h"

#include <arch/z80.h>

uint8_t fn_page_in(void)
{
  uint8_t was_in = (uint8_t) (z80_inp(FN_PORT_CONTROL) & FN_STS_PAGED);

  z80_outp(FN_PORT_PAGE_B, FN_PAGE_MAILBOX);
  z80_outp(FN_PORT_CONTROL, FN_CTL_PAGED);
  return was_in;
}

void fn_page_out(uint8_t was_in)
{
  if (!was_in)
    z80_outp(FN_PORT_CONTROL, 0);
}
