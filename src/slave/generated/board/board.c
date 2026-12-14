/*
 * board/board.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00006a0a Board_Init_frag_00006a0a

/* compiler fragment; callers: Board_Init */

undefined4 Board_Init_frag_00006a0a(void)

{
  undefined1 *puVar1;
  undefined4 unaff_r7;
  
  puVar1 = DAT_00006b64;
  *DAT_00006b64 = 0;
  AnalogMux_Select(*puVar1);
  Adc_Init();
  return unaff_r7;
}

// ===== 00006cfe Board_UpdateOutputs

undefined4 Board_UpdateOutputs(void)

{
  byte *pbVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 in_r3;
  
  Gpio_WriteOutputIO(0x40,2,0);
  Gpio_WriteOutputIO(0x40,0xc,0);
  Gpio_WriteOutputIO(0x40,9,0);
  Gpio_WriteOutputIO(0,0xf,0);
  pbVar1 = DAT_00006ef4;
  bVar2 = DAT_00006ef4[8];
  if (bVar2 == 0) {
    Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)*DAT_00006ef4 << 0x1f));
    Gpio_WriteOutputIO(0,5,(*pbVar1 & 2) == 0);
    Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)pbVar1[1] << 0x1f));
    Gpio_WriteOutputIO(0xc0,7,(pbVar1[1] & 2) == 0);
    uVar4 = 0xf;
    uVar3 = 0;
  }
  else {
    if (bVar2 == 1) {
      Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)DAT_00006ef4[2] << 0x1f));
      Gpio_WriteOutputIO(0,5,(pbVar1[2] & 2) == 0);
      Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)pbVar1[3] << 0x1f));
      Gpio_WriteOutputIO(0xc0,7,(pbVar1[3] & 2) == 0);
      uVar4 = 9;
    }
    else if (bVar2 == 2) {
      Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)DAT_00006ef4[4] << 0x1f));
      Gpio_WriteOutputIO(0,5,(pbVar1[4] & 2) == 0);
      Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)pbVar1[5] << 0x1f));
      Gpio_WriteOutputIO(0xc0,7,(pbVar1[5] & 2) == 0);
      uVar4 = 0xc;
    }
    else {
      Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)DAT_00006ef4[6] << 0x1f));
      Gpio_WriteOutputIO(0xc0,7,(pbVar1[6] & 2) == 0);
      Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)pbVar1[7] << 0x1f));
      Gpio_WriteOutputIO(0,5,(pbVar1[7] & 2) == 0);
      uVar4 = 2;
    }
    uVar3 = 0x40;
  }
  Gpio_WriteOutputIO(uVar3,uVar4,1);
  bVar2 = pbVar1[8] + 1;
  if (3 < bVar2) {
    bVar2 = 0;
  }
  pbVar1[8] = bVar2;
  return in_r3;
}

// ===== 00006ea8 Led_Tick_frag_00006ea8

/* compiler fragment; callers: Led_Tick */

void Led_Tick_frag_00006ea8(int param_1,undefined1 param_2)

{
  *(undefined1 *)(DAT_00006ef4 + param_1) = param_2;
  return;
}

// ===== 00006eae Out_PA6_Set

undefined4 Out_PA6_Set(int param_1)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  Gpio_WriteOutputIO(0,6,param_1 != 0);
  uVar1 = Out_frag_00008dd6(0,6);
  *DAT_00007198 = uVar1;
  return unaff_r7;
}

// ===== 00006ed2 Out_PD1_Set

/* main power enable */

undefined4 Out_PD1_Set(int param_1)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  Gpio_WriteOutputIO(0xc0,1,param_1 == 0);
  uVar1 = Out_frag_00008dd6(0xc0,1);
  *DAT_0000719c = uVar1;
  return unaff_r7;
}

// ===== 00006f04 Board_GpioInit

undefined8 Board_GpioInit(void)

{
  undefined1 local_18;
  undefined1 uStack_17;
  undefined1 uStack_16;
  undefined1 uStack_15;
  undefined4 uStack_14;
  
  Wdt_frag_00008824(&local_18,5);
  Sysctrl_SetPeripheralGate(0x1c,1);
  AnalogMux_Select(0);
  Gpio_WriteOutputIO(0,6,0);
  Gpio_WriteOutputIO(0,7,0);
  Gpio_WriteOutputIO(0xc0,1,1);
  Gpio_WriteOutputIO(0xc0,7,1);
  Gpio_WriteOutputIO(0xc0,6,1);
  Gpio_WriteOutputIO(0,5,1);
  Gpio_WriteOutputIO(0x40,5,1);
  Gpio_WriteOutputIO(0x40,2,0);
  Gpio_WriteOutputIO(0x40,0xc,0);
  Gpio_WriteOutputIO(0x40,9,0);
  Gpio_WriteOutputIO(0,0xf,0);
  local_18 = 0;
  uStack_17 = 0;
  uStack_16 = 0;
  uStack_15 = 0;
  Gpio_Init(0x40,2,&local_18);
  Gpio_Init(0x40,0xc,&local_18);
  Gpio_Init(0x40,9,&local_18);
  Gpio_Init(0,0xf,&local_18);
  Gpio_Init(0,6,&local_18);
  Gpio_Init(0,7,&local_18);
  Gpio_Init(0xc0,1,&local_18);
  Gpio_Init(0x80,0xd,&local_18);
  Gpio_Init(0x80,0xe,&local_18);
  Gpio_Init(0x80,0xf,&local_18);
  uStack_17 = 1;
  uStack_15 = 1;
  Gpio_Init(0xc0,7,&local_18);
  Gpio_Init(0xc0,6,&local_18);
  Gpio_Init(0,5,&local_18);
  Gpio_Init(0x40,5,&local_18);
  local_18 = 1;
  uStack_16 = 2;
  Gpio_Init(0,0xc,&local_18);
  return CONCAT44(uStack_14,CONCAT13(uStack_15,CONCAT12(uStack_16,CONCAT11(uStack_17,local_18))));
}

// ===== 00007036 Led_SetPattern

/* fuzzy 0.80 from 0x080062f4 */

void Led_SetPattern(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  
  iVar1 = DAT_000071a0;
  if (param_1 < 8) {
    puVar3 = (undefined1 *)(DAT_000071a0 + param_1 * 0x14);
    *puVar3 = 1;
    *(int *)(puVar3 + 4) = param_2;
    *(int *)(puVar3 + 8) = param_2 + 4;
  }
  else {
    iVar2 = 0;
    do {
      puVar3 = (undefined1 *)(iVar1 + iVar2 * 0x14);
      *puVar3 = 1;
      *(int *)(puVar3 + 4) = param_2;
      *(int *)(puVar3 + 8) = param_2 + 4;
      iVar2 = iVar2 + 1;
    } while (iVar2 < 8);
  }
  return;
}

// ===== 00007068 Led_ShowSystemState

undefined4
Led_ShowSystemState(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  uint uVar4;
  
  iVar1 = DAT_000071a4;
  switch(param_1) {
  case 0:
    puVar3 = &LAB_000071cc;
    break;
  case 1:
    Led_SetPattern(8,&LAB_000071c4);
    puVar3 = &LAB_000071f8;
    uVar2 = 0;
    goto LAB_000070e0;
  case 2:
    Led_SetPattern(8,&LAB_000071c4);
    Led_SetPattern(0,&LAB_000071f8);
    puVar3 = &LAB_000071f8;
    uVar2 = 1;
    goto LAB_000070e0;
  case 3:
    uVar4 = 0;
    do {
      if (((uint)*(byte *)(iVar1 + 1) & 1 << (uVar4 & 0xff)) == 0) {
        puVar3 = &LAB_000071c4;
      }
      else {
        puVar3 = &LAB_000071f8;
      }
      Led_SetPattern(uVar4,puVar3);
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 8);
    return param_4;
  case 4:
    puVar3 = &LAB_000071f0;
    break;
  case 5:
    puVar3 = &LAB_000071dc;
    break;
  case 6:
    puVar3 = &LAB_00007204;
    break;
  case 7:
    puVar3 = &LAB_000071c4;
    break;
  default:
    goto switchD_0000707a_default;
  }
  uVar2 = 8;
LAB_000070e0:
  Led_SetPattern(uVar2,puVar3);
switchD_0000707a_default:
  return param_4;
}

// ===== 000070e8 Led_ShowChannelState

undefined4 Led_ShowChannelState(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 unaff_r7;
  
  if (param_2 == 3) {
    puVar1 = &LAB_000071f8;
  }
  else if (param_2 == 8) {
    puVar1 = &LAB_000071c4;
  }
  else if (param_2 == 9) {
    puVar1 = &LAB_0000720c;
  }
  else if (param_2 == 10) {
    puVar1 = &LAB_00007214;
  }
  else {
    if (param_2 != 0xb) {
      return unaff_r7;
    }
    puVar1 = &LAB_0000721c;
  }
  Led_SetPattern(param_1,puVar1);
  return unaff_r7;
}

// ===== 00007118 Led_Tick

/* fuzzy 0.80 from 0x08006418 */

undefined4 Led_Tick(int param_1,short param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined1 uVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)(DAT_000071a0 + param_1 * 0x14);
  bVar1 = *pbVar3;
  if (bVar1 == 0) {
    return param_4;
  }
  if (bVar1 == 2) {
    if ((*(short *)(pbVar3 + 0x10) != 0) &&
       (param_2 = *(short *)(pbVar3 + 0x10) - param_2, *(short *)(pbVar3 + 0x10) = param_2,
       param_2 != 0)) {
      return param_4;
    }
    bVar1 = pbVar3[0xc];
    pbVar3[0xc] = bVar1 + 1;
    if ((ushort)(byte)(bVar1 + 1) < **(ushort **)(pbVar3 + 4)) {
      *(undefined2 *)(pbVar3 + 0x10) =
           *(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4 + 2);
      uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
      goto LAB_0000718c;
    }
    if (*(short *)(pbVar3 + 0xe) == 0) {
      *pbVar3 = 0;
      uVar2 = 0;
      goto LAB_0000718c;
    }
    pbVar3[0xc] = 0;
  }
  else {
    if (1 < bVar1) {
      *pbVar3 = 0;
      return param_4;
    }
    pbVar3[0xc] = 0;
    *(undefined2 *)(pbVar3 + 0xe) = *(undefined2 *)(*(int *)(pbVar3 + 4) + 2);
    *pbVar3 = 2;
  }
  *(undefined2 *)(pbVar3 + 0x10) = *(undefined2 *)(*(int *)(pbVar3 + 8) + 2);
  uVar2 = (undefined1)**(undefined2 **)(pbVar3 + 8);
LAB_0000718c:
  Led_Tick_frag_00006ea8(param_1,uVar2);
  return param_4;
}

// ===== 000071a8 Leds_Tick

undefined4 Leds_Tick(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    Led_Tick(iVar1,param_1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 8);
  Board_UpdateOutputs();
  return param_4;
}

// ===== 00008824 Wdt_frag_00008824

/* compiler fragment; callers:
   Adc_Init,Board_GpioInit,HostLink_DmaInit,HostUart_Init,PowerHw_PwmInit,SystemClock_Init,Wdt_Setup
    */

undefined4 Wdt_frag_00008824(int param_1,int param_2)

{
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    return 0;
  }
  if (param_2 != 0) {
    __aeabi_memclr();
  }
  return unaff_r7;
}

// ===== 00008dd6 Out_frag_00008dd6

/* compiler fragment; callers: Out_PA6_Set,Out_PD1_Set */

uint Out_frag_00008dd6(int param_1,uint param_2)

{
  return *(uint *)(param_1 + DAT_00008e2c) >> (param_2 & 0xff) & 1;
}

// ===== 00008e62 Board_Init_frag_00008e62

/* compiler fragment; callers: Board_Init */

undefined4 Board_Init_frag_00008e62(void)

{
  undefined4 unaff_r7;
  
  disableIRQinterrupts();
  Flash_Init(DAT_00009000,0xc,1);
  enableIRQinterrupts();
  return unaff_r7;
}

// ===== 00008f14 Wdt_Setup

undefined8 Wdt_Setup(void)

{
  undefined1 local_10;
  undefined1 local_f;
  undefined6 uStack_e;
  
  Wdt_frag_00008824(&local_10,8);
  Sysctrl_SetPeripheralGate(0xf,1);
  local_10 = 0xb;
  local_f = 0;
  Wdt_Init();
  Wdt_Feed();
  Wdt_Setup_frag_0000a2fa();
  return CONCAT62(uStack_e,CONCAT11(local_f,local_10));
}

// ===== 00008f40 Board_Init

undefined4 Board_Init(void)

{
  undefined4 unaff_r7;
  
  SystemClock_Init();
  Wdt_Setup();
  PowerHw_PwmInit();
  Calib_Load();
  Settings_Load();
  Board_GpioInit();
  Board_Init_frag_00006a0a();
  HostUart_Init();
  Board_Init_frag_00008e62();
  return unaff_r7;
}

// ===== 000096ae Safety_AllOff

/* fuzzy 0.79 from 0x08007c8a */

void Safety_AllOff(void)

{
  uint uVar1;
  
  Out_PA6_Set(0);
  Out_PD1_Set(0);
  uVar1 = 0;
  do {
    PowerHw_StopChannel(uVar1 & 0xff);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  return;
}

// ===== 0000a298 Wdt_Init_frag_0000a298

/* compiler fragment; callers: Wdt_Init */

void Wdt_Init_frag_0000a298(uint param_1)

{
  *DAT_0000a314 = param_1 & 0xf | *DAT_0000a314 & 0xfffffff0;
  return;
}

// ===== 0000a2ac Wdt_Init

/* wdt.c line 93 */

undefined4 Wdt_Init(undefined1 *param_1)

{
  if (param_1 == (undefined1 *)0x0) {
    DDL_AssertHook(s___0____pstcConfig_>_0u_0000a31f + 1,s_D__N8_16_24_Software_Slave_App_P_0000a338
                   ,0x5d);
  }
  Wdt_Init_frag_0000a298(*param_1);
  *DAT_0000a318 = *(undefined4 *)(param_1 + 4);
  *DAT_0000a314 = ((int)(char)param_1[1] & 1U) << 5 | *DAT_0000a314 & 0xffffffdf;
  if (param_1[1] != '\0') {
    EnableNvic(0x16,3,1);
  }
  return 0;
}

// ===== 0000a2fa Wdt_Setup_frag_0000a2fa

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: Wdt_Setup */

undefined4 Wdt_Setup_frag_0000a2fa(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_0000a31c;
  *_DAT_0000a31c = 0x1e;
  *puVar1 = 0xe1;
  return 0;
}

// ===== 0000a308 Wdt_Feed

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* write 0x1E, 0xE1 */

void Wdt_Feed(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_0000a31c;
  *_DAT_0000a31c = 0x1e;
  *puVar1 = 0xe1;
  return;
}

