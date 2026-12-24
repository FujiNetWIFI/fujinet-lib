#include "fujinet-fuji.h"

// Open Watcom can't do far pointers in a function declaration
static char enabled;

bool fuji_get_device_enabled_status(uint8_t device)
{
  return FUJICALL_A1_RV(FUJICMD_DEVICE_ENABLE_STATUS, device, &enabled, 1) && enabled;
}
