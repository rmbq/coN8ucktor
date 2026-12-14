/*
 * generated/stdperiph/stm32f10x_gpio.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801a348 .. 0x0801a830
 */
#include "ghidra_types.h"

// ===== 0801a348 GPIO_Init

/* stm32f10x_gpio.c */

void GPIO_Init(uint *param_1,ushort *param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  char cVar8;
  
  uVar4 = 0;
  bVar7 = param_1 == DAT_0801a77c;
  puVar1 = DAT_0801a77c;
  if (!bVar7) {
    puVar1 = DAT_0801a780;
  }
  cVar8 = bVar7 || param_1 == puVar1;
  if (!bVar7 && param_1 != puVar1) {
    gpio_lit_2();
    if (cVar8 == '\0') {
      cVar8 = param_1 == DAT_0801a788;
    }
    if (cVar8 == '\0') {
      puVar1 = (uint *)gpio_lit_1();
      if (cVar8 == '\0') {
        cVar8 = param_1 == DAT_0801a790;
        puVar1 = DAT_0801a790;
      }
      if (cVar8 == '\0') {
        cVar8 = param_1 == DAT_0801a794;
        puVar1 = DAT_0801a794;
      }
      if (cVar8 == '\0') {
        gpio_assert(puVar1,0xb2);
      }
    }
  }
  cVar8 = *(char *)((int)param_2 + 3);
  if ((((cVar8 != '\0' && cVar8 != '\x04') && (cVar8 != '(' && cVar8 != 'H')) &&
      (cVar8 != '\x14' && cVar8 != '\x10')) && (cVar8 != '\x1c' && cVar8 != '\x18')) {
    gpio_assert(cVar8,0xb3);
  }
  if (*param_2 == 0) {
    gpio_assert(0,0xb4);
  }
  uVar5 = *(byte *)((int)param_2 + 3) & 0xf;
  if ((int)((uint)*(byte *)((int)param_2 + 3) << 0x1b) < 0) {
    cVar8 = (char)param_2[1];
    if ((cVar8 != '\x01' && cVar8 != '\x02') && cVar8 != '\x03') {
      gpio_assert(cVar8,0xbb);
    }
    uVar5 = uVar5 | (byte)param_2[1];
  }
  uVar2 = (uint)*param_2;
  if ((char)*param_2 != '\0') {
    uVar6 = *param_1;
    do {
      uVar3 = 1 << (uVar4 & 0xff);
      if ((uVar3 & uVar2) == uVar3) {
        uVar6 = uVar5 << (uVar4 << 2 & 0xff) | uVar6 & ~(0xf << (uVar4 << 2 & 0xff));
        if (*(char *)((int)param_2 + 3) == '(') {
          param_1[5] = uVar3;
        }
        else if (*(char *)((int)param_2 + 3) == 'H') {
          param_1[4] = uVar3;
        }
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 8);
    *param_1 = uVar6;
  }
  if (0xff < uVar2) {
    uVar6 = param_1[1];
    uVar4 = 0;
    do {
      uVar3 = 1 << (uVar4 + 8 & 0xff);
      if ((uVar3 & uVar2) == uVar3) {
        uVar6 = uVar5 << (uVar4 << 2 & 0xff) | uVar6 & ~(0xf << (uVar4 << 2 & 0xff));
        if (*(char *)((int)param_2 + 3) == '(') {
          param_1[5] = uVar3;
        }
        if (*(char *)((int)param_2 + 3) == 'H') {
          param_1[4] = uVar3;
        }
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 8);
    param_1[1] = uVar6;
  }
  return;
}

// ===== 0801a482 gpio_assert

void gpio_assert(void)

{
  assert_failed();
  return;
}

// ===== 0801a488 GPIO_StructInit

/* stm32f10x_gpio.c */

void GPIO_StructInit(undefined2 *param_1)

{
  *param_1 = 0xffff;
  *(undefined1 *)(param_1 + 1) = 2;
  *(undefined1 *)((int)param_1 + 3) = 4;
  return;
}

// ===== 0801a498 GPIO_ReadInputDataBit

/* stm32f10x_gpio.c */

undefined8 GPIO_ReadInputDataBit(void)

{
  int iVar1;
  uint uVar2;
  undefined4 in_r3;
  int unaff_r4;
  undefined4 unaff_r6;
  char in_ZR;
  undefined8 uVar3;
  
  uVar3 = gpio_lit_GPIOA();
  uVar2 = (uint)((ulonglong)uVar3 >> 0x20);
  iVar1 = (int)uVar3;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801a780;
    iVar1 = DAT_0801a780;
  }
  if (in_ZR == '\0') {
    iVar1 = gpio_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801a788;
      iVar1 = DAT_0801a788;
    }
    if (in_ZR == '\0') {
      iVar1 = gpio_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801a790;
        iVar1 = DAT_0801a790;
      }
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801a794;
        iVar1 = DAT_0801a794;
      }
      if (in_ZR == '\0') {
        iVar1 = gpio_assert2(iVar1,0x11e);
      }
    }
  }
  if (((((uVar2 != 1 && uVar2 != 2) && (uVar2 != 4 && uVar2 != 8)) &&
       (uVar2 != 0x10 && uVar2 != 0x20)) &&
      ((uVar2 != 0x40 && uVar2 != 0x80 && (uVar2 != 0x100 && uVar2 != 0x200)))) &&
     ((uVar2 != 0x400 && uVar2 != 0x800 &&
      ((uVar2 != 0x1000 && uVar2 != 0x2000 && (uVar2 != 0x4000 && uVar2 != 0x8000)))))) {
    gpio_assert2(iVar1,0x11f);
  }
  if ((*(uint *)(unaff_r4 + 8) & uVar2) != 0) {
    unaff_r6 = 1;
  }
  return CONCAT44(in_r3,unaff_r6);
}

// ===== 0801a538 gpio_lit_GPIOA

undefined4 gpio_lit_GPIOA(void)

{
  return DAT_0801a77c;
}

// ===== 0801a548 gpio_assert2

void gpio_assert2(void)

{
  assert_failed();
  return;
}

// ===== 0801a54e GPIO_SetBits

/* stm32f10x_gpio.c */

void GPIO_SetBits(void)

{
  int iVar1;
  int extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  gpio_lit_3();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801a780;
  }
  if (in_ZR == '\0') {
    gpio_lit_2();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801a788;
    }
    if (in_ZR == '\0') {
      iVar1 = gpio_lit_1();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801a790;
        iVar1 = DAT_0801a790;
      }
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801a794;
        iVar1 = DAT_0801a794;
      }
      if (in_ZR == '\0') {
        gpio_assert3(iVar1,0x169);
      }
    }
  }
  if (extraout_r1 == 0) {
    gpio_assert3(0,0x16a);
  }
  *(int *)(unaff_r4 + 0x10) = extraout_r1;
  return;
}

// ===== 0801a59a gpio_lit_1

undefined4 gpio_lit_1(void)

{
  return DAT_0801a78c;
}

// ===== 0801a5a2 gpio_lit_2

undefined4 gpio_lit_2(void)

{
  return DAT_0801a784;
}

// ===== 0801a5f6 gpio_lit_3

undefined4 gpio_lit_3(void)

{
  return DAT_0801a77c;
}

// ===== 0801a604 gpio_assert3

void gpio_assert3(void)

{
  assert_failed();
  return;
}

// ===== 0801a60a GPIO_PinRemapConfig

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_gpio.c */

void GPIO_PinRemapConfig(uint param_1,uint param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  
  bVar5 = param_1 == 1 || param_1 == 2;
  if ((param_1 != 1 && param_1 != 2) && (bVar5 = param_1 == 4, !bVar5)) {
    bVar5 = param_1 == 8;
  }
  if (!bVar5) {
    uVar4 = DAT_0801a798;
    if (param_1 != DAT_0801a798) {
      uVar4 = DAT_0801a79c;
    }
    if (param_1 != DAT_0801a798 && param_1 != uVar4) {
      uVar4 = DAT_0801a7a0;
      if (param_1 != DAT_0801a7a0) {
        uVar4 = DAT_0801a7a4;
      }
      if (param_1 != DAT_0801a7a0 && param_1 != uVar4) {
        uVar4 = DAT_0801a7a8;
        if (param_1 != DAT_0801a7a8) {
          uVar4 = DAT_0801a7ac;
        }
        if (param_1 != DAT_0801a7a8 && param_1 != uVar4) {
          uVar4 = DAT_0801a7b0;
          if (param_1 != DAT_0801a7b0) {
            uVar4 = DAT_0801a7b4;
          }
          if (((param_1 != DAT_0801a7b0 && param_1 != uVar4) &&
              (param_1 != DAT_0801a7b8 && param_1 != 0x1000)) &&
             (param_1 != 0x1d4000 && param_1 != 0x1d6000)) {
            uVar4 = DAT_0801a7b8;
            if (param_1 != 0x8000) {
              uVar4 = DAT_0801a7bc;
            }
            if (param_1 != 0x8000 && param_1 != uVar4) {
              uVar4 = DAT_0801a7c0;
              if (param_1 != DAT_0801a7c0) {
                uVar4 = DAT_0801a7c4;
              }
              if (param_1 != DAT_0801a7c0 && param_1 != uVar4) {
                uVar4 = DAT_0801a7c8;
                if (param_1 != DAT_0801a7c8) {
                  uVar4 = DAT_0801a7cc;
                }
                if (param_1 != DAT_0801a7c8 && param_1 != uVar4) {
                  if (param_1 != 0x200020) {
                    uVar4 = DAT_0801a7d0;
                  }
                  if (param_1 != 0x200020 && param_1 != uVar4) {
                    uVar4 = DAT_0801a7d4;
                    if (param_1 != DAT_0801a7d4) {
                      uVar4 = DAT_0801a7d8;
                    }
                    if (param_1 != DAT_0801a7d4 && param_1 != uVar4) {
                      uVar4 = DAT_0801a7dc;
                      if (param_1 != DAT_0801a7dc) {
                        uVar4 = DAT_0801a7e0;
                      }
                      if ((param_1 != DAT_0801a7dc && param_1 != uVar4) &&
                         (param_1 != DAT_0801a7e4 && param_1 != 0x204000)) {
                        uVar4 = DAT_0801a7e8;
                        if (param_1 != DAT_0801a7e8) {
                          uVar4 = DAT_0801a7ec;
                        }
                        if (param_1 != DAT_0801a7e8 && param_1 != uVar4) {
                          uVar4 = DAT_0801a7f0;
                          if (param_1 != DAT_0801a7f0) {
                            uVar4 = DAT_0801a7f4;
                          }
                          if (param_1 != DAT_0801a7f0 && param_1 != uVar4) {
                            uVar4 = DAT_0801a7f8;
                            if (param_1 != DAT_0801a7f8) {
                              uVar4 = DAT_0801a7fc;
                            }
                            if (param_1 != DAT_0801a7f8 && param_1 != uVar4) {
                              uVar4 = DAT_0801a800;
                              if (param_1 != DAT_0801a800) {
                                uVar4 = DAT_0801a804;
                              }
                              if (param_1 != DAT_0801a800 && param_1 != uVar4) {
                                uVar4 = DAT_0801a808;
                                if (param_1 != DAT_0801a808) {
                                  uVar4 = DAT_0801a80c;
                                }
                                if (param_1 != DAT_0801a808 && param_1 != uVar4) {
                                  uVar4 = DAT_0801a810;
                                  if (param_1 != DAT_0801a810) {
                                    uVar4 = DAT_0801a814;
                                  }
                                  if (param_1 != DAT_0801a810 && param_1 != uVar4) {
                                    uVar4 = DAT_0801a818;
                                    if (param_1 != DAT_0801a818) {
                                      uVar4 = DAT_0801a81c;
                                    }
                                    if (param_1 != DAT_0801a818 && param_1 != uVar4) {
                                      gpio_assert3(uVar4,0x22a);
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
            }
          }
        }
      }
    }
  }
  if (1 < param_2) {
    gpio_assert3(param_2,0x22b);
  }
  puVar2 = _DAT_0801a820;
  if ((int)param_1 < 0) {
    uVar4 = _DAT_0801a820[6];
  }
  else {
    uVar4 = *_DAT_0801a820;
  }
  uVar3 = (param_1 & 0xffff) << ((param_1 >> 0x15 & 0xf) << 4);
  if ((param_1 & 0x300000) == 0x300000) {
    uVar4 = uVar4 & 0xf0ffffff;
    *_DAT_0801a820 = *_DAT_0801a820 & 0xf0ffffff;
  }
  else {
    uVar1 = uVar3;
    if ((int)(param_1 << 0xb) < 0) {
      uVar1 = 3 << ((param_1 & 0xfffff) >> 0x10);
    }
    uVar4 = uVar4 & ~uVar1 | 0xf000000;
  }
  if (param_2 != 0) {
    uVar4 = uVar4 | uVar3;
  }
  if ((int)param_1 < 0) {
    puVar2[6] = uVar4;
  }
  else {
    *puVar2 = uVar4;
  }
  return;
}

