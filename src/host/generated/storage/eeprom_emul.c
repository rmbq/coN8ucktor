/*
 * generated/storage/eeprom_emul.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022a4c .. 0x08022bd8
 */
#include "ghidra_types.h"

// ===== 08022a4c Eeprom_WriteHalfword

undefined8 Eeprom_WriteHalfword(uint param_1,uint param_2)

{
  ushort uVar1;
  undefined4 local_18;
  
  Eeprom_ReadVar(param_1 & 0xff,&local_18,(int)&local_18 + 2);
  uVar1 = 0;
  if ((local_18._2_1_ == '\0') || ((local_18 & 0xffff) != param_2)) {
    uVar1 = Eeprom_WriteVar(param_1,param_2);
  }
  return CONCAT44(local_18,(uint)uVar1);
}

// ===== 08022a7e Eeprom_Write

longlong Eeprom_Write(uint param_1,byte *param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint local_18;
  
  local_18 = param_4;
  if (param_3 == 0) {
LAB_08022ae0:
    return CONCAT44(local_18,1);
  }
  uVar3 = param_1 >> 1;
  if ((int)(param_1 << 0x1f) < 0) {
    eeprom_frag_read();
    iVar1 = eeprom_frag_write(param_4 & 0xff);
    if (iVar1 != 0) goto LAB_08022ae0;
    param_3 = param_3 - 1;
    uVar3 = uVar3 + 1;
  }
  uVar2 = param_3 >> 1;
  while (uVar2 != 0) {
    iVar1 = eeprom_frag_write(*param_2);
    if (iVar1 != 0) goto LAB_08022ae0;
    uVar3 = uVar3 + 1;
    param_2 = param_2 + 1;
    uVar2 = uVar2 - 1;
  }
  if ((int)(param_3 << 0x1f) < 0) {
    eeprom_frag_read();
    uVar2 = param_4 & 0xff00 | (uint)*param_2;
    local_18 = CONCAT22((short)(param_4 >> 0x10),(short)uVar2);
    iVar1 = Eeprom_WriteHalfword(uVar3 & 0xffff,uVar2);
    if (iVar1 != 0) goto LAB_08022ae0;
  }
  return (ulonglong)local_18 << 0x20;
}

// ===== 08022ae8 eeprom_frag_read

void eeprom_frag_read(void)

{
  undefined1 unaff_r4;
  
  Eeprom_ReadVar(unaff_r4);
  return;
}

// ===== 08022af4 eeprom_frag_write

void eeprom_frag_write(ushort param_1)

{
  undefined2 unaff_r4;
  byte *unaff_r5;
  ushort uStack00000000;
  
  uStack00000000 = param_1 | (ushort)*unaff_r5 << 8;
  Eeprom_WriteHalfword(unaff_r4,uStack00000000);
  return;
}

// ===== 08022b0c Eeprom_Read

longlong Eeprom_Read(int param_1,undefined1 *param_2,uint param_3,uint param_4)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  uint uVar3;
  
  if (param_3 == 0) {
    return CONCAT44(param_4,1);
  }
  uVar1 = (undefined1)(param_4 >> 8);
  puVar2 = param_2;
  if (param_1 << 0x1f < 0) {
    eeprom_frag_read2();
    puVar2 = param_2 + 1;
    *param_2 = uVar1;
    param_3 = param_3 - 1;
  }
  uVar3 = param_3 >> 1;
  while (uVar3 != 0) {
    eeprom_frag_read2();
    *puVar2 = (char)param_4;
    puVar2[1] = uVar1;
    puVar2 = puVar2 + 2;
    uVar3 = uVar3 - 1;
  }
  if ((int)(param_3 << 0x1f) < 0) {
    eeprom_frag_read2();
    *puVar2 = (char)param_4;
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 08022b64 eeprom_frag_read2

void eeprom_frag_read2(void)

{
  undefined1 unaff_r6;
  
  Eeprom_ReadVar(unaff_r6);
  return;
}

// ===== 08022b70 Eeprom_Init

/* 0xAA55 marker, 2 KiB pages */

undefined8 Eeprom_Init(void)

{
  char cVar1;
  undefined4 uVar2;
  char local_10;
  char cStack_f;
  undefined6 uStack_e;
  
  uVar2 = DAT_08022bcc;
  local_10 = '\0';
  cStack_f = '\0';
  Eeprom_Setup(DAT_08022bcc,DAT_08022bd0,0x800);
  Eeprom_Read(0,&local_10,2);
  cVar1 = local_10;
  if (local_10 == -0x56) {
    cVar1 = cStack_f;
  }
  if (local_10 != -0x56 || cVar1 != 'U') {
    EepromFlash_ErasePage(uVar2);
    EepromFlash_ErasePage(DAT_08022bd4);
    Eeprom_StartNewPage();
    local_10 = -0x56;
    cStack_f = 'U';
    Eeprom_Write(0,&local_10,2);
  }
  return CONCAT62(uStack_e,CONCAT11(cStack_f,local_10));
}

