/*
 * generated/storage/eeprom_emul_pages.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08023f18 .. 0x08024444
 */
#include "ghidra_types.h"

// ===== 08023f18 Eeprom_ErasePage

longlong Eeprom_ErasePage(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = param_1; uVar2 < *(int *)(DAT_08024398 + 0xc) + param_1; uVar2 = uVar2 + 0x800) {
    iVar1 = EepromFlash_ErasePage();
    if (iVar1 != 0) goto LAB_08023f52;
  }
  iVar1 = EepromFlash_ReadWord(param_1);
  if ((iVar1 == -1) && (iVar1 = EepromFlash_ReadWord(param_1 + 4), iVar1 == -1)) {
    return (ulonglong)param_4 << 0x20;
  }
LAB_08023f52:
  return CONCAT44(param_4,0xffffffff);
}

// ===== 08023f5c Eeprom_ProgramVerify

longlong Eeprom_ProgramVerify(int *param_1,undefined4 param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = EepromFlash_ProgramWords();
  if (iVar1 == 0) {
    uVar2 = 0;
    while( true ) {
      if (param_3 <= uVar2) {
        return (ulonglong)param_4 << 0x20;
      }
      iVar1 = eeprom_frag_readword();
      if (iVar1 != *param_1) break;
      uVar2 = uVar2 + 4 & 0xff;
      param_1 = param_1 + 1;
    }
  }
  return CONCAT44(param_4,0xffffffff);
}

// ===== 08023f8e Eeprom_PageTransfer

undefined4 Eeprom_PageTransfer(int param_1)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  byte local_48 [36];
  
  iVar2 = DAT_08024398;
  iVar8 = 0;
  do {
    local_48[iVar8] = 0;
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x20);
  uVar4 = *(int *)(DAT_08024398 + 0xc) + param_1;
  if (*(uint *)(DAT_08024398 + 8) <= uVar4) {
    uVar4 = *(uint *)(DAT_08024398 + 4);
  }
  iVar8 = Eeprom_ErasePage(uVar4);
  piVar3 = DAT_0802439c;
  if (iVar8 != 0) {
    return 0x8003;
  }
  uVar5 = *(uint *)(iVar2 + 0xc);
  iVar8 = param_1 + uVar5;
  uVar12 = uVar4 + 8;
  iVar11 = 0x20 - (uVar12 & 0x7f);
  iVar10 = 0;
  uVar9 = 0;
  do {
    iVar8 = iVar8 + -4;
    if (((uVar5 >> 2) - 2 & 0xffff) <= (uVar9 & 0xffff)) {
      if (iVar10 != 0) {
        iVar8 = eeprom_frag_progverify();
        if (iVar8 != 0) {
          return 0x8004;
        }
        uVar12 = uVar12 + iVar10 * 4;
      }
      iVar8 = EepromFlash_ReadWord(param_1);
      *piVar3 = iVar8 + 1;
      iVar8 = Eeprom_ProgramVerify(piVar3,uVar4,4);
      if (iVar8 == 0) {
        *piVar3 = 0;
        iVar8 = Eeprom_ProgramVerify(piVar3,param_1 + 4,4);
        if (iVar8 == 0) {
          *(uint *)(iVar2 + 0x10) = uVar4;
          *(uint *)(iVar2 + 0x14) = uVar12;
          if (uVar12 < (uint)(*(int *)(iVar2 + 0x10) + *(int *)(iVar2 + 0xc))) {
            return 0;
          }
          return 0x8007;
        }
      }
      return 0x8004;
    }
    uVar6 = EepromFlash_ReadWord(iVar8);
    uVar7 = uVar6 >> 0x1b;
    uVar13 = 1 << ((uVar6 >> 0x18) + uVar7 * -8 & 0xff);
    bVar1 = local_48[uVar7];
    if (((bVar1 & uVar13) == 0) && (uVar6 >> 0x18 != 0xff)) {
      piVar3[iVar10] = uVar6;
      iVar10 = iVar10 + 1;
      local_48[uVar7] = (byte)uVar13 | bVar1;
      iVar11 = iVar11 + -4;
      if (iVar11 == 0) {
        iVar11 = eeprom_frag_progverify();
        if (iVar11 != 0) {
          return 0x8004;
        }
        uVar12 = uVar12 + iVar10 * 4;
        iVar11 = 0x80;
        iVar10 = 0;
      }
    }
    uVar9 = (uVar9 & 0xffff) + 1;
  } while( true );
}

// ===== 080240a2 eeprom_frag_progverify

void eeprom_frag_progverify(void)

{
  Eeprom_ProgramVerify();
  return;
}

// ===== 080240ac Eeprom_PageIsReceiving

undefined4 Eeprom_PageIsReceiving(int param_1)

{
  int iVar1;
  
  iVar1 = EepromFlash_ReadWord();
  if ((iVar1 == -1) || (iVar1 = EepromFlash_ReadWord(param_1 + 4), iVar1 != -1)) {
    return 0;
  }
  return 1;
}

// ===== 080240ce Eeprom_PageIsValid

undefined4 Eeprom_PageIsValid(int param_1)

{
  int iVar1;
  
  iVar1 = EepromFlash_ReadWord();
  if ((iVar1 == -1) || (iVar1 = EepromFlash_ReadWord(param_1 + 4), iVar1 == -1)) {
    return 0;
  }
  return 1;
}

// ===== 080240f0 Eeprom_FindFreeSlot

int Eeprom_FindFreeSlot(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = *(uint *)(DAT_08024398 + 0xc);
  iVar3 = *(int *)(DAT_08024398 + 0x10) + 8;
  uVar4 = 0;
  while (((uVar4 & 0xffff) < ((uVar2 >> 2) - 2 & 0xffff) &&
         (iVar1 = eeprom_frag_readword(), iVar1 != -1))) {
    iVar3 = iVar3 + 4;
    uVar4 = (uVar4 & 0xffff) + 1;
  }
  return iVar3;
}

// ===== 0802411e eeprom_frag_readword

void eeprom_frag_readword(void)

{
  EepromFlash_ReadWord();
  return;
}

// ===== 08024124 Eeprom_Setup

longlong Eeprom_Setup(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  char cVar7;
  uint uVar8;
  uint local_18;
  
  puVar1 = DAT_08024398;
  param_1 = param_1 & 0xfffff800;
  *(uint *)(DAT_08024398 + 4) = param_1;
  *(uint *)(puVar1 + 8) = param_2 & 0xfffff800;
  *(undefined4 *)(puVar1 + 0xc) = param_3;
  cVar7 = '\0';
  for (; param_1 < *(uint *)(puVar1 + 8); param_1 = param_1 + *(int *)(puVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsReceiving(param_1);
    if (iVar2 != 0) {
      cVar7 = cVar7 + '\x01';
    }
  }
  uVar5 = *(uint *)(puVar1 + 4);
  local_18 = param_4;
  if (cVar7 == '\0') {
    cVar7 = '\0';
    for (; uVar5 < *(uint *)(puVar1 + 8); uVar5 = uVar5 + *(int *)(puVar1 + 0xc)) {
      iVar2 = Eeprom_PageIsValid(uVar5);
      if (iVar2 != 0) {
        cVar7 = cVar7 + '\x01';
      }
    }
    uVar5 = *(uint *)(puVar1 + 4);
    if (cVar7 == '\0') {
      iVar2 = Eeprom_ErasePage(uVar5);
      if (iVar2 != 0) {
LAB_08024246:
        return CONCAT44(local_18,3);
      }
      iVar2 = eeprom_frag_progverify2(0,*(undefined4 *)(puVar1 + 4),4);
      local_18 = 0;
      if (iVar2 != 0) {
LAB_08024254:
        return CONCAT44(local_18,4);
      }
      *(int *)(puVar1 + 0x10) = *(int *)(puVar1 + 4);
      iVar2 = *(int *)(puVar1 + 4) + 8;
      local_18 = 0;
    }
    else {
      uVar8 = 0;
      uVar6 = 0xffffffff;
      for (; uVar5 < *(uint *)(puVar1 + 8); uVar5 = uVar5 + *(int *)(puVar1 + 0xc)) {
        iVar2 = Eeprom_PageIsValid(uVar5);
        if ((iVar2 != 0) && (uVar3 = eeprom_frag_readword2(), uVar8 < uVar3)) {
          uVar8 = eeprom_frag_readword2();
          uVar6 = uVar5;
        }
      }
      iVar2 = eeprom_frag_readword();
      local_18 = iVar2 + 1;
      uVar6 = uVar6 + *(int *)(puVar1 + 0xc);
      if (*(uint *)(puVar1 + 8) <= uVar6) {
        uVar6 = *(uint *)(puVar1 + 4);
      }
      iVar2 = Eeprom_ErasePage(uVar6);
      if (iVar2 != 0) goto LAB_08024246;
      iVar2 = eeprom_frag_progverify2(0,uVar6,4);
      if (iVar2 != 0) goto LAB_08024254;
      *(uint *)(puVar1 + 0x10) = uVar6;
      iVar2 = uVar6 + 8;
    }
  }
  else if (cVar7 == '\x01') {
    while ((uVar5 < *(uint *)(puVar1 + 8) && (iVar2 = Eeprom_PageIsReceiving(uVar5), iVar2 == 0))) {
      uVar5 = uVar5 + *(int *)(puVar1 + 0xc);
    }
    uVar6 = uVar5;
    if (uVar5 == *(uint *)(puVar1 + 4)) {
      uVar6 = *(uint *)(puVar1 + 8);
    }
    iVar2 = Eeprom_PageIsValid(uVar6 - *(int *)(puVar1 + 0xc));
    if (iVar2 != 0) {
      iVar2 = eeprom_frag_readword2();
      iVar4 = eeprom_frag_readword();
      if (iVar2 != iVar4 + -1) {
        iVar2 = Eeprom_ErasePage(uVar5);
        if (iVar2 != 0) goto LAB_08024246;
        eeprom_frag_readword2();
        iVar2 = eeprom_frag_prog3();
        if (iVar2 != 0) goto LAB_08024254;
        *(uint *)(puVar1 + 0x10) = uVar5;
        iVar2 = uVar5 + 8;
        goto LAB_08024190;
      }
    }
    *(uint *)(puVar1 + 0x10) = uVar5;
    iVar2 = Eeprom_FindFreeSlot();
  }
  else {
    if (cVar7 != '\x02') {
      return CONCAT44(param_4,5);
    }
    while( true ) {
      if (*(uint *)(puVar1 + 8) <= uVar5) {
        return CONCAT44(param_4,8);
      }
      iVar2 = Eeprom_PageIsReceiving(uVar5);
      if ((iVar2 != 0) &&
         (iVar2 = EepromFlash_ReadWord(*(int *)(puVar1 + 0xc) + uVar5 + -4), iVar2 != -1)) break;
      uVar5 = uVar5 + *(int *)(puVar1 + 0xc);
    }
    *(uint *)(puVar1 + 0x10) = uVar5;
    iVar2 = *(int *)(puVar1 + 0xc) + uVar5;
  }
LAB_08024190:
  *(int *)(puVar1 + 0x14) = iVar2;
  *puVar1 = 1;
  return (ulonglong)local_18 << 0x20;
}

// ===== 0802429a eeprom_frag_readword2

void eeprom_frag_readword2(void)

{
  EepromFlash_ReadWord();
  return;
}

// ===== 080242a0 Eeprom_WriteVar

undefined8 Eeprom_WriteVar(int param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  uint local_18;
  
  pcVar1 = DAT_08024398;
  if (*DAT_08024398 == '\0') {
    return CONCAT44(local_18,1);
  }
  if (0xfe < param_1) {
    return CONCAT44(local_18,2);
  }
  if ((*(uint *)(DAT_08024398 + 0x14) <
       (uint)(*(int *)(DAT_08024398 + 0xc) + *(int *)(DAT_08024398 + 0x10))) ||
     (iVar2 = Eeprom_PageTransfer(), iVar2 == 0)) {
    local_18 = param_2 | param_1 << 0x18;
    iVar2 = eeprom_frag_progverify2(local_18,*(undefined4 *)(pcVar1 + 0x14),4);
    if (iVar2 != 0) {
      return CONCAT44(local_18,4);
    }
    *(int *)(pcVar1 + 0x14) = *(int *)(pcVar1 + 0x14) + 4;
    iVar2 = 0;
  }
  return CONCAT44(local_18,iVar2);
}

// ===== 080242ea eeprom_frag_progverify2

void eeprom_frag_progverify2(void)

{
  Eeprom_ProgramVerify();
  return;
}

// ===== 080242ee Eeprom_ReadVar

undefined4 Eeprom_ReadVar(uint param_1,undefined2 *param_2,undefined1 *param_3)

{
  char *pcVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  pcVar1 = DAT_08024398;
  if (*DAT_08024398 == '\0') {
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
      if (uVar4 < *(int *)(pcVar1 + 0x10) + 8U) goto LAB_0802433e;
      uVar5 = EepromFlash_ReadWord(uVar4);
    } while (uVar5 >> 0x18 != param_1);
    uVar2 = EepromFlash_ReadWord(uVar4);
    *param_2 = uVar2;
    *param_3 = 1;
LAB_0802433e:
    uVar3 = 0;
  }
  return uVar3;
}

// ===== 08024344 Eeprom_StartNewPage

undefined8 Eeprom_StartNewPage(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 in_r3;
  uint uVar3;
  
  pcVar1 = DAT_08024398;
  if (*DAT_08024398 == '\0') {
    return CONCAT44(in_r3,1);
  }
  iVar2 = eeprom_frag_progverify2(*(int *)(DAT_08024398 + 0x10),*(int *)(DAT_08024398 + 0x10) + 4,4)
  ;
  if (iVar2 == 0) {
    uVar3 = *(int *)(pcVar1 + 0x10) + *(int *)(pcVar1 + 0xc);
    if (*(uint *)(pcVar1 + 8) <= uVar3) {
      uVar3 = *(uint *)(pcVar1 + 4);
    }
    iVar2 = Eeprom_ErasePage(uVar3);
    if (iVar2 != 0) {
      return 3;
    }
    EepromFlash_ReadWord(*(undefined4 *)(pcVar1 + 0x10));
    iVar2 = eeprom_frag_prog3();
    if (iVar2 == 0) {
      *(uint *)(pcVar1 + 0x14) = uVar3 + 8;
      *(uint *)(pcVar1 + 0x10) = uVar3;
      return 0;
    }
  }
  return 4;
}

// ===== 080243a0 eeprom_frag_prog3

void eeprom_frag_prog3(int param_1)

{
  int iStack00000000;
  
  iStack00000000 = param_1 + 1;
  Eeprom_ProgramVerify();
  return;
}

// ===== 080243ac EepromFlash_ErasePage

undefined4 EepromFlash_ErasePage(int param_1)

{
  int iVar1;
  
  if ((uint)(DAT_08024440 + param_1) < 0x1001) {
    FLASH_Unlock();
    FLASH_ClearFlag(0x34);
    iVar1 = FLASH_ErasePage(param_1);
    FLASH_Lock();
    if (iVar1 == 4) {
      return 0;
    }
  }
  return 1;
}

// ===== 080243dc EepromFlash_ReadWord

undefined4 EepromFlash_ReadWord(undefined4 *param_1)

{
  undefined4 uVar1;
  
  if ((uint)(DAT_08024440 + (int)param_1) < 0x1001) {
    uVar1 = *param_1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

// ===== 080243ec EepromFlash_ProgramWords

undefined8 EepromFlash_ProgramWords(undefined4 *param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  bool bVar4;
  
  uVar3 = 0;
  bVar4 = 0x1000 < DAT_08024440 + param_2;
  uVar2 = DAT_08024440;
  if (!bVar4) {
    uVar2 = DAT_08024440 + param_3 + param_2;
  }
  if ((bVar4 || 0x1000 < uVar2) || ((param_3 & 3) != 0)) {
    return CONCAT44(param_4,1);
  }
  FLASH_Unlock();
  FLASH_ClearFlag(0x34);
  do {
    if (param_3 == 0) {
LAB_08024436:
      FLASH_Lock();
      return CONCAT44(param_4,uVar3);
    }
    iVar1 = FLASH_ProgramWord(param_2,*param_1);
    if (iVar1 != 4) {
      uVar3 = 1;
      goto LAB_08024436;
    }
    param_2 = param_2 + 4;
    param_3 = param_3 - 4;
    param_1 = param_1 + 1;
  } while( true );
}

