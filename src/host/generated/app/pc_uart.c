/*
 * generated/app/pc_uart.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801ff80 .. 0x08020128
 */
#include "ghidra_types.h"

// ===== 08020008 PcUartCmd_GuiQuery

ulonglong PcUartCmd_GuiQuery(undefined1 *param_1,int param_2)

{
  int iVar1;
  undefined4 unaff_r7;
  
  *param_1 = 0xff;
  iVar1 = GuiRemote_Query1(*(undefined1 *)(param_2 + 1),param_1 + 1);
  return CONCAT44(unaff_r7,iVar1 + 1) & 0xffffffff000000ff;
}

// ===== 08020106 PcUart_HandleByte

/* PC commands over USART1 (same set as USB) */

undefined4 PcUart_HandleByte(undefined4 param_1)

{
  char cVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 unaff_r7;
  
  puVar6 = (undefined1 *)Link_ParseByte(DAT_0802011c,param_1);
  if (puVar6 == (undefined1 *)0x0) {
    return unaff_r7;
  }
  iVar4 = 0;
  cVar1 = puVar6[3];
  if (cVar1 == '\0') {
    iVar4 = PcCmd_TestLink(DAT_08020120);
  }
  else if (cVar1 == -0x54) {
    iVar4 = PcCmd_SetSerial(DAT_08020120,puVar6 + 3);
  }
  else if (cVar1 == -0x40) {
    iVar4 = PcCmd_Rename(DAT_08020120,puVar6 + 3);
  }
  else if (cVar1 == -0x3e) {
    iVar4 = PcCmd_SetOption(DAT_08020120,puVar6 + 3,puVar6[2]);
  }
  else if (cVar1 == -0x38) {
    iVar4 = PcCmd_GetUID(DAT_08020120);
  }
  else if (cVar1 == -0x20) {
    iVar4 = PcCmd_QueryDevice(DAT_08020120);
  }
  else if (cVar1 == -0x12) {
    iVar4 = PcCmd_SetFactory(DAT_08020120,puVar6 + 3);
  }
  else if (cVar1 == -0x10) {
    iVar4 = PcCmd_AppUpdate(DAT_08020120,puVar6 + 3);
  }
  else if (cVar1 == -4) {
    iVar4 = PcCmd_RebootToApp(DAT_08020120,puVar6 + 3);
  }
  else if (cVar1 == -2) {
    iVar4 = PcUartCmd_GuiQuery(DAT_08020120,puVar6 + 3);
  }
  puVar2 = DAT_08020124;
  uVar5 = 0;
  if (iVar4 != 0) {
    DAT_08020124[2] = (char)iVar4;
    puVar2[1] = *puVar6;
    *puVar2 = puVar6[1];
    uVar3 = Link_EncodeFrame(puVar2 + 0x104,puVar2,puVar2 + 0x210);
    uVar5 = PcUart_DmaSend(puVar2 + 0x210,uVar3);
  }
  if (cVar1 == -0x3e) {
    if (puVar6[4] != 'Z') {
      return unaff_r7;
    }
    vTaskDelay(100);
  }
  else {
    if (cVar1 == -0x10) {
      if (puVar6[4] != -0x54) {
        return unaff_r7;
      }
      *DAT_080129a0 = 1;
      vTaskDelay(500);
      vTaskDelay(100);
      Boot_SetMagic(0x1234);
      goto LAB_08012516;
    }
    if (cVar1 != -4) {
      return uVar5;
    }
    if (puVar6[4] != -0x54) {
      return unaff_r7;
    }
    vTaskDelay(100);
  }
  vTaskDelay(100);
  Boot_SetMagic(0x5678);
LAB_08012516:
  DataSynchronizationBarrier(0xf);
  *DAT_08012980 = *DAT_08012980 & 0x700 | DAT_08012984;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

