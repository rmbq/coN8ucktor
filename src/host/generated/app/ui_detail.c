/*
 * app/ui_detail.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001bd02 Detail_frag_0001bd02

/* compiler fragment; callers:
   Detail_DrawEnergyAuto,Detail_DrawEnergyPair,Detail_DrawVoltageRise,Ui_FmtMinutesPercent */

void Detail_frag_0001bd02(int param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == 0) {
    Text_DrawAligned(param_2,param_3,0xc);
    return;
  }
  Text_DrawInRect(param_2,param_3,0xc);
  return;
}

// ===== 0001c1ae Detail_DrawState

void Detail_DrawState(undefined4 param_1)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  byte *pbVar4;
  uint uVar5;
  bool bVar6;
  
  puVar2 = DAT_0001c7cc;
  pbVar4 = (byte *)*DAT_0001c7cc;
  uVar5 = (uint)*pbVar4;
  bVar1 = *(byte *)(DAT_0001c7d0 + (short)(char)pbVar4[5] * 0xc + 1);
  bVar6 = uVar5 == 0;
  if (bVar6) {
    uVar5 = (uint)(char)pbVar4[4];
  }
  if (bVar6 && uVar5 == (int)(char)bVar1) {
    return;
  }
  pbVar4[1] = 1;
  pbVar4[4] = bVar1;
  uVar3 = DAT_0001ce64;
  if ((int)(char)bVar1 == 0) {
    sprintf(DAT_0001ce64,&DAT_0001c518);
  }
  else {
    Ui_FmtBatteryType(DAT_0001ce64);
  }
  Detail_frag_0001bd02(*(undefined1 *)*puVar2,uVar3,param_1);
  return;
}

// ===== 0001c224 Detail_frag_0001c224

/* compiler fragment; callers: Detail_DrawChemistry,Detail_DrawEnergyPower */

int Detail_frag_0001c224(void)

{
  return DAT_0001ce5c + (short)*(char *)(*DAT_0001c7cc + 5) * 0x24;
}

// ===== 0001c22e Detail_DrawEnergy_frag_0001c22e

/* compiler fragment; callers: Detail_DrawEnergy */

int Detail_DrawEnergy_frag_0001c22e(undefined4 param_1,int param_2)

{
  return DAT_0001ce5c + (short)*(char *)(param_2 + 5) * 0x24;
}

// ===== 0001c26a Detail_DrawEnergyAuto

void Detail_DrawEnergyAuto(void)

{
  int iVar1;
  undefined8 uVar2;
  
  uVar2 = Detail_GetChannel();
  iVar1 = (int)((ulonglong)uVar2 >> 0x20);
  if ((int)uVar2 == 1) {
    Detail_frag_0001c2b6();
  }
  else {
    Detail_frag_0001c2ac((int)uVar2,iVar1,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(iVar1 + 0x14));
  }
  Detail_frag_0001c34c();
  Detail_frag_0001bd02();
  return;
}

// ===== 0001c2ac Detail_frag_0001c2ac

/* compiler fragment; callers: Detail_DrawDischargeEnergy,Detail_DrawEnergyAuto */

void Detail_frag_0001c2ac(void)

{
  sprintf();
  return;
}

// ===== 0001c2b6 Detail_frag_0001c2b6

/* compiler fragment; callers: Detail_DrawDischargeEnergy,Detail_DrawEnergyAuto */

void Detail_frag_0001c2b6(void)

{
  sprintf();
  return;
}

// ===== 0001c2c8 Detail_GetChannel

undefined8 Detail_GetChannel(void)

{
  return CONCAT44(DAT_0001cfc0 + *(char *)(*DAT_0001c7cc + 5) * 0x20,
                  (uint)*(byte *)((short)*(char *)(*DAT_0001c7cc + 5) * 0xc + DAT_0001c7d0 + 8));
}

// ===== 0001c2f0 Detail_DrawChargeEnergy

void Detail_DrawChargeEnergy(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int extraout_r2;
  
  iVar3 = DAT_0001cfc0;
  iVar2 = DAT_0001ce64;
  piVar1 = DAT_0001c7cc;
  iVar4 = Detail_frag_0001c3cc(param_1,param_2,DAT_0001c7d0);
  iVar5 = iVar3 + iVar4 * 0x20;
  if (*(char *)((short)iVar4 * 0xc + extraout_r2 + 8) == '\x01') {
    uVar6 = *(undefined4 *)(iVar5 + 0x1c);
    iVar4 = iVar2;
  }
  else {
    iVar5 = Ui_FmtMinutes(iVar2,*(undefined4 *)(iVar5 + 0x10));
    iVar4 = sprintf(iVar2 + iVar5,&DAT_0001c638);
    iVar4 = iVar2 + iVar5 + iVar4;
    uVar6 = *(undefined4 *)(iVar3 + *(char *)(*piVar1 + 5) * 0x20 + 0x1c);
  }
  Ui_FmtMinutes(iVar4,uVar6);
  uVar6 = Detail_frag_0001c34c();
  Detail_frag_0001bd02(uVar6,iVar2);
  return;
}

// ===== 0001c34c Detail_frag_0001c34c

/* compiler fragment; callers: Detail_DrawChargeEnergy,Detail_DrawEnergyAuto,Detail_DrawVoltageRise
    */

undefined1 Detail_frag_0001c34c(void)

{
  int *unaff_r5;
  
  return *(undefined1 *)(*unaff_r5 + 1);
}

// ===== 0001c354 Detail_DrawEnergyPair

/* strings 1.00 from 0x08014b6c */

void Detail_DrawEnergyPair(undefined4 param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  uVar2 = DAT_0001ce64;
  piVar1 = DAT_0001c7cc;
  iVar3 = DAT_0001cfc0 + *(char *)(*DAT_0001c7cc + 5) * 0x20;
  sprintf(DAT_0001ce64,s__dmWh____dmWh_0001c38c,*(undefined4 *)(iVar3 + 0xc),
          *(undefined4 *)(iVar3 + 8));
  Detail_frag_0001bd02(*(undefined1 *)(*piVar1 + 1),uVar2,param_1);
  return;
}

// ===== 0001c3c8 Detail_frag_0001c3c8

/* compiler fragment; callers: Detail_DrawCapacityPair,Detail_DrawEnergyPair */

int Detail_frag_0001c3c8(void)

{
  int *unaff_r5;
  
  return (int)*(char *)(*unaff_r5 + 5);
}

// ===== 0001c3cc Detail_frag_0001c3cc

/* compiler fragment; callers: Detail_DrawChargeEnergy,Detail_DrawVoltageRise */

int Detail_frag_0001c3cc(void)

{
  int *unaff_r5;
  
  return (int)*(char *)(*unaff_r5 + 5);
}

// ===== 0001c3d6 Detail_DrawVoltageRise

/* strings 1.00 from 0x08014c04 */

void Detail_DrawVoltageRise(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  undefined8 uVar6;
  
  iVar2 = DAT_0001ce64;
  uVar6 = Detail_frag_0001c3cc(param_1,DAT_0001ce5c);
  iVar5 = (int)((ulonglong)uVar6 >> 0x20);
  cVar1 = *(char *)(iVar5 + (int)uVar6 + 0xc0);
  if (cVar1 != '\x04') {
    if (cVar1 == '\x03') {
      uVar3 = 0x1a;
    }
    else {
      if (cVar1 != '\x06') {
        uVar4 = (*(int *)(iVar5 + (int)uVar6 * 4 + 0x70) + 5U) / 10;
        iVar5 = sprintf(iVar2,s__d__02dV_0001c46c,uVar4 / 100,uVar4 % 100);
        if (cVar1 == '\x02') {
          sprintf(iVar5 + iVar2,s_____sV_0001c478,&DAT_0001c75c);
        }
        else if (cVar1 == '\x05') {
          sprintf(iVar5 + iVar2,s___NoRise_0001c480);
        }
        uVar3 = Detail_frag_0001c34c();
        Detail_frag_0001bd02(uVar3,iVar2);
        goto LAB_0001c45e;
      }
      uVar3 = 0x18;
    }
    uVar3 = Lang_GetString(uVar3);
    sprintf(iVar2,&DAT_0001c6ac,uVar3);
  }
LAB_0001c45e:
  uVar3 = Detail_frag_0001c34c();
  Detail_frag_0001bd02(uVar3,iVar2);
  return;
}

// ===== 0001c5a4 Detail_DrawMode

/* fuzzy 0.92 from 0x08014ea0 */

void Detail_DrawMode(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  
  iVar2 = DAT_0001ce5c;
  puVar1 = DAT_0001c7cc;
  pcVar4 = (char *)*DAT_0001c7cc;
  if ((*pcVar4 == '\0') && (pcVar4[8] == *(char *)((short)pcVar4[5] * 0x24 + DAT_0001ce5c + 0xe8)))
  {
    return;
  }
  pcVar4[1] = '\x01';
  uVar3 = DAT_0001ce64;
  pcVar4[8] = *(char *)((short)pcVar4[5] * 0x24 + iVar2 + 0xe8);
  Ui_FmtChannelState(uVar3);
  if (*(char *)*puVar1 == '\0') {
    Text_DrawAligned(uVar3,param_1,0xd);
    return;
  }
  Text_DrawInRect(uVar3,param_1,0xd);
  return;
}

// ===== 0001c60e Detail_DrawCapacity

void Detail_DrawCapacity(void)

{
  undefined4 uVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *unaff_r5;
  bool bVar5;
  undefined8 uVar6;
  
  uVar6 = nop_0001c7b4();
  pbVar2 = (byte *)uVar6;
  uVar4 = (uint)*pbVar2;
  uVar3 = *(uint *)((int)((ulonglong)uVar6 >> 0x20) + 0xfc);
  bVar5 = uVar4 == 0;
  if (bVar5) {
    uVar4 = *(uint *)(pbVar2 + 0x1c);
  }
  if (bVar5 && uVar4 == uVar3) {
    return;
  }
  *(uint *)(pbVar2 + 0x1c) = uVar3;
  uVar1 = DAT_0001ce64;
  Ui_FmtCapacity(DAT_0001ce64);
  Detail_frag_0001bd02(*(undefined1 *)*unaff_r5,uVar1);
  return;
}

// ===== 0001c77a Detail_DrawElapsed

void Detail_DrawElapsed(void)

{
  undefined4 uVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  uint extraout_r3;
  uint uVar5;
  undefined4 *unaff_r5;
  bool bVar6;
  bool bVar7;
  undefined8 uVar8;
  
  uVar8 = nop_0001c7b4();
  uVar1 = DAT_0001ce64;
  iVar3 = (int)((ulonglong)uVar8 >> 0x20);
  pbVar2 = (byte *)uVar8;
  uVar4 = (uint)*pbVar2;
  bVar6 = uVar4 == 0;
  uVar5 = extraout_r3;
  if (bVar6) {
    uVar4 = *(uint *)(pbVar2 + 0xc);
    uVar5 = *(uint *)(iVar3 + 0xec);
  }
  bVar7 = bVar6 && uVar4 == uVar5;
  if (bVar6 && uVar4 == uVar5) {
    bVar7 = *(int *)(pbVar2 + 0x10) == *(int *)(iVar3 + 0xf0);
  }
  if (bVar7) {
    return;
  }
  *(uint *)(pbVar2 + 0xc) = *(uint *)(iVar3 + 0xec);
  *(undefined4 *)(pbVar2 + 0x10) = *(undefined4 *)(iVar3 + 0xf0);
  Ui_FmtVoltCurrent(uVar1);
  Detail_frag_0001bd02(*(undefined1 *)*unaff_r5,uVar1);
  return;
}

// ===== 0001c7b4 nop_0001c7b4

/* compiler fragment; callers: Detail_DrawCapacity,Detail_DrawElapsed */

void nop_0001c7b4(void)

{
  return;
}

// ===== 0001c820 Detail_Paint

undefined8 Detail_Paint(void)

{
  ushort uVar1;
  ushort uVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 *puVar6;
  int extraout_r1;
  int *unaff_r4;
  int *unaff_r5;
  int unaff_r6;
  ushort *unaff_r9;
  char cVar7;
  char cVar8;
  ushort local_30;
  short local_2e;
  ushort local_2c;
  
  pcVar3 = (char *)Detail_frag_0001ce48();
  if (*pcVar3 != '\0') {
    Detail_frag_0001d088();
    Detail_frag_0001cb72();
    GUI_SetColor(*(undefined4 *)(*unaff_r5 + 100));
    Detail_frag_0001ce9c();
    Detail_frag_0001ce94();
    Detail_frag_0001ce8c();
    Detail_frag_0001d08c();
    uVar1 = *unaff_r9;
    local_30 = local_30 + 0xf;
    nop_0001d0b2((uint)local_30 + (uint)uVar1 + -1);
    Ui_BuildGradient();
    Detail_frag_0001d082();
    uVar4 = Detail_frag_0001cfa2();
    Detail_frag_0001d082(uVar4,DAT_0001d194,0xc);
    nop_0001cecc(0x96);
    nop_0001d0b2(uVar1 + 0x95);
    Ui_BuildGradient(DAT_0001d198);
    Detail_frag_0001d07e();
    Detail_frag_0001cfc4();
    nop_0001ce3e();
    Detail_frag_0001d082();
  }
  GUI_SetColor(0);
  Detail_frag_0001ce8e(*unaff_r5);
  Detail_frag_0001ce2c();
  Detail_frag_0001d08c();
  nop_0001cade((ushort)(local_30 + 10) + 0x82);
  Detail_DrawState();
  Detail_frag_0001d08c();
  nop_0001cade(local_2c - 10);
  Detail_DrawMode();
  Detail_frag_0001ce94();
  Detail_frag_0001ce8c();
  Detail_frag_0001ce2c();
  Detail_frag_0001d08c();
  uVar1 = unaff_r9[1];
  uVar2 = uVar1 + 0x27;
  nop_0001d0a8();
  Detail_DrawCapacity();
  nop_0001cac8();
  Ui_FmtTimeHMS();
  nop_0001cecc(0xaf);
  nop_0001d0a4(0x140);
  Detail_DrawElapsed();
  nop_0001cac8();
  Ui_FmtMinutesPercent();
  cVar7 = *(char *)(*unaff_r4 + 2) == '\0';
  if ((bool)cVar7) {
    if (*(char *)(*unaff_r4 + 1) != '\0') {
      Detail_frag_0001d08c();
      Detail_Paint_frag_0001cb62();
    }
    Detail_frag_0001d08c();
    nop_0001cfee();
    local_2e = local_2e + 100;
    Detail_frag_0001ced6(uVar2 - 0x14);
    goto LAB_0001caa0;
  }
  nop_0001d092();
  if (cVar7 == '\0') {
    Detail_frag_0001d08c();
    Detail_Paint_frag_0001cb62();
    Detail_frag_0001d08c();
    nop_0001d004();
    cVar7 = '\0';
    local_2e = 0x6e;
    Detail_frag_0001cebe(uVar1 + 0x6d);
    nop_0001ce3e();
    Detail_frag_0001d082();
    nop_0001ce32();
    if (cVar7 == '\0') {
      if ((extraout_r1 != 4 && extraout_r1 != 5) && (extraout_r1 != 7 && extraout_r1 != 9)) {
        if (extraout_r1 == 10) goto LAB_0001c9b0;
        if (extraout_r1 != 0xc) goto LAB_0001c9ce;
      }
    }
    else {
      iVar5 = Detail_frag_0001ce68();
      if (iVar5 == 0) {
LAB_0001c9b0:
        unaff_r6 = 1;
      }
    }
    Detail_frag_0001cfa2();
    Detail_frag_0001d07e();
    if (unaff_r6 != 0) {
      Detail_frag_0001cfc4();
      Detail_frag_0001d082();
    }
  }
LAB_0001c9ce:
  cVar7 = *(char *)(*unaff_r4 + 8);
  cVar8 = cVar7 == '\x03';
  if ((bool)cVar8) {
    Detail_frag_0001d08c();
    Detail_DrawEnergyPower();
    Detail_DrawVoltCurrent();
    Detail_frag_0001ce78();
    if (cVar8 != '\0') {
      Detail_DrawChemistry();
    }
    goto LAB_0001caa0;
  }
  if (cVar7 == '\x04') {
    Detail_frag_0001d08c();
    Detail_DrawEnergy();
    Detail_frag_0001cf56();
    goto LAB_0001caa0;
  }
  if (cVar7 == '\x05') {
LAB_0001ca0e:
    Detail_frag_0001d08c();
    Detail_DrawEnergyPower();
    Detail_DrawVoltCurrent();
  }
  else {
    if (cVar7 != '\x06') {
      if (cVar7 == '\a') goto LAB_0001ca0e;
      if (cVar7 != '\b') {
        if (cVar7 == '\t') {
          Detail_frag_0001d08c();
          Detail_DrawEnergyPower();
          Detail_DrawCapacityPair();
        }
        else if (cVar7 == '\n') {
          Detail_frag_0001d08c();
          nop_0001caec();
          Detail_DrawEnergyAuto();
          Detail_DrawDischargeEnergy();
          Detail_frag_0001cf0e();
        }
        else if (cVar7 == '\v') {
          Detail_frag_0001d08c();
          Detail_DrawEnergyPower();
        }
        else if (cVar7 == '\f') {
          Detail_frag_0001d08c();
          nop_0001caec();
          Detail_DrawEnergyPair();
          Detail_DrawEnergyPair();
        }
        goto LAB_0001caa0;
      }
    }
    Detail_frag_0001d08c();
    Detail_DrawEnergy();
  }
LAB_0001caa0:
  puVar6 = (undefined1 *)*unaff_r4;
  puVar6[1] = 0;
  *puVar6 = 0;
  return CONCAT26(uVar2,CONCAT24(0x82,CONCAT22(local_2e,200)));
}

// ===== 0001cac8 nop_0001cac8

/* compiler fragment; callers: Detail_Paint */

void nop_0001cac8(void)

{
  return;
}

// ===== 0001cade nop_0001cade

/* compiler fragment; callers: Detail_Paint */

void nop_0001cade(void)

{
  return;
}

// ===== 0001caec nop_0001caec

/* compiler fragment; callers: Detail_Paint */

void nop_0001caec(void)

{
  return;
}

// ===== 0001cb12 Detail_DrawEnergy

void Detail_DrawEnergy(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  short unaff_r7;
  undefined2 uStack00000002;
  short sStack00000006;
  
  uVar2 = DAT_0001ce64;
  piVar1 = DAT_0001c7cc;
  uStack00000002 = 0x6e;
  sStack00000006 = unaff_r7 + 0x6d;
  iVar3 = Detail_DrawEnergy_frag_0001c22e();
  sprintf(uVar2,s__dmWh_0001c2c0,*(undefined4 *)(iVar3 + 0x100));
  Detail_frag_0001bd02(*(undefined1 *)(*piVar1 + 1),uVar2);
  return;
}

// ===== 0001cb30 Detail_PaintCycle_frag_0001cb30

/* compiler fragment; callers: Detail_PaintCycle */

void Detail_PaintCycle_frag_0001cb30(undefined2 param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 uStack00000006;
  
  uVar2 = DAT_0001ce64;
  piVar1 = DAT_0001c7cc;
  uStack00000006 = param_1;
  iVar3 = Detail_DrawEnergy_frag_0001c22e();
  sprintf(uVar2,s__dmWh_0001c2c0,*(undefined4 *)(iVar3 + 0x100));
  Detail_frag_0001bd02(*(undefined1 *)(*piVar1 + 1),uVar2);
  return;
}

// ===== 0001cb3a Detail_DrawEnergyPower

void Detail_DrawEnergyPower(void)

{
  int *unaff_r5;
  short unaff_r7;
  undefined2 uStack00000002;
  short sStack00000006;
  
  uStack00000002 = 0x6e;
  sStack00000006 = unaff_r7 + 0x6d;
  Detail_frag_0001c224();
  sprintf();
  Detail_frag_0001bd02(*(undefined1 *)(*unaff_r5 + 1));
  return;
}

// ===== 0001cb58 Detail_PaintCycle_frag_0001cb58

/* compiler fragment; callers: Detail_PaintCycle */

void Detail_PaintCycle_frag_0001cb58(undefined2 param_1)

{
  int *unaff_r5;
  undefined2 uStack00000006;
  
  uStack00000006 = param_1;
  Detail_frag_0001c224();
  sprintf();
  Detail_frag_0001bd02(*(undefined1 *)(*unaff_r5 + 1));
  return;
}

// ===== 0001cb62 Detail_Paint_frag_0001cb62

/* compiler fragment; callers: Detail_Paint */

void Detail_Paint_frag_0001cb62(void)

{
  undefined2 uStack00000002;
  
  uStack00000002 = 100;
  GUI_DrawWithColor();
  return;
}

// ===== 0001cb6e Detail_PaintCycle_frag_0001cb6e

/* compiler fragment; callers: Detail_PaintCycle */

void Detail_PaintCycle_frag_0001cb6e(undefined2 param_1)

{
  undefined2 uStack00000002;
  
  uStack00000002 = param_1;
  GUI_DrawWithColor();
  return;
}

// ===== 0001cb72 Detail_frag_0001cb72

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001cb72(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 0001cb7c Detail_PaintCycle

undefined8 Detail_PaintCycle(void)

{
  ushort uVar1;
  ushort uVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 *puVar6;
  int extraout_r1;
  int *unaff_r4;
  int *unaff_r5;
  int unaff_r6;
  ushort *unaff_r9;
  char cVar7;
  char cVar8;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  pcVar3 = (char *)Detail_frag_0001ce48();
  if (*pcVar3 != '\0') {
    Detail_frag_0001d088();
    Detail_frag_0001cb72();
    GUI_SetColor(*(undefined4 *)(*unaff_r5 + 100));
    Detail_frag_0001ce9c();
    Detail_frag_0001ce94();
    Detail_frag_0001ce8c();
    Detail_frag_0001d08c();
    local_30 = 0xf;
    uVar1 = *unaff_r9;
    uVar2 = unaff_r9[1];
    local_2c = uVar1 + 0xe;
    local_2a = uVar2 + 0x27;
    local_2e = 0x28;
    Ui_BuildGradient();
    Detail_frag_0001d082();
    local_2e = local_2e + 0x1e;
    local_2a = uVar2 + local_2e + -1;
    Ui_BuildGradient(DAT_0001d198,*(undefined4 *)(*unaff_r5 + 0x5c));
    Detail_frag_0001d07e();
    Detail_frag_0001cfc4();
    nop_0001ce3e();
    Detail_frag_0001d082();
    nop_0001cecc(0xa5);
    nop_0001d0b2(uVar1 + 0xa4);
    uVar4 = Ui_BuildGradient(DAT_0001d1a0);
    Detail_frag_0001d082(uVar4,DAT_0001d194,0xc);
  }
  GUI_SetColor(0);
  Detail_frag_0001ce8e(*unaff_r5);
  Detail_frag_0001ce2c();
  nop_0001ceb2(10);
  nop_0001cee6();
  Detail_DrawState();
  Detail_frag_0001d08c();
  local_30 = local_2c + -0xaa;
  local_2c = local_2c + -10;
  nop_0001cee6();
  Detail_DrawMode();
  Detail_frag_0001ce94();
  Detail_frag_0001ce8c();
  Detail_frag_0001ce2c();
  Detail_frag_0001d08c();
  nop_0001ceb2(0x28);
  uVar1 = unaff_r9[1];
  local_2e = 0x28;
  local_2a = uVar1 + 0x27;
  Detail_DrawCapacity(&local_30);
  nop_0001cf86();
  Detail_DrawElapsed();
  nop_0001cf86();
  Ui_FmtMinutesPercent();
  nop_0001cecc(0xbe);
  nop_0001d0a4(0x136);
  Ui_FmtTimeHMS();
  cVar7 = *(char *)(*unaff_r4 + 2) == '\0';
  if ((bool)cVar7) {
    if (*(char *)(*unaff_r4 + 1) != '\0') {
      Detail_frag_0001d08c();
      Detail_PaintCycle_frag_0001cfe0();
      Detail_PaintCycle_frag_0001cb6e();
    }
    Detail_frag_0001d08c();
    nop_0001cfee();
    local_2e = 0x8c;
    Detail_frag_0001ced6(0xe1);
    goto LAB_0001ce20;
  }
  nop_0001d092();
  if (cVar7 == '\0') {
    Detail_frag_0001d08c();
    Detail_PaintCycle_frag_0001cfe0();
    Detail_PaintCycle_frag_0001cb6e();
    Detail_frag_0001d08c();
    nop_0001d004();
    cVar7 = '\0';
    local_2e = 0x96;
    Detail_frag_0001cebe(uVar1 + 0x95);
    nop_0001ce3e();
    Detail_frag_0001d082();
    nop_0001ce32();
    if (cVar7 == '\0') {
      if ((extraout_r1 != 4 && extraout_r1 != 5) && (extraout_r1 != 7 && extraout_r1 != 9)) {
        if (extraout_r1 == 10) goto LAB_0001cd1c;
        if (extraout_r1 != 0xc) goto LAB_0001cd3a;
      }
    }
    else {
      iVar5 = Detail_frag_0001ce68();
      if (iVar5 == 0) {
LAB_0001cd1c:
        unaff_r6 = 1;
      }
    }
    Detail_frag_0001cfa2();
    Detail_frag_0001d07e();
    if (unaff_r6 != 0) {
      Detail_frag_0001cfc4();
      Detail_frag_0001d082();
    }
  }
LAB_0001cd3a:
  cVar7 = *(char *)(*unaff_r4 + 8);
  cVar8 = cVar7 == '\x03';
  if ((bool)cVar8) {
    Detail_frag_0001d08c();
    Detail_PaintCycle_frag_0001d020();
    Detail_PaintCycle_frag_0001cb58();
    Detail_DrawVoltCurrent();
    Detail_frag_0001ce78();
    if (cVar8 != '\0') {
      Detail_DrawChemistry();
    }
    goto LAB_0001ce20;
  }
  if (cVar7 == '\x04') {
    Detail_frag_0001d08c();
    Detail_PaintCycle_frag_0001d020();
    Detail_PaintCycle_frag_0001cb30();
    Detail_frag_0001cf56();
    goto LAB_0001ce20;
  }
  if (cVar7 == '\x05') {
LAB_0001cd82:
    Detail_frag_0001d08c();
    Detail_PaintCycle_frag_0001d020();
    Detail_PaintCycle_frag_0001cb58();
    Detail_DrawVoltCurrent();
  }
  else {
    if (cVar7 != '\x06') {
      if (cVar7 == '\a') goto LAB_0001cd82;
      if (cVar7 != '\b') {
        if (cVar7 == '\t') {
          Detail_frag_0001d08c();
          Detail_PaintCycle_frag_0001d020();
          Detail_PaintCycle_frag_0001cb58();
          Detail_DrawCapacityPair();
        }
        else if (cVar7 == '\n') {
          Detail_frag_0001d08c();
          nop_0001d040();
          Detail_DrawEnergyAuto();
          Detail_DrawDischargeEnergy();
          Detail_frag_0001cf0e();
        }
        else if (cVar7 == '\v') {
          Detail_frag_0001d08c();
          Detail_PaintCycle_frag_0001d020();
          Detail_PaintCycle_frag_0001cb58();
        }
        else if (cVar7 == '\f') {
          Detail_frag_0001d08c();
          nop_0001d040();
          Detail_DrawEnergyPair();
          Detail_DrawEnergyPair();
        }
        goto LAB_0001ce20;
      }
    }
    Detail_frag_0001d08c();
    Detail_PaintCycle_frag_0001d020();
    Detail_PaintCycle_frag_0001cb30();
  }
LAB_0001ce20:
  puVar6 = (undefined1 *)*unaff_r4;
  puVar6[1] = 0;
  *puVar6 = 0;
  return CONCAT26(local_2a,CONCAT24(local_2c,CONCAT22(local_2e,local_30)));
}

// ===== 0001ce2c Detail_frag_0001ce2c

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001ce2c(void)

{
  undefined4 *unaff_r7;
  
  GUI_SetFont(*unaff_r7);
  return;
}

// ===== 0001ce32 nop_0001ce32

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001ce32(void)

{
  return;
}

// ===== 0001ce3e nop_0001ce3e

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001ce3e(void)

{
  return;
}

// ===== 0001ce48 Detail_frag_0001ce48

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

undefined4 Detail_frag_0001ce48(void)

{
  return *DAT_0001d1a8;
}

// ===== 0001ce68 Detail_frag_0001ce68

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

int Detail_frag_0001ce68(int param_1)

{
  short unaff_r10;
  int unaff_r11;
  
  return (int)*(char *)((int)(short)*(char *)(param_1 + 5) * (int)unaff_r10 + unaff_r11 + 1);
}

// ===== 0001ce78 Detail_frag_0001ce78

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

int Detail_frag_0001ce78(void)

{
  int *unaff_r4;
  short unaff_r10;
  int unaff_r11;
  
  return (int)*(char *)((int)(short)*(char *)(*unaff_r4 + 5) * (int)unaff_r10 + unaff_r11 + 1);
}

// ===== 0001ce8c Detail_frag_0001ce8c

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001ce8c(void)

{
  int *unaff_r5;
  
  GUI_SetBkColor(*(undefined4 *)(*unaff_r5 + 0x5c));
  return;
}

// ===== 0001ce8e Detail_frag_0001ce8e

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001ce8e(int param_1)

{
  GUI_SetBkColor(*(undefined4 *)(param_1 + 0x5c));
  return;
}

// ===== 0001ce94 Detail_frag_0001ce94

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001ce94(void)

{
  int *unaff_r5;
  
  GUI_SetColor(*(undefined4 *)(*unaff_r5 + 0x60));
  return;
}

// ===== 0001ce9c Detail_frag_0001ce9c

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001ce9c(void)

{
  short in_stack_00000000;
  short in_stack_00000004;
  
  GUI_DrawVLine(0x1e,in_stack_00000000 + 10,in_stack_00000004 + -10);
  return;
}

// ===== 0001ceb2 nop_0001ceb2

/* compiler fragment; callers: Detail_PaintCycle */

void nop_0001ceb2(void)

{
  return;
}

// ===== 0001cebe Detail_frag_0001cebe

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001cebe(undefined2 param_1)

{
  undefined2 uStack00000006;
  
  uStack00000006 = param_1;
  Ui_BuildGradient();
  return;
}

// ===== 0001cecc nop_0001cecc

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001cecc(void)

{
  return;
}

// ===== 0001ced6 Detail_frag_0001ced6

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001ced6(undefined2 param_1)

{
  undefined2 uStack00000006;
  
  uStack00000006 = param_1;
  Ui_DrawDetailGrid();
  return;
}

// ===== 0001cee6 nop_0001cee6

/* compiler fragment; callers: Detail_PaintCycle */

void nop_0001cee6(void)

{
  return;
}

// ===== 0001cef6 Detail_DrawEnergyPair

void Detail_DrawEnergyPair(void)

{
  int *piVar1;
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  piVar1 = DAT_0001c7cc;
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  Detail_frag_0001c3c8();
  sprintf();
  Detail_frag_0001bd02(*(undefined1 *)(*piVar1 + 1));
  return;
}

// ===== 0001cf0e Detail_frag_0001cf0e

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001cf0e(void)

{
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  Detail_DrawChargeEnergy();
  return;
}

// ===== 0001cf26 Detail_DrawDischargeEnergy

void Detail_DrawDischargeEnergy(void)

{
  int iVar1;
  short unaff_r7;
  undefined8 uVar2;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  uVar2 = Detail_GetChannel();
  iVar1 = (int)((ulonglong)uVar2 >> 0x20);
  if ((int)uVar2 == 1) {
    Detail_frag_0001c2b6();
  }
  else {
    Detail_frag_0001c2ac
              ((int)uVar2,iVar1,*(undefined4 *)(iVar1 + 0xc),*(undefined4 *)(iVar1 + 0x18));
  }
  Detail_frag_0001c34c();
  Detail_frag_0001bd02();
  return;
}

// ===== 0001cf3e Detail_DrawCapacityPair

void Detail_DrawCapacityPair(void)

{
  int *piVar1;
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  piVar1 = DAT_0001c7cc;
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  Detail_frag_0001c3c8();
  sprintf();
  Detail_frag_0001bd02(*(undefined1 *)(*piVar1 + 1));
  return;
}

// ===== 0001cf56 Detail_frag_0001cf56

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001cf56(void)

{
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  Detail_DrawVoltageRise();
  return;
}

// ===== 0001cf6e Detail_DrawChemistry

void Detail_DrawChemistry(void)

{
  char cVar1;
  int iVar2;
  int *unaff_r5;
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  iVar2 = Detail_frag_0001c224();
  cVar1 = *(char *)(iVar2 + 0xea);
  if ((((cVar1 == '\0') || (cVar1 == '\x01')) || (cVar1 == '\x02')) ||
     (((cVar1 == '\x03' || (cVar1 == '\x05')) || ((cVar1 == '\x06' || (cVar1 == '\x04')))))) {
    sprintf();
  }
  Detail_frag_0001bd02(*(undefined1 *)(*unaff_r5 + 1));
  return;
}

// ===== 0001cf86 nop_0001cf86

/* compiler fragment; callers: Detail_PaintCycle */

void nop_0001cf86(void)

{
  return;
}

// ===== 0001cfa2 Detail_frag_0001cfa2

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001cfa2(void)

{
  int *unaff_r5;
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  Ui_BuildGradient(DAT_0001d1a0,*(undefined4 *)(*unaff_r5 + 0x5c));
  return;
}

// ===== 0001cfc4 Detail_frag_0001cfc4

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001cfc4(void)

{
  int *unaff_r5;
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  Ui_BuildGradient(DAT_0001d1b8,*(undefined4 *)(*unaff_r5 + 0x5c));
  return;
}

// ===== 0001cfe0 Detail_PaintCycle_frag_0001cfe0

/* compiler fragment; callers: Detail_PaintCycle */

undefined4 Detail_PaintCycle_frag_0001cfe0(void)

{
  return 0x8c;
}

// ===== 0001cfee nop_0001cfee

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001cfee(void)

{
  return;
}

// ===== 0001d004 nop_0001d004

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001d004(void)

{
  return;
}

// ===== 0001d020 Detail_PaintCycle_frag_0001d020

/* compiler fragment; callers: Detail_PaintCycle */

int Detail_PaintCycle_frag_0001d020(void)

{
  int unaff_r7;
  
  return unaff_r7 + 0x95;
}

// ===== 0001d040 nop_0001d040

/* compiler fragment; callers: Detail_PaintCycle */

void nop_0001d040(void)

{
  return;
}

// ===== 0001d066 Detail_DrawVoltCurrent

void Detail_DrawVoltCurrent(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short unaff_r7;
  undefined4 in_stack_00000000;
  short sStack00000006;
  
  iVar3 = DAT_0001ce64;
  iVar2 = DAT_0001ce5c;
  piVar1 = DAT_0001c7cc;
  sStack00000006 = unaff_r7 + in_stack_00000000._2_2_ + 0x1d;
  iVar4 = Ui_FmtVoltCurrent(DAT_0001ce64,
                            *(undefined4 *)(DAT_0001ce5c + *(char *)(*DAT_0001c7cc + 5) * 4 + 0x50),
                            0);
  iVar4 = iVar3 + iVar4;
  if ((*(int *)(iVar2 + *(char *)(*piVar1 + 5) * 4 + 0x90) != 0) &&
     (*(char *)(*piVar1 + 8) == '\x03')) {
    iVar5 = sprintf(iVar4,&DAT_0001c638);
    Ui_FmtCapacity(iVar4 + iVar5,*(undefined4 *)(iVar2 + *(char *)(*piVar1 + 5) * 4 + 0x90));
  }
  Detail_frag_0001bd02(*(undefined1 *)(*piVar1 + 1),iVar3);
  return;
}

// ===== 0001d07e Detail_frag_0001d07e

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001d07e(void)

{
  Text_DrawWrapped();
  return;
}

// ===== 0001d082 Detail_frag_0001d082

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001d082(void)

{
  Text_DrawWrapped();
  return;
}

// ===== 0001d088 Detail_frag_0001d088

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001d088(int param_1)

{
  *(undefined1 *)(param_1 + 1) = 1;
  WM_GetClientRect();
  return;
}

// ===== 0001d08c Detail_frag_0001d08c

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void Detail_frag_0001d08c(void)

{
  WM_GetClientRect();
  return;
}

// ===== 0001d092 nop_0001d092

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001d092(void)

{
  return;
}

// ===== 0001d0a4 nop_0001d0a4

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001d0a4(void)

{
  return;
}

// ===== 0001d0a8 nop_0001d0a8

/* compiler fragment; callers: Detail_Paint */

void nop_0001d0a8(void)

{
  return;
}

// ===== 0001d0b2 nop_0001d0b2

/* compiler fragment; callers: Detail_Paint,Detail_PaintCycle */

void nop_0001d0b2(void)

{
  return;
}

// ===== 0001d0c2 Detail_Callback

undefined4 Detail_Callback(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  
  pcVar1 = DAT_0001d1c4;
  iVar3 = *param_1;
  if ((iVar3 == 1 || iVar3 == 0xb) || iVar3 == 0xe) {
    return param_4;
  }
  if (iVar3 == 0xf) {
    if (*DAT_0001d1c4 == '\x06') {
      uVar2 = Detail_PaintCycle(param_4);
      return uVar2;
    }
    uVar2 = Detail_Paint(param_4);
    return uVar2;
  }
  if (iVar3 == 0x15) {
    iVar3 = 0x1802;
  }
  else {
    if (iVar3 != 0x1e) {
      if (iVar3 == 0x2f) {
        uVar2 = WM_GetDesktopWindow();
        uVar2 = WM_TimerRestartLocked(uVar2,0x401,param_4);
        return uVar2;
      }
      if (iVar3 == 0x113) {
        return param_4;
      }
      if (iVar3 != 0x403) {
        uVar2 = WM_DefaultProc(param_1,param_4);
        return uVar2;
      }
      uVar2 = WM_SelectWindow(param_1[1]);
      if (*pcVar1 == '\x06') {
        Detail_PaintCycle();
      }
      else {
        Detail_Paint();
      }
      uVar2 = WM_SelectWindow(uVar2,param_4);
      return uVar2;
    }
    iVar3 = 0;
  }
  param_1[3] = iVar3;
  return param_4;
}

