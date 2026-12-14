/*
 * ddl/hc32f46x_ddl.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00020cd0 PORT_Init

/* hc32f46x_gpio.c line 278 */

longlong PORT_Init(uint param_1,uint param_2,byte *param_3,uint param_4)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  ushort *puVar4;
  ushort uVar5;
  undefined8 uVar6;
  
  if (((1 < param_1) && (param_1 != 2 && param_1 != 3)) && (param_1 != 4 && param_1 != 5)) {
    assert_00020fd0(param_1,0x116);
  }
  if (2 < (uint)(int)(char)*param_3) {
    assert_00020fd0((int)(char)*param_3,0x118);
  }
  if (2 < (uint)(int)(char)param_3[5]) {
    assert_00020fd0((int)(char)param_3[5],0x119);
  }
  if (1 < (uint)(int)(char)param_3[6]) {
    assert_00020fd0((int)(char)param_3[6],0x11a);
  }
  if (1 < (uint)(int)(char)param_3[1]) {
    assert_00020fd0((int)(char)param_3[1],0x11b);
  }
  if (1 < (uint)(int)(char)param_3[2]) {
    assert_00020fd0((int)(char)param_3[2],0x11c);
  }
  if (1 < (uint)(int)(char)param_3[3]) {
    assert_00020fd0((int)(char)param_3[3],0x11d);
  }
  if (1 < (uint)(int)(char)param_3[4]) {
    assert_00020fd0((int)(char)param_3[4],0x11e);
  }
  if (1 < (uint)(int)(char)param_3[7]) {
    assert_00020fd0((int)(char)param_3[7],0x11f);
  }
  uVar6 = PORT_frag_0002110e();
  uVar2 = (uint)((ulonglong)uVar6 >> 0x20);
  do {
    if ((param_2 & 1 << (uVar2 & 0xff)) != 0) {
      iVar3 = uVar2 * 4 + param_1 * 0x40;
      puVar4 = (ushort *)(DAT_0002111c + iVar3);
      *puVar4 = *puVar4 & 0xbfff | ((short)(char)param_3[1] & 1U) << 0xe;
      *puVar4 = *puVar4 & 0xefff | ((short)(char)param_3[2] & 1U) << 0xc;
      *puVar4 = *puVar4 & 0xfdff | ((short)(char)param_3[3] & 1U) << 9;
      *puVar4 = *puVar4 & 0xffbf | ((short)(char)param_3[4] & 1U) << 6;
      *puVar4 = *puVar4 & 0xfffb | ((short)(char)param_3[6] & 1U) << 2;
      *puVar4 = *puVar4 & 0xffcf | ((short)(char)param_3[5] & 3U) << 4;
      bVar1 = *param_3;
      if (bVar1 == 0) {
        *puVar4 = *puVar4 & 0x7fff;
        uVar5 = *puVar4 & 0xfffd;
LAB_00020e4e:
        *puVar4 = uVar5;
      }
      else {
        if (bVar1 == 2) {
          uVar5 = *puVar4 | 0x8000;
          goto LAB_00020e4e;
        }
        if (bVar1 < 2) {
          *puVar4 = *puVar4 & 0x7fff;
          uVar5 = *puVar4 | 2;
          goto LAB_00020e4e;
        }
      }
      puVar4 = (ushort *)(DAT_00021120 + iVar3);
      *puVar4 = *puVar4 & 0xfeff | ((short)(char)param_3[7] & 1U) << 8;
    }
    uVar2 = uVar2 + 1;
    if (0xf < (int)uVar2) {
      *(undefined2 *)uVar6 = 0xa500;
      return (ulonglong)param_4 << 0x20;
    }
  } while( true );
}

// ===== 00020e72 PORT_DebugPortSetting

/* hc32f46x_gpio.c line 400 */

void PORT_DebugPortSetting(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  ushort *puVar2;
  
  uVar1 = param_1;
  if (0x1f < param_1) {
    uVar1 = assert_00020f66(param_1,400,param_3,param_4,param_4);
  }
  if (1 < param_2) {
    assert_00020f66(uVar1,0x191);
  }
  puVar2 = (ushort *)PORT_DebugPortSetting_frag_00020eb2();
  if (param_2 == 1) {
    uVar1 = param_1 & 0x1f | (uint)*puVar2;
  }
  else {
    uVar1 = (uint)*puVar2 & ~(param_1 & 0x1f);
  }
  PORT_DebugPortSetting_frag_00020ebe(puVar2,uVar1);
  return;
}

// ===== 00020eb2 PORT_DebugPortSetting_frag_00020eb2

/* compiler fragment; callers: PORT_DebugPortSetting */

void PORT_DebugPortSetting_frag_00020eb2(void)

{
  *(undefined2 *)(DAT_0002112c + 8) = 0xa501;
  return;
}

// ===== 00020ebe PORT_DebugPortSetting_frag_00020ebe

/* compiler fragment; callers: PORT_DebugPortSetting */

undefined4 PORT_DebugPortSetting_frag_00020ebe(undefined2 *param_1,undefined2 param_2)

{
  *param_1 = param_2;
  param_1[4] = 0xa500;
  return 0;
}

// ===== 00020eca PORT_SetFunc

/* hc32f46x_gpio.c line 509 (inferred) */

bool PORT_SetFunc(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1;
  if (((1 < param_1) && (param_1 != 2 && param_1 != 3)) && (param_1 != 4 && param_1 != 5)) {
    uVar1 = assert_00020f66(param_1,0x1fd);
  }
  if (((((param_2 != 1 && param_2 != 2) && (param_2 != 4 && param_2 != 8)) &&
       ((param_2 != 0x10 && param_2 != 0x20 &&
        ((param_2 != 0x40 && param_2 != 0x80 && (param_2 != 0x100 && param_2 != 0x200)))))) &&
      (param_2 != 0x400 && param_2 != 0x800)) &&
     ((param_2 != 0x1000 && param_2 != 0x2000 && (param_2 != 0x4000 && param_2 != 0x8000)))) {
    assert_00020f66(uVar1,0x1fe);
  }
  uVar1 = PORT_SetFunc_frag_00020f5a(param_1 << 4);
  return (uVar1 & param_2) != 0;
}

// ===== 00020f5a PORT_SetFunc_frag_00020f5a

/* compiler fragment; callers: PORT_SetFunc */

undefined4 PORT_SetFunc_frag_00020f5a(int param_1)

{
  return *(undefined4 *)(&DAT_40053800 + param_1);
}

// ===== 00020f66 assert_00020f66

/* compiler fragment; callers: PORT_DebugPortSetting,PORT_SetFunc */

void assert_00020f66(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00020f6c PORT_SetBits

/* hc32f46x_gpio.c line 612 (inferred) */

longlong PORT_SetBits(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint *puVar1;
  
  if (((1 < param_1) && (param_1 != 2 && param_1 != 3)) && (param_1 != 4 && param_1 != 5)) {
    assert_00020fa0(param_1,0x264);
  }
  puVar1 = (uint *)(DAT_00021124 + param_1 * 0x10);
  *puVar1 = *puVar1 | param_2;
  return (ulonglong)param_4 << 0x20;
}

// ===== 00020fa0 assert_00020fa0

/* compiler fragment; callers: PORT_ResetBits,PORT_SetBits */

void assert_00020fa0(void)

{
  DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_00021133 + 1);
  return;
}

// ===== 00020fa8 PORT_ResetBits

/* hc32f46x_gpio.c line 636 (inferred) */

longlong PORT_ResetBits(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint *puVar1;
  
  if (((1 < param_1) && (param_1 != 2 && param_1 != 3)) && (param_1 != 4 && param_1 != 5)) {
    assert_00020fa0(param_1,0x27c);
  }
  puVar1 = (uint *)(DAT_00021128 + param_1 * 0x10);
  *puVar1 = *puVar1 | param_2;
  return (ulonglong)param_4 << 0x20;
}

// ===== 00020fd0 assert_00020fd0

/* compiler fragment; callers: PORT_Init */

void assert_00020fd0(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00020fd6 PORT_fn_L725

/* hc32f46x_gpio.c line 725 */

undefined4 PORT_fn_L725(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  ushort *puVar2;
  undefined8 uVar3;
  
  if (((1 < param_1) && (param_1 != 2 && param_1 != 3)) && (param_1 != 4 && param_1 != 5)) {
    DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_00021133 + 1,0x2d5);
  }
  if (((((1 < param_3) && (param_3 != 2 && param_3 != 3)) &&
       ((param_3 != 4 && param_3 != 5 &&
        ((param_3 != 6 && param_3 != 7 && (param_3 != 8 && param_3 != 9)))))) &&
      (param_3 != 10 && param_3 != 0xe)) &&
     ((((((param_3 != 0xf && param_3 != 0x20 && (param_3 != 0x21 && param_3 != 0x22)) &&
         (param_3 != 0x23 && param_3 != 0x24)) &&
        ((param_3 != 0x25 && param_3 != 0x26 && (param_3 != 0x27 && param_3 != 0x28)))) &&
       ((param_3 != 0x29 && param_3 != 0x2a &&
        ((param_3 != 0x2b && param_3 != 0x2c && (param_3 != 0x2d && param_3 != 0x2e)))))) &&
      ((param_3 != 0x2f && param_3 != 0x30 &&
       ((((param_3 != 0x31 && param_3 != 0x32 && (param_3 != 0x33 && param_3 != 0x34)) &&
         (param_3 != 0x35 && param_3 != 0x36)) &&
        ((param_3 != 0x37 && param_3 != 0x38 &&
         ((param_3 != 0x39 && param_3 != 0x3a) && param_3 != 0x3b)))))))))) {
    DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_00021133 + 1,0x2d6);
  }
  if (1 < param_4) {
    DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_00021133 + 1,0x2d7);
  }
  uVar3 = PORT_frag_0002110e();
  uVar1 = (uint)((ulonglong)uVar3 >> 0x20);
  do {
    if ((param_2 & 1 << (uVar1 & 0xff)) != 0) {
      puVar2 = (ushort *)(DAT_00021120 + uVar1 * 4 + param_1 * 0x40);
      *puVar2 = *puVar2 & 0xffc0 | (ushort)param_3 & 0x3f;
      *puVar2 = *puVar2 & 0xfeff | (ushort)(param_4 == 1) << 8;
    }
    uVar1 = uVar1 + 1;
  } while ((int)uVar1 < 0x10);
  *(undefined2 *)uVar3 = 0xa500;
  return 0;
}

// ===== 0002110e PORT_frag_0002110e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: PORT_Init,PORT_fn_L725 */

void PORT_frag_0002110e(void)

{
  *_DAT_00021130 = 0xa501;
  return;
}

// ===== 00021170 assert_00021170

/* compiler fragment; callers: PWC_Fcg0PeriphClockCmd */

void assert_00021170(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00021176 PWC_Fcg0PeriphClockCmd

/* hc32f46x_pwc.c line 655 */

undefined4 PWC_Fcg0PeriphClockCmd(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  uint uVar2;
  
  if (((param_1 & DAT_00021280) != 0) || (uVar2 = DAT_00021280, param_1 == 0)) {
    uVar2 = assert_00021170(DAT_00021280,0x28f);
  }
  if (1 < param_2) {
    assert_00021170(uVar2,0x290);
  }
  puVar1 = DAT_00021284;
  DAT_00021284[4] = DAT_00021288;
  if (param_2 == 1) {
    param_1 = *puVar1 & ~param_1;
  }
  else {
    param_1 = *puVar1 | param_1;
  }
  *puVar1 = param_1;
  puVar1[4] = DAT_0002128c;
  return param_4;
}

// ===== 000211c0 PWC_Fcg1PeriphClockCmd

/* hc32f46x_pwc.c line 712 */

undefined4
PWC_Fcg1PeriphClockCmd(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = nop_00021234(DAT_00021290);
  if ((in_ZR == '\0') || (param_1 == 0)) {
    assert_0002123e(uVar2,0x2c8);
  }
  puVar1 = DAT_00021294;
  if (unaff_r6 != 0) {
    if (unaff_r6 == 1) {
      param_1 = *DAT_00021294 & ~param_1;
      goto LAB_000211f0;
    }
    assert_0002123e();
  }
  param_1 = *puVar1 | param_1;
LAB_000211f0:
  *puVar1 = param_1;
  return param_4;
}

// ===== 000211fa PWC_Fcg2PeriphClockCmd

/* hc32f46x_pwc.c line 761 */

undefined4
PWC_Fcg2PeriphClockCmd(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = nop_00021234(DAT_00021298);
  if ((in_ZR == '\0') || (param_1 == 0)) {
    assert_0002123e(uVar2,0x2f9);
  }
  puVar1 = DAT_0002129c;
  if (unaff_r6 != 0) {
    if (unaff_r6 == 1) {
      param_1 = *DAT_0002129c & ~param_1;
      goto LAB_0002122a;
    }
    assert_0002123e();
  }
  param_1 = *puVar1 | param_1;
LAB_0002122a:
  *puVar1 = param_1;
  return param_4;
}

// ===== 00021234 nop_00021234

/* compiler fragment; callers: PWC_Fcg1PeriphClockCmd,PWC_Fcg2PeriphClockCmd,PWC_Fcg3PeriphClockCmd
    */

void nop_00021234(void)

{
  return;
}

// ===== 0002123e assert_0002123e

/* compiler fragment; callers: PWC_Fcg1PeriphClockCmd,PWC_Fcg2PeriphClockCmd,PWC_Fcg3PeriphClockCmd
    */

void assert_0002123e(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00021244 PWC_Fcg3PeriphClockCmd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hc32f46x_pwc.c line 799 */

undefined4
PWC_Fcg3PeriphClockCmd(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = nop_00021234(DAT_000212a0);
  if ((in_ZR == '\0') || (param_1 == 0)) {
    assert_0002123e(uVar2,799);
  }
  puVar1 = _DAT_000212a4;
  if (unaff_r6 != 0) {
    if (unaff_r6 == 1) {
      param_1 = *_DAT_000212a4 & ~param_1;
      goto LAB_00021274;
    }
    assert_0002123e();
  }
  param_1 = *puVar1 | param_1;
LAB_00021274:
  *puVar1 = param_1;
  return param_4;
}

// ===== 000212e0 SPI_Init

/* hc32f46x_spi.c */

undefined4 SPI_Init(void)

{
  int iVar1;
  uint uVar2;
  char *extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  lit_000217aa();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_000217c0;
  }
  if (in_ZR == '\0') {
    iVar1 = lit_000217b8();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_000217c4;
      iVar1 = DAT_000217c4;
    }
    if (in_ZR == '\0') {
      assert_000217a4(iVar1,0x13e);
    }
  }
  if (1 < (uint)(int)*extraout_r1) {
    assert_000217a4((int)*extraout_r1,0x13f);
  }
  uVar2 = (uint)extraout_r1[1];
  if ((((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) && (uVar2 != 4 && uVar2 != 5)) &&
     (uVar2 != 6 && uVar2 != 7)) {
    assert_000217a4(uVar2,0x140);
  }
  if (1 < (uint)(int)extraout_r1[2]) {
    assert_000217a4((int)extraout_r1[2],0x141);
  }
  uVar2 = (uint)extraout_r1[3];
  if (((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) &&
     ((uVar2 != 4 && uVar2 != 5 && (uVar2 != 6 && uVar2 != 7)))) {
    assert_000217a4(uVar2,0x142);
  }
  if (1 < (uint)(int)extraout_r1[4]) {
    assert_000217a4((int)extraout_r1[4],0x143);
  }
  uVar2 = (uint)extraout_r1[5];
  if (((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) &&
     ((uVar2 != 4 && uVar2 != 5 && (uVar2 != 6 && uVar2 != 7)))) {
    assert_000217a4(uVar2,0x144);
  }
  uVar2 = (uint)extraout_r1[6];
  if ((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) {
    assert_000217a4(uVar2,0x145);
  }
  if (1 < (uint)(int)extraout_r1[7]) {
    assert_000217a4((int)extraout_r1[7],0x146);
  }
  if (1 < (uint)(int)extraout_r1[8]) {
    assert_000217a4((int)extraout_r1[8],0x147);
  }
  if (1 < (uint)(int)extraout_r1[9]) {
    assert_000217a4((int)extraout_r1[9],0x148);
  }
  if (1 < (uint)(int)extraout_r1[10]) {
    assert_000217a4((int)extraout_r1[10],0x149);
  }
  if (1 < (uint)(int)extraout_r1[0xb]) {
    assert_000217a4((int)extraout_r1[0xb],0x14a);
  }
  if (1 < (uint)(int)extraout_r1[0xc]) {
    assert_000217a4((int)extraout_r1[0xc],0x14b);
  }
  if (1 < (uint)(int)extraout_r1[0xd]) {
    assert_000217a4((int)extraout_r1[0xd],0x14c);
  }
  uVar2 = (uint)extraout_r1[0xe];
  if ((((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) && (uVar2 != 4 && uVar2 != 5)) &&
     (uVar2 != 6 && uVar2 != 7)) {
    assert_000217a4(uVar2,0x14d);
  }
  uVar2 = (uint)extraout_r1[0xf];
  if (((((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) &&
       ((uVar2 != 4 && uVar2 != 5 && ((uVar2 != 6 && uVar2 != 7 && (uVar2 != 8 && uVar2 != 9))))))
      && (uVar2 != 10 && uVar2 != 0xb)) &&
     ((uVar2 != 0xc && uVar2 != 0xd && (uVar2 != 0xe && uVar2 != 0xf)))) {
    assert_000217a4(uVar2,0x14e);
  }
  if (1 < (uint)(int)extraout_r1[0x10]) {
    assert_000217a4((int)extraout_r1[0x10],0x14f);
  }
  uVar2 = (uint)extraout_r1[0x11];
  if ((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) {
    assert_000217a4(uVar2,0x150);
  }
  if (1 < (uint)(int)extraout_r1[0x12]) {
    assert_000217a4((int)extraout_r1[0x12],0x151);
  }
  if (1 < (uint)(int)extraout_r1[0x13]) {
    assert_000217a4((int)extraout_r1[0x13],0x152);
  }
  if (1 < (uint)(int)extraout_r1[0x14]) {
    assert_000217a4((int)extraout_r1[0x14],0x153);
  }
  if (1 < (uint)(int)extraout_r1[0x15]) {
    assert_000217a4((int)extraout_r1[0x15],0x154);
  }
  if (1 < (uint)(int)extraout_r1[0x16]) {
    assert_000217a4((int)extraout_r1[0x16],0x155);
  }
  if (1 < (uint)(int)extraout_r1[0x17]) {
    assert_000217a4((int)extraout_r1[0x17],0x156);
  }
  if (1 < (uint)(int)extraout_r1[0x18]) {
    assert_000217a4((int)extraout_r1[0x18],0x157);
  }
  if (1 < (uint)(int)extraout_r1[0x19]) {
    assert_000217a4((int)extraout_r1[0x19],0x158);
  }
  if (extraout_r1[0x14] == '\x01') {
    *(uint *)(unaff_r4 + 0x18) =
         *(uint *)(unaff_r4 + 0x18) & 0xffff7fff | ((int)*extraout_r1 & 1U) << 0xf;
    *(uint *)(unaff_r4 + 0x18) =
         *(uint *)(unaff_r4 + 0x18) & 0xffffbfff | ((int)extraout_r1[2] & 1U) << 0xe;
    *(uint *)(unaff_r4 + 0x18) =
         *(uint *)(unaff_r4 + 0x18) & 0xffffdfff | ((int)extraout_r1[4] & 1U) << 0xd;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0xff8fffff | ((int)extraout_r1[1] & 7U) << 0x14;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0xf8ffffff | ((int)extraout_r1[3] & 7U) << 0x18;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0x8fffffff | ((int)extraout_r1[5] & 7U) << 0x1c;
  }
  else {
    *(uint *)(unaff_r4 + 0x18) = *(uint *)(unaff_r4 + 0x18) & 0xffff7fff;
    *(uint *)(unaff_r4 + 0x18) = *(uint *)(unaff_r4 + 0x18) & 0xffffbfff;
    *(uint *)(unaff_r4 + 0x18) = *(uint *)(unaff_r4 + 0x18) & 0xffffdfff;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xff8fffff;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xf8ffffff;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0x8fffffff;
  }
  if (extraout_r1[0x12] == '\0') {
    *(uint *)(unaff_r4 + 0x18) =
         *(uint *)(unaff_r4 + 0x18) & 0xffffff1f | ((int)extraout_r1[6] & 7U) << 5;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0xfffffeff | ((int)extraout_r1[7] & 1U) << 8;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0xfffffdff | ((int)extraout_r1[8] & 1U) << 9;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0xfffffbff | ((int)extraout_r1[9] & 1U) << 10;
    *(uint *)(unaff_r4 + 0xc) =
         *(uint *)(unaff_r4 + 0xc) & 0xfffff7ff | ((int)extraout_r1[10] & 1U) << 0xb;
  }
  else {
    *(uint *)(unaff_r4 + 0x18) = *(uint *)(unaff_r4 + 0x18) & 0xffffff1f;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xfffffeff;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xfffffdff;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xfffffbff;
    *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xfffff7ff;
  }
  *(uint *)(unaff_r4 + 0xc) =
       *(uint *)(unaff_r4 + 0xc) & 0xffffffbf | ((int)extraout_r1[0xb] & 1U) << 6;
  *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) & 0xfffffffc | (int)extraout_r1[0x11] & 3U;
  *(uint *)(unaff_r4 + 0x18) =
       *(uint *)(unaff_r4 + 0x18) & 0xffffefff | ((int)extraout_r1[0x10] & 1U) << 0xc;
  *(uint *)(unaff_r4 + 0x18) =
       *(uint *)(unaff_r4 + 0x18) & 0xfffff0ff | ((int)extraout_r1[0xf] & 0xfU) << 8;
  *(uint *)(unaff_r4 + 0x18) =
       *(uint *)(unaff_r4 + 0x18) & 0xffffffe3 | ((int)extraout_r1[0xe] & 7U) << 2;
  *(uint *)(unaff_r4 + 0x18) =
       *(uint *)(unaff_r4 + 0x18) & 0xfffffffd | ((int)extraout_r1[0xc] & 1U) << 1;
  *(uint *)(unaff_r4 + 0x18) = *(uint *)(unaff_r4 + 0x18) & 0xfffffffe | (int)extraout_r1[0xd] & 1U;
  *(uint *)(unaff_r4 + 4) = *(uint *)(unaff_r4 + 4) & 0xfffffffe | (int)extraout_r1[0x12] & 1U;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xfffffffd | ((int)extraout_r1[0x13] & 1U) << 1;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xfffffff7 | ((int)extraout_r1[0x14] & 1U) << 3;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xffffff7f | ((int)extraout_r1[0x15] & 1U) << 7;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xffffefff | ((int)extraout_r1[0x16] & 1U) << 0xc;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xffffdfff | ((int)extraout_r1[0x17] & 1U) << 0xd;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xffff7fff | ((int)extraout_r1[0x18] & 1U) << 0xf;
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & 0xffffbfff | ((int)extraout_r1[0x19] & 1U) << 0xe;
  return 0;
}

// ===== 00021764 SPI_Cmd

/* hc32f46x_spi.c (inferred) */

undefined4 SPI_Cmd(void)

{
  int iVar1;
  uint extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  lit_000217aa();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_000217c0;
  }
  if (in_ZR == '\0') {
    iVar1 = lit_000217b8();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_000217c4;
      iVar1 = DAT_000217c4;
    }
    if (in_ZR == '\0') {
      assert_000217a4(iVar1,0x1ea);
    }
  }
  if (1 < extraout_r1) {
    assert_000217a4(extraout_r1,0x1eb);
  }
  *(uint *)(unaff_r4 + 4) = *(uint *)(unaff_r4 + 4) & 0xffffffbf | (extraout_r1 & 1) << 6;
  return 0;
}

// ===== 000217a4 assert_000217a4

/* compiler fragment; callers: SPI_Cmd,SPI_Init */

void assert_000217a4(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 000217aa lit_000217aa

/* compiler fragment; callers: SPI_Cmd,SPI_Init */

undefined4 lit_000217aa(void)

{
  return DAT_000217c8;
}

// ===== 000217b8 lit_000217b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: SPI_Cmd,SPI_Init */

undefined4 lit_000217b8(void)

{
  return _DAT_000217cc;
}

// ===== 000222d6 USART_ClearStatus

undefined4 USART_ClearStatus(undefined4 param_1,int param_2)

{
  uint uVar1;
  int unaff_r4;
  char cVar2;
  
  cVar2 = param_2 == 0x10000 || param_2 == 0x80;
  if ((((param_2 != 0x10000 && param_2 != 0x80) &&
       (cVar2 = param_2 == 2 || param_2 == 0x20, param_2 != 2 && param_2 != 0x20)) &&
      (cVar2 = param_2 == 0x100 || param_2 == 1, param_2 != 0x100 && param_2 != 1)) &&
     (cVar2 = param_2 == 8 || param_2 == 0x40, param_2 != 8 && param_2 != 0x40)) {
    assert_00026c1c();
  }
  lit_00026c0c();
  if (cVar2 == '\0') {
    cVar2 = unaff_r4 == DAT_00026c98;
  }
  if (cVar2 == '\0') {
    lit_00026c14();
    if (cVar2 == '\0') {
      cVar2 = unaff_r4 == DAT_00026fd0;
    }
    if (cVar2 == '\0') {
      return 4;
    }
  }
  if (param_2 == 1) {
    uVar1 = *(uint *)(unaff_r4 + 0xc) | 0x10000;
  }
  else if (param_2 == 2) {
    uVar1 = *(uint *)(unaff_r4 + 0xc) | 0x20000;
  }
  else if (param_2 == 8) {
    uVar1 = *(uint *)(unaff_r4 + 0xc) | 0x80000;
  }
  else {
    if (param_2 != 0x100) {
      return 4;
    }
    uVar1 = *(uint *)(unaff_r4 + 0xc) | 0x100000;
  }
  *(uint *)(unaff_r4 + 0xc) = uVar1;
  return 0;
}

// ===== 000223f2 NVIC_SetPriority_frag

void NVIC_SetPriority_frag(void)

{
  uint uVar1;
  undefined4 in_stack_00000000;
  
  uVar1 = (uint)in_stack_00000000._2_2_;
  if ((int)uVar1 < 0) {
    *(undefined1 *)((uVar1 & 0xf) + DAT_00022294 + -4) = 0xf0;
    return;
  }
  *(undefined1 *)(DAT_00022290 + uVar1) = 0xf0;
  return;
}

// ===== 00022410 NVIC_EnableIRQ_frag

void NVIC_EnableIRQ_frag(void)

{
  uint uVar1;
  undefined4 in_stack_00000000;
  
  uVar1 = (uint)in_stack_00000000._2_2_;
  if (-1 < (int)uVar1) {
    *(int *)(DAT_00022288 + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
  }
  return;
}

// ===== 00022416 NVIC_ClearPendingIRQ_frag

void NVIC_ClearPendingIRQ_frag(void)

{
  uint uVar1;
  undefined4 in_stack_00000000;
  
  uVar1 = (uint)in_stack_00000000._2_2_;
  if (-1 < (int)uVar1) {
    *(int *)(DAT_0002228c + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
  }
  return;
}

// ===== 0002241c nop_0002241c

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void nop_0002241c(void)

{
  return;
}

// ===== 00022434 Uart_ConfigCommon

undefined4 Uart_ConfigCommon(void)

{
  uint uVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int unaff_r5;
  uint uVar9;
  char *unaff_r8;
  char in_ZR;
  char cVar10;
  
  uVar6 = DAT_000269bc;
  uVar5 = DAT_000269b8;
  iVar7 = nop_000269fe(&DAT_000269c4,&DAT_00022500);
  if (in_ZR == '\0') {
    in_ZR = iVar7 == 1;
  }
  if ((in_ZR == '\0') && (iVar7 != 2 && iVar7 != 3)) {
    assert_000269f8(iVar7,0xe0);
  }
  iVar7 = (int)*unaff_r8;
  if ((iVar7 != 2 && iVar7 != 1) && (iVar7 != 0)) {
    assert_000269f8(iVar7,0xe1);
  }
  if (1 < (uint)(int)unaff_r8[4]) {
    assert_000269f8((int)unaff_r8[4],0xe2);
  }
  iVar7 = (int)unaff_r8[5];
  if ((iVar7 != 2 && iVar7 != 1) && (iVar7 != 0)) {
    assert_000269f8(iVar7,0xe3);
  }
  if (1 < (uint)(int)unaff_r8[3]) {
    assert_000269f8((int)unaff_r8[3],0xe4);
  }
  if (1 < (uint)(int)unaff_r8[2]) {
    assert_000269f8((int)unaff_r8[2],0xe5);
  }
  if (1 < (uint)(int)unaff_r8[8]) {
    assert_000269f8((int)unaff_r8[8],0xe6);
  }
  if (1 < (uint)(int)unaff_r8[6]) {
    assert_000269f8((int)unaff_r8[6],0xe7);
  }
  cVar10 = (byte)unaff_r8[7] < 2;
  if (!(bool)cVar10) {
    cVar10 = '\0';
    assert_000269f8();
  }
  lit_00026c0c();
  if (cVar10 == '\0') {
    cVar10 = unaff_r5 == DAT_00026c98;
  }
  if (cVar10 == '\0') {
    lit_00026c14();
    if (cVar10 == '\0') {
      cVar10 = unaff_r5 == DAT_00026e5c;
    }
    if (cVar10 == '\0') {
      return 4;
    }
  }
  if (unaff_r8 == (char *)0x0) {
    return 4;
  }
  *(undefined4 *)(unaff_r5 + 0xc) = 0xfffffff3;
  Uart_ConfigCommon_frag_000269d2();
  cVar10 = unaff_r8[1];
  uVar1 = ((int)unaff_r8[2] & 1U) << 0xc;
  uVar9 = ((int)unaff_r8[3] & 1U) << 0x1c;
  Uart_ConfigCommon_frag_000269ee((int)unaff_r8[4]);
  bVar2 = unaff_r8[5];
  if (bVar2 == 0) {
    uVar9 = uVar6 & 0xeeffebff | uVar1 | uVar9;
  }
  else {
    if (bVar2 == 2) {
      uVar9 = uVar6 & 0xeeffefff | uVar1 | uVar9 | 0x200;
    }
    else {
      if (1 < bVar2) {
        return 4;
      }
      uVar9 = uVar6 & 0xeeffedff | uVar1 | uVar9;
    }
    uVar9 = uVar9 | 0x400;
  }
  cVar3 = unaff_r8[7];
  cVar4 = unaff_r8[6];
  *(uint *)(unaff_r5 + 0x18) = uVar5 & 0xfffffffc | (int)cVar10 & 3U;
  *(uint *)(unaff_r5 + 0xc) = uVar9 & 0x7fff7fff | (int)cVar3 << 0x1f | ((int)cVar4 & 1U) << 0xf;
  uVar8 = Uart_ConfigCommon_frag_000269c8();
  return uVar8;
}

// ===== 0002243e Uart_ConfigCommon_frag1

undefined4 Uart_ConfigCommon_frag1(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int unaff_r4;
  int unaff_r5;
  uint uVar5;
  char cVar6;
  uint extraout_s1;
  undefined8 uVar7;
  undefined8 uVar8;
  
  if (param_1 != 0) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((unaff_r5 != DAT_00026f7c && unaff_r5 != DAT_00026fd4) &&
     (unaff_r5 != DAT_00026f80 && unaff_r5 != DAT_00026e5c)) {
    return 4;
  }
  if (*(int *)(unaff_r5 + 0x14) << 0x1a < 0) {
    uVar1 = USART_UART_Init();
    return uVar1;
  }
  if (-1 < *(int *)(unaff_r5 + 0xc) << 7) {
    uVar1 = USART_SetBaudrate();
    return uVar1;
  }
  uVar5 = 0xffffffff;
  if ((unaff_r5 != DAT_00026f7c && unaff_r5 != DAT_00026fd4) &&
     (unaff_r5 != DAT_00026f80 && unaff_r5 != DAT_00026e5c)) {
    return 4;
  }
  uVar1 = USART_GetStatus();
  uVar7 = __aeabi_ui2d();
  __aeabi_ui2d();
  cVar6 = '\0';
  uVar8 = __aeabi_dmul();
  __aeabi_ddiv((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,(int)((ulonglong)uVar8 >> 0x20)
              );
  USART_frag_00026e90();
  __aeabi_d2f();
  uVar2 = USART_frag_00026e6e();
  if ((cVar6 != '\0') || (cVar6 = extraout_s1 == 0xff, 0xff < extraout_s1)) {
    assert_00026c1c(uVar2,0x693);
    return 4;
  }
  USART_frag_00026e60();
  if (cVar6 == '\0') {
    uVar5 = unaff_r4 * (extraout_s1 + 1);
    iVar3 = __aeabi_uldivmod(uVar5 * 0x400,uVar5 >> 0x16,uVar1,0);
    uVar5 = iVar3 - 0x80;
    if (iVar3 != 0x7f) {
      uVar1 = 1;
      goto LAB_00026d58;
    }
  }
  uVar1 = 0;
LAB_00026d58:
  uVar4 = Uart_frag_00026e80(uVar1);
  *(uint *)(unaff_r5 + 8) = uVar4 & 0xffffff80 | uVar5 & 0x7f;
  *(uint *)(unaff_r5 + 8) = *(uint *)(unaff_r5 + 8) & 0xffff00ff | (extraout_s1 & 0xff) << 8;
  return 0;
}

// ===== 0002244e Uart_ConfigCommon_frag2

undefined4 Uart_ConfigCommon_frag2(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 extraout_r2;
  undefined4 extraout_r2_00;
  uint extraout_r3;
  int unaff_r5;
  undefined8 uVar5;
  
  uVar4 = 0;
  uVar3 = (uint)(param_3 == 1);
  iVar1 = DAT_00026f7c;
  if (unaff_r5 != DAT_00026f7c) {
    iVar1 = DAT_00026c98;
  }
  if (unaff_r5 != DAT_00026f7c && unaff_r5 != iVar1) {
    iVar1 = DAT_00026f80;
    if (unaff_r5 != DAT_00026f80) {
      iVar1 = DAT_00026fd0;
    }
    if (unaff_r5 != DAT_00026f80 && unaff_r5 != iVar1) {
      return 4;
    }
  }
  switch(param_2) {
  case 0:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xfffffffb | uVar3 << 2;
    break;
  case 1:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xffffffdf | uVar3 << 5;
    break;
  case 2:
    uVar5 = nop_00026c00();
    uVar3 = (uint)((ulonglong)uVar5 >> 0x20);
    unaff_r5 = (int)uVar5;
    uVar4 = extraout_r2;
    break;
  case 3:
    uVar2 = *(uint *)(unaff_r5 + 0xc);
    goto LAB_00026bbc;
  case 4:
    uVar3 = uVar3 | *(uint *)(unaff_r5 + 0xc) & 0xfffffffe;
    break;
  case 5:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xfffffffd | uVar3 << 1;
    break;
  case 6:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xffffffef | uVar3 << 4;
    break;
  case 7:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xffffffbf | uVar3 << 6;
    break;
  case 8:
    uVar5 = nop_00026c00();
    uVar2 = (uint)((ulonglong)uVar5 >> 0x20);
    unaff_r5 = (int)uVar5;
    uVar4 = extraout_r2_00;
    uVar3 = extraout_r3;
LAB_00026bbc:
    uVar3 = uVar2 & 0xffffff7f | uVar3 << 7;
    break;
  case 9:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xfffffbff | uVar3 << 10;
    break;
  case 10:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xbfffffff | uVar3 << 0x1e;
    break;
  case 0xb:
    uVar3 = *(uint *)(unaff_r5 + 0xc) & 0xdfffffff | uVar3 << 0x1d;
    break;
  case 0xc:
    *(uint *)(unaff_r5 + 0x10) = uVar3 | *(uint *)(unaff_r5 + 0x10) & 0xfffffffe;
    return 0;
  case 0xd:
    uVar3 = *(uint *)(unaff_r5 + 0x14) & 0xffffffdf | uVar3 << 5;
    goto LAB_00026bf6;
  case 0xe:
    uVar3 = *(uint *)(unaff_r5 + 0x14) & 0xfffffdff | uVar3 << 9;
LAB_00026bf6:
    *(uint *)(unaff_r5 + 0x14) = uVar3;
    return 0;
  default:
    return 4;
  }
  *(uint *)(unaff_r5 + 0xc) = uVar3;
  return uVar4;
}

// ===== 00022830 TIMERA_BaseInit

/* hc32f46x_timera.c */

undefined4 TIMERA_BaseInit(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  bool bVar5;
  char cVar6;
  
  iVar1 = DAT_00022ce8;
  uVar4 = 0;
  bVar5 = param_1 == DAT_00022ce8;
  iVar2 = param_1;
  if (!bVar5) {
    iVar2 = DAT_00022cec;
  }
  cVar6 = bVar5 || param_1 == iVar2;
  if (!bVar5 && param_1 != iVar2) {
    lit_00022c20();
    if (cVar6 == '\0') {
      cVar6 = param_1 == DAT_00022cf0;
    }
    if (cVar6 == '\0') {
      iVar2 = lit_00022cc8();
      if (cVar6 == '\0') {
        cVar6 = param_1 == DAT_00022cf4;
        iVar2 = DAT_00022cf4;
      }
      if (cVar6 == '\0') {
        assert_00022ca8(iVar2,0x158);
      }
    }
  }
  uVar3 = (uint)*param_2;
  cVar6 = uVar3 < 2;
  if ((((!(bool)cVar6) && (cVar6 = uVar3 == 2 || uVar3 == 3, uVar3 != 2 && uVar3 != 3)) &&
      (cVar6 = uVar3 == 4 || uVar3 == 5, uVar3 != 4 && uVar3 != 5)) &&
     ((cVar6 = uVar3 == 6 || uVar3 == 7, uVar3 != 6 && uVar3 != 7 &&
      (cVar6 = (uVar3 == 8 || uVar3 == 9) || uVar3 == 10, (uVar3 != 8 && uVar3 != 9) && uVar3 != 10)
      ))) {
    assert_00022ca8(uVar3,0x159);
  }
  iVar2 = nop_00022dac();
  if (cVar6 == '\0') {
    cVar6 = iVar2 == 1;
  }
  if (cVar6 == '\0') {
    assert_00022ca8(iVar2,0x15a);
  }
  cVar6 = (uint)(int)param_2[2] < 2;
  if (!(bool)cVar6) {
    assert_00022ca8((int)param_2[2],0x15b);
  }
  iVar2 = nop_00022d0c();
  if (cVar6 == '\0') {
    cVar6 = iVar2 == 1;
  }
  if (cVar6 == '\0') {
    assert_00022ca8(iVar2,0x15c);
  }
  *(uint *)(param_1 + 0x80) = *(uint *)(param_1 + 0x80) & 0xffffff0f | ((int)*param_2 & 0xfU) << 4;
  *(uint *)(param_1 + 0x80) = *(uint *)(param_1 + 0x80) & 0xfffffffb | ((int)param_2[1] & 1U) << 2;
  *(uint *)(param_1 + 0x80) = *(uint *)(param_1 + 0x80) & 0xfffffffd | ((int)param_2[2] & 1U) << 1;
  if (param_1 == iVar1 && (int)param_2[3] == 1) {
    uVar4 = 6;
  }
  else {
    *(uint *)(param_1 + 0x80) = *(uint *)(param_1 + 0x80) & 0xfffffff7 | ((int)param_2[3] & 1U) << 3
    ;
  }
  *(uint *)(param_1 + 4) = (uint)*(ushort *)(param_2 + 4);
  return uVar4;
}

// ===== 00022930 TIMERA_Cmd

/* hc32f46x_timera.c (inferred) */

longlong TIMERA_Cmd(void)

{
  int iVar1;
  undefined4 extraout_r1;
  uint in_r3;
  int unaff_r4;
  char in_ZR;
  
  lit_00022974();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_00022cec;
  }
  if (in_ZR == '\0') {
    lit_00022c20();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_00022cf0;
    }
    if (in_ZR == '\0') {
      iVar1 = lit_00022cc8();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_00022cf4;
        iVar1 = DAT_00022cf4;
      }
      if (in_ZR == '\0') {
        assert_0002296c(iVar1,0x1c3);
      }
    }
  }
  *(undefined4 *)(unaff_r4 + 4) = extraout_r1;
  return (ulonglong)in_r3 << 0x20;
}

// ===== 0002296c assert_0002296c

/* compiler fragment; callers: TIMERA_Cmd */

void assert_0002296c(void)

{
  DDL_AssertHandler(DAT_00022cf8);
  return;
}

// ===== 00022974 lit_00022974

/* compiler fragment; callers: TIMERA_Cmd */

undefined4 lit_00022974(void)

{
  return DAT_00022ce8;
}

// ===== 0002297e TIMERA_IrqCmd

/* hc32f46x_timera.c (inferred) */

undefined4 TIMERA_IrqCmd(void)

{
  int iVar1;
  uint extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  lit_00022cde();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_00022cec;
  }
  if (in_ZR == '\0') {
    lit_00022c20();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_00022cf0;
    }
    if (in_ZR == '\0') {
      iVar1 = lit_00022cc8();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_00022cf4;
        iVar1 = DAT_00022cf4;
      }
      if (in_ZR == '\0') {
        assert_00022cfc(iVar1,0x21c);
      }
    }
  }
  if (1 < extraout_r1) {
    assert_00022cfc(extraout_r1,0x21d);
  }
  *(uint *)(unaff_r4 + 0x80) = *(uint *)(unaff_r4 + 0x80) & 0xfffffffe | extraout_r1 & 1;
  return 0;
}

// ===== 000229d4 TIMERA_CompareInit

/* hc32f46x_timera.c */

undefined4 TIMERA_CompareInit(int param_1,uint param_2,ushort *param_3)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  bool bVar4;
  char cVar5;
  
  bVar4 = param_1 == DAT_00022ce8;
  iVar1 = DAT_00022ce8;
  if (!bVar4) {
    iVar1 = DAT_00022cec;
  }
  cVar5 = bVar4 || param_1 == iVar1;
  if (!bVar4 && param_1 != iVar1) {
    iVar1 = lit_00022c20();
    if (cVar5 == '\0') {
      cVar5 = param_1 == DAT_00022cf0;
      iVar1 = DAT_00022cf0;
    }
    if (cVar5 == '\0') {
      iVar1 = lit_00022cc8();
      if (cVar5 == '\0') {
        cVar5 = param_1 == DAT_00022cf4;
        iVar1 = DAT_00022cf4;
      }
      if (cVar5 == '\0') {
        iVar1 = assert_00022bb0(iVar1,0x24a);
      }
    }
  }
  if ((((1 < param_2) && (param_2 != 2 && param_2 != 3)) && (param_2 != 4 && param_2 != 5)) &&
     (param_2 != 6 && param_2 != 7)) {
    assert_00022bb0(iVar1,0x24b);
  }
  if (2 < (uint)(int)(char)param_3[1]) {
    assert_00022bb0((int)(char)param_3[1],0x24c);
  }
  if (2 < (uint)(int)*(char *)((int)param_3 + 3)) {
    assert_00022bb0((int)*(char *)((int)param_3 + 3),0x24d);
  }
  uVar2 = (uint)(char)param_3[2];
  if ((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) {
    assert_00022bb0(uVar2,0x24e);
  }
  uVar2 = (uint)*(char *)((int)param_3 + 5);
  if ((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) {
    assert_00022bb0(uVar2,0x24f);
  }
  iVar1 = (int)(char)param_3[3];
  if ((iVar1 != 0 && iVar1 != 2) && iVar1 != 3) {
    assert_00022bb0(iVar1,0x250);
  }
  if (1 < (uint)(int)*(char *)((int)param_3 + 7)) {
    assert_00022bb0((int)*(char *)((int)param_3 + 7),0x251);
  }
  if (1 < (uint)(int)*(char *)((int)param_3 + 9)) {
    assert_00022bb0((int)*(char *)((int)param_3 + 9),0x252);
  }
  if (1 < (uint)(int)(char)param_3[4]) {
    assert_00022bb0((int)(char)param_3[4],0x253);
  }
  puVar3 = (uint *)(param_1 + 0x140 + param_2 * 4);
  *puVar3 = *puVar3 & 0xfffffffc | (int)(char)param_3[1] & 3U;
  *puVar3 = *puVar3 & 0xfffffff3 | ((int)*(char *)((int)param_3 + 3) & 3U) << 2;
  *puVar3 = *puVar3 & 0xffffffcf | ((int)(char)param_3[2] & 3U) << 4;
  *puVar3 = *puVar3 & 0xffffff3f | ((int)*(char *)((int)param_3 + 5) & 3U) << 6;
  *puVar3 = *puVar3 & 0xfffffcff | ((int)(char)param_3[3] & 3U) << 8;
  if ((param_2 == 0 || param_2 == 2) || (param_2 == 4 || param_2 == 6)) {
    puVar3 = (uint *)(param_1 + 0xc0 + param_2 * 4);
    *puVar3 = *puVar3 & 0xfffffffd | ((int)*(char *)((int)param_3 + 9) & 1U) << 1;
    *puVar3 = *puVar3 & 0xfffffffb | ((int)(char)param_3[4] & 1U) << 2;
    *puVar3 = *puVar3 & 0xfffffffe | (int)*(char *)((int)param_3 + 7) & 1U;
    puVar3 = (uint *)(param_1 + 0x40 + (param_2 + 1) * 4);
    *puVar3 = *puVar3 & 0xffff0000 | (uint)param_3[5];
  }
  puVar3 = (uint *)(param_1 + 0x40 + param_2 * 4);
  *puVar3 = *puVar3 & 0xffff0000 | (uint)*param_3;
  puVar3 = (uint *)(param_1 + 0x100 + param_2 * 4);
  *puVar3 = *puVar3 & 0xfffffffe;
  return 0;
}

// ===== 00022bb0 assert_00022bb0

/* compiler fragment; callers: TIMERA_CompareInit */

void assert_00022bb0(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00022bb6 TIMERA_SetCompareValue

/* hc32f46x_timera.c */

longlong TIMERA_SetCompareValue(void)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint extraout_r2;
  uint in_r3;
  int unaff_r5;
  char in_ZR;
  ulonglong uVar4;
  
  uVar4 = lit_00022cbe();
  iVar3 = (int)(uVar4 >> 0x20);
  iVar1 = (int)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r5 == DAT_00022cec;
    iVar1 = DAT_00022cec;
  }
  if (in_ZR == '\0') {
    iVar1 = lit_00022cb6();
    if (in_ZR == '\0') {
      in_ZR = unaff_r5 == DAT_00022cf0;
      iVar1 = DAT_00022cf0;
    }
    if (in_ZR == '\0') {
      iVar1 = lit_00022cae();
      if (in_ZR == '\0') {
        in_ZR = unaff_r5 == DAT_00022cf4;
        iVar1 = DAT_00022cf4;
      }
      if (in_ZR == '\0') {
        iVar1 = assert_00022ca8(iVar1,0x298);
      }
    }
  }
  if ((((0x1ffffffff < uVar4) && (iVar3 != 2 && iVar3 != 3)) && (iVar3 != 4 && iVar3 != 5)) &&
     (iVar3 != 6 && iVar3 != 7)) {
    assert_00022ca8(iVar1,0x299);
  }
  puVar2 = (uint *)(unaff_r5 + 0x40 + iVar3 * 4);
  *puVar2 = *puVar2 & 0xffff0000 | extraout_r2 & 0xffff;
  return (ulonglong)in_r3 << 0x20;
}

// ===== 00022c20 lit_00022c20

/* compiler fragment; callers:
   TIMERA_BaseInit,TIMERA_Cmd,TIMERA_CompareInit,TIMERA_IrqCmd,TIMERA_fn_22d14 */

undefined4 lit_00022c20(void)

{
  return DAT_00022d04;
}

// ===== 00022c34 TIMERA_CompareCmd

/* hc32f46x_timera.c */

longlong TIMERA_CompareCmd(void)

{
  int iVar1;
  int iVar2;
  uint extraout_r2;
  uint in_r3;
  int unaff_r5;
  char in_ZR;
  ulonglong uVar3;
  undefined8 uVar4;
  
  uVar3 = lit_00022cbe();
  iVar2 = (int)(uVar3 >> 0x20);
  iVar1 = (int)uVar3;
  if (in_ZR == '\0') {
    in_ZR = unaff_r5 == DAT_00022cec;
    iVar1 = DAT_00022cec;
  }
  if (in_ZR == '\0') {
    iVar1 = lit_00022cb6();
    if (in_ZR == '\0') {
      in_ZR = unaff_r5 == DAT_00022cf0;
      iVar1 = DAT_00022cf0;
    }
    if (in_ZR == '\0') {
      iVar1 = lit_00022cae();
      if (in_ZR == '\0') {
        in_ZR = unaff_r5 == DAT_00022cf4;
        iVar1 = DAT_00022cf4;
      }
      if (in_ZR == '\0') {
        iVar1 = assert_00022ca8(iVar1,0x36f);
      }
    }
  }
  if ((((0x1ffffffff < uVar3) && (iVar2 != 2 && iVar2 != 3)) && (iVar2 != 4 && iVar2 != 5)) &&
     (iVar2 != 6 && iVar2 != 7)) {
    assert_00022ca8(iVar1,0x370);
  }
  if (1 < extraout_r2) {
    assert_00022ca8(extraout_r2,0x371);
  }
  uVar4 = nop_00022cd0(0x140);
  *(undefined4 *)uVar4 = (int)((ulonglong)uVar4 >> 0x20);
  return (ulonglong)in_r3 << 0x20;
}

// ===== 00022ca8 assert_00022ca8

/* compiler fragment; callers: TIMERA_BaseInit,TIMERA_CompareCmd,TIMERA_SetCompareValue */

void assert_00022ca8(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00022cae lit_00022cae

/* compiler fragment; callers: TIMERA_CompareCmd,TIMERA_SetCompareValue */

undefined4 lit_00022cae(void)

{
  return DAT_00022d08;
}

// ===== 00022cb6 lit_00022cb6

/* compiler fragment; callers: TIMERA_CompareCmd,TIMERA_SetCompareValue */

undefined4 lit_00022cb6(void)

{
  return DAT_00022d04;
}

// ===== 00022cbe lit_00022cbe

/* compiler fragment; callers: TIMERA_CompareCmd,TIMERA_SetCompareValue */

undefined4 lit_00022cbe(void)

{
  return DAT_00022ce8;
}

// ===== 00022cc8 lit_00022cc8

/* compiler fragment; callers:
   TIMERA_BaseInit,TIMERA_Cmd,TIMERA_CompareInit,TIMERA_IrqCmd,TIMERA_fn_22d14 */

undefined4 lit_00022cc8(void)

{
  return DAT_00022d08;
}

// ===== 00022cd0 nop_00022cd0

/* compiler fragment; callers: TIMERA_CompareCmd */

void nop_00022cd0(void)

{
  return;
}

// ===== 00022cde lit_00022cde

/* compiler fragment; callers: TIMERA_IrqCmd,TIMERA_fn_22d14 */

undefined4 lit_00022cde(void)

{
  return DAT_00022ce8;
}

// ===== 00022cfc assert_00022cfc

/* compiler fragment; callers: TIMERA_IrqCmd,TIMERA_fn_22d14 */

void assert_00022cfc(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00022d0c nop_00022d0c

/* compiler fragment; callers: TIMERA_BaseInit */

void nop_00022d0c(void)

{
  return;
}

// ===== 00022d14 TIMERA_fn_22d14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hc32f46x_timera.c */

undefined4 TIMERA_fn_22d14(void)

{
  int iVar1;
  undefined4 extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  lit_00022cde();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_00022ddc;
  }
  if (in_ZR == '\0') {
    lit_00022c20();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_00022de0;
    }
    if (in_ZR == '\0') {
      iVar1 = lit_00022cc8();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == _DAT_00022de4;
        iVar1 = _DAT_00022de4;
      }
      if (in_ZR == '\0') {
        assert_00022cfc(iVar1,0x545);
      }
    }
  }
  iVar1 = nop_00022d8a();
  if (in_ZR == '\0') {
    in_ZR = iVar1 == 1;
  }
  if (in_ZR == '\0') {
    assert_00022cfc(iVar1,0x546);
  }
  iVar1 = nop_00022dac();
  if (in_ZR == '\0') {
    in_ZR = iVar1 == 1;
  }
  if (in_ZR == '\0') {
    assert_00022cfc(iVar1,0x547);
  }
  iVar1 = nop_00022da4();
  if (in_ZR == '\0') {
    in_ZR = iVar1 == 1;
  }
  if (in_ZR == '\0') {
    assert_00022cfc(iVar1,0x548);
  }
  TIMERA_fn_22d14_frag_00022d92();
  TIMERA_fn_22d14_frag_00022db4();
  *(undefined4 *)(unaff_r4 + 0x84) = extraout_r1;
  return 0;
}

// ===== 00022d8a nop_00022d8a

/* compiler fragment; callers: TIMERA_fn_22d14 */

void nop_00022d8a(void)

{
  return;
}

// ===== 00022d92 TIMERA_fn_22d14_frag_00022d92

/* compiler fragment; callers: TIMERA_fn_22d14 */

void TIMERA_fn_22d14_frag_00022d92(void)

{
  int unaff_r4;
  char *unaff_r5;
  
  *(uint *)(unaff_r4 + 0x84) = *(uint *)(unaff_r4 + 0x84) & 0xfffffffe | (int)*unaff_r5 & 1U;
  return;
}

// ===== 00022da4 nop_00022da4

/* compiler fragment; callers: TIMERA_fn_22d14 */

void nop_00022da4(void)

{
  return;
}

// ===== 00022dac nop_00022dac

/* compiler fragment; callers: TIMERA_BaseInit,TIMERA_fn_22d14 */

void nop_00022dac(void)

{
  return;
}

// ===== 00022db4 TIMERA_fn_22d14_frag_00022db4

/* compiler fragment; callers: TIMERA_fn_22d14 */

void TIMERA_fn_22d14_frag_00022db4(void)

{
  int unaff_r4;
  int unaff_r5;
  
  *(uint *)(unaff_r4 + 0x84) =
       *(uint *)(unaff_r4 + 0x84) & 0xfffffffd | ((int)*(char *)(unaff_r5 + 1) & 1U) << 1;
  return;
}

// ===== 00025320 DDL_AssertHandler

/* assert_failed(file, line) */

void DDL_AssertHandler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 00025324 CLK_HrcCmd_frag_00025324

/* compiler fragment; callers: CLK_HrcCmd */

void CLK_HrcCmd_frag_00025324(void)

{
  *DAT_00025a1c = 0xa501;
  return;
}

// ===== 00025330 CLK_XtalCmd

/* hc32f46x_clk.c line 539 (inferred) */

undefined8 CLK_XtalCmd(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  byte extraout_r1;
  int unaff_r4;
  byte *unaff_r5;
  char cVar4;
  char in_CY;
  undefined8 uStack_18;
  
  iVar1 = nop_0002539e();
  if (iVar1 != 0) {
    in_CY = unaff_r4 != 0;
    cVar4 = '\x01';
    if (unaff_r4 == 1) goto LAB_00025362;
    assert_00025540(iVar1,0x21b);
  }
  uVar2 = (uint)*unaff_r5;
  cVar4 = (*unaff_r5 & 7) == 0;
  if (!(bool)cVar4) {
    iVar1 = CLK_XtalCmd_frag_00025392();
    if (iVar1 == 0) goto LAB_00025362;
    in_CY = (unaff_r5[4] & 2) != 0;
    uVar2 = (uint)unaff_r5[4] << 0x1f;
    cVar4 = uVar2 == 0;
    if ((int)uVar2 < 0) goto LAB_00025362;
  }
  assert_00025540(uVar2,0x21e);
LAB_00025362:
  uVar3 = CLK_frag_000253ae();
  nop_000253bc(uVar3,cVar4 == '\0',unaff_r5[0x10]);
  unaff_r5[0x10] = extraout_r1;
  CLK_frag_00025a14();
  do {
    CLK_GetFlagStatus(0);
    uVar2 = nop_00025532();
    if (in_CY != '\0') {
      return uStack_18;
    }
    in_CY = (unaff_r4 == 1) <= uVar2;
  } while (uVar2 != (unaff_r4 == 1));
  return uStack_18;
}

// ===== 00025392 CLK_XtalCmd_frag_00025392

/* compiler fragment; callers: CLK_XtalCmd */

uint CLK_XtalCmd_frag_00025392(void)

{
  return (*DAT_00025aa4 & 0xff) >> 7;
}

// ===== 0002539e nop_0002539e

/* compiler fragment; callers: CLK_MpllCmd,CLK_XtalCmd */

void nop_0002539e(void)

{
  return;
}

// ===== 000253ae CLK_frag_000253ae

/* compiler fragment; callers: CLK_MpllCmd,CLK_XtalCmd */

void CLK_frag_000253ae(void)

{
  *DAT_00025a1c = 0xa501;
  return;
}

// ===== 000253bc nop_000253bc

/* compiler fragment; callers: CLK_MpllCmd,CLK_XtalCmd */

void nop_000253bc(void)

{
  return;
}

// ===== 000253c4 CLK_UpllCmd_frag_000253c4

/* compiler fragment; callers: CLK_UpllCmd */

void CLK_UpllCmd_frag_000253c4(undefined2 *param_1)

{
  *param_1 = 0xa501;
  return;
}

// ===== 000253d0 CLK_HrcCmd

/* hc32f46x_clk.c line 678 (inferred) */

void CLK_HrcCmd(uint param_1)

{
  undefined2 *puVar1;
  
  if (1 < param_1) {
    assert_00025a02(param_1,0x2a6);
  }
  puVar1 = (undefined2 *)CLK_HrcCmd_frag_00025324();
  *DAT_00025aac = *DAT_00025aac & 0xffffff7f | (param_1 & 1) << 7;
  *puVar1 = 0xa500;
  return;
}

// ===== 000253f4 CLK_MpllConfig

/* hc32f46x_clk.c line 705 */

undefined4 CLK_MpllConfig(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  undefined4 uVar4;
  int extraout_r1;
  uint *unaff_r6;
  char cVar5;
  char cVar6;
  
  if (param_1 == (byte *)0x0) {
    assert_000254c6(0,0x2c1);
  }
  if (0xe < *param_1 - 2) {
    assert_000254c6(*param_1 - 2,0x2c2);
  }
  bVar1 = param_1[1];
  if ((bVar1 == 0) || (0x10 < bVar1)) {
    assert_000254c6(bVar1,0x2c3);
  }
  if (0xe < param_1[2] - 2) {
    assert_000254c6(param_1[2] - 2,0x2c4);
  }
  uVar3 = *(ushort *)(param_1 + 4) - 0x14;
  cVar6 = 0x1cb < uVar3;
  if (0x1cc < uVar3) {
    assert_000254c6(uVar3,0x2c5);
  }
  uVar2 = *(ushort *)(param_1 + 6);
  cVar5 = uVar2 == 0;
  if (!(bool)cVar5) {
    cVar6 = 0x18 < uVar2;
    cVar5 = uVar2 == 0x19;
    if (!(bool)cVar6) goto LAB_0002545c;
  }
  assert_000254c6(uVar2,0x2c6);
LAB_0002545c:
  CLK_frag_00025626();
  if (cVar5 == '\0') {
    uVar4 = DAT_00025ab4;
  }
  else {
    uVar4 = DAT_00025ab0;
  }
  uVar4 = CLK_frag_00025636(uVar4);
  if (cVar6 != '\0') {
    assert_000254c6(uVar4,0x2cc);
  }
  uVar4 = CLK_frag_00025618();
  if (cVar6 != '\0') {
    assert_000254c6(uVar4,0x2cd);
  }
  CLK_frag_000254cc();
  *unaff_r6 = *unaff_r6 & 0xfffffff | (extraout_r1 + -1) * 0x10000000;
  *unaff_r6 = *unaff_r6 & 0xf0ffffff | (param_1[1] - 1 & 0xf) << 0x18;
  *unaff_r6 = *unaff_r6 & 0xff0fffff | (param_1[2] - 1 & 0xf) << 0x14;
  *unaff_r6 = *unaff_r6 & 0xfffe00ff | (*(ushort *)(param_1 + 4) - 1 & 0x1ff) << 8;
  *unaff_r6 = *unaff_r6 & 0xffffffe0 | *(ushort *)(param_1 + 6) - 1 & 0x1f;
  CLK_frag_00025a14();
  return param_4;
}

// ===== 000254c6 assert_000254c6

/* compiler fragment; callers: CLK_MpllConfig,CLK_UpllConfig */

void assert_000254c6(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 000254cc CLK_frag_000254cc

/* compiler fragment; callers: CLK_MpllConfig,CLK_UpllConfig */

void CLK_frag_000254cc(void)

{
  *DAT_00025ab8 = 0xa501;
  return;
}

// ===== 000254da CLK_MpllCmd

/* hc32f46x_clk.c line 748 */

undefined8 CLK_MpllCmd(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  byte extraout_r1;
  int unaff_r4;
  byte *unaff_r5;
  char cVar4;
  char cVar5;
  undefined8 uStack_18;
  
  iVar1 = nop_0002539e();
  if (iVar1 != 0) {
    cVar5 = unaff_r4 != 0;
    cVar4 = '\x01';
    if (unaff_r4 == 1) goto LAB_00025502;
    assert_00025540(iVar1,0x2ec);
  }
  cVar5 = 4 < (*unaff_r5 & 7);
  cVar4 = (*unaff_r5 & 7) == 5;
  if ((bool)cVar4) {
    assert_00025540(5,0x2ee);
  }
LAB_00025502:
  uVar2 = CLK_frag_000253ae();
  nop_000253bc(uVar2,cVar4 == '\0',unaff_r5[4]);
  unaff_r5[4] = extraout_r1;
  CLK_frag_00025a14();
  do {
    CLK_GetFlagStatus(2);
    uVar3 = nop_00025532();
    if (cVar5 != '\0') {
      return uStack_18;
    }
    cVar5 = (unaff_r4 == 1) <= uVar3;
  } while (uVar3 != (unaff_r4 == 1));
  return uStack_18;
}

// ===== 00025532 nop_00025532

/* compiler fragment; callers: CLK_MpllCmd,CLK_SetUsbClkSource,CLK_UpllCmd,CLK_XtalCmd */

void nop_00025532(void)

{
  return;
}

// ===== 00025540 assert_00025540

/* compiler fragment; callers: CLK_MpllCmd,CLK_SysClkConfig,CLK_XtalCmd */

void assert_00025540(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 00025546 CLK_UpllConfig

/* hc32f46x_clk.c line 783 */

undefined4 CLK_UpllConfig(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int extraout_r1;
  int unaff_r6;
  char cVar3;
  char cVar4;
  
  if (param_1 == (byte *)0x0) {
    assert_000254c6(0,0x30f);
  }
  if (0xe < *param_1 - 2) {
    assert_000254c6(*param_1 - 2,0x310);
  }
  if (0xe < param_1[1] - 2) {
    assert_000254c6(param_1[1] - 2,0x311);
  }
  if (0xe < param_1[2] - 2) {
    assert_000254c6(param_1[2] - 2,0x312);
  }
  if (0x1cc < *(ushort *)(param_1 + 4) - 0x14) {
    assert_000254c6(*(ushort *)(param_1 + 4) - 0x14,0x313);
  }
  uVar1 = *(ushort *)(param_1 + 6) - 2;
  cVar4 = 0x16 < uVar1;
  cVar3 = uVar1 == 0x17;
  if ((bool)cVar4) {
    assert_000254c6(uVar1,0x314);
  }
  CLK_frag_00025626();
  if (cVar3 == '\0') {
    uVar2 = DAT_00025ab4;
  }
  else {
    uVar2 = DAT_00025ab0;
  }
  uVar2 = CLK_frag_00025636(uVar2);
  if (cVar4 != '\0') {
    assert_000254c6(uVar2,0x31b);
  }
  uVar2 = CLK_frag_00025618();
  if (cVar4 != '\0') {
    assert_000254c6(uVar2,0x31c);
  }
  CLK_frag_000254cc();
  *(uint *)(unaff_r6 + 4) = *(uint *)(unaff_r6 + 4) & 0xfffffff | (extraout_r1 + -1) * 0x10000000;
  *(uint *)(unaff_r6 + 4) = *(uint *)(unaff_r6 + 4) & 0xf0ffffff | (param_1[1] - 1 & 0xf) << 0x18;
  *(uint *)(unaff_r6 + 4) = *(uint *)(unaff_r6 + 4) & 0xff0fffff | (param_1[2] - 1 & 0xf) << 0x14;
  *(uint *)(unaff_r6 + 4) =
       *(uint *)(unaff_r6 + 4) & 0xfffe00ff | (*(ushort *)(param_1 + 4) - 1 & 0x1ff) << 8;
  *(uint *)(unaff_r6 + 4) =
       *(uint *)(unaff_r6 + 4) & 0xffffffe0 | *(ushort *)(param_1 + 6) - 1 & 0x1f;
  CLK_frag_00025a14();
  return param_4;
}

// ===== 00025618 CLK_frag_00025618

/* compiler fragment; callers: CLK_MpllConfig,CLK_UpllConfig */

undefined8 CLK_frag_00025618(void)

{
  int unaff_r7;
  
  return CONCAT44(DAT_00025ac0,DAT_00025abc + unaff_r7);
}

// ===== 00025626 CLK_frag_00025626

/* compiler fragment; callers: CLK_MpllConfig,CLK_UpllConfig */

ulonglong CLK_frag_00025626(void)

{
  int unaff_r4;
  
  return (ulonglong)CONCAT24(*(undefined2 *)(unaff_r4 + 6),(*DAT_00025aac & 0xff) >> 7);
}

// ===== 00025636 CLK_frag_00025636

/* compiler fragment; callers: CLK_MpllConfig,CLK_UpllConfig */

undefined8 CLK_frag_00025636(uint param_1,uint param_2)

{
  return CONCAT44(DAT_00025ac8,DAT_00025ac4 + param_1 / param_2);
}

// ===== 0002564e CLK_UpllCmd

/* hc32f46x_clk.c line 827 */

longlong CLK_UpllCmd(uint param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 extraout_r1;
  byte *extraout_r2;
  byte extraout_r3;
  char cVar3;
  char in_CY;
  uint uStack_c;
  
  uVar2 = 0;
  if (param_1 != 0) {
    in_CY = param_1 != 0;
  }
  cVar3 = param_1 < 2;
  if (!(bool)cVar3) {
    assert_00025a02(param_1,0x33b);
    uVar2 = extraout_r1;
  }
  CLK_UpllCmd_frag_000253c4(DAT_00025a1c,uVar2,DAT_00025acc);
  *extraout_r2 = cVar3 == '\0' | extraout_r3 & 0xfe;
  CLK_frag_00025a14();
  do {
    CLK_GetFlagStatus(3);
    uVar1 = nop_00025532();
    if (in_CY != '\0') break;
    in_CY = (param_1 == 1) <= uVar1;
  } while (uVar1 != (param_1 == 1));
  return (ulonglong)uStack_c << 0x20;
}

// ===== 0002569e CLK_SetSysClkSource

/* hc32f46x_clk.c line 868 */

void CLK_SetSysClkSource(int param_1)

{
  byte *pbVar1;
  uint uVar2;
  char cVar3;
  
  cVar3 = param_1 == 0;
  nop_000256ec();
  if ((cVar3 == '\0') && (4 < param_1 - 1U)) {
    assert_00025a02(param_1 - 1U,0x364);
  }
  pbVar1 = (byte *)CLK_frag_000257f2();
  *pbVar1 = *pbVar1 & 0xf8 | (byte)param_1 & 7;
  CLK_frag_000257b6();
  switch(*DAT_0002a55c & 7) {
  case 0:
    uVar2 = DAT_0002a564;
    break;
  case 1:
  case 3:
    uVar2 = DAT_0002a568;
    break;
  case 2:
  case 4:
    uVar2 = 0x8000;
    break;
  case 5:
    if ((int)(*DAT_0002a56c << 0x18) < 0) {
      uVar2 = DAT_0002a564;
    }
    else {
      uVar2 = DAT_0002a568;
    }
    uVar2 = ((((*DAT_0002a56c & 0xffff) >> 8) + 1) * (uVar2 / ((*DAT_0002a56c & 0x1f) + 1))) /
            ((*DAT_0002a56c >> 0x1c) + 1);
    break;
  default:
    return;
  }
  *DAT_0002a560 = uVar2;
  return;
}

// ===== 000256ec nop_000256ec

/* compiler fragment; callers: CLK_SetSysClkSource,CLK_SysClkConfig */

void nop_000256ec(void)

{
  return;
}

// ===== 000256f0 nop_000256f0

/* compiler fragment; callers: CLK_SetUsbClkSource */

void nop_000256f0(void)

{
  return;
}

// ===== 000256fe CLK_SysClkConfig

/* hc32f46x_clk.c line 955 (bus dividers) */

void CLK_SysClkConfig(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int extraout_r2;
  int extraout_r2_00;
  int iVar7;
  int iVar8;
  bool bVar9;
  bool bVar10;
  
  uVar2 = nop_000256ec();
  iVar7 = extraout_r2;
  if (param_1 == (char *)0x0) {
    assert_00025540(uVar2,0x3bb);
    iVar7 = extraout_r2_00;
  }
  iVar3 = (int)param_1[3];
  iVar5 = (int)*param_1;
  iVar1 = iVar3 - iVar5;
  iVar8 = iVar3;
  if (iVar5 <= iVar3) {
    iVar8 = (int)param_1[5];
    iVar1 = iVar8 - iVar5;
    iVar7 = iVar8;
  }
  if (iVar1 < 0 == SBORROW4(iVar8,iVar5)) {
    iVar8 = (int)param_1[6];
    bVar10 = SBORROW4(iVar8,iVar5);
    iVar1 = iVar8 - iVar5;
    if (iVar5 <= iVar8) {
      iVar5 = (int)param_1[2];
      bVar10 = SBORROW4(iVar3,iVar5);
      iVar1 = iVar3 - iVar5;
    }
    bVar9 = iVar1 < 0;
    if (bVar9 == bVar10) {
      bVar10 = SBORROW4(iVar7,iVar5);
      bVar9 = iVar7 - iVar5 < 0;
    }
    if (bVar9 == bVar10) {
      uVar6 = param_1[4] - iVar8;
      if (((uVar6 == 3 || uVar6 == 2) || (uVar6 < 2)) ||
         (iVar3 = iVar8 - param_1[4], (iVar3 == 1 || iVar3 == 2) || iVar3 == 3)) goto LAB_0002576e;
    }
  }
  assert_00025540(iVar3,0x3bc);
LAB_0002576e:
  nop_000258e0();
  puVar4 = (uint *)CLK_frag_000257f2();
  *puVar4 = (int)param_1[2] | (int)param_1[3] << 4 | (int)param_1[4] << 8 | (int)param_1[5] << 0xc |
            (int)param_1[6] << 0x10 | (int)param_1[1] << 0x14 | (int)*param_1 << 0x18;
  CLK_frag_000257b6();
  return;
}

// ===== 000257b6 CLK_frag_000257b6

/* compiler fragment; callers: CLK_SetSysClkSource,CLK_SysClkConfig */

void CLK_frag_000257b6(undefined4 param_1,undefined2 *param_2)

{
  undefined4 *unaff_r4;
  uint uStack00000000;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined4 in_stack_00000010;
  
  *param_2 = 0xa500;
  uStack00000000 = 0;
  do {
    uStack00000000 = uStack00000000 + 1;
  } while (uStack00000000 < 0x1000);
  *unaff_r4 = in_stack_00000010;
  unaff_r4[1] = in_stack_0000000c;
  unaff_r4[2] = in_stack_00000008;
  unaff_r4[3] = in_stack_00000004;
  uStack00000000 = 0;
  do {
    uStack00000000 = uStack00000000 + 1;
  } while (uStack00000000 < 0x1000);
  return;
}

// ===== 000257f2 CLK_frag_000257f2

/* compiler fragment; callers: CLK_SetSysClkSource,CLK_SysClkConfig */

void CLK_frag_000257f2(void)

{
  undefined4 *unaff_r4;
  char in_ZR;
  uint in_stack_00000000;
  
  if (in_ZR != '\0') {
    *unaff_r4 = DAT_00025ad4;
    unaff_r4[1] = 0xffffffff;
    unaff_r4[2] = 0xffffffff;
    unaff_r4[3] = 0xffffffff;
    do {
      in_stack_00000000 = in_stack_00000000 + 1;
    } while (in_stack_00000000 < 0x1000);
  }
  *DAT_00025ab8 = 0xa501;
  return;
}

// ===== 00025820 CLK_GetClockFreq

/* hc32f46x_clk.c line 1027 */

undefined4 CLK_GetClockFreq(uint *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  uint uVar2;
  undefined8 uVar3;
  
  if (param_1 == (uint *)0x0) {
    assert_00025a02(0,0x403);
  }
  uVar3 = nop_000258e0();
  switch((int)((ulonglong)uVar3 >> 0x20)) {
  case 0:
    uVar2 = DAT_00025ab4;
    break;
  case 1:
  case 3:
    uVar2 = DAT_00025ab0;
    break;
  case 2:
  case 4:
    uVar2 = 0x8000;
    break;
  default:
    if ((int)(*DAT_00025aa4 << 0x18) < 0) {
      uVar2 = DAT_00025ab4;
    }
    else {
      uVar2 = DAT_00025ab0;
    }
    uVar2 = ((((*DAT_00025aa4 & 0xffff) >> 8) + 1) * (uVar2 / ((*DAT_00025aa4 & 0x1f) + 1))) /
            ((*DAT_00025aa4 >> 0x1c) + 1);
  }
  *param_1 = uVar2;
  uVar3 = nop_000258ec((uint *)uVar3,*param_1,*(uint *)uVar3 >> 0x18);
  param_1[1] = (uint)((ulonglong)uVar3 >> 0x20);
  uVar3 = nop_000258ec((uint *)uVar3,*param_1,*(uint *)uVar3 >> 0x14);
  param_1[2] = (uint)((ulonglong)uVar3 >> 0x20);
  uVar3 = nop_000258ec((undefined4 *)uVar3,*param_1,*(undefined4 *)uVar3);
  puVar1 = (uint *)uVar3;
  param_1[3] = (uint)((ulonglong)uVar3 >> 0x20);
  param_1[4] = *param_1 >> ((*puVar1 & 0x7f) >> 4);
  uVar3 = nop_000258ec(puVar1,*param_1,*puVar1 >> 8);
  param_1[5] = (uint)((ulonglong)uVar3 >> 0x20);
  uVar3 = nop_000258ec((uint *)uVar3,*param_1,*(uint *)uVar3 >> 0xc);
  param_1[6] = (uint)((ulonglong)uVar3 >> 0x20);
  param_1[7] = *param_1 >> (*(uint *)uVar3 >> 0x10 & 7);
  return param_4;
}

// ===== 000258e0 nop_000258e0

/* compiler fragment; callers: CLK_GetClockFreq,CLK_SysClkConfig */

void nop_000258e0(void)

{
  return;
}

// ===== 000258ec nop_000258ec

/* compiler fragment; callers: CLK_GetClockFreq */

void nop_000258ec(void)

{
  return;
}

// ===== 000258f4 CLK_SetUsbClkSource

/* hc32f46x_clk.c */

void CLK_SetUsbClkSource(int param_1)

{
  undefined2 *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;
  byte bVar7;
  char cVar8;
  bool bVar9;
  uint local_1c;
  uint local_18;
  uint local_14;
  
  puVar2 = DAT_00025ad0;
  uVar3 = *DAT_00025ad0;
  cVar8 = 2 < param_1 - 2U;
  uVar4 = nop_000256f0();
  bVar9 = false;
  if (cVar8 != '\0') {
    uVar4 = param_1 - 8;
    bVar9 = 5 < uVar4;
  }
  if (bVar9) {
    assert_00025a02(uVar4,0x498);
  }
  uVar4 = DAT_00025ae0;
  bVar7 = *(byte *)(DAT_00025adc + 0x1a) & 7;
  cVar8 = 4 < bVar7;
  iVar5 = DAT_00025adc;
  if (bVar7 == 5) {
    *puVar2 = *puVar2 | 0x10000;
    puVar2[1] = puVar2[1] | uVar4;
    puVar2[2] = 0xffffffff;
    puVar2[3] = puVar2[3] | 0x13;
    do {
      iVar5 = nop_00025532();
    } while (cVar8 == '\0');
  }
  puVar1 = DAT_00025ab8;
  *DAT_00025ab8 = 0xa501;
  *(byte *)(iVar5 + 0x18) = *(byte *)(iVar5 + 0x18) & 0xf | (byte)(param_1 << 4);
  *puVar1 = 0xa500;
  do {
    nop_00025532();
  } while (cVar8 == '\0');
  *puVar2 = uVar3;
  puVar2[1] = local_14;
  puVar2[2] = local_18;
  puVar2[3] = local_1c;
  do {
    puVar6 = (ushort *)nop_00025532();
    bVar9 = cVar8 == '\0';
    cVar8 = '\0';
  } while (bVar9);
  if ((int)((uint)*puVar6 << 0x1e) < 0) {
    *(byte *)(puVar6 + 0xc) = (byte)puVar6[0xc] & 0xf | 0x40;
  }
  return;
}

// ===== 000259ac CLK_SetPeriClkSource

/* hc32f46x_clk.c line 1261 */

undefined8 CLK_SetPeriClkSource(int param_1)

{
  undefined2 *puVar1;
  ushort *puVar2;
  uint local_10;
  undefined4 uStack_c;
  
  local_10 = 0;
  if ((param_1 != 0) && (5 < param_1 - 8U)) {
    assert_00025a02(param_1 - 8U,0x4ed);
  }
  puVar1 = DAT_00025a1c;
  *DAT_00025a1c = 0xa502;
  puVar2 = DAT_00025ae4;
  *DAT_00025ae4 = *DAT_00025ae4 & 0xfff0 | (ushort)param_1 & 0xf;
  *puVar1 = 0xa500;
  if ((puVar2[0xb] & 7) == 5) {
    local_10 = 0;
    do {
      local_10 = local_10 + 1;
    } while (local_10 < 0x1000);
  }
  return CONCAT44(uStack_c,local_10);
}

// ===== 00025a02 assert_00025a02

/* compiler fragment; callers:
   CLK_GetClockFreq,CLK_GetFlagStatus,CLK_HrcCmd,CLK_SetPeriClkSource,CLK_SetSysClkSource,CLK_SetUsbClkSource,CLK_UpllCmd
    */

void assert_00025a02(void)

{
  DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_00025a6c);
  return;
}

// ===== 00025a14 CLK_frag_00025a14

/* compiler fragment; callers: CLK_MpllCmd,CLK_UpllCmd,CLK_UpllConfig,CLK_XtalCmd */

void CLK_frag_00025a14(undefined2 *param_1)

{
  *param_1 = 0xa500;
  return;
}

// ===== 00025a20 CLK_GetFlagStatus

/* hc32f46x_clk.c */

ulonglong CLK_GetFlagStatus(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = DAT_00025ae8;
  if (param_1 == 0) {
LAB_00025a42:
    switch(param_1) {
    case 0:
      uVar2 = (uint)*pbVar1;
      goto LAB_00025a66;
    case 1:
      goto switchD_00025a46_caseD_1;
    case 2:
switchD_00025a46_caseD_2:
      uVar2 = (uint)(*pbVar1 >> 5);
      goto LAB_00025a66;
    case 3:
switchD_00025a46_caseD_3:
      uVar2 = (uint)(*pbVar1 >> 6);
      goto LAB_00025a66;
    default:
switchD_00025a46_default:
      uVar2 = (uint)pbVar1[5];
      goto LAB_00025a66;
    }
  }
  if (param_1 != 1) {
    if (param_1 == 2) goto switchD_00025a46_caseD_2;
    if (param_1 == 3) goto switchD_00025a46_caseD_3;
    if (param_1 != 4) {
      assert_00025a02(param_1,0x5e4);
      goto LAB_00025a42;
    }
    goto switchD_00025a46_default;
  }
switchD_00025a46_caseD_1:
  uVar2 = (uint)(*pbVar1 >> 3);
LAB_00025a66:
  return CONCAT44(param_4,uVar2) & 0xffffffff00000001;
}

// ===== 00025aec SRAM_SetWait

void SRAM_SetWait(int param_1)

{
  EFM_Unlock();
  *DAT_00025c90 = *DAT_00025c90 & 0xffffff0f | param_1 << 4;
  EFM_frag_00025b24();
  return;
}

// ===== 00025b08 EFM_Unlock

/* keys 0x0123 / 0x3210 */

undefined4 EFM_Unlock(void)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = DAT_00025c94;
  uVar2 = 0;
  if (*DAT_00025c94 == 0) {
    *DAT_00025c94 = 0x123;
    *piVar1 = 0x3210;
    if (*piVar1 == 0) {
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ===== 00025b24 EFM_frag_00025b24

/* compiler fragment; callers: Buzzer_TimInit,EFM_ProgramBuffer,EFM_SingleProgram,SRAM_SetWait */

bool EFM_frag_00025b24(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_00025c94;
  iVar2 = *DAT_00025c94;
  if (iVar2 == 1) {
    *DAT_00025c94 = 0;
    piVar1 = (int *)*piVar1;
  }
  return iVar2 == 1 && piVar1 == (int *)0x0;
}

// ===== 00025b38 EFM_SingleProgram

int EFM_SingleProgram(uint param_1)

{
  undefined4 *puVar1;
  uint *puVar2;
  int iVar3;
  
  EFM_Unlock();
  iVar3 = EFM_WaitReady();
  puVar2 = DAT_00025c98;
  if (iVar3 == 0) {
    *DAT_00025c98 = *DAT_00025c98 | 1;
    *puVar2 = *puVar2 & 0xffffff8f | 0x40;
    puVar1 = (undefined4 *)((param_1 & 0xffffe000) + 4);
    *puVar1 = 0xffffffff;
    iVar3 = EFM_WaitReady(0xffffffff,puVar1);
    *puVar2 = *puVar2 & 0xffffff8f;
    *puVar2 = *puVar2 & 0xfffffffe;
  }
  EFM_frag_00025b24();
  return iVar3;
}

// ===== 00025b86 EFM_ProgramBuffer

undefined8 EFM_ProgramBuffer(uint *param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint unaff_r5;
  uint uVar4;
  
  if (((uint)param_1 & 3) == 0) {
    uVar4 = param_3 & 3;
    puVar2 = param_1;
    if (uVar4 != 0) {
      puVar2 = *(uint **)(param_2 + (param_3 >> 2) * 4);
      unaff_r5 = -1 << (uVar4 << 3) | (uint)puVar2;
    }
    EFM_Unlock(puVar2);
    iVar1 = EFM_WaitReady();
    puVar2 = DAT_00025c98;
    if (iVar1 == 0) {
      DAT_00025c98[2] = 0x3f;
      *puVar2 = *puVar2 | 1;
      *puVar2 = *puVar2 & 0xffffff8f | 0x20;
      for (uVar3 = 0; uVar3 < param_3 >> 2; uVar3 = uVar3 + 1) {
        *param_1 = *(uint *)(param_2 + uVar3 * 4);
        do {
        } while (-1 < (int)(puVar2[1] << 0x17));
        if ((int)(puVar2[1] << 0x1c) < 0) {
          iVar1 = 1;
          break;
        }
        param_1 = param_1 + 1;
        puVar2[2] = puVar2[2] | 0x10;
      }
      if (uVar4 != 0) {
        *param_1 = unaff_r5;
        do {
        } while (-1 < (int)(puVar2[1] << 0x17));
        if ((int)(puVar2[1] << 0x1c) < 0) {
          iVar1 = 1;
        }
        puVar2[2] = puVar2[2] | 0x10;
      }
      *puVar2 = *puVar2 & 0xffffff8f;
      *puVar2 = *puVar2 & 0xfffffffe;
      EFM_frag_00025b24();
    }
  }
  else {
    iVar1 = 1;
  }
  return CONCAT44(param_4,iVar1);
}

// ===== 00025c42 EFM_WaitReady

undefined4 EFM_WaitReady(void)

{
  uint *puVar1;
  bool bVar2;
  int local_4;
  
  puVar1 = DAT_00025c9c;
  local_4 = 0;
  while (-1 < (int)(*DAT_00025c9c << 0x17)) {
    bVar2 = local_4 == 1000;
    local_4 = local_4 + 1;
    if (bVar2) {
      return 3;
    }
  }
  if ((int)(*DAT_00025c9c << 0x1b) < 0) {
    DAT_00025c9c[1] = DAT_00025c9c[1] | 0x10;
  }
  if ((*puVar1 & 0x3f) == 0) {
    return 0;
  }
  puVar1[1] = puVar1[1] | 0x3f;
  return 1;
}

// ===== 00025ca0 SRAM_Init

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hc32f46x_sram.c line 243 */

undefined4 SRAM_Init(byte *param_1)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  uVar2 = (uint)(char)param_1[1];
  if ((((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) && (uVar2 != 4 && uVar2 != 5)) &&
     (uVar2 != 6 && uVar2 != 7)) {
    assert_00025d86(uVar2,0xf3);
  }
  uVar2 = (uint)(char)param_1[2];
  if (((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) &&
     ((uVar2 != 4 && uVar2 != 5 && (uVar2 != 6 && uVar2 != 7)))) {
    assert_00025d86(uVar2,0xf4);
  }
  uVar2 = (uint)(char)param_1[3];
  if ((1 < uVar2) && (uVar2 != 2 && uVar2 != 3)) {
    assert_00025d86(uVar2,0xf5);
  }
  if (1 < (uint)(int)(char)param_1[4]) {
    assert_00025d86((int)(char)param_1[4],0xf6);
  }
  if (1 < (uint)(int)(char)param_1[5]) {
    assert_00025d86((int)(char)param_1[5],0xf7);
  }
  puVar1 = _DAT_00025d8c;
  uVar2 = (uint)*param_1;
  if (uVar2 == 0) {
    return 4;
  }
  _DAT_00025d8c[1] = 0x77;
  puVar1[3] = 0x77;
  do {
    if ((int)(uVar2 << 0x1f) < 0) {
      *puVar1 = *puVar1 | ((int)(char)param_1[1] | (int)(char)param_1[2] << 4) <<
                          ((uVar3 & 0x1f) << 3);
    }
    uVar2 = uVar2 >> 1;
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 4);
  puVar1[2] = puVar1[2] & 0xfffffffe | (int)(char)param_1[5] & 1U;
  puVar1[1] = 0x76;
  puVar1[3] = 0x76;
  return 0;
}

// ===== 00025d86 assert_00025d86

/* compiler fragment; callers: SRAM_Init */

void assert_00025d86(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 000261b8 ADC_Task

/* FreeRTOS task "ADC Task" */

void ADC_Task(void)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  longlong lVar6;
  
  iVar2 = DAT_000262e0;
  pcVar1 = DAT_000262ac;
LAB_000261d0:
  do {
    while( true ) {
      do {
        do {
          while( true ) {
            do {
              iVar3 = xQueueReceive(*(undefined4 *)(pcVar1 + 0xc),0xffffffff);
            } while (iVar3 != 1);
            Filter_Update(pcVar1 + 0x6c,*(undefined2 *)(pcVar1 + 4));
            iVar3 = Filter_Get(pcVar1 + 0x6c);
            lVar6 = ((ulonglong)((longlong)iVar3 * 33000) >> 0xc) * 0x2b;
            lVar6 = __aeabi_uldivmod((int)lVar6,(int)((ulonglong)lVar6 >> 0x20),10,0);
            uVar4 = __aeabi_uldivmod((int)(lVar6 + 5),(int)((ulonglong)(lVar6 + 5) >> 0x20),10,0);
            *(undefined4 *)(pcVar1 + 0x10) = uVar4;
            iVar3 = Board_IsSingle();
            if (iVar3 != 0) break;
            PORT_SetBits(0,0x8000);
          }
        } while (*pcVar1 != '\0');
        uVar5 = StartTask_GetTicks();
        *(uint *)(pcVar1 + 0x14) = uVar5;
      } while ((uVar5 < 0xfa1) && (*(uint *)(pcVar1 + 0x10) < 0x1b59));
      *pcVar1 = '\x01';
      if (*(uint *)(pcVar1 + 0x10) < 0x1b59) {
        PORT_SetBits(0,0x8000);
      }
      if (5999 < *(uint *)(pcVar1 + 0x10)) break;
LAB_00026294:
      *(undefined4 *)(iVar2 + 0x30) = 10000;
    }
    if ((*(uint *)(pcVar1 + 0x10) < 0x1771) || (9999 < *(uint *)(pcVar1 + 0x10))) {
      if ((*(uint *)(pcVar1 + 0x10) < 0x2711) || (12999 < *(uint *)(pcVar1 + 0x10)))
      goto LAB_00026294;
      if (*(char *)(iVar2 + 7) != '\x01') {
        *(undefined **)(iVar2 + 0x30) = &DAT_00008ca0;
        goto LAB_000261d0;
      }
    }
    *(undefined4 *)(iVar2 + 0x30) = 18000;
  } while( true );
}

// ===== 000269c8 Uart_ConfigCommon_frag_000269c8

/* compiler fragment; callers: Uart_ConfigCommon */

undefined4 Uart_ConfigCommon_frag_000269c8(void)

{
  int unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r9;
  
  *(undefined4 *)(unaff_r4 + 0x10) = unaff_r5;
  *(undefined4 *)(unaff_r4 + 0x14) = unaff_r9;
  return 0;
}

// ===== 000269d2 Uart_ConfigCommon_frag_000269d2

/* compiler fragment; callers: Uart_ConfigCommon */

void Uart_ConfigCommon_frag_000269d2(void)

{
  int unaff_r4;
  
  *(undefined4 *)(unaff_r4 + 0xc) = 0x80000000;
  *(undefined4 *)(unaff_r4 + 0x10) = 0;
  *(undefined4 *)(unaff_r4 + 0x14) = 0;
  *(undefined4 *)(unaff_r4 + 8) = 0xffff;
  *(undefined4 *)(unaff_r4 + 0x18) = 0;
  return;
}

// ===== 000269ee Uart_ConfigCommon_frag_000269ee

/* compiler fragment; callers: Uart_ConfigCommon */

int Uart_ConfigCommon_frag_000269ee(void)

{
  char *unaff_r8;
  
  return (int)*unaff_r8;
}

// ===== 000269f8 assert_000269f8

/* compiler fragment; callers: Uart_ConfigCommon */

void assert_000269f8(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 000269fe nop_000269fe

/* compiler fragment; callers: Uart_ConfigCommon */

void nop_000269fe(void)

{
  return;
}

// ===== 00026a0c USART_FuncCmd

/* hc32f46x_usart.c (inferred) */

bool USART_FuncCmd(uint *param_1,uint param_2)

{
  uint *puVar1;
  bool bVar2;
  char cVar3;
  
  bVar2 = param_1 == DAT_00026f7c;
  puVar1 = DAT_00026f7c;
  if (!bVar2) {
    puVar1 = DAT_00026c98;
  }
  cVar3 = bVar2 || param_1 == puVar1;
  if (!bVar2 && param_1 != puVar1) {
    lit_00026c14();
    if (cVar3 == '\0') {
      cVar3 = param_1 == DAT_00026fd0;
    }
    if (cVar3 == '\0') {
      DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_00026c28,0x1e2);
    }
  }
  if ((((param_2 != 0x10000 && param_2 != 0x80) && (param_2 != 2 && param_2 != 0x20)) &&
      (param_2 != 0x100 && param_2 != 1)) && (param_2 != 8 && param_2 != 0x40)) {
    DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_00026c28,0x1e3);
  }
  return (*param_1 & param_2) != 0;
}

// ===== 00026c00 nop_00026c00

/* compiler fragment; callers: Uart_ConfigCommon_frag2 */

void nop_00026c00(void)

{
  return;
}

// ===== 00026c0c lit_00026c0c

/* compiler fragment; callers: USART_ClearStatus,Uart_ConfigCommon */

undefined4 lit_00026c0c(void)

{
  return DAT_00026f7c;
}

// ===== 00026c14 lit_00026c14

/* compiler fragment; callers:
   USART_ClearStatus,USART_FuncCmd,USART_GetStatus,USART_RecData,Uart_ConfigCommon */

undefined4 lit_00026c14(void)

{
  return DAT_00026f80;
}

// ===== 00026c1c assert_00026c1c

/* compiler fragment; callers:
   USART_ClearStatus,USART_GetStatus,USART_RecData,USART_UART_Init,Uart_ConfigCommon_frag1 */

void assert_00026c1c(void)

{
  DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_00026c28);
  return;
}

// ===== 00026c64 lit_00026c64

/* compiler fragment; callers: USART_GetStatus,USART_RecData */

undefined4 lit_00026c64(void)

{
  return DAT_00026f7c;
}

// ===== 00026c6e USART_RecData

/* hc32f46x_usart.c */

uint USART_RecData(void)

{
  int iVar1;
  int unaff_r4;
  char in_ZR;
  
  lit_00026c64();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_00026c98;
  }
  if (in_ZR == '\0') {
    iVar1 = lit_00026c14();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_00026fd0;
      iVar1 = DAT_00026fd0;
    }
    if (in_ZR == '\0') {
      assert_00026c1c(iVar1,0x5a2);
    }
  }
  return (*(uint *)(unaff_r4 + 4) & 0x1ffffff) >> 0x10;
}

// ===== 00026d88 USART_SetBaudrate

/* hc32f46x_usart.c */

undefined8 USART_SetBaudrate(int param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char cVar5;
  uint extraout_s1;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined4 local_28;
  
  iVar2 = DAT_00026f7c;
  if (param_1 != DAT_00026f7c) {
    iVar2 = DAT_00026fd4;
  }
  uVar4 = 0xffffffff;
  if (param_1 == DAT_00026f7c || param_1 == iVar2) {
LAB_00026dac:
    uVar1 = USART_GetStatus(param_1);
    iVar2 = (*(int *)(param_1 + 0xc) << 0x10) >> 0x1f;
    uVar6 = __aeabi_ui2d(uVar1);
    local_28 = (undefined4)uVar6;
    uVar7 = __aeabi_ui2d(param_2);
    uVar7 = __aeabi_dmul((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,DAT_00026fdc);
    uVar8 = __aeabi_ui2d(-iVar2);
    cVar5 = '\0';
    uVar8 = __aeabi_dadd(0,0x40000000,(int)uVar8,(int)((ulonglong)uVar8 >> 0x20));
    uVar7 = __aeabi_dmul((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),(int)uVar7,
                         (int)((ulonglong)uVar7 >> 0x20));
    __aeabi_ddiv(local_28,(int)((ulonglong)uVar6 >> 0x20),(int)uVar7,(int)((ulonglong)uVar7 >> 0x20)
                );
    USART_frag_00026e90();
    __aeabi_d2f();
    USART_frag_00026e6e();
    if ((cVar5 == '\0') && (cVar5 = extraout_s1 == 0xff, extraout_s1 < 0x100)) {
      USART_frag_00026e60();
      if (cVar5 == '\0') {
        uVar4 = param_2 * (extraout_s1 + 1) * (iVar2 + 2);
        iVar2 = __aeabi_uldivmod(uVar4 * 0x800,uVar4 >> 0x15,uVar1,0);
        uVar4 = iVar2 - 0x80;
        if (iVar2 == 0x7f) goto LAB_00026e3e;
        uVar1 = 1;
      }
      else {
LAB_00026e3e:
        uVar1 = 0;
      }
      uVar3 = Uart_frag_00026e80(uVar1);
      *(uint *)(param_1 + 8) = uVar3 & 0xffffff80 | uVar4 & 0x7f;
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xffff00ff | (extraout_s1 & 0xff) << 8;
      uVar1 = 0;
      goto LAB_00026e58;
    }
  }
  else {
    iVar2 = DAT_00026f80;
    if (param_1 != DAT_00026f80) {
      iVar2 = DAT_00026e5c;
    }
    local_28 = param_3;
    if (param_1 == DAT_00026f80 || param_1 == iVar2) goto LAB_00026dac;
  }
  uVar1 = 4;
LAB_00026e58:
  return CONCAT44(local_28,uVar1);
}

// ===== 00026e60 USART_frag_00026e60

/* compiler fragment; callers: USART_SetBaudrate,USART_UART_Init,Uart_ConfigCommon_frag1 */

void USART_frag_00026e60(undefined4 param_1,undefined4 param_2)

{
  uint in_fpscr;
  
  VectorUnsignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
  return;
}

// ===== 00026e6e USART_frag_00026e6e

/* compiler fragment; callers: USART_SetBaudrate,USART_UART_Init,Uart_ConfigCommon_frag1 */

void USART_frag_00026e6e(undefined4 param_1)

{
  VectorFloatToUnsigned(param_1,3);
  return;
}

// ===== 00026e80 Uart_frag_00026e80

/* compiler fragment; callers: USART_SetBaudrate,Uart_ConfigCommon_frag1 */

undefined4 Uart_frag_00026e80(int param_1)

{
  int unaff_r5;
  
  *(uint *)(unaff_r5 + 0xc) = *(uint *)(unaff_r5 + 0xc) & 0xdfffffff | param_1 << 0x1d;
  return *(undefined4 *)(unaff_r5 + 8);
}

// ===== 00026e90 USART_frag_00026e90

/* compiler fragment; callers: USART_SetBaudrate,USART_UART_Init,Uart_ConfigCommon_frag1 */

longlong USART_frag_00026e90(uint param_1,uint param_2)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  bool bVar13;
  
  if (-1 < (int)(param_2 ^ DAT_00026fe0)) {
    iVar11 = param_2 - DAT_00026fe0;
    uVar10 = param_1;
    uVar3 = 0;
    uVar6 = DAT_00026fe0;
    if (param_2 < DAT_00026fe0) {
      uVar10 = 0;
      param_2 = param_2 - iVar11;
      uVar6 = DAT_00026fe0 + iVar11;
      uVar3 = param_1;
    }
    if (param_2 << 1 < 0xffe00000 && 0x1fffff < uVar6 * 2) {
      uVar7 = (param_2 >> 0x14) - (uVar6 >> 0x14);
      if (0x35 < (int)uVar7) goto LAB_0002ca9c;
      uVar6 = (uVar6 << 0xb | 0x80000000) >> 0xb;
    }
    else {
      if (0xffdfffff < param_2 << 1) {
        return CONCAT44(param_2,uVar10);
      }
      if (uVar3 == 0 && (uVar6 & 0x7fffffff) == 0) {
LAB_0002ca9c:
        return CONCAT44(param_2,uVar10);
      }
      if (param_2 * 2 < 0x200001 && param_2 * -2 != -0x200000) {
        bVar13 = CARRY4(uVar10,uVar3);
        uVar10 = uVar10 + uVar3;
        param_2 = param_2 + (uVar6 & 0x7fffffff) + (uint)bVar13;
        goto LAB_0002ca9c;
      }
      uVar6 = uVar6 & 0x7fffffff;
      uVar7 = (param_2 >> 0x14) - 1;
      if (0x34 < (int)uVar7) goto LAB_0002ca9c;
    }
    uVar5 = (int)(param_2 << 0xb | 0x80000000) >> 0xb;
    uVar12 = uVar7 - 0x20;
    if (uVar12 == 0 || (int)uVar7 < 0x20) {
      uVar12 = uVar3 >> (uVar7 & 0xff);
      uVar4 = (uVar3 >> (uVar7 & 0x1f) | uVar3 << 0x20 - (uVar7 & 0x1f)) ^ uVar12;
      uVar6 = uVar6 >> (uVar7 & 0x1f) | uVar6 << 0x20 - (uVar7 & 0x1f);
      uVar8 = (uVar6 << (uVar7 & 0xff)) >> (uVar7 & 0xff);
      uVar7 = uVar12 ^ uVar6 ^ uVar8;
      uVar6 = uVar10 + uVar7;
      uVar3 = uVar5 + uVar8 + (uint)CARRY4(uVar10,uVar7);
      if (!CARRY4(uVar5,uVar8) && !CARRY4(uVar5 + uVar8,(uint)CARRY4(uVar10,uVar7)))
      goto LAB_0002ca50;
    }
    else {
      uVar7 = uVar6 >> (uVar12 & 0xff);
      uVar4 = (uVar6 >> (uVar12 & 0x1f) | uVar6 << 0x20 - (uVar12 & 0x1f)) ^ uVar7;
      if (uVar3 != 0) {
        uVar4 = uVar4 | 1;
      }
      uVar6 = uVar10 + uVar7;
      uVar3 = uVar5 + CARRY4(uVar10,uVar7);
      if (!CARRY4(uVar5,(uint)CARRY4(uVar10,uVar7))) goto LAB_0002ca50;
    }
    uVar10 = uVar3 & 1;
    uVar3 = uVar3 >> 1;
    bVar2 = (byte)uVar6;
    uVar6 = (uint)(uVar10 != 0) << 0x1f | uVar6 >> 1;
    uVar10 = uVar4 & 1;
    uVar4 = (uint)(bVar2 & 1) << 0x1f | uVar4 >> 1;
    if (uVar10 != 0) {
      uVar4 = uVar4 | 1;
    }
LAB_0002ca50:
    bVar13 = 0x80000000 < uVar4 || uVar4 + 0x80000000 < (uint)((uVar6 & 1) != 0);
    uVar10 = uVar3 + 0x100000 + (param_2 & 0xfff00000) + (uint)CARRY4(uVar6,(uint)bVar13);
    if (uVar10 * 2 < 0xffe00000) {
      return CONCAT44(uVar10,uVar6 + bVar13);
    }
    return (ulonglong)(uVar10 & 0xfff00000) << 0x20;
  }
  uVar6 = DAT_00026fe0 ^ 0x80000000;
  uVar3 = param_1;
  uVar10 = 0;
  if (param_2 < uVar6) {
    uVar10 = param_2 - uVar6 ^ 0x80000000;
    uVar3 = 0;
    param_2 = param_2 - uVar10;
    uVar6 = uVar6 + uVar10;
    uVar10 = param_1;
  }
  uVar7 = param_2;
  if (param_2 << 1 < 0xffe00000 && 0x1fffff < uVar6 * 2) {
    uVar5 = param_2 >> 0x14;
    uVar12 = uVar5 - (uVar6 >> 0x14);
    if (0x36 < (int)uVar12) goto LAB_0002c978;
    if ((int)uVar12 < 2) {
      uVar6 = uVar6 << 0xb | 0x80000000 | uVar10 >> 0x15;
      if (uVar12 == 1) {
        uVar10 = uVar10 << 10;
        uVar6 = uVar6 >> 1;
      }
      else {
        uVar10 = uVar10 << 0xb;
      }
      uVar12 = uVar3 >> 0x15;
      uVar7 = uVar3 * 0x800;
      uVar3 = uVar7 - uVar10;
      uVar10 = ((param_2 << 0xb | 0x80000000 | uVar12) - uVar6) - (uint)(uVar7 < uVar10);
      uVar6 = uVar5 << 0x14;
      if (-1 < (int)uVar10) {
        if (uVar10 == 0) {
          iVar11 = LZCOUNT(uVar3);
          uVar10 = uVar3 << iVar11;
          uVar7 = 0;
          if (uVar10 == 0) goto LAB_0002c978;
          uVar3 = 0;
          iVar11 = iVar11 + 0x20;
        }
        else {
          iVar11 = LZCOUNT(uVar10);
          uVar10 = uVar10 << iVar11 | uVar3 >> (0x20U - iVar11 & 0xff);
          uVar3 = uVar3 << iVar11;
        }
        uVar5 = -((int)param_2 >> 0x1f) | uVar5 << 0x15;
        uVar6 = uVar5 + iVar11 * -0x200000;
        uVar12 = uVar6 & 0xfffffffe;
        uVar7 = ((int)param_2 >> 0x1f) * -0x80000000;
        uVar6 = uVar6 >> 1 | uVar7;
        if (uVar5 < (uint)(iVar11 * 0x200000) || uVar12 == 0) {
          uVar12 = 0x200000 - uVar12 >> 0x15;
          uVar6 = uVar10 >> (uVar12 & 0x1f);
          uVar5 = uVar10 << 0x20 - (uVar12 & 0x1f);
          uVar10 = uVar10 >> (uVar12 & 0xff);
          uVar3 = uVar3 >> (uVar12 & 0xff) ^ (uVar6 | uVar5) ^ uVar10;
          uVar6 = uVar7;
        }
      }
      uVar7 = uVar3 >> 0xb | uVar10 << 0x15;
      bVar13 = (uVar3 >> 10 & 1) != 0 && (uVar3 >> 0xb & 1) != 0;
      uVar3 = uVar7 + bVar13;
      uVar7 = uVar6 + ((uVar10 & 0x7fffffff) >> 0xb) + (uint)CARRY4(uVar7,(uint)bVar13);
      goto LAB_0002c978;
    }
    uVar5 = (uVar6 << 0xb | 0x80000000) >> 0xb;
LAB_0002c90e:
    uVar7 = param_2 >> 0x14;
    uVar6 = (param_2 << 0xb | 0x80000000) >> 0xb;
    uVar8 = uVar12 - 0x20;
    if (uVar8 == 0 || (int)uVar12 < 0x20) {
      uVar8 = uVar10 >> (uVar12 & 0xff);
      uVar9 = (uVar10 >> (uVar12 & 0x1f) | uVar10 << 0x20 - (uVar12 & 0x1f)) ^ uVar8;
      uVar4 = uVar5 >> (uVar12 & 0xff);
      uVar5 = uVar8 ^ (uVar5 >> (uVar12 & 0x1f) | uVar5 << 0x20 - (uVar12 & 0x1f)) ^ uVar4;
      uVar10 = (uVar3 - uVar5) - (uint)(uVar9 != 0);
      uVar6 = (uVar6 - uVar4) - (uint)(uVar3 <= uVar5 && (uint)(uVar9 == 0) <= uVar3 - uVar5);
    }
    else {
      uVar12 = uVar5 >> (uVar8 & 0xff);
      uVar9 = (uVar10 | uVar10 << 0x10) >> 0x10 | uVar5 << (0x20 - uVar8 & 0xff);
      uVar10 = (uVar3 - uVar12) - (uint)(uVar9 != 0);
      uVar6 = uVar6 - (uVar3 <= uVar12 && (uint)(uVar9 == 0) <= uVar3 - uVar12);
    }
    uVar3 = -uVar9;
    if (((uVar6 & 0x100000) == 0) && (uVar7 = uVar7 - 1, (uVar7 & 0x7ff) != 0)) {
      bVar1 = (uVar3 & 0x80000000) != 0;
      uVar3 = uVar9 * -2;
      uVar5 = uVar10 * 2;
      bVar13 = CARRY4(uVar10,uVar10);
      uVar10 = uVar10 * 2 + (uint)bVar1;
      uVar6 = uVar6 * 2 + (uint)(bVar13 || CARRY4(uVar5,(uint)bVar1));
    }
    bVar13 = 0x80000000 < uVar3 || uVar3 + 0x80000000 < (uint)((uVar10 & 1) != 0);
    uVar3 = uVar10 + bVar13;
    uVar7 = (uVar6 & 0xffefffff) + uVar7 * 0x100000 + (uint)CARRY4(uVar10,(uint)bVar13);
  }
  else {
    if (0xffdfffff < param_2 * 2) {
      if (param_2 * 2 != 0xffe00000 || 0xffdfffff < uVar6 << 1) {
        uVar7 = 0xffffffff;
      }
      goto LAB_0002c978;
    }
    uVar5 = uVar6 & 0x7fffffff;
    if (uVar10 != 0 || (uVar6 & 0x7fffffff) != 0) {
      if (0x400000 < param_2 * 2 || param_2 * -2 == -0x400000) {
        uVar12 = (param_2 >> 0x14) - 1;
        if (0x34 < (int)uVar12) goto LAB_0002c978;
        goto LAB_0002c90e;
      }
      bVar13 = uVar3 < uVar10;
      uVar3 = uVar3 - uVar10;
      uVar7 = (param_2 - uVar5) - (uint)bVar13;
    }
    if (uVar3 == 0 && (uVar7 & 0x7fffffff) == 0) {
      uVar7 = 0;
    }
  }
LAB_0002c978:
  return CONCAT44(uVar7,uVar3);
}

// ===== 00026e98 USART_UART_Init

/* hc32f46x_usart.c */

undefined4 USART_UART_Init(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  char cVar6;
  uint extraout_s1;
  undefined8 uVar7;
  undefined8 uVar8;
  int iStack_30;
  int iStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  iStack_30 = param_1;
  iStack_2c = param_2;
  uStack_28 = param_3;
  uStack_24 = param_4;
  __aeabi_memcpy4(&iStack_30,&DAT_00026fec,0x10);
  iVar3 = DAT_00026f7c;
  if (param_1 != DAT_00026f7c) {
    iVar3 = DAT_00026fd4;
  }
  iVar4 = -1;
  if (param_1 != DAT_00026f7c && param_1 != iVar3) {
    iVar3 = DAT_00026f80;
    if (param_1 != DAT_00026f80) {
      iVar3 = DAT_00026fd0;
    }
    if (param_1 != DAT_00026f80 && param_1 != iVar3) {
      return 4;
    }
  }
  uVar1 = USART_GetStatus(param_1);
  uVar5 = (uint)*(ushort *)((int)&iStack_30 + ((*(uint *)(param_1 + 0x14) & 0xffffff) >> 0x15) * 2);
  uVar7 = __aeabi_ui2d();
  __aeabi_ui2d(uVar5 * param_2);
  cVar6 = '\0';
  uVar8 = __aeabi_dmul();
  __aeabi_ddiv((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar8,(int)((ulonglong)uVar8 >> 0x20)
              );
  USART_frag_00026e90();
  __aeabi_d2f();
  uVar2 = USART_frag_00026e6e();
  if ((cVar6 != '\0') || (cVar6 = extraout_s1 == 0xff, 0xff < extraout_s1)) {
    assert_00026c1c(uVar2,0x64b);
    return 4;
  }
  USART_frag_00026e60();
  if (cVar6 == '\0') {
    uVar5 = uVar5 * param_2 * (extraout_s1 + 1);
    iVar3 = __aeabi_uldivmod(uVar5 * 0x200,uVar5 >> 0x17,uVar1,0);
    iVar4 = iVar3 + -0x80;
    if (iVar3 != 0x7f) {
      iVar3 = 1;
      goto LAB_00026f4c;
    }
  }
  iVar3 = 0;
LAB_00026f4c:
  *(uint *)(param_1 + 0xc) = *(uint *)(param_1 + 0xc) & 0xdfffffff | iVar3 << 0x1d;
  if (iVar4 == -1) {
    uVar5 = 0x7f;
  }
  else {
    uVar5 = iVar4 + 1;
  }
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xffffff80 | uVar5 & 0x7f;
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xffff00ff | (extraout_s1 & 0xff) << 8;
  return 0;
}

// ===== 00026f84 USART_GetStatus

/* hc32f46x_usart.c */

undefined4 USART_GetStatus(void)

{
  int iVar1;
  int unaff_r4;
  char in_ZR;
  
  lit_00026c64();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_00026fd4;
  }
  if (in_ZR == '\0') {
    iVar1 = lit_00026c14();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_00026fd0;
      iVar1 = DAT_00026fd0;
    }
    if (in_ZR == '\0') {
      assert_00026c1c(iVar1,0x6c1);
    }
  }
  return (int)(((ulonglong)*DAT_00026fe8 / (ulonglong)(uint)(1 << ((*DAT_00026fe4 & 0x7f) >> 4))) /
              (ulonglong)(uint)(1 << ((*(uint *)(unaff_r4 + 0x18) & 3) << 1)));
}

// ===== 00026ffc DMA_fn_26ffc

/* hc32f46x_dmac.c */

void DMA_fn_26ffc(void)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint *unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = lit_000271e0();
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  puVar1 = (uint *)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_00027230;
    puVar1 = DAT_00027230;
  }
  if (in_ZR == '\0') {
    assert_000271da(puVar1,0x194);
  }
  if (iVar3 != 0) {
    uVar2 = 1;
    if (iVar3 == 1) goto LAB_00027028;
    assert_000271da(iVar3,0x195);
  }
  uVar2 = 0;
LAB_00027028:
  *unaff_r4 = uVar2 | *unaff_r4 & 0xfffffffe;
  return;
}

// ===== 00027034 DMA_ChannelCmd_frag_00027034

/* compiler fragment; callers: DMA_ChannelCmd */

undefined8 DMA_ChannelCmd_frag_00027034(void)

{
  uint unaff_r7;
  
  return CONCAT44(1 << (unaff_r7 + 0x10 & 0xff),1 << (unaff_r7 & 0xff));
}

// ===== 00027044 assert_00027044

/* compiler fragment; callers: DMA_ChannelCmd,DMA_SetSrcAddress */

void assert_00027044(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 0002704a lit_0002704a

/* compiler fragment; callers: DMA_ChannelCmd */

undefined4 lit_0002704a(void)

{
  return DAT_00027518;
}

// ===== 0002705c DMA_ChannelCmd

/* hc32f46x_dmac.c line 605 (inferred) */

undefined4 DMA_ChannelCmd(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint extraout_r2;
  int unaff_r4;
  char in_ZR;
  bool bVar5;
  bool bVar6;
  undefined1 uVar7;
  ulonglong uVar8;
  
  uVar8 = lit_0002704a();
  uVar4 = (uint)(uVar8 >> 0x20);
  iVar1 = (int)uVar8;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0002751c;
    iVar1 = DAT_0002751c;
  }
  if (in_ZR == '\0') {
    assert_00027044(iVar1,0x25d);
  }
  uVar2 = uVar4;
  if ((0x1ffffffff < uVar8) && (uVar4 != 2 && uVar4 != 3)) {
    uVar2 = assert_00027044(uVar4,0x25e);
  }
  uVar7 = 1;
  if (1 < extraout_r2) {
    uVar7 = 1 < extraout_r2;
    if (extraout_r2 != 2) {
      uVar7 = 2 < extraout_r2;
    }
    if (extraout_r2 != 2 && extraout_r2 != 3) {
      assert_00027044(uVar2,0x25f);
    }
  }
  if (uVar4 != 0) {
    uVar7 = uVar4 != 0;
  }
  bVar5 = uVar4 < 2;
  if (!bVar5) {
    uVar7 = 1 < uVar4;
    bVar6 = uVar4 == 2;
    if (!bVar6) {
      uVar7 = 2 < uVar4;
    }
    bVar5 = bVar6 || uVar4 == 3;
    if (!bVar6 && uVar4 != 3) {
      return 4;
    }
  }
  DMA_ChannelCmd_frag_00027034(uVar4);
  if ((bool)uVar7 && !bVar5) {
    return 4;
  }
                    /* WARNING: Could not recover jumptable at 0x000270c2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar3 = (*(code *)(&DAT_000270c6 + (uint)(byte)(&DAT_000270c6)[extraout_r2] * 2))();
  return uVar3;
}

// ===== 000270ee DMA_SetSrcAddress

/* hc32f46x_dmac.c line 661 (inferred) */

undefined8 DMA_SetSrcAddress(int param_1,uint param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  ushort uVar6;
  
  uVar6 = 0;
  iVar1 = DAT_00027518;
  if (param_1 != DAT_00027518) {
    iVar1 = DAT_00027230;
  }
  if (param_1 != DAT_00027518 && param_1 != iVar1) {
    assert_00027044(iVar1,0x295);
  }
  uVar3 = param_2;
  if ((1 < param_2) && (param_2 != 2 && param_2 != 3)) {
    uVar3 = assert_00027044(param_2,0x296);
  }
  if (1 < param_3) {
    assert_00027044(uVar3,0x297);
  }
  pcVar2 = DAT_00027520;
  if (*DAT_00027520 != '\0') {
    uVar4 = 1;
    goto LAB_000271c8;
  }
  *DAT_00027520 = '\x01';
  if ((*(uint *)(param_1 + 0x1c) & ~(1 << (param_2 & 0xff))) != 0) {
    uVar3 = 0;
    do {
      uVar5 = 1 << (uVar3 & 0xff);
      if ((uVar5 == (uVar5 & *(uint *)(param_1 + 0x1c))) &&
         (*(uint *)(param_1 + 0x68 + uVar3 * 0x40) >> 0x10 <
          *(uint *)(param_1 + 0x48 + uVar3 * 0x40) >> 0x10)) {
        while ((int)((*(uint *)(param_1 + 0x1c) >> (uVar3 & 0xff)) << 0x1f) < 0) {
          uVar6 = uVar6 + 1;
          if (0x5000 < uVar6) {
            uVar4 = 9;
            goto LAB_000271c8;
          }
        }
      }
      uVar3 = uVar3 + 1;
    } while ((int)uVar3 < 4);
  }
  uVar3 = 1 << (param_2 & 0xff);
  if (param_3 == 0) {
    uVar3 = *(uint *)(param_1 + 0x1c) & ~uVar3;
LAB_000271bc:
    *(uint *)(param_1 + 0x1c) = uVar3;
  }
  else if (param_3 == 1) {
    uVar3 = uVar3 | *(uint *)(param_1 + 0x1c);
    goto LAB_000271bc;
  }
  *pcVar2 = '\0';
  uVar4 = 0;
LAB_000271c8:
  return CONCAT44(param_4,uVar4);
}

// ===== 000271cc lit_000271cc

/* compiler fragment; callers: DMA_InitChannel */

undefined4 lit_000271cc(void)

{
  return DAT_00027518;
}

// ===== 000271da assert_000271da

/* compiler fragment; callers: DMA_fn_26ffc */

void assert_000271da(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 000271e0 lit_000271e0

/* compiler fragment; callers: DMA_fn_26ffc */

undefined4 lit_000271e0(void)

{
  return DAT_00027518;
}

// ===== 000271ee assert_000271ee

/* compiler fragment; callers: DMA_InitChannel */

void assert_000271ee(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 000271f4 lit_000271f4

/* compiler fragment; callers: DMA_InitChannel */

undefined4 lit_000271f4(void)

{
  return DAT_00027518;
}

// ===== 00027202 DMA_SetTransferCnt

/* hc32f46x_dmac.c line 1409 (inferred) */

void DMA_SetTransferCnt(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  if (param_1 == DAT_00027518) {
    iVar1 = DAT_00027524;
  }
  else {
    if (param_1 != DAT_00027230) {
      DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_00027534,0x581);
      return;
    }
    iVar1 = DAT_00027528;
  }
  *(undefined4 *)(iVar1 + param_2 * 4) = param_3;
  return;
}

// ===== 000273dc DMA_InitChannel

/* hc32f46x_dmac.c line 1533 */

undefined4 DMA_InitChannel(void)

{
  int iVar1;
  uint *puVar2;
  undefined4 uVar3;
  int iVar4;
  uint *extraout_r1;
  char *extraout_r2;
  ushort *extraout_r2_00;
  uint extraout_r2_01;
  uint extraout_r2_02;
  uint extraout_r2_03;
  undefined4 in_r3;
  int unaff_r4;
  int unaff_r5;
  char in_ZR;
  char cVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  
  uVar6 = lit_000271cc();
  iVar4 = (int)(uVar6 >> 0x20);
  iVar1 = (int)uVar6;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0002751c;
    iVar1 = DAT_0002751c;
  }
  if (in_ZR == '\0') {
    assert_000271ee(iVar1,0x5fd);
  }
  if ((0x1ffffffff < uVar6) && (iVar4 != 2 && iVar4 != 3)) {
    assert_000271ee(iVar4,0x5fe);
  }
  if ((*extraout_r2_00 & 0xfc00) != 0) {
    assert_000271ee(*extraout_r2_00,0x5ff);
  }
  if ((extraout_r2_00[6] & 0xfc00) != 0) {
    assert_000271ee(extraout_r2_00[6],0x601);
  }
  if ((extraout_r2_00[7] & 0xfc00) != 0) {
    assert_000271ee(extraout_r2_00[7],0x602);
  }
  cVar5 = '\0';
  uVar3 = DMA_fn_26ffc();
  uVar7 = nop_000274d8(uVar3,unaff_r4 + 0x5c);
  *(uint *)((ulonglong)uVar7 >> 0x20) = extraout_r2_01 & 0xffffefff;
  uVar3 = DMA_InitChannel_frag_0002752c
                    ((int)uVar7,*(undefined4 *)(extraout_r2_00 + 2),unaff_r4 + 0x40);
  uVar3 = DMA_InitChannel_frag_0002752c(uVar3,*(undefined4 *)(extraout_r2_00 + 4),unaff_r4 + 0x44);
  nop_000274d8(uVar3,unaff_r4 + 0x48);
  uVar7 = DMA_InitChannel_frag_0002750c();
  *(uint *)((ulonglong)uVar7 >> 0x20) = extraout_r2_02 & 0xffff | (uint)extraout_r2_00[1] << 0x10;
  nop_000274d8((int)uVar7,unaff_r4 + 0x4c);
  DMA_InitChannel_frag_0002750c();
  DMA_InitChannel_frag_000274f0();
  nop_000274d8();
  DMA_InitChannel_frag_00027500();
  DMA_InitChannel_frag_000274e0();
  nop_000274d8();
  DMA_InitChannel_frag_00027500();
  *extraout_r1 = extraout_r2_03 & 0xfffff | (uint)extraout_r2_00[0x10] << 0x14;
  *(undefined4 *)(unaff_r4 + 0x58 + iVar4 * 0x40) = *(undefined4 *)(extraout_r2_00 + 8);
  uVar6 = lit_000271f4();
  iVar4 = (int)(uVar6 >> 0x20);
  iVar1 = (int)uVar6;
  if (cVar5 == '\0') {
    cVar5 = unaff_r5 == DAT_0002751c;
    iVar1 = DAT_0002751c;
  }
  if (cVar5 == '\0') {
    assert_000271ee(iVar1,0x5bc);
  }
  if ((0x1ffffffff < uVar6) && (iVar4 != 2 && iVar4 != 3)) {
    assert_000271ee(iVar4,0x5bd);
  }
  if (2 < (uint)(int)*extraout_r2) {
    assert_000271ee((int)*extraout_r2,0x5be);
  }
  if (2 < (uint)(int)extraout_r2[1]) {
    assert_000271ee((int)extraout_r2[1],0x5bf);
  }
  if (1 < (uint)(int)extraout_r2[2]) {
    assert_000271ee((int)extraout_r2[2],0x5c0);
  }
  if (1 < (uint)(int)extraout_r2[3]) {
    assert_000271ee((int)extraout_r2[3],0x5c1);
  }
  if (1 < (uint)(int)extraout_r2[4]) {
    assert_000271ee((int)extraout_r2[4],0x5c2);
  }
  if (1 < (uint)(int)extraout_r2[5]) {
    assert_000271ee((int)extraout_r2[5],0x5c3);
  }
  if (2 < (uint)(int)extraout_r2[6]) {
    assert_000271ee((int)extraout_r2[6],0x5c4);
  }
  if (1 < (uint)(int)extraout_r2[7]) {
    assert_000271ee((int)extraout_r2[7],0x5c5);
  }
  if (1 < (uint)(int)extraout_r2[8]) {
    assert_000271ee((int)extraout_r2[8],0x5c6);
  }
  if (1 < (uint)(int)extraout_r2[9]) {
    assert_000271ee((int)extraout_r2[9],0x5c7);
  }
  puVar2 = (uint *)(unaff_r5 + 0x5c + iVar4 * 0x40);
  *puVar2 = (int)*extraout_r2 | *puVar2 & 0xfffffffc;
  *puVar2 = *puVar2 & 0xfffffff3 | (int)extraout_r2[1] << 2;
  *puVar2 = *puVar2 & 0xffffffef | (int)extraout_r2[2] << 4;
  *puVar2 = *puVar2 & 0xffffffdf | (int)extraout_r2[3] << 5;
  *puVar2 = *puVar2 & 0xffffffbf | (int)extraout_r2[4] << 6;
  *puVar2 = *puVar2 & 0xffffff7f | (int)extraout_r2[5] << 7;
  *puVar2 = *puVar2 & 0xfffffcff | (int)extraout_r2[6] << 8;
  *puVar2 = *puVar2 & 0xfffffbff | (int)extraout_r2[7] << 10;
  *puVar2 = *puVar2 & 0xfffff7ff | (int)extraout_r2[8] << 0xb;
  *puVar2 = *puVar2 & 0xffffefff | (int)extraout_r2[9] << 0xc;
  return in_r3;
}

// ===== 000274d8 nop_000274d8

/* compiler fragment; callers: DMA_InitChannel */

void nop_000274d8(void)

{
  return;
}

// ===== 000274e0 DMA_InitChannel_frag_000274e0

/* compiler fragment; callers: DMA_InitChannel */

void DMA_InitChannel_frag_000274e0(undefined4 param_1,uint *param_2,uint param_3,int param_4)

{
  *param_2 = param_3 & 0xfffff | param_4 << 0x14;
  return;
}

// ===== 000274f0 DMA_InitChannel_frag_000274f0

/* compiler fragment; callers: DMA_InitChannel */

void DMA_InitChannel_frag_000274f0(undefined4 param_1,uint *param_2,uint param_3,int param_4)

{
  *param_2 = param_3 & 0xfc00ffff | param_4 << 0x10;
  return;
}

// ===== 00027500 DMA_InitChannel_frag_00027500

/* compiler fragment; callers: DMA_InitChannel */

void DMA_InitChannel_frag_00027500(undefined4 param_1,uint *param_2,uint param_3,uint param_4)

{
  *param_2 = param_4 | param_3 & 0xfff00000;
  return;
}

// ===== 0002750c DMA_InitChannel_frag_0002750c

/* compiler fragment; callers: DMA_InitChannel */

void DMA_InitChannel_frag_0002750c(undefined4 param_1,uint *param_2,uint param_3,uint param_4)

{
  *param_2 = param_4 | param_3 & 0xfffffc00;
  return;
}

// ===== 0002752c DMA_InitChannel_frag_0002752c

/* compiler fragment; callers: DMA_InitChannel */

void DMA_InitChannel_frag_0002752c(undefined4 param_1,undefined4 param_2,int param_3)

{
  int unaff_r5;
  
  *(undefined4 *)(param_3 + unaff_r5 * 0x40) = param_2;
  return;
}

// ===== 00027570 enIrqRegistration

/* hc32f46x_interrupts.c */

longlong enIrqRegistration(short *param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  
  if (*(int *)(param_1 + 2) == 0) {
    DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_000275e0,0x16f);
  }
  uVar2 = (uint)*param_1;
  iVar5 = ((int)(uVar2 + ((uint)((int)uVar2 >> 4) >> 0x1b)) >> 5) * 6;
  iVar3 = (int)param_1[1];
  iVar6 = iVar5 + 0x20;
  bVar7 = SBORROW4(iVar3,iVar6);
  iVar1 = iVar3 - iVar6;
  if (iVar6 <= iVar3) {
    iVar5 = iVar5 + 0x25;
    bVar7 = SBORROW4(iVar5,iVar3);
    iVar1 = iVar5 - iVar3;
  }
  if ((iVar1 < 0 != bVar7) && (0x1f < iVar3)) {
    return CONCAT44(param_4,4);
  }
  puVar4 = (uint *)(DAT_00027d2c + iVar3 * 4);
  if ((*puVar4 & 0x1ff) == 0x1ff) {
    *puVar4 = *puVar4 & 0xfffffe00 | uVar2 & 0x1ff;
    *(undefined4 *)(DAT_00027f30 + iVar3 * 4) = *(undefined4 *)(param_1 + 2);
    return (ulonglong)param_4 << 0x20;
  }
  return CONCAT44(param_4,7);
}

// ===== 00027650 IRQ000_Handler

/* vector 16 */

void IRQ000_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002765a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if ((code *)*DAT_00027f30 == (code *)0x0) {
    return;
  }
  (*(code *)*DAT_00027f30)();
  return;
}

// ===== 0002765e IRQ001_Handler

/* vector 17 */

void IRQ001_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027668. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 4))();
  return;
}

// ===== 0002766c IRQ002_Handler

/* vector 18 */

void IRQ002_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027676. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 8))();
  return;
}

// ===== 0002767a IRQ003_Handler

/* vector 19 */

void IRQ003_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027684. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xc))();
  return;
}

// ===== 00027688 IRQ004_Handler

/* vector 20 */

void IRQ004_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027692. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x10) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x10))();
  return;
}

// ===== 00027696 IRQ005_Handler

/* vector 21 */

void IRQ005_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x14) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x14))();
  return;
}

// ===== 000276a4 IRQ006_Handler

/* vector 22 */

void IRQ006_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276ae. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x18) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x18))();
  return;
}

// ===== 000276b2 IRQ007_Handler

/* vector 23 */

void IRQ007_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1c))();
  return;
}

// ===== 000276c0 IRQ008_Handler

/* vector 24 */

void IRQ008_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276ca. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x20) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x20))();
  return;
}

// ===== 000276ce IRQ009_Handler

/* vector 25 */

void IRQ009_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x24) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x24))();
  return;
}

// ===== 000276dc IRQ010_Handler

/* vector 26 */

void IRQ010_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276e6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x28) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x28))();
  return;
}

// ===== 000276ea IRQ011_Handler

/* vector 27 */

void IRQ011_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000276f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x2c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x2c))();
  return;
}

// ===== 000276f8 IRQ012_Handler

/* vector 28 */

void IRQ012_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027702. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x30) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x30))();
  return;
}

// ===== 00027706 IRQ013_Handler

/* vector 29 */

void IRQ013_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027710. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x34) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x34))();
  return;
}

// ===== 00027714 IRQ014_Handler

/* vector 30 */

void IRQ014_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002771e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x38) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x38))();
  return;
}

// ===== 00027722 IRQ015_Handler

/* vector 31 */

void IRQ015_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002772c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x3c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x3c))();
  return;
}

// ===== 00027730 IRQ016_Handler

/* vector 32 */

void IRQ016_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002773a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x40) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x40))();
  return;
}

// ===== 0002773e IRQ017_Handler

/* vector 33 */

void IRQ017_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027748. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x44) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x44))();
  return;
}

// ===== 0002774c IRQ018_Handler

/* vector 34 */

void IRQ018_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027756. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x48) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x48))();
  return;
}

// ===== 0002775a IRQ019_Handler

/* vector 35 */

void IRQ019_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027764. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x4c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x4c))();
  return;
}

// ===== 00027768 IRQ020_Handler

/* vector 36 */

void IRQ020_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027772. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x50) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x50))();
  return;
}

// ===== 00027776 IRQ021_Handler

/* vector 37 */

void IRQ021_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027780. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x54) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x54))();
  return;
}

// ===== 00027784 IRQ022_Handler

/* vector 38 */

void IRQ022_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002778e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x58) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x58))();
  return;
}

// ===== 00027792 IRQ023_Handler

/* vector 39 */

void IRQ023_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002779c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x5c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x5c))();
  return;
}

// ===== 000277a0 IRQ024_Handler

/* vector 40 */

void IRQ024_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277aa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x60) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x60))();
  return;
}

// ===== 000277ae IRQ025_Handler

/* vector 41 */

void IRQ025_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 100) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 100))();
  return;
}

// ===== 000277bc IRQ026_Handler

/* vector 42 */

void IRQ026_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277c6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x68) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x68))();
  return;
}

// ===== 000277ca IRQ027_Handler

/* vector 43 */

void IRQ027_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x6c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x6c))();
  return;
}

// ===== 000277d8 IRQ028_Handler

/* vector 44 */

void IRQ028_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277e2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x70) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x70))();
  return;
}

// ===== 000277e6 IRQ029_Handler

/* vector 45 */

void IRQ029_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x74) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x74))();
  return;
}

// ===== 000277f4 IRQ030_Handler

/* vector 46 */

void IRQ030_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000277fe. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x78) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x78))();
  return;
}

// ===== 00027802 IRQ031_Handler

/* vector 47 */

void IRQ031_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002780c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x7c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x7c))();
  return;
}

// ===== 00027810 IRQ032_Handler

/* vector 48 */

void IRQ032_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002781c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x80) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x80))();
  return;
}

// ===== 00027820 IRQ033_Handler

/* vector 49 */

void IRQ033_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002782c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x84) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x84))();
  return;
}

// ===== 00027830 IRQ034_Handler

/* vector 50 */

void IRQ034_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002783c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x88) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x88))();
  return;
}

// ===== 00027840 IRQ035_Handler

/* vector 51 */

void IRQ035_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002784c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x8c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x8c))();
  return;
}

// ===== 00027850 IRQ036_Handler

/* vector 52 */

void IRQ036_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002785c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x90) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x90))();
  return;
}

// ===== 00027860 IRQ037_Handler

/* vector 53 */

void IRQ037_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002786c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x94) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x94))();
  return;
}

// ===== 00027870 IRQ038_Handler

/* vector 54 */

void IRQ038_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002787c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x98) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x98))();
  return;
}

// ===== 00027880 IRQ039_Handler

/* vector 55 */

void IRQ039_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002788c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x9c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x9c))();
  return;
}

// ===== 00027890 IRQ040_Handler

/* vector 56 */

void IRQ040_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002789c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xa0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xa0))();
  return;
}

// ===== 000278a0 IRQ041_Handler

/* vector 57 */

void IRQ041_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000278ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xa4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xa4))();
  return;
}

// ===== 000278b0 IRQ042_Handler

/* vector 58 */

void IRQ042_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000278bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xa8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xa8))();
  return;
}

// ===== 000278c0 IRQ043_Handler

/* vector 59 */

void IRQ043_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000278cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xac) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xac))();
  return;
}

// ===== 000278d0 IRQ044_Handler

/* vector 60 */

void IRQ044_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000278dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xb0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xb0))();
  return;
}

// ===== 000278e0 IRQ045_Handler

/* vector 61 */

void IRQ045_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000278ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xb4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xb4))();
  return;
}

// ===== 000278f0 IRQ046_Handler

/* vector 62 */

void IRQ046_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000278fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xb8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xb8))();
  return;
}

// ===== 00027900 IRQ047_Handler

/* vector 63 */

void IRQ047_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002790c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xbc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xbc))();
  return;
}

// ===== 00027910 IRQ048_Handler

/* vector 64 */

void IRQ048_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002791c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xc0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xc0))();
  return;
}

// ===== 00027920 IRQ049_Handler

/* vector 65 */

void IRQ049_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002792c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xc4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xc4))();
  return;
}

// ===== 00027930 IRQ050_Handler

/* vector 66 */

void IRQ050_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002793c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 200) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 200))();
  return;
}

// ===== 00027940 IRQ051_Handler

/* vector 67 */

void IRQ051_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002794c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xcc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xcc))();
  return;
}

// ===== 00027950 IRQ052_Handler

/* vector 68 */

void IRQ052_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002795c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xd0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xd0))();
  return;
}

// ===== 00027960 IRQ053_Handler

/* vector 69 */

void IRQ053_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002796c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xd4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xd4))();
  return;
}

// ===== 00027970 IRQ054_Handler

/* vector 70 */

void IRQ054_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002797c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xd8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xd8))();
  return;
}

// ===== 00027980 IRQ055_Handler

/* vector 71 */

void IRQ055_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002798c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xdc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xdc))();
  return;
}

// ===== 00027990 IRQ056_Handler

/* vector 72 */

void IRQ056_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x0002799c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xe0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xe0))();
  return;
}

// ===== 000279a0 IRQ057_Handler

/* vector 73 */

void IRQ057_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000279ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xe4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xe4))();
  return;
}

// ===== 000279b0 IRQ058_Handler

/* vector 74 */

void IRQ058_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000279bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xe8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xe8))();
  return;
}

// ===== 000279c0 IRQ059_Handler

/* vector 75 */

void IRQ059_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000279cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xec) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xec))();
  return;
}

// ===== 000279d0 IRQ060_Handler

/* vector 76 */

void IRQ060_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000279dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xf0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xf0))();
  return;
}

// ===== 000279e0 IRQ061_Handler

/* vector 77 */

void IRQ061_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000279ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xf4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xf4))();
  return;
}

// ===== 000279f0 IRQ062_Handler

/* vector 78 */

void IRQ062_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x000279fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xf8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xf8))();
  return;
}

// ===== 00027a00 IRQ063_Handler

/* vector 79 */

void IRQ063_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0xfc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0xfc))();
  return;
}

// ===== 00027a10 IRQ064_Handler

/* vector 80 */

void IRQ064_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a1c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x100) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x100))();
  return;
}

// ===== 00027a20 IRQ065_Handler

/* vector 81 */

void IRQ065_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x104) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x104))();
  return;
}

// ===== 00027a30 IRQ066_Handler

/* vector 82 */

void IRQ066_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x108) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x108))();
  return;
}

// ===== 00027a40 IRQ067_Handler

/* vector 83 */

void IRQ067_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x10c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x10c))();
  return;
}

// ===== 00027a50 IRQ068_Handler

/* vector 84 */

void IRQ068_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x110) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x110))();
  return;
}

// ===== 00027a60 IRQ069_Handler

/* vector 85 */

void IRQ069_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x114) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x114))();
  return;
}

// ===== 00027a70 IRQ070_Handler

/* vector 86 */

void IRQ070_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x118) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x118))();
  return;
}

// ===== 00027a80 IRQ071_Handler

/* vector 87 */

void IRQ071_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x11c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x11c))();
  return;
}

// ===== 00027a90 IRQ072_Handler

/* vector 88 */

void IRQ072_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027a9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x120) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x120))();
  return;
}

// ===== 00027aa0 IRQ073_Handler

/* vector 89 */

void IRQ073_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027aac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x124) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x124))();
  return;
}

// ===== 00027ab0 IRQ074_Handler

/* vector 90 */

void IRQ074_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027abc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x128) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x128))();
  return;
}

// ===== 00027ac0 IRQ075_Handler

/* vector 91 */

void IRQ075_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027acc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 300) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 300))();
  return;
}

// ===== 00027ad0 IRQ076_Handler

/* vector 92 */

void IRQ076_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027adc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x130) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x130))();
  return;
}

// ===== 00027ae0 IRQ077_Handler

/* vector 93 */

void IRQ077_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027aec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x134) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x134))();
  return;
}

// ===== 00027af0 IRQ078_Handler

/* vector 94 */

void IRQ078_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027afc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x138) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x138))();
  return;
}

// ===== 00027b00 IRQ079_Handler

/* vector 95 */

void IRQ079_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x13c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x13c))();
  return;
}

// ===== 00027b10 IRQ080_Handler

/* vector 96 */

void IRQ080_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b1c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x140) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x140))();
  return;
}

// ===== 00027b20 IRQ081_Handler

/* vector 97 */

void IRQ081_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x144) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x144))();
  return;
}

// ===== 00027b30 IRQ082_Handler

/* vector 98 */

void IRQ082_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x148) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x148))();
  return;
}

// ===== 00027b40 IRQ083_Handler

/* vector 99 */

void IRQ083_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x14c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x14c))();
  return;
}

// ===== 00027b50 IRQ084_Handler

/* vector 100 */

void IRQ084_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x150) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x150))();
  return;
}

// ===== 00027b60 IRQ085_Handler

/* vector 101 */

void IRQ085_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x154) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x154))();
  return;
}

// ===== 00027b70 IRQ086_Handler

/* vector 102 */

void IRQ086_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x158) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x158))();
  return;
}

// ===== 00027b80 IRQ087_Handler

/* vector 103 */

void IRQ087_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x15c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x15c))();
  return;
}

// ===== 00027b90 IRQ088_Handler

/* vector 104 */

void IRQ088_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027b9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x160) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x160))();
  return;
}

// ===== 00027ba0 IRQ089_Handler

/* vector 105 */

void IRQ089_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027baa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x164) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x164))();
  return;
}

// ===== 00027bae IRQ090_Handler

/* vector 106 */

void IRQ090_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027bb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x168) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x168))();
  return;
}

// ===== 00027bbc IRQ091_Handler

/* vector 107 */

void IRQ091_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027bc6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x16c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x16c))();
  return;
}

// ===== 00027bca IRQ092_Handler

/* vector 108 */

void IRQ092_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027bd4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x170) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x170))();
  return;
}

// ===== 00027bd8 IRQ093_Handler

/* vector 109 */

void IRQ093_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027be2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x174) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x174))();
  return;
}

// ===== 00027be6 IRQ094_Handler

/* vector 110 */

void IRQ094_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027bf0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x178) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x178))();
  return;
}

// ===== 00027bf4 IRQ095_Handler

/* vector 111 */

void IRQ095_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027bfe. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x17c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x17c))();
  return;
}

// ===== 00027c02 IRQ096_Handler

/* vector 112 */

void IRQ096_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x180) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x180))();
  return;
}

// ===== 00027c10 IRQ097_Handler

/* vector 113 */

void IRQ097_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c1a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x184) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x184))();
  return;
}

// ===== 00027c1e IRQ098_Handler

/* vector 114 */

void IRQ098_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c28. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x188) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x188))();
  return;
}

// ===== 00027c2c IRQ099_Handler

/* vector 115 */

void IRQ099_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c36. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x18c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x18c))();
  return;
}

// ===== 00027c3a IRQ100_Handler

/* vector 116 */

void IRQ100_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 400) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 400))();
  return;
}

// ===== 00027c48 IRQ101_Handler

/* vector 117 */

void IRQ101_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c52. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x194) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x194))();
  return;
}

// ===== 00027c56 IRQ102_Handler

/* vector 118 */

void IRQ102_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c60. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x198) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x198))();
  return;
}

// ===== 00027c64 IRQ103_Handler

/* vector 119 */

void IRQ103_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c6e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x19c) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x19c))();
  return;
}

// ===== 00027c72 IRQ104_Handler

/* vector 120 */

void IRQ104_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1a0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1a0))();
  return;
}

// ===== 00027c80 IRQ105_Handler

/* vector 121 */

void IRQ105_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c8a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1a4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1a4))();
  return;
}

// ===== 00027c8e IRQ106_Handler

/* vector 122 */

void IRQ106_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027c98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1a8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1a8))();
  return;
}

// ===== 00027c9c IRQ107_Handler

/* vector 123 */

void IRQ107_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027ca6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1ac) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1ac))();
  return;
}

// ===== 00027caa IRQ108_Handler

/* vector 124 */

void IRQ108_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027cb4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1b0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1b0))();
  return;
}

// ===== 00027cb8 IRQ109_Handler

/* vector 125 */

void IRQ109_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027cc2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1b4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1b4))();
  return;
}

// ===== 00027cc6 IRQ110_Handler

/* vector 126 */

void IRQ110_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027cd0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1b8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1b8))();
  return;
}

// ===== 00027cd4 IRQ111_Handler

/* vector 127 */

void IRQ111_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027cde. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1bc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1bc))();
  return;
}

// ===== 00027ce2 IRQ112_Handler

/* vector 128 */

void IRQ112_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027cec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1c0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1c0))();
  return;
}

// ===== 00027cf0 IRQ113_Handler

/* vector 129 */

void IRQ113_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027cfa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1c4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1c4))();
  return;
}

// ===== 00027d00 IRQ114_Handler

/* vector 130 */

void IRQ114_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d0a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1c8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1c8))();
  return;
}

// ===== 00027d10 IRQ115_Handler

/* vector 131 */

void IRQ115_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d1a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1cc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1cc))();
  return;
}

// ===== 00027d1e IRQ116_Handler

/* vector 132 */

void IRQ116_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d28. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1d0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1d0))();
  return;
}

// ===== 00027d30 IRQ117_Handler

/* vector 133 */

void IRQ117_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d3a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1d4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1d4))();
  return;
}

// ===== 00027d3e IRQ118_Handler

/* vector 134 */

void IRQ118_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d48. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1d8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1d8))();
  return;
}

// ===== 00027d4c IRQ119_Handler

/* vector 135 */

void IRQ119_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d56. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1dc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1dc))();
  return;
}

// ===== 00027d5a IRQ120_Handler

/* vector 136 */

void IRQ120_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1e0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1e0))();
  return;
}

// ===== 00027d68 IRQ121_Handler

/* vector 137 */

void IRQ121_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d72. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1e4) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1e4))();
  return;
}

// ===== 00027d76 IRQ122_Handler

/* vector 138 */

void IRQ122_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d80. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1e8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1e8))();
  return;
}

// ===== 00027d84 IRQ123_Handler

/* vector 139 */

void IRQ123_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d8e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1ec) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1ec))();
  return;
}

// ===== 00027d92 IRQ124_Handler

/* vector 140 */

void IRQ124_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027d9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1f0) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1f0))();
  return;
}

// ===== 00027da0 IRQ125_Handler

/* vector 141 */

void IRQ125_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027daa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 500) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 500))();
  return;
}

// ===== 00027dae IRQ126_Handler

/* vector 142 */

void IRQ126_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027db8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1f8) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1f8))();
  return;
}

// ===== 00027dbc IRQ127_Handler

/* vector 143 */

void IRQ127_Handler(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027dc6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (*(code **)(DAT_00027f30 + 0x1fc) == (code *)0x0) {
    return;
  }
  (**(code **)(DAT_00027f30 + 0x1fc))();
  return;
}

// ===== 00027dca IRQ128_Handler

/* vector 144 */

undefined4 IRQ128_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 00027f38 IRQ129_Handler

/* vector 145 */

void IRQ129_Handler(void)

{
  return;
}

// ===== 00028172 IRQ130_Handler

/* vector 146 */

undefined4 IRQ130_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 0002821a IRQ131_Handler

/* vector 147 */

undefined4 IRQ131_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 000283fc IRQ132_Handler

/* vector 148 */

undefined4 IRQ132_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 000284f0 IRQ136_Handler

/* vector 152 */

undefined4 IRQ136_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 00028778 IRQ137_Handler

/* vector 153 */

undefined4 IRQ137_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 000289c6 IRQ138_Handler

/* vector 154 */

undefined4 IRQ138_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 00028bcc IRQ139_Handler

/* vector 155 */

undefined4 IRQ139_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 00028cd4 IRQ140_Handler

/* vector 156 */

undefined4 IRQ140_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 00028e5c IRQ141_Handler

/* vector 157 */

void IRQ141_Handler(void)

{
  return;
}

// ===== 00028ff0 IRQ142_Handler

/* vector 158 */

undefined4 IRQ142_Handler(void)

{
  undefined4 in_r3;
  
  return in_r3;
}

// ===== 000290a0 IRQ143_Handler

/* vector 159 */

void IRQ143_Handler(void)

{
  return;
}

// ===== 0002ac28 ADC_Init

/* hc32f46x_adc.c */

longlong ADC_Init(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = DAT_0002b3c4;
  if (param_1 == 0 || param_2 == (char *)0x0) {
    return CONCAT44(param_4,4);
  }
  iVar3 = param_1;
  if (param_1 != DAT_0002b3c4) {
    iVar3 = DAT_0002b3c8;
  }
  if (param_1 != DAT_0002b3c4 && param_1 != iVar3) {
    assert_0002b364(iVar3,0x137);
  }
  iVar3 = (int)*param_2;
  if ((iVar3 != 2 && iVar3 != 1) && (iVar3 != 0)) {
    assert_0002b364(iVar3,0x138);
  }
  if (1 < (uint)(int)param_2[1]) {
    assert_0002b364((int)param_2[1],0x139);
  }
  if (1 < (uint)(int)param_2[2]) {
    assert_0002b364((int)param_2[2],0x13a);
  }
  uVar4 = (uint)param_2[3];
  if ((1 < uVar4) && (uVar4 != 2 && uVar4 != 3)) {
    assert_0002b364(uVar4,0x13b);
  }
  if (1 < (uint)(int)param_2[4]) {
    assert_0002b364((int)param_2[4],0x13c);
  }
  ADC_frag_0002b298();
  *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & 0xffcf | ((short)*param_2 & 3U) << 4;
  *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & 0xff7f | ((short)param_2[1] & 1U) << 7;
  *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & 0xffbf | ((short)param_2[2] & 1U) << 6;
  *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & 0xfffc | (short)param_2[3] & 3U;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) & 0xfffb | ((short)param_2[4] & 1U) << 2;
  *(undefined2 *)(param_1 + 0xc) = 0;
  *(undefined2 *)(param_1 + 0x10) = 0;
  *(undefined2 *)(param_1 + 0x14) = 0;
  *(undefined2 *)(param_1 + 0xac) = 0;
  *(ushort *)(param_1 + 10) = *(ushort *)(param_1 + 10) & 0xff7f;
  *(ushort *)(param_1 + 10) = *(ushort *)(param_1 + 10) & 0x7fff;
  *(undefined2 *)(param_1 + 0x38) = 0x3210;
  *(undefined2 *)(param_1 + 0x3a) = 0x7654;
  *(undefined2 *)(param_1 + 0xac) = 0;
  *(undefined2 *)(param_1 + 0xb0) = 0;
  puVar2 = DAT_0002b444;
  if (param_1 == iVar1) {
    *DAT_0002b444 = 0;
    puVar2[2] = 0;
    puVar2[4] = 0;
    puVar2[0x17] = 0xba98;
    puVar2[0x18] = 0xfedc;
    puVar2[0x1f] = 0xc00;
    ADC_Init_frag_0002ad76();
  }
  *(byte *)(param_1 + 0x47) = *(byte *)(param_1 + 0x47) & 0xfe;
  *(byte *)(param_1 + 0x47) = *(byte *)(param_1 + 0x47) & 0xfd;
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002ad76 ADC_Init_frag_0002ad76

/* compiler fragment; callers: ADC_Init */

void ADC_Init_frag_0002ad76(void)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_0002b448;
  *DAT_0002b448 = 0;
  puVar1[2] = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  return;
}

// ===== 0002ad8c ADC_AddAdcChannel

/* hc32f46x_adc.c */

undefined8 ADC_AddAdcChannel(uint param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  ushort uVar7;
  uint extraout_r1;
  int *piVar8;
  bool bVar9;
  char cVar10;
  bool bVar11;
  char cVar12;
  
  uVar2 = DAT_0002b3c4;
  if ((param_1 != 0 && param_2 != (byte *)0x0) && (*param_2 < 2)) {
    uVar3 = (uint)*param_2;
    if (param_1 != DAT_0002b3c4) {
      uVar3 = DAT_0002b3c8;
    }
    if (param_1 != DAT_0002b3c4 && param_1 != uVar3) {
      assert_0002b240(uVar3,0x1ed);
    }
    uVar3 = (uint)(char)param_2[1];
    if (uVar3 == 0) {
LAB_0002ade8:
      switch(param_2[1]) {
      case 0:
        goto switchD_0002adf2_caseD_0;
      case 1:
switchD_0002adf2_caseD_1:
        bVar11 = 0xf < (uint)(int)*(short *)(param_2 + 2);
        if (bVar11) {
          uVar3 = (int)*(short *)(param_2 + 2) - 0x20;
        }
        cVar12 = bVar11 && 0xf < uVar3;
        if (!bVar11 || 0xf >= uVar3) goto LAB_0002aee6;
        iVar4 = nop_0002b238();
        bVar11 = cVar12 != '\0';
        bVar9 = 3 < iVar4 - 0x37U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b230();
        bVar11 = cVar12 != '\0';
        bVar9 = 1 < iVar4 - 0x51U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b228();
        bVar11 = cVar12 != '\0';
        bVar9 = 1 < iVar4 - 0x6bU;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b220();
        bVar11 = cVar12 != '\0';
        bVar9 = 1 < iVar4 - 0x7bU;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b218();
        bVar11 = cVar12 != '\0';
        bVar9 = 1 < iVar4 - 0x8bU;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b210();
        bVar11 = cVar12 != '\0';
        bVar9 = 2 < iVar4 - 0x110U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b208();
        bVar11 = cVar12 != '\0';
        bVar9 = 0x14 < iVar4 - 299U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b200();
        bVar11 = cVar12 != '\0';
        bVar9 = 5 < iVar4 - 0x180U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b1f8();
        bVar11 = cVar12 != '\0';
        bVar9 = 1 < iVar4 - 400U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b1f0();
        bVar11 = cVar12 != '\0';
        bVar9 = 1 < iVar4 - 0x196U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        iVar4 = nop_0002b1e8();
        bVar11 = cVar12 != '\0';
        bVar9 = 2 < iVar4 - 0x1a0U;
        cVar12 = bVar11 && bVar9;
        if (!bVar11 || !bVar9) goto LAB_0002aee6;
        uVar3 = nop_0002b1e0();
        bVar11 = cVar12 == '\0';
        cVar12 = false;
        if (bVar11 || uVar3 - 0x1b1 < 3) goto LAB_0002aee6;
        cVar10 = 0x1b6 < uVar3;
        bVar11 = uVar3 == 0x1b7;
        if (!bVar11) {
          uVar3 = nop_0002b1d8();
          cVar12 = false;
          if ((cVar10 == '\0' || uVar3 - 0x1e0 < 2) || uVar3 - 0x1e3 < 2) goto LAB_0002aee6;
          cVar10 = 0x1fe < uVar3;
          bVar11 = uVar3 == 0x1ff;
          if (!bVar11) {
            uVar6 = 0x1f6;
            goto LAB_0002b168;
          }
        }
        goto LAB_0002af94;
      case 2:
        goto switchD_0002adf2_caseD_2;
      case 3:
switchD_0002adf2_caseD_3:
        bVar11 = 0xf < (uint)(int)*(short *)(param_2 + 2);
        if (bVar11) {
          uVar3 = (int)*(short *)(param_2 + 2) - 0x20;
        }
        cVar12 = bVar11 && 0xf < uVar3;
        if (bVar11 && 0xf < uVar3) {
          iVar4 = nop_0002b238();
          cVar12 = cVar12 != '\0' && 3 < iVar4 - 0x37U;
          if ((bool)cVar12) {
            iVar4 = nop_0002b230();
            cVar12 = cVar12 != '\0' && 1 < iVar4 - 0x51U;
            if ((bool)cVar12) {
              iVar4 = nop_0002b228();
              cVar12 = cVar12 != '\0' && 1 < iVar4 - 0x6bU;
              if ((bool)cVar12) {
                iVar4 = nop_0002b220();
                cVar12 = cVar12 != '\0' && 1 < iVar4 - 0x7bU;
                if ((bool)cVar12) {
                  iVar4 = nop_0002b218();
                  cVar12 = cVar12 != '\0' && 1 < iVar4 - 0x8bU;
                  if ((bool)cVar12) {
                    iVar4 = nop_0002b210();
                    cVar12 = cVar12 != '\0' && 2 < iVar4 - 0x110U;
                    if ((bool)cVar12) {
                      iVar4 = nop_0002b208();
                      cVar12 = cVar12 != '\0' && 0x14 < iVar4 - 299U;
                      if ((bool)cVar12) {
                        iVar4 = nop_0002b200();
                        cVar12 = cVar12 != '\0' && 5 < iVar4 - 0x180U;
                        if ((bool)cVar12) {
                          iVar4 = nop_0002b1f8();
                          cVar12 = cVar12 != '\0' && 1 < iVar4 - 400U;
                          if ((bool)cVar12) {
                            iVar4 = nop_0002b1f0();
                            cVar12 = cVar12 != '\0' && 1 < iVar4 - 0x196U;
                            if ((bool)cVar12) {
                              iVar4 = nop_0002b1e8();
                              cVar12 = cVar12 != '\0' && 2 < iVar4 - 0x1a0U;
                              if (((((bool)cVar12) &&
                                   (uVar3 = nop_0002b1e0(), cVar12 != '\0' && 2 < uVar3 - 0x1b1)) &&
                                  (cVar12 = 0x1b6 < uVar3, uVar3 != 0x1b7)) &&
                                 ((iVar4 = nop_0002b1d8(),
                                  (cVar12 != '\0' && 1 < iVar4 - 0x1e0U) && 1 < iVar4 - 0x1e3U &&
                                  (iVar4 != 0x1ff)))) {
                                assert_0002b240(iVar4,0x1fe);
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        cVar12 = false;
        if (0xf < (uint)(int)*(short *)(param_2 + 4)) {
          cVar12 = 0xf < (int)*(short *)(param_2 + 4) - 0x20U;
        }
LAB_0002b0a0:
        if ((bool)cVar12 == false) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b238();
        bVar11 = 3 < iVar4 - 0x37U;
        cVar10 = cVar12 != '\0' && bVar11;
        if (cVar12 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b230();
        bVar11 = 1 < iVar4 - 0x51U;
        cVar12 = cVar10 != '\0' && bVar11;
        if (cVar10 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b228();
        bVar11 = 1 < iVar4 - 0x6bU;
        cVar10 = cVar12 != '\0' && bVar11;
        if (cVar12 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b220();
        bVar11 = 1 < iVar4 - 0x7bU;
        cVar12 = cVar10 != '\0' && bVar11;
        if (cVar10 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b218();
        bVar11 = 1 < iVar4 - 0x8bU;
        cVar10 = cVar12 != '\0' && bVar11;
        if (cVar12 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b210();
        bVar11 = 2 < iVar4 - 0x110U;
        cVar12 = cVar10 != '\0' && bVar11;
        if (cVar10 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b208();
        bVar11 = 0x14 < iVar4 - 299U;
        cVar10 = cVar12 != '\0' && bVar11;
        if (cVar12 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b200();
        bVar11 = 5 < iVar4 - 0x180U;
        cVar12 = cVar10 != '\0' && bVar11;
        if (cVar10 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b1f8();
        bVar11 = 1 < iVar4 - 400U;
        cVar10 = cVar12 != '\0' && bVar11;
        if (cVar12 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b1f0();
        bVar11 = 1 < iVar4 - 0x196U;
        cVar12 = cVar10 != '\0' && bVar11;
        if (cVar10 == '\0' || !bVar11) goto switchD_0002adf2_caseD_0;
        iVar4 = nop_0002b1e8();
        bVar11 = 2 < iVar4 - 0x1a0U;
        cVar10 = cVar12 != '\0' && bVar11;
        if (((cVar12 == '\0' || !bVar11) ||
            (uVar3 = nop_0002b1e0(), cVar10 == '\0' || uVar3 - 0x1b1 < 3)) ||
           ((cVar12 = 0x1b6 < uVar3, uVar3 == 0x1b7 ||
            ((uVar3 = nop_0002b1d8(), (cVar12 == '\0' || uVar3 - 0x1e0 < 2) || uVar3 - 0x1e3 < 2 ||
             (uVar3 == 0x1ff)))))) goto switchD_0002adf2_caseD_0;
        uVar6 = 0x1ff;
        goto LAB_0002b168;
      default:
        goto switchD_0002adf2_default;
      }
    }
    if (uVar3 == 1) goto switchD_0002adf2_caseD_1;
    if (uVar3 != 2) {
      if (uVar3 != 3) {
        assert_0002b240(uVar3,0x1ee);
        uVar3 = extraout_r1;
        goto LAB_0002ade8;
      }
      goto switchD_0002adf2_caseD_3;
    }
switchD_0002adf2_caseD_2:
    cVar12 = false;
    if (0xf < (uint)(int)*(short *)(param_2 + 4)) {
      cVar12 = 0xf < (int)*(short *)(param_2 + 4) - 0x20U;
    }
LAB_0002aee6:
    do {
      do {
        do {
          do {
            do {
              do {
                do {
                  do {
                    do {
                      do {
                        do {
                          do {
                            if ((bool)cVar12 == false) goto switchD_0002adf2_caseD_0;
                            iVar4 = nop_0002b238();
                            bVar11 = cVar12 != '\0';
                            bVar9 = 3 < iVar4 - 0x37U;
                            cVar12 = bVar11 && bVar9;
                          } while (!bVar11 || !bVar9);
                          iVar4 = nop_0002b230();
                          bVar11 = cVar12 != '\0';
                          bVar9 = 1 < iVar4 - 0x51U;
                          cVar12 = bVar11 && bVar9;
                        } while (!bVar11 || !bVar9);
                        iVar4 = nop_0002b228();
                        bVar11 = cVar12 != '\0';
                        bVar9 = 1 < iVar4 - 0x6bU;
                        cVar12 = bVar11 && bVar9;
                      } while (!bVar11 || !bVar9);
                      iVar4 = nop_0002b220();
                      bVar11 = cVar12 != '\0';
                      bVar9 = 1 < iVar4 - 0x7bU;
                      cVar12 = bVar11 && bVar9;
                    } while (!bVar11 || !bVar9);
                    iVar4 = nop_0002b218();
                    bVar11 = cVar12 != '\0';
                    bVar9 = 1 < iVar4 - 0x8bU;
                    cVar12 = bVar11 && bVar9;
                  } while (!bVar11 || !bVar9);
                  iVar4 = nop_0002b210();
                  bVar11 = cVar12 != '\0';
                  bVar9 = 2 < iVar4 - 0x110U;
                  cVar12 = bVar11 && bVar9;
                } while (!bVar11 || !bVar9);
                iVar4 = nop_0002b208();
                bVar11 = cVar12 != '\0';
                bVar9 = 0x14 < iVar4 - 299U;
                cVar12 = bVar11 && bVar9;
              } while (!bVar11 || !bVar9);
              iVar4 = nop_0002b200();
              bVar11 = cVar12 != '\0';
              bVar9 = 5 < iVar4 - 0x180U;
              cVar12 = bVar11 && bVar9;
            } while (!bVar11 || !bVar9);
            iVar4 = nop_0002b1f8();
            bVar11 = cVar12 != '\0';
            bVar9 = 1 < iVar4 - 400U;
            cVar12 = bVar11 && bVar9;
          } while (!bVar11 || !bVar9);
          iVar4 = nop_0002b1f0();
          bVar11 = cVar12 != '\0';
          bVar9 = 1 < iVar4 - 0x196U;
          cVar12 = bVar11 && bVar9;
        } while (!bVar11 || !bVar9);
        iVar4 = nop_0002b1e8();
        bVar11 = cVar12 != '\0';
        bVar9 = 2 < iVar4 - 0x1a0U;
        cVar12 = bVar11 && bVar9;
      } while (!bVar11 || !bVar9);
      uVar3 = nop_0002b1e0();
      bVar11 = cVar12 == '\0';
      cVar12 = false;
    } while (bVar11 || uVar3 - 0x1b1 < 3);
    cVar10 = 0x1b6 < uVar3;
    bVar11 = uVar3 == 0x1b7;
LAB_0002af94:
    do {
      if (bVar11) goto switchD_0002adf2_caseD_0;
      uVar3 = nop_0002b1d8();
      cVar12 = false;
      if ((cVar10 == '\0' || uVar3 - 0x1e0 < 2) || uVar3 - 0x1e3 < 2) goto LAB_0002b0a0;
      cVar10 = 0x1fe < uVar3;
      bVar11 = true;
    } while (uVar3 == 0x1ff);
    uVar6 = 0x1fa;
LAB_0002b168:
    assert_0002b240(uVar3,uVar6);
switchD_0002adf2_caseD_0:
    ADC_frag_0002b298();
    iVar4 = ADC_fn_2b53c(param_1,param_2);
    if (iVar4 == 0) {
      if (*param_2 == 0) {
        uVar7 = *(ushort *)(param_1 + 10) & 0xfff8 | (short)(char)param_2[1] & 7U;
      }
      else {
        uVar7 = *(ushort *)(param_1 + 10) & 0xf8ff | ((short)(char)param_2[1] & 7U) << 8;
      }
      *(ushort *)(param_1 + 10) = uVar7;
      bVar1 = param_2[1];
      if (bVar1 != 0) {
        if (param_1 == uVar2) {
          piVar8 = DAT_0002b538 + 1;
          piVar5 = DAT_0002b538;
        }
        else {
          piVar5 = DAT_0002b538 + 2;
          piVar8 = DAT_0002b538 + 3;
        }
        if (bVar1 == 1) {
          *piVar5 = (int)*(short *)(param_2 + 2);
        }
        else {
          if (bVar1 == 0) goto switchD_0002adf2_default;
          if (bVar1 == 3) {
            *piVar5 = (int)*(short *)(param_2 + 2);
          }
          else if (2 < bVar1) goto switchD_0002adf2_default;
          *piVar8 = (int)*(short *)(param_2 + 4);
        }
      }
      uVar6 = 0;
      goto LAB_0002b1c0;
    }
  }
switchD_0002adf2_default:
  uVar6 = 4;
LAB_0002b1c0:
  return CONCAT44(param_4,uVar6);
}

// ===== 0002b1d8 nop_0002b1d8

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b1d8(void)

{
  return;
}

// ===== 0002b1e0 nop_0002b1e0

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b1e0(void)

{
  return;
}

// ===== 0002b1e8 nop_0002b1e8

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b1e8(void)

{
  return;
}

// ===== 0002b1f0 nop_0002b1f0

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b1f0(void)

{
  return;
}

// ===== 0002b1f8 nop_0002b1f8

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b1f8(void)

{
  return;
}

// ===== 0002b200 nop_0002b200

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b200(void)

{
  return;
}

// ===== 0002b208 nop_0002b208

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b208(void)

{
  return;
}

// ===== 0002b210 nop_0002b210

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b210(void)

{
  return;
}

// ===== 0002b218 nop_0002b218

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b218(void)

{
  return;
}

// ===== 0002b220 nop_0002b220

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b220(void)

{
  return;
}

// ===== 0002b228 nop_0002b228

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b228(void)

{
  return;
}

// ===== 0002b230 nop_0002b230

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b230(void)

{
  return;
}

// ===== 0002b238 nop_0002b238

/* compiler fragment; callers: ADC_AddAdcChannel */

void nop_0002b238(void)

{
  return;
}

// ===== 0002b240 assert_0002b240

/* compiler fragment; callers: ADC_AddAdcChannel */

void assert_0002b240(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 0002b246 ADC_ChannelCmd

/* hc32f46x_adc.c (inferred) */

undefined4 ADC_ChannelCmd(int param_1,int param_2,int param_3)

{
  int iVar1;
  char cVar2;
  
  if ((param_1 == 0) || (cVar2 = param_2 == 2, 1 < param_2)) {
    return 4;
  }
  iVar1 = lit_0002b43a();
  if (cVar2 == '\0') {
    cVar2 = param_1 == DAT_0002b640;
    iVar1 = DAT_0002b640;
  }
  if (cVar2 == '\0') {
    assert_0002b3cc(iVar1,600);
  }
  ADC_frag_0002b298();
  if (param_2 == 0) {
    *(ushort *)(param_1 + 10) = *(ushort *)(param_1 + 10) & 0xff7f | (ushort)(param_3 == 1) << 7;
  }
  else {
    *(ushort *)(param_1 + 10) = *(ushort *)(param_1 + 10) & 0x7fff | (ushort)(param_3 == 1) << 0xf;
  }
  return 0;
}

// ===== 0002b298 ADC_frag_0002b298

/* compiler fragment; callers:
   ADC_AddAdcChannel,ADC_ChannelCmd,ADC_Init,ADC_StartConvert,ADC_fn_L1849 */

void ADC_frag_0002b298(void)

{
  byte *unaff_r4;
  
  *unaff_r4 = *unaff_r4 & 0xfe;
  return;
}

// ===== 0002b2a2 ADC_ConfigChannel

/* hc32f46x_adc.c (inferred) */

int ADC_ConfigChannel(int param_1,uint *param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  char cVar7;
  
  if ((param_1 == 0 || param_2 == (uint *)0x0) ||
     (cVar7 = (byte)param_2[1] == 2, 1 < (byte)param_2[1])) {
    return 4;
  }
  lit_0002b43a();
  if (cVar7 == '\0') {
    uVar1 = lit_0002b44c();
    if (cVar7 == '\0') {
      assert_0002b3cc(uVar1,0x2cc);
    }
    uVar6 = *param_2 & 0x1ff;
  }
  else {
    uVar6 = *param_2 & 0x1ffff;
  }
  iVar2 = ADC_SetSeqChannels();
  if (iVar2 != 0) {
    return iVar2;
  }
  uVar3 = 0;
  uVar4 = 0;
  for (; uVar6 != 0; uVar6 = uVar6 >> 1) {
    if ((int)(uVar6 << 0x1f) < 0) {
      uVar5 = uVar4 & 0xff;
      uVar3 = uVar3 & 0xff;
      uVar4 = uVar5 + 1;
      *(undefined1 *)(param_1 + uVar3 + 0x20) = *(undefined1 *)(param_2[2] + uVar5);
    }
    uVar3 = uVar3 + 1;
  }
  return 0;
}

// ===== 0002b30a ADC_SetSeqChannels

/* sequence A/B channel mask update */

undefined4 ADC_SetSeqChannels(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort *puVar4;
  uint uVar5;
  byte *unaff_r4;
  int unaff_r5;
  uint unaff_r6;
  
  cVar1 = *(char *)(unaff_r5 + 4);
  *unaff_r4 = *unaff_r4 & 0xfe;
  puVar4 = DAT_0002b64c;
  uVar5 = unaff_r6 & 0xffff;
  uVar2 = (ushort)unaff_r6;
  if (unaff_r4 == DAT_0002b644) {
    uVar3 = (ushort)(unaff_r6 >> 0x10);
    if (cVar1 == '\0') {
      if ((DAT_0002b64c[2] & uVar5) == 0 && ((uint)DAT_0002b64c[3] & unaff_r6 >> 0x10) == 0) {
        *DAT_0002b64c = *DAT_0002b64c | uVar2;
        puVar4[1] = puVar4[1] | uVar3;
      }
    }
    else if ((*DAT_0002b64c & uVar5) == 0 && ((uint)DAT_0002b64c[1] & unaff_r6 >> 0x10) == 0) {
      DAT_0002b64c[2] = DAT_0002b64c[2] | uVar2;
      puVar4[3] = puVar4[3] | uVar3;
    }
  }
  else if (cVar1 == '\0') {
    if ((*(ushort *)(unaff_r4 + 0x10) & uVar5) == 0) {
      *(ushort *)(unaff_r4 + 0xc) = *(ushort *)(unaff_r4 + 0xc) | uVar2;
    }
  }
  else if ((*(ushort *)(unaff_r4 + 0xc) & uVar5) == 0) {
    *(ushort *)(unaff_r4 + 0x10) = *(ushort *)(unaff_r4 + 0x10) | uVar2;
  }
  return 0;
}

// ===== 0002b314 ADC_StartConvert

/* hc32f46x_adc.c (inferred) */

undefined4 ADC_StartConvert(int param_1,uint param_2)

{
  int iVar1;
  char cVar2;
  
  cVar2 = param_1 == 0;
  if ((bool)cVar2) {
    return 4;
  }
  iVar1 = lit_0002b358();
  if (cVar2 == '\0') {
    cVar2 = param_1 == DAT_0002b3c8;
    iVar1 = DAT_0002b3c8;
  }
  if (cVar2 == '\0') {
    assert_0002b364(iVar1,0x35f);
  }
  if ((param_2 != 0) && (6 < param_2 - 1)) {
    assert_0002b364(param_2 - 1,0x360);
  }
  ADC_frag_0002b298();
  *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & 0xf8ff | (ushort)((param_2 & 7) << 8);
  return 0;
}

// ===== 0002b358 lit_0002b358

/* compiler fragment; callers: ADC_StartConvert */

undefined4 lit_0002b358(void)

{
  return DAT_0002b644;
}

// ===== 0002b364 assert_0002b364

/* compiler fragment; callers: ADC_Init,ADC_StartConvert */

void assert_0002b364(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 0002b36a ADC_fn_L899

/* hc32f46x_adc.c line 899 */

undefined4 ADC_fn_L899(int param_1,uint param_2)

{
  ushort uVar1;
  int unaff_r6;
  char cVar2;
  
  cVar2 = param_1 == 0;
  if ((bool)cVar2) {
    return 4;
  }
  nop_0002b3bc();
  if (cVar2 == '\0') {
    if (param_1 != DAT_0002b3c8) {
      assert_0002b3cc(DAT_0002b3c8,899);
    }
    param_2 = param_2 & 0x1ff;
  }
  else {
    param_2 = param_2 & 0x1ffff;
  }
  uVar1 = ADC_fn_L899_frag_0002b3b0();
  *(ushort *)(param_1 + 0x14) = uVar1 | (ushort)param_2;
  if (param_1 == unaff_r6) {
    *DAT_0002b648 = *DAT_0002b648 | (ushort)(param_2 >> 0x10);
  }
  return 0;
}

// ===== 0002b3b0 ADC_fn_L899_frag_0002b3b0

/* compiler fragment; callers: ADC_fn_L899 */

undefined2 ADC_fn_L899_frag_0002b3b0(void)

{
  byte *unaff_r5;
  
  *unaff_r5 = *unaff_r5 & 0xfe;
  return *(undefined2 *)(unaff_r5 + 0x14);
}

// ===== 0002b3bc nop_0002b3bc

/* compiler fragment; callers: ADC_fn_L899 */

void nop_0002b3bc(void)

{
  return;
}

// ===== 0002b3cc assert_0002b3cc

/* compiler fragment; callers:
   ADC_ChannelCmd,ADC_ConfigChannel,ADC_fn_L1849,ADC_fn_L899,UsbHid_SendReport */

void assert_0002b3cc(void)

{
  DDL_AssertHandler(s_D__N8_16_24_Software_Host_App_dr_0002b3d4);
  return;
}

// ===== 0002b43a lit_0002b43a

/* compiler fragment; callers: ADC_ChannelCmd,ADC_ConfigChannel,ADC_fn_L1849,UsbHid_SendReport */

undefined4 lit_0002b43a(void)

{
  return DAT_0002b644;
}

// ===== 0002b44c lit_0002b44c

/* compiler fragment; callers: ADC_ConfigChannel,ADC_fn_L1849 */

undefined4 lit_0002b44c(void)

{
  return DAT_0002b640;
}

// ===== 0002b454 ADC_fn_L1849

/* hc32f46x_adc.c line 1849 */

longlong ADC_fn_L1849(int param_1,uint param_2,uint param_3,uint param_4)

{
  ushort *puVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char cVar6;
  
  cVar6 = param_1 == 0;
  if (!(bool)cVar6) {
    lit_0002b43a();
    if (cVar6 == '\0') {
      uVar2 = lit_0002b44c();
      if (cVar6 == '\0') {
        assert_0002b3cc(uVar2,0x739);
      }
      param_3 = param_3 - 4;
      if (param_3 < 8) {
        param_2 = param_2 & 0xff;
LAB_0002b488:
        ADC_frag_0002b298();
        uVar3 = 0;
        for (; param_2 != 0; param_2 = param_2 >> 1) {
          uVar4 = uVar3;
          if ((int)(param_2 << 0x1f) < 0) {
            uVar4 = uVar3 & 0xff;
            iVar5 = (uVar3 & 3) << 2;
            puVar1 = (ushort *)(param_1 + (uVar4 >> 2) * 2 + 0x38);
            *puVar1 = *puVar1 & ~(ushort)(0xf << iVar5);
            *puVar1 = (ushort)(param_3 << iVar5) | *puVar1;
          }
          uVar3 = uVar4 + 1;
        }
        return (ulonglong)param_4 << 0x20;
      }
    }
    else if ((int)param_3 < 0x10) {
      param_2 = param_2 & 0xffff;
      goto LAB_0002b488;
    }
  }
  return CONCAT44(param_4,4);
}

// ===== 0002b53c ADC_fn_2b53c

/* hc32f46x_adc.c */

undefined4 ADC_fn_2b53c(int param_1,byte *param_2)

{
  ushort uVar1;
  byte *pbVar2;
  undefined4 uVar3;
  uint uVar4;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  byte *pbVar8;
  byte *pbVar9;
  bool bVar10;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  
  local_20 = DAT_0002b65c;
  uStack_1c = DAT_0002b660;
  local_28 = DAT_0002b664;
  uStack_24 = DAT_0002b668;
  uVar4 = (uint)(char)param_2[1];
  if (uVar4 == 0) {
LAB_0002b5e0:
    uVar3 = 0;
  }
  else {
    if (param_1 == DAT_0002b644) {
      pbVar2 = (byte *)*DAT_0002b650;
      pbVar5 = (byte *)DAT_0002b650[1];
      uVar1 = *DAT_0002b654;
      iVar6 = 0;
    }
    else {
      pbVar2 = (byte *)DAT_0002b650[2];
      pbVar5 = (byte *)DAT_0002b650[3];
      uVar1 = *DAT_0002b658;
      iVar6 = 4;
    }
    pbVar9 = (byte *)(uint)*(ushort *)((int)&local_20 + (uint)*param_2 * 2 + iVar6);
    pbVar8 = (byte *)(int)*(short *)(param_2 + 2);
    if (*param_2 == 0) {
      uVar1 = uVar1 >> 8;
    }
    if (pbVar8 != pbVar9) {
      param_2 = (byte *)(int)*(short *)(param_2 + 4);
    }
    uVar7 = uVar1 & 3;
    if ((pbVar8 != pbVar9 && param_2 != pbVar9) &&
       ((-1 < (int)((uint)uVar1 << 0x18) || (uVar4 != uVar7)))) {
      if (uVar4 == 1) {
        pbVar9 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6);
        bVar10 = pbVar8 != pbVar9;
        if (bVar10) {
          pbVar9 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6 + 2);
        }
        if (bVar10 && pbVar8 != pbVar9) {
          param_2 = pbVar8;
          if (uVar7 != 2) {
            if (uVar7 != 3) goto LAB_0002b5e0;
            if (pbVar8 == pbVar2) goto LAB_0002b63a;
          }
joined_r0x0002b5de:
          if (param_2 != pbVar5) goto LAB_0002b5e0;
        }
      }
      else if (uVar4 != 0) {
        if (uVar4 == 3) {
          pbVar9 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6);
          bVar10 = pbVar8 != pbVar9;
          if (bVar10) {
            pbVar9 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6 + 2);
          }
          if (bVar10 && pbVar8 != pbVar9) {
            pbVar9 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6);
            bVar10 = param_2 != pbVar9;
            if (bVar10) {
              pbVar9 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6 + 2);
            }
            if (bVar10 && param_2 != pbVar9) {
              if (uVar7 == 1) {
                if (pbVar8 != pbVar2) goto LAB_0002b628;
              }
              else {
                if (uVar7 != 2) goto LAB_0002b5e0;
                if (pbVar8 != pbVar5) goto joined_r0x0002b5de;
              }
            }
          }
        }
        else if (uVar4 < 3) {
          pbVar8 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6);
          bVar10 = param_2 != pbVar8;
          if (bVar10) {
            pbVar8 = (byte *)(uint)*(ushort *)((int)&local_28 + iVar6 + 2);
          }
          if (bVar10 && param_2 != pbVar8) {
            if (uVar7 == 1) {
LAB_0002b628:
              if (param_2 != pbVar2) goto LAB_0002b5e0;
            }
            else {
              if (uVar7 != 3) goto LAB_0002b5e0;
              if (param_2 != pbVar2) goto joined_r0x0002b5de;
            }
          }
        }
      }
    }
LAB_0002b63a:
    uVar3 = 4;
  }
  return uVar3;
}

// ===== 0002b9e0 TIMER0_BaseInit

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hc32f46x_timer0.c */

void TIMER0_BaseInit(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = _DAT_0002bb90;
  if (param_1 != _DAT_0002bb90) {
    iVar1 = DAT_0002bb8c;
  }
  if (param_1 != _DAT_0002bb90 && param_1 != iVar1) {
    DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_0002bb93 + 1,0xf9);
  }
  if (1 < param_2) {
    DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_0002bb93 + 1,0xfa);
  }
  if (1 < param_3) {
    DDL_AssertHandler(s__D__N8_16_24_Software_Host_App_d_0002bb93 + 1,0xfb);
  }
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffe | param_3 & 1;
    do {
    } while (param_3 != (*(uint *)(param_1 + 0x10) & 1));
  }
  else if (param_2 == 1) {
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffeffff | (param_3 & 1) << 0x10;
    do {
    } while (param_3 != -((*(int *)(param_1 + 0x10) << 0xf) >> 0x1f));
  }
  return;
}

// ===== 0002ba5a TIMER0_Cmd

/* hc32f46x_timer0.c (inferred) */

undefined4 TIMER0_Cmd(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  char *extraout_r2;
  undefined4 in_r3;
  int unaff_r4;
  char in_ZR;
  ulonglong uVar7;
  
  uVar7 = lit_0002bb7e();
  iVar5 = (int)(uVar7 >> 0x20);
  iVar2 = (int)uVar7;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0002bb8c;
    iVar2 = DAT_0002bb8c;
  }
  if (in_ZR == '\0') {
    iVar2 = assert_0002bb78(iVar2,0x1d6);
  }
  if (0x1ffffffff < uVar7) {
    iVar2 = assert_0002bb78(iVar2,0x1d7);
  }
  if (extraout_r2 == (char *)0x0) {
    assert_0002bb78(iVar2,0x1d8);
  }
  uVar3 = (uint)*extraout_r2;
  if ((((1 < uVar3) && (uVar3 != 2 && uVar3 != 3)) && (uVar3 != 4 && uVar3 != 5)) &&
     ((uVar3 != 6 && uVar3 != 7 && ((uVar3 != 8 && uVar3 != 9) && uVar3 != 10)))) {
    assert_0002bb78(uVar3,0x1d9);
  }
  if (1 < (uint)(int)extraout_r2[1]) {
    assert_0002bb78((int)extraout_r2[1],0x1da);
  }
  if (1 < (uint)(int)extraout_r2[2]) {
    assert_0002bb78((int)extraout_r2[2],0x1db);
  }
  if (1 < (uint)(int)extraout_r2[3]) {
    assert_0002bb78((int)extraout_r2[3],0x1dc);
  }
  uVar3 = *(uint *)(unaff_r4 + 0x10);
  if (iVar5 == 0) {
    uVar6 = (uint)extraout_r2[3];
    uVar4 = uVar3 & 0xfffffeff | (uVar6 & 1) << 8;
    if (uVar6 == 0) {
      uVar4 = uVar3 & 0xfffffcff | ((int)extraout_r2[1] & 1U) << 9;
    }
    else if (uVar6 == 1) {
      uVar4 = uVar3 & 0xfffffaff | 0x100 | ((int)extraout_r2[2] & 1U) << 10;
    }
    *(uint *)(unaff_r4 + 0x10) = uVar4 & 0xffffff0f | ((int)*extraout_r2 & 0xfU) << 4;
    uVar1 = *(ushort *)(extraout_r2 + 4);
    *(uint *)(unaff_r4 + 8) = (uint)uVar1;
    do {
    } while ((uint)uVar1 != (*(uint *)(unaff_r4 + 8) & 0xffff));
    return in_r3;
  }
  if (iVar5 != 1) {
    return in_r3;
  }
  uVar6 = (uint)extraout_r2[3];
  uVar4 = uVar3 & 0xfeffffff | (uVar6 & 1) << 0x18;
  if (uVar6 == 0) {
    uVar4 = uVar3 & 0xfcffffff | ((int)extraout_r2[1] & 1U) << 0x19;
  }
  else if (uVar6 == 1) {
    uVar4 = uVar3 & 0xfaffffff | 0x1000000 | ((int)extraout_r2[2] & 1U) << 0x1a;
  }
  *(uint *)(unaff_r4 + 0x10) = uVar4 & 0xff0fffff | ((int)*extraout_r2 & 0xfU) << 0x14;
  uVar1 = *(ushort *)(extraout_r2 + 4);
  *(uint *)(unaff_r4 + 0xc) = (uint)uVar1;
  do {
  } while ((uint)uVar1 != (*(uint *)(unaff_r4 + 0xc) & 0xffff));
  return in_r3;
}

// ===== 0002bb78 assert_0002bb78

/* compiler fragment; callers: TIMER0_Cmd */

void assert_0002bb78(void)

{
  DDL_AssertHandler();
  return;
}

// ===== 0002bb7e lit_0002bb7e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: TIMER0_Cmd */

undefined4 lit_0002bb7e(void)

{
  return _DAT_0002bb90;
}

// ===== 00036d5c SystemInit

/* enables FPU (CPACR) */

undefined4 SystemInit(void)

{
  uint uVar1;
  
  uVar1 = DAT_e000ed88;
  DAT_e000ed88 = uVar1 | 0xf00000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return 0x2000000;
}

// ===== 000370a0 IRQ133_Handler

/* vector 149 */

void IRQ133_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 000370a4 IRQ134_Handler

/* vector 150 */

void IRQ134_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 000370a8 IRQ135_Handler

/* vector 151 */

void IRQ135_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

