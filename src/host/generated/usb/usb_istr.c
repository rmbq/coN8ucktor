/*
 * generated/usb/usb_istr.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802d694 .. 0x0802d7d4
 */
#include "ghidra_types.h"

// ===== 0802d694 USB_Istr

/* usb_istr.c interrupt dispatcher */

void USB_Istr(void)

{
  char *pcVar1;
  uint *puVar2;
  ushort *puVar3;
  int iVar4;
  uint uVar5;
  uint local_38 [9];
  
  pcVar1 = DAT_0802d7c0;
  puVar2 = DAT_0802d7bc;
  uVar5 = 0;
  *(short *)(DAT_0802d7c0 + 2) = (short)DAT_0802d7bc[1];
  puVar3 = DAT_0802d7c4;
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *DAT_0802d7c4) << 0x10) < 0) {
    CTR_LP();
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x15) < 0) {
    puVar2[1] = 0xfbff;
    (**(code **)(DAT_0802d7c8 + 4))();
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x12) < 0) {
    puVar2[1] = 0xdfff;
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x13) < 0) {
    puVar2[1] = 0xefff;
    Resume(0);
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x14) < 0) {
    if (*DAT_0802d7cc == '\0') {
      Resume(2);
    }
    else {
      Suspend();
    }
    puVar2[1] = 0xf7ff;
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x16) < 0) {
    puVar2[1] = 0xfdff;
    *pcVar1 = *pcVar1 + '\x01';
  }
  if (-1 < (int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x17)) {
    return;
  }
  puVar2[1] = 0xfeff;
  if ((int)(puVar2[2] << 0x10) < 0) {
    *(int *)(pcVar1 + 4) = *(int *)(pcVar1 + 4) + 1;
    if ((*(uint *)(pcVar1 + 4) < 4) || ((int)(*puVar2 << 0x1c) < 0)) goto LAB_0802d7b0;
    *(uint *)(pcVar1 + 8) = *puVar2 & 0xffff;
    for (; uVar5 < 8; uVar5 = uVar5 + 1) {
      local_38[uVar5] = *(uint *)(DAT_0802d7d0 + uVar5 * 4) & 0xffff;
    }
    *(uint *)(pcVar1 + 8) = *(uint *)(pcVar1 + 8) | 1;
    *puVar2 = *(uint *)(pcVar1 + 8) & 0xffff;
    *(uint *)(pcVar1 + 8) = *(uint *)(pcVar1 + 8) & 0xfffffffe;
    *puVar2 = *(uint *)(pcVar1 + 8) & 0xffff;
    do {
    } while (-1 < (int)(puVar2[1] << 0x15));
    puVar2[1] = 0xfbff;
    iVar4 = DAT_0802d7d0;
    for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
      *(uint *)(iVar4 + uVar5 * 4) = local_38[uVar5] & 0xffff;
    }
  }
  pcVar1[4] = '\0';
  pcVar1[5] = '\0';
  pcVar1[6] = '\0';
  pcVar1[7] = '\0';
LAB_0802d7b0:
  Resume(7);
  return;
}

