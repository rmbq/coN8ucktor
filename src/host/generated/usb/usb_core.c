/*
 * generated/usb/usb_core.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08024c60 .. 0x08029910
 */
#include "ghidra_types.h"

// ===== 08029044 Standard_GetConfiguration

/* usb_core.c */

int Standard_GetConfiguration(int param_1)

{
  int *piVar1;
  
  piVar1 = DAT_080298c0;
  if (param_1 == 0) {
    *(undefined2 *)(*DAT_080298c0 + 0x10) = 1;
    return 0;
  }
  (**(code **)*DAT_080298c4)();
  return *piVar1 + 10;
}

// ===== 08029068 Standard_SetConfiguration

/* usb_core.c */

longlong Standard_SetConfiguration(void)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = *DAT_080298c0;
  if (((*(byte *)(DAT_080298c8 + 1) < *(byte *)(iVar1 + 3)) || (*(char *)(iVar1 + 2) != '\0')) ||
     (*(short *)(iVar1 + 4) != 0)) {
    return CONCAT44(unaff_r7,2);
  }
  *(byte *)(iVar1 + 10) = *(byte *)(iVar1 + 3);
  (**(code **)(*DAT_080298c4 + 4))();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0802909e Standard_GetInterface

/* usb_core.c */

int Standard_GetInterface(int param_1)

{
  int *piVar1;
  
  piVar1 = DAT_080298c0;
  if (param_1 == 0) {
    *(undefined2 *)(*DAT_080298c0 + 0x10) = 1;
    return 0;
  }
  (**(code **)(*DAT_080298c4 + 8))();
  return *piVar1 + 0xc;
}

// ===== 080290c2 Standard_SetInterface

/* usb_core.c */

undefined4 Standard_SetInterface(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = DAT_080298c0;
  iVar2 = (**(code **)(*DAT_080298cc + 0x18))
                    (*(undefined1 *)(*DAT_080298c0 + 5),*(undefined1 *)(*DAT_080298c0 + 3));
  iVar3 = *piVar1;
  if ((((*(char *)(iVar3 + 10) == '\0') || (iVar2 != 0)) || (*(char *)(iVar3 + 4) != '\0')) ||
     (*(char *)(iVar3 + 2) != '\0')) {
    return 2;
  }
  (**(code **)(*DAT_080298c4 + 0xc))();
  *(undefined1 *)(*piVar1 + 0xb) = *(undefined1 *)(*piVar1 + 5);
  *(undefined1 *)(*piVar1 + 0xc) = *(undefined1 *)(*piVar1 + 3);
  return 0;
}

// ===== 0802910e Standard_GetStatus

/* usb_core.c */

byte * Standard_GetStatus(int param_1)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  byte *pbVar4;
  
  pbVar2 = DAT_080298d0;
  pbVar4 = (byte *)*DAT_080298c0;
  if (param_1 == 0) {
    pbVar4[0x10] = 2;
    pbVar4[0x11] = 0;
    return (byte *)0x0;
  }
  pbVar2[0] = 0;
  pbVar2[1] = 0;
  bVar1 = *pbVar4;
  if ((bVar1 & 0x7f) == 0) {
    bVar1 = pbVar4[9];
    if ((int)((uint)bVar1 << 0x1a) < 0) {
      *pbVar2 = 2;
    }
    else {
      *pbVar2 = 0;
    }
    if ((int)((uint)bVar1 << 0x19) < 0) {
      *pbVar2 = *pbVar2 | 1;
    }
    else {
      *pbVar2 = *pbVar2 & 0xfe;
    }
  }
  else {
    if ((bVar1 & 0x7f) == 1) {
      return pbVar2;
    }
    if ((bVar1 & 0x7f) != 2) {
      return (byte *)0x0;
    }
    uVar3 = *(uint *)(DAT_080298d4 + (pbVar4[5] & 0xf) * 4);
    if ((int)((uint)pbVar4[5] << 0x18) < 0) {
      if ((uVar3 & 0x30) == 0x10) {
        *pbVar2 = 1;
      }
    }
    else if ((uVar3 & 0x3000) == 0x1000) {
      *pbVar2 = 1;
    }
  }
  (**(code **)(*DAT_080298c4 + 0x10))();
  return pbVar2;
}

// ===== 080291b8 Standard_ClearFeature

/* usb_core.c */

longlong Standard_ClearFeature(void)

{
  uint *puVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  uint in_r3;
  uint uVar5;
  
  puVar1 = DAT_080298d4;
  pbVar2 = (byte *)*DAT_080298c0;
  if ((*pbVar2 & 0x7f) == 0) {
    pbVar2[9] = pbVar2[9] & 0xdf;
    return (ulonglong)in_r3 << 0x20;
  }
  if ((((*pbVar2 & 0x7f) == 2) && (*(short *)(pbVar2 + 2) == 0)) && (pbVar2[4] == 0)) {
    uVar3 = (uint)pbVar2[5];
    uVar5 = uVar3 & 0xffffff7f;
    if ((int)(uVar3 << 0x18) < 0) {
      uVar4 = DAT_080298d4[uVar5] & 0x30;
    }
    else {
      uVar4 = DAT_080298d4[uVar5] & 0x3000;
    }
    if (((uVar5 < *DAT_080298c8) && (uVar4 != 0)) && (pbVar2[10] != 0)) {
      if ((int)(uVar3 << 0x18) < 0) {
        if ((DAT_080298d4[uVar5] & 0x30) == 0x10) {
          ClearDTOG_TX(uVar5);
          SetEPTxStatus(uVar5,0x30);
        }
      }
      else if ((DAT_080298d4[uVar5] & 0x3000) == 0x1000) {
        if ((pbVar2[5] & 0x7f) == 0) {
          SetEPRxCount(0,*(undefined1 *)(DAT_080298d8 + 0x2c));
          *puVar1 = *puVar1 & 0xbf8f ^ 0x3000 | 0x8080;
        }
        else {
          ClearDTOG_RX(uVar5);
          puVar1[uVar5] = puVar1[uVar5] & 0xbf8f ^ 0x3000 | 0x8080;
        }
      }
      (**(code **)(*DAT_080298c4 + 0x14))();
      return (ulonglong)in_r3 << 0x20;
    }
  }
  return CONCAT44(in_r3,2);
}

// ===== 08029292 Standard_SetEndPointFeature

/* usb_core.c */

longlong Standard_SetEndPointFeature(void)

{
  uint uVar1;
  int iVar2;
  uint in_r3;
  uint uVar3;
  uint uVar4;
  
  iVar2 = *DAT_080298c0;
  uVar3 = (uint)*(byte *)(iVar2 + 5);
  uVar1 = uVar3 & 0xffffff7f;
  uVar4 = *(uint *)(DAT_080298d4 + uVar1 * 4);
  if ((int)(uVar3 << 0x18) < 0) {
    uVar4 = uVar4 & 0x30;
  }
  else {
    uVar4 = uVar4 & 0x3000;
  }
  if ((((*DAT_080298c8 <= uVar1) || (*(short *)(iVar2 + 2) != 0)) || (uVar4 == 0)) ||
     (*(char *)(iVar2 + 10) == '\0')) {
    return CONCAT44(in_r3,2);
  }
  uVar4 = *(uint *)(DAT_080298d4 + uVar1 * 4);
  if ((int)(uVar3 << 0x18) < 0) {
    *(uint *)(DAT_080298d4 + uVar1 * 4) = uVar4 & 0x8fbf ^ 0x10 | 0x8080;
  }
  else {
    *(uint *)(DAT_080298d4 + uVar1 * 4) = uVar4 & 0xbf8f ^ 0x1000 | 0x8080;
  }
  (**(code **)(*DAT_080298c4 + 0x18))();
  return (ulonglong)in_r3 << 0x20;
}

// ===== 08029312 Standard_SetDeviceFeature

/* usb_core.c */

longlong Standard_SetDeviceFeature(void)

{
  uint unaff_r7;
  
  *(byte *)(*DAT_080298c0 + 9) = *(byte *)(*DAT_080298c0 + 9) | 0x20;
  (**(code **)(*DAT_080298c4 + 0x1c))();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0802934c DataStageOut

/* usb_core.c */

undefined4 DataStageOut(void)

{
  int *piVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 in_r3;
  ushort *puVar6;
  ushort uVar7;
  
  piVar1 = DAT_080298c0;
  iVar3 = *DAT_080298c0;
  puVar6 = (ushort *)(iVar3 + 0x10);
  uVar7 = *puVar6;
  if ((*(code **)(iVar3 + 0x18) != (code *)0x0) && (uVar7 != 0)) {
    if (*(ushort *)(iVar3 + 0x14) < uVar7) {
      uVar7 = *(ushort *)(iVar3 + 0x14);
    }
    uVar4 = (**(code **)(iVar3 + 0x18))(uVar7);
    *puVar6 = *puVar6 - uVar7;
    *(ushort *)(iVar3 + 0x12) = uVar7 + *(short *)(iVar3 + 0x12);
    uVar5 = GetEPRxAddr(0);
    PMAToUserBufferCopy(uVar4,uVar5,uVar7);
  }
  if (*puVar6 != 0) {
    *DAT_080298dc = 0x3000;
    SetEPTxCount(0);
    *DAT_080298e0 = 0x30;
  }
  if (*(ushort *)(iVar3 + 0x14) <= *puVar6) {
    *(undefined1 *)(*piVar1 + 8) = 3;
    return in_r3;
  }
  if (*puVar6 != 0) {
    *(undefined1 *)(*piVar1 + 8) = 5;
    return in_r3;
  }
  *(undefined1 *)(*piVar1 + 8) = 6;
  (**(code **)(*DAT_080298cc + 8))();
  puVar2 = DAT_080298e0;
  if (*(char *)(*piVar1 + 8) == '\b') {
    *DAT_080298dc = 0x1000;
    *puVar2 = 0x10;
    return in_r3;
  }
  *(undefined4 *)(DAT_080298e8 + (*DAT_080298e4 & 0xffff) * 2) = 0;
  *puVar2 = 0x30;
  return in_r3;
}

// ===== 08029414 DataStageIn

/* usb_core.c */

void DataStageIn(void)

{
  ushort uVar1;
  int *piVar2;
  undefined2 *puVar3;
  char *pcVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 uVar8;
  ushort *puVar9;
  ushort uVar10;
  
  pcVar4 = DAT_080298ec;
  puVar3 = DAT_080298e0;
  piVar2 = DAT_080298c0;
  iVar5 = *DAT_080298c0;
  puVar9 = (ushort *)(iVar5 + 0x10);
  uVar1 = *puVar9;
  if ((uVar1 == 0) && (*(char *)(iVar5 + 8) == '\x04')) {
    if (*DAT_080298ec == '\0') {
      uVar8 = 7;
      *DAT_080298e0 = 0x10;
    }
    else {
      *(undefined4 *)(DAT_080298e8 + (*DAT_080298e4 & 0xffff) * 2) = 0;
      *puVar3 = 0x30;
      uVar8 = 4;
      *pcVar4 = '\0';
    }
  }
  else {
    uVar10 = *(ushort *)(iVar5 + 0x14);
    if (uVar10 < uVar1) {
      uVar8 = 2;
    }
    else {
      uVar8 = 4;
      uVar10 = uVar1;
    }
    uVar6 = (**(code **)(iVar5 + 0x18))(uVar10);
    uVar7 = GetEPTxAddr(0);
    UserToPMABufferCopy(uVar6,uVar7,uVar10);
    SetEPTxCount(0,uVar10);
    *puVar9 = *puVar9 - uVar10;
    *(ushort *)(iVar5 + 0x12) = uVar10 + *(short *)(iVar5 + 0x12);
    *DAT_080298e0 = 0x30;
    *DAT_080298dc = 0x3000;
  }
  *(undefined1 *)(*piVar2 + 8) = uVar8;
  return;
}

// ===== 080294bc NoData_Setup0

/* usb_core.c */

undefined4 NoData_Setup0(void)

{
  byte bVar1;
  int *piVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  byte *pbVar7;
  undefined4 in_r3;
  
  piVar2 = DAT_080298c0;
  iVar4 = 2;
  pbVar7 = (byte *)*DAT_080298c0;
  bVar1 = pbVar7[1];
  if ((*pbVar7 & 0x7f) == 0) {
    if (bVar1 == 9) {
      iVar4 = Standard_SetConfiguration();
    }
    else if (bVar1 == 5) {
      if (((0x7f < pbVar7[3]) || (pbVar7[2] != 0)) ||
         ((*(short *)(pbVar7 + 4) != 0 || (pbVar7[10] != 0)))) {
        uVar3 = 8;
        goto LAB_0802959e;
      }
      iVar4 = 0;
    }
    else if (bVar1 == 3) {
      if ((pbVar7[3] == 1) && (*(short *)(pbVar7 + 4) == 0)) {
        iVar4 = Standard_SetDeviceFeature();
      }
    }
    else if ((((bVar1 == 1) && (pbVar7[3] == 1)) && (*(short *)(pbVar7 + 4) == 0)) &&
            ((int)((uint)pbVar7[9] << 0x1a) < 0)) {
      *DAT_080298f0 = 0;
      iVar4 = Standard_ClearFeature();
    }
  }
  else {
    bVar6 = *pbVar7 & 0x7f;
    if (bVar6 == 1) {
      if (bVar1 == 0xb) {
        iVar4 = Standard_SetInterface();
      }
    }
    else if (bVar6 == 2) {
      if (bVar1 == 1) {
        iVar4 = Standard_ClearFeature();
      }
      else if (bVar1 == 3) {
        iVar4 = Standard_SetEndPointFeature();
      }
    }
  }
  iVar5 = 0;
  if ((iVar4 == 0) || (iVar5 = (**(code **)(*DAT_080298cc + 0x14))(bVar1), iVar5 != 3)) {
    if (iVar5 == 0) {
      uVar3 = 6;
      *(undefined4 *)(DAT_080298e8 + (*DAT_080298e4 & 0xffff) * 2) = 0;
      *DAT_080298e0 = 0x30;
    }
    else {
      uVar3 = 8;
    }
  }
  else {
    uVar3 = 9;
  }
LAB_0802959e:
  *(undefined1 *)(*piVar2 + 8) = uVar3;
  return in_r3;
}

// ===== 080295a4 Data_Setup0

/* usb_core.c */

undefined4 Data_Setup0(void)

{
  byte bVar1;
  int *piVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined4 in_r3;
  code *pcVar9;
  
  piVar2 = DAT_080298c0;
  pbVar3 = (byte *)*DAT_080298c0;
  bVar1 = pbVar3[1];
  pcVar9 = (code *)0x0;
  if (bVar1 == 6) {
    if ((*pbVar3 & 0x7f) == 0) {
      bVar1 = pbVar3[2];
      if (bVar1 == 1) {
        pcVar9 = *(code **)(*DAT_080298cc + 0x1c);
      }
      else if (bVar1 == 2) {
        pcVar9 = *(code **)(*DAT_080298cc + 0x20);
      }
      else if (bVar1 == 3) {
        pcVar9 = *(code **)(*DAT_080298cc + 0x24);
      }
    }
  }
  else if ((((bVar1 == 0) && (*(short *)(pbVar3 + 2) == 0)) && (*(short *)(pbVar3 + 6) == 2)) &&
          (pbVar3[4] == 0)) {
    bVar1 = *pbVar3;
    if (((bVar1 & 0x7f) == 0) && (*(short *)(pbVar3 + 4) == 0)) {
      pcVar9 = DAT_080298f4;
    }
    else if ((bVar1 & 0x7f) == 1) {
      iVar4 = (**(code **)(*DAT_080298cc + 0x18))(pbVar3[5],0);
      if ((iVar4 == 0) && (*(char *)(*piVar2 + 10) != '\0')) {
        pcVar9 = DAT_080298f4;
      }
    }
    else if ((bVar1 & 0x7f) == 2) {
      bVar1 = pbVar3[5];
      uVar5 = bVar1 & 0xf;
      uVar8 = *(uint *)(DAT_080298d4 + uVar5 * 4);
      if ((int)((uint)bVar1 << 0x18) < 0) {
        uVar8 = uVar8 & 0x30;
      }
      else {
        uVar8 = uVar8 & 0x3000;
      }
      if (((uVar5 < *DAT_080298c8) && ((bVar1 & 0x70) == 0)) && (uVar8 != 0)) {
        pcVar9 = DAT_080298f4;
      }
    }
  }
  else if (bVar1 == 8) {
    if ((*pbVar3 & 0x7f) == 0) {
      pcVar9 = DAT_080298f8;
    }
  }
  else if (((((bVar1 == 10) && ((*pbVar3 & 0x7f) == 1)) &&
            ((pbVar3[10] != 0 && ((*(short *)(pbVar3 + 2) == 0 && (pbVar3[4] == 0)))))) &&
           (*(short *)(pbVar3 + 6) == 1)) &&
          (iVar4 = (**(code **)(*DAT_080298cc + 0x18))(pbVar3[5],0), iVar4 == 0)) {
    pcVar9 = DAT_080298fc;
  }
  if (pcVar9 == (code *)0x0) {
    iVar4 = (**(code **)(*DAT_080298cc + 0x10))(*(undefined1 *)(*piVar2 + 1));
    if (iVar4 == 3) goto LAB_080296e2;
  }
  else {
    *(undefined2 *)(*piVar2 + 0x12) = 0;
    *(code **)(*piVar2 + 0x18) = pcVar9;
    (*pcVar9)(0);
    iVar4 = 0;
  }
  pbVar3 = (byte *)*piVar2;
  uVar8 = (uint)*(ushort *)(pbVar3 + 0x10);
  if (uVar8 != 0xffff) {
    if ((iVar4 == 2) || (uVar8 == 0)) {
      pbVar3[8] = 8;
      return in_r3;
    }
    if (-1 < (int)((uint)*pbVar3 << 0x18)) {
      pbVar3[8] = 3;
      *DAT_080298dc = 0x3000;
      return in_r3;
    }
    uVar5 = (uint)*(ushort *)(pbVar3 + 6);
    if (uVar5 < uVar8) {
      *(ushort *)(pbVar3 + 0x10) = *(ushort *)(pbVar3 + 6);
    }
    else if (uVar8 < uVar5) {
      uVar6 = (uint)*(byte *)(*DAT_080298cc + 0x2c);
      if (uVar8 < uVar6) {
        *DAT_080298ec = 0;
      }
      else if (uVar8 == uVar6 * (uVar8 / uVar6)) {
        *DAT_080298ec = 1;
      }
    }
    *(ushort *)(*piVar2 + 0x14) = (ushort)*(byte *)(*DAT_080298cc + 0x2c);
    uVar7 = DataStageIn(uVar5);
    return uVar7;
  }
LAB_080296e2:
  *(undefined1 *)(*piVar2 + 8) = 9;
  return in_r3;
}

// ===== 0802975c Setup0_Process

/* usb_core.c */

longlong Setup0_Process(void)

{
  int *piVar1;
  undefined2 uVar2;
  int iVar3;
  undefined1 *puVar4;
  uint unaff_r7;
  
  piVar1 = DAT_080298c0;
  puVar4 = (undefined1 *)
           (DAT_08029904 + (uint)*(ushort *)(DAT_08029900 + (*DAT_080298e4 & 0xffff) * 2) * 2);
  if (((undefined1 *)*DAT_080298c0)[8] != '\t') {
    *(undefined1 *)*DAT_080298c0 = *puVar4;
    *(undefined1 *)(*piVar1 + 1) = puVar4[1];
    uVar2 = ByteSwap(*(undefined2 *)(puVar4 + 4));
    *(undefined2 *)(*piVar1 + 2) = uVar2;
    uVar2 = ByteSwap(*(undefined2 *)(puVar4 + 8));
    *(undefined2 *)(*piVar1 + 4) = uVar2;
    *(undefined2 *)(*piVar1 + 6) = *(undefined2 *)(puVar4 + 0xc);
  }
  *(undefined1 *)(*piVar1 + 8) = 1;
  if (*(short *)(*piVar1 + 6) == 0) {
    NoData_Setup0();
  }
  else {
    Data_Setup0();
  }
  SetEPRxCount(0,*(undefined1 *)(DAT_080298d8 + 0x2c));
  iVar3 = *DAT_080298c0;
  if (*(char *)(iVar3 + 8) == '\b') {
    *DAT_080298dc = 0x1000;
    *DAT_080298e0 = 0x10;
  }
  if (*(char *)(iVar3 + 8) == '\t') {
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 080297be In0_Process

/* usb_core.c */

longlong In0_Process(void)

{
  byte bVar1;
  int *piVar2;
  undefined1 uVar3;
  byte *pbVar4;
  int iVar5;
  uint unaff_r7;
  
  piVar2 = DAT_080298c0;
  pbVar4 = (byte *)*DAT_080298c0;
  bVar1 = pbVar4[8];
  if ((bVar1 == 2) || (bVar1 == 4)) {
    DataStageIn();
    uVar3 = *(undefined1 *)(*piVar2 + 8);
  }
  else if (bVar1 == 6) {
    if ((pbVar4[1] == 5) && ((*pbVar4 & 0x7f) == 0)) {
      SetDeviceAddress(pbVar4[3]);
      (**(code **)(*DAT_080298c4 + 0x20))();
    }
    (**(code **)(*DAT_080298cc + 8))();
    uVar3 = 8;
  }
  else {
    uVar3 = 8;
  }
  *(undefined1 *)(*piVar2 + 8) = uVar3;
  SetEPRxCount(0,*(undefined1 *)(DAT_080298d8 + 0x2c));
  iVar5 = *DAT_080298c0;
  if (*(char *)(iVar5 + 8) == '\b') {
    *DAT_080298dc = 0x1000;
    *DAT_080298e0 = 0x10;
  }
  if (*(char *)(iVar5 + 8) == '\t') {
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 08029810 Out0_Process

/* usb_core.c */

longlong Out0_Process(void)

{
  char cVar1;
  int *piVar2;
  undefined1 uVar3;
  int iVar4;
  uint unaff_r7;
  
  piVar2 = DAT_080298c0;
  cVar1 = *(char *)(*DAT_080298c0 + 8);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    uVar3 = 8;
  }
  else if ((cVar1 == '\x03') || (cVar1 == '\x05')) {
    DataStageOut();
    uVar3 = *(undefined1 *)(*piVar2 + 8);
  }
  else if (cVar1 == '\a') {
    (**(code **)(*DAT_080298cc + 0xc))();
    uVar3 = 8;
  }
  else {
    uVar3 = 8;
  }
  *(undefined1 *)(*piVar2 + 8) = uVar3;
  SetEPRxCount(0,*(undefined1 *)(DAT_080298d8 + 0x2c));
  iVar4 = *DAT_080298c0;
  if (*(char *)(iVar4 + 8) == '\b') {
    *DAT_080298dc = 0x1000;
    *DAT_080298e0 = 0x10;
  }
  if (*(char *)(iVar4 + 8) == '\t') {
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 08029884 SetDeviceAddress

/* usb_core.c */

void SetDeviceAddress(uint param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar2 = DAT_080298d4;
  bVar1 = *DAT_080298c8;
  for (uVar3 = 0; uVar3 < bVar1; uVar3 = uVar3 + 1) {
    uVar4 = uVar3 & 0xff;
    *(uint *)(iVar2 + uVar4 * 4) = *(uint *)(iVar2 + uVar4 * 4) & 0x8f8f | uVar4 | 0x8080;
  }
  *DAT_08029908 = param_1 | 0x80;
  return;
}

