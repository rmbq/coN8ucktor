/*
 * generated/storage/eeprom_emul.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080088c4 .. 0x08008a98
 */
#include "ghidra_types.h"

// ===== 080088c4 Eeprom_WriteHalfword

/* write only when the value changed */

undefined8 Eeprom_WriteHalfword(uint param_1,uint param_2)

{
  ushort uVar1;
  undefined4 local_18;
  
  uVar1 = 0;
  Eeprom_ReadVar(param_1 & 0xff,&local_18,(int)&local_18 + 2);
  if ((local_18._2_1_ == '\0') || ((local_18 & 0xffff) != param_2)) {
    uVar1 = Eeprom_WriteVar(param_1,param_2);
  }
  return CONCAT44(local_18,(uint)uVar1);
}

// ===== 080088fc Eeprom_Write

/* byte buffer to 16-bit variables */

longlong Eeprom_Write(uint param_1,byte *param_2,uint param_3,uint param_4)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 local_18;
  
  local_18 = param_4;
  if (param_3 == 0) {
LAB_080089ae:
    return CONCAT44(local_18,1);
  }
  uVar4 = param_1 >> 1;
  if ((int)(param_1 << 0x1f) < 0) {
    Eeprom_ReadVar(uVar4 & 0xff,&local_18,(int)&local_18 + 2);
    uVar1 = (ushort)local_18 & 0xff | (ushort)*param_2 << 8;
    local_18 = CONCAT22((short)(local_18 >> 0x10),uVar1);
    iVar2 = Eeprom_WriteHalfword(uVar4 & 0xffff,uVar1);
    if (iVar2 != 0) goto LAB_080089ae;
    param_3 = param_3 - 1;
    param_2 = param_2 + 1;
    uVar4 = uVar4 + 1;
  }
  uVar3 = param_3 >> 1;
  while (uVar3 != 0) {
    local_18 = CONCAT22((short)(local_18 >> 0x10),*(undefined2 *)param_2);
    iVar2 = Eeprom_WriteHalfword(uVar4 & 0xffff,*(undefined2 *)param_2);
    if (iVar2 != 0) goto LAB_080089ae;
    uVar4 = uVar4 + 1;
    param_2 = param_2 + 2;
    uVar3 = uVar3 - 1;
  }
  if ((param_3 & 1) != 0) {
    Eeprom_ReadVar(uVar4 & 0xff,&local_18,(int)&local_18 + 2);
    uVar3 = local_18 & 0xff00 | (uint)*param_2;
    local_18 = CONCAT22((short)(local_18 >> 0x10),(short)uVar3);
    iVar2 = Eeprom_WriteHalfword(uVar4 & 0xffff,uVar3);
    if (iVar2 != 0) goto LAB_080089ae;
  }
  return (ulonglong)local_18 << 0x20;
}

// ===== 080089b6 Eeprom_Read

longlong Eeprom_Read(uint param_1,undefined1 *param_2,uint param_3,uint param_4)

{
  undefined1 *puVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_18;
  
  if (param_3 == 0) {
    return CONCAT44(param_4,1);
  }
  uVar2 = param_1 >> 1;
  puVar1 = param_2;
  local_18 = param_4;
  if ((int)(param_1 << 0x1f) < 0) {
    Eeprom_ReadVar(uVar2 & 0xff,&local_18,(int)&local_18 + 2);
    puVar1 = param_2 + 1;
    *param_2 = (char)(local_18 >> 8);
    param_3 = param_3 - 1;
    uVar2 = uVar2 + 1;
  }
  uVar3 = param_3 >> 1;
  while (uVar3 != 0) {
    Eeprom_ReadVar(uVar2 & 0xff,&local_18,(int)&local_18 + 2);
    *puVar1 = (char)local_18;
    puVar1[1] = (char)(local_18 >> 8);
    puVar1 = puVar1 + 2;
    uVar2 = uVar2 + 1;
    uVar3 = uVar3 - 1;
  }
  if ((param_3 & 1) != 0) {
    Eeprom_ReadVar(uVar2 & 0xff,&local_18,(int)&local_18 + 2);
    *puVar1 = (char)local_18;
  }
  return (ulonglong)local_18 << 0x20;
}

// ===== 08008a30 Eeprom_Init

/* format when the 0x55AA marker is missing */

uint Eeprom_Init(void)

{
  uint uVar1;
  uint in_r3;
  uint uVar2;
  undefined4 local_10;
  
  uVar1 = DAT_08008a94;
  uVar2 = DAT_08008a90;
  local_10 = in_r3 & 0xffff0000;
  Eeprom_Setup(DAT_08008a90,DAT_08008a94,0x400);
  Eeprom_Read(0,&local_10,2);
  if (((local_10 & 0xff) != 0xaa) || (local_10._1_1_ != 'U')) {
    for (; uVar2 < uVar1; uVar2 = uVar2 + 0x400) {
      Flash_ErasePage(uVar2);
    }
    Eeprom_StartNewPage();
    local_10 = CONCAT22(local_10._2_2_,0x55aa);
    Eeprom_Write(0,&local_10,2);
  }
  return local_10;
}

