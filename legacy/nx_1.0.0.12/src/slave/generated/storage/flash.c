/*
 * generated/storage/flash.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080091b8 .. 0x08009258
 */
#include "ghidra_types.h"

// ===== 080091b8 Flash_ErasePage

uint Flash_ErasePage(int param_1)

{
  int iVar1;
  
  if ((uint)(DAT_08009254 + param_1) < 0x801) {
    fmc_unlock();
    fmc_flag_clear(0x34);
    iVar1 = fmc_page_erase(param_1);
    fmc_lock();
    return ~-(uint)(iVar1 == 0) >> 0x1f;
  }
  return 1;
}

// ===== 080091ec Flash_ReadWord

undefined4 Flash_ReadWord(undefined4 *param_1)

{
  if ((uint)(DAT_08009254 + (int)param_1) < 0x801) {
    return *param_1;
  }
  return 0;
}

// ===== 080091fe Flash_ProgramWords

undefined8 Flash_ProgramWords(undefined4 *param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((uint)(DAT_08009254 + param_2) < 0x801) {
    if ((DAT_08009254 + param_3 + param_2 < 0x801) && ((param_3 & 3) == 0)) {
      fmc_unlock();
      fmc_flag_clear(0x34);
      do {
        if (param_3 == 0) {
LAB_0800924a:
          fmc_lock();
          return CONCAT44(param_4,uVar2);
        }
        iVar1 = fmc_word_program(param_2,*param_1);
        if (iVar1 != 0) {
          uVar2 = 1;
          goto LAB_0800924a;
        }
        param_1 = param_1 + 1;
        param_2 = param_2 + 4;
        param_3 = param_3 - 4;
      } while( true );
    }
  }
  return CONCAT44(param_4,1);
}

