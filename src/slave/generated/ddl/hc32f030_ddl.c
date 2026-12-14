/*
 * ddl/hc32f030_ddl.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0000793c Bt_ClearAllIntFlag

/* bt.c line 154 */

undefined4 Bt_ClearAllIntFlag(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_0000799c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_000079a4,DAT_000079a0,0x9a);
  }
  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xfffffffe;
  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xfffffffb;
  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xffffffdf;
  *(uint *)(iVar1 + 0x14) = DAT_000079a8 & *(uint *)(iVar1 + 0x14);
  *(uint *)(iVar1 + 0x14) = DAT_000079d8 & *(uint *)(iVar1 + 0x14);
  *(uint *)(iVar1 + 0x14) = DAT_000079dc & *(uint *)(iVar1 + 0x14);
  *(uint *)(iVar1 + 0x14) = DAT_000079e0 & *(uint *)(iVar1 + 0x14);
  return 0;
}

// ===== 000079ac Bt_IrqDispatch

/* bt.c */

undefined4 Bt_IrqDispatch(uint param_1)

{
  code *pcVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    pcVar1 = (code *)*DAT_000079e4;
  }
  else if (param_1 == 2) {
    pcVar1 = (code *)DAT_000079e4[2];
  }
  else if (param_1 < 2) {
    pcVar1 = (code *)DAT_000079e4[1];
  }
  else {
    if (param_1 != 3) {
      return unaff_r7;
    }
    pcVar1 = (code *)DAT_000079e4[3];
  }
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)();
  }
  return unaff_r7;
}

// ===== 000079fc Bt_Mode23_Init

/* BT units 0..2 (TIM0..2) PWM mode */

undefined8 Bt_Mode23_Init(byte param_1,char *param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint *puVar4;
  uint local_20;
  
  uVar3 = DAT_00007cac;
  puVar2 = DAT_00007ca8;
  uVar1 = local_20 >> 8;
  local_20 = local_20 & 0xffffff00;
  if (param_1 == 0) {
LAB_00007a38:
    puVar4 = DAT_00007cb8;
    if (param_1 == 0) {
      *DAT_00007cb8 = ((int)*param_2 & 3U) << 0xc | DAT_00007d04 & *DAT_00007cb8;
      *puVar4 = ((int)param_2[2] & 7U) << 4 | *puVar4 & 0xffffff8f;
      *puVar4 = ((int)param_2[3] & 1U) << 2 | *puVar4 & 0xfffffffb;
      *puVar4 = ((int)param_2[4] & 1U) << 1 | *puVar4 & 0xfffffffd;
      *puVar4 = ((int)param_2[5] & 1U) << 3 | *puVar4 & 0xfffffff7;
      *puVar4 = (uint)(byte)param_2[6] << 0xe & (uint)puVar4 >> 0x10 | DAT_00007d3c & *puVar4;
      *puVar4 = (uint)(byte)param_2[7] << 0x11 & (uint)puVar4 >> 0xd | DAT_00007d98 & *puVar4;
      *puVar4 = ((int)param_2[1] & 1U) << 0x1b | uVar3 & *puVar4;
      *puVar2 = *(undefined4 *)(param_2 + 8);
      goto LAB_000079e8;
    }
LAB_00007a44:
    puVar4 = DAT_00007d44;
    if (param_1 == 2) {
      *DAT_00007d44 = ((int)*param_2 & 3U) << 0xc | DAT_00007d04 & *DAT_00007d44;
      *puVar4 = ((int)param_2[2] & 7U) << 4 | *puVar4 & 0xffffff8f;
      *puVar4 = ((int)param_2[3] & 1U) << 2 | *puVar4 & 0xfffffffb;
      *puVar4 = ((int)param_2[4] & 1U) << 1 | *puVar4 & 0xfffffffd;
      *puVar4 = ((int)param_2[5] & 1U) << 3 | *puVar4 & 0xfffffff7;
      *puVar4 = (uint)(byte)param_2[6] << 0xe & (uint)puVar4 >> 0x10 | DAT_00007d3c & *puVar4;
      *puVar4 = (uint)(byte)param_2[7] << 0x11 & (uint)puVar4 >> 0xd | DAT_00007d98 & *puVar4;
      *puVar4 = ((int)param_2[1] & 1U) << 0x1b | uVar3 & *puVar4;
      puVar2[2] = *(undefined4 *)(param_2 + 0x10);
      goto LAB_000079e8;
    }
    if (1 < param_1) {
      local_20 = CONCAT31((int3)uVar1,1);
      goto LAB_000079e8;
    }
  }
  else if (param_1 != 1) {
    if (param_1 != 2) {
      DDL_AssertHook(DAT_00007cb4,DAT_00007cb0,0x3d8);
      goto LAB_00007a38;
    }
    goto LAB_00007a44;
  }
  puVar4 = DAT_00007d40;
  *DAT_00007d40 = ((int)*param_2 & 3U) << 0xc | DAT_00007d04 & *DAT_00007d40;
  *puVar4 = ((int)param_2[2] & 7U) << 4 | *puVar4 & 0xffffff8f;
  *puVar4 = ((int)param_2[3] & 1U) << 2 | *puVar4 & 0xfffffffb;
  *puVar4 = ((int)param_2[4] & 1U) << 1 | *puVar4 & 0xfffffffd;
  *puVar4 = ((int)param_2[5] & 1U) << 3 | *puVar4 & 0xfffffff7;
  *puVar4 = (uint)(byte)param_2[6] << 0xe & (uint)puVar4 >> 0x10 | DAT_00007d3c & *puVar4;
  *puVar4 = (uint)(byte)param_2[7] << 0x11 & (uint)puVar4 >> 0xd | DAT_00007d98 & *puVar4;
  *puVar4 = ((int)param_2[1] & 1U) << 0x1b | uVar3 & *puVar4;
  puVar2[1] = *(undefined4 *)(param_2 + 0xc);
LAB_000079e8:
  return CONCAT44(local_20,(int)(char)local_20);
}

// ===== 00007c34 Bt_M23_EnPWM_Output

/* bt.c line 1056 */

undefined4 Bt_M23_EnPWM_Output(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007cb4,DAT_00007cb0,0x420);
  }
  *(uint *)(iVar1 + 0x30) = (param_2 & 1) << 0xc | DAT_00007da0 & *(uint *)(iVar1 + 0x30);
  *(uint *)(iVar1 + 0x30) = (param_3 & 1) << 0xb | DAT_00007da8 & *(uint *)(iVar1 + 0x30);
  return 0;
}

// ===== 00007c84 Bt_M23_Run

/* bt.c */

undefined4 Bt_M23_Run(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007cb4,DAT_00007cb0,DAT_00007da4);
  }
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 1;
  return 0;
}

// ===== 00007cbc Bt_M23_ARRSet

/* bt.c line 1120 */

undefined4 Bt_M23_ARRSet(int param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_1 * 0x100 + DAT_00007d9c);
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007dac,0x460);
  }
  *puVar1 = *puVar1 & 0xffff0000 | param_2;
  puVar1[3] = (param_3 & 1) << 7 | puVar1[3] & 0xffffff7f;
  return 0;
}

// ===== 00007d08 Bt_M23_Cnt16Set

/* bt.c */

longlong Bt_M23_Cnt16Set(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007dac,DAT_00007db0);
  }
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xffff0000 | param_2;
  return (ulonglong)param_4 << 0x20;
}

// ===== 00007d48 Bt_M23_CCR_Set

/* bt.c line 1184 (PWM compare value) */

undefined8 Bt_M23_CCR_Set(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007dac,0x4a0);
  }
  if (param_2 == 0) {
    *(uint *)(iVar1 + 0x3c) = param_3 | DAT_00007e88 & *(uint *)(iVar1 + 0x3c);
  }
  else if (param_2 == 1) {
    *(uint *)(iVar1 + 0x40) = param_3 | DAT_00007e88 & *(uint *)(iVar1 + 0x40);
  }
  else {
    uVar2 = 1;
  }
  return CONCAT44(param_4,uVar2);
}

// ===== 00007db4 Bt_M23_PortOutput_Cfg

/* bt.c */

longlong Bt_M23_PortOutput_Cfg(int param_1,int param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007e8c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007e94,DAT_00007e90);
  }
  *(uint *)(iVar1 + 0x24) = *(uint *)(iVar1 + 0x24) & 0xffffffef;
  *(uint *)(iVar1 + 0x1c) = (int)*(char *)(param_2 + 1) & 7U | *(uint *)(iVar1 + 0x1c) & 0xfffffff8;
  *(uint *)(iVar1 + 0x1c) =
       ((int)*(char *)(param_2 + 2) & 1U) << 3 | *(uint *)(iVar1 + 0x1c) & 0xfffffff7;
  *(uint *)(iVar1 + 0x24) = (*(byte *)(param_2 + 3) & 1) << 6 | *(uint *)(iVar1 + 0x24) & 0xffffffbf
  ;
  *(uint *)(iVar1 + 0xc) =
       ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_00007e98 & *(uint *)(iVar1 + 0xc);
  *(uint *)(iVar1 + 0x24) = *(uint *)(iVar1 + 0x24) & 0xffffffdf;
  *(uint *)(iVar1 + 0x1c) =
       ((int)*(char *)(param_2 + 6) & 7U) << 4 | *(uint *)(iVar1 + 0x1c) & 0xffffff8f;
  *(uint *)(iVar1 + 0x1c) =
       ((int)*(char *)(param_2 + 7) & 1U) << 7 | *(uint *)(iVar1 + 0x1c) & 0xffffff7f;
  *(uint *)(iVar1 + 0x24) = (*(byte *)(param_2 + 8) & 1) << 7 | *(uint *)(iVar1 + 0x24) & 0xffffff7f
  ;
  *(uint *)(iVar1 + 0x24) =
       ((int)*(char *)(param_2 + 9) & 3U) << 0xc | DAT_00007ed0 & *(uint *)(iVar1 + 0x24);
  return (ulonglong)param_4 << 0x20;
}

// ===== 00007e9c Bt_M23_SetDeadTime

/* (inferred) */

longlong Bt_M23_SetDeadTime(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007ed4;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007edc,DAT_00007ed8,DAT_00007ee0);
  }
  *(uint *)(iVar1 + 0x34) = param_2 | *(uint *)(iVar1 + 0x34) & 0xffffff00;
  return (ulonglong)param_4 << 0x20;
}

// ===== 00007ee4 Tim3_ClearIntFlags

/* TIM3 0x40005814 */

undefined4 Tim3_ClearIntFlags(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00007f60;
  *DAT_00007f60 = *DAT_00007f60 & 0xfffffffe;
  *puVar1 = *puVar1 & 0xfffffffb;
  *puVar1 = *puVar1 & 0xfffffff7;
  *puVar1 = *puVar1 & 0xffffffef;
  *puVar1 = *puVar1 & 0xffffffdf;
  *puVar1 = *puVar1 & 0xffffffbf;
  *puVar1 = *puVar1 & 0xffffff7f;
  *puVar1 = DAT_00007f64 & *puVar1;
  *puVar1 = DAT_00007f68 & *puVar1;
  *puVar1 = DAT_00007f6c & *puVar1;
  *puVar1 = DAT_00007f70 & *puVar1;
  *puVar1 = DAT_00007f74 & *puVar1;
  *puVar1 = DAT_00007f78 & *puVar1;
  *puVar1 = DAT_00007f7c & *puVar1;
  *puVar1 = DAT_00007f80 & *puVar1;
  return 0;
}

// ===== 00007f84 frag_00007f84

/* compiler fragment; callers:  */

undefined4 frag_00007f84(void)

{
  *DAT_0000810c = *DAT_0000810c | 1;
  return 0;
}

// ===== 00007f92 frag_00007f92

/* compiler fragment; callers:  */

undefined4 frag_00007f92(uint param_1)

{
  *DAT_00008110 = *DAT_00008110 & 0xffff0000 | param_1;
  return 0;
}

// ===== 00007fa2 Tim3_Mode23_Init

/* TIM3 M23CR 0x4000580C */

undefined4 Tim3_Mode23_Init(char *param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0000810c;
  *DAT_0000810c = ((int)*param_1 & 3U) << 0xc | DAT_00008118 & *DAT_0000810c;
  *puVar1 = ((int)param_1[2] & 7U) << 4 | *puVar1 & 0xffffff8f;
  *puVar1 = ((int)param_1[3] & 1U) << 2 | *puVar1 & 0xfffffffb;
  *puVar1 = ((int)param_1[4] & 1U) << 1 | *puVar1 & 0xfffffffd;
  *puVar1 = ((int)param_1[5] & 1U) << 3 | *puVar1 & 0xfffffff7;
  *puVar1 = (uint)(byte)param_1[6] << 0xe & (uint)puVar1 >> 0x10 | DAT_00008104 & *puVar1;
  *puVar1 = ((byte)param_1[7] & 1) << 0x11 | DAT_0000811c & *puVar1;
  *puVar1 = ((int)param_1[1] & 1U) << 0x1b | DAT_00008120 & *puVar1;
  *DAT_00008124 = *(undefined4 *)(param_1 + 8);
  return 0;
}

// ===== 0000804a Tim3_M23_EnPWM_Output

/* TIM3 0x40005830 bits 11/12 (inferred) */

undefined4 Tim3_M23_EnPWM_Output(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_00008074;
  *DAT_00008074 = param_1 << 0xc & (uint)DAT_00008074 >> 0x12 | DAT_00008108 & *DAT_00008074;
  *puVar1 = param_2 << 0xb & (uint)puVar1 >> 0x13 | DAT_00008100 & *puVar1;
  return 0;
}

// ===== 00008078 Tim3_M23_Run

/* TIM3 M23CR.CTEN */

undefined4 Tim3_M23_Run(void)

{
  *DAT_0000810c = *DAT_0000810c | 1;
  return 0;
}

// ===== 0000807a Tim3_M23_ARRSet

/* TIM3 ARR 0x40005800, buffer bit (inferred) */

undefined4 Tim3_M23_ARRSet(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_000080fc;
  *DAT_000080fc = *DAT_000080fc & 0xffff0000 | param_1;
  puVar1[3] = (param_2 & 1) << 7 | puVar1[3] & 0xffffff7f;
  return 0;
}

// ===== 00008098 Tim3_M23_Cnt16Set

/* TIM3 CNT 0x40005804 */

undefined4 Tim3_M23_Cnt16Set(uint param_1)

{
  *DAT_00008110 = *DAT_00008110 & 0xffff0000 | param_1;
  return 0;
}

// ===== 0000809a Tim3_M23_CCR_Set

/* TIM3 CCR0A..CCR2B at 0x4000583C */

undefined4 Tim3_M23_CCR_Set(int param_1,uint param_2)

{
  if (param_1 == 0) {
    *DAT_00008114 = param_2 | DAT_00008128 & *DAT_00008114;
    return 0;
  }
  if (param_1 == 1) {
    DAT_00008114[1] = param_2 | DAT_00008128 & DAT_00008114[1];
    return 0;
  }
  if (param_1 == 2) {
    DAT_00008114[2] = param_2 | DAT_00008128 & DAT_00008114[2];
    return 0;
  }
  if (param_1 == 3) {
    DAT_00008114[3] = param_2 | DAT_00008128 & DAT_00008114[3];
    return 0;
  }
  if (param_1 == 4) {
    DAT_00008114[4] = param_2 | DAT_00008128 & DAT_00008114[4];
    return 0;
  }
  if (param_1 == 5) {
    DAT_00008114[5] = param_2 | DAT_00008128 & DAT_00008114[5];
    return 0;
  }
  return 1;
}

// ===== 0000812c Tim3_M23_PortOutput_Cfg

/* (inferred) */

undefined8 Tim3_M23_PortOutput_Cfg(uint param_1,int param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  uint local_18;
  
  puVar2 = DAT_0000839c;
  uVar1 = DAT_00008398;
  local_18 = param_4 & 0xffffff00;
  if (param_1 == 0) {
    DAT_0000839c[6] = DAT_0000839c[6] & 0xffffffef;
    puVar2[4] = *(byte *)(param_2 + 1) & 7 | puVar2[4] & 0xfffffff8;
    puVar2[4] = ((int)*(char *)(param_2 + 2) & 1U) << 3 | puVar2[4] & 0xfffffff7;
    puVar2[6] = (*(byte *)(param_2 + 3) & 1) << 6 | puVar2[6] & 0xffffffbf;
    *puVar2 = ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_000083a0 & *puVar2;
    puVar2[6] = puVar2[6] & 0xffffffdf;
    puVar2[4] = ((int)*(char *)(param_2 + 6) & 7U) << 4 | puVar2[4] & 0xffffff8f;
    puVar2[4] = ((int)*(char *)(param_2 + 7) & 1U) << 7 | puVar2[4] & 0xffffff7f;
    puVar2[6] = (*(byte *)(param_2 + 8) & 1) << 7 | puVar2[6] & 0xffffff7f;
    puVar2[6] = ((int)*(char *)(param_2 + 9) & 3U) << 0xc | uVar1 & puVar2[6];
  }
  else if (param_1 == 2) {
    DAT_0000839c[8] = DAT_0000839c[8] & 0xffffffef;
    puVar2[4] = ((int)*(char *)(param_2 + 1) & 7U) << 0x10 | DAT_000083ac & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 2) & 1U) << 0x13 | DAT_000083b0 & puVar2[4];
    puVar2[8] = (*(byte *)(param_2 + 3) & 1) << 6 | puVar2[8] & 0xffffffbf;
    *puVar2 = ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_000083a0 & *puVar2;
    puVar2[8] = puVar2[8] & 0xffffffdf;
    puVar2[4] = ((int)*(char *)(param_2 + 6) & 7U) << 0x14 | DAT_000083b4 & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 7) & 1U) << 0x17 | DAT_000083b8 & puVar2[4];
    puVar2[8] = (*(byte *)(param_2 + 8) & 1) << 7 | puVar2[8] & 0xffffff7f;
    puVar2[8] = ((int)*(char *)(param_2 + 9) & 3U) << 0xc | uVar1 & puVar2[8];
  }
  else if (param_1 < 2) {
    DAT_0000839c[7] = DAT_0000839c[7] & 0xffffffef;
    puVar2[4] = ((int)*(char *)(param_2 + 1) & 7U) << 8 | DAT_00008394 & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 2) & 1U) << 0xb | DAT_000083a4 & puVar2[4];
    puVar2[7] = (*(byte *)(param_2 + 3) & 1) << 6 | puVar2[7] & 0xffffffbf;
    *puVar2 = ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_000083a0 & *puVar2;
    puVar2[7] = puVar2[7] & 0xffffffdf;
    puVar2[4] = ((int)*(char *)(param_2 + 6) & 7U) << 0xc | DAT_000083a8 & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 7) & 1U) << 0xf | DAT_00008390 & puVar2[4];
    puVar2[7] = (*(byte *)(param_2 + 8) & 1) << 7 | puVar2[7] & 0xffffff7f;
    puVar2[7] = ((int)*(char *)(param_2 + 9) & 3U) << 0xc | uVar1 & puVar2[7];
  }
  else {
    local_18 = CONCAT31((int3)(param_4 >> 8),1);
  }
  return CONCAT44(local_18,(int)(char)local_18);
}

// ===== 000083bc Tim3_M23_SetDeadTime

/* TIM3 0x40005834 low byte (inferred) */

undefined4 Tim3_M23_SetDeadTime(uint param_1)

{
  *DAT_000083d0 = param_1 | *DAT_000083d0 & 0xffffff00;
  return 0;
}

// ===== 000083d4 Adt_ConfigPwm_frag_000083d4

/* compiler fragment */

void Adt_ConfigPwm_frag_000083d4(uint param_1)

{
  if (-1 < (int)param_1) {
    *DAT_000084f4 = 1 << (param_1 & 0x1f);
  }
  return;
}

// ===== 000083e6 NVIC_SetPriority

/* CMSIS */

void NVIC_SetPriority(uint param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (param_1 & 3) << 3;
  if ((int)param_1 < 0) {
    param_1 = (param_1 & 0xf) - 8;
    iVar3 = DAT_000084fc;
  }
  else {
    iVar3 = DAT_000084f8;
  }
  puVar1 = (uint *)(iVar3 + (param_1 & 0xfffffffc));
  *puVar1 = ((param_2 & 3) << 6) << iVar2 | ~(0xff << iVar2) & *puVar1;
  return;
}

// ===== 0000841a Adt_IrqChannel

/* advanced timers TIM4..6 */

void Adt_IrqChannel(char param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint *puVar3;
  
  iVar1 = (uint)(byte)(param_1 - 4) * 0x400 + DAT_00008500;
  puVar2 = (undefined4 *)(DAT_00008504 + (uint)(byte)(param_1 - 4) * 0x40);
  puVar3 = (uint *)(iVar1 + 0x100);
  if ((*puVar3 & 1) != 0) {
    if ((code *)*puVar2 != (code *)0x0) {
      (*(code *)*puVar2)();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffffe;
  }
  if ((*puVar3 >> 1 & 1) != 0) {
    if ((code *)puVar2[1] != (code *)0x0) {
      (*(code *)puVar2[1])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffffd;
  }
  if ((*puVar3 >> 2 & 1) != 0) {
    if ((code *)puVar2[2] != (code *)0x0) {
      (*(code *)puVar2[2])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffffb;
  }
  if ((*puVar3 >> 3 & 1) != 0) {
    if ((code *)puVar2[3] != (code *)0x0) {
      (*(code *)puVar2[3])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffff7;
  }
  if ((*puVar3 >> 6 & 1) != 0) {
    if ((code *)puVar2[6] != (code *)0x0) {
      (*(code *)puVar2[6])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xffffffbf;
  }
  if ((*puVar3 >> 7 & 1) != 0) {
    if ((code *)puVar2[7] != (code *)0x0) {
      (*(code *)puVar2[7])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xffffff7f;
  }
  if ((*puVar3 >> 8 & 1) != 0) {
    if ((code *)puVar2[8] != (code *)0x0) {
      (*(code *)puVar2[8])();
    }
    *(undefined4 *)(iVar1 + 0x104) = DAT_00008508;
  }
  if ((*puVar3 >> 0xe & 1) != 0) {
    if ((code *)puVar2[0xe] != (code *)0x0) {
      (*(code *)puVar2[0xe])();
    }
    *(undefined4 *)(iVar1 + 0x104) = DAT_0000850c;
  }
  if ((*puVar3 >> 0xf & 1) != 0) {
    if ((code *)puVar2[0xf] != (code *)0x0) {
      (*(code *)puVar2[0xf])();
    }
    *(undefined4 *)(iVar1 + 0x104) = DAT_00008510;
  }
  return;
}

// ===== 00008514 Adt_CHxXPortCfg

/* per-channel output config (inferred) */

undefined4 Adt_CHxXPortCfg(int param_1,int param_2,char *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = param_1 * 0x400 + DAT_000086f0;
  if ((2 < param_1) || (param_3 == (char *)0x0)) {
    return 4;
  }
  if (param_2 == 0) {
    *(uint *)(iVar3 + 0x58) = (int)*param_3 & 1U | *(uint *)(iVar3 + 0x58) & 0xfffffffe;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[5] & 1U) << 1 | *(uint *)(iVar3 + 0x58) & 0xfffffffd;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[6] & 1U) << 2 | *(uint *)(iVar3 + 0x58) & 0xfffffffb;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[4] & 1U) << 3 | *(uint *)(iVar3 + 0x58) & 0xfffffff7;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[3] & 3U) << 4 | *(uint *)(iVar3 + 0x58) & 0xffffffcf;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[2] & 3U) << 6 | *(uint *)(iVar3 + 0x58) & 0xffffff3f;
    *(uint *)(iVar3 + 0x58) = ((byte)param_3[1] & 1) << 8 | DAT_000086f4 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) = ((int)param_3[8] & 3U) << 9 | DAT_000086f8 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) = ((int)param_3[7] & 3U) << 0xb | DAT_000086fc & *(uint *)(iVar3 + 0x58)
    ;
    *(uint *)(iVar3 + 0x68) = (byte)param_3[9] & 1 | *(uint *)(iVar3 + 0x68) & 0xfffffffe;
    uVar4 = *(uint *)(iVar3 + 0x68) & 0xfffffff9;
    uVar1 = (int)param_3[10] << 1;
    uVar2 = 6;
  }
  else {
    if (param_2 != 1) {
      return 4;
    }
    uVar4 = DAT_000086f0 >> 0xe;
    *(uint *)(iVar3 + 0x58) = (int)*param_3 << 0x10 & uVar4 | DAT_00008700 & *(uint *)(iVar3 + 0x58)
    ;
    *(uint *)(iVar3 + 0x58) =
         (int)param_3[5] << 0x11 & uVar4 << 1 | DAT_00008704 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         (int)param_3[6] << 0x12 & uVar4 << 2 | DAT_00008708 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         (int)param_3[4] << 0x13 & uVar4 << 3 | DAT_0000870c & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[3] & 3U) << 0x14 | DAT_00008710 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[2] & 3U) << 0x16 | DAT_00008714 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((byte)param_3[1] & 1) << 0x18 | DAT_000086e8 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[8] & 3U) << 0x19 | DAT_000086ec & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[7] & 3U) << 0x1b | DAT_000087c4 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x68) = ((byte)param_3[9] & 1) << 4 | *(uint *)(iVar3 + 0x68) & 0xffffffef;
    uVar4 = *(uint *)(iVar3 + 0x68) & 0xffffff9f;
    uVar1 = (int)param_3[10] << 5;
    uVar2 = 0x60;
  }
  *(uint *)(iVar3 + 0x68) = uVar2 & uVar1 | uVar4;
  return 0;
}

// ===== 00008718 Adt_Init

/* ADT units 0..2 (TIM4..6), count mode */

undefined4 Adt_Init(int param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = param_1 * 0x400 + DAT_000087dc;
  if (((2 < param_1) || (param_2 == (char *)0x0)) || (5 < *param_2)) {
    return 4;
  }
  *(uint *)(iVar2 + 0x50) = ((int)*param_2 & 7U) << 1 | *(uint *)(iVar2 + 0x50) & 0xfffffff1;
  *(uint *)(iVar2 + 0x50) = ((int)param_2[1] & 1U) << 8 | DAT_000087e0 & *(uint *)(iVar2 + 0x50);
  *(uint *)(iVar2 + 0x50) = ((int)param_2[2] & 7U) << 4 | *(uint *)(iVar2 + 0x50) & 0xffffff8f;
  iVar2 = 0;
  do {
    *(undefined4 *)(DAT_00008818 + param_1 * 0x40 + iVar2 * 4) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  cVar1 = (char)param_1 + '\x12';
  Adt_ConfigPwm_frag_000083d4((int)cVar1);
  uVar3 = (uint)cVar1;
  if (-1 < (int)uVar3) {
    *DAT_0000881c = 1 << (uVar3 & 0x1f);
  }
  NVIC_SetPriority(uVar3,3);
  return 0;
}

// ===== 000087a8 Adt_StartCount

undefined4 Adt_StartCount(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x400 + DAT_000087dc;
  if (param_1 < 3) {
    *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 1;
    return 0;
  }
  return 4;
}

// ===== 000087c8 Adt_SetPeriod

/* compiler fragment; callers: PowerHw_PwmInit */

undefined4 Adt_SetPeriod(int param_1,undefined4 param_2)

{
  if (param_1 < 3) {
    *(undefined4 *)(param_1 * 0x400 + DAT_00008820 + 4) = param_2;
    return 0;
  }
  return 4;
}

// ===== 000087e4 Adt_SetCompareValue

undefined4 Adt_SetCompareValue(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = param_1 * 0x400 + DAT_00008820;
  if (2 < param_1) {
    return 4;
  }
  if (param_2 == 0) {
    *(undefined4 *)(iVar1 + 0x10) = param_3;
  }
  else if (param_2 == 1) {
    *(undefined4 *)(iVar1 + 0x14) = param_3;
  }
  else if (param_2 == 2) {
    *(undefined4 *)(iVar1 + 0x18) = param_3;
  }
  else {
    if (param_2 != 3) {
      return 4;
    }
    *(undefined4 *)(iVar1 + 0x1c) = param_3;
  }
  return 0;
}

// ===== 0000885c Sysctrl_ClkSourceEnable

undefined4 Sysctrl_ClkSourceEnable(uint param_1,int param_2)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  
  puVar1 = DAT_00008abc;
  uVar3 = 0;
  DAT_00008abc[2] = DAT_00008ac0;
  puVar1[2] = DAT_00008ac4;
  puVar2 = DAT_00008adc;
  uVar4 = (uint)(param_2 != 0);
  if (param_1 == 0) {
    *puVar1 = uVar4 | *puVar1 & 0xfffffffe;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[3] >> 0xb & 1) == 0);
    }
  }
  else if (param_1 == 2) {
    *puVar1 = uVar4 << 2 | *puVar1 & 0xfffffffb;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[5] >> 0xc & 1) == 0);
    }
  }
  else if (param_1 < 2) {
    DAT_00008adc[0x10] = DAT_00008adc[0x10] | 1;
    puVar2[0x10] = puVar2[0x10] | 2;
    *puVar1 = uVar4 << 1 | *puVar1 & 0xfffffffd;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[4] >> 6 & 1) == 0);
    }
  }
  else if (param_1 == 4) {
    *puVar1 = uVar4 << 4 | *puVar1 & 0xffffffef;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[0xf] >> 0x12 & 1) == 0);
    }
  }
  else if (param_1 < 4) {
    *DAT_00008adc = (uint)puVar1 >> 0x10 | *DAT_00008adc;
    *puVar2 = (uint)puVar1 >> 0xf | *puVar2;
    *puVar1 = uVar4 << 3 | *puVar1 & 0xfffffff7;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[6] >> 6 & 1) == 0);
    }
  }
  else {
    uVar3 = 4;
  }
  return uVar3;
}

// ===== 0000892a Sysctrl_ClkInit_frag_0000892a

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_0000892a(uint param_1)

{
  *DAT_00008b8c = param_1 & 3 | *DAT_00008b8c & 0xfffffffc;
  return 0;
}

// ===== 0000893e Sysctrl_SetDivider

undefined4 Sysctrl_SetDivider(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_00008b90;
  *DAT_00008b90 = (param_1 & 3) << 2 | *DAT_00008b90 & 0xfffffff3;
  *puVar1 = param_2 & 3 | *puVar1 & 0xfffffffc;
  return 0;
}

// ===== 00008962 Sysctrl_ClkInit_frag_00008962

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008962(uint param_1)

{
  *DAT_00008b8c = (param_1 & 3) << 4 | *DAT_00008b8c & 0xffffffcf;
  return 0;
}

// ===== 00008966 Sysctrl_ClkInit_frag_00008966

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008966(uint param_1)

{
  *DAT_00008b94 = (param_1 & 3) << 10 | DAT_00008b98 & *DAT_00008b94;
  return 0;
}

// ===== 00008976 Sysctrl_ClkInit_frag_00008976

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008976(uint param_1)

{
  *DAT_00008b90 = (param_1 & 3) << 4 | *DAT_00008b90 & 0xffffffcf;
  return 0;
}

// ===== 0000898a Sysctrl_ClkInit_frag_0000898a

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_0000898a(uint param_1)

{
  *DAT_00008b9c = (param_1 & 7) << 0xf | DAT_00008ba0 & *DAT_00008b9c;
  return 0;
}

// ===== 000089a2 Sysctrl_SysClkSwitch

longlong Sysctrl_SysClkSwitch(uint param_1)

{
  uint *puVar1;
  uint unaff_r7;
  
  puVar1 = DAT_00008abc;
  DAT_00008abc[2] = DAT_00008ac0;
  puVar1[2] = DAT_00008ac4;
  *puVar1 = (param_1 & 7) << 5 | *puVar1 & 0xffffff1f;
  Sysctrl_frag_0000a268();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 000089c4 Sysctrl_GetHClkFreq

uint Sysctrl_GetHClkFreq(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  uVar2 = (*DAT_00008abc & 0xff) >> 5;
  if (uVar2 == 0) {
    if ((DAT_00008abc[3] & DAT_00008bb4) == (uint)*DAT_00008ba4) {
      uVar1 = DAT_00008bb0;
    }
    else if ((DAT_00008abc[3] & DAT_00008bb4) == (uint)DAT_00008ba4[1]) {
      uVar1 = DAT_00008bac;
    }
    else if ((DAT_00008abc[3] & DAT_00008bb4) == (uint)DAT_00008ba4[2]) {
      uVar1 = DAT_00008ba8;
    }
    else if ((DAT_00008bb4 & DAT_00008abc[3]) == (uint)DAT_00008ba4[3]) {
      uVar1 = DAT_00008ba8 >> 1;
    }
    else {
      uVar1 = DAT_00008ba8 >> 2;
    }
    goto LAB_00008aae;
  }
  if (uVar2 == 2) {
    if ((uint)DAT_00008ba4[0x10] == (DAT_00008abc[5] & 0x3ff)) {
      uVar1 = 0x9600;
      goto LAB_00008aae;
    }
  }
  else {
    if (uVar2 < 2) {
      uVar1 = DAT_00008ba8 << 1;
      goto LAB_00008aae;
    }
    if (uVar2 == 4) {
      if ((DAT_00008abc[0xf] & 3) == 3) {
        if ((uint)*DAT_00008ba4 == (DAT_00008abc[3] & DAT_00008bb4)) {
          uVar1 = DAT_00008bb0;
        }
        else if ((uint)DAT_00008ba4[1] == (DAT_00008abc[3] & DAT_00008bb4)) {
          uVar1 = DAT_00008bac;
        }
        else if ((uint)DAT_00008ba4[2] == (DAT_00008abc[3] & DAT_00008bb4)) {
          uVar1 = DAT_00008ba8;
        }
        else if ((uint)DAT_00008ba4[3] == (DAT_00008bb4 & DAT_00008abc[3])) {
          uVar1 = DAT_00008c9c;
        }
        else {
          uVar1 = DAT_00008cd4;
        }
      }
      else {
        uVar1 = DAT_00008ba8 << 1;
      }
      uVar1 = ((DAT_00008abc[0xf] & 0x1ff) >> 5) * uVar1;
      goto LAB_00008aae;
    }
    if (3 < uVar2) goto LAB_00008aae;
  }
  uVar1 = (uint)DAT_00008abc >> 0xf;
LAB_00008aae:
  return uVar1 >> ((*DAT_00008abc & 0x7ff) >> 8);
}

// ===== 00008ae0 Sysctrl_ClkInit

undefined8 Sysctrl_ClkInit(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  bVar1 = *param_1;
  if (bVar1 != 0) {
    if (bVar1 == 2) {
      Sysctrl_ClkInit_frag_00008966(3);
    }
    else if (bVar1 < 2) {
      Sysctrl_ClkInit_frag_0000892a(3);
      Sysctrl_ClkInit_frag_00008962(3);
    }
    else if (bVar1 == 4) {
      Sysctrl_ClkInit_frag_0000898a(7);
    }
    else if (bVar1 < 4) {
      Sysctrl_SetDivider(3,3);
      Sysctrl_ClkInit_frag_00008976(3);
    }
    else {
      uVar2 = 4;
    }
  }
  Sysctrl_ClkSourceEnable((int)(char)*param_1,1);
  Sysctrl_SysClkSwitch((int)(char)*param_1);
  Sysctrl_ClkInit_frag_00008c82((int)(char)param_1[1]);
  Sysctrl_ClkInit_frag_00008ca0((int)(char)param_1[2]);
  return CONCAT44(param_4,uVar2);
}

// ===== 00008b52 Sysctrl_GetTrim

undefined4 Sysctrl_GetTrim(uint param_1)

{
  uint uVar1;
  
  if (param_1 == 0) {
    uVar1 = (uint)DAT_00008ce4[4];
  }
  else if (param_1 == 2) {
    uVar1 = (uint)DAT_00008ce4[2];
  }
  else if (param_1 < 2) {
    uVar1 = (uint)DAT_00008ce4[3];
  }
  else if (param_1 == 4) {
    uVar1 = (uint)*DAT_00008ce4;
  }
  else {
    if (3 < param_1) {
      return 4;
    }
    uVar1 = (uint)DAT_00008ce4[1];
  }
  *DAT_00008ce0 = DAT_00008bb4 & uVar1 | DAT_00008cdc & *DAT_00008ce0;
  return 0;
}

// ===== 00008bb8 Sysctrl_SetPLL

undefined4 Sysctrl_SetPLL(char *param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00008ce0;
  if (param_1[2] == '\x03') {
    if ((((((uint)*DAT_00008ce4 == (*DAT_00008ce0 & DAT_00008ce8)) && ('\x02' < param_1[3])) ||
         (((uint)DAT_00008ce4[1] == (*DAT_00008ce0 & DAT_00008ce8) && ('\x02' < param_1[3])))) ||
        (((uint)DAT_00008ce4[2] == (*DAT_00008ce0 & DAT_00008ce8) && ('\x03' < param_1[3])))) ||
       (((uint)DAT_00008ce4[3] == (DAT_00008ce8 & *DAT_00008ce0) && ('\x06' < param_1[3])))) {
      return 6;
    }
  }
  else if (DAT_00008cf8 <= (uint)(DAT_00008cf4 * param_1[3])) {
    return 6;
  }
  DAT_00008ce0[0xc] = ((int)*param_1 & 3U) << 0xd | DAT_00008cec & DAT_00008ce0[0xc];
  puVar1[0xc] = ((int)param_1[1] & 7U) << 2 | puVar1[0xc] & 0xffffffe3;
  puVar1[0xc] = ((int)param_1[3] & 0xfU) << 5 | DAT_00008cf0 & puVar1[0xc];
  puVar1[0xc] = (byte)param_1[2] & 3 | puVar1[0xc] & 0xfffffffc;
  return 0;
}

// ===== 00008c82 Sysctrl_ClkInit_frag_00008c82

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008c82(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00008cd8;
  DAT_00008cd8[2] = DAT_00008cfc;
  puVar1[2] = DAT_00008d00;
  *puVar1 = (param_1 & 7) << 8 | DAT_00008d04 & *puVar1;
  return 0;
}

// ===== 00008ca0 Sysctrl_ClkInit_frag_00008ca0

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008ca0(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00008cd8;
  DAT_00008cd8[2] = DAT_00008cfc;
  puVar1[2] = DAT_00008d00;
  *puVar1 = (param_1 & 3) << 0xb | DAT_00008d08 & *puVar1;
  return 0;
}

// ===== 00008cb8 Sysctrl_SetPeripheralGate

undefined4 Sysctrl_SetPeripheralGate(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 1 << (param_1 & 0xff);
  if (param_2 == 0) {
    *DAT_00008d0c = *DAT_00008d0c & ~uVar1;
  }
  else {
    *DAT_00008d0c = uVar1 | *DAT_00008d0c;
  }
  return 0;
}

// ===== 00008d10 Gpio_Init

undefined4 Gpio_Init(int param_1,uint param_2,char *param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  *(undefined4 *)(param_1 + param_2 * 4 + DAT_00008e08) = 0;
  uVar2 = 1 << (param_2 & 0xff);
  uVar1 = ~uVar2;
  uVar4 = *(uint *)(param_1 + DAT_00008e0c);
  if (*param_3 == '\x01') {
    uVar4 = uVar4 | uVar2;
  }
  else {
    uVar4 = uVar4 & uVar1;
  }
  *(uint *)(param_1 + DAT_00008e0c) = uVar4;
  uVar4 = *(uint *)(param_1 + DAT_00008e10);
  if (param_3[1] == '\0') {
    uVar4 = uVar4 & uVar1;
  }
  else {
    uVar4 = uVar4 | uVar2;
  }
  *(uint *)(param_1 + DAT_00008e10) = uVar4;
  puVar3 = (uint *)(param_1 + DAT_00008e14);
  puVar5 = (uint *)(param_1 + DAT_00008e18);
  if (param_3[2] == '\x01') {
    uVar4 = *puVar5 | uVar2;
  }
  else {
    if (param_3[2] == '\x02') {
      *puVar5 = *puVar5 & uVar1;
      uVar4 = *puVar3 | uVar2;
      goto LAB_00008d7e;
    }
    uVar4 = *puVar5 & uVar1;
  }
  *puVar5 = uVar4;
  uVar4 = *puVar3 & uVar1;
LAB_00008d7e:
  *puVar3 = uVar4;
  puVar3 = (uint *)(param_1 + DAT_00008e1c);
  if (param_3[3] == '\0') {
    *puVar3 = uVar1 & *puVar3;
  }
  else {
    *puVar3 = uVar2 | *puVar3;
  }
  *DAT_00008e20 = ((int)param_3[4] & 1U) << 0xf | DAT_00008e24 & *DAT_00008e20;
  return 0;
}

// ===== 00008dba Gpio_WriteOutputIO

undefined4 Gpio_WriteOutputIO(int param_1,uint param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = (uint *)(param_1 + DAT_00008e2c);
  uVar2 = 1 << (param_2 & 0xff);
  if (param_3 == 0) {
    *puVar1 = *puVar1 & ~uVar2;
  }
  else {
    *puVar1 = uVar2 | *puVar1;
  }
  return 0;
}

// ===== 00008df4 Gpio_SetAnalogMode

/* compiler fragment; callers: Adc_Init */

undefined4 Gpio_SetAnalogMode(int param_1,uint param_2)

{
  *(uint *)(param_1 + DAT_00008e30) = 1 << (param_2 & 0xff) | *(uint *)(param_1 + DAT_00008e30);
  return 0;
}

// ===== 00008df8 Gpio_SetAfMode

/* compiler fragment; callers: HostUart_Init,PowerHw_PwmInit */

undefined4 Gpio_SetAfMode(int param_1,int param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + param_2 * 4 + DAT_00008e08) = param_3;
  return 0;
}

// ===== 00009394 EnableNvic

void EnableNvic(uint param_1,uint param_2,int param_3)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = (param_1 & 3) << 3;
  iVar4 = 1 << (param_1 & 0x1f);
  if ((int)param_1 < 0) {
    puVar1 = (uint *)(DAT_000093f8 + ((param_1 & 0xf) - 8 & 0xfffffffc));
  }
  else {
    *DAT_000093f0 = iVar4;
    puVar1 = (uint *)(DAT_000093f4 + (param_1 & 0xfffffffc));
  }
  *puVar1 = ((param_2 & 3) << 6) << iVar3 | ~(0xff << iVar3) & *puVar1;
  if (param_3 == 1) {
    if ((int)param_1 < 0) {
      return;
    }
    piVar2 = DAT_000093fc;
  }
  else {
    if ((int)param_1 < 0) {
      return;
    }
    piVar2 = DAT_00009400;
  }
  *piVar2 = iVar4;
  return;
}

// ===== 0000a1fc DDL_AssertHook

/* WARNING: Removing unreachable block (ram,0x0000a212) */
/* semihosting BKPT 0xAB */

void DDL_AssertHook(void)

{
  software_bkpt(0xab);
  return;
}

// ===== 0000a268 Sysctrl_frag_0000a268

/* compiler fragment; callers: Sysctrl_SysClkSwitch,SystemClock_Init */

undefined4 Sysctrl_frag_0000a268(void)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Sysctrl_GetHClkFreq();
  *DAT_0000a294 = uVar1;
  return unaff_r7;
}

// ===== 0000a26c SystemCoreClockUpdate

undefined4 SystemCoreClockUpdate(void)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  *DAT_0000a290 = *DAT_0000a28c & 0x7ff | *DAT_0000a290 & 0xfffff800;
  uVar1 = Sysctrl_GetHClkFreq();
  *DAT_0000a294 = uVar1;
  return unaff_r7;
}

// ===== 0000a370 SysTick_Config

void SysTick_Config(uint param_1,short param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_0000a578;
  *DAT_0000a578 = *DAT_0000a578 & 0x7fffffff;
  puVar1[2] = param_1;
  *puVar1 = (uint)(ushort)(param_2 - 1) | *puVar1 & 0xffff0000;
  *puVar1 = *puVar1 | 0x80000000;
  return;
}

// ===== 0000a5a0 Dma_InitChannel

/* dmac.c line 261 */

longlong Dma_InitChannel(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  uint *puVar4;
  
  uVar2 = DAT_0000a87c;
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000a880,DAT_0000a87c,0x105);
  }
  if (param_2 == (char *)0x0) {
    DDL_AssertHook(DAT_0000a884,uVar2,0x106);
  }
  if ((*(ushort *)(param_2 + 2) & 0xfc00) != 0) {
    DDL_AssertHook(DAT_0000a898,uVar2,0x107);
  }
  cVar1 = param_2[6];
  if (((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x02')) {
    DDL_AssertHook(DAT_0000a89c,uVar2,0x109);
  }
  if ((param_2[7] != '\x01') && (param_2[7] != '\0')) {
    DDL_AssertHook(DAT_0000a8a0,uVar2,0x10a);
  }
  if ((param_2[8] != '\x01') && (param_2[8] != '\0')) {
    DDL_AssertHook(DAT_0000a8a4,uVar2,0x10b);
  }
  puVar4 = DAT_0000a8ac;
  uVar3 = DAT_0000a8a8;
  if (((param_1 != 0) && (param_1 != 1)) || (param_2 == (char *)0x0)) {
    return CONCAT44(param_4,4);
  }
  if (param_1 == 0) {
    DAT_0000a8ac[1] = DAT_0000a8b0 & DAT_0000a8ac[1];
    puVar4[1] = DAT_0000a8b4 & puVar4[1];
    puVar4[1] = ((int)*param_2 & 3U) << 0x1c | DAT_0000a8b8 & puVar4[1];
    *puVar4 = ((int)param_2[0x15] & 0x3fU) << 0x17 | DAT_0000a8bc & *puVar4;
    *puVar4 = (*(ushort *)(param_2 + 2) - 1) * 0x10000 & 0xf0000 | DAT_0000a8c0 & *puVar4;
    *puVar4 = (uint)(ushort)(*(short *)(param_2 + 4) - 1) | *puVar4 & 0xffff0000;
    puVar4[1] = ((int)param_2[6] & 3U) << 0x1a | DAT_0000a8c4 & puVar4[1];
    puVar4[1] = ((int)param_2[7] & 1U) << 0x19 | DAT_0000a8c8 & puVar4[1];
    puVar4[2] = *(uint *)(param_2 + 0xc);
    puVar4[1] = ((int)param_2[8] & 1U) << 0x18 | DAT_0000a8cc & puVar4[1];
    puVar4[3] = *(uint *)(param_2 + 0x10);
    puVar4[1] = ((byte)param_2[9] & 1) << 0x16 | DAT_0000a8f8 & puVar4[1];
    puVar4[1] = ((byte)param_2[10] & 1) << 0x15 | DAT_0000a8fc & puVar4[1];
    puVar4[1] = ((byte)param_2[0xb] & 1) << 0x17 | uVar3 & puVar4[1];
    puVar4[1] = (byte)param_2[0x14] & 1 | puVar4[1] & 0xfffffffe;
  }
  else {
    DAT_0000a8ac[5] = DAT_0000a8b0 & DAT_0000a8ac[5];
    puVar4[5] = DAT_0000a8b4 & puVar4[5];
    puVar4[5] = ((int)*param_2 & 3U) << 0x1c | DAT_0000a8b8 & puVar4[5];
    puVar4[4] = ((int)param_2[0x15] & 0x3fU) << 0x17 | DAT_0000a8bc & puVar4[4];
    puVar4[4] = (*(ushort *)(param_2 + 2) - 1) * 0x10000 & 0xf0000 | DAT_0000a8c0 & puVar4[4];
    puVar4[4] = (uint)(ushort)(*(short *)(param_2 + 4) - 1) | puVar4[4] & 0xffff0000;
    puVar4[5] = ((int)param_2[6] & 3U) << 0x1a | DAT_0000a8c4 & puVar4[5];
    puVar4[5] = ((int)param_2[7] & 1U) << 0x19 | DAT_0000a8c8 & puVar4[5];
    puVar4[6] = *(uint *)(param_2 + 0xc);
    puVar4[5] = ((int)param_2[8] & 1U) << 0x18 | DAT_0000a8cc & puVar4[5];
    puVar4[7] = *(uint *)(param_2 + 0x10);
    puVar4[5] = ((byte)param_2[9] & 1) << 0x16 | DAT_0000a8f8 & puVar4[5];
    puVar4[5] = ((byte)param_2[10] & 1) << 0x15 | DAT_0000a8fc & puVar4[5];
    puVar4[5] = ((byte)param_2[0xb] & 1) << 0x17 | uVar3 & puVar4[5];
    puVar4[5] = (byte)param_2[0x14] & 1 | puVar4[5] & 0xfffffffe;
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0000a8d0 Dma_Enable

/* dmac.c */

longlong Dma_Enable(int param_1)

{
  uint unaff_r7;
  
  if (param_1 == 0) {
    *DAT_0000a918 = *DAT_0000a918 | 0x80000000;
  }
  else {
    if (param_1 != 1) {
      DDL_AssertHook(DAT_0000a924,DAT_0000a920,DAT_0000a91c);
      return CONCAT44(unaff_r7,4);
    }
    DAT_0000a918[4] = DAT_0000a918[4] | 0x80000000;
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0000a928 Dma_IrqHandler

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* dmac.c */

undefined4 Dma_IrqHandler(void)

{
  uint *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 in_r3;
  
  puVar3 = _DAT_0000a9dc;
  uVar2 = DAT_0000a9d8;
  puVar1 = DAT_0000a9d4;
  if (((((*DAT_0000a9d4 >> 0x10 & 7) == 1) || ((*DAT_0000a9d4 >> 0x10 & 7) == 2)) ||
      ((*DAT_0000a9d4 >> 0x10 & 7) == 3)) || ((*DAT_0000a9d4 >> 0x10 & 7) == 4)) {
    if (_DAT_0000a9dc[2] != 0) {
      (*(code *)*_DAT_0000a9dc)();
    }
    *puVar1 = *puVar1 & uVar2;
  }
  if ((((puVar1[4] >> 0x10 & 7) == 1) || ((puVar1[4] >> 0x10 & 7) == 2)) ||
     (((puVar1[4] >> 0x10 & 7) == 3 || ((puVar1[4] >> 0x10 & 7) == 4)))) {
    if (puVar3[3] != 0) {
      (*(code *)puVar3[1])();
    }
    puVar1[4] = puVar1[4] & uVar2;
  }
  if ((*puVar1 >> 0x10 & 7) == 5) {
    if ((code *)*puVar3 != (code *)0x0) {
      (*(code *)*puVar3)();
    }
    *puVar1 = *puVar1 & uVar2;
  }
  if ((puVar1[4] >> 0x10 & 7) == 5) {
    if ((code *)puVar3[1] != (code *)0x0) {
      (*(code *)puVar3[1])();
    }
    puVar1[4] = uVar2 & puVar1[4];
  }
  return in_r3;
}

// ===== 0000aa4c Uart_Init_frag_0000aa4c

/* compiler fragment; callers: Uart_Init */

void Uart_Init_frag_0000aa4c(uint param_1)

{
  if (-1 < (int)param_1) {
    *DAT_0000ab18 = 1 << (param_1 & 0x1f);
  }
  return;
}

// ===== 0000aa5e NVIC_SetPriority2

void NVIC_SetPriority2(uint param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (param_1 & 3) << 3;
  if ((int)param_1 < 0) {
    param_1 = (param_1 & 0xf) - 8;
    iVar3 = DAT_0000ab20;
  }
  else {
    iVar3 = DAT_0000ab1c;
  }
  puVar1 = (uint *)(iVar3 + (param_1 & 0xfffffffc));
  *puVar1 = ((param_2 & 3) << 6) << iVar2 | ~(0xff << iVar2) & *puVar1;
  return;
}

// ===== 0000aa92 Uart_GetInstance

/* uart.c */

int * Uart_GetInstance(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if ((param_1 == *DAT_0000ab24) || (iVar1 = 1, param_1 == DAT_0000ab24[7])) {
    return DAT_0000ab24 + iVar1 * 7;
  }
  return (int *)0x0;
}

// ===== 0000aab4 Uart_SetMode

/* uart.c line 238 */

undefined4 Uart_SetMode(int param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = DAT_0000ab28;
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000abf0,DAT_0000ab28,0xee);
  }
  if ((((param_2 != 0) && (param_2 != 1)) && (param_2 != 2)) && (param_2 != 3)) {
    DDL_AssertHook(s____UartMode0___enMode______UartM_0000ab2c,uVar1,0xef);
  }
  iVar2 = Uart_GetInstance(param_1);
  if (iVar2 == 0) {
    return 4;
  }
  *(uint *)(*(int *)(iVar2 + 4) + 4) =
       (param_2 & 3) << 6 | *(uint *)(*(int *)(iVar2 + 4) + 4) & 0xffffff3f;
  return 0;
}

// ===== 0000ab94 Uart_SetMultiMode

/* uart.c line 260 */

longlong Uart_SetMultiMode(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000abf0,DAT_0000ad08,0x104);
  }
  iVar1 = Uart_GetInstance(param_1);
  if (iVar1 == 0) {
    return CONCAT44(param_4,4);
  }
  if (param_2 != (char *)0x0) {
    iVar1 = *(int *)(iVar1 + 4);
    *(uint *)(iVar1 + 4) = ((int)*param_2 & 1U) << 5 | *(uint *)(iVar1 + 4) & 0xffffffdf;
    if (*param_2 == '\x01') {
      *(uint *)(iVar1 + 8) = (uint)(byte)param_2[1];
      *(uint *)(iVar1 + 0xc) = (uint)(byte)param_2[2];
    }
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0000abf4 Uart_SetClkDiv

/* uart.c line 372 */

longlong Uart_SetClkDiv(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x174);
  }
  iVar1 = Uart_GetInstance(param_1);
  if (param_2 < 3) {
    *(uint *)(*(int *)(iVar1 + 4) + 4) =
         (param_2 & 3) << 0xe | DAT_0000ad84 & *(uint *)(*(int *)(iVar1 + 4) + 4);
    return (ulonglong)param_4 << 0x20;
  }
  return CONCAT44(param_4,4);
}

// ===== 0000ac38 Uart_SetMMDOrCk

/* uart.c line 397 */

longlong Uart_SetMMDOrCk(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x18d);
  }
  iVar1 = Uart_GetInstance(param_1);
  *(uint *)(*(int *)(iVar1 + 4) + 4) =
       (param_2 & 1) << 9 | DAT_0000ad88 & *(uint *)(*(int *)(iVar1 + 4) + 4);
  return (ulonglong)param_4 << 0x20;
}

// ===== 0000ac74 Uart_CalScnt

/* uart.c line 416 */

longlong Uart_CalScnt(int param_1,undefined4 *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x1a0);
  }
  iVar3 = Uart_GetInstance(param_1);
  uVar5 = (*(uint *)(*(int *)(iVar3 + 4) + 4) & 0x3ff) >> 9;
  cVar1 = *(char *)(param_2 + 1);
  if (cVar1 == '\0') {
    return (ulonglong)param_4 << 0x20;
  }
  if ((cVar1 == '\x01') || (cVar1 == '\x03')) {
    if (uVar5 == 0) {
      iVar3 = 0x10;
    }
    else {
      iVar3 = 8;
    }
    uVar4 = *param_2;
    iVar3 = iVar3 * param_2[2];
  }
  else {
    if (uVar5 == 0) {
      iVar3 = 0x20;
    }
    else {
      iVar3 = 0x10;
    }
    uVar4 = *param_2;
  }
  uVar2 = __aeabi_uidivmod(uVar4,iVar3);
  return CONCAT44(param_4,(uint)uVar2);
}

// ===== 0000acdc Uart_SetBaud

/* uart.c line 463 */

longlong Uart_SetBaud(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x1cf);
  }
  iVar1 = Uart_GetInstance(param_1);
  *(undefined4 *)(*(int *)(iVar1 + 4) + 0x18) = param_2;
  return (ulonglong)param_4 << 0x20;
}

// ===== 0000ad0c Uart_EnableIrq

/* uart.c line 532 */

longlong Uart_EnableIrq(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad8c,0x214);
  }
  iVar1 = Uart_GetInstance(param_1);
  if (iVar1 == 0) {
LAB_0000ad7c:
    return CONCAT44(param_4,4);
  }
  if (param_2 < 2) {
    iVar1 = *(int *)(iVar1 + 4);
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x10;
  }
  else if (param_2 == 3) {
    iVar1 = *(int *)(iVar1 + 4);
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x20000;
  }
  else if (param_2 == 4) {
    iVar1 = *(int *)(iVar1 + 4);
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x10000;
  }
  else {
    if (param_2 != 5) goto LAB_0000ad7c;
    iVar1 = *(int *)(iVar1 + 4);
    *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) | 0x80000;
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x40000;
  }
  *(uint *)(iVar1 + 4) = uVar3 | uVar2;
  return (ulonglong)param_4 << 0x20;
}

// ===== 0000ad90 Uart_EnableFunc

/* uart.c */

undefined4 Uart_EnableFunc(int param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = DAT_0000aee8;
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000aee4,DAT_0000aee8,DAT_0000aeec);
  }
  if ((((param_2 != 0) && (param_2 != 1)) && (param_2 != 2)) &&
     (((param_2 != 3 && (param_2 != 5)) && ((param_2 != 6 && (param_2 != 4)))))) {
    DDL_AssertHook(s____UartCts_____enStatus______Uar_0000ae28,uVar1,DAT_0000aef0);
  }
  iVar2 = Uart_GetInstance(param_1);
  if (iVar2 == 0) {
    return 4;
  }
  if (param_2 == 0) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 0x20;
  }
  else if (param_2 == 2) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 2;
  }
  else if (param_2 < 2) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 1;
  }
  else if (param_2 == 4) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 4;
  }
  else {
    if (3 < param_2) {
      return 0;
    }
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 0x10;
  }
  *(uint *)(iVar2 + 0x14) = uVar3 & ~uVar4;
  return 0;
}

// ===== 0000aef4 Uart_IrqHandler

/* uart.c */

void Uart_IrqHandler(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  
  iVar1 = Uart_GetInstance();
  if (iVar1 != 0) {
    iVar2 = *(int *)(iVar1 + 4);
    if ((*(uint *)(iVar2 + 0x10) >> 2 & 1) == 0) {
      if ((*(uint *)(iVar2 + 0x10) >> 4 & 1) == 0) {
        if ((*(uint *)(iVar2 + 0x10) >> 5 & 1) != 0) {
          Uart_EnableFunc(param_1);
          if (*(code **)(iVar1 + 0x14) != (code *)0x0) {
            (**(code **)(iVar1 + 0x14))();
          }
        }
        if ((*(uint *)(*(int *)(iVar1 + 4) + 0x10) & 1) != 0) {
          Uart_EnableFunc(param_1,1);
          if (*(code **)(iVar1 + 0x10) != (code *)0x0) {
            (**(code **)(iVar1 + 0x10))();
          }
        }
        if ((*(uint *)(*(int *)(iVar1 + 4) + 0x10) >> 1 & 1) == 0) {
          return;
        }
        Uart_EnableFunc(param_1,2);
        pcVar3 = *(code **)(iVar1 + 8);
      }
      else {
        Uart_EnableFunc(param_1,3);
        pcVar3 = *(code **)(iVar1 + 0x18);
      }
    }
    else {
      Uart_EnableFunc(param_1,4);
      pcVar3 = *(code **)(iVar1 + 0xc);
    }
    if (pcVar3 != (code *)0x0) {
      (*pcVar3)();
    }
  }
  return;
}

// ===== 0000af78 Uart_Init

/* uart.c line 872 */

longlong Uart_Init(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(s____UARTCH0_____u8Idx_______UARTC_0000b06c,
                   s_D__N8_16_24_Software_Slave_App_P_0000b0a4,0x368);
  }
  iVar2 = Uart_GetInstance(param_1);
  if ((iVar2 == 0) || (param_2 == (char *)0x0)) {
    return CONCAT44(param_4,4);
  }
  Uart_SetMode(param_1,(int)*param_2);
  Uart_SetClkDiv(param_1,param_2[1]);
  if (*(int *)(param_2 + 4) != 0) {
    Uart_SetMultiMode(param_1);
  }
  puVar3 = *(undefined4 **)(param_2 + 8);
  if (puVar3 != (undefined4 *)0x0) {
    *(undefined4 *)(iVar2 + 0xc) = puVar3[1];
    *(undefined4 *)(iVar2 + 0x10) = puVar3[2];
    *(undefined4 *)(iVar2 + 8) = *puVar3;
    *(undefined4 *)(iVar2 + 0x14) = puVar3[3];
    *(undefined4 *)(iVar2 + 0x18) = puVar3[4];
  }
  cVar1 = (char)param_1 + '\x06';
  if (param_2[0xc] == '\x01') {
    if ((param_1 != 0) && (param_1 != 1)) {
      DDL_AssertHook(s____UARTCH0_____u8Idx_______UARTC_0000b06c,
                     s_D__N8_16_24_Software_Slave_App_P_0000b0a4,0x340);
    }
    Uart_Init_frag_0000aa4c((int)cVar1);
    NVIC_SetPriority2((int)cVar1,3);
    if (cVar1 < '\0') goto LAB_0000b060;
    piVar4 = DAT_0000b064;
  }
  else {
    if ((param_1 != 0) && (param_1 != 1)) {
      DDL_AssertHook(s____UARTCH0_____u8Idx_______UARTC_0000b06c,
                     s_D__N8_16_24_Software_Slave_App_P_0000b0a4,0x354);
    }
    Uart_Init_frag_0000aa4c((int)cVar1);
    NVIC_SetPriority2((int)cVar1,3);
    if (cVar1 < '\0') goto LAB_0000b060;
    piVar4 = DAT_0000b068;
  }
  *piVar4 = 1 << ((int)cVar1 & 0x1fU);
LAB_0000b060:
  return (ulonglong)param_4 << 0x20;
}

// ===== 0000b0dc I2c_IrqHandler

/* compiler fragment; callers: IRQ12_Handler,IRQ13_Handler */

undefined4 I2c_IrqHandler(int param_1)

{
  code *pcVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    pcVar1 = (code *)*DAT_0000b0f4;
  }
  else {
    pcVar1 = (code *)DAT_0000b0f4[1];
  }
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)();
  }
  return unaff_r7;
}

// ===== 0000b0f8 Vc_IrqHandler

/* voltage comparators VC0/VC1 */

void Vc_IrqHandler(int param_1)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_0000b13c;
  if (param_1 == 0) {
    if ((*DAT_0000b13c & 1) == 0) {
      return;
    }
    if ((code *)*DAT_0000b138 != (code *)0x0) {
      (*(code *)*DAT_0000b138)();
    }
    uVar2 = *puVar1;
    uVar3 = 1;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    if ((*DAT_0000b13c >> 1 & 1) == 0) {
      return;
    }
    if ((code *)DAT_0000b138[1] != (code *)0x0) {
      (*(code *)DAT_0000b138[1])();
    }
    uVar2 = *puVar1;
    uVar3 = 2;
  }
  *puVar1 = uVar2 & ~uVar3;
  return;
}

// ===== 0000b140 Lvd_IrqHandler

undefined4 Lvd_IrqHandler(void)

{
  undefined4 unaff_r7;
  
  *DAT_0000b15c = *DAT_0000b15c & 0xfffffffe;
  if ((code *)*DAT_0000b160 == (code *)0x0) {
    return 0;
  }
  (*(code *)*DAT_0000b160)();
  return unaff_r7;
}

// ===== 0000b164 nop_0000b164

/* compiler fragment; callers: __aeabi_uldivmod */

void nop_0000b164(void)

{
  return;
}

// ===== 0000b166 DDL_AssertHook_frag_0000b166

/* compiler fragment; callers: DDL_AssertHook */

undefined4 DDL_AssertHook_frag_0000b166(void)

{
  undefined4 unaff_r7;
  
  _sys_exit(1);
  return unaff_r7;
}

// ===== 0000b170 frag_0000b170

/* compiler fragment; callers:  */

void frag_0000b170(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x34) = 0;
  *(undefined1 *)(param_1 + 0x3c) = 0;
  *(undefined1 *)(param_1 + 0x3d) = param_2;
  *(undefined1 *)(param_1 + 0x3e) = 0;
  return;
}

