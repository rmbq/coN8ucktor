/*
 * generated/third_party/emwin/gui_memdev.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08029910 .. 0x0802a9d0
 */
#include "ghidra_types.h"

// ===== 08029910 GUI_MEMDEV__DrawBitmapLL

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GUI_MEMDEV__DrawBitmapLL
               (int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7
               ,uint *param_8,uint param_9,int param_10)

{
  int *piVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  byte bVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  int iStack_7c;
  int iStack_78;
  int *piStack_68;
  uint *puStack_64;
  int iStack_60;
  int iStack_5c;
  int aiStack_54 [2];
  int iStack_4c;
  uint uStack_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  
  piVar1 = DAT_08029e7c;
  if (*(int *)(*DAT_08029e7c + 0x98) == 0) {
    return;
  }
  iStack_34 = param_1;
  iStack_30 = param_2;
  iStack_2c = param_3;
  uStack_28 = param_4;
  piStack_68 = (int *)GUI_ALLOC_LockH();
  aiStack_54[0] = 0;
  if (piStack_68[5] != 0) {
    aiStack_54[0] = GUI_ALLOC_LockH();
  }
  iStack_60 = piStack_68[3];
  GUI_ALLOC_UnlockH(&piStack_68);
  iStack_30 = param_9 + param_2;
  if ((aiStack_54[0] != 0) && ((*(byte *)(*piVar1 + 0x10) & 2) == 0)) {
    GUI__DrawPixelsRepeat(aiStack_54[0],iStack_30,iStack_2c,uStack_28);
  }
  iVar15 = iStack_2c;
  iVar13 = iStack_30;
  iStack_7c = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar8 = (uint *)((iVar15 - *(short *)(iStack_7c + 6)) * *(int *)(iStack_7c + 0xc) +
                    iStack_7c + 0x18 + iVar13 * 4 + *(short *)(iStack_7c + 4) * -4);
  GUI_ALLOC_UnlockH(&iStack_7c);
  puStack_64 = puVar8;
  if (param_6 < 0x18) {
    if (param_6 == 0x10) {
      iVar13 = 0;
      if (0 < param_5) {
        do {
          uVar11 = uStack_28;
          iVar9 = iStack_30;
          iVar15 = aiStack_54[0];
          puVar8 = puStack_64;
          iVar14 = iVar13 + iStack_2c;
          puVar12 = param_8;
          if (aiStack_54[0] != 0) {
            (**(code **)(*(int *)(aiStack_54[0] + 8) + 4))(aiStack_54[0],iStack_30,iVar14,uStack_28)
            ;
          }
          do {
            uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 4))((short)*puVar12);
            *puVar8 = uVar2;
            if (iVar15 != 0) {
              (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar9,iVar14);
            }
            uVar11 = uVar11 - 1;
            iVar9 = iVar9 + 1;
            puVar12 = (uint *)((int)puVar12 + 2);
            puVar8 = puVar8 + 1;
          } while (uVar11 != 0);
          param_8 = (uint *)((int)param_8 + param_7);
          puStack_64 = (uint *)(iStack_60 + (int)puStack_64);
          iVar13 = iVar13 + 1;
        } while (iVar13 < param_5);
      }
      if (aiStack_54[0] == 0) {
        return;
      }
    }
    else if (param_6 == 8) {
      iVar13 = 0;
      if (0 < param_5) {
        do {
          iVar15 = aiStack_54[0];
          if (param_10 == 0) {
            iVar9 = iVar13 + iStack_2c;
            if ((*(byte *)(*piVar1 + 0x10) & 3) == 0) {
              queue_frag_memcpy_thunk(puStack_64,param_8,uStack_28);
            }
            else {
              puVar8 = puStack_64;
              puVar12 = param_8;
              uVar11 = uStack_28;
              iVar14 = iStack_30;
              if ((*(byte *)(*piVar1 + 0x10) & 3) == 2) {
                do {
                  uVar2 = (uint)(byte)*puVar12;
                  if (uVar2 != 0) {
                    *puVar8 = uVar2;
                  }
                  if (uVar2 != 0 && iVar15 != 0) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar14,iVar9);
                  }
                  puVar8 = puVar8 + 1;
                  puVar12 = (uint *)((int)puVar12 + 1);
                  uVar11 = uVar11 - 1;
                  iVar14 = iVar14 + 1;
                } while (uVar11 != 0);
              }
            }
          }
          else {
            iVar9 = iVar13 + iStack_2c;
            if ((*(byte *)(*piVar1 + 0x10) & 3) == 0) {
              uVar11 = uStack_28;
              if ((int)uStack_28 < 2) {
                uVar11 = 1;
              }
              puVar12 = puStack_64 + -1;
              puVar8 = (uint *)((int)param_8 + -1);
              if ((uVar11 & 1) != 0) {
                *puStack_64 = *(uint *)(param_10 + (uint)(byte)*param_8 * 4);
                puVar12 = puStack_64;
                puVar8 = param_8;
              }
              for (iVar15 = (int)uVar11 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                puVar12[1] = *(uint *)(param_10 + (uint)*(byte *)((int)puVar8 + 1) * 4);
                puVar8 = (uint *)((int)puVar8 + 2);
                puVar12 = puVar12 + 2;
                *puVar12 = *(uint *)(param_10 + (uint)*(byte *)puVar8 * 4);
              }
            }
            else {
              puVar8 = param_8;
              uVar11 = uStack_28;
              puVar12 = puStack_64;
              iVar14 = iStack_30;
              if ((*(byte *)(*piVar1 + 0x10) & 3) == 2) {
                do {
                  if (((byte)*puVar8 != 0) &&
                     (*puVar12 = *(uint *)(param_10 + (uint)(byte)*puVar8 * 4), iVar15 != 0)) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar14,iVar9);
                  }
                  puVar8 = (uint *)((int)puVar8 + 1);
                  uVar11 = uVar11 - 1;
                  puVar12 = puVar12 + 1;
                  iVar14 = iVar14 + 1;
                } while (uVar11 != 0);
              }
            }
          }
          param_8 = (uint *)((int)param_8 + param_7);
          puStack_64 = (uint *)((int)puStack_64 + iStack_60);
          iVar13 = iVar13 + 1;
        } while (iVar13 < param_5);
      }
      if (aiStack_54[0] == 0) {
        return;
      }
    }
    else {
      if (param_10 == 0) {
        param_10 = DAT_08029e80;
      }
      iStack_4c = 0;
      if (0 < param_5) {
        uStack_3c = 4 - param_9;
        uStack_40 = param_9 << 1;
        uStack_44 = 2 - param_9;
        uStack_48 = param_9 << 2;
        do {
          uVar11 = uStack_28;
          iVar13 = iStack_30;
          iVar15 = aiStack_54[0];
          puVar8 = puStack_64;
          piVar1 = DAT_08029e7c;
          if (param_6 == 1) {
            piStack_68 = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_08029e7c + 0x98));
            uVar2 = uStack_28;
            iVar15 = aiStack_54[0];
            puVar8 = puStack_64;
            iVar13 = DAT_08029e84;
            iStack_5c = iStack_2c + iStack_4c;
            uVar4 = 8 - param_9;
            uVar11 = (uint)(*(byte *)(DAT_08029e84 + (uint)(byte)*param_8) >> (param_9 & 0xff));
            bVar5 = *(byte *)(*piVar1 + 0x10) & 3;
            if ((*(byte *)(*piVar1 + 0x10) & 3) == 0) {
              puVar12 = puStack_64;
              puVar8 = param_8;
              while( true ) {
                if (uVar2 < uVar4) {
                  uVar4 = uVar2;
                }
                uVar2 = uVar2 - uVar4;
                puVar3 = puVar12;
                if (uVar4 < 0x80000000) {
                  if ((int)uVar4 < 2) {
                    uVar4 = 1;
                  }
                  puVar3 = puVar12 + -1;
                  if ((uVar4 & 1) != 0) {
                    uVar6 = uVar11 & 1;
                    uVar11 = uVar11 >> 1;
                    *puVar12 = *(uint *)(param_10 + uVar6 * 4);
                    puVar3 = puVar12;
                  }
                  for (iVar15 = (int)uVar4 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                    puVar3[1] = *(uint *)(param_10 + (uVar11 & 1) * 4);
                    puVar3 = puVar3 + 2;
                    *puVar3 = *(uint *)(param_10 + (uVar11 >> 1 & 1) * 4);
                    uVar11 = uVar11 >> 2;
                  }
                  puVar12 = puVar12 + uVar4;
                }
                else {
                  do {
                    uVar6 = uVar11 & 1;
                    uVar11 = uVar11 >> 1;
                    puVar12 = puVar3 + 1;
                    *puVar3 = *(uint *)(param_10 + uVar6 * 4);
                    uVar4 = uVar4 - 1;
                    puVar3 = puVar12;
                  } while (uVar4 != 0);
                }
                if (uVar2 == 0) break;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar4 = 8;
                uVar11 = (uint)*(byte *)(iVar13 + (uint)*(byte *)puVar8);
              }
            }
            else {
              if (bVar5 != 1) {
                if (bVar5 == 2) {
                  uVar6 = *(uint *)(param_10 + 4);
                  puVar12 = puStack_64;
                  puVar8 = param_8;
                  iVar13 = iStack_30;
                  do {
                    if (uVar2 < uVar4) {
                      uVar4 = uVar2;
                    }
                    uVar2 = uVar2 - uVar4;
                    if (iVar15 == 0) {
                      for (; uVar11 != 0; uVar11 = uVar11 >> 1) {
                        if ((uVar11 & 1) != 0) {
                          *puVar12 = uVar6;
                        }
                        uVar4 = uVar4 - 1;
                        puVar12 = puVar12 + 1;
                        if (uVar4 == 0) goto LAB_08029da2;
                      }
                      puVar12 = puVar12 + uVar4;
                    }
                    else {
                      for (; uVar11 != 0; uVar11 = uVar11 >> 1) {
                        if ((uVar11 & 1) != 0) {
                          (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iStack_5c);
                          *puVar12 = uVar6;
                        }
                        uVar4 = uVar4 - 1;
                        puVar12 = puVar12 + 1;
                        iVar13 = iVar13 + 1;
                        if (uVar4 == 0) goto LAB_08029da2;
                      }
                      puVar12 = puVar12 + uVar4;
                      iVar13 = iVar13 + uVar4;
                    }
LAB_08029da2:
                    if (uVar2 == 0) goto LAB_08029e04;
                    puVar8 = (uint *)((int)puVar8 + 1);
                    uVar4 = 8;
                    uVar11 = (uint)*(byte *)(DAT_08029e84 + (uint)*(byte *)puVar8);
                  } while( true );
                }
                if (bVar5 != 3) goto LAB_08029e04;
              }
              uVar6 = (**(code **)(*(int *)(*piStack_68 + 0x10) + 8))();
              iVar13 = DAT_08029e84;
              puVar12 = param_8;
              while( true ) {
                if (uVar2 < uVar4) {
                  uVar4 = uVar2;
                }
                uVar2 = uVar2 - uVar4;
                if (uVar4 < 0x80000000) {
                  if ((int)uVar4 < 2) {
                    uVar4 = 1;
                  }
                  puVar3 = puVar8;
                  uVar10 = uVar4;
                  do {
                    if ((uVar11 & 1) != 0) {
                      *puVar3 = *puVar3 ^ uVar6;
                    }
                    uVar11 = uVar11 >> 1;
                    puVar3 = puVar3 + 1;
                    uVar10 = uVar10 - 1;
                  } while (uVar10 != 0);
                  puVar8 = puVar8 + uVar4;
                }
                else {
                  do {
                    if ((uVar11 & 1) != 0) {
                      *puVar8 = *puVar8 ^ uVar6;
                    }
                    uVar11 = uVar11 >> 1;
                    uVar4 = uVar4 - 1;
                    puVar8 = puVar8 + 1;
                  } while (uVar4 != 0);
                }
                if (uVar2 == 0) break;
                puVar12 = (uint *)((int)puVar12 + 1);
                uVar4 = 8;
                uVar11 = (uint)*(byte *)(iVar13 + (uint)*(byte *)puVar12);
              }
            }
LAB_08029e04:
            GUI_ALLOC_UnlockH(&piStack_68);
          }
          else if (param_6 == 2) {
            iStack_78 = iStack_4c + iStack_2c;
            uVar4 = uStack_3c & 0xff;
            uVar11 = (uint)(byte)*param_8 << (uStack_40 & 0xff) & 0xff;
            bVar5 = *(byte *)(*DAT_08029e7c + 0x10) & 3;
            uVar2 = uStack_28;
            puVar12 = puStack_64;
            puVar8 = param_8;
            if ((*(byte *)(*DAT_08029e7c + 0x10) & 3) == 0) {
              while( true ) {
                if ((int)uVar2 < (int)uVar4) {
                  uVar4 = uVar2 & 0xff;
                }
                uVar2 = uVar2 - uVar4;
                if (uVar4 < 2) {
                  uVar4 = 1;
                }
                puVar3 = puVar12 + -1;
                if ((uVar4 & 1) != 0) {
                  *puVar12 = *(uint *)(param_10 + (uVar11 >> 6) * 4);
                  uVar11 = (uVar11 & 0x3f) << 2;
                  puVar3 = puVar12;
                }
                for (iVar13 = (int)uVar4 >> 1; iVar13 != 0; iVar13 = iVar13 + -1) {
                  puVar3[1] = *(uint *)(param_10 + (uVar11 >> 6) * 4);
                  uVar6 = uVar11 & 0x3f;
                  uVar11 = (uVar11 & 0xf) << 4;
                  puVar3 = puVar3 + 2;
                  *puVar3 = *(uint *)(param_10 + (uVar6 >> 4) * 4);
                }
                puVar12 = puVar12 + uVar4;
                if (uVar2 == 0) break;
                uVar4 = 4;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar11 = (uint)*(byte *)puVar8;
              }
            }
            else if (bVar5 == 1) {
              while( true ) {
                if ((int)uVar2 < (int)uVar4) {
                  uVar4 = uVar2 & 0xff;
                }
                uVar2 = uVar2 - uVar4;
                if (uVar4 < 2) {
                  uVar4 = 1;
                }
                uVar6 = uVar4;
                puVar3 = puVar12;
                do {
                  if ((uVar11 & 0xc0) != 0) {
                    *puVar3 = *puVar3 ^ 0xff;
                  }
                  uVar11 = (uVar11 & 0x3f) << 2;
                  uVar6 = uVar6 - 1;
                  puVar3 = puVar3 + 1;
                } while (uVar6 != 0);
                puVar12 = puVar12 + uVar4;
                if (uVar2 == 0) break;
                uVar4 = 4;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar11 = (uint)*(byte *)puVar8;
              }
            }
            else if (bVar5 == 2) {
              while( true ) {
                if ((int)uVar2 < (int)uVar4) {
                  uVar4 = uVar2 & 0xff;
                }
                uVar2 = uVar2 - uVar4;
                do {
                  if (((uVar11 & 0xc0) != 0) &&
                     (*puVar12 = *(uint *)(param_10 + (uVar11 >> 6) * 4), iVar15 != 0)) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iStack_78);
                  }
                  uVar11 = (uVar11 & 0x3f) << 2;
                  puVar12 = puVar12 + 1;
                  iVar13 = iVar13 + 1;
                  uVar4 = uVar4 - 1 & 0xff;
                } while (uVar4 != 0);
                if (uVar2 == 0) break;
                uVar4 = 4;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar11 = (uint)*(byte *)puVar8;
              }
            }
          }
          else if (param_6 == 4) {
            iVar9 = iStack_4c + iStack_2c;
            uVar6 = uStack_44 & 0xff;
            uVar4 = (uint)(byte)*param_8 << (uStack_48 & 0xff);
            uVar2 = uVar4 & 0xff;
            bVar5 = *(byte *)(*DAT_0802a130 + 0x10) & 3;
            if ((*(byte *)(*DAT_0802a130 + 0x10) & 3) == 0) {
              puVar12 = puStack_64;
              puVar8 = param_8;
              if (param_9 != 0) {
                uVar11 = uStack_28 - 1;
                puVar12 = puStack_64 + 1;
                *puStack_64 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
                puVar8 = (uint *)((int)param_8 + 1);
                uVar2 = (uint)*(byte *)puVar8;
              }
              if (1 < (int)uVar11) {
                iVar13 = (int)uVar11 >> 1;
                uVar11 = uVar11 & 1;
                if (iVar13 < 2) {
                  iVar13 = 1;
                }
                iVar15 = iVar13;
                puVar3 = puVar12;
                do {
                  puVar8 = (uint *)((int)puVar8 + 1);
                  iVar15 = iVar15 + -1;
                  puVar7 = puVar3 + 1;
                  *puVar3 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
                  puVar3 = puVar3 + 2;
                  *puVar7 = *(uint *)(param_10 + (uVar2 & 0xf) * 4);
                  uVar2 = (uint)*(byte *)puVar8;
                } while (iVar15 != 0);
                puVar12 = puVar12 + iVar13 * 2;
              }
              if (uVar11 != 0) {
                *puVar12 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
              }
            }
            else {
              puVar12 = param_8;
              if (bVar5 == 1) {
                while( true ) {
                  if ((int)uVar11 < (int)uVar6) {
                    uVar6 = uVar11 & 0xff;
                  }
                  uVar11 = uVar11 - uVar6;
                  if (uVar6 < 2) {
                    uVar6 = 1;
                  }
                  uVar4 = uVar6;
                  puVar3 = puVar8;
                  do {
                    if ((uVar2 & 0xc0) != 0) {
                      *puVar3 = *puVar3 ^ 0xff;
                    }
                    uVar2 = (uVar2 & 0xf) << 4;
                    uVar4 = uVar4 - 1;
                    puVar3 = puVar3 + 1;
                  } while (uVar4 != 0);
                  puVar8 = puVar8 + uVar6;
                  if (uVar11 == 0) break;
                  uVar6 = 2;
                  uVar2 = (uint)*(byte *)((int)puVar12 + 1);
                  puVar12 = (uint *)((int)puVar12 + 1);
                }
              }
              else if (bVar5 == 2) {
                uVar6 = param_9;
                if (param_9 != 0) {
                  if ((uVar4 & 0xf0) != 0) {
                    uVar6 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
                    *puStack_64 = uVar6;
                    if (aiStack_54[0] != 0) {
                      uVar6 = (*(code *)**(undefined4 **)(aiStack_54[0] + 8))
                                        (aiStack_54[0],iStack_30,iVar9);
                    }
                  }
                  puVar12 = (uint *)((int)param_8 + 1);
                  uVar2 = (uint)*(byte *)puVar12;
                  puVar8 = puVar8 + 1;
                  uVar11 = uVar11 - 1;
                  iVar13 = iVar13 + 1;
                }
                for (; 1 < (int)uVar11; uVar11 = uVar11 - 2) {
                  if (((uVar2 & 0xf0) != 0) &&
                     (*puVar8 = *(uint *)(param_10 + (uVar2 >> 4) * 4), iVar15 != 0)) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iVar9);
                  }
                  uVar6 = 0;
                  if ((uVar2 & 0xf) != 0) {
                    uVar6 = *(uint *)(param_10 + (uVar2 & 0xf) * 4);
                    puVar8[1] = uVar6;
                    if (iVar15 != 0) {
                      uVar6 = (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13 + 1,iVar9);
                    }
                  }
                  uVar2 = (uint)*(byte *)((int)puVar12 + 1);
                  puVar8 = puVar8 + 2;
                  puVar12 = (uint *)((int)puVar12 + 1);
                  iVar13 = iVar13 + 2;
                }
                bVar16 = uVar11 == 0;
                if (!bVar16) {
                  uVar6 = uVar2 >> 4;
                  bVar16 = uVar6 == 0;
                }
                if ((!bVar16) && (*puVar8 = *(uint *)(param_10 + uVar6 * 4), iVar15 != 0)) {
                  (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iVar9);
                }
              }
            }
          }
          param_8 = (uint *)((int)param_8 + param_7);
          puStack_64 = (uint *)((int)puStack_64 + iStack_60);
          iStack_4c = iStack_4c + 1;
        } while (iStack_4c < param_5);
      }
      if (aiStack_54[0] == 0) {
        return;
      }
    }
  }
  else {
    iVar13 = 0;
    if (0 < param_5) {
      iVar15 = uStack_28 << 2;
      do {
        uVar11 = uStack_28;
        puVar8 = puStack_64;
        if (aiStack_54[0] != 0) {
          (**(code **)(*(int *)(aiStack_54[0] + 8) + 4))
                    (aiStack_54[0],iStack_30,iStack_2c + iVar13,uStack_28);
        }
        if (*(int *)(*(int *)(param_1 + 0x10) + 0xc) == 0) {
          uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 4))(0);
          puVar12 = param_8;
          do {
            iVar9 = 0;
            puVar3 = puVar12;
            uVar4 = uVar11;
            do {
              uVar4 = uVar4 - 1;
              if (*puVar3 >> 0x18 != uVar2 >> 0x18) break;
              iVar9 = iVar9 + 1;
              puVar3 = puVar3 + 1;
            } while (uVar4 != 0);
            if (iVar9 == 0) {
              uVar4 = *puVar12 >> 0x18;
              if (uVar4 < 0xff) {
                uVar4 = GUI__MixColors(*puVar12,*puVar8,0xff - uVar4);
                *puVar8 = uVar4;
              }
              uVar11 = uVar11 - 1;
              puVar12 = puVar12 + 1;
              puVar8 = puVar8 + 1;
            }
            else {
              queue_frag_memcpy_thunk(puVar8,puVar12,iVar9 << 2);
              puVar8 = puVar8 + iVar9;
              puVar12 = puVar12 + iVar9;
              uVar11 = uVar11 - iVar9;
            }
          } while (uVar11 != 0);
        }
        else {
          queue_frag_memcpy_thunk(puVar8,param_8,iVar15);
        }
        param_8 = (uint *)((int)param_8 + param_7);
        puStack_64 = (uint *)(iStack_60 + (int)puStack_64);
        iVar13 = iVar13 + 1;
      } while (iVar13 < param_5);
    }
    if (aiStack_54[0] == 0) {
      return;
    }
  }
  GUI_ALLOC_UnlockH(aiStack_54);
  return;
}

// ===== 0802a134 GUI__DrawPixelsRepeat

void GUI__DrawPixelsRepeat
               (int param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5)

{
  do {
    (**(code **)(*(int *)(param_1 + 8) + 4))(param_1,param_2,param_3,param_4);
    param_5 = param_5 + -1;
    param_3 = param_3 + 1;
  } while (param_5 != 0);
  return;
}

// ===== 0802a15c GUI__MixColors

/* alpha blend of two ARGB colours */

uint GUI__MixColors(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  
  if ((~param_2 & 0xff000000) == 0) {
    return param_1;
  }
  iVar1 = 0xff - param_3;
  return ((param_2 >> 0x18) * iVar1 + (param_1 >> 0x18) * param_3) * 0x10000 & 0xff000000 |
         (param_2 & 0xff00) * iVar1 + param_3 * (param_1 & 0xff00) >> 8 & 0xff00 |
         ((param_2 & 0xff) * iVar1 + (param_1 & 0xff) * param_3 & 0xffff) >> 8 |
         (param_2 & 0xff0000) * iVar1 + param_3 * (param_1 & 0xff0000) >> 8 & 0xff0000;
}

// ===== 0802a1c8 GUI_MEMDEV__DrawBitmapAlpha

void GUI_MEMDEV__DrawBitmapAlpha
               (int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7
               ,byte *param_8,uint param_9,int param_10)

{
  byte bVar1;
  int *piVar2;
  ushort uVar3;
  ushort *puVar4;
  ushort *puVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  byte *pbVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  bool bVar18;
  int local_80;
  int local_7c;
  int local_78;
  int local_6c;
  ushort *local_68;
  int local_64 [2];
  int local_5c;
  int local_58;
  int local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  int local_34;
  int local_30;
  int iStack_2c;
  uint local_28;
  
  piVar2 = DAT_0802a5cc;
  local_34 = param_1;
  local_30 = param_2;
  iStack_2c = param_3;
  local_28 = param_4;
  local_64[0] = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802a5cc + 0x98));
  local_50 = 0;
  if (*(int *)(local_64[0] + 0x14) != 0) {
    local_50 = GUI_ALLOC_LockH();
  }
  local_5c = *(int *)(local_64[0] + 0xc);
  GUI_ALLOC_UnlockH(local_64);
  local_30 = param_9 + param_2;
  if ((local_50 != 0) && ((*(byte *)(*piVar2 + 0x10) & 3) == 0)) {
    GUI__DrawPixelsRepeat(local_50,local_30,iStack_2c,local_28);
  }
  iVar9 = iStack_2c;
  iVar15 = local_30;
  local_80 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x98));
  puVar10 = (ushort *)
            ((iVar9 - *(short *)(local_80 + 6)) * *(int *)(local_80 + 0xc) + local_80 + 0x18 +
             iVar15 * 2 + *(short *)(local_80 + 4) * -2);
  GUI_ALLOC_UnlockH(&local_80);
  local_68 = puVar10;
  if (param_6 == 0x10) {
    iVar15 = 0;
    if (0 < param_5) {
      iVar9 = local_28 << 1;
      do {
        uVar13 = local_28;
        iVar14 = local_30;
        iVar17 = local_50;
        iVar16 = iVar15 + iStack_2c;
        if ((param_8 != (byte *)0x0 && local_68 != (ushort *)0x0) &&
           (queue_frag_memcpy_thunk(local_68,param_8,iVar9), iVar17 != 0)) {
          (**(code **)(*(int *)(iVar17 + 8) + 4))(iVar17,iVar14,iVar16,uVar13);
        }
        param_8 = param_8 + param_7;
        iVar15 = iVar15 + 1;
        local_68 = (ushort *)((int)local_68 + local_5c);
      } while (iVar15 < param_5);
    }
    if (local_50 == 0) {
      return;
    }
  }
  else if (param_6 < 0x18) {
    if (param_6 == 8) {
      iVar15 = 0;
      if (0 < param_5) {
        local_6c = local_28 - 1;
        do {
          iVar9 = local_50;
          iVar17 = iVar15 + iStack_2c;
          if (param_10 == 0) {
            if ((*(byte *)(*piVar2 + 0x10) & 3) == 0) {
              queue_frag_memcpy_thunk(local_68,param_8,local_28);
            }
            else {
              puVar10 = local_68;
              pbVar11 = param_8;
              uVar13 = local_28;
              iVar14 = local_30;
              if ((*(byte *)(*piVar2 + 0x10) & 3) == 2) {
                do {
                  bVar6 = *pbVar11;
                  if (bVar6 != 0) {
                    *puVar10 = (ushort)bVar6;
                  }
                  if (bVar6 != 0 && iVar9 != 0) {
                    (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar14,iVar17);
                  }
                  puVar10 = puVar10 + 1;
                  pbVar11 = pbVar11 + 1;
                  uVar13 = uVar13 - 1;
                  iVar14 = iVar14 + 1;
                } while (uVar13 != 0);
              }
            }
          }
          else if ((*(byte *)(*piVar2 + 0x10) & 3) == 0) {
            if ((int)local_28 < 2) {
              iVar9 = 0;
            }
            else {
              if (0 < local_6c) {
                puVar10 = local_68 + -1;
                pbVar11 = param_8 + -1;
                if ((local_28 & 1) == 0) {
                  *local_68 = *(ushort *)(param_10 + (uint)*param_8 * 4);
                  puVar10 = local_68;
                  pbVar11 = param_8;
                }
                bVar6 = pbVar11[1];
                for (iVar9 = local_6c >> 1; iVar9 != 0; iVar9 = iVar9 + -1) {
                  bVar1 = pbVar11[2];
                  puVar10[1] = *(ushort *)(param_10 + (uint)bVar6 * 4);
                  bVar6 = pbVar11[3];
                  puVar10 = puVar10 + 2;
                  *puVar10 = *(ushort *)(param_10 + (uint)bVar1 * 4);
                  pbVar11 = pbVar11 + 2;
                }
              }
              iVar9 = local_28 - 1;
              if (iVar9 < 0) goto LAB_0802a4ae;
            }
            local_68[iVar9] = *(ushort *)(param_10 + (uint)param_8[iVar9] * 4);
          }
          else {
            uVar13 = local_28;
            pbVar11 = param_8;
            puVar10 = local_68;
            iVar14 = local_30;
            if ((*(byte *)(*piVar2 + 0x10) & 3) == 2) {
              do {
                if ((*pbVar11 != 0) &&
                   (*puVar10 = *(ushort *)(param_10 + (uint)*pbVar11 * 4), iVar9 != 0)) {
                  (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar14,iVar17);
                }
                uVar13 = uVar13 - 1;
                pbVar11 = pbVar11 + 1;
                puVar10 = puVar10 + 1;
                iVar14 = iVar14 + 1;
              } while (uVar13 != 0);
            }
          }
LAB_0802a4ae:
          param_8 = param_8 + param_7;
          iVar15 = iVar15 + 1;
          local_68 = (ushort *)((int)local_68 + local_5c);
        } while (iVar15 < param_5);
      }
      if (local_50 == 0) {
        return;
      }
    }
    else {
      if (param_10 == 0) {
        param_10 = DAT_0802a5d0;
      }
      local_58 = 0;
      if (0 < param_5) {
        local_40 = 4 - param_9;
        local_44 = param_9 << 1;
        local_48 = 2 - param_9;
        local_4c = param_9 << 2;
        do {
          uVar13 = local_28;
          iVar15 = local_30;
          iVar9 = local_50;
          puVar10 = local_68;
          piVar2 = DAT_0802a5cc;
          if (param_6 == 1) {
            local_64[0] = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802a5cc + 0x98));
            uVar12 = local_28;
            iVar15 = local_30;
            iVar17 = local_50;
            puVar10 = local_68;
            iVar9 = DAT_0802a5d4;
            local_7c = local_58 + iStack_2c;
            uVar7 = 8 - param_9;
            uVar13 = (uint)(*(byte *)(DAT_0802a5d4 + (uint)*param_8) >> (param_9 & 0xff));
            bVar6 = *(byte *)(*piVar2 + 0x10) & 3;
            if ((*(byte *)(*piVar2 + 0x10) & 3) == 0) {
              pbVar11 = param_8;
              while( true ) {
                if (uVar12 < uVar7) {
                  uVar7 = uVar12;
                }
                uVar12 = uVar12 - uVar7;
                puVar4 = puVar10;
                if (uVar7 < 0x80000000) {
                  if ((int)uVar7 < 2) {
                    uVar7 = 1;
                  }
                  puVar4 = puVar10 + -1;
                  if ((uVar7 & 1) != 0) {
                    uVar8 = uVar13 & 1;
                    uVar13 = uVar13 >> 1;
                    *puVar10 = *(ushort *)(param_10 + uVar8 * 4);
                    puVar4 = puVar10;
                  }
                  for (iVar15 = (int)uVar7 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                    puVar4[1] = *(ushort *)(param_10 + (uVar13 & 1) * 4);
                    puVar4 = puVar4 + 2;
                    *puVar4 = *(ushort *)(param_10 + (uVar13 >> 1 & 1) * 4);
                    uVar13 = uVar13 >> 2;
                  }
                  puVar10 = puVar10 + uVar7;
                }
                else {
                  do {
                    uVar8 = uVar13 & 1;
                    uVar13 = uVar13 >> 1;
                    puVar10 = puVar4 + 1;
                    *puVar4 = *(ushort *)(param_10 + uVar8 * 4);
                    uVar7 = uVar7 - 1;
                    puVar4 = puVar10;
                  } while (uVar7 != 0);
                }
                if (uVar12 == 0) break;
                pbVar11 = pbVar11 + 1;
                uVar7 = 8;
                uVar13 = (uint)*(byte *)(iVar9 + (uint)*pbVar11);
              }
            }
            else {
              if (bVar6 != 1) {
                if (bVar6 == 2) {
                  uVar3 = *(ushort *)(param_10 + 4);
                  pbVar11 = param_8;
                  do {
                    if (uVar12 < uVar7) {
                      uVar7 = uVar12;
                    }
                    uVar12 = uVar12 - uVar7;
                    if (iVar17 == 0) {
                      for (; uVar13 != 0; uVar13 = uVar13 >> 1) {
                        if ((uVar13 & 1) != 0) {
                          *puVar10 = uVar3;
                        }
                        uVar7 = uVar7 - 1;
                        puVar10 = puVar10 + 1;
                        if (uVar7 == 0) goto LAB_0802a60e;
                      }
                      puVar10 = puVar10 + uVar7;
                    }
                    else {
                      for (; uVar13 != 0; uVar13 = uVar13 >> 1) {
                        if ((uVar13 & 1) != 0) {
                          (*(code *)**(undefined4 **)(iVar17 + 8))(iVar17,iVar15,local_7c);
                          *puVar10 = uVar3;
                        }
                        uVar7 = uVar7 - 1;
                        puVar10 = puVar10 + 1;
                        iVar15 = iVar15 + 1;
                        if (uVar7 == 0) goto LAB_0802a60e;
                      }
                      puVar10 = puVar10 + uVar7;
                      iVar15 = iVar15 + uVar7;
                    }
LAB_0802a60e:
                    if (uVar12 == 0) goto LAB_0802a6a4;
                    pbVar11 = pbVar11 + 1;
                    uVar7 = 8;
                    uVar13 = (uint)*(byte *)(DAT_0802a9c8 + (uint)*pbVar11);
                  } while( true );
                }
                if (bVar6 != 3) goto LAB_0802a6a4;
              }
              uVar3 = (**(code **)(*(int *)(local_34 + 0x10) + 8))();
              pbVar11 = param_8;
              while( true ) {
                if (uVar12 < uVar7) {
                  uVar7 = uVar12;
                }
                uVar12 = uVar12 - uVar7;
                if (iVar17 == 0) {
                  if (uVar7 < 0x80000000) {
                    if ((int)uVar7 < 2) {
                      uVar7 = 1;
                    }
                    puVar4 = puVar10;
                    uVar8 = uVar7;
                    do {
                      if ((uVar13 & 1) != 0) {
                        *puVar4 = *puVar4 ^ uVar3;
                      }
                      uVar13 = uVar13 >> 1;
                      puVar4 = puVar4 + 1;
                      uVar8 = uVar8 - 1;
                    } while (uVar8 != 0);
                    puVar10 = puVar10 + uVar7;
                  }
                  else {
                    do {
                      if ((uVar13 & 1) != 0) {
                        *puVar10 = *puVar10 ^ uVar3;
                      }
                      uVar13 = uVar13 >> 1;
                      uVar7 = uVar7 - 1;
                      puVar10 = puVar10 + 1;
                    } while (uVar7 != 0);
                  }
                }
                else {
                  do {
                    if ((uVar13 & 1) != 0) {
                      (*(code *)**(undefined4 **)(iVar17 + 8))(iVar17,iVar15,local_7c);
                      *puVar10 = *puVar10 ^ uVar3;
                    }
                    uVar13 = uVar13 >> 1;
                    uVar7 = uVar7 - 1;
                    puVar10 = puVar10 + 1;
                    iVar15 = iVar15 + 1;
                  } while (uVar7 != 0);
                }
                if (uVar12 == 0) break;
                pbVar11 = pbVar11 + 1;
                uVar7 = 8;
                uVar13 = (uint)*(byte *)(DAT_0802a9c8 + (uint)*pbVar11);
              }
            }
LAB_0802a6a4:
            GUI_ALLOC_UnlockH(local_64);
          }
          else if (param_6 == 2) {
            local_78 = local_58 + iStack_2c;
            uVar7 = local_40 & 0xff;
            uVar13 = (uint)*param_8 << (local_44 & 0xff) & 0xff;
            bVar6 = *(byte *)(*DAT_0802a9cc + 0x10) & 3;
            uVar12 = local_28;
            pbVar11 = param_8;
            if ((*(byte *)(*DAT_0802a9cc + 0x10) & 3) == 0) {
              while( true ) {
                if ((int)uVar12 < (int)uVar7) {
                  uVar7 = uVar12 & 0xff;
                }
                uVar12 = uVar12 - uVar7;
                if (uVar7 < 2) {
                  uVar7 = 1;
                }
                puVar4 = puVar10 + -1;
                if ((uVar7 & 1) != 0) {
                  *puVar10 = *(ushort *)(param_10 + (uVar13 >> 6) * 4);
                  uVar13 = (uVar13 & 0x3f) << 2;
                  puVar4 = puVar10;
                }
                for (iVar15 = (int)uVar7 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                  puVar4[1] = *(ushort *)(param_10 + (uVar13 >> 6) * 4);
                  uVar8 = uVar13 & 0x3f;
                  uVar13 = (uVar13 & 0xf) << 4;
                  puVar4 = puVar4 + 2;
                  *puVar4 = *(ushort *)(param_10 + (uVar8 >> 4) * 4);
                }
                puVar10 = puVar10 + uVar7;
                if (uVar12 == 0) break;
                uVar7 = 4;
                pbVar11 = pbVar11 + 1;
                uVar13 = (uint)*pbVar11;
              }
            }
            else if (bVar6 == 1) {
              while( true ) {
                if ((int)uVar12 < (int)uVar7) {
                  uVar7 = uVar12 & 0xff;
                }
                uVar12 = uVar12 - uVar7;
                if (uVar7 < 2) {
                  uVar7 = 1;
                }
                uVar8 = uVar7;
                puVar4 = puVar10;
                do {
                  if ((uVar13 & 0xc0) != 0) {
                    *puVar4 = *puVar4 ^ 0xff;
                  }
                  uVar13 = (uVar13 & 0x3f) << 2;
                  uVar8 = uVar8 - 1;
                  puVar4 = puVar4 + 1;
                } while (uVar8 != 0);
                puVar10 = puVar10 + uVar7;
                if (uVar12 == 0) break;
                uVar7 = 4;
                pbVar11 = pbVar11 + 1;
                uVar13 = (uint)*pbVar11;
              }
            }
            else if (bVar6 == 2) {
              while( true ) {
                if ((int)uVar12 < (int)uVar7) {
                  uVar7 = uVar12 & 0xff;
                }
                uVar12 = uVar12 - uVar7;
                do {
                  if (((uVar13 & 0xc0) != 0) &&
                     (*puVar10 = *(ushort *)(param_10 + (uVar13 >> 6) * 4), iVar9 != 0)) {
                    (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15,local_78);
                  }
                  uVar13 = (uVar13 & 0x3f) << 2;
                  puVar10 = puVar10 + 1;
                  iVar15 = iVar15 + 1;
                  uVar7 = uVar7 - 1 & 0xff;
                } while (uVar7 != 0);
                if (uVar12 == 0) break;
                uVar7 = 4;
                pbVar11 = pbVar11 + 1;
                uVar13 = (uint)*pbVar11;
              }
            }
          }
          else if (param_6 == 4) {
            iVar17 = local_58 + iStack_2c;
            uVar8 = local_48 & 0xff;
            uVar7 = (uint)*param_8 << (local_4c & 0xff);
            uVar12 = uVar7 & 0xff;
            bVar6 = *(byte *)(*DAT_0802a9cc + 0x10) & 3;
            if ((*(byte *)(*DAT_0802a9cc + 0x10) & 3) == 0) {
              pbVar11 = param_8;
              if (param_9 != 0) {
                uVar13 = local_28 - 1;
                puVar10 = local_68 + 1;
                *local_68 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
                pbVar11 = param_8 + 1;
                uVar12 = (uint)*pbVar11;
              }
              if (1 < (int)uVar13) {
                iVar15 = (int)uVar13 >> 1;
                uVar13 = uVar13 & 1;
                if (iVar15 < 2) {
                  iVar15 = 1;
                }
                puVar4 = puVar10;
                iVar9 = iVar15;
                do {
                  pbVar11 = pbVar11 + 1;
                  iVar9 = iVar9 + -1;
                  puVar5 = puVar4 + 1;
                  *puVar4 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
                  puVar4 = puVar4 + 2;
                  *puVar5 = *(ushort *)(param_10 + (uVar12 & 0xf) * 4);
                  uVar12 = (uint)*pbVar11;
                } while (iVar9 != 0);
                puVar10 = puVar10 + iVar15 * 2;
              }
              if (uVar13 != 0) {
                *puVar10 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
              }
            }
            else {
              pbVar11 = param_8;
              if (bVar6 == 1) {
                while( true ) {
                  if ((int)uVar13 < (int)uVar8) {
                    uVar8 = uVar13 & 0xff;
                  }
                  uVar13 = uVar13 - uVar8;
                  if (uVar8 < 2) {
                    uVar8 = 1;
                  }
                  uVar7 = uVar8;
                  puVar4 = puVar10;
                  do {
                    if ((uVar12 & 0xc0) != 0) {
                      *puVar4 = *puVar4 ^ 0xff;
                    }
                    uVar12 = (uVar12 & 0xf) << 4;
                    uVar7 = uVar7 - 1;
                    puVar4 = puVar4 + 1;
                  } while (uVar7 != 0);
                  puVar10 = puVar10 + uVar8;
                  if (uVar13 == 0) break;
                  uVar8 = 2;
                  uVar12 = (uint)pbVar11[1];
                  pbVar11 = pbVar11 + 1;
                }
              }
              else if (bVar6 == 2) {
                uVar8 = param_9;
                if (param_9 != 0) {
                  if ((uVar7 & 0xf0) != 0) {
                    uVar3 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
                    uVar8 = (uint)uVar3;
                    *local_68 = uVar3;
                    if (local_50 != 0) {
                      uVar8 = (*(code *)**(undefined4 **)(local_50 + 8))(local_50,local_30,iVar17);
                    }
                  }
                  pbVar11 = param_8 + 1;
                  uVar12 = (uint)*pbVar11;
                  puVar10 = puVar10 + 1;
                  uVar13 = uVar13 - 1;
                  iVar15 = iVar15 + 1;
                }
                for (; 1 < (int)uVar13; uVar13 = uVar13 - 2) {
                  if (((uVar12 & 0xf0) != 0) &&
                     (*puVar10 = *(ushort *)(param_10 + (uVar12 >> 4) * 4), iVar9 != 0)) {
                    (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15,iVar17);
                  }
                  uVar8 = 0;
                  if ((uVar12 & 0xf) != 0) {
                    uVar3 = *(ushort *)(param_10 + (uVar12 & 0xf) * 4);
                    uVar8 = (uint)uVar3;
                    puVar10[1] = uVar3;
                    if (iVar9 != 0) {
                      uVar8 = (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15 + 1,iVar17);
                    }
                  }
                  uVar12 = (uint)pbVar11[1];
                  puVar10 = puVar10 + 2;
                  pbVar11 = pbVar11 + 1;
                  iVar15 = iVar15 + 2;
                }
                bVar18 = uVar13 == 0;
                if (!bVar18) {
                  uVar8 = uVar12 >> 4;
                  bVar18 = uVar8 == 0;
                }
                if ((!bVar18) && (*puVar10 = *(ushort *)(param_10 + uVar8 * 4), iVar9 != 0)) {
                  (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15,iVar17);
                }
              }
            }
          }
          param_8 = param_8 + param_7;
          local_68 = (ushort *)(local_5c + (int)local_68);
          local_58 = local_58 + 1;
        } while (local_58 < param_5);
      }
      if (local_50 == 0) {
        return;
      }
    }
  }
  else {
    iVar15 = 0;
    if (0 < param_5) {
      do {
        uVar13 = local_28;
        iVar14 = local_30;
        iVar17 = local_34;
        iVar9 = local_50;
        puVar10 = local_68;
        iVar16 = iVar15 + iStack_2c;
        if (param_8 != (byte *)0x0 && local_68 != (ushort *)0x0) {
          pbVar11 = param_8;
          if (local_50 != 0) {
            (**(code **)(*(int *)(local_50 + 8) + 4))(local_50,local_30,iVar16,local_28);
          }
          do {
            uVar3 = (*(code *)**(undefined4 **)(iVar17 + 0x10))(*(undefined4 *)pbVar11);
            *puVar10 = uVar3;
            if (iVar9 != 0) {
              (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar14,iVar16);
            }
            pbVar11 = pbVar11 + 4;
            puVar10 = puVar10 + 1;
            uVar13 = uVar13 - 1;
            iVar14 = iVar14 + 1;
          } while (uVar13 != 0);
        }
        param_8 = param_8 + param_7;
        iVar15 = iVar15 + 1;
        local_68 = (ushort *)((int)local_68 + local_5c);
      } while (iVar15 < param_5);
    }
    if (local_50 == 0) {
      return;
    }
  }
  GUI_ALLOC_UnlockH(&local_50);
  return;
}

