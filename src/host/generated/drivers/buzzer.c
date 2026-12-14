/*
 * generated/drivers/buzzer.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080121ac .. 0x08012460
 */
#include "ghidra_types.h"

// ===== 080121ac Buzzer_Off

/* TIM_SetCompare1(buzzer timer, 0) */

void Buzzer_Off(void)

{
  TIM_SetCompare1(DAT_080122d0,0);
  return;
}

// ===== 080121b6 Buzzer_TimInit

/* TIM1 PWM for buzzer */

void Buzzer_TimInit(uint param_1,uint param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint extraout_r1;
  int unaff_r4;
  uint uVar3;
  char cVar4;
  
  uVar2 = DAT_080122d0;
  uVar3 = param_1 >> 1;
  if (param_3 != 0) {
    uVar3 = uVar3 / param_2;
  }
  TIM_SetAutoreload(DAT_080122d0,param_1);
  TIM_SetCompare1(uVar2,uVar3 & 0xffff);
  cVar4 = '\0';
  tim_lit_4(uVar2,1,param_4);
  if (cVar4 == '\0') {
    cVar4 = unaff_r4 == 0x40000000;
  }
  if (cVar4 == '\0') {
    tim_lit_2();
    if (cVar4 == '\0') {
      cVar4 = unaff_r4 == DAT_0801bcf8;
    }
    if (cVar4 == '\0') {
      tim_lit_1();
      if (cVar4 == '\0') {
        cVar4 = unaff_r4 == DAT_0801bcfc;
      }
      if (cVar4 == '\0') {
        tim_lit_9();
        if (cVar4 == '\0') {
          cVar4 = unaff_r4 == DAT_0801bcf4;
        }
        if (cVar4 == '\0') {
          tim_lit_6();
          if (cVar4 == '\0') {
            cVar4 = unaff_r4 == DAT_0801bd00;
          }
          if (cVar4 == '\0') {
            tim_lit_8();
            if (cVar4 == '\0') {
              cVar4 = unaff_r4 == DAT_0801bd04;
            }
            if (cVar4 == '\0') {
              tim_lit_7();
              if (cVar4 == '\0') {
                cVar4 = unaff_r4 == DAT_0801bd08;
              }
              if (cVar4 == '\0') {
                iVar1 = tim_lit_5();
                if (cVar4 == '\0') {
                  cVar4 = unaff_r4 == DAT_0801bd0c;
                  iVar1 = DAT_0801bd0c;
                }
                if (cVar4 == '\0') {
                  cVar4 = unaff_r4 == DAT_0801bd10;
                  iVar1 = DAT_0801bd10;
                }
                if (cVar4 == '\0') {
                  tim_assert4(iVar1,0x390);
                }
              }
            }
          }
        }
      }
    }
  }
  uVar2 = 0xff00;
  if (((extraout_r1 & 0xff00) != 0) || (uVar2 = 0, extraout_r1 == 0)) {
    tim_assert4(uVar2,0x391);
  }
  *(short *)(unaff_r4 + 0x14) = (short)extraout_r1;
  return;
}

// ===== 08012236 Buzzer_Off_thunk

void Buzzer_Off_thunk(void)

{
  TIM_SetCompare1(DAT_080122d0,0);
  return;
}

// ===== 080122dc Buzzer_PlayMelody

/* select melody 0..13 */

void Buzzer_PlayMelody(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  undefined *puVar2;
  
  switch(param_1) {
  case 0:
    puVar2 = &DAT_08012350;
    break;
  case 1:
    puVar2 = &DAT_08012398;
    break;
  case 2:
  case 3:
    puVar2 = &DAT_0801238c;
    break;
  case 4:
    puVar2 = &DAT_080123a4;
    break;
  case 5:
    puVar2 = &DAT_080123dc;
    break;
  case 6:
    puVar2 = &DAT_080123b0;
    break;
  case 7:
    puVar2 = &DAT_080123f4;
    break;
  case 8:
    puVar2 = &DAT_08012400;
    break;
  case 9:
    puVar2 = &DAT_08012418;
    break;
  case 10:
    puVar2 = &DAT_08012440;
    break;
  case 0xb:
    puVar2 = &DAT_08012450;
    break;
  case 0xc:
    puVar2 = &DAT_08012344;
    break;
  case 0xd:
    puVar2 = &DAT_08012380;
    break;
  default:
    return;
  }
  vPortEnterCritical();
  puVar1 = DAT_080122d8;
  *DAT_080122d8 = 1;
  Buzzer_Off();
  *(undefined **)(puVar1 + 4) = puVar2;
  *(undefined **)(puVar1 + 8) = puVar2 + 8;
  vPortExitCritical(param_4);
  return;
}

