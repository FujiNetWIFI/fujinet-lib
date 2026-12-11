/**
 * @brief   Bus ready?
 * @author  Thomas Cherryhomes
 * @email   thom dot cherryhomes at gmail dot com
 * @license gpl v. 3, see LICENSE for details.
 * @verbose Block until device ready.
 */

#include "fujinet-fuji-pmd85.h"
#include "dw.h"
#include <fujinet-commands.h>

static const uint8_t ready_cmd[] = { OP_FUJI, FUJICMD_DEVICE_READY };

void bus_ready(void)
{
    uint8_t r;

    do
    {
        dwdiscard();
        dwwrite((uint8_t *)ready_cmd,sizeof(ready_cmd));
    } while (!dwread(&r,sizeof(r)));
}
