/*
 * generated/storage/eeprom_emul_pages.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08008c58 .. 0x080091b8
 */
#include "ghidra_types.h"

// ===== 08008c58 Eeprom_ErasePage

longlong Eeprom_ErasePage(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = param_1; uVar2 < *(int *)(DAT_080091b0 + 0xc) + param_1; uVar2 = uVar2 + 0x400) {
    iVar1 = Flash_ErasePage();
    if (iVar1 != 0) goto LAB_08008c94;
  }
  iVar1 = Flash_ReadWord(param_1);
  if ((iVar1 == -1) && (iVar1 = Flash_ReadWord(param_1 + 4), iVar1 == -1)) {
    return (ulonglong)param_4 << 0x20;
  }
LAB_08008c94:
  return CONCAT44(param_4,0xffffffff);
}

// ===== 08008c9e Eeprom_ProgramVerify

longlong Eeprom_ProgramVerify(int *param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Flash_ProgramWords();
  if (iVar1 == 0) {
    uVar2 = 0;
    while( true ) {
      if (param_3 <= uVar2) {
        return (ulonglong)param_4 << 0x20;
      }
      iVar1 = Flash_ReadWord(param_2);
      if (iVar1 != *param_1) break;
      param_2 = param_2 + 4;
      param_1 = param_1 + 1;
      uVar2 = uVar2 + 4 & 0xff;
    }
  }
  return CONCAT44(param_4,0xffffffff);
}

// ===== 08008cd8 Eeprom_PageTransfer

/* copy live variables to a fresh page (0x8003 on error) */

undefined4 Eeprom_PageTransfer(int param_1)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint local_50;
  byte local_48 [32];
  int local_28;
  
  iVar2 = DAT_080091b0;
  local_28 = param_1;
  for (uVar11 = 0; uVar11 = uVar11 & 0xffff, uVar11 < 0x20; uVar11 = uVar11 + 1) {
    local_48[uVar11] = 0;
  }
  local_50 = local_28 + *(int *)(DAT_080091b0 + 0xc);
  if (*(uint *)(DAT_080091b0 + 8) <= local_50) {
    local_50 = *(uint *)(DAT_080091b0 + 4);
  }
  iVar4 = Eeprom_ErasePage(local_50);
  piVar3 = DAT_080091b4;
  if (iVar4 != 0) {
    return 0x8003;
  }
  uVar11 = *(uint *)(iVar2 + 0xc);
  iVar4 = local_28 + uVar11;
  uVar8 = local_50 + 8;
  iVar9 = 0x20 - (uVar8 & 0x7f);
  uVar10 = 0;
  uVar12 = 0;
  do {
    iVar4 = iVar4 + -4;
    if (((uVar11 >> 2) - 2 & 0xffff) <= (uVar12 & 0xffff)) {
      if (uVar10 != 0) {
        iVar4 = Eeprom_ProgramVerify(piVar3,uVar8,(uVar10 & 0x3f) << 2);
        if (iVar4 != 0) {
          return 0x8004;
        }
        uVar8 = uVar8 + uVar10 * 4;
      }
      iVar4 = Flash_ReadWord(local_28);
      *piVar3 = iVar4 + 1;
      iVar4 = Eeprom_ProgramVerify(piVar3,local_50,4);
      if (iVar4 == 0) {
        *piVar3 = 0;
        iVar4 = Eeprom_ProgramVerify(piVar3,local_28 + 4,4);
        if (iVar4 == 0) {
          *(uint *)(iVar2 + 0x10) = local_50;
          *(uint *)(iVar2 + 0x14) = uVar8;
          if (uVar8 < (uint)(*(int *)(iVar2 + 0x10) + *(int *)(iVar2 + 0xc))) {
            return 0;
          }
          return 0x8007;
        }
      }
      return 0x8004;
    }
    uVar5 = Flash_ReadWord(iVar4);
    uVar6 = uVar5 >> 0x18;
    iVar7 = (int)uVar6 >> 3;
    uVar13 = 1 << (uVar6 + iVar7 * -8 & 0xff);
    bVar1 = local_48[iVar7];
    if (((bVar1 & uVar13) == 0) && (uVar6 != 0xff)) {
      piVar3[uVar10] = uVar5;
      uVar10 = uVar10 + 1;
      local_48[iVar7] = (byte)uVar13 | bVar1;
      iVar9 = iVar9 + -4;
      if (iVar9 == 0) {
        iVar9 = Eeprom_ProgramVerify(piVar3,uVar8,uVar10 * 4 & 0xff);
        if (iVar9 != 0) {
          return 0x8004;
        }
        uVar8 = uVar8 + uVar10 * 4;
        iVar9 = 0x80;
        uVar10 = 0;
      }
    }
    uVar12 = (uVar12 & 0xffff) + 1;
  } while( true );
}

// ===== 08008e28 Eeprom_PageIsReceiving

undefined4 Eeprom_PageIsReceiving(int param_1)

{
  int iVar1;
  
  iVar1 = Flash_ReadWord();
  if ((iVar1 == -1) || (iVar1 = Flash_ReadWord(param_1 + 4), iVar1 != -1)) {
    return 0;
  }
  return 1;
}

// ===== 08008e4a Eeprom_PageIsValid

undefined4 Eeprom_PageIsValid(int param_1)

{
  int iVar1;
  
  iVar1 = Flash_ReadWord();
  if ((iVar1 == -1) || (iVar1 = Flash_ReadWord(param_1 + 4), iVar1 == -1)) {
    return 0;
  }
  return 1;
}

// ===== 08008e6c Eeprom_CountReceivingPages

char Eeprom_CountReceivingPages(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  
  iVar1 = DAT_080091b0;
  cVar3 = '\0';
  for (uVar4 = *(uint *)(DAT_080091b0 + 4); uVar4 < *(uint *)(iVar1 + 8);
      uVar4 = uVar4 + *(int *)(iVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsReceiving(uVar4);
    if (iVar2 != 0) {
      cVar3 = cVar3 + '\x01';
    }
  }
  return cVar3;
}

// ===== 08008e92 Eeprom_CountValidPages

char Eeprom_CountValidPages(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  
  iVar1 = DAT_080091b0;
  cVar3 = '\0';
  for (uVar4 = *(uint *)(DAT_080091b0 + 4); uVar4 < *(uint *)(iVar1 + 8);
      uVar4 = uVar4 + *(int *)(iVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsValid(uVar4);
    if (iVar2 != 0) {
      cVar3 = cVar3 + '\x01';
    }
  }
  return cVar3;
}

// ===== 08008eb8 Eeprom_FindFreeSlot

int Eeprom_FindFreeSlot(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = *(uint *)(DAT_080091b0 + 0xc);
  iVar3 = *(int *)(DAT_080091b0 + 0x10) + 8;
  uVar4 = 0;
  while (((uVar4 & 0xffff) < ((uVar2 >> 2) - 2 & 0xffff) &&
         (iVar1 = Flash_ReadWord(iVar3), iVar1 != -1))) {
    iVar3 = iVar3 + 4;
    uVar4 = (uVar4 & 0xffff) + 1;
  }
  return iVar3;
}

// ===== 08008ee8 Eeprom_FindNewestPage

uint Eeprom_FindNewestPage(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar1 = DAT_080091b0;
  uVar5 = 0;
  uVar6 = 0xffffffff;
  for (uVar4 = *(uint *)(DAT_080091b0 + 4); uVar4 < *(uint *)(iVar1 + 8);
      uVar4 = uVar4 + *(int *)(iVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsValid(uVar4);
    if ((iVar2 != 0) && (uVar3 = Flash_ReadWord(uVar4), uVar5 < uVar3)) {
      uVar5 = Flash_ReadWord(uVar4);
      uVar6 = uVar4;
    }
  }
  return uVar6;
}

// ===== 08008f28 Eeprom_Setup

/* (start, end, page size 0x400) */

undefined8 Eeprom_Setup(uint param_1,uint param_2,undefined4 param_3)

{
  uint uVar1;
  bool bVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int local_20 [2];
  
  puVar3 = DAT_080091b0;
  *(uint *)(DAT_080091b0 + 4) = param_1 & 0xfffff800;
  *(uint *)(puVar3 + 8) = param_2 & 0xfffff800;
  *(undefined4 *)(puVar3 + 0xc) = param_3;
  iVar4 = Eeprom_CountReceivingPages();
  if (iVar4 == 0) {
    iVar4 = Eeprom_CountValidPages();
    if (iVar4 == 0) {
      iVar4 = Eeprom_ErasePage(*(undefined4 *)(puVar3 + 4));
      if (iVar4 != 0) {
LAB_0800901a:
        uVar5 = 3;
        goto LAB_08008f78;
      }
      local_20[0] = 0;
      iVar4 = Eeprom_ProgramVerify(local_20,*(undefined4 *)(puVar3 + 4),4);
      if (iVar4 != 0) {
LAB_08009036:
        uVar5 = 4;
        goto LAB_08008f78;
      }
      *(int *)(puVar3 + 0x10) = *(int *)(puVar3 + 4);
      *(int *)(puVar3 + 0x14) = *(int *)(puVar3 + 4) + 8;
    }
    else {
      iVar4 = Eeprom_FindNewestPage();
      local_20[0] = Flash_ReadWord();
      local_20[0] = local_20[0] + 1;
      uVar7 = iVar4 + *(int *)(puVar3 + 0xc);
      if (*(uint *)(puVar3 + 8) <= uVar7) {
        uVar7 = *(uint *)(puVar3 + 4);
      }
      iVar4 = Eeprom_ErasePage(uVar7);
      if (iVar4 != 0) goto LAB_0800901a;
      iVar4 = Eeprom_ProgramVerify(local_20,uVar7,4);
      if (iVar4 != 0) goto LAB_08009036;
      *(uint *)(puVar3 + 0x10) = uVar7;
      *(uint *)(puVar3 + 0x14) = uVar7 + 8;
    }
  }
  else if (iVar4 == 1) {
    uVar7 = *(uint *)(puVar3 + 4);
    while ((uVar7 < *(uint *)(puVar3 + 8) && (iVar4 = Eeprom_PageIsReceiving(uVar7), iVar4 == 0))) {
      uVar7 = uVar7 + *(int *)(puVar3 + 0xc);
    }
    uVar1 = uVar7;
    if (uVar7 == *(uint *)(puVar3 + 4)) {
      uVar1 = *(uint *)(puVar3 + 8);
    }
    iVar8 = uVar1 - *(int *)(puVar3 + 0xc);
    iVar4 = Eeprom_PageIsValid(iVar8);
    if (iVar4 == 0) {
      *(uint *)(puVar3 + 0x10) = uVar7;
      uVar5 = Eeprom_FindFreeSlot();
      *(undefined4 *)(puVar3 + 0x14) = uVar5;
    }
    else {
      iVar4 = Flash_ReadWord(iVar8);
      iVar6 = Flash_ReadWord(uVar7);
      if (iVar4 == iVar6 + -1) {
        *(uint *)(puVar3 + 0x10) = uVar7;
        uVar5 = Eeprom_FindFreeSlot();
        *(undefined4 *)(puVar3 + 0x14) = uVar5;
      }
      else {
        iVar4 = Eeprom_ErasePage(uVar7);
        if (iVar4 != 0) goto LAB_0800901a;
        local_20[0] = Flash_ReadWord(iVar8);
        local_20[0] = local_20[0] + 1;
        iVar4 = Eeprom_ProgramVerify(local_20,uVar7,4);
        if (iVar4 != 0) goto LAB_08009036;
        *(uint *)(puVar3 + 0x10) = uVar7;
        *(uint *)(puVar3 + 0x14) = uVar7 + 8;
      }
    }
  }
  else {
    if (iVar4 != 2) {
      uVar5 = 5;
      goto LAB_08008f78;
    }
    bVar2 = false;
    for (uVar7 = *(uint *)(puVar3 + 4); uVar7 < *(uint *)(puVar3 + 8);
        uVar7 = uVar7 + *(int *)(puVar3 + 0xc)) {
      iVar4 = Eeprom_PageIsReceiving(uVar7);
      if ((iVar4 != 0) && (iVar4 = Flash_ReadWord(*(int *)(puVar3 + 0xc) + uVar7 + -4), iVar4 != -1)
         ) {
        bVar2 = true;
        break;
      }
    }
    if (!bVar2) {
      uVar5 = 8;
      goto LAB_08008f78;
    }
    *(uint *)(puVar3 + 0x10) = uVar7;
    *(uint *)(puVar3 + 0x14) = *(int *)(puVar3 + 0xc) + uVar7;
  }
  *puVar3 = 1;
  uVar5 = 0;
LAB_08008f78:
  return CONCAT44(local_20[0],uVar5);
}

// ===== 08009096 Eeprom_WriteVar

/* (id << 24) | value records */

undefined8 Eeprom_WriteVar(int param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  uint local_18 [2];
  
  pcVar1 = DAT_080091b0;
  if (*DAT_080091b0 == '\0') {
    return CONCAT44(local_18[0],1);
  }
  if (0xfe < param_1) {
    return CONCAT44(local_18[0],2);
  }
  if ((*(uint *)(DAT_080091b0 + 0x14) <
       (uint)(*(int *)(DAT_080091b0 + 0xc) + *(int *)(DAT_080091b0 + 0x10))) ||
     (iVar2 = Eeprom_PageTransfer(), iVar2 == 0)) {
    local_18[0] = param_2 | param_1 << 0x18;
    iVar2 = Eeprom_ProgramVerify(local_18,*(undefined4 *)(pcVar1 + 0x14),4);
    if (iVar2 != 0) {
      return CONCAT44(local_18[0],4);
    }
    *(int *)(pcVar1 + 0x14) = *(int *)(pcVar1 + 0x14) + 4;
    iVar2 = 0;
  }
  return CONCAT44(local_18[0],iVar2);
}

// ===== 080090e8 Eeprom_ReadVar

undefined8 Eeprom_ReadVar(uint param_1,undefined2 *param_2,undefined1 *param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  pcVar1 = DAT_080091b0;
  if (*DAT_080091b0 == '\0') {
    uVar3 = 1;
  }
  else if (param_1 == 0xff) {
    uVar3 = 2;
  }
  else {
    *param_3 = 0;
    *param_2 = 0xffff;
    uVar4 = *(uint *)(pcVar1 + 0x14);
    do {
      uVar4 = uVar4 - 4;
      if (uVar4 < *(int *)(pcVar1 + 0x10) + 8U) goto LAB_0800913e;
      uVar5 = Flash_ReadWord(uVar4);
    } while (uVar5 >> 0x18 != param_1);
    uVar2 = Flash_ReadWord(uVar4);
    *param_2 = uVar2;
    *param_3 = 1;
LAB_0800913e:
    uVar3 = 0;
  }
  return CONCAT44(param_4,uVar3);
}

// ===== 08009144 Eeprom_StartNewPage

longlong Eeprom_StartNewPage(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 in_r3;
  uint uVar3;
  uint local_10;
  
  pcVar1 = DAT_080091b0;
  if (*DAT_080091b0 == '\0') {
    return CONCAT44(in_r3,1);
  }
  local_10 = 0;
  iVar2 = Eeprom_ProgramVerify(&local_10,*(int *)(DAT_080091b0 + 0x10) + 4,4);
  if (iVar2 != 0) {
    return CONCAT44(local_10,4);
  }
  uVar3 = *(int *)(pcVar1 + 0x10) + *(int *)(pcVar1 + 0xc);
  if (*(uint *)(pcVar1 + 8) <= uVar3) {
    uVar3 = *(uint *)(pcVar1 + 4);
  }
  iVar2 = Eeprom_ErasePage(uVar3);
  if (iVar2 != 0) {
    return CONCAT44(local_10,3);
  }
  iVar2 = Flash_ReadWord(*(undefined4 *)(pcVar1 + 0x10));
  local_10 = iVar2 + 1;
  iVar2 = Eeprom_ProgramVerify(&local_10,uVar3,4);
  if (iVar2 == 0) {
    *(uint *)(pcVar1 + 0x10) = uVar3;
    *(uint *)(pcVar1 + 0x14) = uVar3 + 8;
    return (ulonglong)local_10 << 0x20;
  }
  return CONCAT44(local_10,4);
}

