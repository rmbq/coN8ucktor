/*
 * app/settings.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001a85a Settings_NeedsConfirm

/* fuzzy 0.97 from 0x08012b6c */

undefined4 Settings_NeedsConfirm(void)

{
  char cVar1;
  
  if ((*(char *)(DAT_0001b038 + 8) == '\0') &&
     (cVar1 = *(char *)(DAT_0001b038 + 9), (cVar1 == '\x03' || cVar1 == '\x01') || cVar1 == '\x02'))
  {
    return 0;
  }
  return 1;
}

// ===== 0001a9de Settings_IsCharge

/* exact 1.00 from 0x08012da2 */

uint Settings_IsCharge(void)

{
  return -(uint)(*(char *)(DAT_0001b038 + 8) == '\0') >> 0x1f;
}

// ===== 0001aec0 Settings_CommitIfChanged

void Settings_CommitIfChanged(void)

{
  byte *pbVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint unaff_r4;
  bool bVar5;
  bool bVar6;
  
  puVar3 = DAT_0001b038;
  iVar2 = DAT_0001b030;
  pbVar1 = (byte *)(DAT_0001b038 + 2);
  uVar4 = (uint)*(byte *)(DAT_0001b030 + 0x15);
  bVar5 = uVar4 == *pbVar1;
  if (bVar5) {
    uVar4 = (uint)*(byte *)(DAT_0001b030 + 0x16);
    unaff_r4 = (uint)*(byte *)((int)DAT_0001b038 + 9);
  }
  bVar6 = bVar5 && uVar4 == unaff_r4;
  if (bVar5 && uVar4 == unaff_r4) {
    bVar6 = *(char *)(DAT_0001b030 + 0x13) == *(char *)((int)DAT_0001b038 + 10);
  }
  if (!bVar6) {
    *(undefined1 *)(DAT_0001b038 + 3) = 1;
  }
  *(byte *)(iVar2 + 0x15) = *pbVar1;
  *(undefined1 *)(iVar2 + 0x16) = *(undefined1 *)((int)puVar3 + 9);
  *(short *)(iVar2 + 0x1c) = (short)puVar3[1];
  *(undefined4 *)(iVar2 + 0x30) = *puVar3;
  *(undefined1 *)(iVar2 + 0x13) = *(undefined1 *)((int)puVar3 + 10);
  GUI_X_IncTick();
  return;
}

// ===== 0001aefc Settings_LoadToEdit

void Settings_LoadToEdit(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = DAT_0001b038;
  iVar1 = DAT_0001b030;
  *(undefined1 *)(DAT_0001b038 + 2) = *(undefined1 *)(DAT_0001b030 + 0x15);
  *(undefined1 *)((int)puVar2 + 9) = *(undefined1 *)(iVar1 + 0x16);
  puVar2[1] = (uint)*(ushort *)(iVar1 + 0x1c);
  *puVar2 = *(undefined4 *)(iVar1 + 0x30);
  *(undefined1 *)((int)puVar2 + 10) = *(undefined1 *)(iVar1 + 0x13);
  return;
}

// ===== 0002250c Settings_Defaults

void Settings_Defaults(void)

{
  undefined1 *puVar1;
  undefined4 unaff_r7;
  
  puVar1 = DAT_00022774;
  *DAT_00022774 = 0x80;
  puVar1[1] = 0xf0;
  puVar1[3] = 3;
  puVar1[4] = 2;
  puVar1[6] = 1;
  puVar1[7] = 3;
  puVar1[7] = 0;
  puVar1[0x13] = 0;
  puVar1[0x15] = 0;
  puVar1[0x16] = 0;
  *(undefined2 *)(puVar1 + 0x1c) = 1000;
  puVar1[0x14] = 0;
  *(undefined **)(puVar1 + 0x30) = &DAT_0000bb80;
  *(undefined4 *)(puVar1 + 0x34) = 0;
  __aeabi_memcpy(puVar1 + 10,&DAT_00022770,8);
  GUI_X_IncTick(unaff_r7);
  return;
}

// ===== 00022556 Settings_ValidateChannelMask

void Settings_ValidateChannelMask(int param_1)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = 0;
  uVar3 = 0xffffffff;
  uVar4 = 0;
  do {
    if ((((uint)*(ushort *)(param_1 + 0x1e) & 1 << (uVar4 & 0xff)) != 0) &&
       (uVar2 = uVar4, uVar4 == *(byte *)(param_1 + 8))) {
      uVar3 = uVar4;
    }
    uVar1 = (undefined1)uVar2;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 8);
  if (uVar3 == 0xffffffff) {
    if ((int)((uint)*(ushort *)(param_1 + 0x1e) << 0x1f) < 0) {
      uVar1 = 0;
    }
    *(undefined1 *)(param_1 + 8) = uVar1;
  }
  return;
}

// ===== 0002258a Settings_Clamp

void Settings_Clamp(void)

{
  int iVar1;
  
  iVar1 = DAT_00022774;
  if (3 < *(byte *)(DAT_00022774 + 3)) {
    *(undefined1 *)(DAT_00022774 + 3) = 3;
  }
  if (2 < *(byte *)(iVar1 + 4)) {
    *(undefined1 *)(iVar1 + 4) = 2;
  }
  if (3 < *(byte *)(iVar1 + 0x15)) {
    *(undefined1 *)(iVar1 + 0x15) = 0;
  }
  if (7 < *(byte *)(iVar1 + 0x16)) {
    *(undefined1 *)(iVar1 + 0x16) = 0;
  }
  if (*(char *)(iVar1 + 0x15) == '\x01') {
    if (*(ushort *)(iVar1 + 0x1c) < 0x3e9) goto LAB_000225d2;
  }
  else if (*(ushort *)(iVar1 + 0x1c) < 0x5dd) goto LAB_000225d2;
  *(undefined2 *)(iVar1 + 0x1c) = 1000;
LAB_000225d2:
  if (&DAT_0000bb80 < *(undefined **)(iVar1 + 0x30)) {
    *(undefined **)(iVar1 + 0x30) = &DAT_0000bb80;
  }
  return;
}

// ===== 00022602 Settings_Apply

void Settings_Apply(void)

{
  int iVar1;
  
  Settings_LoadFromFlash();
  Settings_Clamp();
  iVar1 = DAT_00022774;
  if (*(char *)(DAT_00022774 + 0x16) == '\0') {
    *(undefined1 *)(DAT_00022774 + 0x13) = 0;
  }
  Backlight_SetLevel(*(undefined1 *)(iVar1 + 4));
  Buzzer_SetVolume(*(undefined1 *)(iVar1 + 3));
  Settings_LoadToEdit();
  return;
}

// ===== 00022660 Option_Set

longlong Option_Set(int param_1,uint param_2)

{
  ushort uVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    return (ulonglong)param_2 << 0x20;
  }
  if (param_1 << 0x19 < 0) {
    uVar1 = (ushort)param_1 | 0x80;
  }
  else {
    uVar1 = (ushort)param_1 & 0xff7f;
  }
  *(ushort *)(DAT_00022774 + 0x1e) = uVar1;
  Settings_ValidateChannelMask();
  GUI_X_IncTick();
  return CONCAT44(unaff_r7,1);
}

// ===== 00022684 Settings_CountEnabledChannels

int Settings_CountEnabledChannels(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = 0;
  uVar2 = 0;
  do {
    if (((uint)*(ushort *)(DAT_00022774 + 0x1e) & 1 << (uVar2 & 0xff)) != 0) {
      iVar1 = iVar1 + 1;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return iVar1;
}

// ===== 000226a0 Settings_frag_000226a0

/* compiler fragment; callers: Settings_LoadFromFlash,Settings_SaveIfDirty */

char Settings_frag_000226a0(void)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  
  cVar2 = '\0';
  iVar3 = 3;
  do {
    pcVar1 = (char *)(DAT_00022774 + iVar3);
    iVar3 = iVar3 + 1;
    cVar2 = *pcVar1 + cVar2;
  } while (iVar3 < 0x40);
  return cVar2;
}

// ===== 000226b4 Settings_SaveIfDirty

undefined4 Settings_SaveIfDirty(void)

{
  byte bVar1;
  byte *pbVar2;
  char *pcVar3;
  byte bVar4;
  undefined4 uVar5;
  undefined4 in_r3;
  
  pcVar3 = DAT_0002277c;
  if (*DAT_0002277c == '\0') {
    return in_r3;
  }
  vPortEnterCritical();
  *pcVar3 = '\0';
  vPortExitCritical();
  pbVar2 = DAT_00022774;
  bVar1 = *DAT_00022774;
  *DAT_00022774 = bVar1 + 1;
  if (0x7f < (byte)(bVar1 + 1)) {
    Settings_frag_0002281c(0x7c000);
    *pbVar2 = 0;
  }
  bVar1 = *pbVar2;
  bVar4 = Settings_frag_000226a0();
  pbVar2[2] = bVar4;
  uVar5 = Settings_frag_00022812((uint)bVar1 * 0x40 + 0x7c000,pbVar2,0x40,in_r3);
  return uVar5;
}

// ===== 00022700 Settings_LoadFromFlash

/* scan 0x40-byte slots from 0x7C000 */

uint Settings_LoadFromFlash(void)

{
  int iVar1;
  uint in_r3;
  uint uVar2;
  undefined4 local_10;
  
  uVar2 = 0;
  local_10 = in_r3;
  while( true ) {
    Settings_LoadFromFlash_frag_0002300c(&local_10,2,uVar2 * 0x40 + 0x7c000);
    iVar1 = DAT_00022774;
    if ((local_10 & 0xff) == 0xff && local_10._1_1_ == -1) break;
    if ((local_10 & 0xff) != uVar2 || local_10._1_1_ != -0x10) goto LAB_00022760;
    if (uVar2 == 0x7f) {
      Settings_LoadFromFlash_frag_0002300c(DAT_00022774,0x40,DAT_00022788);
      uVar2 = Settings_frag_000226a0();
      if (*(byte *)(iVar1 + 2) == uVar2) {
        return local_10;
      }
      goto LAB_00022760;
    }
    uVar2 = uVar2 + 1;
    if (0x7f < uVar2) {
      return local_10;
    }
  }
  if (uVar2 != 0) {
    Settings_LoadFromFlash_frag_0002300c(DAT_00022774,0x40,DAT_00022784 + uVar2 * 0x40);
    uVar2 = Settings_frag_000226a0();
    if (*(byte *)(iVar1 + 2) == uVar2) {
      return local_10;
    }
  }
LAB_00022760:
  Settings_Defaults();
  return local_10;
}

// ===== 00022812 Settings_frag_00022812

/* compiler fragment; callers: Settings_ErasePageIfNeeded,Settings_SaveIfDirty */

longlong Settings_frag_00022812(void)

{
  uint unaff_r7;
  
  disableIRQinterrupts();
  EFM_ProgramBuffer();
  enableIRQinterrupts();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002281c Settings_frag_0002281c

/* compiler fragment; callers: Settings_ErasePageIfNeeded,Settings_SaveIfDirty */

longlong Settings_frag_0002281c(void)

{
  uint unaff_r7;
  
  disableIRQinterrupts();
  EFM_SingleProgram();
  enableIRQinterrupts();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002300c Settings_LoadFromFlash_frag_0002300c

/* compiler fragment; callers: Settings_LoadFromFlash */

void Settings_LoadFromFlash_frag_0002300c(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_1 + uVar1) = *(undefined1 *)(param_3 + uVar1);
  }
  return;
}

// ===== 00023026 Settings_ErasePageIfNeeded

/* flash 0x7A000 */

longlong Settings_ErasePageIfNeeded(void)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = Settings_frag_0002281c(0x7a000);
  if (iVar1 == 0) {
    Settings_frag_00022812(0x7a000,DAT_00023078,0xc);
    return (ulonglong)unaff_r7 << 0x20;
  }
  return CONCAT44(unaff_r7,1);
}

// ===== 00023046 Settings_Crc

/* fuzzy 0.86 from 0x0801c60e */

short Settings_Crc(void)

{
  short sVar1;
  byte *pbVar2;
  int iVar3;
  
  sVar1 = 0;
  pbVar2 = DAT_00023078;
  iVar3 = 10;
  while (iVar3 != 0) {
    sVar1 = sVar1 + (ushort)*pbVar2;
    pbVar2 = pbVar2 + 1;
    iVar3 = iVar3 + -1;
  }
  return sVar1;
}

