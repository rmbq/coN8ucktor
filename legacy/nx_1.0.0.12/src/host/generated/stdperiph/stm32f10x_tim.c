/*
 * generated/stdperiph/stm32f10x_tim.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801b524 .. 0x0801c030
 */
#include "ghidra_types.h"

// ===== 0801b524 TIM_DeInit

/* stm32f10x_tim.c */

void TIM_DeInit(int param_1)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  if (param_1 == DAT_0801bb10) {
    RCC_APB2PeriphResetCmd(0x800,1);
    uVar1 = 0x800;
    goto LAB_0801b6d6;
  }
  if (param_1 == 0x40000000) {
    RCC_APB1PeriphResetCmd(1,1);
    uVar1 = 1;
  }
  else if (param_1 == DAT_0801bb14) {
    RCC_APB1PeriphResetCmd(2,1);
    uVar1 = 2;
  }
  else if (param_1 == DAT_0801bb18) {
    RCC_APB1PeriphResetCmd(4,1);
    uVar1 = 4;
  }
  else if (param_1 == DAT_0801bb1c) {
    RCC_APB1PeriphResetCmd(8,1);
    uVar1 = 8;
  }
  else if (param_1 == DAT_0801bb20) {
    RCC_APB1PeriphResetCmd(0x10,1);
    uVar1 = 0x10;
  }
  else {
    if (param_1 != DAT_0801bb24) {
      if (param_1 == DAT_0801bb28) {
        RCC_APB2PeriphResetCmd(0x2000,1);
        uVar1 = 0x2000;
      }
      else if (param_1 == DAT_0801bb2c) {
        RCC_APB2PeriphResetCmd(0x80000,1);
        uVar1 = 0x80000;
      }
      else if (param_1 == DAT_0801bb30) {
        RCC_APB2PeriphResetCmd(0x100000,1);
        uVar1 = 0x100000;
      }
      else {
        if (param_1 != DAT_0801bb34) {
          if (param_1 == DAT_0801bb38) {
            RCC_APB1PeriphResetCmd(0x40,1);
            uVar1 = 0x40;
          }
          else if (param_1 == DAT_0801bb3c) {
            RCC_APB1PeriphResetCmd(0x80,1);
            uVar1 = 0x80;
          }
          else {
            if (param_1 != DAT_0801bb40) {
              if (param_1 == DAT_0801bb44) {
                RCC_APB2PeriphResetCmd(0x10000,1);
                uVar1 = 0x10000;
              }
              else if (param_1 == DAT_0801bb48) {
                RCC_APB2PeriphResetCmd(0x20000,1);
                uVar1 = 0x20000;
              }
              else {
                if (param_1 != DAT_0801bb4c) {
                  assert_failed(DAT_0801bbf8,0x7d,unaff_r7);
                  return;
                }
                RCC_APB2PeriphResetCmd(0x40000,1);
                uVar1 = 0x40000;
              }
              goto LAB_0801b6d6;
            }
            RCC_APB1PeriphResetCmd(0x100,1);
            uVar1 = 0x100;
          }
          goto LAB_0801b69a;
        }
        RCC_APB2PeriphResetCmd(0x200000,1);
        uVar1 = 0x200000;
      }
LAB_0801b6d6:
      RCC_APB2PeriphResetCmd(uVar1,0,unaff_r7);
      return;
    }
    RCC_APB1PeriphResetCmd(0x20,1);
    uVar1 = 0x20;
  }
LAB_0801b69a:
  RCC_APB1PeriphResetCmd(uVar1,0,unaff_r7);
  return;
}

// ===== 0801b6de TIM_TimeBaseInit

/* stm32f10x_tim.c */

undefined4 TIM_TimeBaseInit(ushort *param_1,ushort *param_2,undefined4 param_3,undefined4 param_4)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  ushort *puVar5;
  ushort uVar6;
  ushort *puVar7;
  bool bVar8;
  char cVar9;
  
  puVar5 = DAT_0801bb28;
  puVar4 = DAT_0801bb1c;
  puVar3 = DAT_0801bb18;
  puVar1 = DAT_0801bb14;
  puVar2 = DAT_0801bb10;
  if ((param_1 != DAT_0801bb10 && param_1 != (ushort *)&UNK_40000000) &&
     (param_1 != DAT_0801bb14 && param_1 != DAT_0801bb18)) {
    bVar8 = param_1 == DAT_0801bb1c;
    puVar7 = param_1;
    if (!bVar8) {
      puVar7 = DAT_0801bb20;
    }
    cVar9 = bVar8 || param_1 == puVar7;
    if (!bVar8 && param_1 != puVar7) {
      tim_lit_9();
      if (cVar9 == '\0') {
        cVar9 = param_1 == puVar5;
      }
      if (cVar9 == '\0') {
        tim_lit_6();
        if (cVar9 == '\0') {
          cVar9 = param_1 == DAT_0801bb30;
        }
        if (cVar9 == '\0') {
          tim_lit_8();
          if (cVar9 == '\0') {
            cVar9 = param_1 == DAT_0801bb38;
          }
          if (cVar9 == '\0') {
            tim_lit_7();
            if (cVar9 == '\0') {
              cVar9 = param_1 == DAT_0801bb40;
            }
            if (cVar9 == '\0') {
              puVar7 = (ushort *)tim_lit_5();
              if (cVar9 == '\0') {
                cVar9 = param_1 == DAT_0801bb48;
                puVar7 = DAT_0801bb48;
              }
              if (cVar9 == '\0') {
                cVar9 = param_1 == DAT_0801bb4c;
                puVar7 = DAT_0801bb4c;
              }
              if (cVar9 == '\0') {
                tim_assert4(puVar7,0xe7);
              }
            }
          }
        }
      }
    }
  }
  uVar6 = param_2[1];
  if ((uVar6 != 0 && uVar6 != 0x10) && ((uVar6 != 0x20 && uVar6 != 0x40) && uVar6 != 0x60)) {
    tim_assert4(uVar6,0xe8);
  }
  uVar6 = param_2[3];
  if ((uVar6 != 0 && uVar6 != 0x100) && uVar6 != 0x200) {
    tim_assert4(uVar6,0xe9);
  }
  uVar6 = *param_1;
  if (((param_1 == puVar2 || param_1 == puVar5) ||
      (param_1 == (ushort *)&UNK_40000000 || param_1 == puVar1)) ||
     (param_1 == puVar3 || param_1 == puVar4)) {
    uVar6 = tim_frag_mask();
    uVar6 = uVar6 | param_2[1];
  }
  puVar1 = DAT_0801bb20;
  if (param_1 != DAT_0801bb20) {
    puVar1 = DAT_0801bb24;
  }
  if (param_1 != DAT_0801bb20 && param_1 != puVar1) {
    uVar6 = uVar6 & 0xfcff | param_2[3];
  }
  *param_1 = uVar6;
  param_1[0x16] = param_2[2];
  cVar9 = param_1 == puVar2 || param_1 == puVar5;
  param_1[0x14] = *param_2;
  if (param_1 != puVar2 && param_1 != puVar5) {
    tim_lit_5();
    if (cVar9 == '\0') {
      cVar9 = param_1 == DAT_0801bb48;
    }
    if (cVar9 == '\0') {
      cVar9 = param_1 == DAT_0801bb4c;
    }
    if (cVar9 == '\0') goto LAB_0801b802;
  }
  param_1[0x18] = (ushort)(byte)param_2[4];
LAB_0801b802:
  param_1[10] = 1;
  return param_4;
}

// ===== 0801b80a TIM_OC1Init

/* stm32f10x_tim.c (writes CCR1) */

ushort TIM_OC1Init(uint param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  ushort extraout_r2;
  ushort unaff_r6;
  ushort uVar9;
  char cVar10;
  bool bVar11;
  
  uVar6 = DAT_0801bb44;
  uVar5 = DAT_0801bb28;
  uVar4 = DAT_0801bb10;
  cVar10 = param_1 == DAT_0801bb10 || param_1 == 0x40000000;
  if (param_1 != DAT_0801bb10 && param_1 != 0x40000000) {
    tim_lit_2();
    if (cVar10 == '\0') {
      cVar10 = param_1 == DAT_0801bb18;
    }
    if (cVar10 == '\0') {
      tim_lit_1();
      if (cVar10 == '\0') {
        cVar10 = param_1 == uVar5;
      }
      if (cVar10 == '\0') {
        tim_lit_6();
        if (cVar10 == '\0') {
          cVar10 = param_1 == DAT_0801bb30;
        }
        if (cVar10 == '\0') {
          tim_lit_8();
          if (cVar10 == '\0') {
            cVar10 = param_1 == DAT_0801bb38;
          }
          if (cVar10 == '\0') {
            uVar7 = tim_lit_7();
            if (cVar10 == '\0') {
              cVar10 = param_1 == DAT_0801bb40;
              uVar7 = DAT_0801bb40;
            }
            if (cVar10 == '\0') {
              bVar11 = param_1 != uVar6;
              if (bVar11) {
                uVar7 = DAT_0801bb48;
              }
              uVar3 = uVar7;
              if (bVar11 && param_1 != uVar7) {
                uVar3 = DAT_0801bb4c;
              }
              if ((bVar11 && param_1 != uVar7) && param_1 != uVar3) {
                tim_assert(uVar3,0x11c);
              }
            }
          }
        }
      }
    }
  }
  uVar1 = *param_2;
  if (((uVar1 != 0 && uVar1 != 0x10) && (uVar1 != 0x20 && uVar1 != 0x30)) &&
     (uVar1 != 0x60 && uVar1 != 0x70)) {
    tim_assert(uVar1,0x11d);
  }
  if (1 < param_2[1]) {
    tim_assert(param_2[1],0x11e);
  }
  uVar1 = param_2[4];
  if (uVar1 != 0 && uVar1 != 2) {
    tim_assert(uVar1,0x11f);
  }
  uVar7 = tim_frag_2(*(undefined2 *)(param_1 + 0x20),0xfffe);
  uVar1 = *(ushort *)(param_1 + 0x18) & extraout_r2 | *param_2;
  uVar7 = uVar7 & 0xfffd | (uint)param_2[4];
  uVar9 = param_2[1] | (ushort)uVar7;
  if (param_1 != uVar4 && param_1 != uVar5) {
    bVar11 = param_1 != uVar6;
    if (bVar11) {
      uVar7 = DAT_0801bb48;
    }
    uVar4 = uVar7;
    if (bVar11 && param_1 != uVar7) {
      uVar4 = DAT_0801bb4c;
    }
    if ((bVar11 && param_1 != uVar7) && param_1 != uVar4) goto LAB_0801b97e;
  }
  uVar2 = param_2[2];
  if (uVar2 != 0 && uVar2 != 4) {
    tim_assert(uVar2,0x13c);
  }
  uVar2 = param_2[5];
  if (uVar2 != 0 && uVar2 != 8) {
    tim_assert(uVar2,0x13d);
  }
  uVar2 = param_2[7];
  cVar10 = uVar2 == 0x200 || uVar2 == 0;
  if (uVar2 != 0x200 && uVar2 != 0) {
    tim_assert(uVar2,0x13e);
  }
  iVar8 = tim_frag_1();
  if (cVar10 == '\0') {
    cVar10 = iVar8 == 0;
  }
  if (cVar10 == '\0') {
    tim_assert(iVar8,0x13f);
  }
  uVar9 = param_2[2] | (uVar9 & 0xfff7 | param_2[5]) & 0xfffb;
  unaff_r6 = param_2[7] | unaff_r6 & 0xfcff | param_2[6];
LAB_0801b97e:
  *(ushort *)(param_1 + 4) = unaff_r6;
  *(ushort *)(param_1 + 0x18) = uVar1;
  *(ushort *)(param_1 + 0x34) = param_2[3];
  *(ushort *)(param_1 + 0x20) = uVar9;
  return uVar1;
}

// ===== 0801b98c tim_assert

void tim_assert(void)

{
  assert_failed();
  return;
}

// ===== 0801b992 TIM_OC2Init

/* stm32f10x_tim.c (writes CCR2) */

undefined4 TIM_OC2Init(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  short *extraout_r1;
  uint uVar6;
  int extraout_r1_00;
  uint extraout_r2;
  undefined4 in_r3;
  int unaff_r4;
  ushort unaff_r6;
  int unaff_r11;
  char in_ZR;
  char cVar7;
  
  tim_frag_nop();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == 0x40000000;
  }
  if (in_ZR == '\0') {
    tim_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bb18;
    }
    if (in_ZR == '\0') {
      tim_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == unaff_r11;
      }
      if (in_ZR == '\0') {
        iVar4 = tim_lit_6();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bb38;
          iVar4 = DAT_0801bb38;
        }
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bb44;
          iVar4 = DAT_0801bb44;
        }
        if (in_ZR == '\0') {
          tim_assert2(iVar4,0x16f);
        }
      }
    }
  }
  sVar1 = *extraout_r1;
  if (((sVar1 != 0 && sVar1 != 0x10) && (sVar1 != 0x20 && sVar1 != 0x30)) &&
     (sVar1 != 0x60 && sVar1 != 0x70)) {
    tim_assert2(sVar1,0x170);
  }
  if (1 < (ushort)extraout_r1[1]) {
    tim_assert2(extraout_r1[1],0x171);
  }
  sVar1 = extraout_r1[4];
  if (sVar1 != 0 && sVar1 != 2) {
    tim_assert2(sVar1,0x172);
  }
  uVar5 = tim_frag_4(*(undefined2 *)(unaff_r4 + 0x20),0xffef);
  uVar6 = *(ushort *)(unaff_r4 + 0x18) & extraout_r2;
  cVar7 = uVar6 == 0;
  sVar1 = *extraout_r1;
  uVar3 = tim_frag_3(uVar5,0xffdf);
  if (cVar7 == '\0') {
    cVar7 = unaff_r4 == unaff_r11;
  }
  uVar3 = uVar3 | (ushort)(extraout_r1_00 << 4);
  if (cVar7 != '\0') {
    sVar2 = extraout_r1[2];
    if (sVar2 != 0 && sVar2 != 4) {
      tim_assert2(sVar2,399);
    }
    sVar2 = extraout_r1[5];
    if (sVar2 != 0 && sVar2 != 8) {
      tim_assert2(sVar2,400);
    }
    sVar2 = extraout_r1[7];
    cVar7 = sVar2 == 0x200 || sVar2 == 0;
    if (sVar2 != 0x200 && sVar2 != 0) {
      tim_assert2(sVar2,0x191);
    }
    iVar4 = tim_frag_1();
    if (cVar7 == '\0') {
      cVar7 = iVar4 == 0;
    }
    if (cVar7 == '\0') {
      tim_assert2(iVar4,0x192);
    }
    uVar3 = (uVar3 & 0xff7f | extraout_r1[5] << 4) & 0xffbf | extraout_r1[2] << 4;
    unaff_r6 = unaff_r6 & 0xf3ff | (extraout_r1[6] | extraout_r1[7]) << 2;
  }
  *(ushort *)(unaff_r4 + 4) = unaff_r6;
  *(ushort *)(unaff_r4 + 0x18) = (ushort)uVar6 | sVar1 << 8;
  *(short *)(unaff_r4 + 0x38) = extraout_r1[3];
  *(ushort *)(unaff_r4 + 0x20) = uVar3;
  return in_r3;
}

// ===== 0801bac6 tim_frag_1

undefined2 tim_frag_1(void)

{
  int unaff_r5;
  
  return *(undefined2 *)(unaff_r5 + 0xc);
}

// ===== 0801bace tim_frag_2

undefined2 tim_frag_2(ushort param_1,ushort param_2)

{
  int unaff_r4;
  
  *(ushort *)(unaff_r4 + 0x20) = param_1 & param_2;
  return *(undefined2 *)(unaff_r4 + 0x20);
}

// ===== 0801badc tim_frag_3

ulonglong tim_frag_3(uint param_1,uint param_2)

{
  int unaff_r5;
  
  return (ulonglong)
         CONCAT24(*(ushort *)(unaff_r5 + 8) | *(ushort *)(unaff_r5 + 2),param_1 & param_2);
}

// ===== 0801bae8 tim_assert2

void tim_assert2(void)

{
  assert_failed();
  return;
}

// ===== 0801baee tim_frag_nop

void tim_frag_nop(void)

{
  return;
}

// ===== 0801bb00 tim_frag_4

undefined2 tim_frag_4(ushort param_1,ushort param_2)

{
  int unaff_r4;
  
  *(ushort *)(unaff_r4 + 0x20) = param_1 & param_2;
  return *(undefined2 *)(unaff_r4 + 0x20);
}

// ===== 0801bb50 TIM_Cmd

/* stm32f10x_tim.c line 809 */

void TIM_Cmd(void)

{
  ushort uVar1;
  ushort *puVar2;
  int extraout_r1;
  ushort *unaff_r4;
  char in_ZR;
  
  tim_lit_4();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == (ushort *)&UNK_40000000;
  }
  if (in_ZR == '\0') {
    tim_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bcf8;
    }
    if (in_ZR == '\0') {
      tim_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801bcfc;
      }
      if (in_ZR == '\0') {
        tim_lit_9();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bcf4;
        }
        if (in_ZR == '\0') {
          tim_lit_6();
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801bd00;
          }
          if (in_ZR == '\0') {
            tim_lit_8();
            if (in_ZR == '\0') {
              in_ZR = unaff_r4 == DAT_0801bd04;
            }
            if (in_ZR == '\0') {
              tim_lit_7();
              if (in_ZR == '\0') {
                in_ZR = unaff_r4 == DAT_0801bd08;
              }
              if (in_ZR == '\0') {
                puVar2 = (ushort *)tim_lit_5();
                if (in_ZR == '\0') {
                  in_ZR = unaff_r4 == DAT_0801bd0c;
                  puVar2 = DAT_0801bd0c;
                }
                if (in_ZR == '\0') {
                  in_ZR = unaff_r4 == DAT_0801bd10;
                  puVar2 = DAT_0801bd10;
                }
                if (in_ZR == '\0') {
                  tim_assert4(puVar2,0x329);
                }
              }
            }
          }
        }
      }
    }
  }
  if (extraout_r1 == 0) {
    uVar1 = *unaff_r4 & 0xfffe;
  }
  else {
    if (extraout_r1 != 1) {
      tim_assert4(extraout_r1,0x32a);
    }
    uVar1 = *unaff_r4 | 1;
  }
  *unaff_r4 = uVar1;
  return;
}

// ===== 0801bbfc TIM_CtrlPWMOutputs

/* stm32f10x_tim.c line 834 (BDTR) */

void TIM_CtrlPWMOutputs(void)

{
  ushort uVar1;
  int iVar2;
  int extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  tim_lit_3();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801bcf4;
  }
  if (in_ZR == '\0') {
    iVar2 = tim_lit_5();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bd0c;
      iVar2 = DAT_0801bd0c;
    }
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bd10;
      iVar2 = DAT_0801bd10;
    }
    if (in_ZR == '\0') {
      tim_assert3(iVar2,0x342);
    }
  }
  if (extraout_r1 == 0) {
    uVar1 = *(ushort *)(unaff_r4 + 0x44) & 0x7fff;
  }
  else {
    if (extraout_r1 != 1) {
      tim_assert3(extraout_r1,0x343);
    }
    uVar1 = *(ushort *)(unaff_r4 + 0x44) | 0x8000;
  }
  *(ushort *)(unaff_r4 + 0x44) = uVar1;
  return;
}

// ===== 0801bcea tim_frag_mask

uint tim_frag_mask(uint param_1)

{
  return param_1 & 0xff8f;
}

// ===== 0801bd14 tim_lit_1

undefined4 tim_lit_1(void)

{
  return DAT_0801bf68;
}

// ===== 0801bd1c tim_lit_2

undefined4 tim_lit_2(void)

{
  return DAT_0801bf6c;
}

// ===== 0801bd24 tim_assert3

void tim_assert3(void)

{
  assert_failed();
  return;
}

// ===== 0801bd2a tim_lit_3

undefined4 tim_lit_3(void)

{
  return DAT_0801bd34;
}

// ===== 0801bd38 tim_assert4

void tim_assert4(void)

{
  assert_failed();
  return;
}

// ===== 0801bd3e tim_lit_4

undefined4 tim_lit_4(void)

{
  return DAT_0801bf58;
}

// ===== 0801bd4a tim_lit_5

undefined4 tim_lit_5(void)

{
  return DAT_0801bd74;
}

// ===== 0801bd58 tim_lit_6

undefined4 tim_lit_6(void)

{
  return DAT_0801bf74;
}

// ===== 0801bd60 tim_lit_7

undefined4 tim_lit_7(void)

{
  return DAT_0801bf98;
}

// ===== 0801bd68 tim_lit_8

undefined4 tim_lit_8(void)

{
  return DAT_0801bf9c;
}

// ===== 0801bd78 tim_lit_9

undefined4 tim_lit_9(void)

{
  return DAT_0801bfa0;
}

// ===== 0801bd80 TIM_SelectOutputTrigger

/* stm32f10x_tim.c line 2205 (CR2 MMS) */

void TIM_SelectOutputTrigger(void)

{
  undefined2 uVar1;
  int iVar2;
  int extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  tim_lit_4();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == 0x40000000;
  }
  if (in_ZR == '\0') {
    tim_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bf78;
    }
    if (in_ZR == '\0') {
      tim_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801bf7c;
      }
      if (in_ZR == '\0') {
        tim_lit_9();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bf70;
        }
        if (in_ZR == '\0') {
          iVar2 = tim_lit_6();
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801bf84;
            iVar2 = DAT_0801bf84;
          }
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801bf90;
            iVar2 = DAT_0801bf90;
          }
          if (in_ZR == '\0') {
            tim_assert4(iVar2,0x89d);
          }
        }
      }
    }
  }
  if ((((extraout_r1 != 0 && extraout_r1 != 0x10) && (extraout_r1 != 0x20 && extraout_r1 != 0x30))
      && (extraout_r1 != 0x40 && extraout_r1 != 0x50)) &&
     (extraout_r1 != 0x60 && extraout_r1 != 0x70)) {
    tim_assert4(extraout_r1,0x89e);
  }
  uVar1 = tim_frag_mask(*(undefined2 *)(unaff_r4 + 4));
  *(undefined2 *)(unaff_r4 + 4) = uVar1;
  *(ushort *)(unaff_r4 + 4) = *(ushort *)(unaff_r4 + 4) | (ushort)extraout_r1;
  return;
}

// ===== 0801be0e TIM_SetAutoreload

/* stm32f10x_tim.c (ARR) */

undefined4 TIM_SetAutoreload(void)

{
  int iVar1;
  undefined2 extraout_r1;
  undefined4 in_r3;
  int unaff_r4;
  char in_ZR;
  
  tim_lit_10();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == 0x40000000;
  }
  if (in_ZR == '\0') {
    tim_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bf78;
    }
    if (in_ZR == '\0') {
      tim_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801bf7c;
      }
      if (in_ZR == '\0') {
        tim_lit_9();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bf70;
        }
        if (in_ZR == '\0') {
          tim_lit_6();
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801bf88;
          }
          if (in_ZR == '\0') {
            tim_lit_8();
            if (in_ZR == '\0') {
              in_ZR = unaff_r4 == DAT_0801bf84;
            }
            if (in_ZR == '\0') {
              tim_lit_7();
              if (in_ZR == '\0') {
                in_ZR = unaff_r4 == DAT_0801bf8c;
              }
              if (in_ZR == '\0') {
                iVar1 = tim_lit_5();
                if (in_ZR == '\0') {
                  in_ZR = unaff_r4 == DAT_0801bf80;
                  iVar1 = DAT_0801bf80;
                }
                if (in_ZR == '\0') {
                  in_ZR = unaff_r4 == DAT_0801bf94;
                  iVar1 = DAT_0801bf94;
                }
                if (in_ZR == '\0') {
                  tim_assert5(iVar1,0x8e9);
                }
              }
            }
          }
        }
      }
    }
  }
  *(undefined2 *)(unaff_r4 + 0x2c) = extraout_r1;
  return in_r3;
}

// ===== 0801be90 TIM_SetCompare1

/* stm32f10x_tim.c (CCR1) */

undefined4 TIM_SetCompare1(void)

{
  int iVar1;
  undefined2 extraout_r1;
  undefined4 in_r3;
  int unaff_r4;
  char in_ZR;
  
  tim_lit_10();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == 0x40000000;
  }
  if (in_ZR == '\0') {
    tim_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bf78;
    }
    if (in_ZR == '\0') {
      tim_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801bf70;
      }
      if (in_ZR == '\0') {
        tim_lit_6();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bf88;
        }
        if (in_ZR == '\0') {
          tim_lit_8();
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801bf84;
          }
          if (in_ZR == '\0') {
            tim_lit_7();
            if (in_ZR == '\0') {
              in_ZR = unaff_r4 == DAT_0801bf8c;
            }
            if (in_ZR == '\0') {
              iVar1 = tim_lit_5();
              if (in_ZR == '\0') {
                in_ZR = unaff_r4 == DAT_0801bf80;
                iVar1 = DAT_0801bf80;
              }
              if (in_ZR == '\0') {
                in_ZR = unaff_r4 == DAT_0801bf94;
                iVar1 = DAT_0801bf94;
              }
              if (in_ZR == '\0') {
                tim_assert5(iVar1,0x8f7);
              }
            }
          }
        }
      }
    }
  }
  *(undefined2 *)(unaff_r4 + 0x34) = extraout_r1;
  return in_r3;
}

// ===== 0801bf04 TIM_SetCompare2

/* stm32f10x_tim.c (CCR2) */

undefined4 TIM_SetCompare2(void)

{
  int iVar1;
  undefined2 extraout_r1;
  undefined4 in_r3;
  int unaff_r4;
  char in_ZR;
  
  tim_lit_10();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == 0x40000000;
  }
  if (in_ZR == '\0') {
    tim_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801bf78;
    }
    if (in_ZR == '\0') {
      tim_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801bf70;
      }
      if (in_ZR == '\0') {
        iVar1 = tim_lit_6();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bf84;
          iVar1 = DAT_0801bf84;
        }
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801bf90;
          iVar1 = DAT_0801bf90;
        }
        if (in_ZR == '\0') {
          tim_assert5(iVar1,0x905);
        }
      }
    }
  }
  *(undefined2 *)(unaff_r4 + 0x38) = extraout_r1;
  return in_r3;
}

// ===== 0801bf4e tim_assert5

void tim_assert5(void)

{
  assert_failed(DAT_0801bfa4);
  return;
}

// ===== 0801bf5c tim_lit_10

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 tim_lit_10(void)

{
  return _DAT_0801bfa8;
}

