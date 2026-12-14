/*
 * generated/stdperiph/stm32f10x_dma.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801f7e4 .. 0x0801fc78
 */
#include "ghidra_types.h"

// ===== 0801f7e4 DMA_DeInit

/* stm32f10x_dma.c */

undefined4 DMA_DeInit(uint *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  uint uVar9;
  bool bVar10;
  char cVar11;
  
  puVar7 = DAT_0801fbd0;
  puVar6 = DAT_0801fbcc;
  puVar5 = DAT_0801fbc8;
  puVar4 = DAT_0801fbc4;
  puVar3 = DAT_0801fbc0;
  puVar2 = DAT_0801fbbc;
  puVar1 = DAT_0801fbb8;
  if (((param_1 != DAT_0801fbb8 && param_1 != DAT_0801fbbc) &&
      (param_1 != DAT_0801fbd0 && param_1 != DAT_0801fbcc)) &&
     (param_1 != DAT_0801fbc8 && param_1 != DAT_0801fbc4)) {
    bVar10 = param_1 == DAT_0801fbc0;
    puVar8 = param_1;
    if (!bVar10) {
      puVar8 = DAT_0801fbd4;
    }
    cVar11 = bVar10 || param_1 == puVar8;
    if (!bVar10 && param_1 != puVar8) {
      dma_lit_6();
      if (cVar11 == '\0') {
        cVar11 = param_1 == DAT_0801fbd8;
      }
      if (cVar11 == '\0') {
        puVar8 = (uint *)dma_lit_5();
        if (cVar11 == '\0') {
          cVar11 = param_1 == DAT_0801fbdc;
          puVar8 = DAT_0801fbdc;
        }
        if (cVar11 == '\0') {
          dma_assert2(puVar8,0x6f);
        }
      }
    }
  }
  *param_1 = *param_1 & 0xfffe;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  puVar8 = DAT_0801fbe0;
  if (param_1 == puVar1) {
LAB_0801f89c:
    uVar9 = *puVar8 | 0xf;
  }
  else {
    if (param_1 == puVar2) {
LAB_0801f8ac:
      uVar9 = *puVar8 | 0xf0;
      goto LAB_0801f8e2;
    }
    if (param_1 == puVar7) {
LAB_0801f8bc:
      uVar9 = *puVar8 | 0xf00;
      goto LAB_0801f8e2;
    }
    if (param_1 == puVar6) {
LAB_0801f8cc:
      uVar9 = *puVar8 | 0xf000;
      goto LAB_0801f8e2;
    }
    if (param_1 != puVar5) {
      if (param_1 == puVar4) {
        uVar9 = *DAT_0801fbe0 | 0xf00000;
        goto LAB_0801f8e2;
      }
      if (param_1 == puVar3) {
        uVar9 = *DAT_0801fbe0 | 0xf000000;
        goto LAB_0801f8e2;
      }
      puVar8 = DAT_0801fbe4;
      if (param_1 == DAT_0801fbd4) goto LAB_0801f89c;
      if (param_1 == DAT_0801fbe8) goto LAB_0801f8ac;
      if (param_1 == DAT_0801fbd8) goto LAB_0801f8bc;
      if (param_1 == DAT_0801fbec) goto LAB_0801f8cc;
      if (param_1 != DAT_0801fbdc) {
        return param_4;
      }
    }
    uVar9 = *puVar8 | 0xf0000;
  }
LAB_0801f8e2:
  *puVar8 = uVar9;
  return param_4;
}

// ===== 0801f8e8 DMA_Init

/* stm32f10x_dma.c */

void DMA_Init(void)

{
  uint *puVar1;
  uint uVar2;
  uint *extraout_r1;
  uint *unaff_r4;
  char in_ZR;
  
  dma_lit_1();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801fbbc;
  }
  if (in_ZR == '\0') {
    dma_lit_4();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801fbcc;
    }
    if (in_ZR == '\0') {
      dma_lit_3();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801fbc4;
      }
      if (in_ZR == '\0') {
        dma_lit_2();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801fbd4;
        }
        if (in_ZR == '\0') {
          dma_lit_6();
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801fbd8;
          }
          if (in_ZR == '\0') {
            puVar1 = (uint *)dma_lit_5();
            if (in_ZR == '\0') {
              in_ZR = unaff_r4 == DAT_0801fbdc;
              puVar1 = DAT_0801fbdc;
            }
            if (in_ZR == '\0') {
              dma_assert(puVar1,0xcf);
            }
          }
        }
      }
    }
  }
  uVar2 = extraout_r1[2];
  if (uVar2 != 0x10 && uVar2 != 0) {
    dma_assert(uVar2,0xd0);
  }
  uVar2 = extraout_r1[3];
  if ((uVar2 == 0) || (0xffff < uVar2)) {
    dma_assert(uVar2,0xd1);
  }
  uVar2 = extraout_r1[4];
  if (uVar2 != 0x40 && uVar2 != 0) {
    dma_assert(uVar2,0xd2);
  }
  uVar2 = extraout_r1[5];
  if (uVar2 != 0x80 && uVar2 != 0) {
    dma_assert(uVar2,0xd3);
  }
  uVar2 = extraout_r1[6];
  if ((uVar2 != 0 && uVar2 != 0x100) && uVar2 != 0x200) {
    dma_assert(uVar2,0xd4);
  }
  uVar2 = extraout_r1[7];
  if ((uVar2 != 0 && uVar2 != 0x400) && uVar2 != 0x800) {
    dma_assert(uVar2,0xd5);
  }
  uVar2 = extraout_r1[8];
  if (uVar2 != 0x20 && uVar2 != 0) {
    dma_assert(uVar2,0xd6);
  }
  uVar2 = extraout_r1[9];
  if ((uVar2 != 0x3000 && uVar2 != 0x2000) && (uVar2 != 0x1000 && uVar2 != 0)) {
    dma_assert(uVar2,0xd7);
  }
  uVar2 = extraout_r1[10];
  if (uVar2 != 0x4000 && uVar2 != 0) {
    dma_assert(uVar2,0xd8);
  }
  *unaff_r4 = *unaff_r4 & 0xffff800f | extraout_r1[2] | extraout_r1[8] | extraout_r1[4] |
              extraout_r1[5] | extraout_r1[6] | extraout_r1[7] | extraout_r1[9] | extraout_r1[10];
  unaff_r4[1] = extraout_r1[3];
  unaff_r4[2] = *extraout_r1;
  unaff_r4[3] = extraout_r1[1];
  return;
}

// ===== 0801fa28 DMA_Cmd

/* stm32f10x_dma.c */

void DMA_Cmd(void)

{
  uint *puVar1;
  uint uVar2;
  int extraout_r1;
  uint *unaff_r4;
  char in_ZR;
  
  dma_lit_1();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801fbbc;
  }
  if (in_ZR == '\0') {
    dma_lit_4();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801fbcc;
    }
    if (in_ZR == '\0') {
      dma_lit_3();
      if (in_ZR == '\0') {
        in_ZR = unaff_r4 == DAT_0801fbc4;
      }
      if (in_ZR == '\0') {
        dma_lit_2();
        if (in_ZR == '\0') {
          in_ZR = unaff_r4 == DAT_0801fbd4;
        }
        if (in_ZR == '\0') {
          dma_lit_6();
          if (in_ZR == '\0') {
            in_ZR = unaff_r4 == DAT_0801fbd8;
          }
          if (in_ZR == '\0') {
            puVar1 = (uint *)dma_lit_5();
            if (in_ZR == '\0') {
              in_ZR = unaff_r4 == DAT_0801fbdc;
              puVar1 = DAT_0801fbdc;
            }
            if (in_ZR == '\0') {
              dma_assert(puVar1,0x129);
            }
          }
        }
      }
    }
  }
  if (extraout_r1 == 0) {
    uVar2 = *unaff_r4 & 0xfffe;
  }
  else {
    if (extraout_r1 != 1) {
      dma_assert(extraout_r1,0x12a);
    }
    uVar2 = *unaff_r4 | 1;
  }
  *unaff_r4 = uVar2;
  return;
}

// ===== 0801faac dma_assert

void dma_assert(void)

{
  assert_failed();
  return;
}

// ===== 0801fab2 dma_lit_1

undefined4 dma_lit_1(void)

{
  return DAT_0801fbb8;
}

// ===== 0801fac0 DMA_ITConfig

/* stm32f10x_dma.c */

undefined4 DMA_ITConfig(uint *param_1,uint param_2,int param_3,undefined4 param_4)

{
  uint *puVar1;
  bool bVar2;
  char cVar3;
  
  bVar2 = param_1 == DAT_0801fbb8;
  puVar1 = DAT_0801fbb8;
  if (!bVar2) {
    puVar1 = DAT_0801fbbc;
  }
  cVar3 = bVar2 || param_1 == puVar1;
  if (!bVar2 && param_1 != puVar1) {
    dma_lit_4();
    if (cVar3 == '\0') {
      cVar3 = param_1 == DAT_0801fbcc;
    }
    if (cVar3 == '\0') {
      dma_lit_3();
      if (cVar3 == '\0') {
        cVar3 = param_1 == DAT_0801fbc4;
      }
      if (cVar3 == '\0') {
        dma_lit_2();
        if (cVar3 == '\0') {
          cVar3 = param_1 == DAT_0801fbd4;
        }
        if (cVar3 == '\0') {
          dma_lit_6();
          if (cVar3 == '\0') {
            cVar3 = param_1 == DAT_0801fbd8;
          }
          if (cVar3 == '\0') {
            dma_lit_5();
            if (cVar3 == '\0') {
              cVar3 = param_1 == DAT_0801fbdc;
            }
            if (cVar3 == '\0') {
              assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_0801fbf4,0x149);
            }
          }
        }
      }
    }
  }
  if (((param_2 & 0xfffffff1) != 0) || (param_2 == 0)) {
    assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_0801fbf4,0x14a);
  }
  if (param_3 == 0) {
    param_2 = *param_1 & ~param_2;
  }
  else {
    if (param_3 != 1) {
      assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_0801fbf4,0x14b);
    }
    param_2 = *param_1 | param_2;
  }
  *param_1 = param_2;
  return param_4;
}

// ===== 0801fb60 dma_lit_2

undefined4 dma_lit_2(void)

{
  return DAT_0801fbc0;
}

// ===== 0801fb68 dma_lit_3

undefined4 dma_lit_3(void)

{
  return DAT_0801fbc8;
}

// ===== 0801fb70 dma_lit_4

undefined4 dma_lit_4(void)

{
  return DAT_0801fbd0;
}

// ===== 0801fb78 dma_lit_5

undefined4 dma_lit_5(void)

{
  return DAT_0801fbec;
}

// ===== 0801fb80 dma_lit_6

undefined4 dma_lit_6(void)

{
  return DAT_0801fbe8;
}

// ===== 0801fb88 dma_assert2

void dma_assert2(void)

{
  assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_0801fbf4);
  return;
}

// ===== 0801fb90 DMA_ClearFlag

/* stm32f10x_dma.c line 687 */

void DMA_ClearFlag(uint param_1)

{
  uint uVar1;
  uint *puVar2;
  bool bVar3;
  
  bVar3 = (param_1 & 0xf0000000) != 0;
  uVar1 = param_1;
  if (bVar3) {
    uVar1 = DAT_0801fbf0;
  }
  if ((bVar3 && (param_1 & uVar1) != 0) || (param_1 == 0)) {
    dma_assert2(uVar1,0x2af);
  }
  if ((int)(param_1 << 3) < 0) {
    puVar2 = DAT_0801fbe4;
  }
  else {
    puVar2 = DAT_0801fbe0;
  }
  *puVar2 = param_1;
  return;
}

