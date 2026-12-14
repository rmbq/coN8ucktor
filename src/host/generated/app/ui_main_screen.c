/*
 * app/ui_main_screen.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001480c Ui_DrawGradientTextEx

undefined8
Ui_DrawGradientTextEx
          (undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5,
          int param_6)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  short local_14;
  short local_12;
  
  local_14 = (short)param_2;
  local_12 = (short)((uint)param_2 >> 0x10);
  if (param_6 == 1) {
    if (param_5 == 0) {
      uVar5 = DAT_000154d4;
    }
    else {
      uVar5 = DAT_000154d0;
    }
    uVar4 = 1;
  }
  else {
    uVar4 = Ui_BuildGradient(param_3,param_5,param_3,param_4,param_1);
    uVar5 = DAT_000154d8;
  }
  psVar3 = DAT_00015598;
  Ui_frag_00016a76(uVar4,uVar5,0xe);
  local_14 = local_14 + 4;
  sVar2 = *psVar3 + local_14;
  sVar1 = psVar3[1];
  uVar4 = Ui_BuildGradient(param_4,param_5);
  Ui_frag_00016a76(uVar4,psVar3,0xe);
  return CONCAT26(local_12,CONCAT24(sVar2 + -3,CONCAT22((local_12 - sVar1) + 3,local_14)));
}

// ===== 00014972 Ui_DrawElapsedTime

undefined8 Ui_DrawElapsedTime(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  char *pcVar3;
  uint uVar4;
  char cVar5;
  char cVar6;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uVar1 = DAT_000156a8;
  uVar2 = *(uint *)(param_1 * 0x28 + DAT_000155fc + 0x24c);
  uVar4 = (uVar2 % 0xe10) / 0x3c;
  uStack_1c = param_3;
  uStack_18 = param_4;
  Ui_frag_00014a68();
  if ((uVar2 / 0xe10 & 0xff) < 10) {
    cVar6 = SBORROW4(uVar4,10);
    cVar5 = (int)(uVar4 - 10) < 0;
    if (uVar4 < 10) {
      nop_00014a70();
      if (cVar5 == cVar6) {
        pcVar3 = (char *)0x14a08;
      }
      else {
        pcVar3 = s_0_d_0_d_0_d_00014a14;
      }
    }
    else {
      nop_00014a70();
      if (cVar5 == cVar6) {
        pcVar3 = s_0_d__d__d_00014a20;
      }
      else {
        pcVar3 = s_0_d__d_0_d_00014a2c;
      }
    }
  }
  else {
    cVar6 = SBORROW4(uVar4,10);
    cVar5 = (int)(uVar4 - 10) < 0;
    if (uVar4 < 10) {
      nop_00014a70();
      if (cVar5 == cVar6) {
        pcVar3 = (char *)0x14a38;
      }
      else {
        pcVar3 = s__d_0_d_0_d_00014a44;
      }
    }
    else {
      nop_00014a70();
      if (cVar5 == cVar6) {
        pcVar3 = s__d__d__d_00014a5c;
      }
      else {
        pcVar3 = s__d__d_0_d_00014a50;
      }
    }
  }
  sprintf(uVar1,pcVar3);
  Text_DrawAligned(uVar1,&uStack_1c,0xc);
  return CONCAT44(uStack_1c,param_2);
}

// ===== 00014a68 Ui_frag_00014a68

/* compiler fragment; callers: Ui_DrawElapsedTime,Ui_DrawVoltage */

void Ui_frag_00014a68(undefined4 param_1,undefined4 param_2)

{
  undefined1 uStack00000004;
  
  memcpy(&uStack00000004,param_2,8);
  return;
}

// ===== 00014a6a Ui_DrawVoltageCurrent_frag_00014a6a

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

void Ui_DrawVoltageCurrent_frag_00014a6a(undefined4 param_1,undefined4 param_2)

{
  memcpy(param_1,param_2,8);
  return;
}

// ===== 00014a70 nop_00014a70

/* compiler fragment; callers: Ui_DrawElapsedTime */

void nop_00014a70(void)

{
  return;
}

// ===== 00014a7a Ui_DrawVoltage

/* strings 1.00 from 0x0800bbc4 */

undefined8 Ui_DrawVoltage(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  uint local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = param_3;
  uStack_10 = param_4;
  Ui_frag_00014a68();
  iVar2 = Ui_frag_00014f4c();
  uVar1 = DAT_000156a8;
  uVar3 = *(short *)(iVar2 + 0x238) + 5;
  *(ushort *)(iVar2 + 0x238) = uVar3;
  uVar4 = (uint)uVar3;
  local_18 = param_2;
  if (uVar4 < 100) {
    sprintf(uVar1,s_0_0_dV_00014b04,uVar4 / 10);
  }
  else if (uVar4 - 100 < 900) {
    sprintf(uVar1,s_0__d_dV_00014b0c,uVar4 / 100,(uVar4 % 100) / 10);
  }
  else {
    local_18 = ((uVar4 % 1000) % 100) / 10;
    sprintf(uVar1,s__d__d_dV_00014b14);
  }
  Text_DrawAligned(uVar1,&uStack_14,0xc);
  return CONCAT44(uStack_14,local_18);
}

// ===== 00014b20 Ui_DrawVoltageCurrent

/* strings 1.00 from 0x0800bc90 */

void Ui_DrawVoltageCurrent(void)

{
  ushort uVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  ushort *puVar5;
  char *pcVar6;
  int extraout_r3;
  int extraout_r3_00;
  char cVar7;
  char cVar8;
  char cVar9;
  undefined1 auStack_1c [8];
  
  Ui_DrawVoltageCurrent_frag_00014a6a(auStack_1c);
  iVar4 = Ui_frag_00014f4c();
  uVar3 = DAT_000156a8;
  puVar5 = (ushort *)(iVar4 + 0x238);
  uVar1 = *puVar5;
  *puVar5 = uVar1 + 5;
  if ((ushort)(uVar1 + 5) < 100) {
    sVar2 = *(short *)(iVar4 + 0x23a);
    if (sVar2 < 0) {
      sVar2 = 0x32 - sVar2;
      *(short *)(iVar4 + 0x23a) = sVar2;
      if (sVar2 < 100) {
        Ui_DrawVoltageCurrent_frag_00014f3e();
        pcVar6 = s_0_0_dV____0_0_dA_00014cd8;
      }
      else {
        if (899 < (int)sVar2 - 100U) {
          Ui_DrawVoltageCurrent_frag_00014e4a();
          pcVar6 = s_0_0_dV_____d__dA_00014cfc;
          goto LAB_00014c94;
        }
        Ui_DrawVoltageCurrent_frag_00014e08();
        pcVar6 = s_0_0_dV____0__dA_00014cec;
      }
    }
    else {
      *(short *)(iVar4 + 0x23a) = sVar2 + 0x32;
      if ((short)(sVar2 + 0x32) < 100) {
        Ui_DrawVoltageCurrent_frag_00014f3e();
        pcVar6 = s_0_0_dV___0_0_dA_00014ca8;
      }
      else {
        if (899 < (int)*(short *)(iVar4 + 0x23a) - 100U) {
          Ui_DrawVoltageCurrent_frag_00014e4a();
          pcVar6 = s_0_0_dV____d__dA_00014cc8;
          goto LAB_00014c94;
        }
        Ui_DrawVoltageCurrent_frag_00014e08();
        pcVar6 = s_0_0_dV___0__dA_00014cb8;
      }
    }
    sprintf(uVar3,pcVar6);
  }
  else {
    if (*puVar5 - 100 < 900) {
      cVar9 = *(short *)(iVar4 + 0x23a) < 0;
      cVar7 = '\x01';
      cVar8 = '\0';
      if ((bool)cVar9) {
        Ui_DrawVoltageCurrent_frag_00014e18(puVar5,1000,100);
        if (cVar9 == cVar8) {
          if (extraout_r3 - 100U < 900) {
            Ui_DrawVoltageCurrent_frag_00014f5a();
            pcVar6 = s_0__d_dV____0__dA_00014d5c;
          }
          else {
            Ui_DrawVoltageCurrent_frag_00014eaa();
            pcVar6 = s_0__d_dV_____d__dA_00014d70;
          }
        }
        else {
          Ui_DrawVoltageCurrent_frag_00014f1c();
          pcVar6 = s_0__d_dV____0_0_dA_00014d48;
        }
      }
      else {
        Ui_DrawVoltageCurrent_frag_00014e1a();
        if (cVar9 == cVar8) {
          nop_00014dfc();
          if (cVar7 == '\0') {
            Ui_DrawVoltageCurrent_frag_00014f5a();
            pcVar6 = s_0__d_dV___0__dA_00014d24;
          }
          else {
            Ui_DrawVoltageCurrent_frag_00014eaa();
            pcVar6 = s_0__d_dV____d__dA_00014d34;
          }
        }
        else {
          Ui_DrawVoltageCurrent_frag_00014f1c();
          pcVar6 = s_0__d_dV___0_0_dA_00014d10;
        }
      }
    }
    else {
      cVar9 = *(short *)(iVar4 + 0x23a) < 0;
      cVar7 = '\x01';
      cVar8 = '\0';
      if ((bool)cVar9) {
        Ui_DrawVoltageCurrent_frag_00014e18(puVar5,1000,100);
        if (cVar9 == cVar8) {
          if (extraout_r3_00 - 100U < 900) {
            nop_00014e24();
            Ui_DrawVoltageCurrent_frag_00014f0c();
            pcVar6 = s__d__d_dV____0__dA_00014dd4;
          }
          else {
            Ui_DrawVoltageCurrent_frag_00014e66();
            pcVar6 = s__d__d_dV_____d__dA_00014de8;
          }
        }
        else {
          Ui_DrawVoltageCurrent_frag_00014ee8();
          pcVar6 = s__d__d_dV____0_0_dA_00014dc0;
        }
      }
      else {
        Ui_DrawVoltageCurrent_frag_00014e1a();
        if (cVar9 == cVar8) {
          nop_00014dfc();
          if (cVar7 == '\0') {
            nop_00014e24();
            Ui_DrawVoltageCurrent_frag_00014f0c();
            pcVar6 = s__d__d_dV___0__dA_00014d98;
          }
          else {
            Ui_DrawVoltageCurrent_frag_00014e66();
            pcVar6 = s__d__d_dV____d__dA_00014dac;
          }
        }
        else {
          Ui_DrawVoltageCurrent_frag_00014ee8();
          pcVar6 = s__d__d_dV___0_0_dA_00014d84;
        }
      }
    }
LAB_00014c94:
    sprintf(uVar3,pcVar6);
  }
  Text_DrawAligned(uVar3,auStack_1c,0xc);
  return;
}

// ===== 00014dfc nop_00014dfc

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

void nop_00014dfc(void)

{
  return;
}

// ===== 00014e08 Ui_DrawVoltageCurrent_frag_00014e08

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014e08(ushort *param_1)

{
  return CONCAT44(10,(uint)*param_1);
}

// ===== 00014e18 Ui_DrawVoltageCurrent_frag_00014e18

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

void Ui_DrawVoltageCurrent_frag_00014e18
               (int param_1,undefined4 param_2,undefined4 param_3,short param_4)

{
  *(short *)(param_1 + 2) = 0x32 - param_4;
  return;
}

// ===== 00014e1a Ui_DrawVoltageCurrent_frag_00014e1a

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

void Ui_DrawVoltageCurrent_frag_00014e1a
               (int param_1,undefined4 param_2,undefined4 param_3,short param_4)

{
  *(short *)(param_1 + 2) = param_4 + 0x32;
  return;
}

// ===== 00014e24 nop_00014e24

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

void nop_00014e24(void)

{
  return;
}

// ===== 00014e4a Ui_DrawVoltageCurrent_frag_00014e4a

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014e4a(ushort *param_1)

{
  return CONCAT44(10,(uint)*param_1);
}

// ===== 00014e66 Ui_DrawVoltageCurrent_frag_00014e66

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined2 Ui_DrawVoltageCurrent_frag_00014e66(undefined2 *param_1)

{
  return *param_1;
}

// ===== 00014eaa Ui_DrawVoltageCurrent_frag_00014eaa

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014eaa(ushort *param_1)

{
  return CONCAT44(100,(uint)*param_1);
}

// ===== 00014ee8 Ui_DrawVoltageCurrent_frag_00014ee8

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014ee8(ushort *param_1)

{
  return CONCAT44(1000,(uint)*param_1);
}

// ===== 00014f0c Ui_DrawVoltageCurrent_frag_00014f0c

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014f0c(ushort *param_1)

{
  return CONCAT44(1000,(uint)*param_1);
}

// ===== 00014f1c Ui_DrawVoltageCurrent_frag_00014f1c

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014f1c(ushort *param_1)

{
  return CONCAT44(100,(uint)*param_1);
}

// ===== 00014f3e Ui_DrawVoltageCurrent_frag_00014f3e

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014f3e(ushort *param_1)

{
  return CONCAT44(10,(uint)*param_1);
}

// ===== 00014f4c Ui_frag_00014f4c

/* compiler fragment; callers: Ui_DrawVoltage,Ui_DrawVoltageCurrent */

int Ui_frag_00014f4c(void)

{
  short unaff_r4;
  
  return DAT_000155fc + unaff_r4 * 0x28;
}

// ===== 00014f5a Ui_DrawVoltageCurrent_frag_00014f5a

/* compiler fragment; callers: Ui_DrawVoltageCurrent */

undefined8 Ui_DrawVoltageCurrent_frag_00014f5a(ushort *param_1,undefined4 param_2,int param_3)

{
  return CONCAT44((uint)*param_1 - param_3 * (*param_1 / 100),(uint)*param_1);
}

// ===== 00014f80 Ui_AnyBoardFlagSet

/* callgraph 0.76 from 0x0800c33c */

undefined1 Ui_AnyBoardFlagSet(void)

{
  char cVar1;
  undefined1 uVar2;
  bool bVar3;
  
  cVar1 = *(char *)(DAT_000155fc + 0x252);
  bVar3 = cVar1 != '\0';
  if (!bVar3) {
    cVar1 = *(char *)(DAT_000155fc + 0x392);
  }
  if ((bVar3 || cVar1 != '\0') || (uVar2 = 0, *(char *)(DAT_000155fc + 0x4d2) != '\0')) {
    uVar2 = 1;
  }
  return uVar2;
}

// ===== 00014f9e Ui_CountSelectedChannels

/* fuzzy 0.88 from 0x0800c35e */

char Ui_CountSelectedChannels(void)

{
  char cVar1;
  uint uVar2;
  
  cVar1 = '\0';
  uVar2 = 0;
  do {
    if (((uint)*(byte *)(DAT_00015adc + 0x12) & 1 << (uVar2 & 0xff)) != 0) {
      cVar1 = cVar1 + '\x01';
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return cVar1;
}

// ===== 00014fbe Ui_CountActiveChannels

/* gapfill 0.78 from 0x0800c37e */

char Ui_CountActiveChannels(void)

{
  char cVar1;
  uint uVar2;
  
  cVar1 = '\0';
  for (uVar2 = 0; uVar2 = uVar2 & 0xff, uVar2 < (uint)*(byte *)(DAT_00015adc + 0x16) << 3;
      uVar2 = uVar2 + 1) {
    if ((int)((*(uint *)(DAT_00015adc + 0x34) >> uVar2) << 0x1f) < 0) {
      cVar1 = cVar1 + '\x01';
    }
  }
  return cVar1;
}

// ===== 00014fe2 Ui_RefreshChannelMasks

/* fuzzy 0.82 from 0x0800c3a2 */

undefined4 Ui_RefreshChannelMasks(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 unaff_r7;
  
  Ui_SyncChannelLayout();
  iVar1 = DAT_00015adc;
  uVar2 = *(uint *)(DAT_00015adc + 0x34);
  if (uVar2 == 0) {
    *(undefined4 *)(DAT_00015adc + 0x44) = 1;
    *(undefined4 *)(iVar1 + 0x48) = 1;
  }
  uVar4 = 0;
  while( true ) {
    if ((uint)*(byte *)(iVar1 + 0x16) << 3 <= uVar4) {
      return unaff_r7;
    }
    if ((*(int *)(iVar1 + 0x4c) == 0) && ((int)((uVar2 >> uVar4) << 0x1f) < 0)) break;
    uVar4 = uVar4 + 1 & 0xff;
  }
  iVar3 = 1 << uVar4;
  *(int *)(iVar1 + 0x50) = iVar3;
  *(int *)(iVar1 + 0x48) = iVar3;
  if (*(int *)(iVar1 + 0x44) != iVar3) {
    *(int *)(iVar1 + 0x4c) = *(int *)(iVar1 + 0x44);
    *(undefined1 *)(iVar1 + 6) = 1;
  }
  *(int *)(iVar1 + 0x44) = iVar3;
  return unaff_r7;
}

// ===== 0001502c Ui_ResetChannelFlags

/* fuzzy 0.93 from 0x0800c3ee */

void Ui_ResetChannelFlags(void)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = DAT_00015adc;
  iVar2 = DAT_000155fc;
  bVar1 = *(byte *)(DAT_00015adc + 0x16);
  if (*(char *)(DAT_00015adc + 1) == '\0') {
    *(undefined1 *)(DAT_00015adc + 8) = 0;
    *(undefined1 *)(iVar4 + 7) = 0;
    for (uVar3 = 0; uVar3 < (uint)bVar1 << 3; uVar3 = uVar3 + 1 & 0xff) {
      iVar4 = (short)uVar3 * 0x28 + iVar2;
      *(undefined1 *)(iVar4 + 0x5f1) = 0;
      *(undefined1 *)(iVar4 + 0x5f6) = 0;
    }
  }
  else {
    for (uVar3 = 0; uVar3 < (uint)bVar1 << 3; uVar3 = uVar3 + 1 & 0xff) {
      if (-1 < (int)((*(uint *)(iVar4 + 0x34) >> uVar3) << 0x1f)) {
        iVar5 = (short)uVar3 * 0x28 + iVar2;
        *(undefined1 *)(iVar5 + 0x5f1) = 0;
        *(undefined1 *)(iVar5 + 0x5f6) = 0;
      }
    }
  }
  return;
}

// ===== 00015088 Ui_FirstSelectedChannel

/* callgraph 0.87 from 0x0800c44e */

uint Ui_FirstSelectedChannel(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if ((uint)*(byte *)(DAT_00015adc + 0x16) << 3 <= uVar1) {
      return 0;
    }
    if ((int)((*(uint *)(DAT_00015adc + 0x44) >> uVar1) << 0x1f) < 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 000150aa Ui_FirstCursorChannel

/* callgraph 0.87 from 0x0800c470 */

uint Ui_FirstCursorChannel(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if ((uint)*(byte *)(DAT_00015adc + 0x16) << 3 <= uVar1) {
      return 0;
    }
    if ((int)((*(uint *)(DAT_00015adc + 0x4c) >> uVar1) << 0x1f) < 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 000150cc Ui_FirstActiveChannel

/* fuzzy 0.87 from 0x0800c492 */

uint Ui_FirstActiveChannel(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if ((uint)*(byte *)(DAT_00015adc + 0x16) << 3 <= uVar1) {
      return 0;
    }
    if ((int)((*(uint *)(DAT_00015adc + 0x34) >> uVar1) << 0x1f) < 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 000150ee Ui_LastActiveChannel

/* fuzzy 0.83 from 0x0800c4b4 */

uint Ui_LastActiveChannel(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)*(byte *)(DAT_00015adc + 0x16) * 8;
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if (uVar2 <= uVar1) {
      return 0;
    }
    if ((*(uint *)(DAT_00015adc + 0x34) & (1 << (uVar2 - 1 & 0xff)) >> uVar1) != 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar2 - uVar1 & 0xff;
}

// ===== 00015124 Ui_ActiveMaskFrom

/* gapfill 0.82 from 0x0800c4e6 */

uint Ui_ActiveMaskFrom(int param_1)

{
  return *(uint *)(DAT_00015adc + 0x44) >> (param_1 - 7U & 0xff) & 0xff;
}

// ===== 00015132 Ui_ChannelToRow

/* exact 1.00 from 0x0800c506 */

char Ui_ChannelToRow(char param_1)

{
  char cVar1;
  char cVar2;
  
  cVar1 = Ui_FirstSelectedChannel();
  cVar2 = Ui_FirstCursorChannel();
  cVar2 = (cVar1 + param_1) - cVar2;
  if ('\a' < cVar2) {
    cVar2 = '\a';
  }
  return cVar2;
}

// ===== 0001514e Ui_RowToChannel

/* exact 1.00 from 0x0800c522 */

char Ui_RowToChannel(char param_1)

{
  char cVar1;
  char cVar2;
  
  cVar1 = Ui_FirstCursorChannel();
  cVar2 = Ui_FirstSelectedChannel();
  cVar2 = cVar2 + (param_1 - cVar1);
  if (cVar2 < '\x01') {
    cVar2 = '\0';
  }
  return cVar2;
}

// ===== 0001516a Ui_UpdateScroll

/* gapfill 0.64 from 0x0800c53e */

undefined4 Ui_UpdateScroll(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  undefined4 in_r3;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  
  iVar2 = DAT_00015adc;
  cVar1 = *(char *)(DAT_00015adc + 0xb);
  uVar11 = (uint)*(byte *)(DAT_00015adc + 0x16) << 3;
  iVar3 = Ui_CountSelectedChannels();
  if (iVar3 < 2) {
    for (uVar12 = 0; uVar12 = uVar12 & 0xff, uVar12 < uVar11; uVar12 = uVar12 + 1) {
      if ((int)((*(uint *)(iVar2 + 0x34) >> uVar12) << 0x1f) < 0) {
        uVar4 = Ui_FirstSelectedChannel();
        if (uVar12 < uVar4) {
          *(undefined1 *)(iVar2 + 0x10) = 1;
        }
        else {
          *(undefined1 *)(iVar2 + 0x11) = 1;
        }
        break;
      }
    }
  }
  else {
    iVar3 = Ui_FirstSelectedChannel();
    Ui_ActiveMaskFrom((iVar3 + 7) - (int)cVar1 & 0xff);
    uVar5 = Ui_NextActiveChannel();
    *(undefined4 *)(iVar2 + 0x50) = uVar5;
  }
  uVar4 = *(uint *)(iVar2 + 0x48);
  uVar12 = *(uint *)(iVar2 + 0x44);
  if (*(char *)(iVar2 + 0x11) == '\0' && *(char *)(iVar2 + 0x10) == '\0') {
    uVar7 = (uint)*(char *)(iVar2 + 0xc);
    uVar10 = (int)cVar1;
    for (uVar6 = 0; uVar6 < uVar11; uVar6 = uVar6 + 1 & 0xff) {
      uVar9 = uVar10;
      if ((int)((*(uint *)(iVar2 + 0x50) >> uVar6) << 0x1f) < 0) {
        uVar9 = uVar6;
        uVar7 = uVar10;
      }
      uVar10 = uVar9;
    }
    *(char *)(iVar2 + 0xc) = (char)uVar7;
    *(char *)(iVar2 + 0xb) = (char)uVar10;
    iVar3 = (int)*(char *)(iVar2 + 0xc);
    iVar8 = (int)*(char *)(iVar2 + 0xb);
    if (iVar3 == iVar8) goto LAB_00015236;
    *(undefined1 *)(iVar2 + 6) = 1;
    if (iVar8 < iVar3) {
      uVar4 = uVar4 >> (iVar3 - iVar8 & 0xffU);
    }
    else {
      uVar4 = uVar4 << (iVar8 - iVar3 & 0xffU);
    }
  }
  else {
    if (*(char *)(iVar2 + 0x10) == '\0') {
      if (*(char *)(iVar2 + 0x11) == '\0') goto LAB_00015236;
      *(undefined1 *)(iVar2 + 0x11) = 0;
      *(char *)(iVar2 + 0xc) = cVar1;
      *(undefined1 *)(iVar2 + 0xb) = 7;
      *(undefined1 *)(iVar2 + 6) = 1;
      iVar3 = Ui_LastActiveChannel();
      uVar11 = iVar3 - 1;
    }
    else {
      *(undefined1 *)(iVar2 + 0x10) = 0;
      *(undefined1 *)(iVar2 + 0xb) = 0;
      *(char *)(iVar2 + 0xc) = cVar1;
      *(undefined1 *)(iVar2 + 6) = 1;
      uVar11 = Ui_FirstActiveChannel();
    }
    uVar4 = 1 << (uVar11 & 0xff);
  }
  *(uint *)(iVar2 + 0x4c) = uVar12;
  uVar12 = uVar4;
LAB_00015236:
  *(uint *)(iVar2 + 0x44) = uVar12;
  *(uint *)(iVar2 + 0x48) = uVar4;
  *(uint *)(iVar2 + 0x50) = uVar12;
  return in_r3;
}

// ===== 0001523e Ui_SyncChannelLayout

undefined4 Ui_SyncChannelLayout(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint extraout_r1;
  uint extraout_r2;
  uint extraout_r2_00;
  int extraout_r2_01;
  int extraout_r2_02;
  undefined4 in_r3;
  uint extraout_r3;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  undefined8 uVar15;
  
  iVar6 = SlaveUpdate_GetSlaveCount();
  iVar4 = DAT_00015adc;
  iVar10 = DAT_000155fc;
  uVar11 = *(uint *)(DAT_00015adc + 0x34);
  *(char *)(DAT_00015adc + 0x16) = (char)iVar6;
  bVar1 = *(byte *)(iVar10 + 0x252);
  if (iVar6 < 2) {
    *(undefined1 *)(iVar4 + 0x16) = 1;
    if (uVar11 == bVar1) {
      return in_r3;
    }
    Ui_SyncChannelLayout_frag_00015424();
    uVar11 = 0;
    do {
      uVar12 = uVar11 & 0xff;
      iVar6 = iVar4 + uVar11;
      uVar11 = uVar11 + 1;
      *(bool *)(iVar6 + 0x1c) = (1 << uVar12 & extraout_r3) != 0;
    } while (uVar11 < 8);
    *(undefined1 *)(iVar4 + 5) = 1;
    if (extraout_r1 < extraout_r2) {
      Ui_SyncChannelLayout_frag_0001541e();
      iVar6 = *(int *)(iVar4 + 0x34);
      *(int *)(iVar4 + 0x38) = iVar6;
      uVar11 = (uint)*(byte *)(iVar10 + 0x252);
LAB_0001538a:
      *(uint *)(iVar4 + 0x34) = uVar11;
      iVar6 = uVar11 - iVar6;
    }
    else {
      Ui_SyncChannelLayout_frag_0001541e();
      iVar6 = *(int *)(iVar4 + 0x34);
      uVar13 = *(uint *)(iVar4 + 0x44);
      *(int *)(iVar4 + 0x38) = iVar6;
      uVar11 = (uint)*(byte *)(iVar10 + 0x252);
      *(uint *)(iVar4 + 0x34) = uVar11;
      uVar12 = iVar6 - uVar11;
      *(uint *)(iVar4 + 0x50) = uVar12;
      if (uVar12 != uVar13) {
        iVar6 = Ui_LastActiveChannel();
        iVar7 = Ui_FirstSelectedChannel();
        iVar6 = iVar6 + -1;
        bVar14 = SBORROW4(iVar6,iVar7);
        iVar10 = iVar6 - iVar7;
        if (iVar6 < iVar7) goto LAB_000153b6;
        uVar8 = Ui_FirstSelectedChannel();
        uVar9 = Ui_FirstActiveChannel();
        bVar14 = false;
        if (uVar9 <= uVar8) {
          if ((uVar13 & uVar11) != 0) {
            *(uint *)(iVar4 + 0x50) = uVar13;
            goto LAB_00015414;
          }
          goto LAB_000152de;
        }
        goto LAB_000153c4;
      }
LAB_000152de:
      iVar6 = Ui_PrevActiveChannel(uVar12 & 0xff);
    }
  }
  else {
    bVar2 = *(byte *)(iVar10 + 0x392);
    if (iVar6 == 2) {
      *(byte *)(iVar4 + 0x14) = bVar2;
      *(byte *)(iVar4 + 0x13) = bVar1;
      bVar14 = true;
      if (uVar11 == CONCAT11(bVar2,bVar1)) goto LAB_0001535c;
      uVar15 = Ui_SyncChannelLayout_frag_00015424();
      for (uVar11 = 0; uVar11 < (uint)((int)uVar15 << 3); uVar11 = uVar11 + 1 & 0xff) {
        uVar12 = extraout_r2_00 >> uVar11 & 1;
        uVar5 = (undefined1)uVar12;
        if (uVar12 != 0) {
          uVar5 = 1;
        }
        *(undefined1 *)(iVar4 + uVar11 + 0x1c) = uVar5;
      }
      *(undefined1 *)(iVar4 + 5) = 1;
      if ((uint)((ulonglong)uVar15 >> 0x20) < extraout_r2_00) {
        Ui_SyncChannelLayout_frag_0001541e();
        iVar6 = *(int *)(iVar4 + 0x34);
        *(int *)(iVar4 + 0x38) = iVar6;
        uVar11 = (uint)*(ushort *)(iVar4 + 0x13);
        goto LAB_0001538a;
      }
      Ui_SyncChannelLayout_frag_0001541e();
      iVar10 = *(int *)(iVar4 + 0x34);
      *(int *)(iVar4 + 0x38) = iVar10;
      uVar11 = (uint)*(ushort *)(iVar4 + 0x13);
    }
    else {
      *(undefined1 *)(iVar4 + 0x16) = 3;
      bVar3 = *(byte *)(iVar10 + 0x4d2);
      *(byte *)(iVar4 + 0x15) = bVar3;
      *(byte *)(iVar4 + 0x14) = bVar2;
      *(byte *)(iVar4 + 0x13) = bVar1;
      bVar14 = uVar11 == (uint)bVar1 + (uint)bVar2 * 0x100 + (uint)bVar3 * 0x10000;
LAB_0001535c:
      if (bVar14) {
        return in_r3;
      }
      uVar15 = Ui_SyncChannelLayout_frag_00015424();
      uVar11 = 0;
      do {
        uVar12 = (uint)uVar15 >> (uVar11 & 0xff) & 1;
        uVar5 = (undefined1)uVar12;
        if (uVar12 != 0) {
          uVar5 = 1;
        }
        iVar10 = iVar4 + uVar11;
        uVar11 = uVar11 + 1;
        *(undefined1 *)(iVar10 + 0x1c) = uVar5;
      } while (uVar11 < 0x18);
      *(undefined1 *)(iVar4 + 5) = 1;
      if ((uint)((ulonglong)uVar15 >> 0x20) < (uint)uVar15) {
        Ui_SyncChannelLayout_frag_0001541e();
        uVar15 = Ui_SyncChannelLayout_frag_00015430();
        iVar6 = (int)uVar15;
        uVar11 = (int)((ulonglong)uVar15 >> 0x20) + extraout_r2_01;
        goto LAB_0001538a;
      }
      Ui_SyncChannelLayout_frag_0001541e();
      uVar15 = Ui_SyncChannelLayout_frag_00015430();
      iVar10 = (int)uVar15;
      uVar11 = (int)((ulonglong)uVar15 >> 0x20) + extraout_r2_02;
    }
    uVar12 = *(uint *)(iVar4 + 0x44);
    *(uint *)(iVar4 + 0x34) = uVar11;
    *(uint *)(iVar4 + 0x50) = iVar10 - uVar11;
    if (iVar10 - uVar11 == uVar12) {
      if (*(char *)(iVar4 + 1) == '\0') {
        return in_r3;
      }
      iVar10 = Ui_LastActiveChannel();
      iVar6 = Ui_FirstSelectedChannel();
      if (iVar6 <= iVar10 + -1) {
        uVar11 = Ui_FirstSelectedChannel();
        uVar12 = Ui_FirstActiveChannel();
        if (uVar11 < uVar12) goto LAB_00015404;
LAB_00015410:
        Ui_UpdateScroll();
        goto LAB_00015414;
      }
LAB_000153ee:
      iVar10 = Ui_LastActiveChannel();
      uVar11 = iVar10 - 1;
    }
    else {
      iVar6 = Ui_LastActiveChannel();
      iVar10 = Ui_FirstSelectedChannel();
      bVar14 = SBORROW4(iVar6 + -1,iVar10);
      iVar10 = (iVar6 + -1) - iVar10;
LAB_000153b6:
      if (iVar10 < 0 != bVar14) goto LAB_000153ee;
      uVar13 = Ui_FirstSelectedChannel();
      uVar8 = Ui_FirstActiveChannel();
      bVar14 = uVar8 <= uVar13;
LAB_000153c4:
      if (bVar14) {
        if ((uVar12 & uVar11) != 0) {
          *(uint *)(iVar4 + 0x50) = uVar12;
          goto LAB_00015414;
        }
        Ui_FirstSelectedChannel();
        uVar5 = Ui_frag_00015af6();
        *(undefined1 *)(iVar4 + 0x12) = uVar5;
        goto LAB_00015410;
      }
LAB_00015404:
      uVar11 = Ui_FirstActiveChannel();
    }
    iVar6 = 1 << (uVar11 & 0xff);
  }
  *(int *)(iVar4 + 0x50) = iVar6;
LAB_00015414:
  *(undefined4 *)(iVar4 + 0x3c) = *(undefined4 *)(iVar4 + 0x34);
  *(undefined4 *)(iVar4 + 0x40) = *(undefined4 *)(iVar4 + 0x34);
  return in_r3;
}

// ===== 0001541e Ui_SyncChannelLayout_frag_0001541e

/* compiler fragment; callers: Ui_SyncChannelLayout */

void Ui_SyncChannelLayout_frag_0001541e(void)

{
  Buzzer_PlayMelody(4);
  return;
}

// ===== 00015424 Ui_SyncChannelLayout_frag_00015424

/* compiler fragment; callers: Ui_SyncChannelLayout */

void Ui_SyncChannelLayout_frag_00015424(void)

{
  int unaff_r4;
  undefined1 unaff_r5;
  
  *(undefined1 *)(unaff_r4 + 2) = unaff_r5;
  *(undefined1 *)(unaff_r4 + 3) = unaff_r5;
  *(undefined1 *)(unaff_r4 + 4) = unaff_r5;
  *(undefined1 *)(unaff_r4 + 8) = unaff_r5;
  *(undefined1 *)(unaff_r4 + 0xd) = unaff_r5;
  return;
}

// ===== 00015430 Ui_SyncChannelLayout_frag_00015430

/* compiler fragment; callers: Ui_SyncChannelLayout */

void Ui_SyncChannelLayout_frag_00015430(void)

{
  int unaff_r4;
  
  *(undefined4 *)(unaff_r4 + 0x38) = *(undefined4 *)(unaff_r4 + 0x34);
  return;
}

// ===== 00015442 Ui_PrevActiveChannel

/* gapfill 0.43 from 0x0800ca06 */

undefined1 Ui_PrevActiveChannel(uint param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint extraout_r2;
  uint extraout_r2_00;
  int iVar4;
  int extraout_r3;
  int extraout_r3_00;
  int extraout_r3_01;
  int extraout_r3_02;
  uint uVar5;
  int iVar6;
  uint unaff_r6;
  char cVar7;
  undefined8 uVar8;
  
  uVar3 = *(uint *)(DAT_00015adc + 0x34);
  uVar1 = 0;
  iVar4 = 1;
  do {
    uVar8 = CONCAT44(uVar1,param_1);
    if ((param_1 & iVar4 << (uVar1 & 0xff)) != 0) {
      uVar5 = 7 - uVar1 & 0xff;
      if ((int)uVar1 < 4) {
        iVar6 = 0;
        while( true ) {
          iVar2 = (int)((ulonglong)uVar8 >> 0x20);
          cVar7 = iVar6 - iVar2 < 0;
          if (iVar2 <= iVar6) break;
          nop_000154dc();
          iVar4 = extraout_r3_01;
          if ((cVar7 != '\0') || (uVar8 = nop_000154e8(), iVar4 = extraout_r3_02, cVar7 != '\0')) {
LAB_000154a0:
            return (char)(iVar4 << (unaff_r6 & 0xff));
          }
          iVar6 = iVar6 + 1;
          uVar3 = extraout_r2_00;
        }
        for (uVar5 = iVar2 + (8 - uVar5); uVar5 = uVar5 & 0xff, uVar5 < 8; uVar5 = uVar5 + 1) {
          if ((int)((uVar3 >> uVar5) << 0x1f) < 0) {
LAB_000154be:
            return (char)(iVar4 << (uVar5 & 0xff));
          }
        }
      }
      else {
        iVar6 = 0;
        while( true ) {
          cVar7 = (int)(iVar6 - uVar5) < 0;
          if ((int)uVar5 <= iVar6) break;
          nop_000154e8();
          iVar4 = extraout_r3;
          if ((cVar7 != '\0') || (uVar8 = nop_000154dc(), iVar4 = extraout_r3_00, cVar7 != '\0'))
          goto LAB_000154a0;
          iVar6 = iVar6 + 1;
          uVar3 = extraout_r2;
        }
        uVar5 = (int)((ulonglong)uVar8 >> 0x20) - uVar5;
        while ((uVar5 & 0xff) != 0) {
          uVar5 = uVar5 - 1;
          if ((int)((uVar3 >> (uVar5 & 0xff)) << 0x1f) < 0) goto LAB_000154be;
        }
      }
    }
    param_1 = (uint)uVar8;
    uVar1 = (int)((ulonglong)uVar8 >> 0x20) + 1;
    if (7 < uVar1) {
      return 0;
    }
  } while( true );
}

// ===== 000154dc nop_000154dc

/* compiler fragment; callers: Ui_PrevActiveChannel */

void nop_000154dc(void)

{
  return;
}

// ===== 000154e8 nop_000154e8

/* compiler fragment; callers: Ui_PrevActiveChannel */

void nop_000154e8(void)

{
  return;
}

// ===== 000154f4 Ui_NextActiveChannel

/* gapfill 0.45 from 0x0800caee */

uint Ui_NextActiveChannel(uint param_1)

{
  int iVar1;
  int iVar2;
  int extraout_r2;
  int extraout_r2_00;
  uint uVar3;
  uint extraout_r3;
  uint extraout_r3_00;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int extraout_r12;
  int extraout_r12_00;
  char cVar8;
  undefined8 uVar9;
  
  uVar4 = 0;
  while (-1 < (int)((param_1 >> (uVar4 & 0xff)) << 0x1f)) {
    uVar4 = uVar4 + 1;
    if (7 < uVar4) {
      return 0;
    }
  }
  uVar3 = (uint)*(byte *)(DAT_00015adc + 0x12);
  iVar2 = 1;
  uVar5 = uVar4 & 0xff;
  uVar6 = 7 - uVar4 & 0xff;
  uVar7 = 0;
  iVar1 = DAT_00015adc;
  if ((int)uVar4 < 4) {
    while (cVar8 = uVar7 == uVar5, (int)uVar7 < (int)uVar5) {
      uVar4 = Ui_NextActiveChannel_frag_0001559c();
      if (cVar8 == '\0') {
        return uVar4;
      }
      uVar9 = Ui_NextActiveChannel_frag_000155aa();
      iVar2 = (int)((ulonglong)uVar9 >> 0x20);
      if (cVar8 == '\0') {
        return (uint)uVar9;
      }
      iVar1 = extraout_r2_00;
      uVar3 = extraout_r3_00;
      uVar7 = extraout_r12_00 + 1;
    }
    for (uVar5 = uVar5 + (8 - uVar6); uVar5 = uVar5 & 0xff, uVar5 < 8; uVar5 = uVar5 + 1) {
      if ((uVar3 & iVar2 << uVar5) != 0) {
        return iVar2 << uVar5;
      }
    }
    *(char *)(iVar1 + 0x10) = (char)iVar2;
    uVar4 = Ui_FirstActiveChannel();
  }
  else {
    while (cVar8 = uVar7 == uVar6, (int)uVar7 < (int)uVar6) {
      uVar4 = Ui_NextActiveChannel_frag_000155aa();
      if (cVar8 == '\0') {
        return uVar4;
      }
      uVar9 = Ui_NextActiveChannel_frag_0001559c();
      iVar2 = (int)((ulonglong)uVar9 >> 0x20);
      if (cVar8 == '\0') {
        return (uint)uVar9;
      }
      iVar1 = extraout_r2;
      uVar3 = extraout_r3;
      uVar7 = extraout_r12 + 1;
    }
    uVar5 = uVar5 - uVar6;
    while ((uVar5 & 0xff) != 0) {
      uVar5 = uVar5 - 1;
      uVar4 = iVar2 << (uVar5 & 0xff);
      if ((uVar3 & uVar4) != 0) {
        return uVar4;
      }
    }
    *(char *)(iVar1 + 0x10) = (char)iVar2;
    iVar1 = Ui_LastActiveChannel();
    uVar4 = iVar1 - 1;
  }
  return 1 << (uVar4 & 0xff);
}

// ===== 0001559c Ui_NextActiveChannel_frag_0001559c

/* compiler fragment; callers: Ui_NextActiveChannel */

int Ui_NextActiveChannel_frag_0001559c(undefined4 param_1,int param_2)

{
  int unaff_r4;
  int in_r12;
  
  return param_2 << ((unaff_r4 - in_r12) - 1U & 0xff);
}

// ===== 000155aa Ui_NextActiveChannel_frag_000155aa

/* compiler fragment; callers: Ui_NextActiveChannel */

int Ui_NextActiveChannel_frag_000155aa(undefined4 param_1,int param_2)

{
  int unaff_r4;
  int in_r12;
  
  return param_2 << (in_r12 + unaff_r4 + 1U & 0xff);
}

// ===== 000155b8 Ui_DrawPercentText2

undefined8
Ui_DrawPercentText2(undefined4 param_1,undefined4 param_2,undefined4 param_3,ushort param_4)

{
  GUI_SetFont(*DAT_000160b4);
  Ui_frag_000157ca();
  Ui_frag_000157ea();
  Ui_frag_000157d2(DAT_000155fc,(short)(param_4 & 0xff) * 0x28);
  Ui_frag_000157f0();
  return CONCAT44(param_2,param_1);
}

// ===== 00015600 Ui_DrawBatteryGauge

/* WARNING: Removing unreachable block (ram,0x0001565a) */

void Ui_DrawBatteryGauge(void)

{
  int iVar1;
  char cVar2;
  char in_stack_00000000;
  
  nop_00015684();
  cVar2 = '\x01';
  do {
    Ui_DrawBatteryGauge_frag_0001565e();
    if (cVar2 == '\0') {
      iVar1 = (short)in_stack_00000000 * 0x23 + 0x1d;
    }
    else {
      iVar1 = (short)in_stack_00000000 * 0x23 + 0x21;
    }
    Ui_DrawBatteryGauge_frag_00015678(iVar1);
    cVar2 = '\0';
  } while( true );
}

// ===== 0001565e Ui_DrawBatteryGauge_frag_0001565e

/* compiler fragment; callers: Ui_DrawBatteryGauge */

undefined1 Ui_DrawBatteryGauge_frag_0001565e(void)

{
  short sVar1;
  int unaff_r5;
  undefined1 uStack00000000;
  short sStack0000000c;
  short sStack00000010;
  
  sVar1 = (short)unaff_r5 * 5;
  sStack00000010 = sVar1 + 8;
  sStack0000000c = sVar1 + 5;
  return (&uStack00000000)[unaff_r5];
}

// ===== 00015678 Ui_DrawBatteryGauge_frag_00015678

/* compiler fragment; callers: Ui_DrawBatteryGauge */

void Ui_DrawBatteryGauge_frag_00015678(undefined2 param_1)

{
  undefined1 uStack0000000c;
  undefined2 uStack0000000e;
  
  uStack0000000e = param_1;
  GUI_DrawWithColor(&uStack0000000c);
  return;
}

// ===== 00015684 nop_00015684

/* compiler fragment; callers: Ui_DrawBatteryGauge */

void nop_00015684(void)

{
  return;
}

// ===== 00015706 Ui_DrawPercentText

/* gapfill 0.59 from 0x0800cbe2 */

undefined8
Ui_DrawPercentText(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_10 = param_3;
  uStack_c = param_4;
  Ui_frag_00016a14();
  Ui_frag_000157ca();
  Ui_frag_000157ea();
  Ui_frag_000157e4(DAT_00016130);
  iVar1 = Ui_FirstSelectedChannel();
  GUI_DispStringInRect(*(undefined4 *)(DAT_00016338 + iVar1 * 4),&uStack_10,0xe);
  return CONCAT44(uStack_c,uStack_10);
}

// ===== 00015732 Ui_DrawChannelRow

/* fuzzy 0.84 from 0x0800cd88 */

undefined8
Ui_DrawChannelRow(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  int iVar2;
  short sVar3;
  undefined2 local_1c;
  short sStack_1a;
  undefined4 local_18;
  
  local_1c = 2;
  sVar3 = (short)param_2 * 0x23;
  sStack_1a = sVar3 + 0x17;
  local_18 = CONCAT22(sVar3 + 0x34,0x1f);
  iVar2 = (int)(char)param_2;
  GUI_DrawWithColor(&local_1c,param_1,param_3,param_4,param_2);
  sVar1 = sStack_1a + 10;
  local_18 = CONCAT22(sStack_1a + 0xc,(undefined2)local_18);
  sStack_1a = sVar1;
  Ui_DrawBatteryGauge(param_1,CONCAT22(sVar1,local_1c),local_18,param_3);
  Ui_frag_000157e0();
  Ui_frag_000157ca();
  Ui_frag_000157ea();
  local_1c = 2;
  sStack_1a = local_18._2_2_ + 5;
  local_18 = CONCAT22(sVar3 + 0x33,0x1f);
  Ui_frag_000157d2(DAT_0001612c,(short)param_3 * 0x28);
  Ui_frag_000157f0();
  return CONCAT26(sStack_1a,CONCAT24(local_1c,iVar2));
}

// ===== 000157ca Ui_frag_000157ca

/* compiler fragment; callers:
   Ui_DrawChannelRow,Ui_DrawPercentText,Ui_DrawPercentText2,Ui_DrawRowNoBattery,Ui_DrawSummaryBars
    */

void Ui_frag_000157ca(void)

{
  GUI_SetColor(0xffffff);
  return;
}

// ===== 000157d2 Ui_frag_000157d2

/* compiler fragment; callers: Ui_DrawChannelRow,Ui_DrawPercentText2 */

void Ui_frag_000157d2(void)

{
  sprintf();
  return;
}

// ===== 000157e0 Ui_frag_000157e0

/* compiler fragment; callers: Ui_DrawChannelRow,Ui_DrawSummaryBars */

void Ui_frag_000157e0(void)

{
  GUI_SetFont(*DAT_000160b4);
  return;
}

// ===== 000157e4 Ui_frag_000157e4

/* compiler fragment; callers: Ui_DrawChannelListCompact,Ui_DrawPercentText */

void Ui_frag_000157e4(undefined4 *param_1)

{
  GUI_SetFont(*param_1);
  return;
}

// ===== 000157ea Ui_frag_000157ea

/* compiler fragment; callers:
   Ui_DrawChannelRow,Ui_DrawPercentText,Ui_DrawPercentText2,Ui_DrawRowNoBattery */

void Ui_frag_000157ea(void)

{
  GUI_SetBkColor();
  return;
}

// ===== 000157f0 Ui_frag_000157f0

/* compiler fragment; callers: Ui_DrawChannelRow,Ui_DrawPercentText2 */

void Ui_frag_000157f0(void)

{
  Text_DrawInRect();
  return;
}

// ===== 000157fa Ui_DrawRowNoBattery

/* gapfill 0.42 from 0x0800ce3a */

undefined8
Ui_DrawRowNoBattery(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined2 uStack_e;
  
  uStack_e = (undefined2)((uint)param_3 >> 0x10);
  Ui_frag_00016a14();
  Ui_frag_000157ca();
  uVar1 = Ui_frag_000157ea();
  Ui_frag_00016a76(uVar1,DAT_00016344,0xe);
  return CONCAT44(param_4,CONCAT22(uStack_e,(short)param_3 + 1));
}

// ===== 0001586c Ui_CountFinishedChannels

/* fuzzy 0.89 from 0x0800cee0 */

undefined4 Ui_CountFinishedChannels(void)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if (*(char *)(DAT_00015adc + 1) == '\0') {
    return 0;
  }
  uVar3 = 0;
  do {
    if ((uint)*(byte *)(DAT_00015adc + 0x16) << 3 <= uVar3) {
      return uVar2;
    }
    if ((int)((*(uint *)(DAT_00015adc + 0x34) >> uVar3) << 0x1f) < 0) {
      cVar1 = *(char *)(DAT_0001612c + (short)uVar3 * 0x28 + 0x231);
      if (cVar1 == '\x04' || cVar1 == '\x10') {
        uVar2 = 1;
      }
      else if (cVar1 == '\x03' || cVar1 == '\x0f') {
        return 0;
      }
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while( true );
}

// ===== 000158b6 Ui_SelectChannel

/* gapfill 0.42 from 0x0800cf34 */

void Ui_SelectChannel(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int extraout_r2;
  int iVar5;
  int extraout_r2_00;
  int extraout_r3;
  undefined *puVar6;
  int extraout_r3_00;
  int unaff_r4;
  int unaff_r6;
  uint uVar7;
  int unaff_r7;
  char cVar8;
  ulonglong uVar9;
  undefined4 auStack_78 [24];
  
  Ui_frag_00015aca();
  GUI_SetFont();
  uVar9 = Ui_frag_00015a86();
  iVar5 = extraout_r2;
  do {
    uVar7 = (uint)(uVar9 >> 0x20);
    if ((uint)*(byte *)(unaff_r4 + 0x16) << 3 <= uVar7) {
      uVar2 = Ui_frag_00015a9c();
      uVar1 = Ui_frag_00015aba(uVar2,0);
      *(undefined1 *)(unaff_r4 + 0x17) = uVar1;
      Ui_DrawPercentText(auStack_78[unaff_r6],0);
      uVar1 = Ui_frag_00015af6(*(undefined1 *)(unaff_r4 + 0x17));
      *(undefined1 *)(unaff_r4 + 0x12) = uVar1;
      uVar7 = 1;
      do {
        uVar4 = unaff_r7 << (uVar7 & 0xff);
        cVar8 = (*(byte *)(unaff_r4 + 0x12) & uVar4) == 0;
        if ((bool)cVar8) {
          Ui_DrawRowBars();
        }
        else {
          nop_00015ae0((uint)*(byte *)(unaff_r4 + 0x12),uVar4,*(undefined1 *)(unaff_r4 + 0x17));
          if (cVar8 == '\0') {
            cVar8 = extraout_r3_00 == 6;
          }
          if ((cVar8 == '\0') &&
             ((extraout_r3_00 != 0xc && extraout_r3_00 != 0xe) && extraout_r3_00 != 0x10)) {
            if ((extraout_r3_00 == 3 || extraout_r3_00 == 5) ||
               ((extraout_r3_00 == 0xb || extraout_r3_00 == 0xd) || extraout_r3_00 == 0xf)) {
              Ui_frag_00015a6a();
            }
          }
          else {
            Ui_frag_00015a62();
          }
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < 8);
      return;
    }
    if ((int)(((uint)uVar9 >> (uVar7 & 0xff)) << 0x1f) < 0) {
      if (iVar5 == 3) {
        puVar6 = DAT_0001634c;
      }
      else if (iVar5 == 2) {
        puVar6 = DAT_00016350;
      }
      else {
        cVar8 = iVar5 == 1;
        if ((bool)cVar8) {
          puVar6 = DAT_00016354;
        }
        else {
          uVar9 = nop_00015a78();
          if (cVar8 == '\0') {
            cVar8 = extraout_r3 == 0x10;
          }
          iVar5 = extraout_r2_00;
          if (cVar8 == '\0') {
            if (extraout_r2_00 != 0 && extraout_r2_00 != 4) {
              return;
            }
            puVar6 = DAT_00016358;
          }
          else {
            puVar6 = &DAT_0000cc00;
          }
        }
      }
    }
    else {
      puVar6 = DAT_00016348;
    }
    iVar3 = (int)(uVar9 >> 0x20);
    auStack_78[iVar3] = puVar6;
    uVar9 = CONCAT44(iVar3 + 1,(int)uVar9) & 0xffffffffff;
  } while( true );
}

// ===== 0001598a Ui_SelectChannel2

/* gapfill 0.43 from 0x0800d0b8 */

void Ui_SelectChannel2(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int extraout_r2;
  int iVar5;
  int extraout_r2_00;
  int extraout_r3;
  undefined *puVar6;
  int extraout_r3_00;
  int unaff_r4;
  int unaff_r6;
  uint uVar7;
  int unaff_r7;
  char cVar8;
  ulonglong uVar9;
  undefined4 auStack_78 [24];
  
  Ui_frag_00015aca();
  GUI_SetFont();
  uVar9 = Ui_frag_00015a86();
  iVar5 = extraout_r2;
  do {
    uVar7 = (uint)(uVar9 >> 0x20);
    if ((uint)*(byte *)(unaff_r4 + 0x16) << 3 <= uVar7) {
      uVar2 = Ui_frag_00015a9c();
      uVar1 = Ui_frag_00015aba(uVar2,7);
      *(undefined1 *)(unaff_r4 + 0x18) = uVar1;
      Ui_DrawPercentText(auStack_78[unaff_r6],7);
      uVar1 = Ui_frag_00015af6(*(undefined1 *)(unaff_r4 + 0x18));
      *(undefined1 *)(unaff_r4 + 0x12) = uVar1;
      uVar7 = 0;
      do {
        uVar4 = unaff_r7 << (uVar7 & 0xff);
        cVar8 = (*(byte *)(unaff_r4 + 0x12) & uVar4) == 0;
        if ((bool)cVar8) {
          Ui_DrawRowBars();
        }
        else {
          nop_00015ae0((uint)*(byte *)(unaff_r4 + 0x12),uVar4,*(undefined1 *)(unaff_r4 + 0x18));
          if (cVar8 == '\0') {
            cVar8 = extraout_r3_00 == 6;
          }
          if ((cVar8 == '\0') &&
             ((extraout_r3_00 != 0xc && extraout_r3_00 != 0xe) && extraout_r3_00 != 0x10)) {
            if ((extraout_r3_00 == 3 || extraout_r3_00 == 5) ||
               ((extraout_r3_00 == 0xb || extraout_r3_00 == 0xd) || extraout_r3_00 == 0xf)) {
              Ui_frag_00015a6a();
            }
          }
          else {
            Ui_frag_00015a62();
          }
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < 7);
      return;
    }
    if ((int)(((uint)uVar9 >> (uVar7 & 0xff)) << 0x1f) < 0) {
      if (iVar5 == 3) {
        puVar6 = DAT_0001634c;
      }
      else if (iVar5 == 2) {
        puVar6 = DAT_00016350;
      }
      else {
        cVar8 = iVar5 == 1;
        if ((bool)cVar8) {
          puVar6 = DAT_00016354;
        }
        else {
          uVar9 = nop_00015a78();
          if (cVar8 == '\0') {
            cVar8 = extraout_r3 == 0x10;
          }
          iVar5 = extraout_r2_00;
          if (cVar8 == '\0') {
            if (extraout_r2_00 != 0 && extraout_r2_00 != 4) {
              return;
            }
            puVar6 = DAT_00016358;
          }
          else {
            puVar6 = &DAT_0000cc00;
          }
        }
      }
    }
    else {
      puVar6 = DAT_00016348;
    }
    iVar3 = (int)(uVar9 >> 0x20);
    auStack_78[iVar3] = puVar6;
    uVar9 = CONCAT44(iVar3 + 1,(int)uVar9) & 0xffffffffff;
  } while( true );
}

// ===== 00015a62 Ui_frag_00015a62

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

void Ui_frag_00015a62(int param_1)

{
  undefined1 unaff_r6;
  undefined1 uStack00000000;
  
  Ui_DrawRowNoBattery(*(undefined4 *)(&uStack00000000 + param_1 * 4),unaff_r6);
  return;
}

// ===== 00015a6a Ui_frag_00015a6a

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

void Ui_frag_00015a6a(int param_1,char param_2,char param_3,undefined4 param_4,undefined1 param_5)

{
  char unaff_r6;
  undefined1 uStack00000000;
  
  Ui_DrawChannelRow(*(undefined4 *)(&param_5 + param_1 * 4),unaff_r6,(param_3 + unaff_r6) - param_2)
  ;
  return;
}

// ===== 00015a78 nop_00015a78

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

void nop_00015a78(void)

{
  return;
}

// ===== 00015a86 Ui_frag_00015a86

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

undefined4 Ui_frag_00015a86(void)

{
  int unaff_r4;
  
  return *(undefined4 *)(unaff_r4 + 0x34);
}

// ===== 00015a9c Ui_frag_00015a9c

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

void Ui_frag_00015a9c(void)

{
  int iVar1;
  undefined4 uVar2;
  int unaff_r4;
  uint unaff_r6;
  
  iVar1 = 1 << (unaff_r6 & 0xff);
  *(int *)(unaff_r4 + 0x50) = iVar1;
  *(int *)(unaff_r4 + 0x48) = iVar1;
  uVar2 = *(undefined4 *)(unaff_r4 + 0x44);
  *(int *)(unaff_r4 + 0x44) = iVar1;
  *(undefined4 *)(unaff_r4 + 0x4c) = uVar2;
  *(undefined1 *)(unaff_r4 + 0xc) = *(undefined1 *)(unaff_r4 + 0xb);
  return;
}

// ===== 00015ab2 Ui_DrawRowBars

undefined8 Ui_DrawRowBars(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 in_r3;
  int iVar4;
  int unaff_r4;
  char unaff_r6;
  short sVar5;
  undefined2 uVar6;
  
  uVar2 = *(undefined4 *)(*(int *)(unaff_r4 + 0x7c) + 8);
  iVar4 = 0;
  iVar3 = (short)unaff_r6 * 0x23 + 0x17;
  sVar1 = (short)iVar3;
  Ui_frag_00016a38(uVar2,uVar2,iVar3,in_r3,2,0x1f);
  do {
    sVar5 = (short)(iVar4 * 5) + 5;
    iVar3 = iVar4 * 5 + 8;
    uVar6 = (undefined2)iVar3;
    Ui_frag_00016a38(iVar3,0xffffff);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 5);
  return CONCAT26(sVar1 + 0xc,CONCAT24(uVar6,CONCAT22(sVar1 + 10,sVar5)));
}

// ===== 00015aba Ui_frag_00015aba

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

void Ui_frag_00015aba(undefined4 param_1,undefined1 param_2)

{
  int unaff_r4;
  undefined1 unaff_r7;
  
  *(undefined1 *)(unaff_r4 + 0xb) = param_2;
  *(undefined1 *)(unaff_r4 + 6) = unaff_r7;
  *(undefined1 *)(unaff_r4 + 5) = unaff_r7;
  *(undefined1 *)(unaff_r4 + 0xf) = unaff_r7;
  *(undefined4 *)(unaff_r4 + 0x40) = param_1;
  *(undefined4 *)(unaff_r4 + 0x3c) = param_1;
  Ui_FirstSelectedChannel();
  return;
}

// ===== 00015aca Ui_frag_00015aca

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

undefined4 Ui_frag_00015aca(void)

{
  return *DAT_000160b4;
}

// ===== 00015ae0 nop_00015ae0

/* compiler fragment; callers: Ui_SelectChannel,Ui_SelectChannel2 */

void nop_00015ae0(void)

{
  return;
}

// ===== 00015af6 Ui_frag_00015af6

/* compiler fragment; callers:
   Ui_DrawChannelList,Ui_DrawChannelListCompact,Ui_SelectChannel,Ui_SelectChannel2,Ui_SyncChannelLayout
    */

uint Ui_frag_00015af6(int param_1)

{
  int unaff_r4;
  
  return *(uint *)(DAT_00015adc + 0x34) >>
         (((param_1 + 7) - (int)*(char *)(unaff_r4 + 0xb) & 0xffU) - 7 & 0xff) & 0xff;
}

// ===== 00015b04 Ui_DrawChannelList

/* callgraph 0.65 from 0x0800d232 */

void Ui_DrawChannelList(void)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  undefined1 uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte *pbVar9;
  undefined *puVar10;
  uint uVar11;
  int iVar12;
  byte *unaff_r6;
  int iVar13;
  byte *pbVar14;
  int iVar15;
  byte *pbVar16;
  int iVar17;
  bool bVar18;
  bool bVar19;
  undefined8 uVar20;
  undefined4 auStack_27c [127];
  undefined4 auStack_80 [25];
  
  iVar4 = DAT_00016724;
  iVar12 = DAT_0001612c;
  GUI_SetFont(*DAT_000160b4);
  uVar5 = Ui_FirstSelectedChannel();
  *(undefined1 *)(iVar4 + 0x19) = uVar5;
  Ui_DrawScrollArrows();
  uVar20 = Ui_frag_00015f2a();
  iVar8 = (int)((ulonglong)uVar20 >> 0x20);
  for (uVar6 = (uint)uVar20; uVar6 < (uint)*(byte *)(iVar4 + 0x16) << 3; uVar6 = uVar6 + 1 & 0xff) {
    if ((int)((*(uint *)(iVar4 + 0x34) >> (uVar6 & 0xff)) << 0x1f) < 0) {
      if (iVar8 == 3) {
        puVar10 = DAT_0001634c;
      }
      else if (iVar8 == 2) {
        puVar10 = DAT_00016350;
      }
      else if (iVar8 == 1) {
        puVar10 = DAT_00016354;
      }
      else {
        cVar1 = *(char *)((short)uVar6 * 0x28 + iVar12 + 0x231);
        if (cVar1 == '\x04' || cVar1 == '\x10') {
          puVar10 = &DAT_0000cc00;
        }
        else {
          if (iVar8 != 0 && iVar8 != 4) {
            return;
          }
          puVar10 = DAT_00016358;
        }
      }
    }
    else {
      puVar10 = DAT_00016348;
    }
    auStack_80[uVar6] = puVar10;
  }
  pbVar16 = (byte *)0x15b93;
  uVar5 = Ui_frag_00015af6(*(undefined1 *)(iVar4 + 0x19));
  *(undefined1 *)(iVar4 + 0x12) = uVar5;
  if (*(char *)(iVar4 + 1) == '\0') {
    if (((*(int *)(iVar4 + 0x4c) == 0) || (*(char *)(iVar4 + 2) != '\0')) ||
       ((*(char *)(iVar12 + 0x610) == '\0' && (*(char *)(iVar12 + 0x250) != '\0')))) {
      *(undefined1 *)(iVar12 + 0x610) = *(undefined1 *)(iVar12 + 0x250);
      iVar12 = 0;
      do {
        Ui_frag_00015f4a();
        iVar8 = iVar4 + iVar12;
        iVar12 = iVar12 + 1;
        *(undefined1 *)(iVar8 + 0x1c) = 0;
      } while (iVar12 < 8);
    }
  }
  else {
    uVar6 = 0;
    do {
      if (((uint)*(byte *)(iVar4 + 0x12) & 1 << (uVar6 & 0xff)) == 0) {
        if (*(char *)(iVar4 + 0xd) != '\0') {
          pbVar16 = (byte *)0x15d51;
          Ui_frag_00015f40();
        }
      }
      else {
        uVar7 = (uint)*(byte *)(iVar4 + 0x19);
        cVar1 = *(char *)(iVar4 + 0xb);
        uVar11 = (uint)cVar1;
        iVar8 = (short)(ushort)*(byte *)(iVar4 + 0x19) * 0x28 + iVar12;
        if (uVar6 == uVar11) {
          cVar1 = *(char *)(iVar4 + uVar7 + 0x1c);
          if (cVar1 == '\0') {
            unaff_r6 = (byte *)(uint)*(byte *)(iVar8 + 0x231);
            pbVar16 = (byte *)(uint)*(byte *)(iVar8 + 0x5f1);
          }
          if (cVar1 != '\0' || unaff_r6 != pbVar16) {
            unaff_r6 = (byte *)(uint)*(byte *)(iVar8 + 0x231);
            if (unaff_r6 != (byte *)(uint)*(byte *)(iVar8 + 0x5f1)) {
              *(byte *)(iVar8 + 0x5f1) = *(byte *)(iVar8 + 0x231);
            }
            if (cVar1 != '\0') {
              *(undefined1 *)(iVar4 + uVar7 + 0x1c) = 0;
            }
            pbVar16 = (byte *)0x15c1d;
            Ui_DrawChannelList_frag_00015f38(uVar7,uVar6 & 0xff);
          }
        }
        else {
          iVar15 = (uVar7 + uVar6) - uVar11;
          iVar17 = iVar12 + iVar15 * 0x28;
          pbVar9 = (byte *)(iVar17 + 0x5f1);
          pbVar16 = (byte *)(iVar17 + 0x231);
          unaff_r6 = (byte *)(uint)*(byte *)(iVar17 + 0x5f6);
          pbVar14 = (byte *)(uint)*(byte *)(iVar17 + 0x236);
          bVar18 = pbVar14 == unaff_r6;
          iVar13 = iVar4 + iVar15;
          if (bVar18) {
            pbVar14 = (byte *)(uint)*pbVar16;
            unaff_r6 = (byte *)(uint)*pbVar9;
          }
          bVar19 = bVar18 && pbVar14 == unaff_r6;
          if (bVar18 && pbVar14 == unaff_r6) {
            unaff_r6 = (byte *)(uint)*(byte *)(iVar13 + 0x1c);
            bVar19 = unaff_r6 == (byte *)0x0;
          }
          if (!bVar19) {
            if (*(char *)(iVar17 + 0x236) != *(char *)(iVar17 + 0x5f6)) {
              *(char *)(iVar17 + 0x5f6) = *(char *)(iVar17 + 0x236);
            }
            bVar2 = *pbVar16;
            unaff_r6 = (byte *)(uint)bVar2;
            if (unaff_r6 != (byte *)(uint)*pbVar9) {
              if (((byte *)(uint)*pbVar9 != (byte *)0x0) &&
                 (((unaff_r6 == &Reset || unaff_r6 == (byte *)0x6) || unaff_r6 == (byte *)0xe ||
                  (unaff_r6 == &HardFault || unaff_r6 == &MemManage)))) {
                *pbVar9 = bVar2;
                cVar3 = *(char *)(iVar8 + 0x231);
                if ((cVar3 == '\x04' || cVar3 == '\x06') ||
                   ((cVar3 == '\f' || cVar3 == '\x0e') || cVar3 == '\x10')) {
                  Ui_DrawRowNoBattery(auStack_80[uVar7],cVar1);
                }
                else {
                  Ui_DrawChannelRow(auStack_80[uVar7],cVar1,*(undefined1 *)(iVar4 + 0x19));
                }
                iVar12 = 1 << ((*(byte *)(iVar4 + 0x19) + uVar6) - (int)*(char *)(iVar4 + 0xb) &
                              0xff);
                *(int *)(iVar4 + 0x50) = iVar12;
                *(int *)(iVar4 + 0x48) = iVar12;
                *(undefined4 *)(iVar4 + 0x4c) = *(undefined4 *)(iVar4 + 0x44);
                *(int *)(iVar4 + 0x44) = iVar12;
                Ui_DrawPercentText(auStack_80
                                   [(uVar6 + *(byte *)(iVar4 + 0x19)) - (int)*(char *)(iVar4 + 0xb)]
                                   ,uVar6 & 0xff);
                *(undefined1 *)(iVar4 + 6) = 1;
                *(undefined1 *)(iVar4 + 5) = 1;
                *(undefined1 *)(iVar4 + 0xf) = 1;
                *(char *)(iVar4 + 0xb) = (char)uVar6;
                *(undefined4 *)(iVar4 + 0x40) = *(undefined4 *)(iVar4 + 0x34);
                *(undefined4 *)(iVar4 + 0x3c) = *(undefined4 *)(iVar4 + 0x34);
                return;
              }
              *pbVar9 = bVar2;
            }
            if (*(char *)(iVar13 + 0x1c) != '\0') {
              *(undefined1 *)(iVar13 + 0x1c) = 0;
            }
            bVar2 = *pbVar16;
            if ((bVar2 == 4 || bVar2 == 6) || ((bVar2 == 0xc || bVar2 == 0xe) || bVar2 == 0x10)) {
              pbVar16 = (byte *)0x15d21;
              Ui_DrawRowNoBattery(auStack_80[iVar15],uVar6 & 0xff);
            }
            else if ((bVar2 == 3 || bVar2 == 5) || ((bVar2 == 0xb || bVar2 == 0xd) || bVar2 == 0xf))
            {
              pbVar16 = (byte *)0x15d47;
              Ui_DrawChannelRow(auStack_80[iVar15],uVar6 & 0xff,
                                (*(byte *)(iVar4 + 0x19) + uVar6) - uVar11 & 0xff);
            }
          }
        }
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < 8);
    *(undefined1 *)(iVar4 + 0xd) = 0;
  }
  return;
}

// ===== 00015d62 Ui_DrawChannelListCompact

/* callgraph 0.69 from 0x0800d540 */

void Ui_DrawChannelListCompact(void)

{
  int iVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined *puVar7;
  uint uVar8;
  undefined8 uVar9;
  undefined4 auStack_274 [127];
  undefined4 auStack_78 [25];
  
  pcVar2 = DAT_00016724;
  iVar1 = DAT_0001612c;
  if (DAT_00016724[1] == '\0') {
    if (*DAT_00016724 != '\0') {
      uVar8 = 0;
      do {
        Ui_frag_00015f4a();
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
    }
  }
  else {
    Ui_frag_000157e4(DAT_000160b4);
    cVar3 = Ui_FirstSelectedChannel();
    pcVar2[0x1a] = cVar3;
    cVar3 = Ui_FirstCursorChannel();
    pcVar2[0x1b] = cVar3;
    Ui_DrawScrollArrows();
    uVar9 = Ui_frag_00015f2a();
    iVar4 = (int)((ulonglong)uVar9 >> 0x20);
    for (uVar8 = (uint)uVar9; uVar8 < (uint)(byte)pcVar2[0x16] << 3; uVar8 = uVar8 + 1 & 0xff) {
      if ((int)((*(uint *)(pcVar2 + 0x34) >> (uVar8 & 0xff)) << 0x1f) < 0) {
        if (iVar4 == 3) {
          puVar7 = DAT_0001634c;
        }
        else if (iVar4 == 2) {
          puVar7 = DAT_00016350;
        }
        else if (iVar4 == 1) {
          puVar7 = DAT_00016354;
        }
        else {
          cVar3 = *(char *)((short)uVar8 * 0x28 + iVar1 + 0x231);
          if (cVar3 == '\x04' || cVar3 == '\x10') {
            puVar7 = &DAT_0000cc00;
          }
          else {
            if (iVar4 != 0 && iVar4 != 4) {
              return;
            }
            puVar7 = DAT_00016358;
          }
        }
      }
      else {
        puVar7 = DAT_00016348;
      }
      auStack_78[uVar8] = puVar7;
    }
    cVar3 = Ui_frag_00015af6(pcVar2[0x1a]);
    pcVar2[0x12] = cVar3;
    uVar8 = 0;
    do {
      if (((uint)(byte)pcVar2[0x12] & 1 << (uVar8 & 0xff)) == 0) {
        Ui_frag_00015f40();
      }
      else {
        iVar4 = Board_IsSingle();
        if ((iVar4 == 0) || (iVar4 = SlaveUpdate_GetSlaveCount(), 1 < iVar4)) {
          if (((int)pcVar2[0xb] - 1U < 6) && (*pcVar2 == '\0')) {
            Ui_DrawChannelListCompact_frag_00015f34();
            cVar3 = '\x01';
            pcVar2[(byte)pcVar2[0x1a] + 0x1c] = '\0';
            Ui_DrawChannelListCompact_frag_00015f1c();
            goto joined_r0x00015e5c;
          }
        }
        else if (((byte)pcVar2[0xb] < 8) && (cVar3 = *pcVar2 == '\0', (bool)cVar3)) {
          Ui_DrawChannelListCompact_frag_00015f34();
          Ui_DrawChannelListCompact_frag_00015f1c();
joined_r0x00015e5c:
          if (cVar3 == '\0') {
            cVar3 = *(char *)((short)(ushort)(byte)pcVar2[0x1b] * 0x28 + iVar1 + 0x231);
            if ((cVar3 != '\x06' && cVar3 != '\f') && (cVar3 != '\x0e' && cVar3 != '\x10')) {
              Ui_DrawChannelRow(auStack_78[(byte)pcVar2[0x1b]],pcVar2[0xc]);
              goto LAB_00015e94;
            }
          }
          Ui_DrawRowNoBattery(auStack_78[(byte)pcVar2[0x1b]],pcVar2[0xc]);
LAB_00015e94:
          pcVar2[(byte)pcVar2[0x1b] + 0x1c] = '\0';
          return;
        }
        uVar5 = (uint)pcVar2[0xb];
        uVar6 = (uint)(byte)pcVar2[0x1a];
        if (uVar8 == uVar5) {
          Ui_DrawPercentText(auStack_78[uVar6],uVar8 & 0xff);
          pcVar2[(byte)pcVar2[0x1a] + 0x1c] = '\0';
        }
        else {
          iVar4 = (uVar6 + uVar8) - uVar5;
          cVar3 = *(char *)(iVar4 * 0x28 + iVar1 + 0x231);
          if ((cVar3 == '\x04' || cVar3 == '\x06') ||
             ((cVar3 == '\f' || cVar3 == '\x0e') || cVar3 == '\x10')) {
            Ui_DrawRowNoBattery(auStack_78[iVar4],uVar8 & 0xff);
          }
          else {
            Ui_DrawChannelRow(auStack_78[iVar4],uVar8 & 0xff,(uVar6 + uVar8) - uVar5 & 0xff);
          }
          pcVar2[((uVar8 + (byte)pcVar2[0x1a]) - (int)pcVar2[0xb]) + 0x1c] = '\0';
        }
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
  }
  return;
}

// ===== 00015f1c Ui_DrawChannelListCompact_frag_00015f1c

/* compiler fragment; callers: Ui_DrawChannelListCompact */

undefined1 Ui_DrawChannelListCompact_frag_00015f1c(void)

{
  int unaff_r4;
  int unaff_r5;
  int unaff_r6;
  
  return *(undefined1 *)(unaff_r5 * (uint)*(byte *)(unaff_r4 + 0x1b) + unaff_r6 + 0x231);
}

// ===== 00015f2a Ui_frag_00015f2a

/* compiler fragment; callers: Ui_DrawChannelList,Ui_DrawChannelListCompact,Ui_DrawSummaryBars */

longlong Ui_frag_00015f2a(void)

{
  return (ulonglong)*(byte *)(DAT_00016bdc + 0x15) << 0x20;
}

// ===== 00015f34 Ui_DrawChannelListCompact_frag_00015f34

/* compiler fragment; callers: Ui_DrawChannelListCompact */

void Ui_DrawChannelListCompact_frag_00015f34(undefined1 param_1)

{
  int unaff_r4;
  undefined1 uStack00000000;
  
  Ui_DrawPercentText(*(undefined4 *)(&uStack00000000 + (uint)*(byte *)(unaff_r4 + 0x1a) * 4),param_1
                    );
  return;
}

// ===== 00015f38 Ui_DrawChannelList_frag_00015f38

/* compiler fragment; callers: Ui_DrawChannelList */

void Ui_DrawChannelList_frag_00015f38(int param_1)

{
  undefined1 uStack00000000;
  
  Ui_DrawPercentText(*(undefined4 *)(&uStack00000000 + param_1 * 4));
  return;
}

// ===== 00015f40 Ui_frag_00015f40

/* compiler fragment; callers: Ui_DrawChannelList,Ui_DrawChannelListCompact */

undefined8 Ui_frag_00015f40(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 in_r3;
  int iVar4;
  int unaff_r4;
  char unaff_r7;
  short sVar5;
  undefined2 uVar6;
  
  uVar2 = *(undefined4 *)(*(int *)(unaff_r4 + 0x7c) + 8);
  iVar4 = 0;
  iVar3 = (short)unaff_r7 * 0x23 + 0x17;
  sVar1 = (short)iVar3;
  Ui_frag_00016a38(uVar2,uVar2,iVar3,in_r3,2,0x1f);
  do {
    sVar5 = (short)(iVar4 * 5) + 5;
    iVar3 = iVar4 * 5 + 8;
    uVar6 = (undefined2)iVar3;
    Ui_frag_00016a38(iVar3,0xffffff);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 5);
  return CONCAT26(sVar1 + 0xc,CONCAT24(uVar6,CONCAT22(sVar1 + 10,sVar5)));
}

// ===== 00015f4a Ui_frag_00015f4a

/* compiler fragment; callers: Ui_DrawChannelList,Ui_DrawChannelListCompact */

undefined8 Ui_frag_00015f4a(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 in_r3;
  int iVar4;
  int unaff_r4;
  char unaff_r5;
  short sVar5;
  undefined2 uVar6;
  
  uVar2 = *(undefined4 *)(*(int *)(unaff_r4 + 0x7c) + 8);
  iVar4 = 0;
  iVar3 = (short)unaff_r5 * 0x23 + 0x17;
  sVar1 = (short)iVar3;
  Ui_frag_00016a38(uVar2,uVar2,iVar3,in_r3,2,0x1f);
  do {
    sVar5 = (short)(iVar4 * 5) + 5;
    iVar3 = iVar4 * 5 + 8;
    uVar6 = (undefined2)iVar3;
    Ui_frag_00016a38(iVar3,0xffffff);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 5);
  return CONCAT26(sVar1 + 0xc,CONCAT24(uVar6,CONCAT22(sVar1 + 10,sVar5)));
}

// ===== 00015f54 Ui_DrawCursor

/* gapfill 0.53 from 0x0800d7c8 */

undefined8 Ui_DrawCursor(void)

{
  char cVar1;
  int iVar2;
  bool bVar3;
  undefined2 uStack_18;
  undefined2 local_16;
  undefined2 uStack_14;
  undefined2 local_12;
  
  Ui_frag_0001607e();
  iVar2 = DAT_00016724;
  if (*(char *)(DAT_00016724 + 1) == '\0') {
    cVar1 = *(char *)(DAT_00016724 + 0xb);
    Ui_frag_00016a38(*(int *)(DAT_00016724 + 0x7c),
                     *(undefined4 *)(*(int *)(DAT_00016724 + 0x7c) + 4));
    Ui_DrawCursor_frag_00015fd8();
    Ui_DrawCursor_frag_00015fd0();
    Ui_frag_0001604e();
    return CONCAT26(cVar1 * 0x23 + 0x34,CONCAT24(uStack_14,CONCAT22(0x17,uStack_18)));
  }
  bVar3 = *(char *)(DAT_00016724 + 5) != '\0';
  cVar1 = '\0';
  if (bVar3) {
    cVar1 = *(char *)(DAT_00016724 + 6);
  }
  if (bVar3 && cVar1 != '\0') {
    nop_00016062();
    Ui_frag_00016a38(*(int *)(iVar2 + 0x7c),*(undefined4 *)(*(int *)(iVar2 + 0x7c) + 4));
    Ui_DrawCursor_frag_00015fd8();
    Ui_DrawCursor_frag_00015fd0();
    Ui_frag_0001604e();
    nop_00016072();
    nop_0001608e();
    Ui_frag_0001609a((short)*(char *)(iVar2 + 0xb) * 0x23);
    *(undefined1 *)(iVar2 + 5) = 0;
    *(undefined1 *)(iVar2 + 6) = 0;
  }
  return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,uStack_18)));
}

// ===== 00015fd0 Ui_DrawCursor_frag_00015fd0

/* compiler fragment; callers: Ui_DrawCursor */

void Ui_DrawCursor_frag_00015fd0(void)

{
  int unaff_r5;
  
  GUI_SetBkColor(*(undefined4 *)(*(int *)(unaff_r5 + 0x7c) + 4));
  return;
}

// ===== 00015fd2 Ui_DrawCursorCompact_frag_00015fd2

/* compiler fragment; callers: Ui_DrawCursorCompact */

void Ui_DrawCursorCompact_frag_00015fd2(int param_1)

{
  GUI_SetBkColor(*(undefined4 *)(param_1 + 4));
  return;
}

// ===== 00015fd8 Ui_DrawCursor_frag_00015fd8

/* compiler fragment; callers: Ui_DrawCursor */

void Ui_DrawCursor_frag_00015fd8(void)

{
  int unaff_r5;
  
  GUI_SetColor(**(undefined4 **)(unaff_r5 + 0x7c));
  return;
}

// ===== 00015ff4 Ui_DrawCursorCompact

/* gapfill 0.53 from 0x0800d8de */

ulonglong Ui_DrawCursorCompact
                    (undefined4 param_1,undefined4 param_2,undefined4 param_3,short param_4)

{
  int iVar1;
  undefined4 uVar2;
  short extraout_r1;
  short local_10;
  undefined2 uStack_e;
  short local_c;
  
  local_10 = (short)param_3;
  uStack_e = (undefined2)((uint)param_3 >> 0x10);
  Ui_frag_0001607e();
  iVar1 = DAT_00016724;
  local_c = param_4;
  if (*(char *)(DAT_00016724 + 1) != '\0') {
    nop_00016062();
    Ui_frag_00016a38(*(int *)(iVar1 + 0x7c),*(undefined4 *)(*(int *)(iVar1 + 0x7c) + 4));
    local_10 = local_10 + 2;
    local_c = param_4 + -2;
    GUI_SetColor(**(undefined4 **)(iVar1 + 0x7c));
    Ui_DrawCursorCompact_frag_00015fd2(*(undefined4 *)(iVar1 + 0x7c));
    Ui_frag_0001604e();
    uVar2 = nop_00016072();
    nop_0001608e(uVar2,0x23);
    Ui_frag_0001609a((int)(short)*(char *)(iVar1 + 0xb) * (int)extraout_r1);
  }
  return (ulonglong)CONCAT24(local_c,CONCAT22(uStack_e,local_10));
}

// ===== 0001604e Ui_frag_0001604e

/* compiler fragment; callers: Ui_DrawCursor,Ui_DrawCursorCompact */

void Ui_frag_0001604e(void)

{
  short sStack00000000;
  short sStack00000002;
  short sStack00000004;
  short sStack00000006;
  
  GUI_ClearRect((int)sStack00000000,(int)sStack00000002,(int)sStack00000004,(int)sStack00000006);
  return;
}

// ===== 00016062 nop_00016062

/* compiler fragment; callers: Ui_DrawCursor,Ui_DrawCursorCompact */

void nop_00016062(void)

{
  return;
}

// ===== 00016072 nop_00016072

/* compiler fragment; callers: Ui_DrawCursor,Ui_DrawCursorCompact */

void nop_00016072(void)

{
  return;
}

// ===== 0001607e Ui_frag_0001607e

/* compiler fragment; callers: Ui_DrawCursor,Ui_DrawCursorCompact */

void Ui_frag_0001607e(void)

{
  undefined2 uStack00000000;
  undefined2 uStack00000004;
  
  uStack00000000 = 0x22;
  uStack00000004 = 0x26;
  Ui_DrawScrollArrows();
  return;
}

// ===== 0001608e nop_0001608e

/* compiler fragment; callers: Ui_DrawCursor,Ui_DrawCursorCompact */

void nop_0001608e(void)

{
  return;
}

// ===== 0001609a Ui_frag_0001609a

/* compiler fragment; callers: Ui_DrawCursor,Ui_DrawCursorCompact */

void Ui_frag_0001609a(short param_1)

{
  short sStack00000002;
  short sStack00000006;
  
  sStack00000002 = param_1 + 0x17;
  sStack00000006 = param_1 + 0x34;
  GUI_DrawWithColor();
  return;
}

// ===== 000160b8 Ui_DrawHeader

/* gapfill 0.80 from 0x0800d988 */

undefined8 Ui_DrawHeader(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int unaff_r4;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  Ui_frag_000162b6();
  GUI_SetFont();
  local_14 = 0xf0;
  local_16 = 0;
  local_12 = 0x1d;
  GUI_SetColor(DAT_00016be4);
  GUI_SetBkColor(*(undefined4 *)(*(int *)(unaff_r4 + 0x7c) + 0x14));
  sVar1 = Ui_FirstCursorChannel();
  iVar2 = Ui_FirstSelectedChannel();
  if ((*(char *)(unaff_r4 + 1) != '\0') &&
     (uVar3 = (uint)*(byte *)(iVar2 * 0x28 + DAT_00016be8 + 0x232),
     *(byte *)(sVar1 * 0x28 + DAT_00016be8 + 0x232) != uVar3)) {
    local_18 = 0x33;
    local_14 = 0x7e;
    Text_DrawInRect(*(undefined4 *)(unaff_r4 + uVar3 * 4 + 0x54),&local_18,0xc);
  }
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 00016138 Ui_DrawStatusBar

/* gapfill 0.43 from 0x0800da24 */

undefined8 Ui_DrawStatusBar(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  char *unaff_r4;
  uint uVar5;
  int iVar6;
  char cVar7;
  char cVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined2 uStack_28;
  short local_26;
  undefined2 uStack_24;
  short local_22;
  
  WM_GetClientRect(&uStack_28);
  Ui_frag_000162b6();
  iVar2 = DAT_00016bdc;
  uVar10 = CONCAT44(&uStack_28,DAT_00016340);
  uVar9 = CONCAT44(&uStack_28,DAT_00016340);
  GUI_SetFont();
  local_22 = local_26 + 0x1d;
  GUI_SetColor(DAT_00016be4);
  GUI_SetBkColor(*(undefined4 *)(*(int *)(unaff_r4 + 0x7c) + 0x14));
  cVar8 = unaff_r4[1] == '\0';
  if ((bool)cVar8) {
    if (((*unaff_r4 != '\0') || (*(int *)(unaff_r4 + 0x4c) == 0)) ||
       (cVar8 = unaff_r4[2] == '\0', !(bool)cVar8)) {
      if (unaff_r4[2] == '\0') {
        nop_000162ec();
        Ui_frag_00016a38();
        nop_000162da();
        if (cVar8 == '\0') {
          Charger_ModeToSlaveMode();
          uVar9 = Ui_DrawStatusBar_frag_000162aa();
        }
        else {
LAB_000161bc:
          Lang_GetString(0xc);
          Ui_DrawStatusBar_frag_000162c2();
        }
        Text_DrawInRect((int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
      }
      else if (*(char *)(iVar2 + 0x16) == '\0') {
        nop_000162ec();
        Ui_frag_00016a38();
        nop_000162cc();
        Lang_GetString(0xc);
        Ui_DrawStatusBar_frag_000162c2();
LAB_000161a8:
        Text_DrawAligned((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
      }
    }
  }
  else {
    for (uVar5 = 0; uVar5 < (uint)(byte)unaff_r4[0x16] << 3; uVar5 = uVar5 + 1 & 0xff) {
      if ((int)((*(uint *)(unaff_r4 + 0x44) >> uVar5) << 0x1f) < 0) {
        iVar4 = *(int *)(unaff_r4 + 0x4c);
        cVar8 = *unaff_r4;
        iVar6 = DAT_00016be8 + (short)uVar5 * 0x28;
        cVar1 = *(char *)(iVar2 + 0x15);
        if ((cVar1 == '\x03') || (cVar1 == '\x02')) {
          if ((cVar8 != '\0') || (iVar4 == 0)) {
            cVar7 = true;
            unaff_r4[8] = '\0';
            unaff_r4[7] = '\0';
LAB_0001622c:
            nop_000162ec();
            Ui_frag_00016a38();
            nop_000162da();
joined_r0x000162a2:
            if (cVar7 == '\0') {
              uVar3 = Charger_ModeToSlaveMode();
            }
            else {
              uVar3 = (uint)*(byte *)(iVar6 + 0x232);
            }
            Text_DrawAligned(*(undefined4 *)(unaff_r4 + uVar3 * 4 + 0x54),&uStack_28,0xc);
          }
        }
        else {
          cVar7 = cVar1 == '\0' || cVar1 == '\x04';
          if (cVar1 == '\0' || cVar1 == '\x04') {
            if (cVar8 != '\0') goto LAB_0001622c;
            if (((iVar4 == 0) || (unaff_r4[8] != '\0' || unaff_r4[0xe] != '\0')) &&
               (unaff_r4[8] != '\0' || unaff_r4[0xe] != '\0')) {
              unaff_r4[8] = '\0';
              unaff_r4[7] = '\0';
              unaff_r4[0xe] = '\0';
              if (*(char *)(iVar2 + 0x16) == '\0') {
                nop_000162ec();
                Ui_frag_00016a38();
                nop_000162cc();
                if (*(char *)(iVar6 + 0x232) == '\0') goto LAB_000161bc;
                uVar10 = Ui_DrawStatusBar_frag_000162aa();
                goto LAB_000161a8;
              }
              break;
            }
          }
          else if ((cVar1 == '\x01') && ((cVar8 != '\0' || (iVar4 == 0)))) {
            cVar7 = '\x01';
            unaff_r4[8] = '\0';
            unaff_r4[7] = '\0';
            nop_000162ec();
            Ui_frag_00016a38();
            nop_000162da();
            goto joined_r0x000162a2;
          }
        }
      }
    }
  }
  return CONCAT26(local_22,CONCAT24(uStack_24,CONCAT22(local_26,uStack_28)));
}

// ===== 000162aa Ui_DrawStatusBar_frag_000162aa

/* compiler fragment; callers: Ui_DrawStatusBar */

undefined4 Ui_DrawStatusBar_frag_000162aa(int param_1)

{
  int unaff_r4;
  
  return *(undefined4 *)(unaff_r4 + param_1 * 4 + 0x54);
}

// ===== 000162b6 Ui_frag_000162b6

/* compiler fragment; callers: Ui_DrawHeader,Ui_DrawStatusBar */

undefined4 Ui_frag_000162b6(void)

{
  return *DAT_00016bec;
}

// ===== 000162c2 Ui_DrawStatusBar_frag_000162c2

/* compiler fragment; callers: Ui_DrawStatusBar */

void Ui_DrawStatusBar_frag_000162c2(void)

{
  sprintf();
  return;
}

// ===== 000162cc nop_000162cc

/* compiler fragment; callers: Ui_DrawStatusBar */

void nop_000162cc(void)

{
  return;
}

// ===== 000162da nop_000162da

/* compiler fragment; callers: Ui_DrawStatusBar */

void nop_000162da(void)

{
  return;
}

// ===== 000162ec nop_000162ec

/* compiler fragment; callers: Ui_DrawStatusBar */

void nop_000162ec(void)

{
  return;
}

// ===== 000162fe Ui_ClearValueBox

/* gapfill 0.64 from 0x0800dd44 */

undefined8 Ui_ClearValueBox(void)

{
  undefined2 local_10;
  undefined2 local_e;
  short local_c;
  short local_a;
  
  local_10 = 0x4c;
  local_c = *DAT_00016bf4 + *DAT_00016bf8 + 0x50;
  local_a = DAT_00016bf8[1] + 0x8c;
  local_e = 0x8c;
  GUI_DrawWithColor(&local_10,0xffffff);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0001635c Ui_DrawChannelDetail

/* strings 1.00 from 0x0800dd88 */

void Ui_DrawChannelDetail(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined *puVar4;
  undefined *puVar5;
  short sVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  short extraout_r1;
  uint uVar10;
  char *pcVar11;
  uint uVar12;
  int iVar13;
  undefined1 uVar14;
  undefined4 extraout_r3;
  undefined *puVar15;
  undefined *puVar16;
  int iVar17;
  undefined4 uVar18;
  bool bVar19;
  undefined2 local_40;
  short local_3e;
  short local_3c;
  ushort local_3a;
  undefined1 auStack_38 [24];
  
  puVar15 = DAT_00016c00;
  uVar18 = DAT_00016bfc;
  iVar13 = DAT_00016bdc;
  GUI_SetFont(*DAT_00016bec);
  puVar5 = DAT_00016c20;
  puVar4 = DAT_00016c18;
  puVar16 = DAT_00016c10;
  local_40 = 0x38;
  sVar6 = DAT_00016c04[1];
  local_3e = 0x10e;
  local_3a = sVar6 + 0x10d;
  sVar3 = *DAT_00016c04 + 0x37;
  local_3c = sVar3;
  switch(*(undefined1 *)(iVar13 + 0x15)) {
  case 0:
    iVar17 = Ui_CountFinishedChannels();
    if (iVar17 != 0) {
      puVar15 = &DAT_0000cc00;
    }
    if (*(char *)(iVar13 + 0x13) == '\0') goto switchD_000163a8_default;
    uVar18 = DAT_00016c08;
    goto LAB_00016402;
  case 1:
    Ui_DrawChannelDetail_frag_000166ec(auStack_38,DAT_00016c0c);
    uVar18 = 0xf;
    break;
  case 2:
    Ui_DrawChannelDetail_frag_000166ec(auStack_38,DAT_00016c14);
    uVar18 = 0x22;
    puVar16 = puVar4;
    break;
  case 3:
    Ui_DrawChannelDetail_frag_000166ec(auStack_38,DAT_00016c1c);
    uVar18 = 0x23;
    puVar16 = puVar5;
    break;
  default:
switchD_000163a8_default:
LAB_00016402:
    Ui_DrawChannelDetail_frag_000166ec(auStack_38,uVar18);
    uVar18 = 0xe;
    puVar16 = puVar15;
  }
  uVar8 = DAT_00016c24;
  uVar7 = Ui_BuildGradient(puVar16,DAT_00016c24);
  Ui_DrawChannelDetail_frag_0001673e(uVar7,auStack_38,0xc);
  pcVar11 = DAT_00016724;
  local_3e = (short)(local_3a + 10);
  nop_00016734(local_3a + 10,uVar8);
  uVar8 = Ui_BuildGradient(DAT_00016c28);
  Ui_DrawChannelDetail_frag_0001673e(uVar8,DAT_00016c2c,0xc);
  GUI_SetColor(*(undefined4 *)(*(int *)(pcVar11 + 0x7c) + 0x18));
  GUI_SetBkColor(*(undefined4 *)(*(int *)(pcVar11 + 0x7c) + 0x10));
  uVar8 = DAT_00016c30;
  local_40 = 0x51;
  local_3e = 0x10e;
  local_3c = 0xf0;
  local_3a = sVar6 + 0x10f;
  uVar2 = *(ushort *)(iVar13 + 0x1c);
  uVar18 = Lang_GetString(uVar18);
  sprintf(uVar8,s__s____d__dA_00016c88,uVar18,*(ushort *)(iVar13 + 0x1c) / 1000,
          ((uint)uVar2 % 1000) / 100);
  Ui_DrawChannelDetail_frag_00016700();
  local_3e = local_3a + 8;
  nop_00016734();
  iVar17 = DAT_00016be8;
  local_3c = local_3c + -0x28;
  uVar9 = *(uint *)(iVar13 + 0x30);
  uVar10 = *(uint *)(DAT_00016be8 + 0x1c);
  uVar12 = *(uint *)(DAT_00016be8 + 0x20);
  bVar19 = uVar12 != uVar10;
  if (!bVar19) {
    uVar12 = (uint)*(ushort *)(DAT_00016be8 + 2);
  }
  if ((bVar19 || uVar12 != uVar9) || (*pcVar11 != '\0')) {
    *(short *)(DAT_00016be8 + 2) = (short)uVar9;
    *(uint *)(iVar17 + 0x20) = uVar10;
    sprintf(uVar8,s__d__dV____d__dW_00016c94,(uVar10 + 0x32) / 1000,((uVar10 + 0x32) % 1000) / 100,
            uVar9 / 1000,(uVar9 % 1000) / 100);
    Ui_DrawChannelDetail_frag_00016700();
  }
  if (pcVar11[1] == '\0') {
    WM_GetClientRect(&local_40);
    local_40 = 0x29;
    local_3e = 0x1e;
    if (pcVar11[9] != '\0') {
      local_3a = 0x104;
      GUI_DrawWithColor(&local_40,0xffffff);
      pcVar11[9] = '\0';
      local_40 = 0x4d;
      sVar6 = Ui_frag_00016714();
      local_3c = extraout_r1 + 0x4a;
      local_3a = sVar6 + 0x89;
      local_3e = 0x8c;
      Ui_frag_0001670a(0,0x8c,*(undefined4 *)(*(int *)(pcVar11 + 0x7c) + 0x10));
    }
  }
  else {
    if (pcVar11[10] != '\0') {
      pcVar11[10] = '\0';
      Ui_ClearValueBox();
    }
    for (uVar12 = 0; uVar12 < (uint)(byte)pcVar11[0x16] << 3; uVar12 = uVar12 + 1 & 0xff) {
      if ((int)((*(uint *)(pcVar11 + 0x44) >> uVar12) << 0x1f) < 0) {
        local_40 = 0x38;
        sVar6 = sVar6 + 0x2c;
        local_3e = 0x2d;
        local_3c = sVar3;
        local_3a = sVar6;
        uVar18 = Ui_BuildGradient(DAT_00016c34,0xffffff);
        Ui_DrawChannelDetail_frag_0001673e(uVar18,DAT_00016c38,0xc);
        nop_00016728();
        uVar18 = Ui_BuildGradient(DAT_00016c3c);
        Ui_DrawChannelDetail_frag_0001673e(uVar18,DAT_00016c40,0xc);
        nop_00016728();
        uVar18 = Ui_BuildGradient(DAT_00016c44);
        Ui_DrawChannelDetail_frag_0001673e(uVar18,DAT_00016c48,0xc);
        nop_00016728();
        uVar18 = Ui_BuildGradient(DAT_00016c4c);
        Ui_DrawChannelDetail_frag_0001673e(uVar18,DAT_00016c50,0xc);
        GUI_SetBkColor(0xffffff);
        local_40 = 0x51;
        local_3c = 0xf0;
        local_3e = 0x2d;
        iVar17 = iVar17 + (short)uVar12 * 0x28;
        if (*(int *)(iVar17 + 0x248) < 0) {
          if (*(char *)(iVar17 + 0x231) == '\x06') goto LAB_0001664e;
          iVar13 = *(int *)(iVar17 + 0x248);
          uVar14 = *(undefined1 *)(iVar17 + 0x236);
          pcVar11 = s___dmAh____d___00016cbc;
          if (iVar13 < 0) {
            iVar13 = -iVar13;
          }
        }
        else {
          cVar1 = *(char *)(iVar17 + 0x231);
          if ((cVar1 == '\x04' || cVar1 == '\f') || (cVar1 == '\x0e' || cVar1 == '\x10')) {
LAB_0001664e:
            local_3a = sVar6;
            sprintf(uVar8,s__dmAh_00016ca4,*(undefined4 *)(iVar17 + 0x248));
            goto LAB_00016674;
          }
          uVar14 = *(undefined1 *)(iVar17 + 0x236);
          iVar13 = *(int *)(iVar17 + 0x248);
          pcVar11 = s__dmAh____d___00016cac;
        }
        local_3a = sVar6;
        sprintf(uVar8,pcVar11,iVar13,uVar14);
LAB_00016674:
        Ui_DrawChannelDetail_frag_00016700();
        nop_000166f2();
        nop_00016734();
        Ui_DrawElapsedTime(uVar12);
        nop_000166f2();
        nop_00016734();
        iVar13 = (int)*(short *)(iVar17 + 0x23a);
        if (iVar13 < 0) {
          iVar13 = -iVar13;
        }
        if (iVar13 < 0x32) {
          Ui_DrawVoltage(uVar12);
        }
        else {
          Ui_DrawVoltageCurrent();
        }
        local_3e = local_3e + 0x1e;
        nop_00016734();
        if (*(short *)(iVar17 + 0x23e) == 0) {
          sprintf(uVar8,&DAT_00016cd8,*(undefined1 *)(iVar17 + 0x234));
        }
        else {
          sprintf(uVar8,s__dm_s___d_s_00016ccc,*(undefined2 *)(iVar17 + 0x23e),&DAT_00016a10,
                  *(undefined1 *)(iVar17 + 0x234),extraout_r3);
        }
        Ui_DrawChannelDetail_frag_00016700();
        return;
      }
    }
  }
  return;
}

// ===== 000166ec Ui_DrawChannelDetail_frag_000166ec

/* compiler fragment; callers: Ui_DrawChannelDetail */

void Ui_DrawChannelDetail_frag_000166ec(undefined4 param_1,undefined4 param_2)

{
  __aeabi_memcpy4(param_1,param_2,0x14);
  return;
}

// ===== 000166f2 nop_000166f2

/* compiler fragment; callers: Ui_DrawChannelDetail */

void nop_000166f2(void)

{
  return;
}

// ===== 00016700 Ui_DrawChannelDetail_frag_00016700

/* compiler fragment; callers: Ui_DrawChannelDetail */

void Ui_DrawChannelDetail_frag_00016700(void)

{
  Text_DrawAligned();
  return;
}

// ===== 0001670a Ui_frag_0001670a

/* compiler fragment; callers: Ui_DrawChannelDetail,Ui_LogoWin_Callback */

void Ui_frag_0001670a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  
  Ui_DrawGradientTextEx(in_stack_00000008,in_stack_0000000c,param_3,param_3);
  return;
}

// ===== 00016714 Ui_frag_00016714

/* compiler fragment; callers: Ui_DrawChannelDetail,Ui_LogoWin_Callback */

undefined8 Ui_frag_00016714(void)

{
  return CONCAT44((int)*DAT_00016bf8,(int)DAT_00016bf8[1]);
}

// ===== 00016728 nop_00016728

/* compiler fragment; callers: Ui_DrawChannelDetail */

void nop_00016728(void)

{
  return;
}

// ===== 00016734 nop_00016734

/* compiler fragment; callers: Ui_DrawChannelDetail */

void nop_00016734(void)

{
  return;
}

// ===== 0001673e Ui_DrawChannelDetail_frag_0001673e

/* compiler fragment; callers: Ui_DrawChannelDetail */

void Ui_DrawChannelDetail_frag_0001673e(void)

{
  undefined1 uStack00000008;
  
  Text_DrawWrapped(&uStack00000008);
  return;
}

// ===== 00016744 Ui_DrawSummaryBars

/* gapfill 0.66 from 0x0800e218 */

void Ui_DrawSummaryBars(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined *puVar8;
  int extraout_r3;
  short unaff_r8;
  int iVar9;
  undefined8 uVar10;
  short local_98;
  short local_96;
  short local_94;
  short local_92;
  undefined4 local_90;
  char local_8c [4];
  uint local_88;
  undefined4 auStack_84 [24];
  
  local_8c[0] = '\0';
  local_8c[1] = '\0';
  local_8c[2] = '\0';
  local_8c[3] = '\0';
  local_88 = 0;
  Ui_frag_000157e0();
  uVar10 = Ui_frag_00015f2a();
  iVar7 = (int)((ulonglong)uVar10 >> 0x20);
  uVar5 = (uint)uVar10;
  do {
    if ((uint)*(byte *)(DAT_00016bf0 + 0x16) << 3 <= uVar5) {
      for (uVar5 = 0; uVar5 < (uint)*(byte *)(DAT_00016bf0 + 0x16) << 3; uVar5 = uVar5 + 1 & 0xff) {
        if ((int)((*(uint *)(DAT_00016bf0 + 0x34) >> uVar5) << 0x1f) < 0) {
          sVar4 = nop_00016994();
          iVar7 = DAT_00016be8 + extraout_r3;
          cVar2 = *(char *)(iVar7 + 0x231);
          iVar9 = sVar4 * 0x32;
          if ((cVar2 == '\x04' || cVar2 == '\x06') ||
             ((cVar2 == '\f' || cVar2 == '\x0e') || cVar2 == '\x10')) {
            nop_000169cc(iVar9 + 0x30,iVar9 + 0x13);
            Ui_frag_00016a38();
            Ui_frag_000157ca();
            uVar6 = GUI_SetBkColor(local_90);
            Ui_frag_00016a76(uVar6,DAT_00016c5c,0xe);
            Ui_frag_000157ca();
            Ui_frag_00016a70();
            Ui_DrawSummaryBars_frag_000169f4();
          }
          else {
            nop_000169cc(iVar9 + 0x30,iVar9 + 0x13);
            Ui_frag_00016a38();
            Ui_frag_000157ca();
            Ui_frag_00016a70();
            Ui_DrawSummaryBars_frag_000169f4();
            bVar1 = *(byte *)(iVar7 + 0x236);
            if (bVar1 != 0) {
              local_8c[0] = 1;
            }
            if (0x14 < bVar1) {
              local_8c[1] = 1;
            }
            if (0x2d < bVar1) {
              local_8c[2] = 1;
            }
            if (0x4b < bVar1) {
              local_8c[3] = 1;
            }
            if (0x5f < bVar1) {
              local_88 = CONCAT31(local_88._1_3_,1);
            }
            iVar7 = 0;
            do {
              nop_000169ac(iVar7 * 5);
              if (local_8c[iVar7] == '\0') {
                local_96 = (short)iVar9 + 0x1d;
              }
              else {
                local_96 = (short)iVar9 + 0x19;
              }
              iVar7 = iVar7 + 1;
              local_92 = (short)(iVar9 + 0x1f);
              Ui_frag_00016a38(iVar9 + 0x1f,0xffffff);
            } while (iVar7 < 5);
            local_8c[0] = '\0';
            local_8c[1] = '\0';
            local_8c[2] = '\0';
            local_8c[3] = '\0';
            local_88 = local_88 & 0xffffff00;
            local_98 = unaff_r8 + 0x17;
            local_94 = unaff_r8 + 0x34;
            nop_000169e8();
            nop_000169be(iVar9 + 0x2f);
            Ui_DrawPercentText2(local_90);
          }
        }
        else {
          sVar3 = nop_00016994();
          local_98 = unaff_r8 + 0x17;
          iVar7 = 0;
          local_94 = unaff_r8 + 0x34;
          sVar4 = (short)(sVar3 * 0x32);
          local_96 = sVar4 + 0x13;
          local_92 = sVar4 + 0x30;
          GUI_DrawWithColor(&local_98,DAT_00016c54);
          Ui_frag_000157ca();
          Ui_frag_00016a70();
          local_96 = local_92;
          local_92 = sVar4 + 0x45;
          GUI_DispStringInRect(*(undefined4 *)(DAT_00016c58 + uVar5 * 4),&local_98,0xe);
          do {
            nop_000169ac(iVar7 * 5);
            iVar9 = sVar3 * 0x32 + 0x1f;
            local_92 = (short)iVar9;
            local_96 = sVar4 + 0x1d;
            Ui_frag_00016a38(iVar9,0xffffff);
            iVar7 = iVar7 + 1;
          } while (iVar7 < 5);
        }
      }
      return;
    }
    if ((int)((*(uint *)(DAT_00016bf0 + 0x34) >> (uVar5 & 0xff)) << 0x1f) < 0) {
      cVar2 = *(char *)(DAT_00016be8 + (short)uVar5 * 0x28 + 0x231);
      if ((cVar2 == '\v' || cVar2 == '\f') || iVar7 == 3) {
        puVar8 = DAT_00016c20;
      }
      else if ((cVar2 == '\r' || cVar2 == '\x0e') || iVar7 == 2) {
        puVar8 = DAT_00016c18;
      }
      else if (cVar2 == '\x04' || cVar2 == '\x10') {
        puVar8 = &DAT_0000cc00;
      }
      else if ((cVar2 == '\x03') || ((iVar7 == 0 || iVar7 == 4) || cVar2 == '\x0f')) {
        puVar8 = DAT_00016c00;
      }
      else {
        if ((cVar2 != '\x05' && cVar2 != '\x06') && iVar7 != 1) {
          return;
        }
        puVar8 = DAT_00016c10;
      }
    }
    else {
      puVar8 = DAT_00016c54;
    }
    auStack_84[uVar5] = puVar8;
    uVar5 = uVar5 + 1 & 0xff;
  } while( true );
}

// ===== 00016994 nop_00016994

/* compiler fragment; callers: Ui_DrawSummaryBars */

void nop_00016994(void)

{
  return;
}

// ===== 000169ac nop_000169ac

/* compiler fragment; callers: Ui_DrawSummaryBars */

void nop_000169ac(void)

{
  return;
}

// ===== 000169be nop_000169be

/* compiler fragment; callers: Ui_DrawSummaryBars */

void nop_000169be(void)

{
  return;
}

// ===== 000169cc nop_000169cc

/* compiler fragment; callers: Ui_DrawSummaryBars */

void nop_000169cc(void)

{
  return;
}

// ===== 000169e8 nop_000169e8

/* compiler fragment; callers: Ui_DrawSummaryBars */

void nop_000169e8(void)

{
  return;
}

// ===== 000169f4 Ui_DrawSummaryBars_frag_000169f4

/* compiler fragment; callers: Ui_DrawSummaryBars */

void Ui_DrawSummaryBars_frag_000169f4(void)

{
  int unaff_r5;
  
  GUI_DispStringInRect(*(undefined4 *)(DAT_00016c58 + unaff_r5 * 4));
  return;
}

// ===== 00016a14 Ui_frag_00016a14

/* compiler fragment; callers: Ui_DrawPercentText,Ui_DrawRowNoBattery */

void Ui_frag_00016a14(undefined4 param_1,short param_2)

{
  undefined2 uStack00000000;
  short sStack00000002;
  undefined2 uStack00000004;
  short sStack00000006;
  
  uStack00000000 = 2;
  uStack00000004 = 0x1f;
  sStack00000002 = param_2 * 0x23 + 0x17;
  sStack00000006 = param_2 * 0x23 + 0x34;
  GUI_DrawWithColor();
  return;
}

// ===== 00016a38 Ui_frag_00016a38

/* compiler fragment; callers:
   Ui_DrawCursor,Ui_DrawCursorCompact,Ui_DrawRowBars,Ui_DrawStatusBar,Ui_DrawSummaryBars,Ui_RedrawSummary
    */

void Ui_frag_00016a38(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 00016a3e Ui_RedrawSummary

/* fuzzy 0.89 from 0x0800e5b2 */

undefined8 Ui_RedrawSummary(void)

{
  undefined4 uVar1;
  undefined8 uStack_10;
  
  uVar1 = WM_GetClientRect(&uStack_10);
  Ui_frag_00016a38(uVar1,DAT_00016c60);
  Ui_DrawSummaryBars();
  return uStack_10;
}

// ===== 00016a54 Ui_DrawTitle

/* gapfill 0.47 from 0x0800e5ca */

undefined8 Ui_DrawTitle(void)

{
  undefined4 uVar1;
  undefined8 uStack_10;
  
  nop_00016a86();
  GUI_SetColor(DAT_00016c64);
  uVar1 = Ui_frag_00016a70();
  Ui_frag_00016a76(uVar1,DAT_00016c68,0xe);
  return uStack_10;
}

// ===== 00016a70 Ui_frag_00016a70

/* compiler fragment; callers: Ui_DrawScrollArrows,Ui_DrawSummaryBars,Ui_DrawTitle */

void Ui_frag_00016a70(void)

{
  GUI_SetBkColor(DAT_00016c60);
  return;
}

// ===== 00016a76 Ui_frag_00016a76

/* compiler fragment; callers:
   Ui_DrawGradientTextEx,Ui_DrawScrollArrows,Ui_DrawSummaryBars,Ui_DrawTitle */

void Ui_frag_00016a76(void)

{
  Text_DrawWrapped();
  return;
}

// ===== 00016a7c Ui_DrawScrollArrows_frag_00016a7c

/* compiler fragment; callers: Ui_DrawScrollArrows */

undefined8 Ui_DrawScrollArrows_frag_00016a7c(void)

{
  undefined8 uStack_10;
  
  nop_00016a86();
  GUI_DrawWithColor(&uStack_10,DAT_00016c60);
  return uStack_10;
}

// ===== 00016a86 nop_00016a86

/* compiler fragment; callers: Ui_DrawTitle */

void nop_00016a86(void)

{
  return;
}

// ===== 00016ac4 Ui_ClearFooter

undefined8 Ui_ClearFooter(void)

{
  undefined4 uVar1;
  undefined8 uStack_10;
  
  uVar1 = Ui_frag_00016aec();
  nop_00016ae0(uVar1,(int)*(short *)(DAT_00016c6c + 2));
  GUI_DrawWithColor(&uStack_10,DAT_00016c60);
  return uStack_10;
}

// ===== 00016ae0 nop_00016ae0

/* compiler fragment; callers: Ui_ClearFooter,Ui_DrawScrollArrows */

void nop_00016ae0(void)

{
  return;
}

// ===== 00016aec Ui_frag_00016aec

/* compiler fragment; callers: Ui_ClearFooter,Ui_DrawScrollArrows */

undefined4 Ui_frag_00016aec(void)

{
  return 0x13b;
}

// ===== 00016afe Ui_HasActiveAbove

/* fuzzy 0.89 from 0x0800e694 */

longlong Ui_HasActiveAbove(void)

{
  int iVar1;
  int iVar2;
  uint in_r3;
  uint uVar3;
  
  iVar1 = DAT_00016bf0;
  uVar3 = 0;
  while( true ) {
    iVar2 = Ui_FirstSelectedChannel();
    uVar3 = uVar3 & 0xff;
    if (iVar2 - *(char *)(iVar1 + 0xb) <= (int)uVar3) {
      return (ulonglong)in_r3 << 0x20;
    }
    if ((int)((*(uint *)(iVar1 + 0x34) >> uVar3) << 0x1f) < 0) break;
    uVar3 = uVar3 + 1;
  }
  return CONCAT44(in_r3,1);
}

// ===== 00016b28 Ui_HasActiveBelow

/* fuzzy 0.89 from 0x0800e6c4 */

undefined4 Ui_HasActiveBelow(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_00016bf0;
  iVar2 = Ui_FirstSelectedChannel();
  uVar3 = (iVar2 + 8) - (int)*(char *)(iVar1 + 0xb);
  while( true ) {
    uVar3 = uVar3 & 0xff;
    if ((uint)*(byte *)(iVar1 + 0x16) << 3 <= uVar3) {
      return 0;
    }
    if ((int)((*(uint *)(iVar1 + 0x34) >> uVar3) << 0x1f) < 0) break;
    uVar3 = uVar3 + 1;
  }
  return 1;
}

// ===== 00016b56 Ui_DrawScrollArrows

/* gapfill 0.78 from 0x0800e700 */

ulonglong Ui_DrawScrollArrows(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_r2;
  undefined4 extraout_r2_00;
  undefined4 uVar4;
  undefined4 extraout_r3;
  undefined4 extraout_r3_00;
  undefined4 uVar5;
  undefined4 unaff_r7;
  ulonglong uVar6;
  undefined8 uVar7;
  
  uVar3 = (uint)*(byte *)(DAT_00016bf0 + 1);
  if (uVar3 == 0) {
    return (ulonglong)CONCAT14(*(byte *)(DAT_00016bf0 + 1),DAT_00016bf0);
  }
  if (*(byte *)(DAT_00016bf0 + 0x16) < 2) {
LAB_00016bba:
    return CONCAT44(uVar3,unaff_r7);
  }
  iVar2 = Ui_HasActiveAbove();
  if ((iVar2 == 0) || (iVar2 = Ui_HasActiveBelow(), iVar2 == 0)) {
    iVar2 = Ui_HasActiveAbove();
    if ((iVar2 != 0) || (iVar2 = Ui_HasActiveBelow(), iVar2 == 0)) {
      iVar2 = Ui_HasActiveAbove();
      if ((iVar2 != 0) && (iVar2 = Ui_HasActiveBelow(), iVar2 == 0)) {
        Ui_ClearFooter();
        uVar6 = Ui_DrawTitle(unaff_r7);
        return uVar6;
      }
      uVar7 = Ui_HasActiveAbove();
      uVar3 = (uint)((ulonglong)uVar7 >> 0x20);
      if (((int)uVar7 == 0) &&
         (uVar7 = Ui_HasActiveBelow(), uVar3 = (uint)((ulonglong)uVar7 >> 0x20), (int)uVar7 == 0)) {
        Ui_ClearFooter();
        uVar6 = Ui_DrawScrollArrows_frag_00016a7c(unaff_r7);
        return uVar6;
      }
      goto LAB_00016bba;
    }
    Ui_DrawScrollArrows_frag_00016a7c();
    uVar4 = extraout_r2_00;
    uVar5 = extraout_r3_00;
  }
  else {
    Ui_DrawTitle();
    uVar4 = extraout_r2;
    uVar5 = extraout_r3;
  }
  uVar1 = Ui_frag_00016aec(unaff_r7);
  iVar2 = DAT_00016c6c;
  nop_00016ae0(uVar1,(int)*(short *)(DAT_00016c6c + 2));
  GUI_SetColor(DAT_00016c64);
  uVar1 = Ui_frag_00016a70();
  Ui_frag_00016a76(uVar1,iVar2,0xe);
  return CONCAT44(uVar5,uVar4);
}

// ===== 00016bbc Ui_DrawMainScreen

/* exact 1.00 from 0x0800e77c */

undefined4 Ui_DrawMainScreen(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  Ui_DrawChannelList();
  Ui_DrawChannelDetail();
  Ui_DrawCursor();
  Ui_DrawStatusBar();
  iVar1 = DAT_00016bf0;
  if (*(char *)(DAT_00016bf0 + 1) == '\0') {
    *(undefined1 *)(DAT_00016bf0 + 0xb) = 0;
    *(undefined1 *)(iVar1 + 0xc) = 0;
  }
  return unaff_r7;
}

// ===== 00016c70 Ui_DrawMainScreenCompact

/* exact 1.00 from 0x0800e824 */

void Ui_DrawMainScreenCompact(void)

{
  undefined4 unaff_r7;
  
  Ui_DrawChannelListCompact();
  Ui_DrawChannelDetail();
  Ui_DrawCursorCompact();
  Ui_DrawStatusBar(unaff_r7);
  return;
}

// ===== 00016ce0 Ui_ClearGradient

/* callgraph 0.94 from 0x0800e894 */

void Ui_ClearGradient(void)

{
  __aeabi_memclr(DAT_00017138,0xa0);
  return;
}

// ===== 00016cea Ui_BuildGradient

/* fuzzy 0.80 from 0x0800e8a0 */

void Ui_BuildGradient(uint param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  puVar1 = DAT_0001713c;
  uVar3 = (param_2 & 0xffff) >> 8;
  uVar4 = (param_2 & 0xffffff) >> 0x10;
  DAT_0001713c[0xf] = param_2;
  iVar2 = 0xe;
  do {
    iVar5 = 0xf - iVar2;
    puVar1[iVar2] =
         (iVar5 * ((int)(((param_1 & 0xffffff) >> 0x10) - uVar4) / 0xf & 0xffU) + uVar4) * 0x10000 &
         0xff0000 |
         (iVar5 * ((int)(((param_1 & 0xffff) >> 8) - uVar3) / 0xf & 0xffU) + uVar3) * 0x100 & 0xff00
         | iVar5 * ((int)((param_1 & 0xff) - (param_2 & 0xff)) / 0xf & 0xffU) + (param_2 & 0xff) &
           0xff;
    iVar2 = iVar2 + -1;
  } while (0 < iVar2);
  *puVar1 = param_1;
  return;
}

// ===== 00016d6a Text_GetHeight

/* exact 1.00 from 0x0800e926 */

longlong Text_GetHeight(char *param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  if (param_1 == (char *)0x0) {
    return (ulonglong)param_4 << 0x20;
  }
  iVar2 = GUI_GetFontSizeY();
  while( true ) {
    pcVar4 = param_1 + 1;
    cVar1 = *param_1;
    if (cVar1 == '\0') break;
    param_1 = pcVar4;
    if ((cVar1 == '\n') && (*pcVar4 != '\0')) {
      iVar3 = GUI_GetFontSizeY();
      iVar2 = iVar3 + iVar2;
    }
  }
  return CONCAT44(param_4,iVar2);
}

// ===== 00016d98 Text_DrawInRect

/* callgraph 0.76 from 0x0800e96c */

undefined8 Text_DrawInRect(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  int extraout_r1;
  int iVar6;
  short sVar7;
  bool bVar8;
  undefined6 uVar9;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_24 = (short)param_2;
  local_22 = (short)((uint)param_2 >> 0x10);
  local_28 = (short)param_1;
  local_26 = (short)((uint)param_1 >> 0x10);
  local_20 = param_3;
  local_1c = param_4;
  Text_frag_000172f2(&local_28);
  sVar7 = local_24;
  if ((int)(param_3 << 0x1e) < 0) {
    uVar9 = Text_DrawInRect_frag_00017316();
    iVar2 = Text_DrawInRect_frag_00017336();
    sVar7 = ((short)((uint6)uVar9 >> 0x20) + (short)((int)uVar9 >> 1)) - (short)(iVar2 / 2);
  }
  else if ((int)(param_3 << 0x1f) < 0) {
    sVar1 = Text_DrawInRect_frag_00017336();
    sVar7 = sVar7 - sVar1;
  }
  else {
    sVar7 = local_28;
  }
  sVar1 = local_22;
  if ((param_3 & 0xc) == 0xc) {
    sVar1 = nop_00017306();
    uVar3 = Text_DrawInRect_frag_00017332();
    local_26 = (sVar1 + (short)(extraout_r1 >> 1)) - (short)(uVar3 >> 1);
  }
  else if ((int)(param_3 << 0x1d) < 0) {
    local_26 = Text_DrawInRect_frag_00017332();
    local_26 = sVar1 - local_26;
  }
  local_28 = sVar7;
  Text_DrawInRect_frag_00017336();
  Text_DrawInRect_frag_00017326();
  nop_000172f8();
  GUI_DispStringInRect(param_1,&local_28,param_3);
  Text_DrawInRect_frag_000172f0(&local_20);
  iVar6 = (int)(short)local_20;
  sVar7 = local_28 + -1;
  iVar4 = (int)sVar7;
  bVar8 = SBORROW4(iVar4,iVar6);
  iVar2 = iVar4 - iVar6;
  if (iVar6 <= iVar4) {
    bVar8 = SBORROW4((int)local_1c._2_2_,(int)local_20._2_2_);
    iVar2 = (int)local_1c._2_2_ - (int)local_20._2_2_;
  }
  local_1c._0_2_ = sVar7;
  if (iVar2 < 0 == bVar8) {
    uVar5 = GUI_GetBkColor();
    GUI_DrawWithColor(&local_20,uVar5);
  }
  Text_DrawInRect_frag_000172f0(&local_20);
  local_20 = CONCAT22(local_20._2_2_,local_24 + 1);
  iVar6 = (int)(short)(local_24 + 1);
  iVar4 = (int)(short)local_1c;
  bVar8 = SBORROW4(iVar4,iVar6);
  iVar2 = iVar4 - iVar6;
  if (iVar6 <= iVar4) {
    bVar8 = SBORROW4((int)local_1c._2_2_,(int)local_20._2_2_);
    iVar2 = (int)local_1c._2_2_ - (int)local_20._2_2_;
  }
  if (iVar2 < 0 == bVar8) {
    uVar5 = GUI_GetBkColor();
    GUI_DrawWithColor(&local_20,uVar5);
  }
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 00016e8c Text_DrawAligned

/* gapfill 0.73 from 0x0800eaa0 */

void Text_DrawAligned(char *param_1,short *param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  bool bVar12;
  short local_4c;
  short local_4a;
  short local_48;
  short local_46;
  char local_44;
  char local_43;
  char local_42;
  char local_41;
  undefined4 local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  iVar11 = 0;
  iVar3 = (int)param_2[2];
  iVar6 = (int)*param_2;
  bVar12 = SBORROW4(iVar3,iVar6);
  iVar9 = iVar3 - iVar6;
  if (iVar6 <= iVar3) {
    bVar12 = SBORROW4((int)param_2[3],(int)param_2[1]);
    iVar9 = (int)param_2[3] - (int)param_2[1];
  }
  if (iVar9 < 0 == bVar12) {
    Text_frag_0001b14e(param_2);
    iVar9 = (int)*param_2;
    iVar3 = (int)param_2[1];
    sVar2 = param_2[2];
    sVar1 = param_2[3];
    if ((int)(param_3 << 0x1e) < 0) {
      iVar6 = GUI_GetStringDistX(param_1);
      iVar9 = (iVar9 + (sVar2 - iVar9) / 2) - iVar6 / 2;
    }
    else if ((int)(param_3 << 0x1f) < 0) {
      iVar9 = GUI_GetStringDistX(param_1);
      iVar9 = sVar2 - iVar9;
    }
    if ((param_3 & 0xc) == 0xc) {
      uVar4 = Text_GetHeight(param_1);
      iVar3 = (iVar3 + (sVar1 - iVar3) / 2) - (uVar4 >> 1);
    }
    else if ((int)(param_3 << 0x1d) < 0) {
      iVar3 = Text_GetHeight(param_1);
      iVar3 = sVar1 - iVar3;
    }
    local_30 = (int)(short)iVar9;
    local_34 = (int)(short)iVar3;
    GUI_GetStringDistX(param_1);
    iVar6 = local_34;
    sVar2 = Text_GetHeight(param_1);
    local_2c = (int)(short)(sVar2 + (short)iVar6 + -1);
    GUI_GotoXY(iVar9,iVar3);
    local_3c = GUI_GetActiveWindow();
    iVar9 = 0;
    pcVar8 = param_1;
    if (param_1 != (char *)0x0) {
      while (*pcVar8 != '\0') {
        iVar9 = iVar9 + 1;
        pcVar8 = pcVar8 + 1;
      }
    }
    for (; 0 < iVar9; iVar9 = iVar9 + -1) {
      __aeabi_memclr(&local_44,5);
      pcVar8 = param_1 + 1;
      local_44 = *param_1;
      uVar4 = (uint)(ushort)(short)local_44;
      if ((int)(uVar4 << 0x18) < 0) {
        if ((uVar4 & 0xff) >> 5 == 6) {
          local_43 = *pcVar8;
          iVar9 = iVar9 + -1;
          pcVar8 = param_1 + 2;
        }
        else if ((uVar4 & 0xff) >> 4 == 0xe) {
          local_43 = *pcVar8;
          iVar9 = iVar9 + -2;
          local_42 = param_1[2];
          pcVar8 = param_1 + 3;
        }
        else if ((uVar4 & 0xff) >> 3 == 0x1e) {
          local_43 = *pcVar8;
          iVar9 = iVar9 + -3;
          local_42 = param_1[2];
          local_41 = param_1[3];
          pcVar8 = param_1 + 4;
        }
      }
      iVar3 = GUI_GetStringDistX(&local_44);
      iVar11 = iVar11 + iVar3;
      if (iVar3 != 0) {
        sVar2 = GUI_GetDispPosX();
        iVar10 = (int)sVar2;
        sVar2 = GUI_GetDispPosY();
        local_38 = (int)(short)iVar3;
        iVar7 = (int)sVar2;
        sVar2 = GUI_GetYDistOfFont();
        iVar3 = WM_GetWindowOrgY(local_3c);
        iVar6 = WM_GetWindowOrgX(local_3c);
        iVar3 = GUI_DrawBitmapEx(iVar6 + iVar10,iVar3 + iVar7,local_38,(int)sVar2,0,DAT_00017144,
                                 DAT_00017140);
        if (iVar3 != 0) {
          GUI_MEMDEV_Select();
          GUI_FillRect(iVar10,iVar7,local_38 + iVar10 + -1,iVar7 + sVar2 + -1);
        }
        GUI_DispString(&local_44);
        if (iVar3 != 0) {
          iVar6 = WM_GetWindowOrgX(local_3c);
          iVar5 = WM_GetWindowOrgY(local_3c);
          GUI_MEMDEV_CopyToLCDAt(iVar3,iVar10 + iVar6,iVar7 + iVar5);
          GUI_MEMDEV_Delete(iVar3);
          GUI_MEMDEV_Select(0);
        }
      }
      param_1 = pcVar8;
    }
    sVar2 = (short)local_30 + (short)iVar11;
    memcpy(&local_4c,param_2,8);
    iVar6 = (int)local_4c;
    local_48 = (short)local_30 + -1;
    iVar3 = (int)local_48;
    bVar12 = SBORROW4(iVar3,iVar6);
    iVar9 = iVar3 - iVar6;
    if (iVar6 <= iVar3) {
      bVar12 = SBORROW4((int)local_46,(int)local_4a);
      iVar9 = (int)local_46 - (int)local_4a;
    }
    if (iVar9 < 0 == bVar12) {
      GUI_GetBkColor();
      Text_DrawAligned_frag_00017148();
    }
    Text_frag_000172f2(&local_4c,param_2);
    iVar6 = (int)sVar2;
    iVar3 = (int)local_48;
    bVar12 = SBORROW4(iVar3,iVar6);
    iVar9 = iVar3 - iVar6;
    if (iVar6 <= iVar3) {
      bVar12 = SBORROW4((int)local_46,(int)local_4a);
      iVar9 = (int)local_46 - (int)local_4a;
    }
    local_4c = sVar2;
    if (iVar9 < 0 == bVar12) {
      GUI_GetBkColor();
      Text_DrawAligned_frag_00017148();
    }
    Text_frag_000172f2(&local_4c,param_2);
    iVar3 = (int)local_48;
    iVar6 = (int)local_4c;
    local_46 = (short)local_34 + -1;
    bVar12 = SBORROW4(iVar3,iVar6);
    iVar9 = iVar3 - iVar6;
    if (iVar6 <= iVar3) {
      bVar12 = SBORROW4((int)local_46,(int)local_4a);
      iVar9 = (int)local_46 - (int)local_4a;
    }
    if (iVar9 < 0 == bVar12) {
      GUI_GetBkColor();
      Text_DrawAligned_frag_00017148();
    }
    Text_frag_000172f2(&local_4c,param_2);
    iVar3 = (int)local_48;
    iVar6 = (int)local_4c;
    local_4a = (short)local_2c + 1;
    bVar12 = SBORROW4(iVar3,iVar6);
    iVar9 = iVar3 - iVar6;
    if (iVar6 <= iVar3) {
      bVar12 = SBORROW4((int)local_46,(int)local_4a);
      iVar9 = (int)local_46 - (int)local_4a;
    }
    if (iVar9 < 0 == bVar12) {
      GUI_GetBkColor();
      Text_DrawAligned_frag_00017148();
    }
    Text_frag_0001b14e(0);
  }
  return;
}

// ===== 00017148 Text_DrawAligned_frag_00017148

/* compiler fragment; callers: Text_DrawAligned */

void Text_DrawAligned_frag_00017148(undefined4 param_1)

{
  undefined1 uStack0000000c;
  
  GUI_DrawWithColor(&uStack0000000c,param_1);
  return;
}

// ===== 0001714e Text_DrawGradientAligned

/* gapfill 0.78 from 0x0800ed8c */

undefined8
Text_DrawGradientAligned(undefined4 param_1,short *param_2,uint param_3,undefined4 param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r2;
  int extraout_r2_00;
  char cVar7;
  bool bVar8;
  char cVar9;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_24 = (short)param_2;
  local_22 = (short)((uint)param_2 >> 0x10);
  local_28 = (short)param_1;
  local_26 = (short)((uint)param_1 >> 0x10);
  iVar3 = (int)param_2[2];
  iVar6 = (int)*param_2;
  bVar8 = SBORROW4(iVar3,iVar6);
  iVar4 = iVar3 - iVar6;
  if (iVar6 <= iVar3) {
    bVar8 = SBORROW4((int)param_2[3],(int)param_2[1]);
    iVar4 = (int)param_2[3] - (int)param_2[1];
  }
  if (iVar4 < 0 == bVar8) {
    local_20 = param_3;
    local_1c = param_4;
    Text_frag_0001b14e(param_2);
    Text_frag_000172f2(&local_20,param_2);
    sVar2 = (short)local_1c;
    if ((int)(param_3 << 0x1e) < 0) {
      sVar2 = (short)local_20 + (short)(((int)(short)local_1c - (int)(short)local_20) / 2);
      iVar4 = GUI_GetStringDistX(param_1);
      sVar2 = sVar2 - (short)(iVar4 / 2);
    }
    else if ((int)(param_3 << 0x1f) < 0) {
      sVar1 = GUI_GetStringDistX(param_1);
      sVar2 = sVar2 - sVar1;
    }
    else {
      sVar2 = (short)local_20;
    }
    sVar1 = local_1c._2_2_;
    if ((param_3 & 0xc) == 0) {
      if ((int)(param_3 << 0x1d) < 0) {
        local_20._2_2_ = Text_GetHeight(param_1);
        local_20._2_2_ = sVar1 - local_20._2_2_;
      }
    }
    else {
      sVar1 = local_20._2_2_ + (short)(((int)local_1c._2_2_ - (int)local_20._2_2_) / 2);
      uVar5 = Text_GetHeight(param_1);
      local_20._2_2_ = sVar1 - (short)(uVar5 >> 1);
    }
    local_20._0_2_ = sVar2;
    sVar2 = GUI_GetStringDistX(param_1);
    local_1c = CONCAT22(local_1c._2_2_,sVar2 + (short)local_20 + -1);
    sVar2 = Text_GetHeight(param_1);
    local_1c = CONCAT22(sVar2 + local_20._2_2_ + -1,(short)local_1c);
    GUI_DispStringInRectWrap(param_1,&local_20,param_3,1);
    Text_frag_000172f2(&local_28,param_2);
    iVar6 = (int)local_28;
    local_24 = (short)local_20 + -1;
    iVar3 = (int)local_24;
    bVar8 = SBORROW4(iVar3,iVar6);
    iVar4 = iVar3 - iVar6;
    if (iVar6 <= iVar3) {
      bVar8 = SBORROW4((int)local_22,(int)local_26);
      iVar4 = (int)local_22 - (int)local_26;
    }
    if (iVar4 < 0 == bVar8) {
      GUI_GetBkColor();
      Text_DrawGradientAligned_frag_000172e8();
    }
    Text_frag_000172f2(&local_28,param_2);
    cVar9 = SCARRY4(local_1c & 0xffff,1);
    cVar7 = '\0';
    Text_frag_00017474();
    if (cVar7 == cVar9) {
      cVar9 = SBORROW4((int)local_22,(int)local_26);
      cVar7 = (int)local_22 - (int)local_26 < 0;
    }
    if (cVar7 == cVar9) {
      GUI_GetBkColor();
      Text_DrawGradientAligned_frag_000172e8();
    }
    Text_frag_000172f2(&local_28,param_2);
    local_22 = nop_0001746a(local_20._2_2_);
    local_22 = local_22 + -1;
    bVar8 = SBORROW4(extraout_r1,extraout_r2);
    iVar4 = extraout_r1 - extraout_r2;
    if (extraout_r2 <= extraout_r1) {
      bVar8 = SBORROW4((int)local_22,(int)local_26);
      iVar4 = (int)local_22 - (int)local_26;
    }
    if (iVar4 < 0 == bVar8) {
      GUI_GetBkColor();
      Text_DrawGradientAligned_frag_000172e8();
    }
    Text_frag_000172f2(&local_28,param_2);
    local_26 = nop_0001746a(local_1c._2_2_);
    local_26 = local_26 + 1;
    bVar8 = SBORROW4(extraout_r1_00,extraout_r2_00);
    iVar4 = extraout_r1_00 - extraout_r2_00;
    if (extraout_r2_00 <= extraout_r1_00) {
      bVar8 = SBORROW4((int)local_22,(int)local_26);
      iVar4 = (int)local_22 - (int)local_26;
    }
    if (iVar4 < 0 == bVar8) {
      GUI_GetBkColor();
      Text_DrawGradientAligned_frag_000172e8();
    }
    Text_frag_0001b14e(0);
  }
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 000172e8 Text_DrawGradientAligned_frag_000172e8

/* compiler fragment; callers: Text_DrawGradientAligned */

void Text_DrawGradientAligned_frag_000172e8(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 000172ee Text_DrawWrapped_frag_000172ee

/* compiler fragment; callers: Text_DrawWrapped */

void Text_DrawWrapped_frag_000172ee(void)

{
  memcpy();
  return;
}

// ===== 000172f0 Text_DrawInRect_frag_000172f0

/* compiler fragment; callers: Text_DrawInRect */

void Text_DrawInRect_frag_000172f0(void)

{
  memcpy();
  return;
}

// ===== 000172f2 Text_frag_000172f2

/* compiler fragment; callers: Text_DrawAligned,Text_DrawGradientAligned,Text_DrawInRect */

void Text_frag_000172f2(undefined4 param_1,undefined4 param_2)

{
  memcpy(param_1,param_2,8);
  return;
}

// ===== 000172f8 nop_000172f8

/* compiler fragment; callers: Text_DrawInRect */

void nop_000172f8(void)

{
  return;
}

// ===== 00017306 nop_00017306

/* compiler fragment; callers: Text_DrawInRect */

void nop_00017306(void)

{
  return;
}

// ===== 00017316 Text_DrawInRect_frag_00017316

/* compiler fragment; callers: Text_DrawInRect */

int Text_DrawInRect_frag_00017316(void)

{
  short in_stack_00000000;
  short in_stack_00000004;
  
  return ((int)in_stack_00000004 - (int)in_stack_00000000) -
         ((int)in_stack_00000004 - (int)in_stack_00000000 >> 0x1f);
}

// ===== 00017326 Text_DrawInRect_frag_00017326

/* compiler fragment; callers: Text_DrawInRect */

void Text_DrawInRect_frag_00017326(short param_1)

{
  short in_stack_00000000;
  short sStack00000004;
  
  sStack00000004 = param_1 + in_stack_00000000 + -1;
  Text_GetHeight();
  return;
}

// ===== 00017332 Text_DrawInRect_frag_00017332

/* compiler fragment; callers: Text_DrawInRect */

void Text_DrawInRect_frag_00017332(void)

{
  Text_GetHeight();
  return;
}

// ===== 00017336 Text_DrawInRect_frag_00017336

/* compiler fragment; callers: Text_DrawInRect */

void Text_DrawInRect_frag_00017336(void)

{
  GUI_GetStringDistX();
  return;
}

// ===== 0001735e Text_DrawWrapped

/* gapfill 0.72 from 0x0800ef78 */

undefined8 Text_DrawWrapped(short *param_1,ushort *param_2,int param_3,int param_4)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  int extraout_r1;
  int extraout_r1_00;
  int iVar4;
  int extraout_r2;
  int extraout_r2_00;
  int unaff_r5;
  int iVar5;
  char cVar6;
  bool bVar7;
  char cVar8;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  local_1c = (short)param_4;
  local_1a = (short)((uint)param_4 >> 0x10);
  local_20 = (short)param_3;
  local_1e = (short)((uint)param_3 >> 0x10);
  iVar5 = (int)param_1[2];
  iVar3 = (int)*param_1;
  bVar7 = SBORROW4(iVar5,iVar3);
  iVar1 = iVar5 - iVar3;
  if (iVar3 <= iVar5) {
    param_4 = (int)param_1[1];
    unaff_r5 = (int)param_1[3];
    bVar7 = SBORROW4(unaff_r5,param_4);
    iVar1 = unaff_r5 - param_4;
  }
  if (iVar1 < 0 == bVar7) {
    if (param_3 << 0x1e < 0) {
      iVar3 = (iVar3 + (iVar5 - iVar3) / 2) - (uint)(*param_2 >> 1);
    }
    else if (param_3 << 0x1f < 0) {
      iVar3 = iVar5 - (uint)*param_2;
    }
    if (param_3 << 0x1c < 0) {
      param_4 = (param_4 + (unaff_r5 - param_4) / 2) - (uint)(param_2[1] >> 1);
    }
    else if (param_3 << 0x1d < 0) {
      param_4 = unaff_r5 - (uint)param_2[1];
    }
    iVar4 = (int)(short)iVar3 + (uint)*param_2;
    uVar2 = param_2[1];
    GUI_DrawBitmap(param_2,iVar3,param_4);
    Text_DrawWrapped_frag_000172ee();
    local_1c = (short)iVar3 + -1;
    iVar3 = (int)local_1c;
    iVar5 = (int)local_20;
    bVar7 = SBORROW4(iVar3,iVar5);
    iVar1 = iVar3 - iVar5;
    if (iVar5 <= iVar3) {
      bVar7 = SBORROW4((int)local_1a,(int)local_1e);
      iVar1 = (int)local_1a - (int)local_1e;
    }
    if (iVar1 < 0 == bVar7) {
      GUI_GetBkColor();
      Text_DrawWrapped_frag_00017484();
    }
    Text_DrawWrapped_frag_000172ee();
    cVar8 = SCARRY4(iVar4 + -1,1);
    cVar6 = iVar4 < 0;
    Text_frag_00017474();
    if (cVar6 == cVar8) {
      cVar8 = SBORROW4((int)local_1a,(int)local_1e);
      cVar6 = (int)local_1a - (int)local_1e < 0;
    }
    if (cVar6 == cVar8) {
      GUI_GetBkColor();
      Text_DrawWrapped_frag_00017484();
    }
    Text_DrawWrapped_frag_000172ee();
    local_1a = nop_0001746a((short)param_4 + -1);
    bVar7 = SBORROW4(extraout_r1,extraout_r2);
    iVar1 = extraout_r1 - extraout_r2;
    if (extraout_r2 <= extraout_r1) {
      bVar7 = SBORROW4((int)local_1a,(int)local_1e);
      iVar1 = (int)local_1a - (int)local_1e;
    }
    if (iVar1 < 0 == bVar7) {
      GUI_GetBkColor();
      Text_DrawWrapped_frag_00017484();
    }
    Text_DrawWrapped_frag_000172ee();
    local_1e = nop_0001746a((int)(short)param_4 + (uint)uVar2);
    bVar7 = SBORROW4(extraout_r1_00,extraout_r2_00);
    iVar1 = extraout_r1_00 - extraout_r2_00;
    if (extraout_r2_00 <= extraout_r1_00) {
      bVar7 = SBORROW4((int)local_1a,(int)local_1e);
      iVar1 = (int)local_1a - (int)local_1e;
    }
    if (iVar1 < 0 == bVar7) {
      GUI_GetBkColor();
      Text_DrawWrapped_frag_00017484();
    }
    Text_frag_0001b14e(0);
  }
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}

// ===== 0001746a nop_0001746a

/* compiler fragment; callers: Text_DrawGradientAligned,Text_DrawWrapped */

void nop_0001746a(void)

{
  return;
}

// ===== 00017474 Text_frag_00017474

/* compiler fragment; callers: Text_DrawGradientAligned,Text_DrawWrapped */

undefined8 Text_frag_00017474(short param_1)

{
  short in_stack_00000004;
  
  return CONCAT44((int)param_1,(int)in_stack_00000004);
}

// ===== 00017484 Text_DrawWrapped_frag_00017484

/* compiler fragment; callers: Text_DrawWrapped */

void Text_DrawWrapped_frag_00017484(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 00018a66 Ui_frag_00018a66

/* compiler fragment; callers: Boot_ShowBootMessage,Ui_MainWin_Callback */

void Ui_frag_00018a66(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 00018a9c Ui_SampleBoardFlags

/* exact 1.00 from 0x08010b30 */

undefined4 Ui_SampleBoardFlags(void)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  Channels_SnapshotForUi();
  uVar1 = Ui_AnyBoardFlagSet();
  *DAT_00018d70 = uVar1;
  return unaff_r7;
}

// ===== 00018db0 Ui_frag_00018db0

/* compiler fragment; callers: Boot_ShowBootMessage,Ui_MainWin_Callback */

void Ui_frag_00018db0(void)

{
  int unaff_r4;
  
  WM_TimerRestartLocked(*(undefined4 *)(unaff_r4 + 4),0x403);
  return;
}

// ===== 00018dba Ui_frag_00018dba

/* compiler fragment; callers: Boot_ShowBootMessage,Ui_MainWin_Callback */

void Ui_frag_00018dba(void)

{
  int unaff_r4;
  
  WM_SelectWindow(*(undefined4 *)(unaff_r4 + 4));
  return;
}

// ===== 00018dc0 Ui_frag_00018dc0

/* compiler fragment; callers: Boot_ShowBootMessage,Ui_MainWin_Callback */

void Ui_frag_00018dc0(void)

{
  WM_GetClientRect();
  return;
}

// ===== 00018dc6 Ui_OnKeyWake

/* gapfill 0.78 from 0x08010b42 */

void Ui_OnKeyWake(void)

{
  int unaff_r7;
  
  *(undefined4 *)(unaff_r7 + 0x14) = 0;
  Backlight_IdleTimeout();
  return;
}

// ===== 00019526 Text_StrLen

/* fuzzy 0.82 from 0x0800e956 */

void Text_StrLen(void)

{
  int *unaff_r4;
  undefined1 unaff_r7;
  
  if (unaff_r4 != (int *)0x0) {
    *(undefined1 *)*unaff_r4 = unaff_r7;
    *unaff_r4 = *unaff_r4 + 1;
  }
  return;
}

// ===== 0001b14e Text_frag_0001b14e

/* compiler fragment; callers: Text_DrawAligned,Text_DrawGradientAligned,Text_DrawWrapped */

undefined4 Text_frag_0001b14e(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = LCD_SetClipRectEx(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 0001ba28 Ui_FmtBatteryType

void Ui_FmtBatteryType(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  char *pcVar2;
  
  if (param_2 == 0) {
    uVar1 = Lang_GetString(0xc);
    sprintf(param_1,&DAT_0001bc64,uVar1);
    return;
  }
  if (param_2 == 7) {
    pcVar2 = &DAT_0001c584;
  }
  else if (param_2 == 4) {
    pcVar2 = s_Li_Ion_0001c58c;
  }
  else if (param_2 == 6) {
    pcVar2 = s_LiFePO4_0001c594;
  }
  else if (param_2 == 1) {
    pcVar2 = (char *)0x1baa0;
  }
  else if (param_2 == 3) {
    pcVar2 = s_Eneloop_0001baa8;
  }
  else if (param_2 == 2) {
    pcVar2 = (char *)0x1bab0;
  }
  else if (param_2 == 5) {
    pcVar2 = &DAT_0001c59c;
  }
  else {
    if (param_2 != 9) {
      return;
    }
    pcVar2 = s_LiFePO4_Li_Ion_0001bab8;
  }
  sprintf(param_1,pcVar2);
  return;
}

// ===== 0001bb50 Ui_FmtCapacity

/* strings 1.00 from 0x0801410c */

void Ui_FmtCapacity(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  char *pcVar2;
  
  if ((int)param_2 < 0) {
    param_2 = -param_2;
    if (9999 < param_2) {
      if (param_2 < DAT_0001c7d4) {
        uVar1 = nop_0001bc3c();
        pcVar2 = s___d__02dAh_0001bc0c;
      }
      else {
        if (DAT_0001c6b0 <= param_2) {
          param_2 = param_2 / 1000;
          pcVar2 = s___dAh_0001bc24;
          goto LAB_0001bbd8;
        }
        uVar1 = nop_0001bc2c();
        pcVar2 = s___d__dAh_0001bc18;
      }
LAB_0001bbc4:
      sprintf(uVar1,pcVar2);
      return;
    }
    pcVar2 = s___dmAh_0001bbe0;
  }
  else {
    if (9999 < param_2) {
      if (param_2 < DAT_0001c7d4) {
        uVar1 = nop_0001bc3c();
        pcVar2 = s__d__02dAh_0001bbf0;
      }
      else {
        if (DAT_0001c6b0 <= param_2) {
          param_2 = param_2 / 1000;
          pcVar2 = &DAT_0001bc04;
          goto LAB_0001bbd8;
        }
        uVar1 = nop_0001bc2c();
        pcVar2 = s__d__dAh_0001bbfc;
      }
      goto LAB_0001bbc4;
    }
    pcVar2 = s__dmAh_0001bbe8;
  }
LAB_0001bbd8:
  sprintf(param_1,pcVar2,param_2);
  return;
}

// ===== 0001bc2c nop_0001bc2c

/* compiler fragment; callers: Ui_FmtCapacity */

void nop_0001bc2c(void)

{
  return;
}

// ===== 0001bc3c nop_0001bc3c

/* compiler fragment; callers: Ui_FmtCapacity */

void nop_0001bc3c(void)

{
  return;
}

// ===== 0001bc4c Ui_FmtMinutes

/* exact 1.00 from 0x080142e0 */

void Ui_FmtMinutes(undefined4 param_1,int param_2)

{
  sprintf(param_1,s__dm_s_0001bc6c,(param_2 + 500U) / 1000,&DAT_0001bc68);
  return;
}

// ===== 0001bc74 Ui_FmtVoltCurrent

/* strings 1.00 from 0x08014364 */

void Ui_FmtVoltCurrent(undefined4 param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  char *pcVar3;
  uint uVar4;
  
  uVar2 = (param_2 + 5U) / 10;
  uVar4 = uVar2 / 100;
  uVar2 = uVar2 % 100;
  if (param_3 == 0) {
    sprintf(param_1,s__d__02dV_0001c46c);
    return;
  }
  if (param_3 < 1) {
    uVar1 = nop_0001bcec(param_1,5 - param_3,uVar4,uVar2);
    pcVar3 = s__d__02dV_____d__02dA_0001bcd4;
  }
  else {
    uVar1 = nop_0001bcec(param_1,param_3 + 5,uVar4,uVar2);
    pcVar3 = s__d__02dV____d__02dA_0001bcc0;
  }
  sprintf(uVar1,pcVar3);
  return;
}

// ===== 0001bcec nop_0001bcec

/* compiler fragment; callers: Ui_FmtVoltCurrent */

void nop_0001bcec(void)

{
  return;
}

// ===== 0001bd18 Ui_DrawDetailGrid

void Ui_DrawDetailGrid(short *param_1,char param_2)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined1 uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  uint extraout_r1;
  uint extraout_r1_00;
  uint extraout_r3;
  uint extraout_r3_00;
  uint uVar16;
  int *piVar17;
  uint uVar18;
  undefined4 uVar19;
  uint extraout_r12;
  uint extraout_r12_00;
  bool bVar20;
  char cVar21;
  short local_38;
  short local_36;
  short local_32;
  
  iVar7 = DAT_0001c7f0;
  iVar6 = DAT_0001c7ec;
  iVar14 = DAT_0001c7e8;
  iVar5 = DAT_0001c7e4;
  uVar18 = DAT_0001c7e0;
  piVar17 = DAT_0001c7cc;
  sVar3 = param_1[2];
  sVar4 = *param_1;
  uVar12 = Ui_FirstSelectedChannel();
  *(undefined1 *)(*piVar17 + 5) = uVar12;
  uVar12 = Ui_FirstCursorChannel();
  pbVar10 = DAT_0001c7fc;
  pcVar9 = DAT_0001c7f8;
  pcVar8 = DAT_0001c7f4;
  iVar15 = *piVar17;
  *(undefined1 *)(iVar15 + 6) = uVar12;
  pbVar11 = DAT_0001c800;
  uVar16 = ((int)sVar3 - (int)sVar4) - 3U & 0xffff;
  uVar19 = 0x2a8;
  if ((*pcVar8 == '\0' && *pcVar9 == '\0') && (*DAT_0001c804 != '\0')) {
    bVar1 = *DAT_0001c810;
    bVar2 = bVar1 | *DAT_0001c80c | *DAT_0001c808 | *pbVar10;
    bVar20 = bVar2 == 0;
    if (bVar20) {
      bVar2 = *DAT_0001c800;
      bVar1 = *DAT_0001c814;
    }
    if (!bVar20 || (bVar1 != 0 || bVar2 != 0)) goto LAB_0001bdc4;
    if (uVar16 != 0) goto LAB_0001bed2;
  }
  else {
LAB_0001bdc4:
    *(undefined1 *)(iVar15 + 1) = 0;
    *pcVar8 = '\0';
    *pbVar10 = 0;
    pcVar8 = DAT_0001c7f8;
    *DAT_0001c808 = 0;
    *DAT_0001c80c = 0;
    *DAT_0001c810 = 0;
    *DAT_0001c814 = 0;
    if (*pcVar8 != '\0') {
      *DAT_0001c7f8 = '\0';
      *(undefined2 *)(DAT_0001c818 + *(char *)(iVar15 + 5) * 2) = 500;
      *(undefined2 *)(iVar7 + *(char *)(iVar15 + 5) * 2) = 0;
      *(undefined2 *)(DAT_0001c81c + *(char *)(iVar15 + 5) * 2) = 0;
      *(undefined2 *)(iVar6 + *(char *)(iVar15 + 5) * 2) = 0xffff;
      *(undefined2 *)(iVar14 + *(char *)(iVar15 + 5) * 2) = 0;
    }
    if (*pbVar11 != 0) {
      *pbVar11 = 0;
      Job_ResetAllChannels();
    }
    if (*DAT_0001c804 == '\0') {
      for (uVar13 = 0; uVar13 < uVar16; uVar13 = uVar13 + 1) {
        *(undefined1 *)(iVar5 + uVar13) = 0;
        *(undefined1 *)(iVar5 + uVar13 + 0xac) = 0;
      }
      uVar16 = 0;
      do {
        *(undefined2 *)(uVar18 + (short)*(char *)(*piVar17 + 6) * 0x2a8 + uVar16 * 2) = 0;
        uVar16 = uVar16 + 1;
      } while (uVar16 < 0x154);
      return;
    }
    Ui_DrawDetailGrid_frag_0001c1a4();
    iVar14 = Ui_DrawDetailGrid_frag_0001c190();
    Ui_DrawDetailGrid_frag_0001cb76(iVar14,*(undefined4 *)(iVar14 + 0x68));
    Ui_DrawDetailGrid_frag_0001c1a4();
    local_36 = local_32;
    iVar14 = Ui_DrawDetailGrid_frag_0001c190();
    Ui_DrawDetailGrid_frag_0001cb76(iVar14,*(undefined4 *)(iVar14 + 0x68));
    Ui_DrawDetailGrid_frag_0001c1a4();
    nop_0001c198();
    nop_0001c184();
    Ui_DrawDetailGrid_frag_0001c190();
    Ui_DrawDetailGrid_frag_0001cb74();
    if (uVar16 != 0) {
      __aeabi_memclr(iVar5,uVar16);
LAB_0001bed2:
      __aeabi_memclr(iVar5 + 0xac,uVar16);
    }
  }
  Ui_FirstSelectedChannel();
  iVar14 = Ui_DrawDetailGrid_frag_0001c174();
  if (iVar14 == 5) {
LAB_0001bf24:
    uVar13 = (uint)*(ushort *)(iVar7 + *(char *)(*piVar17 + 5) * 2);
    cVar21 = uVar13 <= uVar16;
    if (uVar16 < uVar13) {
      uVar13 = 0;
      while (uVar13 < uVar16) {
        nop_0001c156();
        Ui_DrawDetailGrid_frag_0001c140();
        uVar13 = extraout_r3;
      }
    }
    else {
      while (nop_0001c134(), cVar21 == '\0') {
        nop_0001c148();
        cVar21 = extraout_r1 <= extraout_r12;
        Ui_DrawDetailGrid_frag_0001c140();
      }
    }
  }
  else {
    Ui_FirstSelectedChannel();
    iVar14 = Ui_DrawDetailGrid_frag_0001c174();
    if (iVar14 == 6) goto LAB_0001bf24;
    Ui_FirstSelectedChannel();
    iVar14 = Ui_DrawDetailGrid_frag_0001c174();
    if (iVar14 == 0xd) goto LAB_0001bf24;
    Ui_FirstSelectedChannel();
    iVar14 = Ui_DrawDetailGrid_frag_0001c174();
    if (iVar14 == 0xe) goto LAB_0001bf24;
    Ui_FirstSelectedChannel();
    iVar14 = Ui_DrawDetailGrid_frag_0001c174();
    if (iVar14 == 0xf) goto LAB_0001bf24;
    Ui_FirstSelectedChannel();
    iVar14 = Ui_DrawDetailGrid_frag_0001c174();
    if (iVar14 == 0x10) goto LAB_0001bf24;
    uVar13 = (uint)*(ushort *)(iVar7 + *(char *)(*piVar17 + 5) * 2);
    cVar21 = uVar13 <= uVar16;
    if (uVar16 < uVar13) {
      uVar13 = 0;
      while (uVar13 < uVar16) {
        nop_0001c156();
        Ui_DrawDetailGrid_frag_0001c140();
        uVar13 = extraout_r3_00;
      }
    }
    else {
      while (nop_0001c134(), cVar21 == '\0') {
        nop_0001c148();
        cVar21 = extraout_r12_00 <= extraout_r1_00;
        Ui_DrawDetailGrid_frag_0001c140();
      }
    }
  }
  iVar14 = (int)param_2;
  bVar20 = 0xc < iVar14 - 3U;
  switch(iVar14) {
  case 3:
  case 0xf:
    piVar17 = DAT_0001caa4;
    break;
  case 4:
  case 0x10:
    piVar17 = DAT_0001caac;
    break;
  case 5:
  case 6:
    piVar17 = DAT_0001cab0;
    break;
  case 7:
  case 8:
  case 9:
  case 10:
    goto switchD_0001c02a_caseD_7;
  case 0xb:
  case 0xc:
    piVar17 = DAT_0001cab4;
    break;
  case 0xd:
  case 0xe:
    piVar17 = DAT_0001cab8;
    break;
  default:
    goto switchD_0001c02a_default;
  }
  bVar20 = 0xc < iVar14 - 3U;
  switch(iVar14) {
  case 3:
  case 0xf:
    uVar19 = DAT_0001caa8;
    break;
  case 4:
  case 0x10:
    uVar19 = DAT_0001cabc;
    break;
  case 5:
  case 6:
    uVar19 = DAT_0001cac0;
    break;
  case 7:
  case 8:
  case 9:
  case 10:
    goto switchD_0001c02a_caseD_7;
  case 0xb:
  case 0xc:
    uVar19 = DAT_0001cac4;
    break;
  case 0xd:
  case 0xe:
    uVar19 = DAT_0001ce44;
    break;
  default:
    goto switchD_0001c02a_default;
  }
  Ui_DrawDetailGrid_frag_0001c1a4();
  nop_0001c198();
  uVar18 = 0;
  nop_0001c184();
  while( true ) {
    bVar20 = uVar16 <= uVar18;
switchD_0001c02a_default:
    if (bVar20) break;
    iVar14 = iVar5 + uVar18;
    if (*(byte *)(iVar14 + 0xac) != *(byte *)(iVar5 + uVar18)) {
      if (0x4b < *(byte *)(iVar14 + 0xac)) {
        *(undefined1 *)(iVar14 + 0xac) = 0x4b;
      }
      *(undefined1 *)(iVar5 + uVar18) = *(undefined1 *)(iVar14 + 0xac);
      iVar14 = Ui_DrawDetailGrid_frag_0001c190();
      GUI_SetColor(*(undefined4 *)(iVar14 + 0x5c));
      GUI_DrawHLine(uVar18 + (int)local_38,(int)local_36,
                    (int)local_32 - (uint)*(byte *)(iVar5 + uVar18));
      if ((int)((int)local_32 - (uint)*(byte *)(iVar5 + uVar18)) < local_32 + -2) {
        GUI_SetColor(piVar17);
        iVar14 = (int)local_32 - (uint)*(byte *)(iVar5 + uVar18);
        GUI_DrawHLine(uVar18 + (int)local_38,iVar14,iVar14 + 2);
        GUI_SetColor(uVar19);
        iVar14 = ((int)local_32 - (uint)*(byte *)(iVar5 + uVar18)) + 3;
      }
      else {
        GUI_SetColor(piVar17);
        iVar14 = (int)local_32 - (uint)*(byte *)(iVar5 + uVar18);
      }
      GUI_DrawHLine(uVar18 + (int)local_38,iVar14);
    }
    uVar18 = uVar18 + 1;
  }
switchD_0001c02a_caseD_7:
  return;
}

// ===== 0001c134 nop_0001c134

/* compiler fragment; callers: Ui_DrawDetailGrid */

void nop_0001c134(void)

{
  return;
}

// ===== 0001c140 Ui_DrawDetailGrid_frag_0001c140

/* compiler fragment; callers: Ui_DrawDetailGrid */

void Ui_DrawDetailGrid_frag_0001c140(void)

{
  int unaff_r6;
  undefined1 in_r12;
  
  *(undefined1 *)(unaff_r6 + 0xac) = in_r12;
  return;
}

// ===== 0001c148 nop_0001c148

/* compiler fragment; callers: Ui_DrawDetailGrid */

void nop_0001c148(void)

{
  return;
}

// ===== 0001c156 nop_0001c156

/* compiler fragment; callers: Ui_DrawDetailGrid */

void nop_0001c156(void)

{
  return;
}

// ===== 0001c174 Ui_DrawDetailGrid_frag_0001c174

/* compiler fragment; callers: Ui_DrawDetailGrid */

undefined1 Ui_DrawDetailGrid_frag_0001c174(int param_1)

{
  return *(undefined1 *)(param_1 * 0x28 + DAT_0001ce5c + 0x231);
}

// ===== 0001c184 nop_0001c184

/* compiler fragment; callers: Ui_DrawDetailGrid */

void nop_0001c184(void)

{
  return;
}

// ===== 0001c190 Ui_DrawDetailGrid_frag_0001c190

/* compiler fragment; callers: Ui_DrawDetailGrid */

undefined4 Ui_DrawDetailGrid_frag_0001c190(void)

{
  return *DAT_0001ce60;
}

// ===== 0001c198 nop_0001c198

/* compiler fragment; callers: Ui_DrawDetailGrid */

void nop_0001c198(void)

{
  return;
}

// ===== 0001c1a4 Ui_DrawDetailGrid_frag_0001c1a4

/* compiler fragment; callers: Ui_DrawDetailGrid */

void Ui_DrawDetailGrid_frag_0001c1a4(void)

{
  memcpy();
  return;
}

// ===== 0001c63c Ui_FmtTimeHMS

/* strings 1.00 from 0x080142aa */

undefined4 Ui_FmtTimeHMS(void)

{
  undefined4 uVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *unaff_r5;
  bool bVar6;
  undefined8 uVar7;
  undefined4 in_stack_ffffffe8;
  
  Ui_frag_0001c76e();
  uVar7 = nop_0001c760();
  pbVar2 = (byte *)uVar7;
  uVar3 = *(uint *)((int)((ulonglong)uVar7 >> 0x20) + 0x104);
  uVar5 = uVar3 / 1000;
  uVar4 = (uint)*pbVar2;
  bVar6 = uVar4 == 0;
  if (bVar6) {
    uVar4 = *(uint *)(pbVar2 + 0x24) / 1000;
  }
  if (bVar6 && uVar4 == uVar5) {
    return in_stack_ffffffe8;
  }
  *(uint *)(pbVar2 + 0x24) = uVar3;
  uVar1 = DAT_0001ce64;
  sprintf(DAT_0001ce64,s__02d__02d__02d_0001d1dc,uVar5 / 0xe10 & 0xff,(uVar5 % 0xe10) / 0x3c,
          (uVar5 % 0xe10) % 0x3c);
  uVar1 = Detail_frag_0001bd02(*(undefined1 *)*unaff_r5,uVar1);
  return uVar1;
}

// ===== 0001c6b4 Ui_FmtMinutesPercent

/* strings 1.00 from 0x08014300 */

undefined4 Ui_FmtMinutesPercent(void)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  undefined4 *unaff_r5;
  bool bVar7;
  bool bVar8;
  undefined8 uVar9;
  undefined4 in_stack_ffffffe0;
  
  Ui_frag_0001c76e();
  uVar9 = nop_0001c760();
  uVar4 = DAT_0001ce64;
  iVar5 = (int)((ulonglong)uVar9 >> 0x20);
  pcVar2 = (char *)uVar9;
  if (*pcVar2 == '\0') {
    uVar3 = *(uint *)(pcVar2 + 0x18) / 1000;
    uVar6 = *(uint *)(iVar5 + 0xf8) / 1000;
    bVar7 = uVar3 == uVar6;
    if (bVar7) {
      uVar3 = (uint)pcVar2[0x29];
      uVar6 = (uint)*(char *)(iVar5 + 0x109);
    }
    bVar8 = bVar7 && uVar3 == uVar6;
    if (bVar7 && uVar3 == uVar6) {
      bVar8 = pcVar2[0x2a] == *(char *)(iVar5 + 0x10a);
    }
    if (bVar8) {
      return in_stack_ffffffe0;
    }
  }
  cVar1 = *(char *)(iVar5 + 0x109);
  pcVar2[0x29] = cVar1;
  uVar3 = *(uint *)(iVar5 + 0xf8);
  *(uint *)(pcVar2 + 0x18) = uVar3;
  pcVar2[0x2a] = *(char *)(iVar5 + 0x10a);
  uVar6 = (uVar3 + 500) / 1000;
  if (uVar3 == 0) {
    sprintf(uVar4,&DAT_0001d1ec,(int)cVar1);
  }
  else {
    if (9999 < uVar6) {
      uVar6 = 9999;
    }
    sprintf(uVar4,s__dm_s____d_s_0001d1f4,uVar6,&DAT_0001c7dc,(int)cVar1,&DAT_0001c7d8);
  }
  uVar4 = Detail_frag_0001bd02(*(undefined1 *)*unaff_r5,uVar4);
  return uVar4;
}

// ===== 0001c760 nop_0001c760

/* compiler fragment; callers: Ui_FmtMinutesPercent,Ui_FmtTimeHMS */

void nop_0001c760(void)

{
  return;
}

// ===== 0001c76e Ui_frag_0001c76e

/* compiler fragment; callers: Ui_FmtMinutesPercent,Ui_FmtTimeHMS */

undefined8 Ui_frag_0001c76e(void)

{
  return CONCAT44(DAT_0001d0a0,*DAT_0001c7cc);
}

// ===== 0001cb74 Ui_DrawDetailGrid_frag_0001cb74

/* compiler fragment; callers: Ui_DrawDetailGrid */

void Ui_DrawDetailGrid_frag_0001cb74(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 0001cb76 Ui_DrawDetailGrid_frag_0001cb76

/* compiler fragment; callers: Ui_DrawDetailGrid */

void Ui_DrawDetailGrid_frag_0001cb76(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 0001e110 Ui_OpenMenu

/* exact 1.00 from 0x08017008 */

void Ui_OpenMenu(undefined1 param_1,undefined1 param_2)

{
  undefined1 *puVar1;
  
  Gui_ShowScreen(0x10,param_1);
  puVar1 = DAT_0001e1f0;
  *DAT_0001e1f0 = param_2;
  *(undefined4 *)(puVar1 + 8) = 0;
  return;
}

// ===== 00020654 Ui_frag_00020654

/* compiler fragment; callers: Backlight_IdleTimeout,Ui_MainWin_Callback */

void Ui_frag_00020654(void)

{
  Backlight_SetDuty(0x2a);
  return;
}

