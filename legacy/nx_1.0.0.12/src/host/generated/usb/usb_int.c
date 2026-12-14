/*
 * generated/usb/usb_int.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802ccf8 .. 0x0802ce9c
 */
#include "ghidra_types.h"

// ===== 0802ccf8 CTR_LP

/* usb_int.c correct-transfer handler */

uint CTR_LP(void)

{
  ushort uVar1;
  uint *puVar2;
  ushort *puVar3;
  byte *pbVar4;
  ushort *puVar5;
  uint uVar6;
  uint in_r3;
  uint local_18;
  
  puVar2 = DAT_0802ce84;
  local_18 = in_r3 & 0xffff0000;
  do {
    while( true ) {
      puVar3 = DAT_0802ce90;
      uVar6 = puVar2[0x11];
      *DAT_0802ce90 = (ushort)uVar6;
      pbVar4 = DAT_0802ce94;
      if (-1 < (int)(uVar6 << 0x10)) {
        return local_18;
      }
      uVar1 = *puVar3;
      uVar6 = uVar1 & 0xf;
      *DAT_0802ce94 = (byte)uVar6;
      puVar5 = DAT_0802ce98;
      if ((uVar1 & 0xf) == 0) break;
      local_18 = CONCAT22(local_18._2_2_,(short)puVar2[uVar6]);
      if ((int)(puVar2[uVar6] << 0x10) < 0) {
        puVar2[uVar6] = puVar2[uVar6] & 0xf8f;
        (**(code **)(DAT_0802ce88 + (uint)*pbVar4 * 4 + -4))();
      }
      if ((int)(local_18 << 0x18) < 0) {
        puVar2[*pbVar4] = puVar2[*pbVar4] & 0x8f0f;
        (**(code **)(DAT_0802ce8c + (uint)*pbVar4 * 4 + -4))();
      }
    }
    *DAT_0802ce98 = (ushort)*puVar2;
    puVar5[1] = *puVar5 & 0x30;
    *puVar5 = *puVar5 & 0x3000;
    *puVar2 = *puVar2 & 0xbfbf ^ 0x2020 | 0x8080;
    uVar6 = *puVar2;
    if (-1 < (int)((uint)*puVar3 << 0x1b)) {
      *puVar2 = uVar6 & 0x8f0f;
      In0_Process();
      uVar6 = *puVar2 & 0xbfbf;
      if ((int)((uint)*puVar5 << 0x13) < 0) {
        uVar6 = uVar6 ^ 0x1000;
      }
      if ((int)((uint)*puVar5 << 0x12) < 0) {
        uVar6 = uVar6 ^ 0x2000;
      }
      if ((int)((uint)puVar5[1] << 0x1b) < 0) {
        uVar6 = uVar6 ^ 0x10;
      }
      if ((int)((uint)puVar5[1] << 0x1a) < 0) {
        uVar6 = uVar6 ^ 0x20;
      }
      *puVar2 = uVar6 | 0x8080;
      return local_18;
    }
    local_18 = CONCAT22(local_18._2_2_,(short)uVar6);
    if ((int)(uVar6 << 0x14) < 0) {
      *puVar2 = *puVar2 & 0xf8f;
      Setup0_Process();
      uVar6 = *puVar2 & 0xbfbf;
      if ((int)((uint)*puVar5 << 0x13) < 0) {
        uVar6 = uVar6 ^ 0x1000;
      }
      if ((int)((uint)*puVar5 << 0x12) < 0) {
        uVar6 = uVar6 ^ 0x2000;
      }
      if ((int)((uint)puVar5[1] << 0x1b) < 0) {
        uVar6 = uVar6 ^ 0x10;
      }
      if ((int)((uint)puVar5[1] << 0x1a) < 0) {
        uVar6 = uVar6 ^ 0x20;
      }
      *puVar2 = uVar6 | 0x8080;
      return local_18;
    }
  } while (-1 < (int)(uVar6 << 0x10));
  *puVar2 = *puVar2 & 0xf8f;
  Out0_Process();
  uVar6 = *puVar2 & 0xbfbf;
  if ((int)((uint)*puVar5 << 0x13) < 0) {
    uVar6 = uVar6 ^ 0x1000;
  }
  if ((int)((uint)*puVar5 << 0x12) < 0) {
    uVar6 = uVar6 ^ 0x2000;
  }
  if ((int)((uint)puVar5[1] << 0x1b) < 0) {
    uVar6 = uVar6 ^ 0x10;
  }
  if ((int)((uint)puVar5[1] << 0x1a) < 0) {
    uVar6 = uVar6 ^ 0x20;
  }
  *puVar2 = uVar6 | 0x8080;
  return local_18;
}

