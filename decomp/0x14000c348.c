
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_14000c348(longlong param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  uint *puVar10;
  byte bVar11;
  uint uVar12;
  int *piVar13;
  int *piVar14;
  int iVar15;
  undefined1 auStackY_168 [32];
  int *local_108;
  uint local_100;
  int *local_f8;
  ulonglong local_f0;
  longlong local_e8;
  uint *local_e0;
  ulonglong local_d8;
  uint local_d0;
  undefined4 uStack_cc;
  ulonglong local_c8;
  longlong local_c0;
  undefined8 *local_b8;
  undefined8 local_b0;
  undefined1 local_a8 [16];
  undefined1 local_98 [16];
  undefined4 local_88 [2];
  longlong local_80;
  undefined1 *local_78;
  undefined4 local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined1 local_58 [8];
  uint *local_50;
  undefined8 local_40;
  undefined8 uStack_38;
  ulonglong local_30;
  
  local_30 = DAT_1400191d0 ^ (ulonglong)auStackY_168;
  piVar13 = (int *)0x0;
  local_f8 = (int *)0x0;
  local_b8 = (undefined8 *)0x0;
  local_e8 = 0;
  local_108 = (int *)0x0;
  local_100 = 0;
  local_b0 = 0xfffffffffffe7960;
  local_40 = 0;
  uStack_38 = 0;
  if ((*(uint *)(param_1 + 0xf78) & 1) != 0) {
    FUN_140002398(param_1);
    uVar5 = FUN_14000ed00(&local_c8,(longlong *)&local_f8,4);
    if ((int)uVar5 < 0) {
      iVar15 = 0x5c;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
        iVar15 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar15);
LAB_14000c4a3:
      uVar5 = 0xffffffff;
      FUN_140001d50(1);
    }
    else {
      uVar5 = FUN_14000ed00((undefined8 *)&local_d0,(longlong *)&local_b8,0x40);
      if ((int)uVar5 < 0) {
        iVar15 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
          iVar15 = 0x2f;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar15);
        goto LAB_14000c4a3;
      }
      uVar6 = FUN_14000f3a0(param_1,0x101004fe00,CONCAT44(uStack_cc,local_d0),0x40,0,10000);
      if ((int)uVar6 < 0) {
        iVar15 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
          iVar15 = 0x2f;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar15);
        goto LAB_14000c4a3;
      }
      uVar5 = local_b8[1];
      *(undefined8 *)(param_1 + 0xe8) = *local_b8;
      *(undefined8 *)(param_1 + 0xf0) = uVar5;
      uVar5 = local_b8[3];
      *(undefined8 *)(param_1 + 0xf8) = local_b8[2];
      *(undefined8 *)(param_1 + 0x100) = uVar5;
      uVar5 = local_b8[5];
      *(undefined8 *)(param_1 + 0x108) = local_b8[4];
      *(undefined8 *)(param_1 + 0x110) = uVar5;
      uVar5 = local_b8[7];
      *(undefined8 *)(param_1 + 0x118) = local_b8[6];
      *(undefined8 *)(param_1 + 0x120) = uVar5;
      if ((short)*(undefined4 *)local_b8 == -0x3503) {
        *(ushort *)(param_1 + 0xfd4) = ((ushort)(*(uint *)(param_1 + 0xf4) >> 0xc) & 0xfff) * 2;
        local_c0 = FUN_140002740(*(undefined8 *)(param_1 + 8));
        if (local_c0 == 0) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f);
            if (pcVar4 != (char *)0x0) {
              iVar15 = 0x2f;
              goto LAB_14000c6d0;
            }
          }
          else {
            iVar15 = 0x5c;
LAB_14000c6d0:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                    ,iVar15);
          }
          FUN_140001d50(1);
LAB_14000c6ff:
          uVar5 = 0xffffffff;
          piVar13 = local_108;
        }
        else {
          do {
            uVar6 = FUN_14000f3a0(param_1,0x101004fffc,local_c8,4,0,1000);
            iVar15 = 0x5c;
            iVar8 = 0x2f;
            if ((int)uVar6 < 0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if ((pcVar4 != (char *)0x0) ||
                 (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x2f), iVar15 = iVar8, pcVar4 != (char *)0x0)) {
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        ,iVar15);
              }
              goto LAB_14000e04c;
            }
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) {
                iVar2 = 0x2f;
                goto LAB_14000c770;
              }
            }
            else {
              iVar2 = 0x5c;
LAB_14000c770:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar2);
            }
            piVar14 = local_f8;
            FUN_140001d50(5);
            if (*piVar14 != 0xfeea) break;
            KeDelayExecutionThread(0,0,&local_b0);
            uVar12 = (int)piVar13 + 1;
            piVar13 = (int *)(ulonglong)uVar12;
          } while (uVar12 < 0x32);
          if (*local_f8 == 0xfeeb) {
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) {
                iVar2 = 0x2f;
                goto LAB_14000c814;
              }
            }
            else {
              iVar2 = 0x5c;
LAB_14000c814:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar2);
            }
            FUN_140001d50(5);
            RtlInitUnicodeString(local_98,L"config.bin");
            local_80 = local_c0;
            local_78 = local_98;
            local_88[0] = 0x30;
            local_70 = 0x240;
            local_68 = 0;
            uStack_60 = 0;
            iVar2 = ZwCreateFile(&local_e8,0x12019f,local_88,local_a8);
            if (iVar2 < 0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                iVar15 = 0x2f;
              }
              else {
                iVar15 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar15);
            }
            else {
              iVar2 = ZwQueryInformationFile(local_e8,local_a8,local_58,0x18);
              puVar9 = local_50;
              if (iVar2 < 0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x5c);
                if (pcVar4 == (char *)0x0) {
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x2f);
                  if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                  iVar15 = 0x2f;
                }
                else {
                  iVar15 = 0x5c;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        ,iVar15);
              }
              else {
                iVar2 = (int)local_50;
                local_e0 = local_50;
                uVar5 = FUN_14000ed00(&local_f0,(longlong *)&local_108,iVar2);
                piVar13 = local_108;
                if (-1 < (int)uVar5) {
                  iVar3 = ZwReadFile(local_e8,0,0,0);
                  if (iVar3 < 0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                      iVar15 = 0x2f;
                    }
                    else {
                      iVar15 = 0x5c;
                    }
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar15);
                    goto LAB_14000c4a3;
                  }
                  if (*piVar13 != 0xcacc) {
                    iVar2 = FUN_14000bd88(piVar13,iVar2);
                    piVar14 = local_108;
                    if (iVar2 == 0) {
                      uVar12 = (uint)*(ushort *)(local_108 + 0xc);
                      *(uint *)(param_1 + 0xfc0) = uVar12;
                      piVar13 = local_108;
                      if (2 < uVar12) {
                        if (uVar12 == 3) {
                          piVar13 = piVar14;
                          if ((uint *)0x100 < local_e0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if (pcVar4 == (char *)0x0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f);
                              if (pcVar4 != (char *)0x0) {
                                iVar2 = 0x2f;
                                goto LAB_14000cec3;
                              }
                            }
                            else {
                              iVar2 = 0x5c;
LAB_14000cec3:
                              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                      ,iVar2);
                            }
                            FUN_140001d50(2);
                            local_e0 = (uint *)0x100;
                            piVar14 = local_108;
                          }
                        }
                        else {
                          uVar12 = 0;
                          uVar7 = (int)local_e0 - 4;
                          local_d0 = uVar7 >> 6;
                          uVar6 = local_d8 >> 0x20;
                          local_d8 = local_d8 & 0xffffffff00000000;
                          if (uVar7 >> 6 != 0) {
                            do {
                              piVar13 = local_108 + (ulonglong)uVar12 * 0x10;
                              if (*(short *)((longlong)piVar13 + 0x2a) == *(short *)(param_1 + 0xee)
                                 ) break;
                              uVar12 = uVar12 + 1;
                            } while (uVar12 < local_d0);
                            local_d8 = CONCAT44((int)uVar6,uVar12);
                          }
                          local_40 = *(undefined8 *)(piVar13 + 6);
                          uStack_38 = *(undefined8 *)(piVar13 + 8);
                          uVar12 = piVar13[10];
                          if (*(uint *)(param_1 + 0xfdc) < 4) {
                            uVar12 = uVar12 & 0xfffffff0 | *(uint *)(param_1 + 0xfdc);
                            piVar13[10] = uVar12;
                          }
                          local_e0 = (uint *)0x40;
                          local_f0 = (longlong)piVar13 + (local_f0 - (longlong)local_108);
                          *(ushort *)(param_1 + 0xfd4) =
                               (ushort)((uint)*(undefined4 *)
                                               ((longlong)&local_40 + (ulonglong)(uVar12 & 0xf) * 4)
                                       >> 0x15) * 2;
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          if (pcVar4 == (char *)0x0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x2f);
                            if (pcVar4 != (char *)0x0) {
                              iVar2 = 0x2f;
                              goto LAB_14000cfd4;
                            }
                          }
                          else {
                            iVar2 = 0x5c;
LAB_14000cfd4:
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar2);
                          }
                          FUN_140001d50(3);
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          if (pcVar4 == (char *)0x0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x2f);
                            if (pcVar4 != (char *)0x0) {
                              iVar2 = 0x2f;
                              goto LAB_14000d046;
                            }
                          }
                          else {
                            iVar2 = 0x5c;
LAB_14000d046:
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar2);
                          }
                          FUN_140001d50(3);
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          if (pcVar4 == (char *)0x0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x2f);
                            if (pcVar4 != (char *)0x0) {
                              iVar2 = 0x2f;
                              goto LAB_14000d0be;
                            }
                          }
                          else {
                            iVar2 = 0x5c;
LAB_14000d0be:
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar2);
                          }
                          FUN_140001d50(3);
                        }
                        *(int *)(param_1 + 0xfc4) = piVar13[0xd];
                        piVar13 = piVar14;
                      }
                      uVar6 = FUN_14000f3a0(param_1,0x101004fd00,local_f0,(uint)local_e0,1,1000);
                      if ((int)uVar6 < 0) {
                        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                         ,0x5c);
                        if (pcVar4 == (char *)0x0) {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x2f);
                          if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                          iVar15 = 0x2f;
                        }
                        else {
                          iVar15 = 0x5c;
                        }
                        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                ,iVar15);
                        goto LAB_14000c4a3;
                      }
                      goto LAB_14000cdd6;
                    }
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 != (char *)0x0) {
                        iVar15 = 0x2f;
                        goto LAB_14000ce4e;
                      }
                    }
                    else {
                      iVar15 = 0x5c;
LAB_14000ce4e:
                      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                              ,iVar15);
                    }
                    goto LAB_14000cb1e;
                  }
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x5c);
                  if (pcVar4 == (char *)0x0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x2f);
                    if (pcVar4 != (char *)0x0) {
                      iVar3 = 0x2f;
                      goto LAB_14000ca91;
                    }
                  }
                  else {
                    iVar3 = 0x5c;
LAB_14000ca91:
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar3);
                  }
                  FUN_140001d50(3);
                  iVar2 = FUN_14000bdb8((longlong)puVar9 + -1 + (longlong)piVar13,iVar2 + -4);
                  piVar14 = local_108;
                  if (iVar2 != 0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 == (char *)0x0) goto LAB_14000cb1e;
                      iVar15 = 0x2f;
                    }
                    else {
                      iVar15 = 0x5c;
                    }
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar15);
                    goto LAB_14000cb1e;
                  }
                  puVar9 = (uint *)((ulonglong)(uint)local_108[2] + (longlong)local_108);
                  uVar12 = 0;
                  local_e0 = (uint *)(local_108 + 2);
                  do {
                    puVar10 = local_e0;
                    local_e0 = puVar10;
                    if ((*(short *)((longlong)puVar10 + 0x3a) == *(short *)(param_1 + 0xee)) ||
                       (*puVar9 == 0xffffffff)) break;
                    local_e0 = (uint *)((ulonglong)*puVar9 + (longlong)local_108);
                    uVar12 = uVar12 + 1;
                    puVar9 = (uint *)((ulonglong)*local_e0 + (longlong)local_108);
                  } while (uVar12 < 100);
                  *(uint *)(param_1 + 0xfc0) = (uint)(ushort)puVar10[0x10];
                  *(uint *)(param_1 + 0xfc4) = puVar10[0x11];
                  local_100 = puVar10[0xe];
                  local_40 = *(undefined8 *)(puVar10 + 10);
                  uStack_38 = *(undefined8 *)(puVar10 + 0xc);
                  if (*(uint *)(param_1 + 0xfdc) < 4) {
                    local_100 = local_100 & 0xfffffff0 | *(uint *)(param_1 + 0xfdc);
                  }
                  *(ushort *)(param_1 + 0xfd4) =
                       (ushort)((uint)*(undefined4 *)
                                       ((longlong)&local_40 + (ulonglong)(local_100 & 0xf) * 4) >>
                               0x15) * 2;
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x5c);
                  if (pcVar4 == (char *)0x0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x2f);
                    if (pcVar4 != (char *)0x0) {
                      iVar2 = 0x2f;
                      goto LAB_14000cc13;
                    }
                  }
                  else {
                    iVar2 = 0x5c;
LAB_14000cc13:
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar2);
                  }
                  FUN_140001d50(3);
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x5c);
                  if (pcVar4 == (char *)0x0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x2f);
                    if (pcVar4 != (char *)0x0) {
                      iVar2 = 0x2f;
                      goto LAB_14000cc8c;
                    }
                  }
                  else {
                    iVar2 = 0x5c;
LAB_14000cc8c:
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar2);
                  }
                  FUN_140001d50(3);
                  local_d8 = local_f0 - (longlong)piVar14;
                  uVar6 = FUN_14000f3a0(param_1,*(ulonglong *)(local_e0 + 2),
                                        (longlong)local_e0 + local_d8 + 0x10,local_e0[1],1,1000);
                  if ((int)uVar6 < 0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    piVar13 = piVar14;
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                      iVar15 = 0x2f;
                    }
                    else {
                      iVar15 = 0x5c;
                    }
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar15);
                    goto LAB_14000c4a3;
                  }
                  uVar6 = FUN_14000f3a0(param_1,*(ulonglong *)(puVar9 + 2),
                                        local_d8 + 0x10 + (longlong)puVar9,puVar9[1],1,1000);
                  piVar13 = local_108;
                  if ((int)uVar6 < 0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                      iVar15 = 0x2f;
                    }
                    else {
                      iVar15 = 0x5c;
                    }
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar15);
                    goto LAB_14000e04c;
                  }
LAB_14000cdd6:
                  ZwClose(local_e8);
                  local_e8 = 0;
                  MmFreeContiguousMemory(piVar13);
                  piVar13 = (int *)0x0;
                  local_108 = (int *)0x0;
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x5c);
                  if (pcVar4 == (char *)0x0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x2f);
                    if (pcVar4 != (char *)0x0) {
                      iVar2 = 0x2f;
                      goto LAB_14000d19f;
                    }
                  }
                  else {
                    iVar2 = 0x5c;
LAB_14000d19f:
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar2);
                  }
                  FUN_140001d50(5);
                  RtlInitUnicodeString(local_98,L"firmware.bin");
                  local_80 = local_c0;
                  local_78 = local_98;
                  local_88[0] = 0x30;
                  local_70 = 0x240;
                  local_68 = 0;
                  uStack_60 = 0;
                  iVar2 = ZwCreateFile(&local_e8,0x12019f,local_88,local_a8);
                  if (iVar2 < 0) {
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    piVar13 = (int *)0x0;
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                      iVar15 = 0x2f;
                    }
                    else {
                      iVar15 = 0x5c;
                    }
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar15);
                  }
                  else {
                    iVar2 = ZwQueryInformationFile(local_e8,local_a8,local_58,0x18);
                    if (-1 < iVar2) {
                      uVar12 = (uint)local_50;
                      uVar5 = FUN_14000ed00(&local_f0,(longlong *)&local_108,uVar12);
                      piVar13 = local_108;
                      if ((int)uVar5 < 0) {
                        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                         ,0x5c);
                        if (pcVar4 == (char *)0x0) {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x2f);
                          if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                          iVar15 = 0x2f;
                        }
                        else {
                          iVar15 = 0x5c;
                        }
                        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                ,iVar15);
                        goto LAB_14000e04c;
                      }
                      iVar2 = ZwReadFile(local_e8,0,0,0);
                      if (iVar2 < 0) {
                        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                         ,0x5c);
                        if (pcVar4 == (char *)0x0) {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x2f);
                          if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                          iVar15 = 0x2f;
                        }
                        else {
                          iVar15 = 0x5c;
                        }
                        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                ,iVar15);
                        goto LAB_14000c4a3;
                      }
                      if (*piVar13 == 0xcacc) {
                        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                         ,0x5c);
                        if (pcVar4 == (char *)0x0) {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x2f);
                          if (pcVar4 != (char *)0x0) {
                            iVar2 = 0x2f;
                            goto LAB_14000d41e;
                          }
                        }
                        else {
                          iVar2 = 0x5c;
LAB_14000d41e:
                          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                  ,iVar2);
                        }
                        FUN_140001d50(3);
                        if ((uint)piVar13[4] < 0x10001) {
                          iVar2 = FUN_14000bdb8((longlong)local_50 + -1 + (longlong)piVar13,
                                                uVar12 - 4);
                          if (iVar2 == 0) {
                            piVar13[5] = local_100 & 0xf;
                            uVar6 = FUN_14000f3a0(param_1,0x10100410c0,local_f0,piVar13[3],1,1000);
                            if ((int)uVar6 < 0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x5c);
                              if (pcVar4 == (char *)0x0) {
                                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x2f);
                                if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                                iVar15 = 0x2f;
                              }
                              else {
                                iVar15 = 0x5c;
                              }
                              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                      ,iVar15);
                              goto LAB_14000c4a3;
                            }
                            local_d8 = local_d8 & 0xffffffff00000000;
                            puVar9 = (uint *)((ulonglong)(uint)piVar13[3] + (longlong)local_108);
                            puVar10 = (uint *)((ulonglong)*puVar9 + (longlong)local_108);
                            local_c0 = local_f0 - (longlong)local_108;
                            do {
                              piVar13 = local_108;
                              uVar6 = FUN_14000f3a0(param_1,*(ulonglong *)(puVar9 + 2),
                                                    local_c0 + 0x10 + (longlong)puVar9,puVar9[1],1,
                                                    100000);
                              if ((int)uVar6 < 0) {
                                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x5c);
                                if (pcVar4 == (char *)0x0) {
                                  pcVar4 = strrchr(
                                                  "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                  ,0x2f);
                                  if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                                  iVar15 = 0x2f;
                                }
                                else {
                                  iVar15 = 0x5c;
                                }
                                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                        ,iVar15);
                                goto LAB_14000c4a3;
                              }
                              uVar6 = FUN_14000f3a0(param_1,*(ulonglong *)(puVar10 + 2),
                                                    local_c0 + 0x10 + (longlong)puVar10,puVar10[1],1
                                                    ,1000);
                              if ((int)uVar6 < 0) {
                                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x5c);
                                if (pcVar4 == (char *)0x0) {
                                  pcVar4 = strrchr(
                                                  "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                  ,0x2f);
                                  if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                                  iVar15 = 0x2f;
                                }
                                else {
                                  iVar15 = 0x5c;
                                }
                                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                        ,iVar15);
                                goto LAB_14000e04c;
                              }
                              piVar13 = local_108;
                              if (*puVar10 == 0xffffffff) break;
                              puVar9 = (uint *)((ulonglong)*puVar10 + (longlong)local_108);
                              uVar12 = (int)local_d8 + 1;
                              local_d8 = CONCAT44(local_d8._4_4_,uVar12);
                              puVar10 = (uint *)((ulonglong)*puVar9 + (longlong)local_108);
                            } while (uVar12 < 100);
                            goto LAB_14000d630;
                          }
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          if (pcVar4 == (char *)0x0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x2f);
                            if (pcVar4 == (char *)0x0) goto LAB_14000cb1e;
                            iVar15 = 0x2f;
                          }
                          else {
                            iVar15 = 0x5c;
                          }
                          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                  ,iVar15);
                        }
                        else {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          if (pcVar4 == (char *)0x0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x2f);
                            if (pcVar4 == (char *)0x0) goto LAB_14000cb1e;
                            iVar15 = 0x2f;
                          }
                          else {
                            iVar15 = 0x5c;
                          }
                          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                  ,iVar15);
                        }
                      }
                      else if (local_50 < (uint *)0x10001) {
                        local_d0 = FUN_14000bd88(piVar13,uVar12);
                        if (local_d0 == 0) {
                          uVar6 = FUN_14000f3a0(param_1,0x1010100000,local_f0,uVar12,1,100000);
                          if ((int)uVar6 < 0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if (pcVar4 == (char *)0x0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f);
                              if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                              iVar15 = 0x2f;
                            }
                            else {
                              iVar15 = 0x5c;
                            }
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar15);
                            goto LAB_14000c4a3;
                          }
LAB_14000d630:
                          *local_f8 = 0xbeef;
                          uVar6 = FUN_14000f3a0(param_1,0x101004fffc,local_c8,4,1,1000);
                          if ((int)uVar6 < 0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if (pcVar4 == (char *)0x0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f);
                              if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                              iVar15 = 0x2f;
                            }
                            else {
                              iVar15 = 0x5c;
                            }
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar15);
                            goto LAB_14000c4a3;
                          }
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          if (pcVar4 == (char *)0x0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x2f);
                            if (pcVar4 != (char *)0x0) {
                              iVar2 = 0x2f;
                              goto LAB_14000d89e;
                            }
                          }
                          else {
                            iVar2 = 0x5c;
LAB_14000d89e:
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar2);
                          }
                          FUN_140001d50(5);
                          bVar11 = 0;
                          do {
                            KeDelayExecutionThread(0,0,&local_b0);
                            uVar6 = FUN_14000f3a0(param_1,0x101004fffc,local_c8,4,0,1000);
                            if ((int)uVar6 < 0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x5c);
                              if (pcVar4 == (char *)0x0) {
                                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x2f);
                                if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                                iVar15 = 0x2f;
                              }
                              else {
                                iVar15 = 0x5c;
                              }
                              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                      ,iVar15);
                              goto LAB_14000e04c;
                            }
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if (pcVar4 == (char *)0x0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f);
                              if (pcVar4 != (char *)0x0) {
                                iVar2 = 0x2f;
                                goto LAB_14000d93a;
                              }
                            }
                            else {
                              iVar2 = 0x5c;
LAB_14000d93a:
                              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                      ,iVar2);
                            }
                            piVar13 = local_f8;
                            FUN_140001d50(5);
                            if (*piVar13 == 0xabcd) {
                              if (bVar11 < 100) {
                                uVar5 = 0;
                                piVar13 = local_108;
                                if (*(char *)(param_1 + 0xf68) == '\0') goto LAB_14000e066;
                                if (*(int *)(param_1 + 0xf58) != 0) {
                                  pcVar4 = strrchr(
                                                  "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                  ,0x5c);
                                  if (pcVar4 == (char *)0x0) {
                                    pcVar4 = strrchr(
                                                  "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                  ,0x2f);
                                    if (pcVar4 != (char *)0x0) {
                                      iVar15 = 0x2f;
                                      goto LAB_14000dc59;
                                    }
                                  }
                                  else {
                                    iVar15 = 0x5c;
LAB_14000dc59:
                                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                            ,iVar15);
                                  }
                                  FUN_140001d50(3);
                                  piVar13 = local_108;
                                  goto LAB_14000e066;
                                }
                                *(undefined1 *)(param_1 + 0x10d4) = 0;
                                FUN_140011880((longlong *)(param_1 + 0x1090),0,(undefined1 *)0x44);
                                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x5c);
                                if (pcVar4 == (char *)0x0) {
                                  pcVar4 = strrchr(
                                                  "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                  ,0x2f);
                                  if (pcVar4 != (char *)0x0) {
                                    iVar15 = 0x2f;
                                    goto LAB_14000dc01;
                                  }
                                }
                                else {
                                  iVar15 = 0x5c;
LAB_14000dc01:
                                  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                          ,iVar15);
                                }
                                uVar12 = 3;
                                goto LAB_14000c654;
                              }
                              break;
                            }
                            bVar11 = bVar11 + 1;
                          } while (bVar11 < 100);
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x5c);
                          iVar2 = iVar15;
                          if ((pcVar4 != (char *)0x0) ||
                             (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f), iVar2 = iVar8, pcVar4 != (char *)0x0)) {
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar2);
                          }
                          FUN_140001d50(1);
                          uVar6 = FUN_14000f3a0(param_1,0x1010026000,local_c8,4,0,1000);
                          if ((int)uVar6 < 0) {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if (pcVar4 == (char *)0x0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f);
                              if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                              iVar15 = 0x2f;
                            }
                            else {
                              iVar15 = 0x5c;
                            }
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar15);
                          }
                          else {
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if ((pcVar4 != (char *)0x0) ||
                               (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x2f), iVar15 = iVar8, pcVar4 != (char *)0x0)) {
                              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                      ,iVar15);
                            }
                            FUN_140001d50(1);
                            uVar6 = FUN_14000f3a0(param_1,0x101004ffd4,local_c8,4,0,1000);
                            if (-1 < (int)uVar6) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x5c);
                              if (pcVar4 == (char *)0x0) {
                                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                                 ,0x2f);
                                if (pcVar4 == (char *)0x0) goto LAB_14000db86;
                                iVar15 = 0x2f;
                              }
                              else {
                                iVar15 = 0x5c;
                              }
                              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                      ,iVar15);
                              goto LAB_14000db86;
                            }
                            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                             ,0x5c);
                            if (pcVar4 == (char *)0x0) {
                              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                               ,0x2f);
                              if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                              iVar15 = 0x2f;
                            }
                            else {
                              iVar15 = 0x5c;
                            }
                            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                    ,iVar15);
                          }
                          goto LAB_14000e04c;
                        }
                        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                         ,0x5c);
                        if (pcVar4 == (char *)0x0) {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x2f);
                          if (pcVar4 == (char *)0x0) goto LAB_14000cb1e;
                          iVar15 = 0x2f;
                        }
                        else {
                          iVar15 = 0x5c;
                        }
                        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                ,iVar15);
                      }
                      else {
                        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                         ,0x5c);
                        if (pcVar4 == (char *)0x0) {
                          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                           ,0x2f);
                          if (pcVar4 == (char *)0x0) goto LAB_14000cb1e;
                          iVar15 = 0x2f;
                        }
                        else {
                          iVar15 = 0x5c;
                        }
                        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                ,iVar15);
                      }
LAB_14000cb1e:
                      FUN_140001d50(1);
                      uVar5 = 0xffffffff;
                      goto LAB_14000e066;
                    }
                    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                     ,0x5c);
                    if (pcVar4 == (char *)0x0) {
                      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                       ,0x2f);
                      if (pcVar4 == (char *)0x0) goto LAB_14000c4a3;
                      iVar15 = 0x2f;
                    }
                    else {
                      iVar15 = 0x5c;
                    }
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                            ,iVar15);
                  }
                  goto LAB_14000c4a3;
                }
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x5c);
                if (pcVar4 == (char *)0x0) {
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x2f);
                  if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                  iVar15 = 0x2f;
                }
                else {
                  iVar15 = 0x5c;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        ,iVar15);
              }
            }
LAB_14000e04c:
            uVar5 = 0xffffffff;
            FUN_140001d50(1);
            piVar13 = local_108;
          }
          else {
            if (*local_f8 != 0xabcd) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x2f);
                if (pcVar4 != (char *)0x0) {
                  iVar15 = 0x2f;
                  goto LAB_14000dfee;
                }
              }
              else {
                iVar15 = 0x5c;
LAB_14000dfee:
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        ,iVar15);
              }
LAB_14000db86:
              FUN_140001d50(1);
              goto LAB_14000c6ff;
            }
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) {
                iVar2 = 0x2f;
                goto LAB_14000dd13;
              }
            }
            else {
              iVar2 = 0x5c;
LAB_14000dd13:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar2);
            }
            FUN_140001d50(5);
            uVar5 = FUN_14000ed00(&local_f0,(longlong *)&local_108,0x40);
            if ((int)uVar5 < 0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                iVar15 = 0x2f;
              }
              else {
                iVar15 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar15);
              goto LAB_14000e04c;
            }
            uVar6 = FUN_14000f3a0(param_1,0x101004fd00,local_f0,0x40,0,1000);
            piVar13 = local_108;
            if ((int)uVar6 < 0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14000e04c;
                iVar15 = 0x2f;
              }
              else {
                iVar15 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar15);
              goto LAB_14000e04c;
            }
            uVar1 = *(ushort *)(local_108 + 0xc);
            *(uint *)(param_1 + 0xfc0) = (uint)uVar1;
            if (2 < uVar1) {
              local_40 = *(undefined8 *)(local_108 + 6);
              uStack_38 = *(undefined8 *)(local_108 + 8);
              *(ushort *)(param_1 + 0xfd4) =
                   (ushort)((uint)*(undefined4 *)
                                   ((longlong)&local_40 + (ulonglong)(local_108[10] & 0xf) * 4) >>
                           0x15) * 2;
              *(int *)(param_1 + 0xfc4) = local_108[0xd];
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if ((pcVar4 != (char *)0x0) ||
                 (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                   ,0x2f), iVar15 = iVar8, pcVar4 != (char *)0x0)) {
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        ,iVar15);
              }
              FUN_140001d50(3);
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                                 ,0x2f);
                if (pcVar4 != (char *)0x0) {
                  iVar15 = 0x2f;
                  goto LAB_14000df1a;
                }
              }
              else {
                iVar15 = 0x5c;
LAB_14000df1a:
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        ,iVar15);
              }
              FUN_140001d50(3);
            }
            MmFreeContiguousMemory(piVar13);
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) {
                iVar15 = 0x2f;
                goto LAB_14000df99;
              }
            }
            else {
              iVar15 = 0x5c;
LAB_14000df99:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                      ,iVar15);
            }
            FUN_140001d50(3);
            uVar5 = 0;
            piVar13 = (int *)0x0;
          }
        }
      }
      else {
        iVar15 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar4 != (char *)0x0) {
            iVar15 = 0x2f;
            goto LAB_14000c628;
          }
        }
        else {
LAB_14000c628:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,iVar15);
        }
        uVar12 = 2;
LAB_14000c654:
        uVar5 = 0;
        FUN_140001d50(uVar12);
        piVar13 = local_108;
      }
    }
LAB_14000e066:
    if (local_f8 != (int *)0x0) {
      MmFreeContiguousMemory(local_f8);
    }
    if (local_b8 != (undefined8 *)0x0) {
      MmFreeContiguousMemory();
    }
    goto LAB_14000e088;
  }
  iVar15 = 0x5c;
  uVar5 = 0xffffffff;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) {
      iVar15 = 0x2f;
      goto LAB_14000c3ee;
    }
  }
  else {
LAB_14000c3ee:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar15);
  }
  FUN_140001d50(1);
LAB_14000e088:
  if (local_e8 != 0) {
    ZwClose();
  }
  if (piVar13 != (int *)0x0) {
    MmFreeContiguousMemory(piVar13);
  }
  return uVar5;
}


