/*
 * generated/app/ui_screens.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08013f2c .. 0x08018e00
 */
#include "ghidra_types.h"

// ===== 08013f2c Ui_FmtBatteryType

void Ui_FmtBatteryType(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = Lang_GetString(0xd);
    sprintf(param_1,&DAT_0801421c,uVar1);
    return;
  }
  if (param_2 == 7) {
    sprintf(param_1,DAT_08014ba0);
    return;
  }
  if (param_2 == 4) {
    sprintf(param_1,DAT_08014ba4);
    return;
  }
  if (param_2 == 6) {
    sprintf(param_1,DAT_08014ba8);
    return;
  }
  if (param_2 == 1) {
    sprintf(param_1,&DAT_08013fdc);
    return;
  }
  if (param_2 == 3) {
    sprintf(param_1,s_Eneloop_08013fe4);
    return;
  }
  if (param_2 == 2) {
    sprintf(param_1,&DAT_08013fec);
    return;
  }
  if (param_2 == 5) {
    sprintf(param_1,DAT_08014d78);
    return;
  }
  if (param_2 == 9) {
    sprintf(param_1,s_LiFePO4_Li_Ion_08013ff4);
    return;
  }
  return;
}

// ===== 08014004 Ui_FmtChannelState

void Ui_FmtChannelState(undefined4 param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  
  switch(param_2) {
  case 3:
    uVar2 = Lang_GetString(9);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  case 4:
    uVar2 = Lang_GetString(0x35);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  case 5:
    uVar2 = Lang_GetString(0x38);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  case 6:
    uVar2 = Lang_GetString(0x39);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  case 7:
    uVar2 = Lang_GetString(0x36);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  case 8:
    uVar2 = Lang_GetString(0x37);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  case 0xb:
  case 0xc:
    uVar2 = Lang_GetString(0x32);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  }
  cVar1 = *(char *)(DAT_08014c70 + *(char *)(*(int *)(DAT_08014c74 + 4) + 5) * 0xc);
  if (cVar1 == '\x03') {
    uVar2 = Lang_GetString(0x13);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  }
  if ((param_2 != 9) && (param_2 != 10)) {
    sprintf(param_1,DAT_08014e9c);
    return;
  }
  if (cVar1 == '\x05') {
    uVar2 = Lang_GetString(0x31);
    sprintf(param_1,&DAT_0801421c,uVar2);
    return;
  }
  return;
}

// ===== 0801410c Ui_FmtCapacity

/* mAh / Ah with sign */

void Ui_FmtCapacity(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  
  uVar1 = abs(param_2);
  if (param_2 < 0) {
    if (uVar1 < 10000) {
      sprintf(param_1,s___dmAh_08014244,uVar1,param_4);
      return;
    }
    if (uVar1 < DAT_08014d00) {
      sprintf(param_1,s___d__02dAh_0801424c,(uVar1 / 10) / 100,(uVar1 / 10) % 100);
      return;
    }
    if (uVar1 < DAT_08014f4c) {
      sprintf(param_1,s___d__dAh_08014258,(uVar1 / 100) / 10,(uVar1 / 100) % 10);
      return;
    }
    sprintf(param_1,s___dAh_08014264,uVar1 / 1000,param_4);
    return;
  }
  if (uVar1 < 10000) {
    sprintf(param_1,s__dmAh_08014220,uVar1,param_4);
    return;
  }
  if (uVar1 < DAT_08014d00) {
    sprintf(param_1,s__d__02dAh_08014228,(uVar1 / 10) / 100,(uVar1 / 10) % 100);
    return;
  }
  if (uVar1 < DAT_08014f4c) {
    sprintf(param_1,s__d__dAh_08014234,(uVar1 / 100) / 10,(uVar1 / 100) % 10);
    return;
  }
  sprintf(param_1,&DAT_0801423c,uVar1 / 1000,param_4);
  return;
}

// ===== 0801426c SplitHMS

/* ms -> h, m, s */

undefined3 SplitHMS(uint param_1)

{
  char cVar1;
  uint uVar2;
  undefined1 local_4 [2];
  char cStack_2;
  
  uVar2 = (param_1 / 1000) % 0xe10;
  cVar1 = (char)(uVar2 / 0x3c);
  _local_4 = CONCAT12((char)uVar2 + cVar1 * -0x3c,CONCAT11(cVar1,(char)((param_1 / 1000) / 0xe10)));
  return _local_4;
}

// ===== 080142aa Ui_FmtTimeHMS

ulonglong Ui_FmtTimeHMS(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined1 local_c;
  undefined1 uStack_b;
  byte bStack_a;
  
  uVar1 = SplitHMS(param_2);
  local_c = (undefined1)uVar1;
  uStack_b = (undefined1)(uVar1 >> 8);
  bStack_a = (byte)(uVar1 >> 0x10);
  sprintf(param_1,s__02d__02d__02d_080142d0,uVar1 & 0xff,uStack_b);
  return (ulonglong)CONCAT16(bStack_a,CONCAT15(uStack_b,CONCAT14(local_c,(uint)bStack_a)));
}

// ===== 080142e0 Ui_FmtMinutes

void Ui_FmtMinutes(undefined4 param_1,int param_2)

{
  sprintf(param_1,s__dm_s_080142f8,(param_2 + 500U) / 1000,&DAT_08014344);
  return;
}

// ===== 08014300 Ui_FmtMinutesPercent

undefined4 Ui_FmtMinutesPercent(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = (param_2 + 500U) / 1000;
  if (param_2 == 0) {
    uVar1 = sprintf(param_1,&DAT_0801434c,param_3,&DAT_08014348);
    return uVar1;
  }
  if (9999 < uVar2) {
    uVar2 = 9999;
  }
  sprintf(param_1,s__dm_s____d_s_08014354,uVar2,&DAT_08014344,param_3,&DAT_08014348);
  return param_3;
}

// ===== 08014364 Ui_FmtVoltCurrent

void Ui_FmtVoltCurrent(undefined4 param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = (param_2 + 5U) / 10;
  uVar2 = uVar1 / 100;
  uVar1 = uVar1 % 100;
  if (param_3 == 0) {
    sprintf(param_1,s__d__02dV_08014c78,uVar2,uVar1);
    return;
  }
  if (param_3 < 1) {
    iVar3 = (5 - param_3) / 10;
    sprintf(param_1,s__d__02dV_____d__02dA_080143ec,uVar2,uVar1,iVar3 / 100,iVar3 % 100);
    return;
  }
  iVar3 = (param_3 + 5) / 10;
  sprintf(param_1,s__d__02dV____d__02dA_080143d8,uVar2,uVar1,iVar3 / 100,iVar3 % 100);
  return;
}

// ===== 08014420 Ui_DrawDetailGrid

undefined8
Ui_DrawDetailGrid(short *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined1 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  uint uVar14;
  uint uVar15;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  
  local_24 = (short)param_4;
  local_22 = (short)((uint)param_4 >> 0x10);
  local_28 = (short)param_3;
  local_26 = (short)((uint)param_3 >> 0x10);
  uVar11 = ((int)param_1[2] - (int)*param_1) - 3U & 0xffff;
  uVar5 = Ui_FirstSelectedChannel();
  iVar10 = DAT_08014c74;
  *(undefined1 *)(*(int *)(DAT_08014c74 + 4) + 5) = uVar5;
  uVar5 = Ui_FirstCursorChannel();
  iVar8 = *(int *)(iVar10 + 4);
  *(undefined1 *)(iVar8 + 6) = uVar5;
  pcVar3 = DAT_08014fac;
  pcVar2 = DAT_08014fa8;
  if ((((*DAT_08014fa8 != '\0' || *DAT_08014fac != '\0') || (*DAT_08015050 == '\0')) ||
      (*DAT_08015058 != '\0' ||
       (*DAT_08015054 != '\0' || (*DAT_08014fb4 != '\0' || *DAT_08014fb0 != '\0')))) ||
     (*DAT_08015060 != '\0' || *DAT_0801505c != '\0')) {
    *(undefined1 *)(iVar8 + 1) = 0;
    *pcVar2 = '\0';
    *DAT_08014fb0 = '\0';
    *DAT_08014fb4 = '\0';
    *DAT_08015054 = '\0';
    *DAT_08015058 = '\0';
    *DAT_08015060 = '\0';
    if (*pcVar3 != '\0') {
      *pcVar3 = '\0';
      *(undefined2 *)(DAT_080150c0 + *(char *)(iVar8 + 5) * 2) = 500;
      *(undefined2 *)(DAT_080150c4 + *(char *)(iVar8 + 5) * 2) = 0;
      *(undefined2 *)(DAT_080150c8 + *(char *)(iVar8 + 5) * 2) = 0;
      *(undefined2 *)(DAT_080150cc + *(char *)(iVar8 + 5) * 2) = 0xffff;
      *(undefined2 *)(DAT_080150d0 + *(char *)(iVar8 + 5) * 2) = 0;
    }
    if (*DAT_0801505c != '\0') {
      *DAT_0801505c = '\0';
      Job_ResetAllChannels();
    }
    iVar8 = DAT_080150d4;
    if (*DAT_08015050 == '\0') {
      for (uVar6 = 0; uVar6 < uVar11; uVar6 = uVar6 + 1) {
        *(undefined1 *)(iVar8 + uVar6) = 0;
        *(undefined1 *)(iVar8 + uVar6 + 0xac) = 0;
      }
      for (uVar11 = 0; uVar11 < 0x154; uVar11 = uVar11 + 1) {
        *(undefined2 *)(DAT_080150d8 + *(char *)(*(int *)(iVar10 + 4) + 6) * 0x2a8 + uVar11 * 2) = 0
        ;
      }
      goto switchD_0801483c_caseD_7;
    }
    memcpy(&local_28,param_1,8);
    piVar4 = DAT_080150dc;
    local_24 = local_28;
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*DAT_080150dc + 0x68));
    memcpy(&local_28,param_1,8);
    local_26 = local_22;
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar4 + 0x68));
    memcpy(&local_28,param_1,8);
    local_28 = local_28 + 3;
    local_22 = local_22 + -3;
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar4 + 0x5c));
    iVar8 = DAT_080150d4;
    for (uVar6 = 0; uVar6 < uVar11; uVar6 = uVar6 + 1) {
      *(undefined1 *)(iVar8 + uVar6) = 0;
    }
  }
  for (uVar6 = 0; uVar6 < uVar11; uVar6 = uVar6 + 1) {
    *(undefined1 *)(DAT_080150d4 + uVar6 + 0xac) = 0;
  }
  bVar1 = false;
  iVar7 = Ui_FirstSelectedChannel();
  iVar8 = DAT_080150e0;
  if ((((*(char *)(iVar7 * 0x28 + DAT_080150e0 + 0x231) == '\x05') ||
       (iVar7 = Ui_FirstSelectedChannel(), *(char *)(iVar7 * 0x28 + iVar8 + 0x231) == '\x06')) ||
      ((iVar7 = Ui_FirstSelectedChannel(), *(char *)(iVar7 * 0x28 + iVar8 + 0x231) == '\r' ||
       ((iVar7 = Ui_FirstSelectedChannel(), *(char *)(iVar7 * 0x28 + iVar8 + 0x231) == '\x0e' ||
        (iVar7 = Ui_FirstSelectedChannel(), *(char *)(iVar7 * 0x28 + iVar8 + 0x231) == '\x0f'))))))
     || (iVar7 = Ui_FirstSelectedChannel(), *(char *)(iVar7 * 0x28 + iVar8 + 0x231) == '\x10')) {
    bVar1 = true;
  }
  iVar8 = DAT_080150c4;
  iVar10 = *(int *)(iVar10 + 4);
  iVar7 = (int)*(char *)(iVar10 + 5);
  uVar9 = (uint)*(ushort *)(DAT_080150cc + iVar7 * 2);
  uVar6 = (uint)*(ushort *)(DAT_080150d0 + iVar7 * 2);
  if (bVar1) {
    uVar9 = uVar6 - uVar9 & 0xffff;
    if (uVar9 < 0x4b) {
      uVar9 = 0x4b;
    }
    uVar15 = 0;
    if (uVar11 < *(ushort *)(DAT_080150c4 + iVar7 * 2)) {
      for (; uVar15 < uVar11; uVar15 = uVar15 + 1) {
        uVar14 = (uint)*(ushort *)
                        (*(char *)(iVar10 + 5) * 0x2a8 + DAT_080150d8 +
                        ((uVar15 * *(ushort *)(iVar8 + *(char *)(iVar10 + 5) * 2)) / uVar11) * 2);
        if (uVar14 < uVar6) {
          *(char *)(DAT_080150d4 + uVar15 + 0xac) =
               'M' - (char)((int)((uVar6 - uVar14) * 0x4b) / (int)uVar9);
        }
        else {
          *(undefined1 *)(DAT_080150d4 + uVar15 + 0xac) = 0x4d;
        }
      }
    }
    else {
      for (; uVar15 < *(ushort *)(iVar8 + *(char *)(iVar10 + 5) * 2); uVar15 = uVar15 + 1) {
        uVar14 = (uint)*(ushort *)(*(char *)(iVar10 + 5) * 0x2a8 + DAT_080150d8 + uVar15 * 2);
        if (uVar14 < uVar6) {
          *(char *)(DAT_080150d4 + uVar15 + 0xac) =
               'M' - (char)((int)((uVar6 - uVar14) * 0x4b) / (int)uVar9);
        }
        else {
          *(undefined1 *)(DAT_080150d4 + uVar15 + 0xac) = 0x4d;
        }
      }
    }
  }
  else {
    uVar6 = uVar6 - uVar9 & 0xffff;
    if (uVar6 < 0x4b) {
      uVar6 = 0x4b;
    }
    uVar15 = 0;
    if (uVar11 < *(ushort *)(DAT_080150c4 + iVar7 * 2)) {
      for (; uVar15 < uVar11; uVar15 = uVar15 + 1) {
        uVar14 = (uint)*(ushort *)
                        (*(char *)(iVar10 + 5) * 0x2a8 + DAT_080150d8 +
                        ((uVar15 * *(ushort *)(iVar8 + *(char *)(iVar10 + 5) * 2)) / uVar11) * 2);
        if (uVar9 < uVar14) {
          *(char *)(DAT_080150d4 + uVar15 + 0xac) =
               (char)((int)((uVar14 - uVar9) * 0x4b) / (int)uVar6) + '\x02';
        }
        else {
          *(undefined1 *)(DAT_080150d4 + uVar15 + 0xac) = 2;
        }
      }
    }
    else {
      for (; uVar15 < *(ushort *)(iVar8 + *(char *)(iVar10 + 5) * 2); uVar15 = uVar15 + 1) {
        uVar14 = (uint)*(ushort *)(*(char *)(iVar10 + 5) * 0x2a8 + DAT_080150d8 + uVar15 * 2);
        if (uVar9 < uVar14) {
          *(char *)(DAT_080150d4 + uVar15 + 0xac) =
               (char)((int)((uVar14 - uVar9) * 0x4b) / (int)uVar6) + '\x02';
        }
        else {
          *(undefined1 *)(DAT_080150d4 + uVar15 + 0xac) = 2;
        }
      }
    }
  }
  switch(param_2) {
  case 3:
  case 0xf:
    uVar13 = DAT_080150e4;
    break;
  case 4:
  case 0x10:
    uVar13 = DAT_080150ec;
    break;
  case 5:
  case 6:
    uVar13 = DAT_080150f0;
    break;
  default:
    goto switchD_0801483c_caseD_7;
  case 0xb:
  case 0xc:
    uVar13 = DAT_080150f4;
    break;
  case 0xd:
  case 0xe:
    uVar13 = DAT_080150f8;
  }
  switch(param_2) {
  case 3:
  case 0xf:
    uVar12 = DAT_080150e8;
    break;
  case 4:
  case 0x10:
    uVar12 = DAT_080150fc;
    break;
  case 5:
  case 6:
    uVar12 = DAT_08015100;
    break;
  default:
    goto switchD_0801483c_caseD_7;
  case 0xb:
  case 0xc:
    uVar12 = DAT_08015104;
    break;
  case 0xd:
  case 0xe:
    uVar12 = DAT_08015108;
  }
  memcpy(&local_28,param_1,8);
  iVar10 = DAT_080150d4;
  local_28 = local_28 + 3;
  local_22 = local_22 + -3;
  for (uVar6 = 0; uVar6 < uVar11; uVar6 = uVar6 + 1) {
    iVar8 = iVar10 + uVar6;
    if (*(byte *)(iVar8 + 0xac) != *(byte *)(iVar10 + uVar6)) {
      if (0x4b < *(byte *)(iVar8 + 0xac)) {
        *(undefined1 *)(iVar8 + 0xac) = 0x4b;
      }
      *(undefined1 *)(iVar10 + uVar6) = *(undefined1 *)(iVar8 + 0xac);
      GUI_SetColor(*(undefined4 *)(*DAT_080150dc + 0x5c));
      GUI_DrawHLine(uVar6 + (int)local_28,(int)local_26,
                    (int)local_22 - (uint)*(byte *)(iVar10 + uVar6));
      if ((int)((int)local_22 - (uint)*(byte *)(iVar10 + uVar6)) < local_22 + -2) {
        GUI_SetColor(uVar13);
        iVar8 = (int)local_22 - (uint)*(byte *)(iVar10 + uVar6);
        GUI_DrawHLine(uVar6 + (int)local_28,iVar8,iVar8 + 2);
        GUI_SetColor(uVar12);
        GUI_DrawHLine(uVar6 + (int)local_28,((int)local_22 - (uint)*(byte *)(iVar10 + uVar6)) + 3);
      }
      else {
        GUI_SetColor(uVar13);
        GUI_DrawHLine(uVar6 + (int)local_28,(int)local_22 - (uint)*(byte *)(iVar10 + uVar6));
      }
    }
  }
switchD_0801483c_caseD_7:
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 0801497a Detail_DrawState

void Detail_DrawState(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  
  iVar2 = DAT_08014c74;
  pcVar4 = *(char **)(DAT_08014c74 + 4);
  cVar1 = *(char *)(DAT_08014c70 + pcVar4[5] * 0xc + 1);
  if ((*pcVar4 == '\0') && (pcVar4[4] == cVar1)) {
    return;
  }
  pcVar4[1] = '\x01';
  pcVar4[4] = cVar1;
  uVar3 = DAT_0801510c;
  if (cVar1 == '\0') {
    sprintf(DAT_0801510c,&DAT_08014cfc);
  }
  else {
    Ui_FmtBatteryType(DAT_0801510c);
  }
  if (**(char **)(iVar2 + 4) == '\0') {
    Text_DrawAligned(uVar3,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar3,param_1,0xc);
  return;
}

// ===== 080149d2 Detail_DrawEnergyPower

void Detail_DrawEnergyPower(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  uVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  iVar3 = DAT_080150e0 + *(char *)(*(int *)(DAT_08014c74 + 4) + 5) * 0x24;
  sprintf(DAT_0801510c,s__dmWh____dmW_08014a0c,*(undefined4 *)(iVar3 + 0x100),
          *(undefined4 *)(iVar3 + 0xf4));
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xc);
  return;
}

// ===== 08014a1c Detail_DrawEnergy

void Detail_DrawEnergy(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  sprintf(DAT_0801510c,s__dmWh_08014afc,
          *(undefined4 *)(DAT_080150e0 + *(char *)(*(int *)(DAT_08014c74 + 4) + 5) * 0x24 + 0x100));
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xc);
  return;
}

// ===== 08014a54 Detail_DrawChargeEnergy

void Detail_DrawChargeEnergy
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  uVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  iVar3 = (int)*(char *)(*(int *)(DAT_08014c74 + 4) + 5);
  iVar4 = DAT_0801574c + iVar3 * 0x20;
  uVar5 = *(undefined4 *)(iVar4 + 0x14);
  if (*(char *)(DAT_08015750 + iVar3 * 0xc + 8) == '\x01') {
    sprintf(DAT_0801510c,s__dmWh_08014afc,uVar5,DAT_08015750,param_4);
  }
  else {
    sprintf(DAT_0801510c,s__dmWh____dmWh_08014bac,*(undefined4 *)(iVar4 + 8),uVar5,param_4);
  }
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xc);
  return;
}

// ===== 08014aa8 Detail_DrawDischargeEnergy

void Detail_DrawDischargeEnergy
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  uVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  iVar3 = (int)*(char *)(*(int *)(DAT_08014c74 + 4) + 5);
  iVar4 = DAT_0801574c + iVar3 * 0x20;
  uVar5 = *(undefined4 *)(iVar4 + 0x18);
  if (*(char *)(DAT_08015750 + iVar3 * 0xc + 8) == '\x01') {
    sprintf(DAT_0801510c,s__dmWh_08014afc,uVar5,DAT_08015750,param_4);
  }
  else {
    sprintf(DAT_0801510c,s__dmWh____dmWh_08014bac,*(undefined4 *)(iVar4 + 0xc),uVar5,param_4);
  }
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xc);
  return;
}

// ===== 08014b04 Detail_DrawTime

void Detail_DrawTime(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = DAT_0801574c;
  iVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  iVar4 = (int)*(char *)(*(int *)(DAT_08014c74 + 4) + 5);
  iVar5 = DAT_0801574c + iVar4 * 0x20;
  if (*(char *)(DAT_08014c70 + iVar4 * 0xc + 8) == '\x01') {
    Ui_FmtMinutes(DAT_0801510c,*(undefined4 *)(iVar5 + 0x1c));
  }
  else {
    iVar4 = Ui_FmtMinutes(DAT_0801510c,*(undefined4 *)(iVar5 + 0x10));
    iVar5 = sprintf(iVar2 + iVar4,&DAT_08014e98);
    Ui_FmtMinutes(iVar5 + iVar2 + iVar4,
                  *(undefined4 *)(iVar3 + *(char *)(*(int *)(iVar1 + 4) + 5) * 0x20 + 0x1c));
  }
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(iVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(iVar2,param_1,0xc);
  return;
}

// ===== 08014b6c Detail_DrawEnergyPair

void Detail_DrawEnergyPair(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  uVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  iVar3 = DAT_0801574c + *(char *)(*(int *)(DAT_08014c74 + 4) + 5) * 0x20;
  sprintf(DAT_0801510c,s__dmWh____dmWh_08014bac,*(undefined4 *)(iVar3 + 0xc),
          *(undefined4 *)(iVar3 + 8));
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xc);
  return;
}

// ===== 08014bbc Detail_DrawCapacityPair

void Detail_DrawCapacityPair(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  uVar2 = DAT_0801510c;
  iVar1 = DAT_08014c74;
  iVar3 = *(char *)(*(int *)(DAT_08014c74 + 4) + 5) * 0x20;
  sprintf(DAT_0801510c,s__dmAh____dmAh_08014bf4,*(undefined4 *)(iVar3 + DAT_0801574c + 4),
          *(undefined4 *)(DAT_0801574c + iVar3));
  if (*(char *)(*(int *)(iVar1 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xc);
  return;
}

// ===== 08014c04 Detail_DrawVoltageRise

/* "NoRise" when no rise detected */

void Detail_DrawVoltageRise
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar3 = DAT_0801510c;
  iVar2 = DAT_08014c74;
  iVar4 = (int)*(char *)(*(int *)(DAT_08014c74 + 4) + 5);
  cVar1 = *(char *)(DAT_080150e0 + iVar4 + 0xc0);
  uVar5 = (*(int *)(DAT_080150e0 + iVar4 * 4 + 0x70) + 5U) / 10;
  iVar4 = sprintf(DAT_0801510c,s__d__02dV_08014c78,uVar5 / 100,uVar5 % 100,param_4);
  if (cVar1 == '\x02') {
    sprintf(iVar4 + iVar3,s_____sV_08014c84,&DAT_08014f50);
  }
  else if (cVar1 == '\x05') {
    sprintf(iVar4 + iVar3,s___NoRise_08014c8c);
  }
  if (*(char *)(*(int *)(iVar2 + 4) + 1) == '\0') {
    Text_DrawAligned(iVar3,param_1,0xc);
    return;
  }
  Text_DrawInRect(iVar3,param_1,0xc);
  return;
}

// ===== 08014c98 Detail_DrawStateText

void Detail_DrawStateText(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_08015754;
  cVar1 = *(char *)(DAT_080150e0 + *(char *)(*(int *)(DAT_08015754 + 4) + 5) + 0xc0);
  if (cVar1 != '\x04') {
    if (cVar1 == '\x03') {
      uVar3 = Lang_GetString(0x21);
      sprintf(DAT_0801510c,&DAT_08014fa4,uVar3);
    }
    else if (cVar1 == '\x06') {
      uVar3 = Lang_GetString(0x1d);
      sprintf(DAT_0801510c,&DAT_08014fa4,uVar3);
    }
    else {
      Detail_DrawVoltageRise(param_1);
    }
  }
  if (*(char *)(*(int *)(iVar2 + 4) + 1) == '\0') {
    Text_DrawAligned(DAT_0801510c,param_1,0xc);
    return;
  }
  Text_DrawInRect(DAT_0801510c,param_1,0xc);
  return;
}

// ===== 08014d04 Detail_DrawVoltCurrent

void Detail_DrawVoltCurrent(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = DAT_08015754;
  iVar2 = DAT_0801510c;
  iVar1 = DAT_080150e0;
  iVar4 = Ui_FmtVoltCurrent(DAT_0801510c,
                            *(undefined4 *)
                             (DAT_080150e0 + *(char *)(*(int *)(DAT_08015754 + 4) + 5) * 4 + 0x50),0
                           );
  if ((*(int *)(iVar1 + *(char *)(*(int *)(iVar3 + 4) + 5) * 4 + 0x90) != 0) &&
     (*(char *)(*(int *)(iVar3 + 4) + 8) == '\x03')) {
    iVar5 = sprintf(iVar2 + iVar4,&DAT_08014e98);
    Ui_FmtCapacity(iVar2 + iVar4 + iVar5,
                   *(undefined4 *)(iVar1 + *(char *)(*(int *)(iVar3 + 4) + 5) * 4 + 0x90));
  }
  if (*(char *)(*(int *)(iVar3 + 4) + 1) == '\0') {
    Text_DrawAligned(iVar2,param_1,0xc);
    return;
  }
  Text_DrawInRect(iVar2,param_1,0xc);
  return;
}

// ===== 08014d7c Detail_DrawCycleCount

void Detail_DrawCycleCount(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_08015754;
  uVar1 = DAT_0801510c;
  iVar3 = (int)*(char *)(*(int *)(DAT_08015754 + 4) + 5);
  sprintf(DAT_0801510c,s__d____d_08014dc0,
          *(char *)(DAT_08015750 + iVar3 * 0xc + 8) - *(char *)(iVar3 + DAT_080150e0 + 0x28));
  if (*(char *)(*(int *)(iVar2 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar1,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar1,param_1,0xc);
  return;
}

// ===== 08014dc8 Ui_FmtChemistry

void Ui_FmtChemistry(undefined4 param_1,int param_2)

{
  if (param_2 == 0) {
    sprintf(param_1,&DAT_08014e20);
    return;
  }
  if (param_2 == 1) {
    sprintf(param_1,&DAT_08014e28);
    return;
  }
  if (param_2 == 2) {
    sprintf(param_1,s_Li_Ion_08014e30);
    return;
  }
  if (param_2 == 3) {
    sprintf(param_1,s_LiFePO4_08014e38);
    return;
  }
  if (param_2 == 5) {
    sprintf(param_1,&DAT_08014e40);
    return;
  }
  if (param_2 == 6) {
    sprintf(param_1,s_NiMH_____08014e48);
    return;
  }
  if (param_2 == 4) {
    sprintf(param_1,s_Li_Ion_LiFePO4_08014e54);
    return;
  }
  return;
}

// ===== 08014e64 Detail_DrawChemistry

void Detail_DrawChemistry(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = DAT_08015754;
  uVar1 = DAT_0801510c;
  Ui_FmtChemistry(DAT_0801510c,
                  (int)*(char *)(DAT_080150e0 + *(char *)(*(int *)(DAT_08015754 + 4) + 5) * 0x24 +
                                0xea));
  if (*(char *)(*(int *)(iVar2 + 4) + 1) == '\0') {
    Text_DrawAligned(uVar1,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar1,param_1,0xc);
  return;
}

// ===== 08014ea0 Detail_DrawMode

void Detail_DrawMode(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  
  iVar3 = DAT_08015754;
  iVar1 = DAT_080150e0;
  pcVar4 = *(char **)(DAT_08015754 + 4);
  if ((*pcVar4 == '\0') && (pcVar4[8] == *(char *)(pcVar4[5] * 0x24 + DAT_080150e0 + 0xe8))) {
    return;
  }
  pcVar4[1] = '\x01';
  pcVar4[8] = *(char *)(pcVar4[5] * 0x24 + iVar1 + 0xe8);
  uVar2 = DAT_0801510c;
  Ui_FmtChannelState(DAT_0801510c);
  if (**(char **)(iVar3 + 4) == '\0') {
    Text_DrawAligned(uVar2,param_1,0xd);
    return;
  }
  Text_DrawInRect(uVar2,param_1,0xd);
  return;
}

// ===== 08014f08 Detail_DrawCapacity

void Detail_DrawCapacity(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  iVar2 = DAT_08015754;
  pcVar3 = *(char **)(DAT_08015754 + 4);
  iVar4 = *(int *)(DAT_080150e0 + pcVar3[5] * 0x24 + 0xfc);
  if ((*pcVar3 == '\0') && (*(int *)(pcVar3 + 0x1c) == iVar4)) {
    return;
  }
  *(int *)(pcVar3 + 0x1c) = iVar4;
  uVar1 = DAT_0801510c;
  Ui_FmtCapacity(DAT_0801510c);
  if (**(char **)(iVar2 + 4) == '\0') {
    Text_DrawAligned(uVar1,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar1,param_1,0xc);
  return;
}

// ===== 08014f54 Detail_DrawElapsed

void Detail_DrawElapsed(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  
  iVar2 = DAT_08015754;
  pcVar3 = *(char **)(DAT_08015754 + 4);
  uVar4 = *(uint *)(DAT_080150e0 + pcVar3[5] * 0x24 + 0x104);
  if (*pcVar3 == '\0') {
    if (*(uint *)(pcVar3 + 0x24) / 1000 == uVar4 / 1000) {
      return;
    }
  }
  *(uint *)(pcVar3 + 0x24) = uVar4;
  uVar1 = DAT_0801510c;
  Ui_FmtTimeHMS(DAT_0801510c);
  if (**(char **)(iVar2 + 4) == '\0') {
    Text_DrawAligned(uVar1,param_1,0xc);
    return;
  }
  Text_DrawInRect(uVar1,param_1,0xc);
  return;
}

// ===== 08014fb8 Detail_DrawTimeAndFlag

undefined4
Detail_DrawTimeAndFlag(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  uint *puVar6;
  
  iVar2 = DAT_08015754;
  iVar1 = DAT_080150e0;
  pcVar4 = *(char **)(DAT_08015754 + 4);
  iVar5 = pcVar4[5] * 0x24 + DAT_080150e0;
  puVar6 = (uint *)(pcVar4 + 0x18);
  if ((((*pcVar4 == '\0') && (*puVar6 / 1000 == *(uint *)(iVar5 + 0xf8) / 1000)) &&
      (pcVar4[0x29] == *(char *)(iVar5 + 0x109))) && (pcVar4[0x2a] == *(char *)(iVar5 + 0x10a))) {
    return param_4;
  }
  pcVar4[0x29] = *(char *)(iVar5 + 0x109);
  *puVar6 = *(uint *)(pcVar4[5] * 0x24 + iVar1 + 0xf8);
  pcVar4[0x2a] = *(char *)(pcVar4[5] * 0x24 + iVar1 + 0x10a);
  uVar3 = DAT_0801510c;
  Ui_FmtMinutesPercent(DAT_0801510c,*puVar6,(int)pcVar4[0x29]);
  if (**(char **)(iVar2 + 4) == '\0') {
    uVar3 = Text_DrawAligned(uVar3,param_1,0xc);
    return uVar3;
  }
  uVar3 = Text_DrawInRect(uVar3,param_1,0xc);
  return uVar3;
}

// ===== 08015064 Detail_DrawValuePair

undefined4
Detail_DrawValuePair(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  
  iVar2 = DAT_08015754;
  iVar1 = DAT_080150e0;
  pcVar4 = *(char **)(DAT_08015754 + 4);
  iVar5 = pcVar4[5] * 0x24 + DAT_080150e0;
  piVar6 = (int *)(iVar5 + 0xec);
  if (((*pcVar4 == '\0') && (*(int *)(pcVar4 + 0xc) == *piVar6)) &&
     (*(int *)(pcVar4 + 0x10) == *(int *)(iVar5 + 0xf0))) {
    return param_4;
  }
  *(int *)(pcVar4 + 0xc) = *piVar6;
  *(undefined4 *)(pcVar4 + 0x10) = *(undefined4 *)(pcVar4[5] * 0x24 + iVar1 + 0xf0);
  uVar3 = DAT_0801510c;
  Ui_FmtVoltCurrent(DAT_0801510c,*(undefined4 *)(pcVar4 + 0xc));
  if (**(char **)(iVar2 + 4) == '\0') {
    uVar3 = Text_DrawAligned(uVar3,param_1,0xc);
    return uVar3;
  }
  uVar3 = Text_DrawInRect(uVar3,param_1,0xc);
  return uVar3;
}

// ===== 08015110 Detail_Paint

/* channel detail screen */

undefined8 Detail_Paint(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  bool bVar4;
  int iVar5;
  short *psVar6;
  int *piVar7;
  undefined4 *puVar8;
  undefined1 *puVar9;
  bool bVar10;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  
  piVar7 = DAT_08015e8c;
  psVar6 = DAT_08015e88;
  iVar5 = DAT_08015754;
  if (**(char **)(DAT_08015754 + 4) != '\0') {
    (*(char **)(DAT_08015754 + 4))[1] = '\x01';
    WM_GetClientRect(&local_28);
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar7 + 0x5c));
    GUI_SetColor(*(undefined4 *)(*piVar7 + 100));
    GUI_DrawVLine(0x1e,local_28 + 10,local_24 + -10);
    GUI_SetColor(*(undefined4 *)(*piVar7 + 0x60));
    GUI_SetBkColor(*(undefined4 *)(*piVar7 + 0x5c));
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    sVar2 = *psVar6;
    local_24 = sVar2 + local_28 + -1;
    local_26 = 0x28;
    sVar3 = psVar6[1];
    local_22 = sVar3 + 0x27;
    Ui_BuildGradient(DAT_08015e90,*(undefined4 *)(*piVar7 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015e94,0xc);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar3 + -1;
    Ui_BuildGradient(DAT_08015e98,*(undefined4 *)(*piVar7 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015e9c,0xc);
    local_28 = 0x96;
    local_24 = sVar2 + 0x95;
    local_26 = 0x28;
    local_22 = sVar3 + 0x27;
    Ui_BuildGradient(DAT_08015ea0,*(undefined4 *)(*piVar7 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015ea4,0xc);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar3 + -1;
    Ui_BuildGradient(DAT_08015ea8,*(undefined4 *)(*piVar7 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015eac,0xc);
  }
  GUI_SetColor(0);
  GUI_SetBkColor(*(undefined4 *)(*piVar7 + 0x5c));
  puVar8 = DAT_08015eb0;
  GUI_SetFont(*DAT_08015eb0);
  WM_GetClientRect(&local_28);
  local_24 = local_28 + 0x8c;
  local_22 = 0x1d;
  local_28 = local_28 + 10;
  Detail_DrawState(&local_28);
  WM_GetClientRect(&local_28);
  local_28 = 0xa0;
  local_24 = local_24 + -10;
  local_22 = 0x1d;
  Detail_DrawMode(&local_28);
  GUI_SetColor(*(undefined4 *)(*piVar7 + 0x60));
  GUI_SetBkColor(*(undefined4 *)(*piVar7 + 0x5c));
  GUI_SetFont(*puVar8);
  WM_GetClientRect(&local_28);
  local_28 = local_28 + 0x28;
  local_24 = 0x82;
  local_26 = 0x28;
  sVar2 = psVar6[1];
  local_22 = sVar2 + 0x27;
  Detail_DrawCapacity(&local_28);
  local_26 = local_26 + 0x1e;
  local_22 = local_26 + sVar2 + -1;
  Detail_DrawElapsed(&local_28);
  local_28 = 0xaf;
  local_24 = 0x140;
  local_26 = 0x28;
  local_22 = sVar2 + 0x27;
  Detail_DrawValuePair(&local_28);
  local_26 = local_26 + 0x1e;
  local_22 = local_26 + sVar2 + -1;
  Detail_DrawTimeAndFlag(&local_28);
  cVar1 = *(char *)(*(int *)(iVar5 + 4) + 1);
  if (*(char *)(*(int *)(iVar5 + 4) + 2) == '\0') {
    if (cVar1 != '\0') {
      WM_GetClientRect(&local_28);
      local_28 = local_28 + 0xf;
      local_26 = 100;
      GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar7 + 0x5c));
    }
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    local_24 = local_24 + -0xf;
    local_26 = local_26 + 100;
    local_22 = local_22 + -0x14;
    Ui_DrawDetailGrid(&local_28,(int)*(char *)(*(int *)(iVar5 + 4) + 8));
    goto LAB_08015740;
  }
  if (cVar1 != '\0') {
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    local_26 = 100;
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar7 + 0x5c));
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    local_24 = *psVar6 + local_28 + -1;
    local_26 = 0x6e;
    local_22 = sVar2 + 0x6d;
    Ui_BuildGradient(DAT_08015e90,*(undefined4 *)(*piVar7 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015eac,0xc);
    cVar1 = *(char *)(*(int *)(iVar5 + 4) + 8);
    bVar10 = false;
    bVar4 = false;
    if (cVar1 == '\x03') {
      bVar10 = true;
      if (*(char *)(DAT_08015750 + *(char *)(*(int *)(iVar5 + 4) + 5) * 0xc + 1) == '\0') {
        bVar4 = true;
      }
    }
    else if (cVar1 == '\x04') {
      bVar10 = true;
    }
    else if (cVar1 == '\x05') {
      bVar10 = true;
    }
    else if (cVar1 == '\a') {
      bVar10 = true;
    }
    else if (cVar1 == '\t') {
      bVar10 = true;
    }
    else if (cVar1 == '\n') {
      bVar10 = true;
      bVar4 = true;
    }
    else if (cVar1 == '\f') {
      bVar10 = true;
    }
    if (bVar10) {
      local_26 = local_26 + 0x1e;
      local_22 = local_26 + sVar2 + -1;
      Ui_BuildGradient(DAT_08015e98,*(undefined4 *)(*piVar7 + 0x5c));
      Text_DrawWrapped(&local_28,DAT_08015ea4,0xc);
      if (bVar4) {
        local_26 = local_26 + 0x1e;
        local_22 = local_26 + sVar2 + -1;
        Ui_BuildGradient(DAT_08015ea8,*(undefined4 *)(*piVar7 + 0x5c));
        Text_DrawWrapped(&local_28,DAT_08015e94,0xc);
      }
    }
  }
  cVar1 = *(char *)(*(int *)(iVar5 + 4) + 8);
  if (cVar1 == '\x03') {
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x6e;
    local_22 = sVar2 + 0x6d;
    Detail_DrawEnergyPower(&local_28);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar2 + -1;
    Detail_DrawVoltCurrent(&local_28);
    if (*(char *)(DAT_08015750 + *(char *)(*(int *)(iVar5 + 4) + 5) * 0xc + 1) == '\0') {
      local_26 = local_26 + 0x1e;
      local_22 = local_26 + sVar2 + -1;
      Detail_DrawChemistry(&local_28);
    }
    goto LAB_08015740;
  }
  if (cVar1 == '\x04') {
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x6e;
    local_22 = sVar2 + 0x6d;
    Detail_DrawEnergy(&local_28);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar2 + -1;
    Detail_DrawStateText(&local_28);
    goto LAB_08015740;
  }
  if (cVar1 == '\x05') {
LAB_08015536:
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x6e;
    local_22 = sVar2 + 0x6d;
    Detail_DrawEnergyPower(&local_28);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar2 + -1;
    Detail_DrawVoltCurrent(&local_28);
  }
  else {
    if (cVar1 != '\x06') {
      if (cVar1 == '\a') goto LAB_08015536;
      if (cVar1 != '\b') {
        if (cVar1 == '\t') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x6e;
          local_22 = sVar2 + 0x6d;
          Detail_DrawEnergyPower(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawCycleCount(&local_28);
        }
        else if (cVar1 == '\n') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x6e;
          local_22 = sVar2 + 0x6d;
          Detail_DrawChargeEnergy(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawDischargeEnergy(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawTime(&local_28);
        }
        else if (cVar1 == '\v') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x6e;
          local_22 = sVar2 + 0x6d;
          Detail_DrawEnergyPower(&local_28);
        }
        else if (cVar1 == '\f') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x6e;
          local_22 = sVar2 + 0x6d;
          Detail_DrawEnergyPair(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawCapacityPair(&local_28);
        }
        goto LAB_08015740;
      }
    }
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x6e;
    local_22 = sVar2 + 0x6d;
    Detail_DrawEnergy(&local_28);
  }
LAB_08015740:
  puVar9 = *(undefined1 **)(iVar5 + 4);
  puVar9[1] = 0;
  *puVar9 = 0;
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 08015758 Detail_PaintCycle

/* cycle/analyze detail screen */

undefined8 Detail_PaintCycle(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  bool bVar4;
  short *psVar5;
  int *piVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined1 *puVar9;
  bool bVar10;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  
  iVar8 = DAT_08015eb4;
  piVar6 = DAT_08015e8c;
  psVar5 = DAT_08015e88;
  if (**(char **)(DAT_08015eb4 + 4) != '\0') {
    (*(char **)(DAT_08015eb4 + 4))[1] = '\x01';
    WM_GetClientRect(&local_28);
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar6 + 0x5c));
    GUI_SetColor(*(undefined4 *)(*piVar6 + 100));
    GUI_DrawVLine(0x1e,local_28 + 10,local_24 + -10);
    GUI_SetColor(*(undefined4 *)(*piVar6 + 0x60));
    GUI_SetBkColor(*(undefined4 *)(*piVar6 + 0x5c));
    WM_GetClientRect(&local_28);
    local_28 = 0xf;
    sVar2 = *psVar5;
    local_24 = sVar2 + 0xe;
    local_26 = 0x28;
    sVar3 = psVar5[1];
    local_22 = sVar3 + 0x27;
    Ui_BuildGradient(DAT_08015e90,*(undefined4 *)(*piVar6 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015e94,0xc);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar3 + -1;
    Ui_BuildGradient(DAT_08015ea0,*(undefined4 *)(*piVar6 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015ea4,0xc);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar3 + -1;
    Ui_BuildGradient(DAT_08015ea8,*(undefined4 *)(*piVar6 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015eac,0xc);
    local_28 = 0xa5;
    local_24 = sVar2 + 0xa4;
    local_26 = 0x28;
    local_22 = sVar3 + 0x27;
    Ui_BuildGradient(DAT_08015e98,*(undefined4 *)(*piVar6 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015e9c,0xc);
  }
  GUI_SetColor(0);
  GUI_SetBkColor(*(undefined4 *)(*piVar6 + 0x5c));
  puVar7 = DAT_08015eb0;
  GUI_SetFont(*DAT_08015eb0);
  local_28 = 10;
  local_24 = 0x82;
  local_26 = 1;
  local_22 = 0x1d;
  Detail_DrawState(&local_28);
  WM_GetClientRect(&local_28);
  local_28 = local_24 + -0xaa;
  local_26 = 1;
  local_22 = 0x1d;
  local_24 = local_24 + -10;
  Detail_DrawMode(&local_28);
  GUI_SetColor(*(undefined4 *)(*piVar6 + 0x60));
  GUI_SetBkColor(*(undefined4 *)(*piVar6 + 0x5c));
  GUI_SetFont(*puVar7);
  WM_GetClientRect(&local_28);
  local_28 = 0x28;
  local_24 = 0x82;
  local_26 = 0x28;
  sVar2 = psVar5[1];
  local_22 = sVar2 + 0x27;
  Detail_DrawCapacity(&local_28);
  local_26 = local_26 + 0x1e;
  local_22 = local_26 + sVar2 + -1;
  local_24 = 200;
  Detail_DrawValuePair(&local_28);
  local_26 = local_26 + 0x1e;
  local_22 = local_26 + sVar2 + -1;
  local_24 = 200;
  Detail_DrawTimeAndFlag(&local_28);
  local_28 = 0xbe;
  local_24 = 0x136;
  local_26 = 0x28;
  local_22 = sVar2 + 0x27;
  Detail_DrawElapsed(&local_28);
  cVar1 = *(char *)(*(int *)(iVar8 + 4) + 1);
  if (*(char *)(*(int *)(iVar8 + 4) + 2) == '\0') {
    if (cVar1 != '\0') {
      WM_GetClientRect(&local_28);
      local_28 = local_28 + 0xf;
      local_26 = 0x8c;
      GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar6 + 0x5c));
    }
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    local_24 = local_24 + -0xf;
    local_26 = 0x8c;
    local_22 = 0xe1;
    Ui_DrawDetailGrid(&local_28,(int)*(char *)(*(int *)(iVar8 + 4) + 8));
    goto LAB_08015d82;
  }
  if (cVar1 != '\0') {
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    local_26 = 0x8c;
    GUI_DrawWithColor(&local_28,*(undefined4 *)(*piVar6 + 0x5c));
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0xf;
    local_24 = *psVar5 + local_28 + -1;
    local_26 = 0x96;
    local_22 = sVar2 + 0x95;
    Ui_BuildGradient(DAT_08015e90,*(undefined4 *)(*piVar6 + 0x5c));
    Text_DrawWrapped(&local_28,DAT_08015eac,0xc);
    cVar1 = *(char *)(*(int *)(iVar8 + 4) + 8);
    bVar10 = false;
    bVar4 = false;
    if (cVar1 == '\x03') {
      bVar10 = true;
      if (*(char *)(DAT_08015eb8 + *(char *)(*(int *)(iVar8 + 4) + 5) * 0xc + 1) == '\0') {
        bVar4 = true;
      }
    }
    else if (cVar1 == '\x04') {
      bVar10 = true;
    }
    else if (cVar1 == '\x05') {
      bVar10 = true;
    }
    else if (cVar1 == '\a') {
      bVar10 = true;
    }
    else if (cVar1 == '\t') {
      bVar10 = true;
    }
    else if (cVar1 == '\n') {
      bVar10 = true;
      bVar4 = true;
    }
    else if (cVar1 == '\f') {
      bVar10 = true;
    }
    if (bVar10) {
      local_26 = local_26 + 0x1e;
      local_22 = local_26 + sVar2 + -1;
      Ui_BuildGradient(DAT_08015e98,*(undefined4 *)(*piVar6 + 0x5c));
      Text_DrawWrapped(&local_28,DAT_08015ea4,0xc);
      if (bVar4) {
        local_26 = local_26 + 0x1e;
        local_22 = local_26 + sVar2 + -1;
        Ui_BuildGradient(DAT_08015ea8,*(undefined4 *)(*piVar6 + 0x5c));
        Text_DrawWrapped(&local_28,DAT_08015e94,0xc);
      }
    }
  }
  cVar1 = *(char *)(*(int *)(iVar8 + 4) + 8);
  if (cVar1 == '\x03') {
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x96;
    local_22 = sVar2 + 0x95;
    Detail_DrawEnergyPower(&local_28);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar2 + -1;
    Detail_DrawVoltCurrent(&local_28);
    if (*(char *)(DAT_08015eb8 + *(char *)(*(int *)(iVar8 + 4) + 5) * 0xc + 1) == '\0') {
      local_26 = local_26 + 0x1e;
      local_22 = local_26 + sVar2 + -1;
      Detail_DrawChemistry(&local_28);
    }
    goto LAB_08015d82;
  }
  if (cVar1 == '\x04') {
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x96;
    local_22 = sVar2 + 0x95;
    Detail_DrawEnergy(&local_28);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar2 + -1;
    Detail_DrawStateText(&local_28);
    goto LAB_08015d82;
  }
  if (cVar1 == '\x05') {
LAB_08015b80:
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x96;
    local_22 = sVar2 + 0x95;
    Detail_DrawEnergyPower(&local_28);
    local_26 = local_26 + 0x1e;
    local_22 = local_26 + sVar2 + -1;
    Detail_DrawVoltCurrent(&local_28);
  }
  else {
    if (cVar1 != '\x06') {
      if (cVar1 == '\a') goto LAB_08015b80;
      if (cVar1 != '\b') {
        if (cVar1 == '\t') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x96;
          local_22 = sVar2 + 0x95;
          Detail_DrawEnergyPower(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawCycleCount(&local_28);
        }
        else if (cVar1 == '\n') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x96;
          local_22 = sVar2 + 0x95;
          Detail_DrawChargeEnergy(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawDischargeEnergy(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawTime(&local_28);
        }
        else if (cVar1 == '\v') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x96;
          local_22 = sVar2 + 0x95;
          Detail_DrawEnergyPower(&local_28);
        }
        else if (cVar1 == '\f') {
          WM_GetClientRect(&local_28);
          local_28 = local_28 + 0x28;
          local_24 = local_24 + -0x14;
          local_26 = 0x96;
          local_22 = sVar2 + 0x95;
          Detail_DrawEnergyPair(&local_28);
          local_26 = local_26 + 0x1e;
          local_22 = local_26 + sVar2 + -1;
          Detail_DrawCapacityPair(&local_28);
        }
        goto LAB_08015d82;
      }
    }
    WM_GetClientRect(&local_28);
    local_28 = local_28 + 0x28;
    local_24 = local_24 + -0x14;
    local_26 = 0x96;
    local_22 = sVar2 + 0x95;
    Detail_DrawEnergy(&local_28);
  }
LAB_08015d82:
  puVar9 = *(undefined1 **)(iVar8 + 4);
  puVar9[1] = 0;
  *puVar9 = 0;
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 08015e36 Ui_ShowDetailScreen

void Ui_ShowDetailScreen(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  Ui_ClearGradient();
  puVar2 = DAT_08015ec0;
  puVar1 = DAT_08015eb4;
  *(undefined1 **)(DAT_08015eb4 + 4) = DAT_08015ec0;
  *puVar2 = 1;
  puVar2[2] = *puVar1;
  uVar3 = DAT_08015ec4;
  if (*DAT_08015ebc == '\x06') {
    uVar4 = WM_CreateWindow(0x22,0,0xce,0x140);
  }
  else {
    uVar4 = WM_CreateWindow(0,0,0xf0,0xcd);
  }
  WM_SetFocus(uVar4,2,uVar3,0);
  return;
}

// ===== 08015ec8 nop_08015ec8

void nop_08015ec8(void)

{
  return;
}

// ===== 08015ed2 Detail_Callback

undefined8 Detail_Callback(int param_1,int param_2)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  uint uVar4;
  short local_18;
  short local_16;
  short local_14;
  short local_12;
  
  if (param_2 != 0xb) {
    if (param_2 == 0xe) {
      if ((*(undefined4 **)(param_1 + 0xc))[1] != 0) {
        nop_08015ec8(**(undefined4 **)(param_1 + 0xc));
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
    }
    else if (param_2 == 0xf) {
      WM_GetClientRect(&local_18);
      piVar2 = DAT_0801635c;
      GUI_SetColor(*(undefined4 *)(*DAT_0801635c + 0x5c));
      WM_GetClientRect(&local_18);
      GUI_DrawRect(&local_18);
      for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1) {
        local_18 = local_18 + 1;
        local_14 = local_14 + -1;
        local_16 = local_16 + 1;
        local_12 = local_12 + -1;
        GUI_DrawRect(&local_18);
      }
      WM_GetClientRect(&local_18);
      local_18 = local_18 + 5;
      local_14 = local_14 + -5;
      local_16 = local_16 + 5;
      local_12 = local_12 + -5;
      GUI_DrawWithColor(&local_18,*(undefined4 *)(*piVar2 + 0x88));
      GUI_SetColor(*(undefined4 *)(*piVar2 + 0x8c));
      GUI_SetBkColor(*(undefined4 *)(*piVar2 + 0x88));
      GUI_SetFont(*DAT_08016350);
      cVar1 = *DAT_08016354;
      if (cVar1 == '\f') {
        uVar3 = Lang_GetString(0x29);
        Text_DrawInRect(uVar3,&local_18,0xe);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (cVar1 == '\r') {
        uVar3 = Lang_GetString(0x21);
        Text_DrawInRect(uVar3,&local_18,0xe);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (cVar1 == '\x0e') {
        uVar3 = Lang_GetString(0x1d);
        Text_DrawInRect(uVar3,&local_18,0xe);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
    }
    else {
      if (param_2 == 0x15) {
        *(undefined4 *)(param_1 + 0xc) = 0x1802;
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (param_2 == 0x1e) {
        *(undefined4 *)(param_1 + 0xc) = 0;
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (param_2 == 0x2f) {
        uVar3 = WM_GetDesktopWindow();
        WM_TimerRestartLocked(uVar3,0x401);
        Buzzer_PlayMelody(6);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (param_2 == 0x113) {
        WM_RestartTimer(*(undefined4 *)(param_1 + 0xc),500);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      WM_DefaultProc();
    }
  }
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 08016034 nop_08016034

void nop_08016034(void)

{
  return;
}

// ===== 080160c8 Ui_ShowMessageScreen

void Ui_ShowMessageScreen(void)

{
  char cVar1;
  undefined4 unaff_r4;
  
  Ui_ClearGradient();
  cVar1 = *DAT_08016354;
  if (((cVar1 == '\f') || (cVar1 == '\r')) || (cVar1 == '\x0e')) {
    if (DAT_08016354[1] == '\x01') {
      unaff_r4 = WM_CreateWindow(0x22,0,0xce,0x140,2,DAT_08016360,0);
    }
    else {
      unaff_r4 = WM_CreateWindow(0,0,0xf0,0xcd,2,DAT_08016360,0);
    }
  }
  else if (cVar1 == '\x0f') {
    if (DAT_08016354[1] == '\x01') {
      unaff_r4 = WM_CreateWindow(0x22,0,0xce,0x140,2,DAT_08016364,0);
    }
    else {
      unaff_r4 = WM_CreateWindow(0,0,0xf0,0xcd,2,DAT_08016364,0);
    }
  }
  WM_CreateTimer(unaff_r4,0,3000);
  WM_SetFocus(unaff_r4);
  return;
}

// ===== 08016178 Msg_OnClose

void Msg_OnClose(void)

{
  char cVar1;
  
  cVar1 = *(char *)(DAT_08016354 + 1);
  if (((cVar1 == '\x04') || (cVar1 == '\x05')) || (cVar1 == '\x06')) {
    Gui_GoHome();
    return;
  }
  return;
}

// ===== 08016196 Error_Screen

/* error code display */

void Error_Screen(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  uint uVar4;
  short local_1c;
  short local_1a;
  short local_18;
  short local_16;
  
  if (param_2 != 0xb) {
    if (param_2 == 0xe) {
      if ((*(undefined4 **)(param_1 + 0xc))[1] != 0) {
        Msg_OnClose(**(undefined4 **)(param_1 + 0xc));
      }
    }
    else if (param_2 == 0xf) {
      WM_GetClientRect(&local_1c);
      piVar3 = DAT_0801635c;
      GUI_DrawWithColor(&local_1c,*(undefined4 *)*DAT_0801635c);
      local_1c = local_1c + 10;
      local_18 = local_18 + -10;
      local_1a = local_1a + 0x3c;
      local_16 = local_16 + -0x3c;
      GUI_DrawWithColor(&local_1c,*(undefined4 *)(*piVar3 + 8));
      GUI_SetColor(*(undefined4 *)(*piVar3 + 0xc));
      GUI_SetBkColor(*(undefined4 *)(*piVar3 + 8));
      GUI_SetFont(*DAT_08016350);
      uVar2 = DAT_08016358;
      cVar1 = *(char *)(DAT_08016354 + 1);
      if (cVar1 == '\0') {
        uVar4 = (*DAT_08016368 + 0x32U) / 100;
        Ui_BuildGradient(0xffffff,*(undefined4 *)(*piVar3 + 8));
        GUI_DrawBitmap(DAT_0801636c,0x6e,0x82);
        local_1a = 0xa0;
        local_16 = 0xbe;
        vsprintf(uVar2,100,s__d__dV_<_d__d__d__dV>_08016388,uVar4 / 10,uVar4 % 10,4,8,0xe,0);
      }
      else if (cVar1 == '\x01') {
        vsprintf(DAT_08016358,100,&DAT_0801634c,s_No_Calibration_100__080163a0);
      }
      else if (cVar1 == '\x02') {
        vsprintf(DAT_08016358,100,s_Error__04d_080163b4,(int)*DAT_08016370);
      }
      else if (cVar1 == '\x04') {
        vsprintf(DAT_08016358,100,s_Unlock_Error__080163c0);
      }
      else if (cVar1 == '\x05') {
        vsprintf(DAT_08016358,100,&DAT_0801634c,s_H___S_mismatching_080163d0);
      }
      else if (cVar1 == '\x06') {
        vsprintf(DAT_08016358,100,&DAT_0801634c,s_SelfCheck_ERR_080163e4);
      }
      else {
        vsprintf(DAT_08016358,100,&DAT_0801634c,s_Unknow_Err_214__080163f4);
      }
      GUI_DispStringInRect(uVar2,&local_1c,0xe);
    }
    else if (param_2 == 0x15) {
      *(undefined4 *)(param_1 + 0xc) = 0x1802;
    }
    else if (param_2 == 0x1e) {
      *(undefined4 *)(param_1 + 0xc) = 0;
    }
    else if (param_2 != 0x113) {
      WM_DefaultProc();
    }
  }
  return;
}

// ===== 08016322 Ui_ShowErrorScreen

/* error melody 6 */

void Ui_ShowErrorScreen(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_08016374;
  WM_CreateWindow(0,0,0xf0,0x140);
  WM_SetFocus();
  Buzzer_PlayMelody(6,2,uVar1,0);
  return;
}

// ===== 08016404 Menu_SetDisabled

/* item bit in mask +0x20 */

void Menu_SetDisabled(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_080170f4 + 4) + 0x20);
  if (param_1 < *(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30)) {
    *puVar1 = 1 << (param_1 & 0xff) | *puVar1;
  }
  return;
}

// ===== 08016420 Menu_IsDisabled

uint Menu_IsDisabled(uint param_1)

{
  if (param_1 < *(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30)) {
    return ~-(uint)((*(uint *)(*(int *)(DAT_080170f4 + 4) + 0x20) >> (param_1 & 0xff) & 1) == 0) >>
           0x1f;
  }
  return 0;
}

// ===== 08016444 Menu_ClrDisabled

void Menu_ClrDisabled(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_080170f4 + 4) + 0x20);
  if (param_1 < *(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30)) {
    *puVar1 = *puVar1 & ~(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 08016462 Menu_SetHidden

/* item bit in mask +0x24 */

void Menu_SetHidden(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_080170f4 + 4) + 0x24);
  if (param_1 < *(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30)) {
    *puVar1 = 1 << (param_1 & 0xff) | *puVar1;
  }
  return;
}

// ===== 0801647e Menu_IsHidden

uint Menu_IsHidden(uint param_1)

{
  if (param_1 < *(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30)) {
    return ~-(uint)((*(uint *)(*(int *)(DAT_080170f4 + 4) + 0x24) >> (param_1 & 0xff) & 1) == 0) >>
           0x1f;
  }
  return 0;
}

// ===== 080164a2 Menu_ClrHidden

void Menu_ClrHidden(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_080170f4 + 4) + 0x24);
  if (param_1 < *(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30)) {
    *puVar1 = *puVar1 & ~(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 080164c0 Menu_SetChecked

/* id bit in mask +0x14 */

undefined4 Menu_SetChecked(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x14) =
         1 << (uVar1 & 0xff) | *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x14);
  }
  return unaff_r7;
}

// ===== 080164de Menu_IsChecked

longlong Menu_IsChecked(void)

{
  uint uVar1;
  uint unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    return CONCAT44(unaff_r7,~-(uint)((*(uint *)(*(int *)(DAT_080170f4 + 4) + 0x14) >>
                                       (uVar1 & 0xff) & 1) == 0) >> 0x1f);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 08016504 Menu_ClrChecked

undefined4 Menu_ClrChecked(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x14) =
         *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x14) & ~(1 << (uVar1 & 0xff));
  }
  return unaff_r7;
}

// ===== 0801654c Menu_SetChanged

/* id bit in mask +0x18 */

undefined4 Menu_SetChanged(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x18) =
         1 << (uVar1 & 0xff) | *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x18);
  }
  return unaff_r7;
}

// ===== 0801656a Menu_ClrChanged

undefined4 Menu_ClrChanged(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x18) =
         *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x18) & ~(1 << (uVar1 & 0xff));
  }
  return unaff_r7;
}

// ===== 0801658a Menu_IsChanged

longlong Menu_IsChanged(void)

{
  uint uVar1;
  uint unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    return CONCAT44(unaff_r7,~-(uint)((*(uint *)(*(int *)(DAT_080170f4 + 4) + 0x18) >>
                                       (uVar1 & 0xff) & 1) == 0) >> 0x1f);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 080165b0 Menu_SetRedraw

/* id bit in mask +0x1C */

undefined4 Menu_SetRedraw(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x1c) =
         1 << (uVar1 & 0xff) | *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x1c);
  }
  return unaff_r7;
}

// ===== 080165ce Menu_ClrRedraw

undefined4 Menu_ClrRedraw(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x1c) =
         *(uint *)(*(int *)(DAT_080170f4 + 4) + 0x1c) & ~(1 << (uVar1 & 0xff));
  }
  return unaff_r7;
}

// ===== 080165ee Menu_IsRedraw

longlong Menu_IsRedraw(void)

{
  uint uVar1;
  uint unaff_r7;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    return CONCAT44(unaff_r7,~-(uint)((*(uint *)(*(int *)(DAT_080170f4 + 4) + 0x1c) >>
                                       (uVar1 & 0xff) & 1) == 0) >> 0x1f);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 08016614 Menu_GetItemColors

undefined4 Menu_GetItemColors(undefined4 *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = DAT_080170f4;
  iVar5 = *(int *)(DAT_080170f4 + 4);
  iVar6 = (int)*(char *)((uint)*(byte *)(iVar5 + param_2 + 0x31) + iVar5 + 0x37);
  iVar2 = Menu_IsChecked(iVar6);
  if (iVar2 == 0) {
    if (*(ushort *)(iVar5 + 0xe) == param_2) {
      uVar3 = 0xffffff;
      if (*(char *)(iVar5 + 1) == '\0') {
        uVar4 = DAT_080170f8;
      }
      else {
        uVar4 = *(undefined4 *)(iVar5 + 0x58);
      }
      goto LAB_08016668;
    }
  }
  else if (*(ushort *)(iVar5 + 0xe) == param_2) {
    uVar3 = 0xffffff;
    uVar4 = DAT_080170fc;
    goto LAB_08016668;
  }
  uVar4 = 0xffffff;
  uVar3 = DAT_08017100;
LAB_08016668:
  param_1[3] = uVar3;
  param_1[4] = uVar4;
  if (iVar6 == 9) {
    *param_1 = DAT_08017104;
    uVar3 = Lang_GetString(3);
    param_1[1] = uVar3;
    uVar3 = DAT_08017108;
    sprintf(DAT_08017108,&DAT_0801713c);
    param_1[2] = uVar3;
  }
  else {
    (**(code **)(*(int *)(iVar1 + 4) + 0x5c))(param_1,iVar6);
  }
  return 1;
}

// ===== 080166a2 Menu_DrawItem

void Menu_DrawItem(uint param_1)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  ushort *puVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  short local_40;
  short local_3e;
  short local_3c;
  short local_3a;
  short local_38;
  short local_36;
  undefined2 local_34;
  short local_32;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  iVar3 = DAT_080170f4;
  iVar7 = *(int *)(DAT_080170f4 + 4);
  iVar6 = Menu_IsRedraw((int)*(char *)((uint)*(byte *)(iVar7 + param_1 + 0x31) + iVar7 + 0x37));
  Menu_ClrRedraw((int)*(char *)((uint)*(byte *)(iVar7 + param_1 + 0x31) + iVar7 + 0x37));
  Menu_GetItemColors(&local_30,param_1);
  GUI_SetBkColor(local_20);
  GUI_SetColor(local_24);
  GUI_SetFont(*DAT_0801710c);
  local_40 = 5;
  local_3c = 0xea;
  local_3a = (short)param_1 * 0x34;
  local_3e = local_3a + 0x23;
  local_3a = local_3a + 0x56;
  iVar7 = Menu_IsDisabled(param_1);
  if (iVar7 == 1) {
    Menu_ClrDisabled(param_1);
    GUI_DrawWithColor(&local_40,local_20);
  }
  sVar1 = *DAT_08017110;
  local_40 = local_40 + 5;
  if ((local_30 != 0) && (iVar6 == 0)) {
    sVar5 = local_3e + 2;
    local_3a = local_3e + 0x1b;
    local_3c = sVar1 + local_40;
    local_3e = sVar5;
    if (*(ushort *)(*(int *)(iVar3 + 4) + 0xe) != param_1) {
      GUI_SetColor(DAT_08017100);
    }
    Text_DrawWrapped(&local_40,local_30,0xe);
    local_3e = local_3e + -2;
  }
  if ((local_2c != 0) && (iVar6 == 0)) {
    local_38 = sVar1 + local_40 + 5;
    local_34 = 0xea;
    local_36 = local_3e + 1;
    local_32 = local_3e + 0x1a;
    GUI_SetBkColor(local_20);
    GUI_SetColor(local_24);
    Text_DrawInRect(local_2c,&local_38,0xc);
  }
  if (local_28 != 0) {
    local_38 = sVar1 + local_40 + 5;
    local_34 = 0xe4;
    local_36 = local_3e + 0x1b;
    local_32 = local_3e + 0x33;
    if (iVar6 == 1) {
      GUI_SetColor(DAT_08017114);
      Text_DrawGradientAligned(local_28,&local_38,0xc);
    }
    else if (*DAT_08017118 == '\x10') {
      if (*(ushort *)(*(int *)(iVar3 + 4) + 0xe) == param_1) {
        GUI_SetColor(DAT_08017114);
      }
      else {
        GUI_SetColor(DAT_080170f8);
      }
      Text_DrawInRect(local_28,&local_38,0xc);
    }
  }
  puVar4 = DAT_0801711c;
  iVar6 = *(int *)(iVar3 + 4);
  if ((*(char *)(iVar6 + 1) == '\0') && (*(ushort *)(iVar6 + 0xe) == param_1)) {
    iVar6 = (uint)*(ushort *)(iVar6 + 6) - (uint)*DAT_0801711c;
    if (DAT_08017118[1] == '\x02') {
      iVar6 = iVar6 + -0x22;
    }
    iVar7 = (int)local_3a;
    uVar2 = DAT_0801711c[1];
    GUI_SetBkColor(DAT_080170fc);
    GUI_SetColor(DAT_08017114);
    GUI_DrawBitmap(puVar4,iVar6,iVar7 + (0x1a - uVar2 >> 1));
  }
  WM_GetClientRect(&local_40);
  iVar6 = DAT_08017120;
  local_40 = local_40 + 1;
  local_3c = local_3c + -1;
  local_3a = local_3a + -3;
  local_3e = (local_3a - *(short *)(DAT_08017120 + 2)) + 1;
  if ((*DAT_08017118 == '\x10') && (*(char *)(iVar3 + 1) == '\x01')) {
    GUI_SetColor(DAT_08017124);
    GUI_SetBkColor(0xffffff);
    Text_DrawWrapped(&local_40,iVar6,0xe);
  }
  else {
    GUI_DrawWithColor(&local_40,0xffffff);
  }
  return;
}

// ===== 080168ee Menu_OnKey

void Menu_OnKey(int param_1,int param_2)

{
  ushort uVar1;
  char cVar2;
  int *piVar3;
  ushort *puVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar6 = DAT_080170f4;
  *(undefined4 *)(*(int *)(DAT_080170f4 + 4) + 0x28) = 0;
  *(undefined4 *)(*(int *)(iVar6 + 4) + 0x2c) = 0;
  if (param_1 == 0x11) {
    puVar4 = (ushort *)(*(int *)(iVar6 + 4) + 0xe);
    uVar1 = *puVar4;
    if (*(char *)(*(int *)(iVar6 + 4) + (uint)uVar1 + 0x31) != '\0') {
      if (uVar1 == 0) {
        *(undefined1 *)(iVar6 + 1) = 1;
        for (iVar8 = 0; iVar9 = *(int *)(iVar6 + 4), iVar8 < (int)(uint)*(byte *)(iVar9 + 0x30);
            iVar8 = iVar8 + 1) {
          *(char *)(iVar9 + iVar8 + 0x31) = *(char *)(iVar9 + iVar8 + 0x31) + -1;
          Menu_SetHidden(iVar8);
          Menu_ClrDisabled(iVar8);
        }
        iVar8 = Menu_IsChecked((int)*(char *)((uint)*(byte *)(iVar9 + 0x31) + iVar9 + 0x37));
        iVar5 = Menu_IsChecked((int)*(char *)((uint)*(byte *)(iVar9 + 0x32) + iVar9 + 0x37));
        if (iVar8 != iVar5) {
          Menu_SetDisabled(*(undefined2 *)(iVar9 + 0xe));
        }
      }
      else {
        *puVar4 = uVar1 - 1;
        Menu_SetDisabled(*(undefined2 *)(*(int *)(iVar6 + 4) + 0xe));
        Menu_SetDisabled(*(ushort *)(*(int *)(iVar6 + 4) + 0xe) + 1);
        Menu_SetHidden(*(undefined2 *)(*(int *)(iVar6 + 4) + 0xe));
        Menu_SetHidden(*(ushort *)(*(int *)(iVar6 + 4) + 0xe) + 1);
      }
      if (*(char *)(*(int *)(iVar6 + 4) + (uint)*(ushort *)(*(int *)(iVar6 + 4) + 0xe) + 0x31) ==
          '\0') {
        if (param_2 == 1) {
          Buzzer_PlayMelody(2);
        }
        else {
          Buzzer_PlayMelody(4);
        }
      }
      else {
        Buzzer_PlayMelody(2);
      }
      *(undefined1 *)(*(int *)(iVar6 + 4) + 3) = 1;
      **(undefined1 **)(iVar6 + 4) = 1;
      WM_TimerRestartLocked(*(undefined4 *)(iVar6 + 8),0x401);
      return;
    }
    if (param_2 == 1) {
      Buzzer_PlayMelody(4);
      return;
    }
  }
  else if (param_1 == 0x13) {
    iVar8 = *(int *)(iVar6 + 4);
    puVar4 = (ushort *)(iVar8 + 0xe);
    cVar2 = *(char *)((uint)*(byte *)((uint)*puVar4 + iVar8 + 0x31) + iVar8 + 0x37);
    for (uVar7 = 0; (int)(uVar7 & 0xff) < (int)(*(byte *)(iVar8 + 0x30) - 1);
        uVar7 = (uVar7 & 0xff) + 1) {
      uVar1 = *puVar4;
      if (uVar1 == 0) {
        if (cVar2 == '\v') {
          *(undefined1 *)(iVar6 + 1) = 0;
        }
        else {
          *(undefined1 *)(iVar6 + 1) = 1;
        }
        break;
      }
      if (uVar1 == 1) {
        if (cVar2 == '\n') {
          *(undefined1 *)(iVar6 + 1) = 0;
        }
        else {
          *(undefined1 *)(iVar6 + 1) = 1;
        }
        break;
      }
      if (uVar1 == 2) {
        if (cVar2 == '\x04') {
          *(undefined1 *)(iVar6 + 1) = 0;
        }
        else {
          *(undefined1 *)(iVar6 + 1) = 1;
        }
        break;
      }
      if (uVar1 == 3) {
        if (cVar2 == '\r') {
          *(undefined1 *)(iVar6 + 1) = 0;
        }
        else {
          *(undefined1 *)(iVar6 + 1) = 1;
        }
        break;
      }
      if (uVar1 == 4) {
        if (cVar2 == '\t') {
          *(undefined1 *)(iVar6 + 1) = 0;
        }
        else {
          *(undefined1 *)(iVar6 + 1) = 1;
        }
        break;
      }
    }
    uVar1 = *puVar4;
    if ((uint)*(byte *)(iVar8 + (uint)uVar1 + 0x31) != *(ushort *)(iVar8 + 0x10) - 1) {
      if ((int)(uint)uVar1 < (int)(*(byte *)(iVar8 + 0x30) - 1)) {
        *puVar4 = uVar1 + 1;
        Menu_SetDisabled(*(undefined2 *)(*(int *)(iVar6 + 4) + 0xe));
        Menu_SetDisabled(*(ushort *)(*(int *)(iVar6 + 4) + 0xe) - 1);
        Menu_SetHidden(*(undefined2 *)(*(int *)(iVar6 + 4) + 0xe));
        Menu_SetHidden(*(ushort *)(*(int *)(iVar6 + 4) + 0xe) - 1);
      }
      else {
        iVar8 = 0;
        while( true ) {
          iVar9 = *(int *)(iVar6 + 4);
          if ((int)(uint)*(byte *)(iVar9 + 0x30) <= iVar8) break;
          *(char *)(iVar9 + iVar8 + 0x31) = *(char *)(iVar9 + iVar8 + 0x31) + '\x01';
          Menu_SetHidden(iVar8);
          Menu_ClrDisabled(iVar8);
          iVar8 = iVar8 + 1;
        }
        iVar8 = Menu_IsChecked((int)*(char *)((uint)*(byte *)((uint)*(byte *)(iVar9 + 0x30) + iVar9
                                                             + 0x30) + iVar9 + 0x37));
        iVar5 = Menu_IsChecked((int)*(char *)((uint)*(byte *)((uint)*(byte *)(iVar9 + 0x30) + iVar9
                                                             + 0x2f) + iVar9 + 0x37));
        if (iVar8 != iVar5) {
          Menu_SetDisabled(*(undefined2 *)(iVar9 + 0xe));
        }
      }
      iVar8 = *(int *)(iVar6 + 4);
      if ((uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 + 0x31) ==
          *(ushort *)(iVar8 + 0x10) - 1) {
        *(undefined1 *)(iVar6 + 1) = 0;
        if (param_2 == 1) {
          Buzzer_PlayMelody(3);
        }
        else {
          Buzzer_PlayMelody(4);
        }
      }
      else {
        Buzzer_PlayMelody(3);
      }
      *(undefined1 *)(*(int *)(iVar6 + 4) + 3) = 1;
      **(undefined1 **)(iVar6 + 4) = 2;
      WM_TimerRestartLocked(*(undefined4 *)(iVar6 + 8),0x401);
      return;
    }
    if (param_2 == 1) {
      Buzzer_PlayMelody(4);
      return;
    }
  }
  else if (param_1 == 0xd) {
    iVar8 = *(int *)(iVar6 + 4);
    uVar7 = (uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 + 0x31);
    iVar9 = 2;
    iVar8 = Menu_IsChecked((int)*(char *)(iVar8 + uVar7 + 0x37));
    piVar3 = DAT_08017128;
    if (iVar8 == 0) {
      memset(*DAT_08017128,0x34,0);
      *(undefined1 *)(*piVar3 + 0x14) = 6;
      *(undefined2 *)(*piVar3 + 0x10) = 1;
      *(undefined2 *)(*piVar3 + 0xe) = 0;
      *(undefined1 *)(*piVar3 + 0x12) = 6;
      iVar9 = (**(code **)(*(int *)(iVar6 + 4) + 0x60))
                        ((int)*(char *)(*(int *)(iVar6 + 4) + uVar7 + 0x37));
    }
    if (iVar9 == 0) {
      Menu_SetChanged((int)*(char *)(*(int *)(iVar6 + 4) + uVar7 + 0x37));
      Menu_SetDisabled(*(undefined2 *)(*(int *)(iVar6 + 4) + 0xe));
      Menu_SetHidden(*(undefined2 *)(*(int *)(iVar6 + 4) + 0xe));
      iVar8 = *(int *)(iVar6 + 4);
      *(ushort *)(iVar8 + 0xc) = (ushort)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 + 0x31);
      *(undefined1 *)(*(int *)(iVar6 + 4) + 1) = 0;
      *(undefined2 *)(*(int *)(iVar6 + 4) + 6) = 0x78;
    }
    else {
      iVar6 = *(int *)(iVar6 + 8);
      if (iVar9 == 1) {
        if (iVar6 != 0) {
          Ui_DeleteAllWindows();
          return;
        }
      }
      else if (iVar6 != 0) {
        WM_TimerRestartLocked(iVar6,0x401);
        return;
      }
    }
  }
  return;
}

// ===== 08016c28 Menu_DrawTitle

void Menu_DrawTitle(void)

{
  byte bVar1;
  short sVar2;
  ushort *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_SetColor(0);
  GUI_SetBkColor(0xffffff);
  GUI_SetFont(*DAT_0801710c);
  uVar5 = DAT_08017108;
  iVar4 = DAT_080170f4;
  vsprintf(DAT_08017108,100,&DAT_08016c88,*(undefined4 *)(*(int *)(DAT_080170f4 + 4) + 0x54));
  iVar8 = 0x15;
  puVar3 = *(ushort **)(*(int *)(iVar4 + 4) + 0x50);
  if (puVar3 != (ushort *)0x0) {
    iVar8 = *puVar3 + 0x15;
  }
  iVar4 = GUI_GetFontSizeY();
  GUI_DispStringAt(uVar5,iVar8,(0x1e - iVar4) / 2);
  iVar4 = GUI__GetBaseline();
  iVar8 = *DAT_0801e1a4;
  iVar4 = *(short *)(iVar8 + 0x24) - iVar4;
  bVar1 = *(byte *)(*(int *)(iVar8 + 0x1c) + 0x19);
  sVar2 = *(short *)(iVar8 + 0x22);
  GUI_Lock();
  uVar5 = LCD__CallDriver(4);
  iVar8 = *(int *)(*(int *)(DAT_08021744 + 0xc) + 0x4c);
  iVar6 = *(int *)(*(int *)(DAT_08021744 + 0xc) + 0x50);
  iVar9 = sVar2 + iVar8;
  iVar8 = iVar8 + 4000;
  iVar7 = iVar4 + iVar6;
  iVar6 = iVar4 + -1 + (uint)bVar1 + iVar6;
  local_20 = (undefined2)iVar9;
  local_1c = (undefined2)iVar8;
  local_1e = (undefined2)iVar7;
  local_1a = (undefined2)iVar6;
  iVar4 = WM__InitIVRSearch(&local_20);
  while (iVar4 != 0) {
    LCD_FillRect(iVar9,iVar7,iVar8,iVar6);
    iVar4 = WM__GetNextIVR();
  }
  LCD__CallDriver(uVar5);
  GUI_Unlock();
  return;
}

// ===== 08016c8c Menu_Callback

undefined8 Menu_Callback(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  code *pcVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  short sStack_28;
  undefined2 uStack_26;
  short sStack_24;
  undefined2 uStack_22;
  
  iVar2 = DAT_080170f4;
  sStack_24 = (short)param_4;
  uStack_22 = (undefined2)((uint)param_4 >> 0x10);
  sStack_28 = (short)param_3;
  uStack_26 = (undefined2)((uint)param_3 >> 0x10);
  iVar3 = *param_1;
  if (iVar3 == 1) {
    uVar7 = 0;
    iVar3 = *(int *)(DAT_080170f4 + 4);
    uVar9 = (uint)*(ushort *)(iVar3 + 0x10);
    uVar5 = (uint)*(byte *)(iVar3 + 0x30);
    if ((uVar5 < uVar9) &&
       (uVar7 = (uint)*(ushort *)(iVar3 + 0xc), (int)uVar9 <= (int)(uVar5 + uVar7 + -1))) {
      uVar7 = uVar9 - uVar5;
    }
    if (uVar5 < uVar9) {
      uVar9 = uVar5;
    }
    for (uVar5 = 0; uVar5 < uVar9; uVar5 = uVar5 + 1) {
      *(char *)(*(int *)(iVar2 + 4) + uVar5 + 0x31) = (char)uVar7 + (char)uVar5;
      Menu_ClrDisabled(uVar5);
      Menu_ClrHidden(uVar5);
      iVar3 = *(int *)(iVar2 + 4);
      if (*(ushort *)(iVar3 + 0xc) == (ushort)*(byte *)(iVar3 + uVar5 + 0x31)) {
        *(short *)(iVar3 + 0xe) = (short)uVar5;
        Menu_SetDisabled(uVar5);
      }
    }
  }
  else if (iVar3 == 0xb) {
    *(undefined4 *)(DAT_080170f4 + 8) = 0;
    *(undefined1 *)(iVar2 + 1) = 1;
  }
  else if (iVar3 == 0xe) {
    if (*(int *)(param_1[3] + 4) != 0) {
      *(undefined2 *)(*(int *)(DAT_080170f4 + 4) + 8) = 0;
      Menu_OnKey(*(undefined4 *)param_1[3],((undefined4 *)param_1[3])[1]);
    }
  }
  else if (iVar3 == 0xf) {
    WM_GetClientRect(&sStack_28);
    GUI_DrawWithColor(&sStack_28,0xffffff);
    GUI_SetColor(DAT_08017100);
    GUI_SetBkColor(0xffffff);
    GUI_SetFont(*DAT_0801710c);
    if ((*(char *)(DAT_08017118 + 1) != '\x02') && (*(char *)(DAT_08017118 + 1) != '\x01')) {
      iVar3 = *(int *)(*(int *)(iVar2 + 4) + 0x50);
      if (iVar3 != 0) {
        GUI_DrawBitmap(iVar3,0xb,(0x22 - *(ushort *)(iVar3 + 2) >> 1) - 1);
      }
      Menu_DrawTitle();
    }
    GUI_SetColor(DAT_0801712c);
    WM_GetClientRect(&sStack_28);
    GUI_DrawVLine(0x20,sStack_28 + 5,sStack_24 + -5);
    uVar9 = (uint)*(ushort *)(*(int *)(iVar2 + 4) + 0x10);
    uVar5 = (uint)*(byte *)(*(int *)(iVar2 + 4) + 0x30);
    if (uVar5 < uVar9) {
      uVar9 = uVar5;
    }
    for (iVar3 = 0; iVar3 < (int)uVar9; iVar3 = iVar3 + 1) {
      Menu_DrawItem(iVar3);
    }
    **(undefined1 **)(iVar2 + 4) = 0;
  }
  else if (iVar3 == 0x15) {
    param_1[3] = 0x1800;
  }
  else if (iVar3 == 0x1e) {
    *(char *)(*(int *)(DAT_080170f4 + 4) + 1) = (char)param_1[3];
    param_1[3] = 0;
  }
  else if (iVar3 == 0x2f) {
    bVar1 = false;
    uVar9 = (uint)*(ushort *)(*(int *)(DAT_080170f4 + 4) + 0x10);
    uVar5 = (uint)*(byte *)(*(int *)(DAT_080170f4 + 4) + 0x30);
    if (uVar5 < uVar9) {
      uVar9 = uVar5;
    }
    for (uVar5 = 0; iVar3 = *(int *)(iVar2 + 4), uVar5 < uVar9; uVar5 = uVar5 + 1) {
      iVar8 = Menu_IsChanged((int)*(char *)((uint)*(byte *)(iVar3 + uVar5 + 0x31) + iVar3 + 0x37));
      if (iVar8 == 1) {
        Menu_ClrChanged((int)*(char *)((uint)*(byte *)(iVar3 + uVar5 + 0x31) + iVar3 + 0x37));
        Menu_SetHidden(uVar5);
        if (uVar5 == *(ushort *)(*(int *)(iVar2 + 4) + 0xe)) {
          Menu_SetDisabled(uVar5);
        }
        bVar1 = true;
      }
    }
    if (*(char *)(iVar3 + 2) == '\x01') {
      bVar1 = true;
    }
    if (bVar1) {
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      WM_TimerRestartLocked(param_1[1],0x401);
    }
    uVar4 = WM_GetDesktopWindow();
    WM_TimerRestartLocked(uVar4,0x401);
  }
  else if (iVar3 == 0x113) {
    WM_RestartTimer(param_1[3],500);
    Ui_SampleBoardFlags();
    Ui_RefreshChannelMasks();
    Job_UpdateRunFlags();
    Job_DispatchStarts();
    if (*DAT_08017130 == '\0') {
      Menu_ClrChecked(4);
    }
    else {
      Menu_SetChecked(4);
    }
    pcVar6 = *(code **)(*(int *)(iVar2 + 4) + 0x68);
    if (pcVar6 != (code *)0x0) {
      iVar3 = (*pcVar6)();
      if (iVar3 != 0) goto LAB_08017004;
      iVar3 = *(int *)(iVar2 + 4);
      if (*(char *)(iVar3 + 1) == '\x01') {
        bVar1 = false;
        uVar9 = (uint)*(ushort *)(iVar3 + 0x10);
        if ((uint)*(byte *)(iVar3 + 0x30) < (uint)*(ushort *)(iVar3 + 0x10)) {
          uVar9 = (uint)*(byte *)(iVar3 + 0x30);
        }
        for (uVar5 = 0; uVar5 < uVar9; uVar5 = uVar5 + 1) {
          iVar8 = *(int *)(iVar2 + 4);
          iVar3 = Menu_IsChanged((int)*(char *)((uint)*(byte *)(iVar8 + uVar5 + 0x31) + iVar8 + 0x37
                                               ));
          if (iVar3 == 1) {
            Menu_ClrChanged((int)*(char *)((uint)*(byte *)(iVar8 + uVar5 + 0x31) + iVar8 + 0x37));
            Menu_SetRedraw((int)*(char *)(*(int *)(iVar2 + 4) +
                                          (uint)*(byte *)(*(int *)(iVar2 + 4) + uVar5 + 0x31) + 0x37
                                         ));
            Menu_SetHidden(uVar5);
            bVar1 = true;
          }
        }
        if (bVar1) {
          WM_TimerRestartLocked(param_1[1],0x401);
        }
      }
    }
    iVar3 = *(int *)(iVar2 + 4);
    if (*(short *)(iVar3 + 10) != 0) {
      *(short *)(iVar3 + 8) = *(short *)(iVar3 + 8) + 1;
      if (*(ushort *)(*(int *)(iVar2 + 4) + 10) <= *(ushort *)(*(int *)(iVar2 + 4) + 8)) {
        Buzzer_PlayMelody(1);
        (**(code **)(*(int *)(iVar2 + 4) + 100))();
      }
    }
  }
  else if (iVar3 == 0x401) {
    uVar4 = WM_SelectWindow(param_1[1]);
    if (*(char *)(*(int *)(iVar2 + 4) + 2) == '\x01') {
      *(undefined1 *)(*(int *)(iVar2 + 4) + 2) = 0;
      Menu_DrawTitle();
    }
    if (*(char *)(*(int *)(iVar2 + 4) + 3) == '\x01') {
      *(undefined1 *)(*(int *)(iVar2 + 4) + 3) = 0;
    }
    iVar8 = *(int *)(iVar2 + 4);
    iVar3 = Menu_IsRedraw((int)*(char *)((uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 +
                                                        0x31) + iVar8 + 0x37));
    if (iVar3 == 1) {
      Menu_SetHidden(*(undefined2 *)(iVar8 + 0xe));
    }
    uVar9 = (uint)*(ushort *)(*(int *)(iVar2 + 4) + 0x10);
    uVar5 = (uint)*(byte *)(*(int *)(iVar2 + 4) + 0x30);
    if (uVar5 < uVar9) {
      uVar9 = uVar5;
    }
    for (uVar5 = 0; uVar5 < uVar9; uVar5 = uVar5 + 1) {
      iVar3 = Menu_IsHidden(uVar5);
      if (iVar3 == 1) {
        Menu_ClrHidden(uVar5);
        Menu_DrawItem(uVar5);
      }
    }
    *(undefined4 *)(*(int *)(iVar2 + 4) + 0x18) = 0;
    *(undefined4 *)(*(int *)(iVar2 + 4) + 0x1c) = 0;
    WM_SelectWindow(uVar4);
  }
  else {
    WM_DefaultProc(param_1);
  }
LAB_08017004:
  return CONCAT26(uStack_22,CONCAT24(sStack_24,CONCAT22(uStack_26,sStack_28)));
}

// ===== 08017008 Ui_OpenMenu

void Ui_OpenMenu(undefined1 param_1,undefined1 param_2)

{
  undefined1 *puVar1;
  
  Gui_ShowScreen(0x10,param_1);
  puVar1 = DAT_080170f4;
  *DAT_080170f4 = param_2;
  *(undefined4 *)(puVar1 + 8) = 0;
  return;
}

// ===== 08017020 Menu_AddItem

void Menu_AddItem(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = DAT_080170f4;
  *(undefined1 *)
   (*(int *)(DAT_080170f4 + 4) + (uint)*(ushort *)(*(int *)(DAT_080170f4 + 4) + 0x10) + 0x37) =
       param_1;
  *(short *)(*(int *)(iVar1 + 4) + 0x10) = *(short *)(*(int *)(iVar1 + 4) + 0x10) + 1;
  return;
}

// ===== 08017036 Menu_FindItem

/* returns index or 100 */

uint Menu_FindItem(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    if (*(ushort *)(*(int *)(DAT_080170f4 + 4) + 0x10) <= uVar1) {
      return 100;
    }
    if (*(char *)(*(int *)(DAT_080170f4 + 4) + uVar1 + 0x37) == param_1) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 0801705a Ui_ShowSettingsMenu

void Ui_ShowSettingsMenu(void)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  Ui_ClearGradient();
  iVar3 = DAT_08017134;
  pcVar1 = DAT_080170f4;
  *(int *)(DAT_080170f4 + 4) = DAT_08017134;
  *(undefined1 *)(iVar3 + 5) = 0x28;
  *(undefined1 *)(iVar3 + 5) = 6;
  *(undefined4 *)(iVar3 + 0x68) = 0;
  *(undefined2 *)(iVar3 + 10) = 0;
  *(undefined1 *)(iVar3 + 0x30) = 5;
  if (*(char *)(DAT_08017118 + 1) == '\0') {
    Menu_BuildItems();
  }
  else if (*(char *)(DAT_08017118 + 1) == '\x03') {
    MenuFactory_Build();
  }
  uVar2 = Menu_FindItem((int)*pcVar1);
  *(undefined2 *)(*(int *)(pcVar1 + 4) + 0xc) = uVar2;
  iVar3 = *(int *)(pcVar1 + 4);
  if (*(ushort *)(iVar3 + 0x10) <= *(ushort *)(iVar3 + 0xc)) {
    *(undefined2 *)(iVar3 + 0xc) = 0;
  }
  uVar4 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_08017138,0);
  *(undefined4 *)(pcVar1 + 8) = uVar4;
  *(undefined1 *)(*(int *)(pcVar1 + 4) + 1) = 1;
  *(undefined2 *)(*(int *)(pcVar1 + 4) + 8) = 0;
  WM_CreateTimer(*(undefined4 *)(pcVar1 + 8),0,500,0);
  WM_SetFocus(*(undefined4 *)(pcVar1 + 8));
  return;
}

// ===== 08017144 List_SetSelected

void List_SetSelected(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_08017770;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x15) = (byte)(1 << (param_1 & 0xff)) | *(byte *)(iVar1 + 0x15);
  }
  return;
}

// ===== 0801715e List_IsSelected

uint List_IsSelected(uint param_1)

{
  if (param_1 < *(ushort *)(*DAT_08017770 + 0xc)) {
    return ~-(uint)(((uint)*(byte *)(*DAT_08017770 + 0x15) & 1 << (param_1 & 0xff)) == 0) >> 0x1f;
  }
  return 0;
}

// ===== 08017184 List_ClrSelected

void List_ClrSelected(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_08017770;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x15) = *(byte *)(iVar1 + 0x15) & ~(byte)(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 080171a0 List_SetMarked

void List_SetMarked(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_08017770;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x16) = (byte)(1 << (param_1 & 0xff)) | *(byte *)(iVar1 + 0x16);
  }
  return;
}

// ===== 080171ba List_IsMarked

uint List_IsMarked(uint param_1)

{
  if (param_1 < *(ushort *)(*DAT_08017770 + 0xc)) {
    return ~-(uint)(((uint)*(byte *)(*DAT_08017770 + 0x16) & 1 << (param_1 & 0xff)) == 0) >> 0x1f;
  }
  return 0;
}

// ===== 080171e0 List_ClrMarked

void List_ClrMarked(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_08017770;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & ~(byte)(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 080171fc List_DrawItem

void List_DrawItem(uint param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  short local_40;
  short local_3e;
  undefined2 local_3c;
  short local_3a;
  int local_38;
  undefined1 *local_34;
  undefined4 local_30;
  
  iVar8 = DAT_08017778;
  piVar5 = DAT_08017774;
  piVar4 = DAT_08017770;
  iVar6 = *DAT_08017774;
  cVar1 = *(char *)(iVar6 + (uint)*(byte *)((uint)*(ushort *)(iVar6 + 0xe) + iVar6 + 0x31) + 0x37);
  iVar6 = 0x22;
  if (*(char *)(DAT_08017778 + 1) == '\x01') {
    iVar6 = 0x1c;
  }
  iVar9 = *DAT_08017770;
  if (*(ushort *)(iVar9 + 8) == param_1) {
    iVar9 = (**(code **)(iVar9 + 0x30))(*(undefined2 *)(iVar9 + param_1 * 2 + 0x18));
    uVar11 = 0xffffff;
    if (iVar9 == 0) {
      uVar12 = DAT_0801777c;
    }
    else {
      uVar12 = *(undefined4 *)(*piVar5 + 0x58);
    }
  }
  else {
    uVar11 = DAT_08017780;
    uVar12 = DAT_08017784;
  }
  local_38 = 0;
  local_34 = (undefined1 *)0x0;
  local_30 = 0;
  iVar9 = *piVar4;
  uVar7 = (uint)*(ushort *)(iVar9 + param_1 * 2 + 0x18);
  if (uVar7 == 0xffff) {
    local_34 = &LAB_080175a0;
  }
  else {
    iVar10 = *piVar5;
    (**(code **)(iVar9 + 0x28))
              (&local_38,param_1,
               (uint)*(ushort *)(iVar9 + 0x10) * (*(ushort *)(iVar9 + 0xe) + uVar7),
               (int)*(char *)(iVar10 + (uint)*(byte *)((uint)*(ushort *)(iVar10 + 0xe) + iVar10 +
                                                      0x31) + 0x37));
  }
  GUI_SetBkColor(uVar12);
  GUI_SetColor(uVar11);
  GUI_SetFont(*DAT_08017788);
  WM_GetClientRect(&local_40);
  local_40 = local_40 + 7;
  local_3c = 0x71;
  sVar2 = (short)iVar6;
  sVar3 = (short)param_1;
  if (*(char *)(iVar8 + 1) != '\0') {
    local_3e = sVar2 * sVar3;
    goto LAB_0801731e;
  }
  if (cVar1 != '\n') {
    if (cVar1 == '\0') {
      local_3e = sVar2 * sVar3 + 100;
      goto LAB_0801731e;
    }
    if (cVar1 != '\x01') goto LAB_0801731e;
    iVar8 = Settings_IsCharge();
    if (iVar8 == 0) {
      local_3e = sVar2 * sVar3 + 0x28;
      goto LAB_0801731e;
    }
  }
  local_3e = sVar2 * sVar3 + 0x14;
LAB_0801731e:
  local_3a = local_3e + sVar2 + -1;
  iVar8 = List_IsSelected(param_1);
  if (iVar8 == 1) {
    List_ClrSelected(param_1);
    GUI_DrawWithColor(&local_40,uVar12);
  }
  if (local_34 != (undefined1 *)0x0) {
    Text_DrawInRect(local_34,&local_40,0xe);
  }
  if (local_38 != 0) {
    GUI_DrawBitmap(local_38,local_40 + 3,
                   (int)local_3e + (int)(iVar6 - (uint)*(ushort *)(local_38 + 2)) / 2);
  }
  return;
}

// ===== 0801737a List_OnKey

void List_OnKey(int param_1,int param_2)

{
  ushort uVar1;
  int *piVar2;
  int *piVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar3 = DAT_08017774;
  *(undefined4 *)(*DAT_08017774 + 0x2c) = 0;
  piVar2 = DAT_08017770;
  if (param_1 == 0x11) {
    iVar6 = *DAT_08017770;
    uVar1 = *(ushort *)(iVar6 + 8);
    if (*(short *)(iVar6 + (uint)uVar1 * 2 + 0x18) == 0) {
      if (param_2 == 1) {
        Buzzer_PlayMelody(4);
        return;
      }
      return;
    }
    if (uVar1 == 0) {
      *(short *)(iVar6 + 0x18) = *(short *)(iVar6 + 0x18) + -1;
      List_SetMarked(0);
      List_ClrSelected(0);
      for (iVar6 = 1; iVar7 = *piVar2, iVar6 < (int)(uint)*(ushort *)(iVar7 + 0xc);
          iVar6 = iVar6 + 1) {
        iVar5 = iVar7 + iVar6 * 2;
        if (*(short *)(iVar5 + 0x18) == -1) {
          if ((int)(uint)*(ushort *)(iVar5 + 0x16) < (int)(*(ushort *)(iVar7 + 10) - 1)) {
            *(ushort *)(iVar5 + 0x18) = *(ushort *)(iVar5 + 0x16) + 1;
          }
        }
        else {
          *(short *)(iVar5 + 0x18) = *(short *)(iVar5 + 0x18) + -1;
        }
        List_SetMarked(iVar6);
        List_ClrSelected(iVar6);
      }
    }
    else {
      *(ushort *)(iVar6 + 8) = uVar1 - 1;
      List_SetSelected(*(undefined2 *)(*piVar2 + 8));
      List_SetSelected(*(ushort *)(*piVar2 + 8) + 1);
      List_SetMarked(*(undefined2 *)(*piVar2 + 8));
      List_SetMarked(*(ushort *)(*piVar2 + 8) + 1);
    }
    if (*(short *)(*piVar2 + (uint)*(ushort *)(*piVar2 + 8) * 2 + 0x18) == 0) {
      if (param_2 == 1) {
        Buzzer_PlayMelody(2);
      }
      else {
        Buzzer_PlayMelody(4);
      }
    }
    else {
      Buzzer_PlayMelody(2);
    }
  }
  else {
    if (param_1 != 0x13) {
      if (param_1 == 0xd) {
        iVar6 = *DAT_08017770;
        iVar6 = (**(code **)(iVar6 + 0x30))
                          (*(undefined2 *)(iVar6 + (uint)*(ushort *)(iVar6 + 8) * 2 + 0x18));
        if (iVar6 == 1) {
          iVar7 = *piVar2;
          iVar6 = *piVar3;
          (**(code **)(iVar7 + 0x2c))
                    ((uint)*(ushort *)(iVar7 + 0x10) *
                     ((uint)*(ushort *)(iVar7 + (uint)*(ushort *)(iVar7 + 8) * 2 + 0x18) +
                     (uint)*(ushort *)(iVar7 + 0xe)),
                     (int)*(char *)(iVar6 + (uint)*(byte *)((uint)*(ushort *)(iVar6 + 0xe) + iVar6 +
                                                           0x31) + 0x37));
          if (*DAT_08017790 == 0) {
            return;
          }
          Ui_RestorePrevScreen();
        }
      }
      goto LAB_08017510;
    }
    iVar6 = *DAT_08017770;
    uVar1 = *(ushort *)(iVar6 + 8);
    if ((uint)*(ushort *)(iVar6 + (uint)uVar1 * 2 + 0x18) == *(ushort *)(iVar6 + 10) - 1) {
      if (param_2 == 1) {
        Buzzer_PlayMelody(4);
        return;
      }
      return;
    }
    if ((int)(uint)uVar1 < (int)(*(ushort *)(iVar6 + 0xc) - 1)) {
      *(ushort *)(iVar6 + 8) = uVar1 + 1;
      List_SetSelected(*(undefined2 *)(*piVar2 + 8));
      List_SetSelected(*(ushort *)(*piVar2 + 8) - 1);
      List_SetMarked(*(undefined2 *)(*piVar2 + 8));
      List_SetMarked(*(ushort *)(*piVar2 + 8) - 1);
    }
    else {
      for (iVar6 = 0; iVar6 < (int)(uint)*(ushort *)(*piVar2 + 0xc); iVar6 = iVar6 + 1) {
        iVar7 = *piVar2 + iVar6 * 2;
        *(short *)(iVar7 + 0x18) = *(short *)(iVar7 + 0x18) + 1;
        List_SetMarked(iVar6);
        List_ClrSelected(iVar6);
      }
    }
    iVar6 = *piVar2;
    if ((uint)*(ushort *)(iVar6 + (uint)*(ushort *)(iVar6 + 8) * 2 + 0x18) ==
        *(ushort *)(iVar6 + 10) - 1) {
      if (param_2 == 1) {
        Buzzer_PlayMelody(3);
      }
      else {
        Buzzer_PlayMelody(4);
      }
    }
    else {
      Buzzer_PlayMelody(3);
    }
  }
  WM_TimerRestartLocked(*(undefined4 *)*piVar2,0x401);
LAB_08017510:
  pcVar4 = DAT_08017778;
  if (*DAT_08017778 == '\x10') {
    *(undefined1 *)(DAT_0801778c + 1) = 1;
    iVar6 = *piVar3;
    Menu_SetChanged((int)*(char *)(iVar6 + (uint)*(byte *)((uint)*(ushort *)(iVar6 + 0xe) + iVar6 +
                                                          0x31) + 0x37));
  }
  if ((*pcVar4 == '\x12') || (WM_DeleteWindow(*(undefined4 *)*DAT_08017770), *pcVar4 == '\x10')) {
    return;
  }
  Ui_DeleteAllWindows();
  return;
}

// ===== 080175a4 List_Callback

undefined8 List_Callback(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined8 uStack_20;
  
  piVar1 = DAT_08017770;
  iVar5 = *param_1;
  if (iVar5 == 1) {
    iVar5 = 0;
    iVar4 = *DAT_08017770;
    if ((uint)*(ushort *)(iVar4 + 0xc) < (uint)*(ushort *)(iVar4 + 10)) {
      uVar7 = *(ushort *)(iVar4 + 0xc) - 1;
      uVar3 = (uint)*(ushort *)(iVar4 + 6);
      do {
        if (uVar3 <= uVar7) break;
        uVar7 = uVar7 + 1;
      } while (uVar7 < *(ushort *)(iVar4 + 10));
      iVar5 = uVar7 - (*(ushort *)(iVar4 + 0xc) - 1);
      if (iVar5 == 0) {
        iVar5 = 0;
        if (2 < uVar3) {
          if ((int)(uint)*(ushort *)(DAT_0801778c + 0xe) < (int)(uVar3 - 1)) {
            iVar5 = (uVar3 - 1) - (uint)*(ushort *)(DAT_0801778c + 0xe);
          }
        }
      }
      else {
        iVar5 = (5 - (uint)*(ushort *)(DAT_0801778c + 0xe)) + iVar5;
      }
    }
    uVar7 = (uint)*(ushort *)(iVar4 + 10);
    if ((uint)*(ushort *)(iVar4 + 0xc) < (uint)*(ushort *)(iVar4 + 10)) {
      uVar7 = (uint)*(ushort *)(iVar4 + 0xc);
    }
    for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
      iVar6 = *piVar1;
      iVar4 = iVar6 + uVar3 * 2;
      if (*(ushort *)(iVar6 + 10) - 1 < iVar5 + uVar3) {
        *(undefined2 *)(iVar4 + 0x18) = 0xffff;
      }
      else {
        *(short *)(iVar4 + 0x18) = (short)iVar5 + (short)uVar3;
      }
      List_ClrSelected(uVar3);
      List_ClrMarked(uVar3);
      iVar4 = *piVar1;
      if (*(short *)(iVar4 + 6) == *(short *)(iVar4 + uVar3 * 2 + 0x18)) {
        *(short *)(iVar4 + 8) = (short)uVar3;
        List_SetSelected(uVar3);
      }
    }
  }
  else {
    if (iVar5 == 0xb) {
      *(undefined4 *)*DAT_08017770 = 0;
      return uStack_20;
    }
    if (iVar5 == 0xe) {
      if (*(int *)(param_1[3] + 4) != 0) {
        *(undefined2 *)(*DAT_08017774 + 8) = 0;
        List_OnKey(*(undefined4 *)param_1[3],((undefined4 *)param_1[3])[1]);
        return uStack_20;
      }
    }
    else if (iVar5 == 0xf) {
      WM_GetClientRect(&uStack_20);
      GUI_DrawWithColor(&uStack_20,DAT_08017784);
      uVar7 = (uint)*(ushort *)(*DAT_08017770 + 10);
      uVar3 = (uint)*(ushort *)(*DAT_08017770 + 0xc);
      if (uVar3 < uVar7) {
        uVar7 = uVar3;
      }
      for (iVar5 = 0; iVar5 < (int)uVar7; iVar5 = iVar5 + 1) {
        List_DrawItem(iVar5);
      }
    }
    else {
      if (iVar5 == 0x15) {
        param_1[3] = 0x1801;
        return uStack_20;
      }
      if (iVar5 == 0x1e) {
        param_1[3] = 0;
        return uStack_20;
      }
      if (iVar5 == 0x2f) {
        WM_TimerRestartLocked(*DAT_08017790,0x401);
        return uStack_20;
      }
      if (iVar5 != 0x113) {
        if (iVar5 == 0x401) {
          uVar2 = WM_SelectWindow(param_1[1]);
          uVar7 = (uint)*(ushort *)(*DAT_08017770 + 10);
          uVar3 = (uint)*(ushort *)(*DAT_08017770 + 0xc);
          if (uVar3 < uVar7) {
            uVar7 = uVar3;
          }
          for (iVar5 = 0; iVar5 < (int)uVar7; iVar5 = iVar5 + 1) {
            iVar4 = List_IsMarked(iVar5);
            if (iVar4 == 1) {
              List_ClrMarked(iVar5);
              List_DrawItem(iVar5);
            }
          }
          WM_SelectWindow(uVar2);
          return uStack_20;
        }
        WM_DefaultProc();
      }
    }
  }
  return uStack_20;
}

// ===== 08017730 Ui_ShowListScreen

void Ui_ShowListScreen(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_0801778c;
  piVar1 = DAT_08017770;
  *DAT_08017770 = DAT_0801778c + 0x6c;
  *(undefined2 *)(iVar2 + 0x78) = 8;
  uVar3 = WM_CreateWindow(0x78,0,0xf0,0x140,2,DAT_08017794,0);
  *(undefined4 *)*piVar1 = uVar3;
  WM_SetFocus(*(undefined4 *)*piVar1);
  return;
}

// ===== 08017798 Value_DrawItem

void Value_DrawItem(int param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short local_30;
  short local_2e;
  undefined2 local_2c;
  short local_2a;
  undefined4 local_28;
  undefined *local_24;
  undefined4 local_20;
  
  piVar1 = DAT_08017cf8;
  local_28 = 0;
  local_24 = (undefined *)0x0;
  local_20 = 0;
  iVar4 = *DAT_08017cf8;
  uVar2 = (uint)*(ushort *)(iVar4 + param_1 * 2 + 0x18);
  if (uVar2 == 0xffff) {
    local_24 = &DAT_08017874;
  }
  else {
    iVar3 = *DAT_08017cfc;
    (**(code **)(iVar4 + 0x28))
              (&local_28,param_1,
               (uint)*(ushort *)(iVar4 + 0x10) * (*(ushort *)(iVar4 + 0xe) + uVar2),
               (int)*(char *)(iVar3 + (uint)*(byte *)((uint)*(ushort *)(iVar3 + 0xe) + iVar3 + 0x31)
                             + 0x37));
  }
  GUI_SetFont(*DAT_08017d00);
  if (param_1 == 2) {
    GUI_SetColor(0xffffff);
    iVar4 = *piVar1;
    iVar4 = (**(code **)(iVar4 + 0x30))
                      ((uint)*(ushort *)(iVar4 + 0x1c) + (uint)*(ushort *)(iVar4 + 0xe));
    if (iVar4 == 0) {
      GUI_SetBkColor(DAT_08017d04);
    }
    else {
      GUI_SetBkColor(*(undefined4 *)(*DAT_08017cfc + 0x58));
    }
  }
  else {
    GUI_SetColor(DAT_08017d08);
    GUI_SetBkColor(DAT_08017d0c);
  }
  WM_GetClientRect(&local_30);
  local_30 = local_30 + 7;
  local_2c = 0x71;
  local_2a = (short)param_1 * 0x1e;
  local_2e = local_2a + 0x55;
  local_2a = local_2a + 0x72;
  if (local_24 != (undefined *)0x0) {
    Text_DrawAligned(local_24,&local_30,0xe);
  }
  return;
}

// ===== 08017878 Value_OnKey

undefined4 Value_OnKey(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  
  piVar2 = DAT_08017cfc;
  *(undefined4 *)(*DAT_08017cfc + 0x2c) = 0;
  piVar1 = DAT_08017cf8;
  iVar8 = *DAT_08017cf8;
  uVar6 = param_2;
  if (((param_1 == 0x11) || (param_1 == 0x13)) && (1 < param_2)) {
    uVar6 = (uint)*(byte *)(iVar8 + 0x12);
  }
  if (param_1 == 0x11) {
    iVar8 = iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2;
    uVar7 = (uint)*(ushort *)(iVar8 + 0x18);
    if (uVar7 == 0) {
      if (param_2 == 1) {
        uVar4 = Buzzer_PlayMelody(4,param_4);
        return uVar4;
      }
      return param_4;
    }
    if (uVar7 == 1) {
      *(undefined2 *)(iVar8 + 0x16) = 0xffff;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(undefined2 *)(iVar8 + 0x1a) = *(undefined2 *)(iVar8 + 0x18);
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x18) = *(short *)(iVar8 + 0x18) + -1;
    }
    else if (uVar6 == 1) {
      *(short *)(iVar8 + 0x16) = *(short *)(iVar8 + 0x16) + -1;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(undefined2 *)(iVar8 + 0x1a) = *(undefined2 *)(iVar8 + 0x18);
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x18) = *(short *)(iVar8 + 0x18) + -1;
    }
    else if (uVar7 < uVar6 + 1) {
      *(undefined2 *)(iVar8 + 0x16) = 0xffff;
      *(undefined2 *)(*piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2 + 0x18) = 0;
      *(undefined2 *)(*piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2 + 0x1a) = 1;
    }
    else {
      *(ushort *)(iVar8 + 0x18) = *(ushort *)(iVar8 + 0x18) - 1;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x16) = *(short *)(iVar8 + 0x18) + -1;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x1a) = *(short *)(iVar8 + 0x18) + 1;
    }
    if (*(short *)(*piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2 + 0x18) == 0) {
      if (param_2 == 1) {
        Buzzer_PlayMelody(3);
      }
      else {
        Buzzer_PlayMelody(4);
      }
    }
    else {
      Buzzer_PlayMelody(3);
    }
  }
  else {
    if (param_1 != 0x13) {
      if ((param_1 == 0xd) &&
         (iVar8 = (**(code **)(iVar8 + 0x30))
                            ((uint)*(ushort *)(iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2 + 0x18) +
                             (uint)*(ushort *)(iVar8 + 0xe)), iVar8 == 1)) {
        iVar5 = *piVar1;
        iVar8 = *piVar2;
        (**(code **)(iVar5 + 0x2c))
                  ((uint)*(ushort *)(iVar5 + 0x10) *
                   ((uint)*(ushort *)(iVar5 + (uint)*(ushort *)(iVar5 + 8) * 2 + 0x18) +
                   (uint)*(ushort *)(iVar5 + 0xe)),
                   (int)*(char *)(iVar8 + (uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 +
                                                         0x31) + 0x37));
        if (*DAT_08017d10 == '\x11') {
          Ui_RestorePrevScreen();
        }
      }
      goto LAB_08017ade;
    }
    iVar5 = iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2;
    uVar7 = (uint)*(ushort *)(iVar5 + 0x18);
    uVar9 = (uint)*(ushort *)(iVar8 + 10);
    if (uVar7 == uVar9 - 1) {
      if (param_2 == 1) {
        uVar4 = Buzzer_PlayMelody(4,param_4);
        return uVar4;
      }
      return param_4;
    }
    if (uVar7 == uVar9 - 2) {
      *(undefined2 *)(iVar5 + 0x1a) = 0xffff;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(undefined2 *)(iVar8 + 0x16) = *(undefined2 *)(iVar8 + 0x18);
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x18) = *(short *)(iVar8 + 0x18) + 1;
    }
    else if (uVar6 == 0) {
      *(short *)(iVar5 + 0x1a) = *(short *)(iVar5 + 0x1a) + 1;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(undefined2 *)(iVar8 + 0x16) = *(undefined2 *)(iVar8 + 0x18);
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x18) = *(short *)(iVar8 + 0x18) + 1;
    }
    else if ((uVar9 - uVar6) - 2 < uVar7) {
      *(ushort *)(iVar5 + 0x16) = *(ushort *)(iVar8 + 10) - 2;
      iVar8 = *piVar1;
      *(short *)(iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2 + 0x18) = *(short *)(iVar8 + 10) + -1;
      *(undefined2 *)(*piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2 + 0x1a) = 0xffff;
    }
    else {
      *(short *)(iVar5 + 0x16) = *(short *)(iVar5 + 0x16) + 1;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x18) = *(short *)(iVar8 + 0x18) + 1;
      iVar8 = *piVar1 + (uint)*(ushort *)(*piVar1 + 8) * 2;
      *(short *)(iVar8 + 0x1a) = *(short *)(iVar8 + 0x1a) + 1;
    }
    iVar8 = *piVar1;
    if ((uint)*(ushort *)(iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2 + 0x18) ==
        *(ushort *)(iVar8 + 10) - 1) {
      if (param_2 == 1) {
        Buzzer_PlayMelody(2);
      }
      else {
        Buzzer_PlayMelody(4);
      }
    }
    else {
      Buzzer_PlayMelody(2);
    }
  }
  List_SetMarked(*(ushort *)(*piVar1 + 8) - 1);
  List_SetMarked(*(undefined2 *)(*piVar1 + 8));
  List_SetMarked(*(ushort *)(*piVar1 + 8) + 1);
  WM_TimerRestartLocked(*(undefined4 *)*piVar1,0x401);
LAB_08017ade:
  pcVar3 = DAT_08017d10;
  if (*DAT_08017d10 == '\x10') {
    *(undefined1 *)(*piVar2 + 1) = 1;
    iVar8 = *piVar2;
    Menu_SetChanged((int)*(char *)(iVar8 + (uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 +
                                                          0x31) + 0x37));
  }
  if ((*pcVar3 == '\x11') || (WM_DeleteWindow(*(undefined4 *)*piVar1), *pcVar3 == '\x10')) {
    return param_4;
  }
  uVar4 = Ui_DeleteAllWindows(param_4);
  return uVar4;
}

// ===== 08017b1e Value_Callback

undefined8 Value_Callback(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  short local_18;
  short local_16;
  undefined2 local_14;
  short local_12;
  
  piVar1 = DAT_08017cf8;
  iVar3 = *param_1;
  if (iVar3 == 1) {
    *(undefined2 *)(*DAT_08017cf8 + 8) = 2;
    iVar3 = *piVar1;
    *(undefined2 *)(iVar3 + (uint)*(ushort *)(iVar3 + 8) * 2 + 0x18) = *(undefined2 *)(iVar3 + 6);
    List_SetSelected(2);
    iVar3 = *piVar1;
    iVar4 = iVar3 + (uint)*(ushort *)(iVar3 + 8) * 2;
    if (*(short *)(iVar3 + 6) == 0) {
      *(undefined2 *)(iVar4 + 0x16) = 0xffff;
    }
    else {
      *(short *)(iVar4 + 0x16) = *(short *)(iVar3 + 6) + -1;
    }
    iVar3 = *piVar1;
    iVar4 = iVar3 + (uint)*(ushort *)(iVar3 + 8) * 2;
    if ((int)(uint)*(ushort *)(iVar3 + 6) < (int)(*(ushort *)(iVar3 + 10) - 1)) {
      *(ushort *)(iVar4 + 0x1a) = *(ushort *)(iVar3 + 6) + 1;
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
    *(undefined2 *)(iVar4 + 0x1a) = 0xffff;
    return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
  }
  if (iVar3 == 0xb) {
    *(undefined4 *)*DAT_08017cf8 = 0;
    return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
  }
  if (iVar3 == 0xe) {
    if (*(int *)(param_1[3] + 4) != 0) {
      *(undefined2 *)(*DAT_08017cfc + 8) = 0;
      Value_OnKey(*(undefined4 *)param_1[3],((undefined4 *)param_1[3])[1]);
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
  }
  else {
    if (iVar3 == 0xf) {
      WM_GetClientRect(&local_18);
      uVar2 = DAT_08017d0c;
      GUI_DrawWithColor(&local_18,DAT_08017d0c);
      GUI_SetColor(DAT_08017d14);
      GUI_SetBkColor(uVar2);
      WM_GetClientRect(&local_18);
      local_18 = local_18 + 1;
      local_14 = 0x77;
      local_12 = local_16 + 0x71;
      local_16 = local_16 + 0x50;
      Text_DrawWrapped(&local_18,DAT_08017d18,0xe);
      WM_GetClientRect(&local_18);
      local_18 = local_18 + 1;
      local_14 = 0x77;
      local_16 = local_12 + -0x71;
      local_12 = local_12 + -0x50;
      Text_DrawWrapped(&local_18,DAT_08017d1c,0xe);
      piVar1 = DAT_08017cf8;
      Value_DrawItem(*(ushort *)(*DAT_08017cf8 + 8) - 1);
      Value_DrawItem(*(undefined2 *)(*piVar1 + 8));
      Value_DrawItem(*(ushort *)(*piVar1 + 8) + 1);
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
    if (iVar3 == 0x15) {
      param_1[3] = 0x1801;
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
    if (iVar3 == 0x1e) {
      param_1[3] = 0;
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
    if (iVar3 == 0x2f) {
      WM_TimerRestartLocked(*DAT_08017d20,0x401);
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
    if (iVar3 != 0x113) {
      if (iVar3 == 0x401) {
        uVar2 = WM_SelectWindow(param_1[1]);
        piVar1 = DAT_08017cf8;
        Value_DrawItem(*(ushort *)(*DAT_08017cf8 + 8) - 1);
        Value_DrawItem(*(undefined2 *)(*piVar1 + 8));
        Value_DrawItem(*(ushort *)(*piVar1 + 8) + 1);
        WM_SelectWindow(uVar2);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      WM_DefaultProc();
    }
  }
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 08017cc2 Ui_ShowValueEditor

void Ui_ShowValueEditor(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = DAT_08017cf8;
  *DAT_08017cf8 = DAT_08017d24;
  uVar2 = WM_CreateWindow(0x78,0,0xf0,0x140,2,DAT_08017d28,0);
  *(undefined4 *)*puVar1 = uVar2;
  WM_SetFocus(*(undefined4 *)*puVar1);
  return;
}

// ===== 08017d2c About_Close

undefined4 About_Close(void)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  Gui_GoHome();
  if (*DAT_08018044 == '\x04') {
    return unaff_r7;
  }
  uVar1 = WM_DeleteWindow(*(undefined4 *)*DAT_08018048,unaff_r7);
  return uVar1;
}

// ===== 08017d4a About_Callback

/* device info and serial */

void About_Callback(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  piVar1 = DAT_08018048;
  iVar3 = *param_1;
  if (iVar3 == 1) {
    iVar3 = *DAT_08018048;
    memset(iVar3,0x2c,0);
    Device_GetInfo(iVar3 + 0xc);
    Device_GetSerial(*piVar1 + 0x24);
  }
  else if (iVar3 == 0xb) {
    *(undefined4 *)*DAT_08018048 = 0;
  }
  else if (iVar3 == 0xe) {
    if (*(int *)(param_1[3] + 4) != 0) {
      *(undefined4 *)(*DAT_08018048 + 8) = 0;
      About_Close(*(undefined4 *)param_1[3]);
    }
  }
  else if (iVar3 == 0xf) {
    WM_GetClientRect(&local_28);
    GUI_DrawWithColor(&local_28,0xffffff);
    local_28 = 0x32001e;
    local_24 = CONCAT22(*(short *)(DAT_08018050 + 2) + 0x32,*DAT_0801804c + 0x1b);
    local_38 = 0xffffff;
    Ui_DrawGradientText(0x32001e,local_24,DAT_08018054,0);
    GUI_SetColor(DAT_08018058);
    GUI_SetBkColor(0xffffff);
    GUI_SetFont(*DAT_0801805c);
    uVar2 = DAT_08018060;
    piVar1 = DAT_08018048;
    iVar3 = *DAT_08018048;
    local_30 = (uint)*(byte *)(iVar3 + 0x13);
    local_34 = (uint)*(byte *)(iVar3 + 0x12);
    local_38 = (uint)*(byte *)(iVar3 + 0x11);
    vsprintf(DAT_08018060,100,s__d__d__d__d_0801806c,*(undefined1 *)(iVar3 + 0x10));
    GUI_DispStringAt(&DAT_08018034,0x1e,100);
    GUI_DispStringAt(uVar2,0x48,100);
    iVar3 = DAT_08018064;
    local_30 = (uint)*(byte *)(DAT_08018064 + 0xc);
    local_34 = (uint)*(byte *)(DAT_08018064 + 0xb);
    local_38 = (uint)*(byte *)(DAT_08018064 + 10);
    vsprintf(uVar2,100,s__d__d__d__d_0801806c,*(undefined1 *)(DAT_08018064 + 9));
    GUI_DispStringAt(uVar2,0x48,0x7c);
    iVar5 = *piVar1;
    local_30 = (uint)*(byte *)(iVar5 + 0x1b);
    local_34 = (uint)*(byte *)(iVar5 + 0x1a);
    local_38 = (uint)*(byte *)(iVar5 + 0x19);
    vsprintf(uVar2,100,s__d__d__d__d_0801806c,*(undefined1 *)(iVar5 + 0x18));
    GUI_DispStringAt(&DAT_08018038,0x1e,0x94);
    GUI_DispStringAt(uVar2,0x48,0x94);
    local_30 = (uint)*(byte *)(iVar3 + 0x10);
    local_34 = (uint)*(byte *)(iVar3 + 0xf);
    local_38 = (uint)*(byte *)(iVar3 + 0xe);
    vsprintf(uVar2,100,s__d__d__d__d_0801806c,*(undefined1 *)(iVar3 + 0xd));
    GUI_DispStringAt(uVar2,0x48,0xac);
    iVar5 = *piVar1;
    local_30 = (uint)*(byte *)(iVar5 + 0x17);
    local_34 = (uint)*(byte *)(iVar5 + 0x16);
    local_38 = (uint)*(byte *)(iVar5 + 0x15);
    vsprintf(uVar2,100,s__d__d__d__d_0801806c,*(undefined1 *)(iVar5 + 0x14));
    GUI_DispStringAt(&DAT_0801803c,0x1e,0xc4);
    GUI_DispStringAt(uVar2,0x48,0xc4);
    local_30 = (uint)*(byte *)(iVar3 + 0x14);
    local_34 = (uint)*(byte *)(iVar3 + 0x13);
    local_38 = (uint)*(byte *)(iVar3 + 0x12);
    vsprintf(uVar2,100,s__d__d__d__d_0801806c,*(undefined1 *)(iVar3 + 0x11));
    GUI_DispStringAt(uVar2,0x48,0xdc);
    iVar3 = *piVar1;
    local_2c = (uint)*(ushort *)(iVar3 + 0x28);
    local_30 = (uint)*(byte *)(iVar3 + 0x27);
    local_34 = (uint)*(byte *)(iVar3 + 0x26);
    local_38 = (uint)*(byte *)(iVar3 + 0x25);
    vsprintf(uVar2,100,s__02d_02d_02d_02d_04d_08018078,*(undefined1 *)(iVar3 + 0x24));
    GUI_DispStringAt(&DAT_08018040,0x1e,0xf4);
    GUI_DispStringAt(uVar2,0x48,0xf4);
  }
  else if (iVar3 == 0x15) {
    param_1[3] = 0x806;
  }
  else if (iVar3 == 0x1e) {
    param_1[3] = 0;
  }
  else if (iVar3 == 0x113) {
    WM_RestartTimer(param_1[3],1000);
    Ui_SampleBoardFlags();
    Ui_RefreshChannelMasks();
    Job_UpdateRunFlags();
    Job_DispatchStarts();
    piVar1 = DAT_08018048;
    uVar4 = *(int *)(*DAT_08018048 + 8) + 1;
    *(uint *)(*DAT_08018048 + 8) = uVar4;
    if (uVar4 < 0x3d) {
      Device_GetInfo(&local_30);
      Device_GetSerial(&local_38);
      iVar5 = *piVar1;
      iVar3 = memcmp(&local_30,iVar5 + 0xc,0x18);
      if ((iVar3 != 0) || (iVar3 = memcmp(&local_38,iVar5 + 0x24,8), iVar3 != 0)) {
        __aeabi_memcpy4(iVar5 + 0xc,&local_30,0x18);
        memcpy(iVar5 + 0x24,&local_38,8);
        WM_RestartTimer(param_1[3],1000);
        WM_Invalidate(param_1[1]);
      }
    }
    else {
      Buzzer_PlayMelody(1);
      Gui_GoHome();
    }
  }
  else {
    WM_DefaultProc(param_1);
  }
  return;
}

// ===== 08017fea Ui_ShowAboutScreen

void Ui_ShowAboutScreen(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  Ui_ClearGradient();
  piVar1 = DAT_08018048;
  iVar2 = *DAT_08018048;
  *(undefined4 *)(iVar2 + 4) = 0;
  *(undefined4 *)(iVar2 + 8) = 0;
  uVar3 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_08018068,0);
  *(undefined4 *)*piVar1 = uVar3;
  WM_CreateTimer(uVar3,0,1000);
  WM_SetFocus(*(undefined4 *)*piVar1);
  return;
}

// ===== 08018090 Crc16_Unlock

/* CRC-16 (init 0xFFFF, poly 0x1121) used for unlock codes */

uint Crc16_Unlock(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = 0xffff;
  for (iVar3 = 0; iVar3 < param_2; iVar3 = iVar3 + 1) {
    for (uVar4 = 0; (int)uVar4 < 8; uVar4 = uVar4 + 1) {
      uVar1 = uVar2 & 0xffff;
      uVar2 = uVar2 << 1;
      if ((((uint)*(byte *)(param_1 + iVar3) << (uVar4 & 0xff) ^ uVar1 >> 8) & 0x80) != 0) {
        uVar2 = uVar2 ^ 0x1121;
      }
    }
  }
  return uVar2 & 0xffff;
}

// ===== 080180d2 Unlock_DrawCode

undefined8
Unlock_DrawCode(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  short local_20;
  undefined2 local_1e;
  short local_1c;
  short local_1a;
  
  local_1c = (short)param_4;
  local_1a = (short)((uint)param_4 >> 0x10);
  local_20 = (short)param_3;
  local_1e = (undefined2)((uint)param_3 >> 0x10);
  GUI_SetFont(*DAT_08018648);
  local_1a = GUI_GetFontSizeY();
  uVar3 = DAT_08018654;
  uVar2 = DAT_08018650;
  iVar1 = DAT_0801864c;
  local_1e = 0x8e;
  local_1a = local_1a + 0x8d;
  for (uVar5 = 0; iVar4 = *(int *)(iVar1 + 0x10), uVar5 < 0xc; uVar5 = uVar5 + 1) {
    if ((int)((*(uint *)(iVar4 + 0x14) >> (uVar5 & 0xff)) << 0x1f) < 0) {
      local_1c = (short)uVar5 * 0x10;
      local_20 = local_1c + 0x40;
      local_1c = local_1c + 0x4f;
      vsprintf(uVar2,100,&LAB_080183b0,
               (int)s_0123456789ABCDEF_08018670[*(byte *)(iVar4 + uVar5 + 4) & 0xf]);
      if (*(uint *)(*(int *)(iVar1 + 0x10) + 0x10) == uVar5) {
        GUI_SetColor(0xffffff);
        GUI_SetBkColor(uVar3);
      }
      else {
        GUI_SetColor(uVar3);
        GUI_SetBkColor(0xffffff);
      }
      Text_DrawAligned(uVar2,&local_20,0xe);
    }
  }
  *(undefined4 *)(iVar4 + 0x14) = 0;
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}

// ===== 08018172 Unlock_CheckKey

/* serial-derived unlock key */

undefined4 Unlock_CheckKey(byte *param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  byte bVar8;
  byte bVar9;
  undefined4 local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  ushort local_2c;
  ushort local_2a;
  byte local_28;
  byte local_27;
  undefined1 local_24;
  byte local_23;
  byte local_22;
  byte local_21;
  ushort local_20;
  ushort local_1e;
  
  uVar6 = 0;
  Device_GetSerial(&local_24);
  uVar2 = DAT_08018650;
  local_30 = (uint)local_1e;
  local_34 = (uint)local_20;
  local_38 = (uint)local_21;
  local_3c = (uint)local_22;
  local_40 = (uint)local_23;
  vsprintf(DAT_08018650,100,s__02d_02d_02d_02d_04d__05d_08018684,local_24);
  memset(&local_2c,6,0);
  uVar4 = local_2c | (ushort)*param_1 << 0xc | (ushort)param_1[1] << 8 | (ushort)param_1[2] << 4;
  local_2c = uVar4 | param_1[3];
  uVar7 = (uint)param_1[7] |
          (uint)local_2a | (uint)param_1[4] << 0xc | (uint)param_1[5] << 8 | (uint)param_1[6] << 4;
  uVar1 = (ushort)uVar7;
  bVar8 = param_1[9] | local_28 | param_1[8] << 4;
  bVar9 = param_1[0xb] | local_27 | param_1[10] << 4;
  local_40 = CONCAT13((char)uVar7,
                      CONCAT12((byte)(local_2a >> 8) | (byte)(((uint)param_1[4] << 0xc) >> 8) |
                               param_1[5] | (byte)(((uint)param_1[6] << 4) >> 8),
                               CONCAT11((char)local_2c,(char)(uVar4 >> 8))));
  local_3c = CONCAT31(local_3c._1_3_,bVar8);
  local_2a = uVar1;
  local_28 = bVar8;
  local_27 = bVar9;
  bVar3 = Crc16_Unlock(&local_40,5);
  if (bVar9 == bVar3) {
    uVar4 = CONCAT11(bVar8,bVar8) | 0x1100;
    local_2c = local_2c ^ uVar4;
    uVar1 = uVar1 ^ uVar4;
    local_2a = uVar1;
    uVar5 = strlen(uVar2);
    uVar7 = Crc16_Unlock(uVar2,uVar5);
    if (local_2c == uVar7) {
      uVar6 = Option_Set(uVar1);
    }
  }
  return uVar6;
}

// ===== 080182dc Unlock_OnKey

undefined4 Unlock_OnKey(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar2 = DAT_0801864c;
  bVar1 = true;
  iVar6 = *(int *)(DAT_0801864c + 0x10);
  if (param_1 == 0x11) {
    iVar3 = *(int *)(iVar6 + 0x10) + iVar6;
    if (*(byte *)(iVar3 + 4) < 0xf) {
      *(byte *)(iVar3 + 4) = *(byte *)(iVar3 + 4) + 1;
    }
    else {
      *(undefined1 *)(iVar3 + 4) = 0;
    }
  }
  else {
    if (param_1 != 0x13) {
      if (param_1 == 0xd) {
        if (*(uint *)(iVar6 + 0x10) < 0xb) {
          uVar4 = *(uint *)(iVar6 + 0x10) + 1;
          *(uint *)(iVar6 + 0x10) = uVar4;
          uVar4 = 1 << (uVar4 & 0xff) | *(uint *)(iVar6 + 0x14);
          *(uint *)(iVar6 + 0x14) = uVar4;
          *(uint *)(iVar6 + 0x14) = uVar4 | 1 << (*(int *)(iVar6 + 0x10) - 1U & 0xff);
        }
        else {
          *(undefined4 *)(iVar6 + 0x10) = 0;
          uVar4 = *(uint *)(iVar6 + 0x14);
          *(uint *)(iVar6 + 0x14) = uVar4 | 1;
          *(uint *)(iVar6 + 0x14) = uVar4 | 0x801;
        }
      }
      else if ((param_1 == 0x80) && (bVar1 = false, *(char *)(DAT_08018658 + 1) == '\0')) {
        iVar6 = Unlock_CheckKey(iVar6 + 4);
        if (iVar6 == 0) {
          Gui_ShowScreen(10,4);
        }
        else {
          Buzzer_PlayMelody(8);
          Gui_GoHome();
        }
        WM_DeleteWindow(**(undefined4 **)(iVar2 + 0x10));
      }
      goto LAB_08018398;
    }
    iVar3 = *(int *)(iVar6 + 0x10) + iVar6;
    if (*(char *)(iVar3 + 4) == '\0') {
      *(undefined1 *)(iVar3 + 4) = 0xf;
    }
    else {
      *(char *)(iVar3 + 4) = *(char *)(iVar3 + 4) + -1;
    }
  }
  *(uint *)(iVar6 + 0x14) = *(uint *)(iVar6 + 0x14) | 1 << (*(uint *)(iVar6 + 0x10) & 0xff);
  Buzzer_PlayMelody(2);
LAB_08018398:
  if (bVar1) {
    uVar5 = WM_TimerRestartLocked(**(undefined4 **)(iVar2 + 0x10),0x401,param_4);
    return uVar5;
  }
  return param_4;
}

// ===== 080183bc Menu_FactorySettings

/* Factory/Calibration/Debug/Input Sn menu */

undefined8 Menu_FactorySettings(int param_1,int param_2)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  short local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  if (param_2 == 10) {
    **(undefined4 **)(DAT_0801864c + 0x10) = 0;
    return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
  }
  if (param_2 == 0xd) {
    if ((*(undefined4 **)(param_1 + 0xc))[1] != 0) {
      Unlock_OnKey(**(undefined4 **)(param_1 + 0xc));
      return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
    }
  }
  else {
    if (param_2 == 0xe) {
      GUI_SetColor(0xffffff);
      uVar6 = DAT_08018654;
      GUI_SetBkColor(DAT_08018654);
      puVar2 = DAT_08018648;
      GUI_SetFont(*DAT_08018648);
      WM_GetClientRect(&local_20);
      local_1a = 0x21;
      local_1c = 3;
      GUI_DrawWithColor(&local_20,uVar6);
      WM_GetClientRect(&local_20);
      iVar5 = DAT_08018658;
      local_20 = 4;
      local_1a = 0x21;
      cVar1 = *(char *)(DAT_08018658 + 1);
      if (cVar1 == '\0') {
        Text_DrawWrapped(&local_20,DAT_0801865c,0xc);
      }
      else if (cVar1 == '\x01') {
        Text_DrawWrapped(&local_20,DAT_08018660,0xc);
      }
      else if (cVar1 == '\x02') {
        Text_DrawWrapped(&local_20,DAT_08018664,0xc);
      }
      WM_GetClientRect(&local_20);
      local_20 = *DAT_0801865c + 9;
      local_1a = 0x21;
      cVar1 = *(char *)(iVar5 + 1);
      if (cVar1 == '\0') {
        Text_DrawAligned(s_Language_Unlock_080186a0,&local_20,0xc);
      }
      else if (cVar1 == '\x01') {
        Text_DrawAligned(s_Calibration_080186b0,&local_20,0xc);
      }
      else if (cVar1 == '\x02') {
        Text_DrawAligned(s_Debug_080186bc,&local_20,0xc);
      }
      WM_GetClientRect(&local_20);
      local_1e = 0x22;
      GUI_DrawWithColor(&local_20,0xffffff);
      GUI_SetColor(uVar6);
      GUI_SetBkColor(0xffffff);
      GUI_SetFont(*puVar2);
      iVar3 = DAT_0801864c;
      cVar1 = *(char *)(iVar5 + 1);
      if ((cVar1 == '\0') || (cVar1 == '\x02')) {
        local_20 = 0;
        local_1e = 0x50;
        local_1c = 0xef;
        local_1a = 0x6d;
        GUI_DispStringInRect(s_Input_Sn_080186c4,&local_20,0xe);
      }
      else if (cVar1 == '\x01') {
        for (uVar7 = 0; uVar4 = DAT_08018650, uVar7 < 0xc; uVar7 = uVar7 + 1) {
          iVar5 = rand();
          *(char *)(iVar3 + uVar7) =
               s_0123456789ABCDEF_08018670
               [iVar5 + ((int)(iVar5 + ((uint)(iVar5 >> 3) >> 0x1c)) >> 4) * -0x10];
        }
        local_20 = 0;
        local_1e = 0x3c;
        local_1c = 0xef;
        local_1a = 0x77;
        vsprintf(DAT_08018650,100,s_Input_unlock_key__s_080186d0,iVar3);
        GUI_DispStringInRect(uVar4,&local_20,0xe);
      }
      Unlock_DrawCode();
      local_20 = 0x3c;
      local_1e = 0x8b;
      local_1c = 0xb3;
      local_1a = 0xad;
      GUI_SetColor(uVar6);
      GUI_DrawRect(&local_20);
      return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
    }
    if (param_2 == 0x14) {
      *(undefined4 *)(param_1 + 0xc) = 0x1802;
      return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
    }
    if (param_2 == 0x1d) {
      *(undefined4 *)(param_1 + 0xc) = 0;
      return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
    }
    if (param_2 == 0x112) {
      if (*(char *)(DAT_08018658 + 1) == '\x02') {
        Ui_GoBack();
        return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
      }
    }
    else {
      if (param_2 == 0x400) {
        uVar6 = WM_SelectWindow(*(undefined4 *)(param_1 + 4));
        GUI_SetColor(DAT_08018668);
        GUI_SetBkColor(0xffffff);
        GUI_SetFont(*DAT_08018648);
        Unlock_DrawCode();
        WM_SelectWindow(uVar6);
        return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
      }
      WM_DefaultProc();
    }
  }
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}

// ===== 080185ee Ui_ShowUnlockScreen

void Ui_ShowUnlockScreen(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  Ui_ClearGradient();
  iVar1 = DAT_0801864c;
  iVar2 = *(int *)(DAT_0801864c + 0x10);
  *(undefined4 *)(iVar2 + 0x10) = 0;
  *(undefined4 *)(iVar2 + 0x18) = 0;
  *(undefined4 *)(iVar2 + 0x14) = 0xffffffff;
  uVar3 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_0801866c,0);
  **(undefined4 **)(iVar1 + 0x10) = uVar3;
  if (*(char *)(DAT_08018658 + 1) == '\x02') {
    WM_CreateTimer(uVar3,0,10000);
  }
  WM_SetFocus(**(undefined4 **)(iVar1 + 0x10));
  return;
}

// ===== 080186e4 Ui_ShowFactoryScreen

void Ui_ShowFactoryScreen(void)

{
  undefined4 unaff_r4;
  
  Ui_ClearGradient();
  if (*DAT_08018838 == '\a') {
    unaff_r4 = WM_CreateWindow(0,0,0xf0,0x140,2,&LAB_0801872c_1,0);
  }
  WM_CreateTimer(unaff_r4,0,1000);
  WM_SetFocus(unaff_r4);
  return;
}

// ===== 08018854 Ui_ShowSlaveUpdatingScreen

void Ui_ShowSlaveUpdatingScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = WM_CreateWindow(0,0,0xf0,0x140,2,0x8018891,0);
  WM_CreateTimer(uVar1,0,100);
  WM_SetFocus(uVar1);
  return;
}

// ===== 08018890 SlaveUpdating_Screen

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* "Slave is Updating" UI */

undefined8 SlaveUpdating_Screen(int *param_1)

{
  byte *pbVar1;
  int iVar2;
  undefined4 uVar3;
  short local_18;
  short local_16;
  short local_14;
  short local_12;
  
  iVar2 = *param_1;
  if (iVar2 != 1) {
    if (iVar2 == 0xb) {
      *DAT_08018a2c = 0;
      return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
    }
    if (iVar2 != 0xe) {
      if (iVar2 == 0xf) {
        WM_GetClientRect(&local_18);
        GUI_DrawWithColor(&local_18,0xffffff);
        WM_GetClientRect(&local_18);
        local_16 = 100;
        local_12 = 0x82;
        GUI_SetColor(0);
        GUI_SetBkColor(0xffffff);
        GUI_SetFont(*_DAT_08018a3c);
        Text_DrawInRect(s_Slave_is_Updating_08018a3f + 1,&local_18,0xe);
        local_16 = local_12;
        local_12 = local_12 + 0x1e;
        Text_DrawInRect(s_Don_t_Insert_Battery_08018a54,&local_18,0xe);
        WM_GetClientRect(&local_18);
        local_16 = 200;
        GUI_DrawWithColor(&local_18,DAT_08018a34);
        local_18 = 0x44;
        local_14 = 0xac;
        local_16 = 0x100;
        local_12 = 0x108;
        GUI_DrawWithColor(&local_18,0);
        local_14 = local_18 + 0x67;
        local_12 = local_16 + 7;
        local_18 = local_18 + 1;
        local_16 = local_16 + 1;
        GUI_DrawWithColor(&local_18,0xffffff);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (iVar2 == 0x1e) {
        param_1[3] = 0;
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (iVar2 == 0x2f) {
        WM_TimerRestartLocked(param_1[1],0x400);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (iVar2 == 0x113) {
        WM_RestartTimer(param_1[3],100);
        uVar3 = WM_SelectWindow(param_1[1]);
        pbVar1 = DAT_08018a2c;
        iVar2 = Ui_ProgressActive();
        if (iVar2 != 0) {
          *pbVar1 = *pbVar1 + 1;
        }
        GUI_SetColor(*(undefined4 *)(*DAT_08018a30 + 0x60));
        GUI_SetBkColor(DAT_08018a34);
        GUI_SetFont(*DAT_08018a38);
        WM_GetClientRect(&local_18);
        local_16 = local_12 + -0x1e;
        WM_GetClientRect(&local_18);
        if (99 < *pbVar1) {
          *pbVar1 = 100;
        }
        local_16 = 0x102;
        local_12 = 0x106;
        local_18 = 0x46;
        local_14 = *pbVar1 + 0x46;
        GUI_DrawWithColor(&local_18,0);
        WM_SelectWindow(uVar3);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      WM_DefaultProc(param_1);
    }
  }
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 08018a6c SelfCheck_Close

void SelfCheck_Close(void)

{
  if (*(char *)(DAT_08018d94 + 1) == '\0') {
    return;
  }
  *(undefined1 *)(DAT_08018d94 + 1) = 0;
  Gui_GoHome();
  return;
}

// ===== 08018a7e Ui_ShowSelfCheckScreen

void Ui_ShowSelfCheckScreen(void)

{
  undefined4 unaff_r4;
  
  Ui_ClearGradient();
  if (*DAT_08018d98 == '\t') {
    unaff_r4 = WM_CreateWindow(0,0,0xf0,0x140,2,0x8018ac5,0);
  }
  WM_CreateTimer(unaff_r4,0,100);
  WM_SetFocus(unaff_r4);
  return;
}

// ===== 08018ac4 SelfCheck_Screen

/* "Self-Checking" UI */

undefined8 SelfCheck_Screen(int *param_1)

{
  byte *pbVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  ushort local_28;
  short sStack_26;
  short local_24;
  short local_22;
  undefined2 local_1e;
  
  iVar3 = *param_1;
  if (iVar3 != 1) {
    if (iVar3 == 0xb) {
      *DAT_08018d94 = 0;
      *(undefined4 *)(DAT_08018d9c + 0x14) = 0;
    }
    else if (iVar3 == 0xe) {
      if (((undefined4 *)param_1[3])[1] != 0) {
        SelfCheck_Close(*(undefined4 *)param_1[3]);
      }
    }
    else if (iVar3 == 0xf) {
      *DAT_08018d94 = 0;
      WM_GetClientRect(&local_28);
      GUI_DrawWithColor(&local_28,0xffffff);
      WM_GetClientRect(&local_28);
      sStack_26 = 100;
      local_22 = 0x82;
      GUI_SetColor(0);
      GUI_SetBkColor(0xffffff);
      GUI_SetFont(*DAT_08018dac);
      Text_DrawInRect(s_Self_Checking_08018ddc,&local_28,0xe);
      sStack_26 = local_22;
      local_22 = local_22 + 0x1e;
      Text_DrawInRect(s_Don_t_Insert_Battery_08018dec,&local_28,0xe);
      WM_GetClientRect(&local_28);
      sStack_26 = 200;
      GUI_DrawWithColor(&local_28,DAT_08018db4);
      local_28 = 0x44;
      local_24 = 0xac;
      sStack_26 = 0x100;
      local_22 = 0x108;
      GUI_DrawWithColor(&local_28,0);
      local_24 = local_28 + 0x67;
      local_22 = sStack_26 + 7;
      local_28 = local_28 + 1;
      sStack_26 = sStack_26 + 1;
      GUI_DrawWithColor(&local_28,0xffffff);
    }
    else if (iVar3 == 0x1e) {
      param_1[3] = 0;
    }
    else if (iVar3 == 0x2f) {
      WM_TimerRestartLocked(param_1[1],0x400);
    }
    else if (iVar3 == 0x113) {
      WM_RestartTimer(param_1[3],500);
      Channels_SnapshotForUi();
      uVar4 = WM_SelectWindow(param_1[1]);
      pbVar1 = DAT_08018d94;
      *DAT_08018d94 = *DAT_08018d94 + 10;
      pcVar2 = DAT_08018da0;
      if (*DAT_08018da0 != '\0') {
        *(undefined1 *)(DAT_08018da4 + 0x611) = 0;
        nop_08011b76((int)*(char *)(DAT_08018da8 + 0x12));
        *pbVar1 = 100;
      }
      if (*pbVar1 < 0x65) {
        sStack_26 = 0x102;
        local_22 = 0x106;
        local_28 = 0x46;
        local_24 = *pbVar1 + 0x46;
        GUI_DrawWithColor(&local_28,0);
      }
      if (99 < *pbVar1) {
        *pbVar1 = 0;
        iVar3 = DAT_08018d9c;
        if (*pcVar2 == '\x02') {
          if (*(int *)(DAT_08018d9c + 0x14) == 0) {
            WM_GetClientRect(&local_28);
            sStack_26 = 100;
            local_22 = 0xa0;
            GUI_DrawWithColor(&local_28,0xffffff);
            GUI_SetColor(0xcc00);
            GUI_SetBkColor(0xffffff);
            GUI_SetFont(*DAT_08018dac);
            Text_DrawInRect(s_Self_Checking_Ok_08018db8,&local_28,0xe);
            Buzzer_PlayMelody(9);
          }
          uVar5 = *(int *)(iVar3 + 0x14) + 500;
          *(uint *)(iVar3 + 0x14) = uVar5;
          if (2999 < uVar5) {
            nop_08011b76((int)*(char *)(DAT_08018da8 + 0x12));
            Gui_GoHome();
          }
        }
        else if (*(int *)(DAT_08018d9c + 0x14) == 0) {
          *(undefined4 *)(DAT_08018d9c + 0x14) = 500;
          pbVar1[1] = 1;
          nop_08011b76((int)*(char *)(DAT_08018da8 + 0x12));
          WM_TimerRestartLocked(param_1[1],0x403);
        }
      }
      WM_SelectWindow(uVar4);
    }
    else if (iVar3 == 0x403) {
      if (DAT_08018d94[1] != 0) {
        Buzzer_PlayMelody(6);
        WM_GetClientRect(&local_24);
        local_22 = 100;
        local_1e = 0xa0;
        GUI_DrawWithColor(&local_24,0xffffff);
        GUI_SetColor(0xff);
        GUI_SetBkColor(0xffffff);
        GUI_SetFont(*DAT_08018dac);
        if (((*(byte *)(DAT_08018da4 + 0x250) != 0) || (*(char *)(DAT_08018da4 + 0x390) != '\0')) ||
           (*(char *)(DAT_08018da4 + 0x4d0) != '\0')) {
          local_28 = (ushort)*(byte *)(DAT_08018da4 + 0x250);
          sStack_26 = 0;
          sprintf(DAT_08018db0,s_Err__0x_x__x__x_08018dcc,*(undefined1 *)(DAT_08018da4 + 0x4d0),
                  *(undefined1 *)(DAT_08018da4 + 0x390));
        }
        Text_DrawInRect(DAT_08018db0,&local_24,0xe);
      }
    }
    else {
      WM_DefaultProc(param_1);
    }
  }
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(sStack_26,local_28)));
}

