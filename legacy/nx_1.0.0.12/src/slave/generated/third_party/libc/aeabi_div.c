/*
 * generated/third_party/libc/aeabi_div.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08007a18 .. 0x08007b4c
 */
#include "ghidra_types.h"

// ===== 08007a18 __aeabi_ldivmod

uint __aeabi_ldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  
  uVar4 = param_4 & 0x80000000;
  if ((int)uVar4 < 0) {
    bVar5 = param_3 != 0;
    param_3 = -param_3;
    param_4 = -(uint)bVar5 - param_4;
  }
  uVar4 = uVar4 ^ (int)param_2 >> 0x20;
  if (uVar4 != 0) {
    if ((int)param_2 < 0) {
      bVar5 = param_1 != 0;
      param_1 = -param_1;
      param_2 = -(uint)bVar5 - param_2;
    }
    uVar2 = __aeabi_uldivmod(param_1,param_2);
    if ((uVar4 & 0x80000000) != 0) {
      uVar2 = -uVar2;
    }
    return uVar2;
  }
  if (param_4 != 0) {
    if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
      return 0;
    }
    uVar4 = LZCOUNT(param_4) - LZCOUNT(param_2);
    param_4 = param_4 << (uVar4 & 0xff);
LAB_08007a9e:
    param_4 = param_4 | param_3 >> (0x20 - uVar4 & 0xff);
    param_3 = param_3 << (uVar4 & 0xff);
    uVar4 = 0x80000000 >> (uVar4 & 0xff);
    while( true ) {
      bVar5 = param_2 - param_4 < (uint)(param_3 <= param_1);
      bVar6 = param_4 < param_2 || bVar5;
      if (param_4 < param_2 || bVar5) {
        param_2 = (param_2 - param_4) - (uint)(param_3 > param_1);
        param_1 = param_1 - param_3;
      }
      uVar2 = uVar4 * 2;
      bVar5 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2 + (uint)bVar6;
      if (bVar5 || CARRY4(uVar2,(uint)bVar6)) break;
      uVar2 = param_4 & 1;
      param_4 = param_4 >> 1;
      param_3 = (uint)(uVar2 != 0) << 0x1f | param_3 >> 1;
    }
    return uVar4;
  }
  if (param_2 == 0) {
    if (param_3 != 0) {
      return param_1 / param_3;
    }
  }
  else {
    if (1 < param_3) {
      if (param_3 >> 0x10 == 0) {
        uVar2 = (param_2 - param_3 * (param_2 / param_3)) * 0x10000 | param_1 >> 0x10;
        uVar4 = uVar2 / param_3;
        return (param_1 & 0xffff | (uVar2 - param_3 * uVar4) * 0x10000) / param_3 | uVar4 << 0x10;
      }
      uVar4 = (0x20 - LZCOUNT(param_2)) + LZCOUNT(param_3);
      param_4 = 0;
      if (0x1f < uVar4) {
        param_3 = param_3 << (uVar4 - 0x20 & 0xff);
        uVar2 = 0x80000000 >> (uVar4 - 0x20 & 0xff);
        uVar3 = 0;
        uVar4 = 0;
        while( true ) {
          bVar5 = param_2 - param_3 < (uint)(uVar4 <= param_1);
          bVar6 = param_3 < param_2 || bVar5;
          if (param_3 < param_2 || bVar5) {
            param_2 = (param_2 - param_3) - (uint)(uVar4 > param_1);
            param_1 = param_1 - uVar4;
          }
          bVar7 = CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint)bVar6);
          uVar2 = uVar2 * 2 + (uint)bVar6;
          uVar1 = uVar3 * 2;
          bVar5 = CARRY4(uVar3,uVar3);
          uVar3 = uVar3 * 2 + (uint)bVar7;
          if (bVar5 || CARRY4(uVar1,(uint)bVar7)) break;
          uVar1 = param_3 & 1;
          param_3 = param_3 >> 1;
          uVar4 = (uint)(uVar1 != 0) << 0x1f | uVar4 >> 1;
        }
        return uVar2;
      }
      goto LAB_08007a9e;
    }
    if (param_3 != 0) {
      return param_1;
    }
  }
  return param_1;
}

// ===== 08007a5c __aeabi_uldivmod

ulonglong __aeabi_uldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  bool bVar7;
  
  if (param_4 != 0) {
    if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
      return 0;
    }
    uVar3 = LZCOUNT(param_4) - LZCOUNT(param_2);
    param_4 = param_4 << (uVar3 & 0xff);
LAB_08007a9e:
    param_4 = param_4 | param_3 >> (0x20 - uVar3 & 0xff);
    param_3 = param_3 << (uVar3 & 0xff);
    uVar3 = 0x80000000 >> (uVar3 & 0xff);
    while( true ) {
      bVar1 = param_2 - param_4 < (uint)(param_3 <= param_1);
      bVar6 = param_4 < param_2 || bVar1;
      if (param_4 < param_2 || bVar1) {
        param_2 = (param_2 - param_4) - (uint)(param_3 > param_1);
        param_1 = param_1 - param_3;
      }
      uVar4 = uVar3 * 2;
      bVar1 = CARRY4(uVar3,uVar3);
      uVar3 = uVar3 * 2 + (uint)bVar6;
      if (bVar1 || CARRY4(uVar4,(uint)bVar6)) break;
      uVar4 = param_4 & 1;
      param_4 = param_4 >> 1;
      param_3 = (uint)(uVar4 != 0) << 0x1f | param_3 >> 1;
    }
    return (ulonglong)uVar3;
  }
  if (param_2 == 0) {
    if (param_3 != 0) {
      return (ulonglong)(param_1 / param_3);
    }
  }
  else {
    if (1 < param_3) {
      if (param_3 >> 0x10 == 0) {
        uVar4 = (param_2 - param_3 * (param_2 / param_3)) * 0x10000 | param_1 >> 0x10;
        uVar3 = uVar4 / param_3;
        return CONCAT44(param_2 / param_3,
                        (param_1 & 0xffff | (uVar4 - param_3 * uVar3) * 0x10000) / param_3 |
                        uVar3 << 0x10);
      }
      uVar3 = (0x20 - LZCOUNT(param_2)) + LZCOUNT(param_3);
      param_4 = 0;
      if (0x1f < uVar3) {
        param_3 = param_3 << (uVar3 - 0x20 & 0xff);
        uVar4 = 0x80000000 >> (uVar3 - 0x20 & 0xff);
        uVar5 = 0;
        uVar3 = 0;
        while( true ) {
          bVar1 = param_2 - param_3 < (uint)(uVar3 <= param_1);
          bVar6 = param_3 < param_2 || bVar1;
          if (param_3 < param_2 || bVar1) {
            param_2 = (param_2 - param_3) - (uint)(uVar3 > param_1);
            param_1 = param_1 - uVar3;
          }
          bVar7 = CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)bVar6);
          uVar4 = uVar4 * 2 + (uint)bVar6;
          uVar2 = uVar5 * 2;
          bVar1 = CARRY4(uVar5,uVar5);
          uVar5 = uVar5 * 2 + (uint)bVar7;
          if (bVar1 || CARRY4(uVar2,(uint)bVar7)) break;
          uVar2 = param_3 & 1;
          param_3 = param_3 >> 1;
          uVar3 = (uint)(uVar2 != 0) << 0x1f | uVar3 >> 1;
        }
        return CONCAT44(uVar5,uVar4);
      }
      goto LAB_08007a9e;
    }
    if (param_3 != 0) {
      return CONCAT44(param_2,param_1);
    }
  }
  return CONCAT44(param_2,param_1);
}

