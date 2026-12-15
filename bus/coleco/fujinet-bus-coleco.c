#include "fujinet-bus-coleco.h"

volatile uint8_t fn_sink;

/* Two reads: arm the register, then deliver the value. The cart disarms after one use, so a vblank NMI between them is harmless. */
void fn_regwr(uint8_t reg, uint8_t val)
{
  FN_TOUCH(FN_REGSEL + reg);
  FN_TOUCH(FN_REGDAT + val);
}
