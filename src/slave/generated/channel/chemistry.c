/*
 * generated/channel/chemistry.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08003f4c .. 0x08004104
 */
#include "ghidra_types.h"

// ===== 08003f4c Chem_GetCurrentStep

/* 4 selectable currents per chemistry */

undefined2 Chem_GetCurrentStep(int param_1,int param_2)

{
  if (9 < param_1) {
    return 0;
  }
  if (param_2 < 4) {
    return *(undefined2 *)(param_1 * 8 + 0x800401c + param_2 * 2);
  }
  return 0;
}

// ===== 08003f6a Chem_GetMaxVoltage

/* 4200,4350,4200,3650,4200,1900,1680,1550,1550,1550 mV */

undefined2 Chem_GetMaxVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_0800406c + param_1 * 2);
  }
  return 0;
}

// ===== 08003f7c Chem_GetCutoffVoltage

/* 2900,3300,3100,2900,2900,1300,900,900,900,900 mV */

undefined2 Chem_GetCutoffVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_08004080 + param_1 * 2);
  }
  return 0;
}

// ===== 08003f90 Chem_VoltageToPercent

/* 11-point open-circuit-voltage curves (LiHV, Li-ion, LiFePO4, NiZn, NiMH) */

uint Chem_VoltageToPercent(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  switch(param_1) {
  case 1:
    iVar1 = 0;
    break;
  case 2:
  case 4:
    iVar1 = 1;
    break;
  case 3:
    iVar1 = 2;
    break;
  case 5:
    iVar1 = 3;
    break;
  case 6:
  case 7:
  case 8:
  case 9:
    iVar1 = 4;
    break;
  default:
    goto switchD_08003f98_default;
  }
  if ((ushort)(&DAT_08004094)[iVar1 * 0xb] < param_2) {
    if (param_2 < *(ushort *)(iVar1 * 0x16 + 0x80040a8)) {
      uVar2 = 1;
      while ((uVar2 < 0xb && ((ushort)(&DAT_08004094)[iVar1 * 0xb + uVar2] <= param_2))) {
        uVar2 = uVar2 + 1 & 0xff;
      }
      uVar3 = (uint)(ushort)(&DAT_08004094)[iVar1 * 0xb + (uVar2 - 1)];
      uVar2 = (uVar2 - 1) * 10 +
              ((param_2 - uVar3 & 0xffff) * 10) /
              ((ushort)(&DAT_08004094)[iVar1 * 0xb + uVar2] - uVar3 & 0xffff) & 0xff;
    }
    else {
      uVar2 = 100;
    }
  }
  else {
switchD_08003f98_default:
    uVar2 = 0;
  }
  return uVar2;
}

