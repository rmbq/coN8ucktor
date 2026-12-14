/*
 * channel/chemistry.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 000052d4 Chem_GetCurrentStep

undefined2 Chem_GetCurrentStep(int param_1,int param_2)

{
  if ((param_1 < 10) && (param_2 < 4)) {
    return *(undefined2 *)(param_1 * 8 + 0x5398 + param_2 * 2);
  }
  return 0;
}

// ===== 000052f0 Chem_GetMaxVoltage

/* compiler fragment; callers:
   Channel_BeginCharge,Channel_DischargeStep,Channel_SetPowerBudget,Charge_AutoChemistry,Charge_CCCV
    */

undefined2 Chem_GetMaxVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_000053e8 + param_1 * 2);
  }
  return 0;
}

// ===== 00005300 Chem_GetCutoffVoltage

/* compiler fragment; callers:
   Channel_BeginCharge,Channel_BeginDischarge,Charge_Algorithm,Charge_AutoChemistry */

undefined2 Chem_GetCutoffVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_000053fc + param_1 * 2);
  }
  return 0;
}

// ===== 00005310 Chem_VoltageToPercent

uint Chem_VoltageToPercent(int param_1,uint param_2,int param_3)

{
  int iVar1;
  short *psVar2;
  ushort *puVar3;
  int iVar4;
  
  iVar1 = 0;
  if (param_1 == 1) goto LAB_00005344;
  if (param_1 != 2) {
    if (param_1 == 3) {
      iVar1 = 0x2c;
      goto LAB_00005344;
    }
    if (param_1 != 4) {
      if (param_1 == 5) {
        iVar1 = 0x42;
      }
      else {
        if (3 < param_1 - 6U) {
          return 0;
        }
        if (param_3 == 2) {
          iVar1 = 0x58;
        }
        else {
          iVar1 = 0x6e;
        }
      }
      goto LAB_00005344;
    }
  }
  iVar1 = 0x16;
LAB_00005344:
  if (param_2 <= *(ushort *)(iVar1 + 0x5410)) {
    return 0;
  }
  if (*(ushort *)(iVar1 + 0x5424) <= param_2) {
    return 100;
  }
  iVar4 = 1;
  do {
    if (param_2 < *(ushort *)(iVar1 + 0x5410 + iVar4 * 2)) break;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0xb);
  psVar2 = (short *)(iVar1 + 0x5410 + iVar4 * 2);
  puVar3 = (ushort *)(psVar2 + -1);
  iVar1 = __aeabi_idivmod((param_2 - *puVar3 & 0xffff) * 10,*psVar2 - *puVar3);
  return iVar1 + (iVar4 + -1) * 10 & 0xff;
}

// ===== 00005518 ChemDetect_Init

/* fuzzy 0.89 from 0x08004184 */

void ChemDetect_Init(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = DAT_000055a8;
  return;
}

// ===== 00005528 ChemDetect_Decide

void ChemDetect_Decide(int *param_1)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = __aeabi_uidivmod(((uint)(*param_1 * (param_1[2] - param_1[1])) >> 1) * 0x66,100);
  if ((uint)param_1[3] < uVar2) {
    uVar1 = 2;
  }
  else {
    uVar1 = 1;
  }
  *(undefined1 *)(param_1 + 5) = uVar1;
  return;
}

// ===== 00005552 ChemDetect_Update

/* fuzzy 0.91 from 0x080041be */

int ChemDetect_Update(int *param_1,uint param_2)

{
  if ((char)param_1[5] == '\0') {
    if (*(char *)((int)param_1 + 0x15) == '\0') {
      if (DAT_000055ac <= (int)param_2) {
        if ((int)param_2 < DAT_000055b0) {
          param_1[4] = param_2 + 0x96;
          param_1[1] = param_2;
          *(undefined1 *)((int)param_1 + 0x15) = 1;
        }
        else {
          *(undefined1 *)(param_1 + 5) = 1;
        }
      }
    }
    else {
      param_1[3] = (param_1[3] + param_2) - param_1[1];
      *param_1 = *param_1 + 1;
      if ((uint)param_1[4] <= param_2) {
        param_1[2] = param_2;
        ChemDetect_Decide(param_1);
      }
    }
  }
  return (int)(char)param_1[5];
}

// ===== 000055b4 nop_000055b4

/* compiler fragment; callers: __aeabi_uidivmod */

void nop_000055b4(void)

{
  return;
}

