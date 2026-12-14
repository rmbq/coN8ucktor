/*
 * generated/app/keys.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08018e00 .. 0x08018f9c
 */
#include "ghidra_types.h"

// ===== 08018e04 Key_GetEvent

longlong Key_GetEvent(void)

{
  int iVar1;
  uint in_r3;
  undefined4 uVar2;
  
  iVar1 = DAT_08018f94;
  if (*(int *)(DAT_08018f94 + 4) == 0) {
    return (ulonglong)in_r3 << 0x20;
  }
  vPortEnterCritical();
  uVar2 = *(undefined4 *)(iVar1 + 4);
  *(undefined4 *)(iVar1 + 4) = 0;
  vPortExitCritical();
  return CONCAT44(in_r3,uVar2);
}

// ===== 08018f26 Key_SetRepeatRate

void Key_SetRepeatRate(int param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  
  pcVar3 = DAT_08018f94;
  param_1 = param_1 + -2;
  if (param_1 < 0) {
    param_1 = 0;
  }
  else if (0x1e < param_1) {
    param_1 = 0x1e;
  }
  iVar4 = (int)(param_1 + ((uint)(param_1 >> 1) >> 0x1e)) >> 2;
  if (*DAT_08018f94 == '\0') {
    if (iVar4 != 0) {
      *(int *)(DAT_08018f94 + 8) = iVar4;
      *(int *)(pcVar3 + 0xc) = iVar4;
      *pcVar3 = '\x01';
      pcVar3[0x10] = '\0';
      pcVar3[0x11] = '\0';
      pcVar3[0x12] = '\0';
      pcVar3[0x13] = '\0';
      pcVar3[2] = '\0';
      pcVar3[1] = '\0';
    }
  }
  else {
    pcVar1 = DAT_08018f94 + 2;
    if (iVar4 == 0) {
      *DAT_08018f94 = '\0';
      if ((*pcVar1 == '\0') && (pcVar3[1] == '\0')) {
        if (*(int *)(pcVar3 + 8) < 3) {
          pcVar3[4] = '\x1f';
          pcVar3[5] = '\0';
          pcVar3[6] = '\0';
          pcVar3[7] = '\0';
        }
        else if (*(int *)(pcVar3 + 8) < 6) {
          pcVar3[4] = '\v';
          pcVar3[5] = '\0';
          pcVar3[6] = '\0';
          pcVar3[7] = '\0';
        }
        else {
          pcVar3[4] = '\x15';
          pcVar3[5] = '\0';
          pcVar3[6] = '\0';
          pcVar3[7] = '\0';
        }
      }
    }
    else {
      iVar5 = *(int *)(DAT_08018f94 + 0x10) + 0x28;
      *(int *)(DAT_08018f94 + 0x10) = iVar5;
      if (*pcVar1 == '\0') {
        if (iVar4 - *(int *)(pcVar3 + 8) < 2) {
          if (iVar4 - *(int *)(pcVar3 + 8) < -1) {
            pcVar3[2] = '\x02';
          }
        }
        else {
          pcVar3[2] = '\x01';
        }
      }
      cVar2 = pcVar3[2];
      if (cVar2 == '\0') {
        if (iVar5 == 0x1e0) {
          if (*(int *)(pcVar3 + 8) - 3U < 3) {
            pcVar3[4] = '\f';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
            pcVar3[1] = '\x01';
          }
        }
        else if (0x1e0 < iVar5) {
          if (iVar4 < 3) {
            pcVar3[4] = '!';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
            pcVar3[1] = '\x01';
          }
          else if (5 < iVar4) {
            pcVar3[4] = '\x17';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
            pcVar3[1] = '\x01';
          }
        }
      }
      else if (pcVar3[1] == '\0') {
        iVar5 = iVar4 - *(int *)(pcVar3 + 0xc);
        if (cVar2 == '\x01') {
          if (iVar5 < -1) {
            pcVar3[2] = '\x02';
            pcVar3[4] = '\x1f';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
            *(int *)(pcVar3 + 0xc) = iVar4;
          }
          else if (0 < iVar5) {
            pcVar3[4] = '\x15';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
            *(int *)(pcVar3 + 0xc) = iVar4;
          }
        }
        else if (cVar2 == '\x02') {
          if (iVar5 < 2) {
            if (iVar5 < 0) {
              pcVar3[4] = '\x1f';
              pcVar3[5] = '\0';
              pcVar3[6] = '\0';
              pcVar3[7] = '\0';
              *(int *)(pcVar3 + 0xc) = iVar4;
            }
          }
          else {
            pcVar3[2] = '\x01';
            pcVar3[4] = '\x15';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
            *(int *)(pcVar3 + 0xc) = iVar4;
          }
        }
      }
    }
  }
  return;
}

// ===== 08018f3e Key_Scan

/* debounce and long-press state machine */

void Key_Scan(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  
  pcVar2 = DAT_08018f98;
  cVar1 = *DAT_08018f98;
  if (cVar1 == '\0') {
    iVar3 = Key_IsPressed();
    if (iVar3 == 0) {
      *pcVar2 = '\x02';
      pcVar2[4] = '\0';
      pcVar2[5] = '\0';
      pcVar2[6] = '\0';
      pcVar2[7] = '\0';
      return;
    }
  }
  else {
    if (cVar1 == '\x01') {
      iVar3 = Key_IsPressed();
      if (iVar3 == 0) {
        *pcVar2 = '\x02';
        return;
      }
      *(int *)(pcVar2 + 4) = *(int *)(pcVar2 + 4) + 1;
      return;
    }
    if ((cVar1 == '\x02') && (iVar3 = Key_IsPressed(), iVar3 != 0)) {
      Key_SetRepeatRate(*(undefined4 *)(pcVar2 + 4));
      *pcVar2 = '\x01';
      pcVar2[4] = '\0';
      pcVar2[5] = '\0';
      pcVar2[6] = '\0';
      pcVar2[7] = '\0';
    }
  }
  return;
}

