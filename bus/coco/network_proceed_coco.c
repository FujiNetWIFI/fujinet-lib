#include "fujinet-network.h"

#define PIA2_REG0 ((uint8_t *) 0xFF20)
#define PIA2_REG1 (PIA2_REG0 + 1)
#define CART_IO_CONTROL ((uint8_t *) 0xFF41)

/**********************************************************************
 A bit-banger signals proceed on the PIA's CD line. On a Becker port,
 the fujiversal cart latches network news in bit 5 of $FF41; emulators
 and older carts never set it, so it is probed by setting it.

 ----------------------------------------
 Filename                       | 0x11C
 ----------------------------------------
 hdbdw3cc1.rom                  | 93
 hdbdw3cc2.rom                  | BF
 hdbdw3cc3.rom                  | C8
 hdbdw3dgn.rom                  | C9
 hdbdw3bck.rom                  | 47
 hdbdw3bc3.rom                  | 50
 fujidos-bitbanger-coco1.rom    | 0F
 fujidos-bitbanger-coco2.rom    | 0F
 fujidos-bitbanger-coco3.rom    | 40
 fujidos.rom                    | 53
**********************************************************************/

typedef enum {
  COCO_1_BB     = 0x93,
  COCO_2_BB     = 0xBF,
  COCO_3_BB     = 0xC8,
  DRGN_BB       = 0xC9,
  COCO_BECKER   = 0x47,
  COCO_3_BECKER = 0x50,
  FUJIDOS_COCO_12_BB = 0x0F,
  FUJIDOS_COCO_3_BB  = 0x40,
  FUJIDOS_BECKER     = 0x53,
} HDB_TYPE;

enum {
  CART_NOTIFY_CMD = 0x10, /* alone, clears the notify bit */
  CART_NOTIFY_SET = 0x01,
  CART_NOTIFY     = 0x20,
};

typedef enum {
  PROCEED_UNKNOWN,
  PROCEED_NONE,
  PROCEED_PIA,
  PROCEED_CART,
} PROCEED_PATH;

#define HDB_DOS_ADDRESS 0xC000
#define HDB_ID_OFFSET   0x11C
#define HDB_GET_ID() (*((uint8_t *) (HDB_DOS_ADDRESS + HDB_ID_OFFSET)))

static bool _did_cd_init = false;
static uint8_t _path = PROCEED_UNKNOWN;

static void coco_init_cd(void)
{
  uint8_t val;

  val = *PIA2_REG1;
  val &= 0xFC; // Disable FIRQ, flag on falling edge (CD off to on)
  val |= 2; // flag on rising edge (CD on to off)
  *PIA2_REG1 = val;
  (void) *PIA2_REG0; // Clear the CD flag

  _did_cd_init = true;
  return;
}

bool network_has_proceed_coco(void)
{
  HDB_TYPE type;

  if (_path != PROCEED_UNKNOWN)
    return _path != PROCEED_NONE;

  type = HDB_GET_ID();
  _path = PROCEED_NONE;
  if (type == COCO_1_BB || type == COCO_2_BB || type == COCO_3_BB
      || type == FUJIDOS_COCO_12_BB || type == FUJIDOS_COCO_3_BB)
    _path = PROCEED_PIA;
  else if (type == COCO_BECKER || type == COCO_3_BECKER || type == FUJIDOS_BECKER) {
    *CART_IO_CONTROL = CART_NOTIFY_CMD | CART_NOTIFY_SET;
    if (*CART_IO_CONTROL & CART_NOTIFY)
      _path = PROCEED_CART;
    *CART_IO_CONTROL = CART_NOTIFY_CMD;
  }

  return _path != PROCEED_NONE;
}

bool network_proceed_coco(void)
{
  if (_path == PROCEED_UNKNOWN)
    network_has_proceed_coco();

  if (_path == PROCEED_NONE)
    return true;

  if (_path == PROCEED_CART) {
    if (*CART_IO_CONTROL & CART_NOTIFY) {
      *CART_IO_CONTROL = CART_NOTIFY_CMD;
      return true;
    }
    return false;
  }

  if (!_did_cd_init)
    coco_init_cd();

  if ((*PIA2_REG1) & 0x80) {
    while ((*PIA2_REG1) & 0x80)
      (void) *PIA2_REG0; // Clear the CD flag
    return true;
  }

  return false;
}
