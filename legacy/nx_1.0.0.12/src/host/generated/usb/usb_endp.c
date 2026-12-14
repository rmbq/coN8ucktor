/*
 * generated/usb/usb_endp.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802fc98 .. 0x0802fd00
 */
#include "ghidra_types.h"

// ===== 0802fc98 EP1_OUT_Callback

/* USB HID OUT report received */

void EP1_OUT_Callback(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = DAT_0802fcc4;
  uVar2 = USB_SIL_Read(1,DAT_0802fcc4 + 2);
  *puVar1 = uVar2;
  puVar1[1] = puVar1[1] + 1;
  SetEPRxStatus(1,0x3000);
  return;
}

