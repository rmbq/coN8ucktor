/*
 * startup/handlers.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 000052d2 NMI_Handler

void NMI_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0000550a HardFault_Handler

void HardFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0000550c frag_0000550c

/* compiler fragment; callers:  */

undefined4 frag_0000550c(undefined4 param_1)

{
  ChemDetect_Init();
  return param_1;
}

// ===== 000055b6 SVC_Handler

void SVC_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0000681a DMA_Channel0_IRQHandler

/* fuzzy 0.78 from 0x080058f8 */

undefined4
DMA_Channel0_IRQHandler(ushort *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  
  pbVar2 = DAT_00006a70;
  if ((*DAT_00006a70 == 6) && (*(short *)(DAT_00006a70 + 2) != 0)) {
    uVar3 = __aeabi_uidivmod(*(int *)(DAT_00006a70 + 0x1c) * (uint)param_1[2] * 0x2b >> 0xc,10);
    *(uint *)(pbVar2 + 0x20) = uVar3;
    if (uVar3 < *(ushort *)(pbVar2 + 2)) {
      sVar1 = *(short *)(pbVar2 + 4);
      *(short *)(pbVar2 + 4) = sVar1 + 1;
      if (sVar1 == -1) goto LAB_0000685c;
      Out_PD1_Set(0);
      pbVar2[2] = 0;
      pbVar2[3] = 0;
    }
    pbVar2[4] = 0;
    pbVar2[5] = 0;
  }
LAB_0000685c:
  iVar4 = DAT_00006b60 + (uint)*pbVar2 * 4;
  *(uint *)(iVar4 + 0x20) = *(int *)(iVar4 + 0x20) + (uint)*param_1;
  piVar5 = (int *)(DAT_00006b60 + (uint)*pbVar2 * 4);
  *piVar5 = *piVar5 + (uint)param_1[1];
  iVar4 = DAT_00006b60 + (uint)*pbVar2 * 4;
  *(uint *)(iVar4 + 0x40) = *(int *)(iVar4 + 0x40) + (uint)param_1[2];
  *pbVar2 = *pbVar2 + 1;
  if (7 < *pbVar2) {
    *pbVar2 = 0;
    *(int *)(pbVar2 + 0x18) = *(int *)(pbVar2 + 0x18) + 1;
    if (4 < *(uint *)(pbVar2 + 0x18)) {
      uVar3 = 0;
      do {
        puVar7 = (undefined4 *)(DAT_00006b60 + uVar3 * 4);
        uVar6 = __aeabi_uidivmod(puVar7[8],*(undefined4 *)(pbVar2 + 0x18));
        puVar7[8] = uVar6;
        uVar6 = __aeabi_uidivmod(*puVar7,*(undefined4 *)(pbVar2 + 0x18));
        *puVar7 = uVar6;
        uVar6 = __aeabi_uidivmod(puVar7[0x10],*(undefined4 *)(pbVar2 + 0x18));
        puVar7[0x10] = uVar6;
        uVar3 = uVar3 + 1;
      } while (uVar3 < 8);
      pbVar2[0x18] = 0;
      pbVar2[0x19] = 0;
      pbVar2[0x1a] = 0;
      pbVar2[0x1b] = 0;
      pbVar2[1] = 1;
    }
  }
  AnalogMux_Select(*pbVar2);
  if (pbVar2[1] == 0) {
    Adc_frag_0000919c();
  }
  return param_4;
}

// ===== 0000793a PendSV_Handler

void PendSV_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 00009404 PORTA_IRQHandler

/* vector 16 */

undefined4 PORTA_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 0000940e PORTB_IRQHandler

/* vector 17 */

undefined4 PORTB_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00009418 PORTC_IRQHandler

/* vector 18 */

undefined4 PORTC_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00009422 PORTD_IRQHandler

/* vector 19 */

undefined4 PORTD_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 0000942c DMAC_IRQHandler

/* vector 20 */

undefined4 DMAC_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Dma_IrqHandler(0);
  return unaff_r7;
}

// ===== 00009436 UART0_IRQHandler

/* vector 22 */

undefined4 UART0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Uart_IrqHandler(0);
  return unaff_r7;
}

// ===== 00009440 UART1_IRQHandler

/* vector 23 */

undefined4 UART1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Uart_IrqHandler(1);
  return unaff_r7;
}

// ===== 0000944a SPI0_IRQHandler

/* vector 26 */

undefined4 SPI0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00009454 SPI1_IRQHandler

/* vector 27 */

undefined4 SPI1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 0000945e I2C0_IRQHandler

/* vector 28 */

undefined4 I2C0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  I2c_IrqHandler(0);
  return unaff_r7;
}

// ===== 00009468 I2C1_IRQHandler

/* vector 29 */

undefined4 I2C1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  I2c_IrqHandler(1);
  return unaff_r7;
}

// ===== 00009472 TIM0_IRQHandler

/* vector 30 */

undefined4 TIM0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(0);
  return unaff_r7;
}

// ===== 0000947c TIM1_IRQHandler

/* vector 31 */

undefined4 TIM1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(1);
  return unaff_r7;
}

// ===== 00009486 TIM2_IRQHandler

/* vector 32 */

undefined4 TIM2_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(2);
  return unaff_r7;
}

// ===== 00009490 TIM3_IRQHandler

/* vector 21 */

undefined4 TIM3_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(3);
  return unaff_r7;
}

// ===== 0000949a TIM4_IRQHandler

/* vector 34 */

undefined4 TIM4_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adt_IrqChannel(4);
  return unaff_r7;
}

// ===== 000094a4 TIM5_IRQHandler

/* vector 35 */

undefined4 TIM5_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adt_IrqChannel(5);
  return unaff_r7;
}

// ===== 000094ae TIM6_IRQHandler

/* vector 36 */

undefined4 TIM6_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adt_IrqChannel(6);
  return unaff_r7;
}

// ===== 000094b8 PCA_IRQHandler

/* vector 37 */

undefined4 PCA_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 000094c2 WDT_IRQHandler

/* vector 38 */

undefined4 WDT_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 000094cc ADC_IRQHandler

/* vector 40 */

undefined4 ADC_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adc_IrqHandler(0);
  return unaff_r7;
}

// ===== 000094d6 VC0_IRQHandler

/* vector 42 */

undefined4 VC0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Vc_IrqHandler(0);
  return unaff_r7;
}

// ===== 000094e0 VC1_IRQHandler

/* vector 43 */

undefined4 VC1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Vc_IrqHandler(1);
  return unaff_r7;
}

// ===== 000094ea LVD_IRQHandler

/* vector 44 */

undefined4 LVD_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Lvd_IrqHandler(0);
  return unaff_r7;
}

// ===== 000094f4 FLASH_RAM_IRQHandler

/* vector 46 */

undefined4 FLASH_RAM_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Flash_IrqHandler(0);
  return unaff_r7;
}

// ===== 000094fe CLKTRIM_IRQHandler

/* vector 47 */

undefined4 CLKTRIM_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 000095e2 LPUART_IRQHandler

/* vector 24 */

void LPUART_IRQHandler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0000b984 Reset_Handler

void Reset_Handler(void)

{
  int iVar1;
  
  iVar1 = DAT_0000b9a0;
  if (DAT_0000b99c < 0xb98c) {
    iVar1 = DAT_0000b9a0 + DAT_0000b99c;
  }
  *DAT_0000b9a4 = iVar1;
  (*DAT_0000b9a8)();
                    /* WARNING: Could not recover jumptable at 0x0000b998. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0000b9ac)();
  return;
}

