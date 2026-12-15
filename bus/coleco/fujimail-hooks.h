#ifndef FUJIMAIL_HOOKS_H
#define FUJIMAIL_HOOKS_H

/* What bus/fujimail/fujimail.c needs from the cartridge: a register write is a read pair, a TX
   byte is a read at a page chosen by the byte, and the mailbox is always reachable. */

#include "fujinet-bus-coleco.h"

#define FN_REG_WRITE(reg, val) fn_regwr(reg, val)
#define FN_TX_BYTE(byte)       FN_TOUCH(FN_TXPAGE + (byte))
#define FN_CALL_VARS
#define FN_CALL_BEGIN()
#define FN_CALL_END()

#endif /* FUJIMAIL_HOOKS_H */
