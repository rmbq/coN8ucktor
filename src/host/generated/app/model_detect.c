/*
 * generated/app/model_detect.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080218a6 .. 0x08021db4
 */
#include "ghidra_types.h"

// ===== 080218a6 Board_DacOff

void Board_DacOff(void)

{
  undefined4 unaff_r7;
  
  Dac_SetCh1(0);
  Dac_SetCh2(0);
  DAC_Cmd(0);
  DAC_Cmd(0x10,0,unaff_r7);
  return;
}

// ===== 080218c8 Dac1_Init

void Dac1_Init(void)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_c;
  
  RCC_APB1PeriphClockCmd(0x20000000,1);
  DAC_StructInit(&local_18);
  local_18 = 0x3c;
  local_14 = 0;
  local_c = 0;
  DAC_Init(0,&local_18);
  DAC_Cmd(0,1);
  return;
}

// ===== 080218f8 Dac2_Init

void Dac2_Init(void)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_c;
  
  DAC_StructInit(&local_18);
  local_18 = 0x3c;
  local_14 = 0;
  local_c = 0;
  DAC_Init(0x10,&local_18);
  DAC_Cmd(0x10,1);
  Dac_SetCh2(0);
  return;
}

// ===== 08021926 DelayMs_Chunked

void DelayMs_Chunked(uint param_1)

{
  while (param_1 != 0) {
    if (param_1 < 100) {
      vTaskDelay(param_1);
      param_1 = 0;
    }
    else {
      vTaskDelay(100);
      param_1 = param_1 - 100;
    }
    Delay_Hook_nop();
  }
  return;
}

// ===== 0802194c ModelDetect_Process

/* DAC/ADC based board/model detection state machine */

undefined4 ModelDetect_Process(void)

{
  ushort uVar1;
  bool bVar2;
  char *pcVar3;
  ushort *puVar4;
  ushort *puVar5;
  uint uVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined4 in_r3;
  
  pcVar3 = DAT_08021da4;
  uVar6 = *DAT_08021da0;
  switch(*DAT_08021da4) {
  case '\0':
    DelayMs_Chunked(100);
    puVar4 = DAT_08021dac;
    *(ushort *)(pcVar3 + 2) = *DAT_08021dac;
    puVar5 = DAT_08021db0;
    *(ushort *)(pcVar3 + 4) = *DAT_08021db0;
    Dac1_Init();
    Dac_SetCh1(1000);
    DelayMs_Chunked(100);
    if ((*puVar4 < 0x12d) || (99 < *puVar5)) {
      Dac_SetCh1(0);
      DelayMs_Chunked(0x32);
      if (*puVar5 < 100) {
        *pcVar3 = '\x02';
        return in_r3;
      }
      uVar6 = (uint)*(ushort *)(pcVar3 + 2);
      if ((300 < uVar6) && (uVar8 = (uint)*(ushort *)(pcVar3 + 4), 300 < uVar8)) {
        if ((uVar6 - 0x641 < 599) && (uVar8 - 0x8fd < 599)) {
          pcVar3[1] = '\x06';
        }
        else if ((uVar8 - 0x641 < 599) && (uVar6 - 0x8fd < 599)) {
          pcVar3[1] = '\a';
        }
        else if ((uVar8 - 0x8fd < 599) && (uVar6 - 0x8fd < 599)) {
          pcVar3[1] = '\b';
        }
        *pcVar3 = '\x0f';
        return in_r3;
      }
    }
    *pcVar3 = '\x0e';
    return in_r3;
  case '\x01':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 1000;
      Delay_Hook_nop();
    }
    uVar7 = vTaskDelay(100,in_r3);
    return uVar7;
  case '\x02':
    Dac_SetCh1(1000);
    for (uVar6 = 0; uVar6 < 0x8c; uVar6 = uVar6 + 1) {
      vTaskDelay(10);
      if (uVar6 % 5 == 0) {
        Delay_Hook_nop();
      }
      if (((*DAT_08021db0 < 100) && (*pcVar3 == '\x02')) && (100 < uVar6)) {
        if (pcVar3[1] == '\x03') {
          *pcVar3 = '\x04';
        }
        else {
          *pcVar3 = '\x03';
        }
      }
    }
    if (*pcVar3 == '\x02') {
      *pcVar3 = '\x0f';
      return in_r3;
    }
    break;
  case '\x03':
    Dac2_Init();
    Dac_SetCh1(1000);
    Dac_SetCh2(1000);
    DelayMs_Chunked(100);
    if (*DAT_08021da8 < 0x2135) {
      *pcVar3 = '\x0f';
      return in_r3;
    }
    pcVar3[1] = '\x03';
    *pcVar3 = '\x01';
    return in_r3;
  case '\x04':
    Dac2_Init();
    Dac_SetCh1(1000);
    Dac_SetCh2(4000);
    DelayMs_Chunked(100);
    puVar4 = DAT_08021da8;
    uVar1 = *DAT_08021da8;
    bVar2 = false;
    while (!bVar2) {
      Dac_SetCh1(4000);
      Dac_SetCh2(4000);
      DelayMs_Chunked(10);
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      DelayMs_Chunked(10);
      bVar2 = true;
    }
    *pcVar3 = '\x01';
    if ((int)((uint)*puVar4 - (uint)uVar1) < 0x97) {
      pcVar3[1] = '\x03';
      Dac_SetCh1(1000);
      Dac_SetCh2(0);
      uVar7 = DelayMs_Chunked(100,in_r3);
      return uVar7;
    }
    pcVar3[1] = '\x04';
    bVar2 = false;
    while (!bVar2) {
      Dac_SetCh1(1000);
      Dac_SetCh2(1000);
      DelayMs_Chunked(10);
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      DelayMs_Chunked(10);
      bVar2 = true;
    }
    break;
  case '\x05':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 3000;
      Dac_SetCh1(4000);
      Dac_SetCh2(1000);
      *pcVar3 = '\x01';
      return in_r3;
    }
    break;
  case '\x06':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 3000;
      Dac_SetCh1(1000);
      Dac_SetCh2(1000);
      *pcVar3 = '\b';
      return in_r3;
    }
    break;
  case '\b':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 3000;
      *pcVar3 = '\t';
      return in_r3;
    }
    break;
  case '\t':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 5000;
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      *pcVar3 = '\n';
      return in_r3;
    }
    break;
  case '\n':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 2000;
      Dac_SetCh1(4000);
      Dac_SetCh2(4000);
      vTaskDelay(0x14);
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      *pcVar3 = '\v';
      return in_r3;
    }
    break;
  case '\v':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 2000;
      Dac_SetCh1(4000);
      Dac_SetCh2(4000);
      vTaskDelay(0x14);
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      *pcVar3 = '\f';
      return in_r3;
    }
    break;
  case '\f':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 2000;
      Dac_SetCh1(1000);
      Dac_SetCh2(1000);
      vTaskDelay(0x14);
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      *pcVar3 = '\r';
      return in_r3;
    }
    break;
  case '\r':
    if (*(uint *)(DAT_08021da4 + 8) < uVar6) {
      *(uint *)(DAT_08021da4 + 8) = uVar6 + 2000;
      Dac_SetCh1(1000);
      Dac_SetCh2(1000);
      vTaskDelay(0x14);
      Dac_SetCh1(1000);
      Dac_SetCh2(4000);
      *pcVar3 = '\x01';
    }
    break;
  case '\x0e':
    if (*DAT_08021da8 < 0x1b59) {
      DAT_08021da4[1] = '\x01';
    }
    else {
      DAT_08021da4[1] = '\t';
    }
    goto LAB_080219c6;
  case '\x0f':
    if (DAT_08021da4[1] == '\0') {
      DAT_08021da4[1] = '\x02';
    }
LAB_080219c6:
    Board_DacOff();
    DelayMs_Chunked(100);
    Usb_Init();
    *pcVar3 = '\x01';
    return in_r3;
  }
  return in_r3;
}

// ===== 08021d32 Board_DetectModel

/* read model from slave; set charge current limit */

void Board_DetectModel(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = Board_IsSingle();
  pcVar2 = DAT_08021da4;
  if (iVar3 == 0) {
    Board_DacOff();
    Usb_Init();
    return;
  }
  *DAT_08021da4 = '\0';
  while (*pcVar2 != '\x01') {
    ModelDetect_Process();
    vTaskDelay(2);
  }
  uVar4 = 10000;
  cVar1 = pcVar2[1];
  if (cVar1 != '\x01') {
    if ((cVar1 == '\x03') || (cVar1 == '\x04')) {
      uVar4 = 18000;
      goto LAB_08021d86;
    }
    if (cVar1 != '\t') goto LAB_08021d86;
  }
  uVar4 = 0x9c4;
LAB_08021d86:
  if (10000 < *DAT_08021da8) {
    uVar4 = 18000;
  }
  vPortEnterCritical();
  *(undefined4 *)(DAT_080134c4 + 0x18) = uVar4;
  vPortExitCritical();
  return;
}

