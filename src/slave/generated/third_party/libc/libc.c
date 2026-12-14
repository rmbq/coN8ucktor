/*
 * third_party/libc/libc.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0000513c __aeabi_idivmod

undefined8 __aeabi_idivmod(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  code *UNRECOVERED_JUMPTABLE_01;
  code *UNRECOVERED_JUMPTABLE_00;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  undefined8 uVar10;
  
  if ((int)(param_1 | param_2) < 0) {
    if (-1 < (int)param_1) {
      iVar3 = __aeabi_uidivmod(param_1,-param_2);
                    /* WARNING: Could not recover jumptable at 0x0000511e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar10 = (*UNRECOVERED_JUMPTABLE_01)(-iVar3);
      return uVar10;
    }
    if ((int)param_2 < 0) {
      uVar10 = __aeabi_uidivmod(-param_1,-param_2);
                    /* WARNING: Could not recover jumptable at 0x0000513a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar10 = (*UNRECOVERED_JUMPTABLE)((int)uVar10,-(int)((ulonglong)uVar10 >> 0x20));
      return uVar10;
    }
    if (param_2 != 0) {
      uVar10 = __aeabi_uidivmod(-param_1);
                    /* WARNING: Could not recover jumptable at 0x00005130. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar10 = (*UNRECOVERED_JUMPTABLE_00)(-(int)uVar10,-(int)((ulonglong)uVar10 >> 0x20));
      return uVar10;
    }
LAB_000051e8:
    uVar10 = nop_000055b4();
    return uVar10;
  }
  iVar3 = 0;
  uVar4 = param_1 >> 8;
  if (uVar4 < param_2) {
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
    if (param_1 >> 1 < param_2) {
      uVar4 = param_1 - param_2;
      if (param_2 > param_1) {
        uVar4 = param_1;
      }
      return CONCAT44(uVar4,(uint)(param_2 <= param_1));
    }
  }
  else {
    uVar1 = param_2 << 8;
    if (uVar1 == 0) goto LAB_000051e8;
    iVar3 = -0x1000000;
    if (uVar1 <= uVar4) {
      iVar3 = -0x10000;
      uVar1 = param_2 << 0x10;
      if (param_2 << 0x10 <= uVar4) {
        iVar3 = -0x100;
        uVar1 = param_2 << 0x18;
      }
    }
    param_2 = uVar1;
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
  }
  while( true ) {
    bVar7 = param_2 <= param_1 >> 3;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -8;
    }
    bVar8 = param_2 <= uVar4 >> 2;
    uVar1 = uVar4;
    if (bVar8) {
      uVar1 = uVar4 + param_2 * -4;
    }
    bVar9 = param_2 <= uVar1 >> 1;
    uVar2 = uVar1;
    if (bVar9) {
      uVar2 = uVar1 + param_2 * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && param_2 * 8 <= param_1)) * 2 +
            (uint)(bVar8 && param_2 * 4 <= uVar4)) * 2 + (uint)(bVar9 && param_2 * 2 <= uVar1);
    param_1 = uVar2;
    if (param_2 <= uVar2) {
      param_1 = uVar2 - param_2;
    }
    iVar3 = uVar4 * 2 + (uint)(param_2 <= uVar2);
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)(param_2 <= uVar2))) break;
    param_2 = param_2 >> 8;
LAB_00005184:
    bVar7 = param_2 <= param_1 >> 7;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -0x80;
    }
    bVar8 = param_2 * 0x80 <= param_1;
    bVar9 = param_2 <= uVar4 >> 6;
    uVar1 = uVar4;
    if (bVar9) {
      uVar1 = uVar4 + param_2 * -0x40;
    }
    bVar5 = param_2 <= uVar1 >> 5;
    uVar2 = uVar1;
    if (bVar5) {
      uVar2 = uVar1 + param_2 * -0x20;
    }
    bVar6 = param_2 <= uVar2 >> 4;
    param_1 = uVar2;
    if (bVar6) {
      param_1 = uVar2 + param_2 * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar8)) * 2 + (uint)(bVar9 && param_2 * 0x40 <= uVar4)) *
             2 + (uint)(bVar5 && param_2 * 0x20 <= uVar1)) * 2 +
            (uint)(bVar6 && param_2 * 0x10 <= uVar2);
  }
  return CONCAT44(param_1,iVar3);
}

// ===== 00005142 __aeabi_uidivmod

undefined8 __aeabi_uidivmod(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  undefined8 uVar10;
  
  iVar3 = 0;
  uVar4 = param_1 >> 8;
  if (uVar4 < param_2) {
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
    if (param_1 >> 1 < param_2) {
      uVar4 = param_1 - param_2;
      if (param_2 > param_1) {
        uVar4 = param_1;
      }
      return CONCAT44(uVar4,(uint)(param_2 <= param_1));
    }
  }
  else {
    uVar1 = param_2 << 8;
    if (uVar1 == 0) {
      uVar10 = nop_000055b4();
      return uVar10;
    }
    iVar3 = -0x1000000;
    if (uVar1 <= uVar4) {
      iVar3 = -0x10000;
      uVar1 = param_2 << 0x10;
      if (param_2 << 0x10 <= uVar4) {
        iVar3 = -0x100;
        uVar1 = param_2 << 0x18;
      }
    }
    param_2 = uVar1;
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
  }
  while( true ) {
    bVar7 = param_2 <= param_1 >> 3;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -8;
    }
    bVar8 = param_2 <= uVar4 >> 2;
    uVar1 = uVar4;
    if (bVar8) {
      uVar1 = uVar4 + param_2 * -4;
    }
    bVar9 = param_2 <= uVar1 >> 1;
    uVar2 = uVar1;
    if (bVar9) {
      uVar2 = uVar1 + param_2 * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && param_2 * 8 <= param_1)) * 2 +
            (uint)(bVar8 && param_2 * 4 <= uVar4)) * 2 + (uint)(bVar9 && param_2 * 2 <= uVar1);
    param_1 = uVar2;
    if (param_2 <= uVar2) {
      param_1 = uVar2 - param_2;
    }
    iVar3 = uVar4 * 2 + (uint)(param_2 <= uVar2);
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)(param_2 <= uVar2))) break;
    param_2 = param_2 >> 8;
LAB_00005184:
    bVar7 = param_2 <= param_1 >> 7;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -0x80;
    }
    bVar8 = param_2 * 0x80 <= param_1;
    bVar9 = param_2 <= uVar4 >> 6;
    uVar1 = uVar4;
    if (bVar9) {
      uVar1 = uVar4 + param_2 * -0x40;
    }
    bVar5 = param_2 <= uVar1 >> 5;
    uVar2 = uVar1;
    if (bVar5) {
      uVar2 = uVar1 + param_2 * -0x20;
    }
    bVar6 = param_2 <= uVar2 >> 4;
    param_1 = uVar2;
    if (bVar6) {
      param_1 = uVar2 + param_2 * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar8)) * 2 + (uint)(bVar9 && param_2 * 0x40 <= uVar4)) *
             2 + (uint)(bVar5 && param_2 * 0x20 <= uVar1)) * 2 +
            (uint)(bVar6 && param_2 * 0x10 <= uVar2);
  }
  return CONCAT44(param_1,iVar3);
}

// ===== 000055b8 memcpy

void memcpy(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  
  if (param_3 != 0) {
    do {
      if (((uint)param_2 & 3) == 0) {
        if (((uint)param_1 & 3) != 0) {
          do {
            uVar1 = *(undefined1 *)param_2;
            param_2 = (undefined4 *)((int)param_2 + 1);
            *(undefined1 *)param_1 = uVar1;
            param_1 = (undefined4 *)((int)param_1 + 1);
            param_3 = param_3 - 1;
          } while (param_3 != 0);
          return;
        }
        while (uVar2 = param_3 - 0x10, 0xf < param_3) {
          uVar3 = *param_2;
          uVar4 = param_2[1];
          uVar5 = param_2[2];
          uVar6 = param_2[3];
          param_2 = param_2 + 4;
          *param_1 = uVar3;
          param_1[1] = uVar4;
          param_1[2] = uVar5;
          param_1[3] = uVar6;
          param_1 = param_1 + 4;
          param_3 = uVar2;
        }
        if ((uVar2 & 8) != 0) {
          uVar3 = *param_2;
          uVar4 = param_2[1];
          param_2 = param_2 + 2;
          *param_1 = uVar3;
          param_1[1] = uVar4;
          param_1 = param_1 + 2;
        }
        if ((int)(param_3 << 0x1d) < 0) {
          uVar3 = *param_2;
          param_2 = param_2 + 1;
          *param_1 = uVar3;
          param_1 = param_1 + 1;
        }
        if ((uVar2 & 2) != 0) {
          *(undefined2 *)param_1 = *(undefined2 *)param_2;
          param_2 = (undefined4 *)((int)param_2 + 2);
          param_1 = (undefined4 *)((int)param_1 + 2);
        }
        if ((int)(param_3 * -0x80000000) < 0) {
          *(undefined1 *)param_1 = *(undefined1 *)param_2;
        }
        return;
      }
      uVar1 = *(undefined1 *)param_2;
      param_2 = (undefined4 *)((int)param_2 + 1);
      *(undefined1 *)param_1 = uVar1;
      param_1 = (undefined4 *)((int)param_1 + 1);
      bVar7 = param_3 != 0;
      param_3 = param_3 - 1;
    } while (bVar7 && param_3 != 0);
  }
  return;
}

// ===== 00007912 memcmp

undefined4 memcmp(byte *param_1,byte *param_2,int param_3)

{
  while( true ) {
    if (param_3 == 0) {
      return 0;
    }
    if (*param_1 != *param_2) break;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 + -1;
  }
  if (*param_1 < *param_2) {
    return 0xffffffff;
  }
  return 1;
}

// ===== 00008824 __aeabi_memclr

/* DDL_ZERO_STRUCT */

undefined4 __aeabi_memclr(int param_1,int param_2)

{
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    return 0;
  }
  if (param_2 != 0) {
    __aeabi_memclr();
  }
  return unaff_r7;
}

// ===== 00009508 __aeabi_lmul

undefined8 __aeabi_lmul(uint param_1,int param_2,uint param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = (param_1 & 0xffff) * (param_3 >> 0x10);
  uVar2 = (param_3 & 0xffff) * (param_1 >> 0x10);
  uVar3 = uVar2 + uVar4;
  uVar5 = uVar3 * 0x10000;
  uVar1 = (param_3 & 0xffff) * (param_1 & 0xffff);
  return CONCAT44((uVar3 >> 0x10) + (uint)CARRY4(uVar2,uVar4) * 0x10000 +
                  param_1 * param_4 + param_3 * param_2 + (param_3 >> 0x10) * (param_1 >> 0x10) +
                  (uint)CARRY4(uVar1,uVar5),uVar1 + uVar5);
}

// ===== 0000953a __aeabi_ldivmod

undefined8 __aeabi_ldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar8;
  undefined8 uVar9;
  
  iVar5 = (int)param_4 >> 0x1f;
  if (-iVar5 != 0) {
    param_4 = -param_4;
    bVar8 = param_3 != 0;
    param_3 = -param_3;
    if (bVar8) {
      param_4 = param_4 - 1;
    }
  }
  uVar3 = -iVar5 ^ (int)param_2 >> 0x20;
  if (uVar3 != 0) {
    if (((int)param_2 >> 0x1f & 1U) != 0) {
      bVar8 = param_1 != 0;
      param_1 = -param_1;
      param_2 = -(uint)bVar8 - param_2;
    }
    uVar9 = __aeabi_uldivmod(param_1,param_2);
    if ((int)(uVar3 << 0x1f) < 0) {
      uVar9 = CONCAT44(-(uint)((int)uVar9 != 0) - (int)((ulonglong)uVar9 >> 0x20),-(int)uVar9);
    }
                    /* WARNING: Could not recover jumptable at 0x00009574. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar9 = (*UNRECOVERED_JUMPTABLE)((int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
    return uVar9;
  }
  if ((param_3 == 0) && (param_4 == 0)) {
    uVar9 = nop_0000b164();
    return uVar9;
  }
  if ((param_2 <= param_4) && ((param_2 != param_4 || (param_1 < param_3)))) {
    return 0;
  }
  iVar5 = 0;
  if (param_4 == 0) {
    uVar3 = 0;
    uVar2 = 1;
    do {
      bVar8 = CARRY4(param_2,param_2);
      param_2 = param_2 * 2;
      uVar7 = uVar3 * 2 + (uint)bVar8;
      uVar3 = uVar7;
      if (param_3 <= uVar7) {
        uVar3 = uVar7 - param_3;
      }
      uVar4 = uVar2 * 2;
      bVar8 = CARRY4(uVar2,uVar2);
      uVar2 = uVar2 * 2 + (uint)(param_3 <= uVar7);
    } while (!bVar8 && !CARRY4(uVar4,(uint)(param_3 <= uVar7)));
  }
  else {
    uVar2 = 0;
    uVar3 = param_2;
  }
  uVar7 = 1;
  do {
    while( true ) {
      bVar8 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar4 = uVar3 * 2 + (uint)bVar8;
      uVar6 = iVar5 * 2 + (uint)(CARRY4(uVar3,uVar3) || CARRY4(uVar3 * 2,(uint)bVar8));
      uVar3 = uVar4 - param_3;
      iVar5 = (uVar6 - param_4) - (uint)(param_3 > uVar4);
      if (param_4 < uVar6 || uVar6 - param_4 < (uint)(param_3 <= uVar4)) break;
      bVar8 = CARRY4(uVar3,param_3);
      uVar3 = uVar3 + param_3;
      iVar5 = iVar5 + param_4 + (uint)bVar8;
      bVar8 = CARRY4(uVar7,uVar7);
      uVar7 = uVar7 * 2;
      if (bVar8) goto LAB_000095be;
    }
    iVar1 = uVar7 * 2;
    bVar8 = CARRY4(uVar7,uVar7);
    uVar7 = uVar7 * 2 + 1;
  } while (!bVar8 && iVar1 != -1);
LAB_000095be:
  return CONCAT44(uVar2,uVar7);
}

// ===== 00009578 __aeabi_uldivmod

undefined8 __aeabi_uldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  undefined8 uVar9;
  
  if ((param_3 == 0) && (param_4 == 0)) {
    uVar9 = nop_0000b164();
    return uVar9;
  }
  if ((param_2 <= param_4) && ((param_2 != param_4 || (param_1 < param_3)))) {
    return 0;
  }
  iVar5 = 0;
  if (param_4 == 0) {
    uVar4 = 0;
    uVar2 = 1;
    do {
      bVar8 = CARRY4(param_2,param_2);
      param_2 = param_2 * 2;
      uVar7 = uVar4 * 2 + (uint)bVar8;
      uVar4 = uVar7;
      if (param_3 <= uVar7) {
        uVar4 = uVar7 - param_3;
      }
      uVar3 = uVar2 * 2;
      bVar8 = CARRY4(uVar2,uVar2);
      uVar2 = uVar2 * 2 + (uint)(param_3 <= uVar7);
    } while (!bVar8 && !CARRY4(uVar3,(uint)(param_3 <= uVar7)));
  }
  else {
    uVar2 = 0;
    uVar4 = param_2;
  }
  uVar7 = 1;
  do {
    while( true ) {
      bVar8 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar3 = uVar4 * 2 + (uint)bVar8;
      uVar6 = iVar5 * 2 + (uint)(CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)bVar8));
      uVar4 = uVar3 - param_3;
      iVar5 = (uVar6 - param_4) - (uint)(param_3 > uVar3);
      if (param_4 < uVar6 || uVar6 - param_4 < (uint)(param_3 <= uVar3)) break;
      bVar8 = CARRY4(uVar4,param_3);
      uVar4 = uVar4 + param_3;
      iVar5 = iVar5 + param_4 + (uint)bVar8;
      bVar8 = CARRY4(uVar7,uVar7);
      uVar7 = uVar7 * 2;
      if (bVar8) goto LAB_000095be;
    }
    iVar1 = uVar7 * 2;
    bVar8 = CARRY4(uVar7,uVar7);
    uVar7 = uVar7 * 2 + 1;
  } while (!bVar8 && iVar1 != -1);
LAB_000095be:
  return CONCAT44(uVar2,uVar7);
}

// ===== 0000a264 __aeabi_memclr

void __aeabi_memclr(undefined4 *param_1,uint param_2)

{
  uint uVar1;
  
  while( true ) {
    if (param_2 == 0) {
      return;
    }
    if (((uint)param_1 & 3) == 0) break;
    *(undefined1 *)param_1 = 0;
    param_1 = (undefined4 *)((int)param_1 + 1);
    param_2 = param_2 - 1;
  }
  while (uVar1 = param_2 - 0x10, 0xf < param_2) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
    param_2 = uVar1;
  }
  if ((uVar1 & 8) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  if ((int)(param_2 << 0x1d) < 0) {
    *param_1 = 0;
    param_1 = param_1 + 1;
  }
  if ((uVar1 & 2) != 0) {
    *(undefined2 *)param_1 = 0;
    param_1 = (undefined4 *)((int)param_1 + 2);
  }
  if ((int)(param_2 * -0x80000000) < 0) {
    *(undefined1 *)param_1 = 0;
  }
  return;
}

// ===== 0000b6b8 _sys_exit

/* exact 1.00 from 0x0800a030 */

void _sys_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}

// ===== 0000b90c __scatterload_zeroinit

/* Keil */

void __scatterload_zeroinit(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int unaff_r9;
  
  while( true ) {
    uVar2 = *param_1;
    if (uVar2 == 0) break;
    puVar3 = (undefined4 *)param_1[1];
    param_1 = param_1 + 2;
    if (((uint)puVar3 & 1) != 0) {
      puVar3 = (undefined4 *)((int)puVar3 + unaff_r9 + -1);
    }
    do {
      puVar4 = puVar3;
      uVar1 = uVar2;
      *puVar4 = 0;
      puVar3 = puVar4 + 1;
      uVar2 = uVar1 - 4;
    } while (3 < uVar2);
    if ((int)(uVar1 << 0x1e) < 0) {
      *(undefined2 *)puVar3 = 0;
      puVar3 = (undefined4 *)((int)puVar4 + 6);
    }
    if ((uVar2 & 1) != 0) {
      *(undefined1 *)puVar3 = 0;
    }
  }
  return;
}

// ===== 0000b948 __decompress

/* fuzzy 0.89 from 0x08009f28 */

int * __decompress(int *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int unaff_r9;
  
  pcVar2 = (char *)((int)param_1 + *param_1);
  pcVar3 = pcVar2 + ((uint)param_1[1] >> 1);
  pcVar4 = (char *)param_1[2];
  if (param_1[1] << 0x1f < 0) {
    pcVar4 = pcVar4 + unaff_r9;
  }
LAB_0000b95e:
  do {
    if (pcVar2 == pcVar3) {
      return param_1 + 3;
    }
    iVar5 = (int)*pcVar2;
    pcVar2 = pcVar2 + 1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      while( true ) {
        *pcVar4 = cVar1;
        pcVar4 = pcVar4 + 1;
        if (-1 < iVar5) break;
        iVar5 = iVar5 + 1;
        if (iVar5 == 0) goto LAB_0000b95e;
      }
      iVar5 = iVar5 + -1;
    } while (-1 < iVar5);
  } while( true );
}

// ===== 0000b9b0 __scatterload

/* exact 1.00 from 0x08009f60 */

void __scatterload(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_0000b9d4 + DAT_0000b9d4);
  for (piVar1 = (int *)((int)&DAT_0000b9d0 + DAT_0000b9d0); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}

// ===== 0000ba50 __rt_entry

/* exact 1.00 from 0x0800a000 */

undefined4 __rt_entry(void)

{
  int iVar1;
  
  iVar1 = __rt_lib_init();
  if (iVar1 != 0) {
    __scatterload();
  }
  main(0);
  __rt_entry_frag_0000ba6e();
  return 1;
}

// ===== 0000ba6a __rt_lib_init

/* callgraph 1.00 from 0x0800a01a */

undefined4 __rt_lib_init(void)

{
  return 1;
}

// ===== 0000ba6e __rt_entry_frag_0000ba6e

/* compiler fragment; callers: __rt_entry */

undefined4 __rt_entry_frag_0000ba6e(void)

{
  undefined4 unaff_r7;
  
  frag_0000ba78();
  return unaff_r7;
}

// ===== 0000ba78 frag_0000ba78

/* compiler fragment; callers:  */

void frag_0000ba78(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

