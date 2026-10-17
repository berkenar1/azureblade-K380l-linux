
/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_14001dab0(ulonglong param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4,
                  uint param_5)

{
  byte bVar1;
  uint uVar2;
  longlong lVar3;
  char *pcVar4;
  undefined8 uVar5;
  char cVar6;
  int iVar7;
  ulonglong uVar8;
  undefined1 auStack_238 [32];
  char *local_218;
  ulonglong local_210;
  ulonglong local_208;
  undefined8 local_200;
  undefined4 local_1f8;
  uint local_1f0;
  uint local_1e8;
  longlong *local_1d8;
  longlong *local_1d0;
  ulonglong local_1c8;
  longlong local_1c0;
  longlong lStack_1b8;
  int local_1b0;
  int iStack_1ac;
  int iStack_1a8;
  int iStack_1a4;
  longlong local_1a0;
  longlong local_198;
  longlong lStack_190;
  int local_188;
  int iStack_184;
  int iStack_180;
  int iStack_17c;
  longlong local_178;
  longlong local_168;
  longlong lStack_160;
  longlong local_158;
  longlong lStack_150;
  int local_148;
  int iStack_144;
  int iStack_140;
  int iStack_13c;
  int local_138;
  int iStack_134;
  int iStack_130;
  int iStack_12c;
  longlong local_128;
  longlong lStack_120;
  longlong local_118;
  longlong lStack_110;
  int local_108;
  int iStack_104;
  int iStack_100;
  int iStack_fc;
  int local_f8;
  int iStack_f4;
  int iStack_f0;
  int iStack_ec;
  longlong local_e8;
  longlong lStack_e0;
  longlong local_d8;
  longlong lStack_d0;
  longlong local_c8;
  longlong lStack_c0;
  longlong local_b8;
  longlong lStack_b0;
  longlong local_a8;
  longlong lStack_a0;
  int local_98;
  int iStack_94;
  int iStack_90;
  int iStack_8c;
  longlong local_88;
  longlong lStack_80;
  int iStack_78;
  int iStack_74;
  int iStack_70;
  int iStack_6c;
  longlong lStack_68;
  ulonglong local_58;
  
  local_58 = DAT_1400191d0 ^ (ulonglong)auStack_238;
  local_1d8 = (longlong *)0x0;
  local_1d0 = (longlong *)0x0;
  local_1c8 = param_1;
  uVar5 = (**(code **)(DAT_14001a9d8 + 0x4e8))(DAT_14001a9e0,param_1);
  lVar3 = (**(code **)(DAT_14001a9d8 + 0x650))(DAT_14001a9e0,uVar5,PTR_DAT_140019018);
  iVar7 = 0x5c;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if ((pcVar4 != (char *)0x0) ||
     (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                       ,0x2f), iVar7 = 0x2f, pcVar4 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
            ,iVar7);
  }
  bVar1 = KeGetCurrentIrql();
  local_1e8 = (uint)bVar1;
  local_1f0 = param_5;
  local_1f8 = (undefined4)param_4;
  local_200 = CONCAT44(local_200._4_4_,(int)param_3);
  local_210 = local_1c8;
  local_218 = 
  " Queue 0x%p, Request 0x%p OutputBufferLength %d InputBufferLength %d IoControlCode 0x%x IRQL 0x%x\n"
  ;
  local_208 = param_2;
  FUN_140001d50(5);
  if (((param_5 == 0x22e454) || (param_5 == 0x22e450)) || (param_5 == 0x226400)) {
    cVar6 = '\x01';
  }
  else {
    cVar6 = '\0';
  }
  uVar2 = FUN_1400013f8(lVar3,0,param_2,cVar6);
  if ((int)uVar2 < 0) {
    iVar7 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      iVar7 = 0x2f;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                       ,0x2f);
      if (pcVar4 != (char *)0x0) goto LAB_14001dc45;
    }
    else {
LAB_14001dc45:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
              ,iVar7);
    }
    local_210 = CONCAT44(local_210._4_4_,uVar2);
    local_218 = " error RppUpgradeSidByProcessId %d\n";
    FUN_140001d50(1);
  }
  else {
    uVar8 = param_4;
    if (param_5 < 0x22e43d) {
      if (param_5 == 0x22e43c) {
        if (param_4 < 0x40) {
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 == (char *)0x0) goto LAB_14001ea8c;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
          goto LAB_14001ea8c;
        }
        local_218 = (char *)0x0;
        iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
        if (-1 < iVar7) {
          uVar2 = FUN_140021938(lVar3,param_2,0,(longlong)local_1d8);
          param_3 = param_4;
          goto LAB_14001eb97;
        }
        iVar7 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                ,iVar7);
LAB_14001eb39:
        local_218 = " error WdfRequestRetrieveInputBuffer\n";
LAB_14001eb40:
        FUN_140001d50(1);
        goto LAB_14001eb59;
      }
      if (param_5 == 0x226400) goto LAB_14001eb59;
      if (param_5 != 0x226404) {
        if (param_5 != 0x226408) {
          if (param_5 == 0x22640c) {
            if ((param_4 < 0x28) || (param_3 < 0x28)) {
              iVar7 = 0x5c;
              if (param_4 < param_3) {
                uVar8 = param_3;
              }
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14001e130;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001e130;
            }
            local_218 = (char *)0x0;
            iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
            if (iVar7 < 0) {
              iVar7 = 0x5c;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001eb39;
            }
            local_218 = (char *)0x0;
            local_1c0 = *local_1d8;
            lStack_1b8 = local_1d8[1];
            local_1b0 = (int)local_1d8[2];
            iStack_1ac = *(int *)((longlong)local_1d8 + 0x14);
            iStack_1a8 = (int)local_1d8[3];
            iStack_1a4 = *(int *)((longlong)local_1d8 + 0x1c);
            local_1a0 = local_1d8[4];
            iVar7 = (**(code **)(DAT_14001a9d8 + 0x870))(DAT_14001a9e0,param_2,param_3,&local_1d0);
            if (-1 < iVar7) {
              uVar5 = FUN_14001f440(lVar3,param_2,local_1d0,(byte *)&local_1c0);
              uVar2 = (uint)uVar5;
              goto LAB_14001e46d;
            }
            iVar7 = 0x5c;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) goto LAB_14001e0ac;
            }
            else {
LAB_14001e0ac:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
            }
            local_218 = " error WdfRequestRetrieveOutputBuffer\n";
            goto LAB_14001eb40;
          }
          if (param_5 != 0x226438) {
            if (param_5 != 0x22e428) {
              if (param_5 != 0x22e42c) goto LAB_14001e5e6;
              if (0xf < param_4) {
                local_218 = (char *)0x0;
                iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))
                                  (DAT_14001a9e0,param_2,param_4,&local_1d8);
                if (-1 < iVar7) {
                  uVar5 = FUN_1400043ac(lVar3,param_2,0,(int *)local_1d8);
                  uVar2 = (uint)uVar5;
                  param_3 = param_4;
                  goto LAB_14001eb97;
                }
                iVar7 = 0x5c;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x5c);
                if (pcVar4 == (char *)0x0) {
                  iVar7 = 0x2f;
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                   ,0x2f);
                  if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                        ,iVar7);
                goto LAB_14001eb39;
              }
              iVar7 = 0x5c;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar4 != (char *)0x0) goto LAB_14001dd0e;
              }
              else {
LAB_14001dd0e:
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                        ,iVar7);
              }
              local_208 = 0x10;
              param_3 = param_4;
              goto LAB_14001ea95;
            }
            if (0xf < param_4) {
              local_218 = (char *)0x0;
              iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8)
              ;
              if (-1 < iVar7) {
                uVar2 = FUN_140004018(lVar3,param_2,0,(int *)local_1d8);
                param_3 = param_4;
                goto LAB_14001eb97;
              }
              iVar7 = 0x5c;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001eb39;
            }
            iVar7 = 0x5c;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) goto LAB_14001ddf5;
            }
            else {
LAB_14001ddf5:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
            }
            local_208 = 0x10;
            param_3 = param_4;
            goto LAB_14001ea95;
          }
          if (0x3f < param_3) {
            local_218 = (char *)0x0;
            iVar7 = (**(code **)(DAT_14001a9d8 + 0x870))(DAT_14001a9e0,param_2,param_3,&local_1d0);
            if (-1 < iVar7) {
              uVar5 = FUN_14001fbe0(lVar3,param_2,local_1d0);
              uVar2 = (uint)uVar5;
              goto LAB_14001eb97;
            }
            iVar7 = 0x5c;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) goto LAB_14001df67;
            }
            else {
LAB_14001df67:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
            }
            local_218 = " error WdfRequestRetrieveOutputBuffer\n";
            goto LAB_14001eb40;
          }
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 != (char *)0x0) goto LAB_14001dedc;
          }
          else {
LAB_14001dedc:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                    ,iVar7);
          }
          local_208 = 0x40;
          local_218 = " overflow IRP outsize 0x%x target struct size 0x%x\n";
          local_210 = param_3;
          goto LAB_14001eaa1;
        }
        if ((0x27 < param_4) && (0x27 < param_3)) {
          local_218 = (char *)0x0;
          iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
          if (iVar7 < 0) {
            iVar7 = 0x5c;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
            }
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                    ,iVar7);
            goto LAB_14001eb39;
          }
          local_218 = (char *)0x0;
          local_198 = *local_1d8;
          lStack_190 = local_1d8[1];
          local_188 = (int)local_1d8[2];
          iStack_184 = *(int *)((longlong)local_1d8 + 0x14);
          iStack_180 = (int)local_1d8[3];
          iStack_17c = *(int *)((longlong)local_1d8 + 0x1c);
          local_178 = local_1d8[4];
          iVar7 = (**(code **)(DAT_14001a9d8 + 0x870))(DAT_14001a9e0,param_2,param_3,&local_1d0);
          if (-1 < iVar7) {
            uVar5 = FUN_14001f058(lVar3,param_2,local_1d0,(byte *)&local_198);
            uVar2 = (uint)uVar5;
            goto LAB_14001e46d;
          }
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 != (char *)0x0) goto LAB_14001e270;
          }
          else {
LAB_14001e270:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                    ,iVar7);
          }
          local_218 = " errorWdfRequestRetrieveOutputBuffer\n";
          goto LAB_14001eb40;
        }
        iVar7 = 0x5c;
        if (param_4 < param_3) {
          uVar8 = param_3;
        }
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14001e130;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                ,iVar7);
LAB_14001e130:
        local_200 = 0x28;
LAB_14001e139:
        local_218 = " overflow IRP insize 0x%x outsize 0x%x target struct size 0x%x\n";
        local_210 = param_4;
        local_208 = param_3;
        FUN_140001d50(1);
        goto LAB_14001eaba;
      }
      if ((param_4 < 0x88) || (param_3 < 0x88)) {
        iVar7 = 0x5c;
        if (param_4 < param_3) {
          uVar8 = param_3;
        }
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 != (char *)0x0) goto LAB_14001e4b5;
        }
        else {
LAB_14001e4b5:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
        }
        local_200 = 0x88;
        goto LAB_14001e139;
      }
      local_218 = (char *)0x0;
      iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
      if (iVar7 < 0) {
        iVar7 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                ,iVar7);
        goto LAB_14001eb39;
      }
      local_218 = (char *)0x0;
      local_e8 = *local_1d8;
      lStack_e0 = local_1d8[1];
      local_d8 = local_1d8[2];
      lStack_d0 = local_1d8[3];
      local_c8 = local_1d8[4];
      lStack_c0 = local_1d8[5];
      local_b8 = local_1d8[6];
      lStack_b0 = local_1d8[7];
      local_a8 = local_1d8[8];
      lStack_a0 = local_1d8[9];
      local_98 = (int)local_1d8[10];
      iStack_94 = *(int *)((longlong)local_1d8 + 0x54);
      iStack_90 = (int)local_1d8[0xb];
      iStack_8c = *(int *)((longlong)local_1d8 + 0x5c);
      local_88 = local_1d8[0xc];
      lStack_80 = local_1d8[0xd];
      iStack_78 = (int)local_1d8[0xe];
      iStack_74 = *(int *)((longlong)local_1d8 + 0x74);
      iStack_70 = (int)local_1d8[0xf];
      iStack_6c = *(int *)((longlong)local_1d8 + 0x7c);
      lStack_68 = local_1d8[0x10];
      iVar7 = (**(code **)(DAT_14001a9d8 + 0x870))(DAT_14001a9e0,param_2,param_3,&local_1d0);
      if (iVar7 < 0) {
        iVar7 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 != (char *)0x0) goto LAB_14001e438;
        }
        else {
LAB_14001e438:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
        }
        local_218 = " error WdfRequestRetrieveOutputBuffer\n";
        goto LAB_14001eb40;
      }
      uVar5 = FUN_14001f914(lVar3,param_2,local_1d0,&local_e8);
      uVar2 = (uint)uVar5;
LAB_14001e46d:
      if (param_4 < param_3) {
        param_4 = param_3;
      }
    }
    else {
      if (param_5 == 0x22e440) {
        if (param_4 < 0x40) {
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 == (char *)0x0) goto LAB_14001ea8c;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
          goto LAB_14001ea8c;
        }
        local_218 = (char *)0x0;
        iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
        if (-1 < iVar7) {
          uVar2 = FUN_140021188(lVar3,param_2,0,(longlong)local_1d8);
          param_3 = param_4;
          goto LAB_14001eb97;
        }
        iVar7 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                ,iVar7);
        goto LAB_14001eb39;
      }
      if (param_5 == 0x22e450) {
        if (0x87 < param_4) {
          local_218 = (char *)0x0;
          iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
          if (-1 < iVar7) {
            uVar2 = FUN_14001fd1c(lVar3,param_2,0,local_1d8);
            param_3 = param_4;
            goto LAB_14001eb97;
          }
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
          goto LAB_14001eb39;
        }
        iVar7 = 0x5c;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 != (char *)0x0) goto LAB_14001e998;
        }
        else {
LAB_14001e998:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
        }
        local_208 = 0x88;
        param_3 = param_4;
      }
      else {
        if (param_5 == 0x22e454) {
          FUN_14001f59c(lVar3);
          goto LAB_14001eb59;
        }
        if (param_5 == 0x22e458) {
          FUN_14001f778(lVar3);
          goto LAB_14001eb59;
        }
        if (param_5 != 0x22e45e) {
          if (param_5 == 0x22e462) {
            if (param_4 < 0x40) {
              iVar7 = 0x5c;
              if (param_4 < param_3) {
                uVar8 = param_3;
              }
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14001ea8c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001ea8c;
            }
            local_218 = (char *)0x0;
            iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
            if (iVar7 < 0) {
              iVar7 = 0x5c;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001eb39;
            }
            local_168 = *local_1d8;
            lStack_160 = local_1d8[1];
            local_158 = local_1d8[2];
            lStack_150 = local_1d8[3];
            local_148 = (int)local_1d8[4];
            iStack_144 = *(int *)((longlong)local_1d8 + 0x24);
            iStack_140 = (int)local_1d8[5];
            iStack_13c = *(int *)((longlong)local_1d8 + 0x2c);
            local_138 = (int)local_1d8[6];
            iStack_134 = *(int *)((longlong)local_1d8 + 0x34);
            iStack_130 = (int)local_1d8[7];
            iStack_12c = *(int *)((longlong)local_1d8 + 0x3c);
            iVar7 = (**(code **)(DAT_14001a9d8 + 0x880))(DAT_14001a9e0,param_2);
            if (-1 < iVar7) {
              uVar2 = FUN_140020898(lVar3,param_2,0,(longlong)&local_168);
              goto LAB_14001e46d;
            }
            iVar7 = 0x5c;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) goto LAB_14001e785;
            }
            else {
LAB_14001e785:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
            }
            local_218 = " error WdfRequestRetrieveOutputWdmMdl\n";
            goto LAB_14001eb40;
          }
LAB_14001e5e6:
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 != (char *)0x0) goto LAB_14001e60f;
          }
          else {
LAB_14001e60f:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                    ,iVar7);
          }
          local_210 = CONCAT44(local_210._4_4_,param_5);
          local_218 = " Error IoControlCode  0x%x\n";
          FUN_140001d50(1);
          goto LAB_14001eb59;
        }
        if (0x3f < param_4) {
          local_218 = (char *)0x0;
          iVar7 = (**(code **)(DAT_14001a9d8 + 0x868))(DAT_14001a9e0,param_2,param_4,&local_1d8);
          if (iVar7 < 0) {
            iVar7 = 0x5c;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar4 == (char *)0x0) goto LAB_14001eb39;
            }
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                    ,iVar7);
            goto LAB_14001eb39;
          }
          local_128 = *local_1d8;
          lStack_120 = local_1d8[1];
          local_118 = local_1d8[2];
          lStack_110 = local_1d8[3];
          local_108 = (int)local_1d8[4];
          iStack_104 = *(int *)((longlong)local_1d8 + 0x24);
          iStack_100 = (int)local_1d8[5];
          iStack_fc = *(int *)((longlong)local_1d8 + 0x2c);
          local_f8 = (int)local_1d8[6];
          iStack_f4 = *(int *)((longlong)local_1d8 + 0x34);
          iStack_f0 = (int)local_1d8[7];
          iStack_ec = *(int *)((longlong)local_1d8 + 0x3c);
          iVar7 = (**(code **)(DAT_14001a9d8 + 0x880))(DAT_14001a9e0,param_2);
          if (-1 < iVar7) {
            uVar2 = FUN_14001ffac(lVar3,param_2,0,(longlong)&local_128);
            goto LAB_14001e46d;
          }
          iVar7 = 0x5c;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar4 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar4 != (char *)0x0) goto LAB_14001e8f7;
          }
          else {
LAB_14001e8f7:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                    ,iVar7);
          }
          local_218 = " error WdfRequestRetrieveOutputWdmMdl\n";
          goto LAB_14001eb40;
        }
        iVar7 = 0x5c;
        if (param_4 < param_3) {
          uVar8 = param_3;
        }
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar4 == (char *)0x0) goto LAB_14001ea8c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                ,iVar7);
LAB_14001ea8c:
        local_208 = 0x40;
        param_3 = uVar8;
      }
LAB_14001ea95:
      local_218 = " overflow IRP insize 0x%x target struct size 0x%x\n";
      local_210 = param_4;
LAB_14001eaa1:
      FUN_140001d50(1);
      uVar8 = param_3;
LAB_14001eaba:
      uVar2 = 0xc0000001;
      param_4 = uVar8;
    }
  }
  param_3 = param_4;
  if (param_4 != 0) {
LAB_14001eb97:
    (**(code **)(DAT_14001a9d8 + 0x848))(DAT_14001a9e0,param_2,uVar2,param_3);
    return;
  }
LAB_14001eb59:
  (**(code **)(DAT_14001a9d8 + 0x838))(DAT_14001a9e0,param_2,0);
  return;
}


