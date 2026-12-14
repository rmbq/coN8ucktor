/*
 * generated/app/menu_factory.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801e1a8 .. 0x0801e2a0
 */
#include "ghidra_types.h"

// ===== 0801e1a8 MenuFactory_GetTitle

/* "Factory Setting" */

char * MenuFactory_GetTitle(void)

{
  return s_Factory_Setting_0801e274;
}

// ===== 0801e1ae MenuFactory_GetItems

undefined4 MenuFactory_GetItems(void)

{
  return DAT_0801e254;
}

// ===== 0801e1b2 MenuFactory_OnBack

longlong MenuFactory_OnBack(void)

{
  uint unaff_r7;
  
  Gui_GoHome();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0801e1e4 MenuFactory_OnKey

undefined8 MenuFactory_OnKey(int param_1)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  uVar1 = 2;
  if (param_1 == 0x17) {
    Gui_ShowScreen(0x14,0);
    return CONCAT44(unaff_r7,1);
  }
  if (param_1 == 9) {
    Gui_GoHome(2);
    uVar1 = 1;
  }
  return CONCAT44(unaff_r7,uVar1);
}

// ===== 0801e206 MenuFactory_GetCount

undefined4 MenuFactory_GetCount(void)

{
  return DAT_0801e260;
}

// ===== 0801e20a MenuFactory_Build

void MenuFactory_Build(void)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = DAT_0801e264;
  uVar2 = MenuFactory_GetItems();
  *(undefined4 *)(*piVar1 + 0x50) = uVar2;
  uVar2 = MenuFactory_GetTitle();
  *(undefined4 *)(*piVar1 + 0x54) = uVar2;
  uVar2 = MenuFactory_GetCount();
  *(undefined4 *)(*piVar1 + 0x58) = uVar2;
  *(undefined4 *)(*piVar1 + 0x60) = DAT_0801e268;
  *(undefined4 *)(*piVar1 + 100) = DAT_0801e26c;
  *(undefined4 *)(*piVar1 + 0x5c) = DAT_0801e270;
  Menu_AddItem(0x17);
  Menu_AddItem(0x18);
  Menu_AddItem(9);
  Menu_SetChecked(0x18);
  return;
}

