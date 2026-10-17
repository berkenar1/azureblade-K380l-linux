// =============================================================================
// Function: FUN_140001000 @ 140001000
// =============================================================================

char * FUN_140001000(int param_1)

{
  if (param_1 == 0) {
    return "WdfPowerDeviceInvalid";
  }
  if (param_1 == 1) {
    return "WdfPowerDeviceD0";
  }
  if (param_1 == 2) {
    return "WdfPowerDeviceD1";
  }
  if (param_1 == 3) {
    return "WdfPowerDeviceD2";
  }
  if (param_1 == 4) {
    return "WdfPowerDeviceD3";
  }
  if (param_1 == 5) {
    return "WdfPowerDeviceD3Final";
  }
  if (param_1 == 6) {
    return "WdfPowerDevicePrepareForHibernation";
  }
  if (param_1 != 7) {
    return "UnKnown Device Power State";
  }
  return "WdfPowerDeviceMaximum";
}



// =============================================================================
// Function: FUN_140001070 @ 140001070
// =============================================================================

void FUN_140001070(undefined8 param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  code *pcVar5;
  undefined8 uVar6;
  char *pcVar7;
  undefined8 *puVar8;
  int _Ch;
  int iVar9;
  byte bVar10;
  int *piVar11;
  undefined8 uVar12;
  undefined4 uVar13;
  
  if (param_3 == 0) {
    piVar11 = (int *)0x0;
    bVar10 = 0;
    if (DAT_14001aa88 != 0) {
      do {
        lVar2 = (&DAT_14001aa90)[bVar10];
        if (lVar2 != 0) {
          (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,*(undefined8 *)(lVar2 + 0xf48));
          uVar6 = PsGetProcessImageFileName(param_1);
          for (puVar8 = (undefined8 *)**(undefined8 **)(lVar2 + 0xf40);
              (puVar8 != *(undefined8 **)(lVar2 + 0xf40) &&
              (piVar11 = (int *)(puVar8 + -0x11), (int)param_2 != *piVar11));
              puVar8 = (undefined8 *)*puVar8) {
            piVar11 = (int *)0x0;
          }
          if (piVar11 == (int *)0x0) {
            (*(code *)PTR__guard_dispatch_icall_140016240)
                      (DAT_14001a9e0,*(undefined8 *)(lVar2 + 0xf48));
          }
          else {
            *(undefined2 *)(piVar11 + 1) = 0xffff;
            plVar1 = (longlong *)(piVar11 + 0x22);
            lVar3 = *plVar1;
            if ((*(longlong **)(lVar3 + 8) != plVar1) ||
               (plVar4 = *(longlong **)(piVar11 + 0x24), (longlong *)*plVar4 != plVar1)) {
              pcVar5 = (code *)swi(0x29);
              (*pcVar5)(3);
              pcVar5 = (code *)swi(3);
              (*pcVar5)();
              return;
            }
            *plVar4 = lVar3;
            *(longlong **)(lVar3 + 8) = plVar4;
            ExFreePoolWithTag(piVar11,0);
            *(int *)(lVar2 + 0xf58) = *(int *)(lVar2 + 0xf58) + -1;
            iVar9 = *(int *)(lVar2 + 0xf58);
            pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                             ,0x5c);
            if (pcVar7 == (char *)0x0) {
              pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                               ,0x2f);
              if (pcVar7 != (char *)0x0) {
                _Ch = 0x2f;
                goto LAB_1400011c9;
              }
            }
            else {
              _Ch = 0x5c;
LAB_1400011c9:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                      ,_Ch);
            }
            FUN_140001d50(1);
            (*(code *)PTR__guard_dispatch_icall_140016240)
                      (DAT_14001a9e0,*(undefined8 *)(lVar2 + 0xf48));
            if (iVar9 == 0) {
              pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                               ,0x5c);
              if (pcVar7 == (char *)0x0) {
                pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                                 ,0x2f);
                if (pcVar7 != (char *)0x0) {
                  iVar9 = 0x2f;
                  goto LAB_140001270;
                }
              }
              else {
                iVar9 = 0x5c;
LAB_140001270:
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                        ,iVar9);
              }
              uVar13 = 0;
              uVar12 = param_2;
              FUN_140001d50(1);
              if (*(char *)(lVar2 + 0xf68) == '\0') {
                *(undefined1 *)(lVar2 + 0x10d4) = 0;
                FUN_140011880((longlong *)(lVar2 + 0x1090),0,(undefined1 *)0x44);
                if (((*(int *)(lVar2 + 0xfc8) == 0) && (*(char *)(lVar2 + 0xf69) != '\0')) &&
                   (uVar6 = FUN_14000fb18(lVar2,1), (int)uVar6 != 0)) {
                  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                                   ,0x5c);
                  if (pcVar7 == (char *)0x0) {
                    iVar9 = 0x2f;
                    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                                     ,0x2f);
                    if (pcVar7 != (char *)0x0) goto LAB_140001380;
                  }
                  else {
                    iVar9 = 0x5c;
LAB_140001380:
                    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                            ,iVar9);
                  }
                  FUN_140001d50(1);
                }
              }
              else if ((*(char *)(lVar2 + 0xf5c) == '\0') && (*(char *)(lVar2 + 0xf69) != '\0')) {
                (*(code *)PTR__guard_dispatch_icall_140016240)
                          (DAT_14001a9e0,*(undefined8 *)(lVar2 + 0x10),0,0x232,
                           "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                           ,uVar6,uVar12,uVar13);
                *(undefined1 *)(lVar2 + 0xf5c) = 1;
              }
              FUN_140002210();
            }
          }
        }
        bVar10 = bVar10 + 1;
      } while (bVar10 < DAT_14001aa88);
    }
  }
  return;
}



// =============================================================================
// Function: FUN_1400013f8 @ 1400013f8
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_1400013f8(longlong param_1,ulonglong param_2,longlong param_3,char param_4)

{
  byte bVar1;
  uint uVar2;
  undefined8 uVar3;
  char *pcVar4;
  longlong lVar5;
  int *piVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_258 [32];
  char *local_238;
  undefined8 local_230;
  undefined8 local_228;
  undefined8 local_220;
  int local_218;
  char local_208;
  longlong *local_200;
  int *local_1f8;
  undefined8 local_1f0;
  undefined8 local_1e8;
  longlong local_1e0;
  undefined1 local_1d8 [8];
  undefined8 local_1d0;
  longlong local_1c8 [48];
  ulonglong local_48;
  
  local_48 = DAT_1400191d0 ^ (ulonglong)auStack_258;
  local_208 = param_4;
  FUN_140011880(local_1c8,0,(undefined1 *)0x176);
  if (param_3 != 0) {
    uVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_3);
    uVar2 = IoGetRequestorProcessId(uVar3);
    if (uVar2 == 0) {
      iVar8 = 0x5c;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                         ,0x2f);
        if (pcVar4 == (char *)0x0) goto LAB_1400014c1;
        iVar8 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
              ,iVar8);
LAB_1400014c1:
      local_230 = (ulonglong)local_230._4_4_ << 0x20;
      local_238 = " IoGetRequestorProcessId failed %d\n";
      FUN_140001d50(1);
      return -0x3fffffff;
    }
    param_2 = (ulonglong)uVar2;
  }
  iVar8 = PsLookupProcessByProcessId(param_2,&local_1f0);
  if (iVar8 < 0) {
    iVar9 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140001556;
      iVar9 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
            ,iVar9);
LAB_140001556:
    local_230 = CONCAT44(local_230._4_4_,iVar8);
    local_238 = " PsLookupProcessByProcessId failed %d\n";
    FUN_140001d50(1);
    return iVar8;
  }
  lVar5 = PsReferencePrimaryToken(local_1f0);
  local_1e0 = lVar5;
  iVar8 = SeQueryInformationToken(lVar5,1,&local_200);
  if (iVar8 < 0) {
    iVar9 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_1400015fd;
      iVar9 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
            ,iVar9);
  }
  else {
    iVar8 = SeQueryInformationToken(lVar5,0x14,&local_1f8);
    if (iVar8 < 0) {
      iVar9 = 0x5c;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                         ,0x2f);
        if (pcVar4 == (char *)0x0) goto LAB_1400015fd;
        iVar9 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
              ,iVar9);
    }
    else {
      RtlInitUnicodeString(local_1d8,local_1c8);
      iVar8 = RtlConvertSidToUnicodeString(local_1d8,*local_200,1);
      if (-1 < iVar8) {
        local_1e8 = PsGetProcessImageFileName(local_1f0);
        iVar8 = 0x5c;
        lVar5 = *local_200;
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                         ,0x5c);
        iVar9 = 0x2f;
        if ((pcVar4 != (char *)0x0) ||
           (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                             ,0x2f), iVar8 = iVar9, pcVar4 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                  ,iVar8);
        }
        local_218 = *local_1f8;
        local_220 = local_1d0;
        local_228 = local_1e8;
        local_238 = " Pid 0x%llx Name %s SID %S TokenIsElevated %d\n";
        local_230 = param_2;
        FUN_140001d50(4);
        bVar1 = *(byte *)(lVar5 + 1);
        if ((bVar1 != 1) || (*(int *)(lVar5 + 8) != 0x12)) {
          if ((*(char *)(param_1 + 0x1091) == '\0') && (local_208 != '\0')) {
            *(bool *)(param_1 + 0x10d4) = *local_1f8 != 0;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                               ,0x2f);
              iVar8 = iVar9;
              if (pcVar4 != (char *)0x0) goto LAB_14000181a;
            }
            else {
              iVar8 = 0x5c;
LAB_14000181a:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                      ,iVar8);
            }
            local_230 = CONCAT44(local_230._4_4_,(uint)*(byte *)(param_1 + 0x10d4));
            local_238 = " first process call, update FirstProcessElevated Flag to %d\n";
            FUN_140001d50(4);
            FUN_140011a80((undefined8 *)(param_1 + 0x1090),(undefined8 *)*local_200,
                          (ulonglong)*(byte *)(lVar5 + 1) * 4 + 8);
            bVar1 = *(byte *)(lVar5 + 1);
          }
          if (bVar1 != 0) {
            lVar7 = 0;
            piVar6 = (int *)(lVar5 + 8);
            do {
              if (*piVar6 != *(int *)((param_1 - lVar5) + 0x1090 + (longlong)piVar6)) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                                 ,0x5c);
                if (pcVar4 == (char *)0x0) {
                  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                                   ,0x2f);
                  if (pcVar4 != (char *)0x0) goto LAB_140001910;
                }
                else {
                  iVar9 = 0x5c;
LAB_140001910:
                  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                          ,iVar9);
                }
                local_220 = local_1d0;
                local_228 = local_1e8;
                local_238 = " Pid 0x%llx Name %s SID %S\n";
                local_230 = param_2;
                FUN_140001d50(1);
                goto LAB_140001954;
              }
              lVar7 = lVar7 + 1;
              piVar6 = piVar6 + 1;
            } while (lVar7 < (longlong)(ulonglong)bVar1);
          }
          if (*(char *)(param_1 + 0x10d4) == '\0') {
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) goto LAB_140001a10;
            }
            else {
              iVar9 = 0x5c;
LAB_140001a10:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                      ,iVar9);
            }
            local_238 = 
            " first process call non-elevated, Other new elevate and non-elevated processes allowed\n"
            ;
          }
          else {
            if (*local_1f8 == 0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                               ,0x5c);
              if (pcVar4 == (char *)0x0) {
                pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                                 ,0x2f);
                if (pcVar4 != (char *)0x0) goto LAB_140001970;
              }
              else {
                iVar9 = 0x5c;
LAB_140001970:
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                        ,iVar9);
              }
              local_238 = 
              " first process call elevated, Other new non-elevated processes refucesd\n";
              FUN_140001d50(1);
LAB_140001954:
              iVar8 = -0x3fffff17;
              goto LAB_140001a42;
            }
            if (*local_1f8 != 1) goto LAB_140001a3f;
            pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                             ,0x5c);
            if (pcVar4 == (char *)0x0) {
              pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                               ,0x2f);
              if (pcVar4 != (char *)0x0) goto LAB_1400019cf;
            }
            else {
              iVar9 = 0x5c;
LAB_1400019cf:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                      ,iVar9);
            }
            local_238 = " first process call elevated, Other new elevate processes allowed\n";
          }
          FUN_140001d50(4);
        }
LAB_140001a3f:
        iVar8 = 0;
        goto LAB_140001a42;
      }
      iVar9 = 0x5c;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                         ,0x2f);
        if (pcVar4 == (char *)0x0) goto LAB_1400015fd;
        iVar9 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
              ,iVar9);
    }
  }
LAB_1400015fd:
  local_230 = CONCAT44(local_230._4_4_,iVar8);
  local_238 = " SeQueryInformationToken failed %d\n";
  FUN_140001d50(1);
LAB_140001a42:
  if (local_1e0 == 0) {
    return iVar8;
  }
  PsDereferencePrimaryToken();
  return iVar8;
}



// =============================================================================
// Function: FUN_140001a80 @ 140001a80
// =============================================================================

void FUN_140001a80(undefined8 param_1,byte param_2,undefined8 *param_3,longlong param_4)

{
  undefined8 uVar1;
  
  if (param_2 < 2) {
    if (param_2 != 0) {
      *(undefined4 *)(param_4 + 0x2c) = *(undefined4 *)((longlong)param_3 + 4);
      *(undefined1 *)(param_4 + 0x29) = *(undefined1 *)((longlong)param_3 + 2);
      uVar1 = *param_3;
      *(undefined8 *)(param_4 + 0x18) = uVar1;
      imp_WppRecorderReplay
                (PTR_LOOP_140019078,uVar1,*(undefined4 *)((longlong)param_3 + 4),
                 *(undefined1 *)((longlong)param_3 + 2));
      return;
    }
    *(undefined1 *)(param_4 + 0x29) = 0;
    *(undefined4 *)(param_4 + 0x2c) = 0;
    *(undefined8 *)(param_4 + 0x18) = 0;
  }
  return;
}



// =============================================================================
// Function: FUN_140001ac4 @ 140001ac4
// =============================================================================

ulonglong FUN_140001ac4(undefined1 param_1)

{
  ulonglong uVar1;
  char *pcVar2;
  int _Ch;
  
  uVar1 = PsSetCreateProcessNotifyRoutineEx(FUN_140001070,param_1);
  if (-1 < (int)uVar1) {
    return uVar1;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_140001b32;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c",
          _Ch);
LAB_140001b32:
  FUN_140001d50(1);
  return uVar1 & 0xffffffff;
}



// =============================================================================
// Function: FUN_140001b80 @ 140001b80
// =============================================================================

undefined8
FUN_140001b80(undefined8 param_1,int param_2,undefined8 *param_3,uint param_4,undefined8 param_5,
             undefined8 *param_6)

{
  uint uVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if ((param_6 == (undefined8 *)0x0) || (param_3 == (undefined8 *)0x0)) {
    uVar2 = 0xc0000001;
  }
  else {
    uVar1 = param_4;
    if (param_2 == 1) {
      uVar1 = 0x200;
      if (param_4 < 0x201) {
        uVar1 = param_4;
      }
    }
    else if ((param_2 != 3) && (param_2 != 4)) {
      return 0xc000000d;
    }
    FUN_140011a80(param_6,param_3,(ulonglong)uVar1);
  }
  return uVar2;
}



// =============================================================================
// Function: FUN_140001be0 @ 140001be0
// =============================================================================

undefined8 FUN_140001be0(char *param_1,longlong param_2,char *param_3,undefined8 param_4)

{
  size_t _Count;
  int iVar1;
  undefined8 uVar2;
  undefined8 local_res20;
  
  if (param_2 - 1U < 0x7fffffff) {
    _Count = param_2 - 1;
    uVar2 = 0;
    local_res20 = param_4;
    iVar1 = _vsnprintf(param_1,_Count,param_3,(va_list)&local_res20);
    if ((iVar1 < 0) || (_Count < (ulonglong)(longlong)iVar1)) {
      param_1[_Count] = '\0';
      uVar2 = 0x80000005;
    }
    else if ((longlong)iVar1 == _Count) {
      param_1[_Count] = '\0';
    }
  }
  else {
    uVar2 = 0xc000000d;
    if (param_2 != 0) {
      *param_1 = '\0';
    }
  }
  return uVar2;
}



// =============================================================================
// Function: FUN_140001c48 @ 140001c48
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001c48(undefined8 param_1)

{
  undefined8 local_res10;
  undefined1 local_res18 [16];
  
  local_res10 = _DAT_fffff78000000014;
  ExSystemTimeToLocalTime(&local_res10,local_res18);
  RtlTimeToTimeFields(local_res18,param_1);
  return;
}



// =============================================================================
// Function: FUN_140001c88 @ 140001c88
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001c88(void)

{
  DAT_1400194f0 = DAT_1400192c0;
  _DAT_1400194f4 = DAT_1400192c4;
  swprintf_s((wchar_t *)&DAT_1400194f8,0x200,L"%ls%ls\\rpp_%d-%02d-%02d.log",L"\\??\\",
             &DAT_1400192c8,(int)DAT_14001971c,(int)DAT_14001971e,(int)DAT_140019720);
  return;
}



// =============================================================================
// Function: FUN_140001d00 @ 140001d00
// =============================================================================

void FUN_140001d00(void)

{
  return;
}



// =============================================================================
// Function: FUN_140001d04 @ 140001d04
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001d04(void)

{
  KeInitializeEvent(&DAT_1400194d8,1,1);
  DAT_1400194f0 = 1;
  _DAT_1400194f4 = 3;
  FUN_140002210();
  DAT_1400194f0 = DAT_1400192c0;
  _DAT_1400194f4 = DAT_1400192c4;
  return;
}



// =============================================================================
// Function: FUN_140001d50 @ 140001d50
// =============================================================================

void FUN_140001d50(uint param_1)

{
  char *pcVar1;
  byte bVar2;
  int iVar3;
  longlong lVar4;
  ulonglong uVar6;
  char *in_stack_00000028;
  undefined8 local_50 [2];
  longlong lVar5;
  
  if (param_1 <= DAT_1400192c4) {
    local_50[0] = 5000000;
    bVar2 = KeGetCurrentIrql();
    if (bVar2 < 2) {
      iVar3 = KeWaitForSingleObject(&DAT_1400194d8,0,0,0,local_50);
      if ((iVar3 != -0x3fffffff) && (iVar3 != 0x102)) {
        FUN_140001c48(&DAT_14001971c);
        FUN_140011880((longlong *)&DAT_140019730,0,(undefined1 *)0x1000);
        FUN_140001be0(&DAT_140019730,0x1000,
                      "%d-%02d-%02d %02d:%02d:%02d:%03d %d %-5s [%s:%d:%s()] IRQL %d:",
                      (ulonglong)(uint)(int)DAT_14001971c);
        lVar5 = -1;
        do {
          lVar4 = lVar5;
          lVar5 = lVar4 + 1;
        } while ((&DAT_140019731)[lVar4] != '\0');
        pcVar1 = &DAT_140019731 + lVar4;
        lVar5 = -(lVar4 + 1);
        if (lVar5 != -0x1000) {
          if (lVar5 + 0x1000U < 0x80000000) {
            uVar6 = lVar5 + 0xfff;
            iVar3 = _vsnprintf(pcVar1,uVar6,in_stack_00000028,&stack0x00000030);
            if (((iVar3 < 0) || (uVar6 < (ulonglong)(longlong)iVar3)) || ((longlong)iVar3 == uVar6))
            {
              pcVar1[uVar6] = '\0';
            }
          }
          else {
            *pcVar1 = '\0';
          }
        }
        if ((DAT_1400194f0 != '\0') && (bVar2 == 0)) {
          lVar5 = -1;
          if (DAT_1400194d0 == 0) {
            FUN_140001c88();
            FUN_14000207c(&DAT_1400194f8,&DAT_1400194d0);
            do {
              lVar4 = lVar5 + 1;
              pcVar1 = &DAT_140019731 + lVar5;
              lVar5 = lVar4;
            } while (*pcVar1 != '\0');
            FUN_140002134(DAT_1400194d0,&DAT_140019730,(int)lVar4);
            if (DAT_1400194d0 != 0) {
              ZwClose();
            }
            DAT_1400194d0 = 0;
          }
          else {
            do {
              lVar4 = lVar5 + 1;
              pcVar1 = &DAT_140019731 + lVar5;
              lVar5 = lVar4;
            } while (*pcVar1 != '\0');
            FUN_140002134(DAT_1400194d0,&DAT_140019730,(int)lVar4);
          }
        }
        DbgPrint(&LAB_1400124b0,&DAT_140019730);
        KeSetEvent(&DAT_1400194d8,0,0);
      }
    }
    else {
      FUN_140011880((longlong *)&DAT_140019730,0,(undefined1 *)0x1000);
      FUN_140001be0(&DAT_140019730,0x1000,"%016s %s %-5s [%s:%d:%s()] IRQL %d:","Aug  5 2025");
      lVar5 = -1;
      do {
        lVar4 = lVar5;
        lVar5 = lVar4 + 1;
      } while ((&DAT_140019731)[lVar4] != '\0');
      pcVar1 = &DAT_140019731 + lVar4;
      lVar5 = -(lVar4 + 1);
      if (lVar5 != -0x1000) {
        if (lVar5 + 0x1000U < 0x80000000) {
          uVar6 = lVar5 + 0xfff;
          iVar3 = _vsnprintf(pcVar1,uVar6,in_stack_00000028,&stack0x00000030);
          if (((iVar3 < 0) || (uVar6 < (ulonglong)(longlong)iVar3)) || ((longlong)iVar3 == uVar6)) {
            pcVar1[uVar6] = '\0';
          }
        }
        else {
          *pcVar1 = '\0';
        }
      }
      DbgPrint(&LAB_1400124b0,&DAT_140019730);
    }
  }
  return;
}



// =============================================================================
// Function: FUN_14000207c @ 14000207c
// =============================================================================

ulonglong FUN_14000207c(undefined8 param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  undefined8 local_res18 [2];
  undefined1 local_58 [16];
  undefined1 local_48 [16];
  undefined4 local_38 [2];
  undefined8 local_30;
  undefined1 *local_28;
  undefined4 local_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_res18[0] = 0;
  RtlInitUnicodeString(local_58,param_1);
  local_28 = local_58;
  local_30 = 0;
  local_38[0] = 0x30;
  local_20 = 0x240;
  local_18 = 0;
  uStack_10 = 0;
  uVar1 = ZwCreateFile(local_res18,4,local_38,local_48,0,0x80,1,3,0x22,0,0);
  if (-1 < (int)uVar1) {
    *param_2 = local_res18[0];
    uVar1 = uVar1 & 0xffffffff;
  }
  return uVar1;
}



// =============================================================================
// Function: FUN_140002134 @ 140002134
// =============================================================================

void FUN_140002134(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  undefined1 local_18 [24];
  
  ZwWriteFile(param_1,0,0,0,local_18,param_2,param_3,0,0);
  return;
}



// =============================================================================
// Function: FUN_14000216c @ 14000216c
// =============================================================================

void FUN_14000216c(longlong param_1)

{
  undefined4 local_res8 [8];
  undefined1 local_88 [16];
  code *local_78;
  undefined4 local_70;
  wchar_t *local_68;
  longlong local_60;
  undefined4 local_58;
  undefined4 *local_50;
  undefined4 local_48;
  undefined8 local_40;
  undefined4 local_38;
  undefined8 local_30;
  
  local_res8[0] = 0xffffffff;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_78 = FUN_140001b80;
  local_68 = L"D3ColdSupported";
  local_60 = param_1 + 0xf64;
  local_50 = local_res8;
  local_70 = 4;
  local_58 = 4;
  local_48 = 4;
  RtlInitUnicodeString(local_88,L"RtlQueryRegistryValuesEx");
  MmGetSystemRoutineAddress(local_88);
  (*(code *)PTR__guard_dispatch_icall_140016240)(1,L"Rpp\\Parameters",&local_78,0,0);
  return;
}



// =============================================================================
// Function: FUN_140002210 @ 140002210
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_140002210(void)

{
  undefined1 auStack_348 [32];
  undefined8 local_328;
  undefined4 local_318;
  undefined4 local_314;
  undefined1 local_310 [24];
  code *local_2f8;
  undefined4 local_2f0;
  wchar_t *local_2e8;
  undefined1 *local_2e0;
  undefined4 local_2d8;
  undefined4 *local_2d0;
  undefined4 local_2c8;
  code *local_2c0;
  undefined4 local_2b8;
  wchar_t *local_2b0;
  undefined4 *local_2a8;
  undefined4 local_2a0;
  undefined4 *local_298;
  undefined4 local_290;
  code *local_288;
  undefined4 local_280;
  wchar_t *local_278;
  undefined *local_270;
  undefined4 local_268;
  wchar_t *local_260;
  undefined4 local_258;
  undefined8 local_250;
  undefined4 local_248;
  undefined8 local_240;
  wchar_t local_218 [4];
  wchar_t awStack_210 [4];
  wchar_t local_208 [4];
  wchar_t awStack_200 [4];
  wchar_t local_1f8 [4];
  wchar_t awStack_1f0 [4];
  wchar_t local_1e8 [4];
  wchar_t awStack_1e0 [4];
  wchar_t local_1d8 [4];
  wchar_t awStack_1d0 [4];
  longlong local_1c8 [54];
  ulonglong local_18;
  
  local_18 = DAT_1400191d0 ^ (ulonglong)auStack_348;
  local_218 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._0_8_;
  awStack_210 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._8_8_;
  local_1f8 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._32_8_;
  awStack_1f0 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._40_8_;
  local_208 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._16_8_;
  awStack_200 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._24_8_;
  local_1d8 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._64_8_;
  awStack_1d0 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._72_8_;
  local_318 = 1;
  local_314 = 2;
  local_1e8 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._48_8_;
  awStack_1e0 = (wchar_t  [4])u_____C__Users_Default_AppData_Loc_140012340._56_8_;
  FUN_140011880(local_1c8,0,(undefined1 *)0x1b0);
  local_250 = 0;
  local_248 = 0;
  local_240 = 0;
  local_2e8 = L"SaveFileEnable";
  local_2e0 = &DAT_1400192c0;
  local_2d0 = &local_318;
  local_2b0 = L"LogLevel";
  local_2a8 = &DAT_1400192c4;
  local_298 = &local_314;
  local_278 = L"Path";
  local_270 = &DAT_1400192c8;
  local_260 = local_218;
  local_2f8 = FUN_140001b80;
  local_2f0 = 4;
  local_2d8 = 4;
  local_2c8 = 4;
  local_2c0 = FUN_140001b80;
  local_2b8 = 4;
  local_2a0 = 4;
  local_290 = 4;
  local_288 = FUN_140001b80;
  local_280 = 4;
  local_268 = 1;
  local_258 = 0x200;
  RtlInitUnicodeString(local_310,L"RtlQueryRegistryValuesEx");
  MmGetSystemRoutineAddress(local_310);
  local_328 = 0;
  (*(code *)PTR__guard_dispatch_icall_140016240)(1,L"Rpp\\Parameters\\LogConfig",&local_2f8);
  return;
}



// =============================================================================
// Function: FUN_140002398 @ 140002398
// =============================================================================

undefined4 FUN_140002398(longlong param_1)

{
  undefined4 uVar1;
  char *pcVar2;
  int _Ch;
  undefined4 local_res8 [2];
  undefined1 local_88 [16];
  code *local_78;
  undefined4 local_70;
  wchar_t *local_68;
  longlong local_60;
  undefined4 local_58;
  undefined4 *local_50;
  undefined4 local_48;
  undefined8 local_40;
  undefined4 local_38;
  undefined8 local_30;
  
  local_res8[0] = 0xffffffff;
  local_60 = param_1 + 0xfdc;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_78 = FUN_140001b80;
  local_68 = L"WorkingModeConfig";
  local_50 = local_res8;
  local_70 = 4;
  local_58 = 4;
  local_48 = 4;
  RtlInitUnicodeString(local_88,L"RtlQueryRegistryValuesEx");
  MmGetSystemRoutineAddress(local_88);
  uVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(1,L"Rpp\\Parameters",&local_78,0,0);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\log_file.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\log_file.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_140002485;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\log_file.c"
          ,_Ch);
LAB_140002485:
  FUN_140001d50(5);
  return uVar1;
}



// =============================================================================
// Function: FUN_1400024cc @ 1400024cc
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

char FUN_1400024cc(longlong param_1,longlong param_2,uint param_3)

{
  byte bVar1;
  char cVar2;
  undefined1 auStack_78 [32];
  undefined4 local_58;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined4 local_20;
  ulonglong local_18;
  
  local_18 = DAT_1400191d0 ^ (ulonglong)auStack_78;
  local_28 = 0;
  local_48 = 0;
  uStack_40 = 0;
  local_20 = 0;
  local_38 = 0;
  uStack_30 = 0;
  if ((*(byte *)(param_2 + 6) & 0x10) != 0) {
    bVar1 = *(byte *)(param_2 + 0xe) & 0x7f;
    if ((bVar1 == 1) || (bVar1 != 2)) {
      cVar2 = *(char *)(param_2 + 0x34);
    }
    else {
      cVar2 = *(char *)(param_2 + 0x14);
    }
    while (cVar2 != '\0') {
      local_58 = 2;
      (*(code *)PTR__guard_dispatch_icall_140016240)(*(undefined8 *)(param_1 + 8),0,&local_48,cVar2)
      ;
      if ((byte)local_48 == param_3) {
        return cVar2;
      }
      cVar2 = local_48._1_1_;
    }
  }
  return '\0';
}



// =============================================================================
// Function: FUN_140002580 @ 140002580
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_140002580(undefined8 param_1,short *param_2)

{
  byte bVar1;
  int iVar2;
  undefined8 uVar3;
  char *pcVar4;
  undefined1 auStack_108 [32];
  char *local_e8;
  uint local_e0;
  undefined8 local_d8;
  uint local_d0;
  ushort local_c8 [8];
  undefined1 local_b8 [8];
  undefined8 local_b0;
  longlong local_78 [8];
  ulonglong local_38;
  
  local_38 = DAT_1400191d0 ^ (ulonglong)auStack_108;
  FUN_140011880(local_78,0,(undefined1 *)0x40);
  local_d8 = 0;
  local_e0 = CONCAT22(local_e0._2_2_,1);
  local_e8 = (char *)CONCAT62(local_e8._2_6_,0x40);
  uVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,param_1,&DAT_140016370,local_b8);
  if ((int)uVar3 < 0) {
    return uVar3;
  }
  local_e8._0_4_ = 0x40;
  iVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(local_b0,0,local_78,0);
  if (iVar2 != 0x40) {
    return 0xc0000010;
  }
  bVar1 = FUN_1400024cc((longlong)local_b8,(longlong)local_78,5);
  if (bVar1 == 0) {
    return 0xc00002b9;
  }
  local_c8[0] = 0;
  local_e8 = (char *)CONCAT44(local_e8._4_4_,2);
  iVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(local_b0,0,local_c8,bVar1 + 2);
  if (iVar2 != 2) {
    return 0xc00000e5;
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x2f);
    if (pcVar4 == (char *)0x0) goto LAB_1400026cd;
    iVar2 = 0x2f;
  }
  else {
    iVar2 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
          ,iVar2);
LAB_1400026cd:
  local_d0 = (uint)local_c8[0];
  local_d8 = 2;
  local_e0 = (uint)bVar1;
  local_e8 = " offset: msiCapabilityOffset %d + PCI_CAPABILITIES_HEADER %d + messageControl 0x%x\n";
  FUN_140001d50(5);
  *param_2 = 1 << ((byte)(local_c8[0] >> 4) & 7);
  return 0;
}



// =============================================================================
// Function: FUN_140002740 @ 140002740
// =============================================================================

undefined8 FUN_140002740(undefined8 param_1)

{
  int iVar1;
  undefined8 uVar2;
  char *pcVar3;
  undefined8 local_res10 [3];
  
  uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  local_res10[0] = 0;
  iVar1 = IoGetDriverDirectory(uVar2,0,0,local_res10);
  if (-1 < iVar1) {
    return local_res10[0];
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_1400027cd;
    iVar1 = 0x2f;
  }
  else {
    iVar1 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
          ,iVar1);
LAB_1400027cd:
  FUN_140001d50(1);
  return 0;
}



// =============================================================================
// Function: FUN_14000280c @ 14000280c
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulong FUN_14000280c(undefined8 param_1)

{
  int iVar1;
  char *pcVar2;
  wchar_t *pwVar3;
  ulonglong uVar4;
  int _Ch;
  longlong lVar5;
  undefined1 auStack_298 [32];
  wchar_t *local_278;
  ulong *local_270;
  ulong local_258 [2];
  wchar_t *local_250;
  wchar_t local_248 [16];
  wchar_t local_228 [256];
  ulonglong local_28;
  
  local_28 = DAT_1400191d0 ^ (ulonglong)auStack_298;
  FUN_140011880((longlong *)local_228,0,(undefined1 *)0x200);
  local_248[8] = 0;
  uVar4 = 0xffffffffffffffff;
  local_258[0] = 0;
  lVar5 = -1;
  local_248[0] = L'\0';
  local_248[1] = L'\0';
  local_248[2] = L'\0';
  local_248[3] = L'\0';
  local_248[4] = L'\0';
  local_248[5] = L'\0';
  local_248[6] = L'\0';
  local_248[7] = L'\0';
  do {
    lVar5 = lVar5 + 1;
  } while (L"SUBSYS_"[lVar5] != L'\0');
  local_270 = local_258;
  local_278 = local_228;
  local_250 = (wchar_t *)0x0;
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,1,0x200);
  if (iVar1 < 0) {
    _Ch = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      _Ch = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000290a;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
            ,_Ch);
LAB_14000290a:
    local_270 = (ulong *)CONCAT44(local_270._4_4_,iVar1);
    local_278 = L" WdfDeviceQueryProperty DevicePropertyHardwareID failed status\n";
    FUN_140001d50(1);
    return local_258[0];
  }
  pwVar3 = wcsstr(local_228,L"SUBSYS_");
  if (pwVar3 != (wchar_t *)0x0) {
    do {
      uVar4 = uVar4 + 1;
    } while ((pwVar3 + lVar5)[uVar4] != L'\0');
    if (7 < uVar4) {
      wcsncpy(local_248,pwVar3 + lVar5,8);
      local_248[8] = 0;
      local_258[0] = wcstoul(local_248,&local_250,0x10);
      if ((local_250 != local_248) && (*local_250 == L'\0')) {
        return local_258[0];
      }
      iVar1 = 0x5c;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                       ,0x5c);
      if (pcVar2 == (char *)0x0) {
        iVar1 = 0x2f;
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                         ,0x2f);
        if (pcVar2 != (char *)0x0) goto LAB_140002a6c;
      }
      else {
LAB_140002a6c:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                ,iVar1);
      }
      local_278 = L" wcstoul error\n";
      goto LAB_140002a84;
    }
    iVar1 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar1 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                       ,0x2f);
      if (pcVar2 != (char *)0x0) goto LAB_1400029de;
    }
    else {
LAB_1400029de:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
              ,iVar1);
    }
    local_278 = L" wcslen error\n";
    goto LAB_140002a84;
  }
  iVar1 = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    iVar1 = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) goto LAB_140002979;
  }
  else {
LAB_140002979:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
            ,iVar1);
  }
  local_278 = L" wcsstr error\n";
LAB_140002a84:
  FUN_140001d50(3);
  return local_258[0];
}



// =============================================================================
// Function: FUN_140002ad0 @ 140002ad0
// =============================================================================

uint FUN_140002ad0(undefined8 param_1)

{
  int iVar1;
  longlong lVar2;
  char *pcVar3;
  uint local_res10 [2];
  undefined1 local_res18 [16];
  
  lVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  if (lVar2 == 0) {
    return 0;
  }
  iVar1 = IoGetDeviceProperty(lVar2,0xe,4,local_res10,local_res18);
  if (iVar1 < 0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) {
        iVar1 = 0x2f;
        goto LAB_140002b65;
      }
    }
    else {
      iVar1 = 0x5c;
LAB_140002b65:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
              ,iVar1);
    }
    FUN_140001d50(1);
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_140002bd8;
    iVar1 = 0x2f;
  }
  else {
    iVar1 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
          ,iVar1);
LAB_140002bd8:
  FUN_140001d50(5);
  return local_res10[0];
}



// =============================================================================
// Function: FUN_140002c20 @ 140002c20
// =============================================================================

uint FUN_140002c20(undefined8 param_1)

{
  int iVar1;
  longlong lVar2;
  char *pcVar3;
  uint local_res10 [2];
  undefined1 local_res18 [16];
  
  lVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  if (lVar2 == 0) {
    return 0;
  }
  iVar1 = IoGetDeviceProperty(lVar2,0x10,4,local_res10,local_res18);
  if (iVar1 < 0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) {
        iVar1 = 0x2f;
        goto LAB_140002cb5;
      }
    }
    else {
      iVar1 = 0x5c;
LAB_140002cb5:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
              ,iVar1);
    }
    FUN_140001d50(1);
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_140002d28;
    iVar1 = 0x2f;
  }
  else {
    iVar1 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
          ,iVar1);
LAB_140002d28:
  FUN_140001d50(5);
  return local_res10[0];
}



// =============================================================================
// Function: FUN_140002d70 @ 140002d70
// =============================================================================

int FUN_140002d70(undefined8 param_1)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  char *pcVar4;
  int iVar5;
  int _Ch;
  undefined1 local_res10 [8];
  undefined4 local_res18 [2];
  undefined4 in_stack_ffffffffffffff70;
  undefined2 uVar6;
  undefined1 local_78 [8];
  undefined8 local_70;
  
  uVar6 = (undefined2)((uint)in_stack_ffffffffffffff70 >> 0x10);
  lVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  iVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,param_1,&DAT_140016380,local_78,0x48,CONCAT22(uVar6,1),0);
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  else {
    local_res10[0] = 0;
    (*(code *)PTR__guard_dispatch_icall_140016240)(local_70,1);
    (*(code *)PTR__guard_dispatch_icall_140016240)(local_70,local_res10);
    _Ch = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    iVar1 = 0x2f;
    iVar5 = _Ch;
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                         ,0x2f), iVar5 = iVar1, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
              ,iVar5);
    }
    FUN_140001d50(5);
    (*(code *)PTR__guard_dispatch_icall_140016240)(local_70,local_res10);
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    iVar5 = _Ch;
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                         ,0x2f), iVar5 = iVar1, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
              ,iVar5);
    }
    FUN_140001d50(5);
    local_res18[0] = 0;
    *(undefined1 *)(lVar3 + 0xf68) = local_res10[0];
    (*(code *)PTR__guard_dispatch_icall_140016240)(local_70,1,local_res18);
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                         ,0x2f), _Ch = iVar1, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
              ,_Ch);
    }
    FUN_140001d50(5);
  }
  return iVar2;
}



// =============================================================================
// Function: FUN_140002fbc @ 140002fbc
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_140002fbc(undefined8 param_1)

{
  int iVar1;
  longlong lVar2;
  char *pcVar3;
  int _Ch;
  undefined1 auStack_68 [32];
  char *local_48;
  int local_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  ulonglong local_10;
  
  local_10 = DAT_1400191d0 ^ (ulonglong)auStack_68;
  lVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  if (*(char *)(lVar2 + 0xf68) != '\0') {
    local_18 = 0;
    local_28 = 2;
    local_24 = 2;
    local_20 = 2;
    local_1c = 2;
    local_38 = 0x24;
    local_34 = 1;
    local_2c = 2000;
    local_30 = 4;
    iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,&local_38);
    if (-1 < iVar1) {
      return iVar1;
    }
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_1400030b6;
      _Ch = 0x2f;
    }
    else {
      _Ch = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
            ,_Ch);
LAB_1400030b6:
    local_48 = " WdfDeviceAssignS0IdleSettings failed 0x%x\n";
    local_40 = iVar1;
    FUN_140001d50(1);
    return iVar1;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_140003125;
    iVar1 = 0x2f;
  }
  else {
    iVar1 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\pcie_common.c"
          ,iVar1);
LAB_140003125:
  local_48 = " Not support D3cold for RPP\n";
  FUN_140001d50(3);
  return 0;
}



// =============================================================================
// Function: FUN_140003170 @ 140003170
// =============================================================================

void FUN_140003170(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_1400031d0;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c",
          _Ch);
LAB_1400031d0:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_140003220 @ 140003220
// =============================================================================

undefined8
FUN_140003220(undefined8 param_1,undefined8 param_2,longlong param_3,undefined8 param_4,
             uint *param_5)

{
  uint uVar1;
  ulonglong uVar2;
  longlong lVar3;
  char *pcVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  ulonglong uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint local_40;
  uint local_3c;
  int local_38;
  int local_34;
  uint *local_30;
  
  lVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,PTR_DAT_140019018);
  uVar10 = 0;
  uVar1 = *(uint *)(param_3 + 4);
  uVar8 = 0;
  uVar2 = *(ulonglong *)(param_3 + 0x30);
  uVar11 = param_5[6] - param_5[6];
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) {
      iVar6 = 0x2f;
      goto LAB_1400032d9;
    }
  }
  else {
    iVar6 = 0x5c;
LAB_1400032d9:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar6);
  }
  FUN_140001d50(5);
  iVar6 = 0;
  local_38 = 0;
  if (*param_5 != 0) {
    do {
      if ((int)uVar8 == local_38) {
        local_40 = uVar11;
      }
      uVar9 = param_5[(uVar8 + 1) * 6];
      if (uVar11 == 0) {
        if (uVar1 - uVar10 <= uVar9) {
          uVar9 = uVar1 - uVar10;
        }
      }
      else {
        uVar5 = uVar9 - uVar11;
        uVar11 = 0;
        uVar9 = uVar1;
        if (uVar5 < uVar1) {
          uVar9 = uVar5;
        }
      }
      uVar10 = uVar10 + uVar9;
      iVar6 = iVar6 + 1;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar4 != (char *)0x0) {
          iVar7 = 0x2f;
          goto LAB_1400033ae;
        }
      }
      else {
        iVar7 = 0x5c;
LAB_1400033ae:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar7);
      }
      FUN_140001d50(5);
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar4 != (char *)0x0) {
          iVar7 = 0x2f;
          goto LAB_140003426;
        }
      }
      else {
        iVar7 = 0x5c;
LAB_140003426:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar7);
      }
      FUN_140001d50(5);
      uVar5 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar5;
      if (uVar1 <= uVar10) {
        local_30 = param_5;
        local_3c = uVar9;
        local_34 = iVar6;
        break;
      }
    } while (uVar5 < *param_5);
  }
  lVar3 = FUN_14000a25c(lVar3,&local_40,uVar2,(ulonglong)uVar1,*(byte *)(param_3 + 0x38),'\0');
  if (lVar3 != 0) goto LAB_140003545;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) {
      iVar6 = 0x2f;
      goto LAB_140003510;
    }
  }
  else {
    iVar6 = 0x5c;
LAB_140003510:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar6);
  }
  lVar3 = FUN_140001d50(1);
LAB_140003545:
  return CONCAT71((int7)((ulonglong)lVar3 >> 8),1);
}



// =============================================================================
// Function: FUN_140003570 @ 140003570
// =============================================================================

undefined8
FUN_140003570(undefined8 param_1,undefined8 param_2,longlong param_3,undefined8 param_4,
             uint *param_5)

{
  uint uVar1;
  ulonglong uVar2;
  uint uVar3;
  uint uVar4;
  longlong lVar5;
  char *pcVar6;
  ulonglong uVar7;
  uint uVar8;
  int iVar10;
  ulonglong uVar11;
  uint uVar12;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint *local_38;
  ulonglong uVar9;
  ulonglong uVar13;
  
  lVar5 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,PTR_DAT_140019018);
  uVar1 = *(uint *)(param_3 + 4);
  uVar7 = 0;
  uVar2 = *(ulonglong *)(param_3 + 0x30);
  local_40 = 0;
  uVar9 = uVar7;
  uVar11 = uVar7;
  uVar13 = uVar7;
  if (*param_5 != 0) {
    do {
      if ((int)uVar9 == (int)uVar7) {
        local_48 = 0;
      }
      uVar4 = uVar1 - (int)uVar13;
      uVar3 = param_5[(uVar9 + 1) * 6];
      if (uVar4 <= param_5[(uVar9 + 1) * 6]) {
        uVar3 = uVar4;
      }
      uVar4 = (int)uVar11 + 1;
      uVar11 = (ulonglong)uVar4;
      uVar12 = (int)uVar13 + uVar3;
      uVar13 = (ulonglong)uVar12;
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar6 == (char *)0x0) {
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar6 != (char *)0x0) {
          iVar10 = 0x2f;
          goto LAB_14000365e;
        }
      }
      else {
        iVar10 = 0x5c;
LAB_14000365e:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar10);
      }
      FUN_140001d50(5);
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar6 == (char *)0x0) {
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar6 != (char *)0x0) {
          iVar10 = 0x2f;
          goto LAB_1400036d6;
        }
      }
      else {
        iVar10 = 0x5c;
LAB_1400036d6:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar10);
      }
      FUN_140001d50(5);
      uVar8 = (int)uVar9 + 1;
      uVar9 = (ulonglong)uVar8;
      if (uVar1 <= uVar12) {
        local_38 = param_5;
        local_44 = uVar3;
        local_3c = uVar4;
        break;
      }
      if (*param_5 <= uVar8) break;
      uVar7 = (ulonglong)local_40;
    } while( true );
  }
  lVar5 = FUN_14000a25c(lVar5,&local_48,uVar2,(ulonglong)uVar1,*(byte *)(param_3 + 0x38),'\x01');
  if (lVar5 != 0) goto LAB_1400037e4;
  iVar10 = 0x5c;
  pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar6 == (char *)0x0) {
    iVar10 = 0x2f;
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar6 != (char *)0x0) goto LAB_1400037ae;
  }
  else {
LAB_1400037ae:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar10);
  }
  lVar5 = FUN_140001d50(1);
LAB_1400037e4:
  return CONCAT71((int7)((ulonglong)lVar5 >> 8),1);
}



// =============================================================================
// Function: FUN_140003810 @ 140003810
// =============================================================================

undefined8
FUN_140003810(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             uint *param_5)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  uint *puVar6;
  char *pcVar7;
  longlong lVar8;
  ulonglong uVar9;
  uint uVar10;
  uint uVar11;
  ulonglong uVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  int _Ch;
  uint local_64;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint *local_30;
  ulonglong uVar12;
  
  uVar9 = 0;
  lVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,PTR_DAT_140019018);
  plVar5 = (longlong *)
           (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_1400190a0);
  local_64 = 0;
  lVar8 = *plVar5;
  uVar1 = *(uint *)(lVar8 + 0x28);
  lVar3 = *(longlong *)(lVar8 + 0x30);
  uVar2 = *(uint *)(lVar8 + 4);
  uVar12 = uVar9;
  uVar13 = uVar9;
  puVar6 = param_5;
  do {
    puVar6 = puVar6 + 6;
    uVar10 = (int)uVar12 + *puVar6;
    uVar12 = (ulonglong)uVar10;
    uVar16 = (uint)uVar13;
    if (*(uint *)(lVar8 + 8) <= uVar10) {
      uVar10 = (param_5[uVar13 * 6 + 6] - uVar10) + *(uint *)(lVar8 + 8);
      iVar17 = 0x5c;
      pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      iVar15 = 0x2f;
      if ((pcVar7 != (char *)0x0) ||
         (pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f), iVar17 = iVar15, pcVar7 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar17);
      }
      FUN_140001d50(5);
      uVar12 = uVar13;
      local_38 = uVar16;
      if (uVar16 < *param_5) goto LAB_140003a0b;
      goto LAB_140003ba4;
    }
    uVar13 = (ulonglong)(uVar16 + 1);
  } while (uVar16 + 1 <= *param_5);
  iVar17 = 0x5c;
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar7 == (char *)0x0) {
    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar7 != (char *)0x0) {
      iVar17 = 0x2f;
      goto LAB_140003902;
    }
  }
  else {
LAB_140003902:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar17);
  }
  lVar8 = FUN_140001d50(1);
LAB_140003c2d:
  return CONCAT71((int7)((ulonglong)lVar8 >> 8),(char)uVar9);
LAB_140003a0b:
  if ((int)uVar12 == (int)uVar13) {
    local_40 = uVar10;
  }
  uVar16 = param_5[(uVar12 + 1) * 6];
  if (uVar10 == 0) {
    if (uVar2 - local_64 <= uVar16) {
      uVar16 = uVar2 - local_64;
    }
  }
  else {
    uVar11 = uVar16 - uVar10;
    uVar10 = 0;
    uVar16 = uVar2;
    if (uVar11 < uVar2) {
      uVar16 = uVar11;
    }
  }
  local_64 = local_64 + uVar16;
  uVar11 = (int)uVar9 + 1;
  _Ch = 0x5c;
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  iVar17 = _Ch;
  if ((pcVar7 != (char *)0x0) ||
     (pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f), iVar17 = iVar15, pcVar7 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar17);
  }
  FUN_140001d50(5);
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if ((pcVar7 != (char *)0x0) ||
     (pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f), _Ch = iVar15, pcVar7 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,_Ch);
  }
  FUN_140001d50(5);
  uVar14 = (int)uVar12 + 1;
  uVar12 = (ulonglong)uVar14;
  if (local_64 < uVar2) {
    if (*param_5 <= uVar14) goto LAB_140003ba4;
    uVar13 = (ulonglong)local_38;
    uVar9 = (ulonglong)uVar11;
    goto LAB_140003a0b;
  }
  local_30 = param_5;
  local_3c = uVar16;
  local_34 = uVar11;
LAB_140003ba4:
  lVar8 = FUN_14000a170(lVar4,&local_40,(ulonglong)uVar1 + lVar3,(ulonglong)uVar2,'\0');
  if (lVar8 == 0) {
    iVar17 = 0x5c;
    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if ((pcVar7 != (char *)0x0) ||
       (pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f), iVar17 = iVar15, pcVar7 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar17);
    }
    uVar9 = FUN_140001d50(1);
    return uVar9 & 0xffffffffffffff00;
  }
  uVar9 = 1;
  goto LAB_140003c2d;
}



// =============================================================================
// Function: FUN_140003c60 @ 140003c60
// =============================================================================

undefined8
FUN_140003c60(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             uint *param_5)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  uint *puVar6;
  char *pcVar7;
  longlong lVar8;
  ulonglong uVar9;
  uint uVar10;
  ulonglong uVar11;
  uint uVar12;
  uint uVar13;
  ulonglong uVar14;
  int iVar15;
  uint uVar16;
  uint uVar17;
  ulonglong uVar18;
  uint uVar19;
  int iVar20;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint *local_30;
  
  uVar14 = 0;
  lVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,PTR_DAT_140019018);
  plVar5 = (longlong *)
           (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_1400190a0);
  lVar8 = *plVar5;
  uVar1 = *(uint *)(lVar8 + 0x28);
  lVar3 = *(longlong *)(lVar8 + 0x30);
  uVar2 = *(uint *)(lVar8 + 4);
  uVar9 = uVar14;
  uVar11 = uVar14;
  puVar6 = param_5;
  do {
    puVar6 = puVar6 + 6;
    uVar12 = (int)uVar9 + *puVar6;
    uVar9 = (ulonglong)uVar12;
    local_38 = (uint)uVar11;
    if (*(uint *)(lVar8 + 8) <= uVar12) {
      iVar15 = 0x2f;
      uVar19 = (param_5[uVar11 * 6 + 6] - uVar12) + *(uint *)(lVar8 + 8);
      uVar9 = uVar11;
      uVar18 = uVar14;
      uVar12 = local_3c;
      uVar10 = local_34;
      puVar6 = local_30;
      if (local_38 < *param_5) goto LAB_140003dd7;
      goto LAB_140003f69;
    }
    uVar11 = (ulonglong)(local_38 + 1);
  } while (local_38 + 1 <= *param_5);
  iVar15 = 0x5c;
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar7 == (char *)0x0) {
    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar7 != (char *)0x0) {
      iVar15 = 0x2f;
      goto LAB_140003d54;
    }
  }
  else {
LAB_140003d54:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar15);
  }
  lVar8 = FUN_140001d50(1);
LAB_140003ff2:
  return CONCAT71((int7)((ulonglong)lVar8 >> 8),(char)uVar14);
LAB_140003dd7:
  if ((int)uVar9 == (int)uVar11) {
    local_40 = uVar19;
  }
  uVar12 = param_5[(uVar9 + 1) * 6];
  if (uVar19 == 0) {
    uVar10 = uVar2 - (int)uVar18;
    if (uVar10 <= uVar12) {
      uVar12 = uVar10;
    }
  }
  else {
    uVar10 = uVar12 - uVar19;
    uVar19 = 0;
    uVar12 = uVar2;
    if (uVar10 < uVar2) {
      uVar12 = uVar10;
    }
  }
  uVar13 = (int)uVar14 + 1;
  uVar17 = (int)uVar18 + uVar12;
  iVar20 = 0x5c;
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if ((pcVar7 != (char *)0x0) ||
     (pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f), iVar20 = iVar15, pcVar7 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar20);
  }
  FUN_140001d50(5);
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar7 == (char *)0x0) {
    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    iVar20 = iVar15;
    if (pcVar7 != (char *)0x0) goto LAB_140003ed0;
  }
  else {
    iVar20 = 0x5c;
LAB_140003ed0:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar20);
  }
  FUN_140001d50(5);
  uVar16 = (int)uVar9 + 1;
  uVar9 = (ulonglong)uVar16;
  uVar18 = (ulonglong)uVar17;
  uVar10 = uVar13;
  puVar6 = param_5;
  if ((uVar2 <= uVar17) ||
     (uVar12 = local_3c, uVar10 = local_34, puVar6 = local_30, *param_5 <= uVar16))
  goto LAB_140003f69;
  uVar11 = (ulonglong)local_38;
  uVar14 = (ulonglong)uVar13;
  goto LAB_140003dd7;
LAB_140003f69:
  local_30 = puVar6;
  local_34 = uVar10;
  local_3c = uVar12;
  lVar8 = FUN_14000a170(lVar4,&local_40,(ulonglong)uVar1 + lVar3,(ulonglong)uVar2,'\x01');
  if (lVar8 == 0) {
    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar7 == (char *)0x0) {
      pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar7 == (char *)0x0) goto LAB_140003fc0;
    }
    else {
      iVar15 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar15);
LAB_140003fc0:
    uVar9 = FUN_140001d50(1);
    return uVar9 & 0xffffffffffffff00;
  }
  uVar14 = 1;
  goto LAB_140003ff2;
}



// =============================================================================
// Function: FUN_140004018 @ 140004018
// =============================================================================

int FUN_140004018(longlong param_1,undefined8 param_2,undefined8 param_3,int *param_4)

{
  byte bVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  code *pcVar4;
  char *pcVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong lVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  int iVar12;
  int iVar13;
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [24];
  char *local_38;
  undefined8 local_30;
  uint local_28;
  int local_20;
  
  puVar10 = auStack_58;
  if (*(byte *)(param_4 + 1) < 0x10) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xf48));
    plVar8 = *(longlong **)(param_1 + 0xf40);
    plVar6 = (longlong *)*plVar8;
    if (plVar6 == plVar8) {
LAB_140004118:
      plVar7 = (longlong *)ExAllocatePool2(0x40,0x98,0x75657665);
      if (plVar7 == (longlong *)0x0) {
        (*(code *)PTR__guard_dispatch_icall_140016240)
                  (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xf48));
        iVar12 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar12 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) goto LAB_140004188;
        }
        else {
LAB_140004188:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar12);
        }
        local_20 = *param_4;
        bVar1 = *(byte *)(param_4 + 1);
        local_30 = *(undefined8 *)(param_4 + 2);
        local_38 = " out of resource event 0x%llx, index %d, pid %d\n";
        goto LAB_1400040a1;
      }
      *(undefined2 *)((longlong)plVar7 + 4) = 0;
      FUN_140011880(plVar7 + 1,0,(undefined1 *)0x80);
      lVar9 = *(longlong *)(param_1 + 0xf40);
      plVar8 = plVar7 + 0x11;
      plVar6 = *(longlong **)(lVar9 + 8);
      if (*plVar6 != lVar9) {
        lVar9 = 3;
        pcVar4 = (code *)swi(0x29);
        plVar8 = (longlong *)(*pcVar4)();
        puVar10 = auStack_50;
      }
      *plVar8 = lVar9;
      plVar8[1] = (longlong)plVar6;
      *plVar6 = (longlong)plVar8;
      *(longlong **)(lVar9 + 8) = plVar8;
      *(int *)(param_1 + 0xf58) = *(int *)(param_1 + 0xf58) + 1;
      puVar11 = puVar10;
    }
    else {
      do {
        plVar7 = plVar6 + -0x11;
        if (*param_4 == (int)plVar6[-0x11]) break;
        plVar6 = (longlong *)*plVar6;
        plVar7 = (longlong *)0x0;
      } while (plVar6 != plVar8);
      puVar11 = auStack_58;
      if (plVar7 == (longlong *)0x0) goto LAB_140004118;
    }
    uVar2 = *(undefined8 *)(param_1 + 0xf48);
    *(undefined8 *)(puVar11 + -8) = 0x140004225;
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar2);
    bVar1 = *(byte *)(param_4 + 1);
    *(undefined8 *)(puVar11 + 0x28) = 0;
    uVar2 = *(undefined8 *)ExEventObjectType_exref;
    *(longlong **)(puVar11 + 0x20) = plVar7 + (ulonglong)bVar1 + 1;
    uVar3 = *(undefined8 *)(param_4 + 2);
    *(undefined8 *)(puVar11 + -8) = 0x140004256;
    iVar12 = ObReferenceObjectByHandle(uVar3,0x100002,uVar2,1);
    if (-1 < iVar12) {
      *(ushort *)((longlong)plVar7 + 4) =
           *(ushort *)((longlong)plVar7 + 4) | (ushort)(1 << (*(byte *)(param_4 + 1) & 0x1f));
      *(int *)plVar7 = *param_4;
      if ((char)param_4[1] == '\x01') {
        *(undefined8 *)(puVar11 + -8) = 0x14000430b;
        iVar13 = FUN_1400064fc(param_1 + 0xf98);
        if (iVar13 != 0) {
          lVar9 = plVar7[2];
          *(undefined8 *)(puVar11 + -8) = 0x14000431d;
          FUN_14000b634(lVar9);
        }
      }
      iVar13 = 0x5c;
      *(undefined8 *)(puVar11 + -8) = 0x140004333;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar13 = 0x2f;
        *(undefined8 *)(puVar11 + -8) = 0x140004345;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_140004358;
      }
      *(undefined8 *)(puVar11 + -8) = 0x140004354;
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar13);
LAB_140004358:
      bVar1 = *(byte *)(param_4 + 1);
      *(int *)(puVar11 + 0x30) = *param_4;
      *(uint *)(puVar11 + 0x28) = (uint)bVar1;
      *(char **)(puVar11 + 0x20) = " Register event index %d pid %d\n";
      *(undefined8 *)(puVar11 + -8) = 0x14000438c;
      FUN_140001d50(5);
      return iVar12;
    }
    iVar13 = 0x5c;
    *(undefined8 *)(puVar11 + -8) = 0x14000427a;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      iVar13 = 0x2f;
      *(undefined8 *)(puVar11 + -8) = 0x14000428c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_14000429f;
    }
    *(undefined8 *)(puVar11 + -8) = 0x14000429b;
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar13);
LAB_14000429f:
    bVar1 = *(byte *)(param_4 + 1);
    *(int *)(puVar11 + 0x40) = *param_4;
    uVar2 = *(undefined8 *)(param_4 + 2);
    *(uint *)(puVar11 + 0x38) = (uint)bVar1;
    *(undefined8 *)(puVar11 + 0x30) = uVar2;
    *(int *)(puVar11 + 0x28) = iVar12;
    *(char **)(puVar11 + 0x20) =
         " ObReferenceObjectByHandle failed (status:0x%x) User event 0x%x index %d pid %d\n";
    *(undefined8 *)(puVar11 + -8) = 0x1400042e1;
    FUN_140001d50(1);
    return iVar12;
  }
  iVar12 = 0x5c;
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar5 == (char *)0x0) {
    iVar12 = 0x2f;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar5 != (char *)0x0) goto LAB_140004072;
  }
  else {
LAB_140004072:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar12);
  }
  local_20 = *param_4;
  bVar1 = *(byte *)(param_4 + 1);
  local_30 = *(undefined8 *)(param_4 + 2);
  local_38 = " failed overflow User event 0x%llx index %d pid %d\n";
LAB_1400040a1:
  local_28 = (uint)bVar1;
  FUN_140001d50(1);
  return -0x3fffffff;
}



// =============================================================================
// Function: FUN_1400043ac @ 1400043ac
// =============================================================================

undefined8 FUN_1400043ac(longlong param_1,undefined8 param_2,undefined8 param_3,int *param_4)

{
  byte bVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 uVar4;
  code *pcVar5;
  char *pcVar6;
  longlong *plVar7;
  ushort uVar8;
  longlong *plVar9;
  undefined1 *puVar10;
  int iVar11;
  undefined1 auStack_48 [8];
  undefined1 auStack_40 [24];
  char *local_28;
  undefined8 local_20;
  uint local_18;
  
  if (0xf < *(byte *)(param_4 + 1)) {
    iVar11 = 0x5c;
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar6 == (char *)0x0) {
      iVar11 = 0x2f;
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar6 == (char *)0x0) goto LAB_140004409;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar11);
LAB_140004409:
    local_18 = (uint)*(byte *)(param_4 + 1);
    local_20 = *(undefined8 *)(param_4 + 2);
    local_28 = " failed overflow User event 0x%llx index %d\n";
    FUN_140001d50(1);
    return 0xc0000001;
  }
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xf48));
  plVar2 = *(longlong **)(param_1 + 0xf40);
  plVar7 = (longlong *)*plVar2;
  puVar10 = auStack_48;
  if (plVar7 != plVar2) {
    do {
      plVar9 = plVar7 + -0x11;
      if (*param_4 == (int)plVar7[-0x11]) break;
      plVar7 = (longlong *)*plVar7;
      plVar9 = (longlong *)0x0;
    } while (plVar7 != plVar2);
    puVar10 = auStack_48;
    if (plVar9 != (longlong *)0x0) {
      ObfDereferenceObject(plVar9[(ulonglong)*(byte *)(param_4 + 1) + 1]);
      plVar9[(ulonglong)*(byte *)(param_4 + 1) + 1] = 0;
      uVar8 = *(ushort *)((longlong)plVar9 + 4) & ~(ushort)(1 << (*(byte *)(param_4 + 1) & 0x1f));
      *(ushort *)((longlong)plVar9 + 4) = uVar8;
      if (uVar8 == 0) {
        plVar2 = plVar9 + 0x11;
        lVar3 = *plVar2;
        if ((*(longlong **)(lVar3 + 8) != plVar2) ||
           (plVar7 = (longlong *)plVar9[0x12], (longlong *)*plVar7 != plVar2)) {
          pcVar5 = (code *)swi(0x29);
          (*pcVar5)(3);
          puVar10 = auStack_40;
          goto LAB_1400045a8;
        }
        *plVar7 = lVar3;
        *(longlong **)(lVar3 + 8) = plVar7;
        ExFreePoolWithTag(plVar9,0);
        *(int *)(param_1 + 0xf58) = *(int *)(param_1 + 0xf58) + -1;
      }
      (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xf48))
      ;
      iVar11 = 0x5c;
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar6 == (char *)0x0) {
        iVar11 = 0x2f;
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar6 == (char *)0x0) goto LAB_140004564;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar11);
LAB_140004564:
      local_18 = *param_4;
      local_20 = CONCAT44(local_20._4_4_,(uint)*(byte *)(param_4 + 1));
      local_28 = " Unregister event index %d pid %d\n";
      FUN_140001d50(5);
      return 0;
    }
  }
LAB_1400045a8:
  uVar4 = *(undefined8 *)(param_1 + 0xf48);
  *(undefined8 *)(puVar10 + -8) = 0x1400045ca;
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar4);
  iVar11 = 0x5c;
  *(undefined8 *)(puVar10 + -8) = 0x1400045e0;
  pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar6 == (char *)0x0) {
    iVar11 = 0x2f;
    *(undefined8 *)(puVar10 + -8) = 0x1400045f2;
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar6 == (char *)0x0) goto LAB_140004605;
  }
  *(undefined8 *)(puVar10 + -8) = 0x140004601;
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
          ,iVar11);
LAB_140004605:
  bVar1 = *(byte *)(param_4 + 1);
  *(int *)(puVar10 + 0x38) = *param_4;
  uVar4 = *(undefined8 *)(param_4 + 2);
  *(uint *)(puVar10 + 0x30) = (uint)bVar1;
  *(undefined8 *)(puVar10 + 0x28) = uVar4;
  *(char **)(puVar10 + 0x20) = " User event 0x%llx index %d pid %d already free\n";
  *(undefined8 *)(puVar10 + -8) = 0x140004644;
  FUN_140001d50(2);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_140004660 @ 140004660
// =============================================================================

ulonglong FUN_140004660(longlong param_1)

{
  ulonglong uVar1;
  char *pcVar2;
  int _Ch;
  
  uVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),&DAT_140016370,param_1 + 0xd68,
                     0x40,1,0);
  if (-1 < (int)uVar1) {
    return uVar1;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_1400046fd;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,_Ch);
LAB_1400046fd:
  FUN_140001d50(1);
  return uVar1 & 0xffffffff;
}



// =============================================================================
// Function: FUN_140004734 @ 140004734
// =============================================================================

/* WARNING: Switch with 1 destination removed at 0x00014000482a */

void FUN_140004734(longlong param_1)

{
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdc8));
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd0));
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd8));
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde0));
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde8));
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdf0));
                    /* WARNING: Could not recover jumptable at 0x000140011850. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(DAT_14001a9d8 + 0x680))(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdf8));
  return;
}



// =============================================================================
// Function: FUN_140004834 @ 140004834
// =============================================================================

void FUN_140004834(longlong param_1)

{
  FUN_1400220cc(param_1);
  FUN_140004734(param_1);
  FUN_14000a7c4(param_1);
  return;
}



// =============================================================================
// Function: FUN_140004858 @ 140004858
// =============================================================================

void FUN_140004858(longlong param_1,undefined4 *param_2)

{
  char *pcVar1;
  int iVar2;
  undefined8 uVar3;
  undefined2 local_res10 [4];
  undefined4 local_res18 [2];
  uint local_res20 [2];
  
  local_res20[0] = 0;
  local_res18[0] = 0;
  local_res10[0] = 0;
  FUN_14000593c(param_1,'\0',4,0x50,local_res20);
  if ((local_res20[0] & 0x800000) == 0) {
    FUN_14000593c(param_1,'\0',4,0x54,local_res18);
    uVar3 = 0x58;
    *param_2 = local_res18[0];
    iVar2 = 4;
    param_2[1] = 0;
  }
  else {
    FUN_14000593c(param_1,'\0',4,0x54,local_res18);
    *param_2 = local_res18[0];
    FUN_14000593c(param_1,'\0',4,0x58,local_res18);
    uVar3 = 0x5c;
    param_2[1] = local_res18[0];
    iVar2 = 2;
  }
  FUN_14000593c(param_1,'\0',iVar2,uVar3,local_res10);
  *(undefined2 *)(param_2 + 2) = local_res10[0];
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_140004959;
    iVar2 = 0x2f;
  }
  else {
    iVar2 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar2);
LAB_140004959:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14000499c @ 14000499c
// =============================================================================

void FUN_14000499c(longlong param_1)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  byte bVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  uint local_res8 [2];
  undefined8 local_res10;
  undefined8 local_48;
  undefined8 uStack_40;
  
  local_res8[0] = 0xffffffff;
  lVar6 = param_1 + 0xe38;
  local_res10 = 0xfffffffffffe7960;
  *(undefined1 *)(param_1 + 0xdb8) = 0;
  *(undefined8 *)(param_1 + 0xfc0) = 0;
  local_48 = 0;
  uStack_40 = 0;
  lVar7 = 6;
  *(undefined8 *)(param_1 + 0x1088) = 0;
  do {
    FUN_14000b634(lVar6 + -0x18);
    FUN_14000a438(lVar6);
    lVar6 = lVar6 + 0x30;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  FUN_1400065ac(param_1 + 0xf98);
  KeDelayExecutionThread(0,0,&local_res10);
  FUN_14000593c(param_1,'\0',4,0x7c,local_res8);
  FUN_14000e0d4(param_1,(byte)local_res8[0] & 0xf);
  FUN_14000593c(param_1,'\0',4,4,local_res8);
  iVar5 = 0x5c;
  iVar8 = 0x2f;
  if ((*(char *)(param_1 + 0xf68) != '\0') && ((local_res8[0] & 6) == 0)) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if ((pcVar3 != (char *)0x0) ||
       (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x2f), iVar5 = iVar8, pcVar3 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
              ,iVar5);
    }
    FUN_140001d50(3);
    FUN_140010d58(param_1,'\0');
  }
  bVar4 = 0;
  do {
    KeDelayExecutionThread(0,0,&local_res10);
    FUN_14000593c(param_1,'\0',4,4,local_res8);
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      iVar5 = iVar8;
      if (pcVar3 != (char *)0x0) goto LAB_140004b57;
    }
    else {
      iVar5 = 0x5c;
LAB_140004b57:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
              ,iVar5);
    }
    FUN_140001d50(3);
    if ((((local_res8[0] & 6) != 0) && (local_res8[0] != 0xffffffff)) ||
       (bVar4 = bVar4 + 1, 8 < bVar4)) {
      if ((bVar4 < 9) || (((local_res8[0] & 6) != 0 && (local_res8[0] != 0xffffffff)))) {
        *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) | 1;
        if (*(char *)(param_1 + 0xf68) != '\0') {
          FUN_14000593c(param_1,'\x01',4,0x2c,param_1 + 0xf60);
        }
        if (*(byte *)(param_1 + 0x99) < 3) {
          return;
        }
        local_res8[0] = 0;
        if (*(char *)(param_1 + 0x98) == '\0') {
          FUN_1400056cc(param_1,2,'\x01',4,0x7300114,local_res8);
          local_res8[0] = 0;
          FUN_1400056cc(param_1,2,'\x01',4,0x7300118,local_res8);
          local_res8[0] = 0;
          FUN_1400056cc(param_1,2,'\x01',4,0x7300100,local_res8);
          bVar4 = 2;
          uVar2 = 0x7300104;
        }
        else {
          FUN_1400056cc(param_1,4,'\x01',4,0x300114,local_res8);
          local_res8[0] = 0;
          FUN_1400056cc(param_1,4,'\x01',4,0x300118,local_res8);
          local_res8[0] = 0;
          FUN_1400056cc(param_1,4,'\x01',4,0x300100,local_res8);
          bVar4 = 4;
          uVar2 = 0x300104;
        }
        local_res8[0] = 0xc0000000;
        FUN_1400056cc(param_1,bVar4,'\x01',4,uVar2,local_res8);
        FUN_140023508(param_1);
        FUN_140004858(param_1,(undefined4 *)&local_48);
        iVar5 = 0x5c;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if ((pcVar3 != (char *)0x0) ||
           (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f), iVar5 = iVar8, pcVar3 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar5);
        }
        FUN_140001d50(5);
        cVar1 = *(char *)(param_1 + 0x98);
        bVar4 = (-(cVar1 != '\0') & 2U) + 2;
        FUN_1400056cc(param_1,bVar4,'\x01',4,(-(uint)(cVar1 != '\0') & 0xf9000000) + 0x7000054,
                      (undefined4 *)&local_48);
        FUN_1400056cc(param_1,bVar4,'\x01',4,(-(uint)(cVar1 != '\0') & 0xf9000000) + 0x7000058,
                      (undefined4 *)((longlong)&local_48 + 4));
        FUN_1400056cc(param_1,bVar4,'\x01',4,(-(uint)(cVar1 != '\0') & 0xf9000000) + 0x700005c,
                      (undefined4 *)&uStack_40);
        local_res8[0] = 0x1db;
        FUN_14000593c(param_1,'\x01',2,0x52,local_res8);
        local_res8[0] = 0;
        FUN_14000593c(param_1,'\x01',4,0x60,local_res8);
        iVar5 = 0x5c;
        *(undefined4 *)(param_1 + 0x8b4) = local_48._4_4_;
        *(undefined4 *)(param_1 + 0x8b0) = (undefined4)local_48;
        *(undefined2 *)(param_1 + 0x8b8) = (undefined2)uStack_40;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar3 != (char *)0x0) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                    ,0x2f);
          }
        }
        else {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,0x5c);
        }
        FUN_140001d50(5);
        iVar8 = FUN_140006ca8((longlong *)(param_1 + 0x128));
        if (iVar8 == 0) {
          if (*(char *)(param_1 + 0x98) != '\0') {
            return;
          }
          local_res8[0] = 0;
          FUN_1400056cc(param_1,4,'\0',4,0x21018,local_res8);
          if ((local_res8[0] & 0xf0000) == 0x70000) {
            return;
          }
          local_res8[0] = 0x707071f;
          FUN_1400056cc(param_1,4,'\x01',4,0x21018,local_res8);
          return;
        }
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if ((pcVar3 != (char *)0x0) ||
           (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f), iVar5 = 0x2f, pcVar3 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar5);
        }
        FUN_140001d50(1);
      }
      else {
        iVar5 = 0x5c;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if ((pcVar3 != (char *)0x0) ||
           (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f), iVar5 = iVar8, pcVar3 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar5);
        }
        FUN_140001d50(1);
        *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
      }
      iVar5 = 0x5c;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x5c);
      if ((pcVar3 != (char *)0x0) ||
         (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f), iVar5 = 0x2f, pcVar3 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar5);
      }
      FUN_140001d50(1);
      return;
    }
  } while( true );
}



// =============================================================================
// Function: FUN_1400050d8 @ 1400050d8
// =============================================================================

void FUN_1400050d8(longlong param_1)

{
  char cVar1;
  undefined8 uVar2;
  char *pcVar3;
  ulonglong uVar4;
  byte bVar5;
  int iVar6;
  int _Ch;
  uint local_res10 [2];
  undefined8 local_res18;
  
  local_res18 = 0xfffffffffffe7960;
  local_res10[0] = 0xffffffff;
  uVar2 = FUN_14000c348(param_1);
  if ((int)uVar2 == 0) {
    *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) | 2;
    FUN_14000593c(param_1,'\0',4,4,local_res10);
    if (((local_res10[0] & 6) == 0) || (local_res10[0] == 0xffffffff)) {
      iVar6 = 0x5c;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x5c);
      if ((pcVar3 != (char *)0x0) ||
         (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f), iVar6 = 0x2f, pcVar3 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar6);
      }
      FUN_140001d50(3);
      *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
    }
    else {
      uVar2 = FUN_14000f004(param_1);
      if ((int)uVar2 == 0) {
        uVar2 = FUN_14002266c(param_1);
        iVar6 = 0x2f;
        if ((int)uVar2 < 0) {
          _Ch = 0x5c;
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x5c);
          if ((pcVar3 != (char *)0x0) ||
             (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x2f), _Ch = iVar6, pcVar3 != (char *)0x0)) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                    ,_Ch);
          }
          FUN_140001d50(1);
        }
        uVar2 = FUN_14000e45c(param_1);
        if ((int)uVar2 == 0) {
          if (*(longlong *)(param_1 + 0xf70) == 0) {
            *(undefined4 *)(param_1 + 0xfc8) = 0;
            *(undefined4 *)(param_1 + 0xfd8) = 0;
            *(undefined4 *)(param_1 + 0xfcc) = 0x1e;
            if ((0xfffffff < *(uint *)(param_1 + 0xf0)) ||
               (uVar4 = 5, *(short *)(param_1 + 0xee) == 7)) {
              uVar4 = 0x1d;
            }
            *(int *)(param_1 + 0xfd0) = (int)uVar4;
            uVar2 = FUN_140010720(param_1,uVar4);
            if ((int)uVar2 == 0) {
              *(undefined4 *)(param_1 + 0xfd0) = 0x1d;
              if ((*(char *)(param_1 + 0xf68) != '\0') ||
                 (uVar2 = FUN_14000fb18(param_1,1), (int)uVar2 == 0)) {
LAB_1400054f9:
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x5c);
                if (pcVar3 == (char *)0x0) {
                  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                   ,0x2f);
                  if (pcVar3 == (char *)0x0) goto LAB_14000552b;
                }
                else {
                  iVar6 = 0x5c;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                        ,iVar6);
LAB_14000552b:
                FUN_140001d50(3);
                KeDelayExecutionThread(0,0,&local_res18);
                cVar1 = *(char *)(param_1 + 0x98);
                local_res10[0] = 0xf000f;
                bVar5 = (-(cVar1 != '\0') & 2U) + 2;
                FUN_1400056cc(param_1,bVar5,'\x01',4,
                              (-(uint)(cVar1 != '\0') & 0xf9000000) + 0x7380058,local_res10);
                FUN_1400056cc(param_1,bVar5,'\x01',4,
                              (-(uint)(cVar1 != '\0') & 0xf9000000) + 0x73800ac,local_res10);
                return;
              }
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar3 == (char *)0x0) {
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar3 == (char *)0x0) goto LAB_1400053ab;
              }
              else {
                iVar6 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar6);
            }
            else {
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar3 == (char *)0x0) {
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar3 == (char *)0x0) goto LAB_1400053ab;
              }
              else {
                iVar6 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar6);
            }
          }
          else {
            uVar2 = FUN_14000fb18(param_1,*(int *)(param_1 + 0xfd8));
            if ((int)uVar2 == 0) {
              uVar2 = FUN_140010720(param_1,(ulonglong)*(uint *)(param_1 + 0xfd0));
              if ((int)uVar2 == 0) goto LAB_1400054f9;
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar3 == (char *)0x0) {
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar3 == (char *)0x0) goto LAB_1400053ab;
              }
              else {
                iVar6 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar6);
            }
            else {
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar3 == (char *)0x0) {
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar3 == (char *)0x0) goto LAB_1400053ab;
              }
              else {
                iVar6 = 0x5c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar6);
            }
          }
LAB_1400053ab:
          FUN_140001d50(1);
          goto LAB_140005664;
        }
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar3 == (char *)0x0) goto LAB_140005218;
        }
        else {
          iVar6 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar6);
      }
      else {
        iVar6 = 0x5c;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if ((pcVar3 != (char *)0x0) ||
           (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f), iVar6 = 0x2f, pcVar3 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar6);
        }
      }
LAB_140005218:
      FUN_140001d50(1);
    }
  }
  else {
    iVar6 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if ((pcVar3 != (char *)0x0) ||
       (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x2f), iVar6 = 0x2f, pcVar3 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
              ,iVar6);
    }
    FUN_140001d50(1);
    *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffd;
  }
LAB_140005664:
  iVar6 = 0x2f;
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_140005696;
  }
  else {
    iVar6 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar6);
LAB_140005696:
  FUN_140001d50(1);
  return;
}



// =============================================================================
// Function: FUN_1400056cc @ 1400056cc
// =============================================================================

void FUN_1400056cc(longlong param_1,byte param_2,char param_3,int param_4,uint param_5,
                  undefined4 *param_6)

{
  longlong lVar1;
  char *pcVar2;
  ulonglong uVar3;
  int iVar4;
  
  iVar4 = 0x5c;
  if (4 < param_2 >> 1) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140005745;
      iVar4 = 0x2f;
    }
    else {
      iVar4 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar4);
LAB_140005745:
    FUN_140001d50(1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x20 + (ulonglong)(param_2 >> 1) * 8);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar4 = 0x2f;
      goto LAB_1400057ac;
    }
  }
  else {
LAB_1400057ac:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar4);
  }
  uVar3 = (ulonglong)param_5;
  FUN_140001d50(5);
  if (param_3 == '\0') {
    if (param_4 == 1) {
      *(undefined1 *)param_6 = *(undefined1 *)(uVar3 + lVar1);
      return;
    }
    if (param_4 == 2) {
      *(undefined2 *)param_6 = *(undefined2 *)(uVar3 + lVar1);
      return;
    }
    if (param_4 == 4) {
      *param_6 = *(undefined4 *)(uVar3 + lVar1);
      return;
    }
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_1400058cc;
      iVar4 = 0x2f;
    }
    else {
      iVar4 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar4);
  }
  else {
    if (param_4 == 1) {
      *(undefined1 *)(uVar3 + lVar1) = *(undefined1 *)param_6;
      return;
    }
    if (param_4 == 2) {
      *(undefined2 *)(uVar3 + lVar1) = *(undefined2 *)param_6;
      return;
    }
    if (param_4 == 4) {
      *(undefined4 *)(uVar3 + lVar1) = *param_6;
      return;
    }
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_1400058cc;
      iVar4 = 0x2f;
    }
    else {
      iVar4 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar4);
  }
LAB_1400058cc:
  FUN_140001d50(1);
  return;
}



// =============================================================================
// Function: FUN_14000593c @ 14000593c
// =============================================================================

void FUN_14000593c(longlong param_1,char param_2,int param_3,undefined8 param_4,undefined8 param_5)

{
  int iVar1;
  char *pcVar2;
  
  if (param_2 == '\0') {
    iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(*(undefined8 *)(param_1 + 0xd70),0);
    if (iVar1 == param_3) {
      return;
    }
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140005a25;
      iVar1 = 0x2f;
    }
    else {
      iVar1 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar1);
  }
  else {
    iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                      (*(undefined8 *)(param_1 + 0xd70),0,param_5,param_4,param_3);
    if (iVar1 == param_3) {
      return;
    }
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140005a25;
      iVar1 = 0x2f;
    }
    else {
      iVar1 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar1);
  }
LAB_140005a25:
  FUN_140001d50(1);
  return;
}



// =============================================================================
// Function: FUN_140005a54 @ 140005a54
// =============================================================================

void FUN_140005a54(longlong param_1,int param_2,byte param_3,int param_4)

{
  uint uVar1;
  
  uVar1 = 1 << (param_3 & 0x1f) & 0xff;
  if (param_4 == 1) {
    uVar1 = uVar1 << 0x10;
  }
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x58) = uVar1;
  }
  else {
    *(uint *)(param_1 + 0xac) = uVar1;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005a84 @ 140005a84
// =============================================================================

void FUN_140005a84(longlong param_1,byte *param_2,byte *param_3)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 8);
  *param_2 = (byte)uVar1 & 0xf;
  *param_3 = (byte)((uint)uVar1 >> 0x10) & 0xf;
  return;
}



// =============================================================================
// Function: FUN_140005a98 @ 140005a98
// =============================================================================

void FUN_140005a98(longlong param_1,int param_2,byte param_3,uint *param_4)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)((ulonglong)param_3 * 0x200 + 0x200 + param_1);
  }
  else {
    uVar1 = *(uint *)((ulonglong)param_3 * 0x200 + 0x300 + param_1);
  }
  *param_4 = uVar1 >> 5 & 3;
  return;
}



// =============================================================================
// Function: FUN_140005ac0 @ 140005ac0
// =============================================================================

void FUN_140005ac0(longlong param_1,int param_2,byte *param_3,byte *param_4,undefined4 *param_5,
                  undefined4 *param_6,undefined4 *param_7)

{
  uint uVar1;
  
  if (param_5 != (undefined4 *)0x0) {
    *param_5 = *(undefined4 *)(param_1 + 4 + (ulonglong)(uint)(param_2 * 6) * 4);
  }
  if (param_6 != (undefined4 *)0x0) {
    *param_6 = *(undefined4 *)(param_1 + 8 + (ulonglong)(uint)(param_2 * 6) * 4);
    param_6[1] = *(undefined4 *)(param_1 + 0xc + (ulonglong)(uint)(param_2 * 6) * 4);
  }
  if (param_7 != (undefined4 *)0x0) {
    *param_7 = *(undefined4 *)(param_1 + 0x10 + (ulonglong)(uint)(param_2 * 6) * 4);
    param_7[1] = *(undefined4 *)(param_1 + 0x14 + (ulonglong)(uint)(param_2 * 6) * 4);
  }
  if ((param_3 != (byte *)0x0) || (param_4 != (byte *)0x0)) {
    uVar1 = *(uint *)(param_1 + (ulonglong)(uint)(param_2 * 6) * 4);
    if (param_3 != (byte *)0x0) {
      *param_3 = (byte)uVar1 & 1;
    }
    if (param_4 != (byte *)0x0) {
      *param_4 = (byte)(uVar1 >> 4) & 1;
    }
  }
  return;
}



// =============================================================================
// Function: FUN_140005b58 @ 140005b58
// =============================================================================

void FUN_140005b58(longlong param_1,int param_2,byte param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  longlong lVar2;
  
  lVar2 = (ulonglong)param_3 * 0x200;
  if (param_2 == 0) {
    *param_4 = *(undefined4 *)(lVar2 + 0x21c + param_1);
    uVar1 = *(undefined4 *)(lVar2 + 0x220 + param_1);
  }
  else {
    *param_4 = *(undefined4 *)(lVar2 + 0x31c + param_1);
    uVar1 = *(undefined4 *)(lVar2 + 800 + param_1);
  }
  param_4[1] = uVar1;
  return;
}



// =============================================================================
// Function: FUN_140005b94 @ 140005b94
// =============================================================================

void FUN_140005b94(longlong param_1,int param_2,byte param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(undefined4 *)((ulonglong)param_3 * 0x200 + 0x208 + param_1);
  }
  else {
    uVar1 = *(undefined4 *)((ulonglong)param_3 * 0x200 + 0x308 + param_1);
  }
  *param_4 = uVar1;
  return;
}



// =============================================================================
// Function: FUN_140005bb4 @ 140005bb4
// =============================================================================

undefined8 FUN_140005bb4(longlong param_1,int param_2,byte param_3,undefined4 *param_4)

{
  uint uVar1;
  ulonglong in_RAX;
  byte bVar2;
  
  bVar2 = (byte)(1 << (param_3 & 0x1f));
  if (param_2 == 0) {
    if ((bVar2 & (byte)*(undefined4 *)(param_1 + 0x5c)) != 0) {
      *param_4 = 1;
      goto LAB_140005bd6;
    }
    if ((bVar2 & (byte)((uint)*(undefined4 *)(param_1 + 0x5c) >> 0x10)) == 0) {
LAB_140005be2:
      return in_RAX & 0xffffffffffffff00;
    }
  }
  else {
    uVar1 = *(uint *)(param_1 + 0xb4);
    in_RAX = (ulonglong)uVar1;
    if ((bVar2 & (byte)uVar1) != 0) {
      *param_4 = 2;
      goto LAB_140005bd6;
    }
    in_RAX = (ulonglong)(uVar1 >> 0x10);
    if ((bVar2 & (byte)(uVar1 >> 0x10)) == 0) {
      uVar1 = *(uint *)(param_1 + 0xb8);
      in_RAX = (ulonglong)uVar1;
      if ((bVar2 & (byte)uVar1) == 0) {
        if ((bVar2 & (byte)(uVar1 >> 8)) == 0) {
          if ((bVar2 & (byte)(uVar1 >> 0x10)) == 0) {
            in_RAX = 0;
            if ((bVar2 & (byte)(uVar1 >> 0x18)) == 0) goto LAB_140005be2;
            *param_4 = 7;
          }
          else {
            *param_4 = 6;
          }
        }
        else {
          *param_4 = 5;
        }
      }
      else {
        *param_4 = 4;
      }
      goto LAB_140005bd6;
    }
  }
  *param_4 = 3;
LAB_140005bd6:
  return CONCAT71((int7)(in_RAX >> 8),1);
}



// =============================================================================
// Function: FUN_140005c5c @ 140005c5c
// =============================================================================

undefined8 FUN_140005c5c(longlong param_1,uint *param_2,byte *param_3,undefined4 *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  int _Ch;
  byte bVar6;
  byte bVar7;
  uint uVar8;
  
  bVar6 = 0;
  do {
    uVar1 = *(uint *)(param_1 + 0x4c);
    uVar2 = *(uint *)(param_1 + 0xa0);
    if ((uVar1 != 0xffffffff) && (uVar2 != 0xffffffff)) break;
    bVar6 = bVar6 + 1;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                       ,0x2f);
      if (pcVar5 != (char *)0x0) {
        _Ch = 0x2f;
        goto LAB_140005cec;
      }
    }
    else {
      _Ch = 0x5c;
LAB_140005cec:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
              ,_Ch);
    }
    FUN_140001d50(2);
  } while (bVar6 < 10);
  bVar6 = 0;
  uVar4 = DAT_14001a734;
  do {
    bVar7 = 0;
    uVar4 = (uint)(uVar4 == 0);
    uVar3 = uVar2;
    if (uVar4 == 0) {
      uVar3 = uVar1;
    }
    do {
      DAT_14001a730 = DAT_14001a730 & -(DAT_14001a730 < 8);
      uVar8 = (uint)(byte)('\x01' << (DAT_14001a730 & 0x1f));
      DAT_14001a734 = uVar4;
      if ((uVar3 >> 0x10 & uVar8) != 0) {
        *param_3 = DAT_14001a730;
        *param_2 = uVar4;
        *param_4 = 1;
        return 1;
      }
      if ((uVar3 & uVar8) != 0) {
        *param_3 = DAT_14001a730;
        *param_2 = uVar4;
        *param_4 = 0;
        return 1;
      }
      DAT_14001a730 = DAT_14001a730 + 1;
      bVar7 = bVar7 + 1;
    } while (bVar7 < 8);
    bVar6 = bVar6 + 1;
    if (1 < bVar6) {
      return 0;
    }
  } while( true );
}



// =============================================================================
// Function: FUN_140005dec @ 140005dec
// =============================================================================

void FUN_140005dec(longlong param_1,int param_2,byte param_3,int param_4)

{
  undefined4 uVar1;
  longlong lVar2;
  
  uVar1 = 0;
  if (param_4 == 0) {
    uVar1 = 0x4000018;
  }
  else if (param_4 == 1) {
    uVar1 = 0x4000300;
  }
  lVar2 = (ulonglong)param_3 * 0x200;
  if (param_2 == 0) {
    *(undefined4 *)(lVar2 + 0x200 + param_1) = uVar1;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar2 + 0x204 + param_1) = 0;
  }
  else {
    *(undefined4 *)(lVar2 + 0x300 + param_1) = uVar1;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar2 + 0x304 + param_1) = 0;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005e4c @ 140005e4c
// =============================================================================

void FUN_140005e4c(longlong param_1,int param_2,byte param_3,byte param_4,undefined4 param_5,
                  undefined8 param_6,undefined8 param_7)

{
  ulonglong uVar1;
  
  uVar1 = (ulonglong)(uint)(param_2 * 6);
  *(undefined4 *)(param_1 + 4 + uVar1 * 4) = param_5;
  LOCK();
  UNLOCK();
  *(int *)(param_1 + 8 + uVar1 * 4) = (int)param_6;
  LOCK();
  UNLOCK();
  *(int *)(param_1 + 0xc + uVar1 * 4) = (int)((ulonglong)param_6 >> 0x20);
  LOCK();
  UNLOCK();
  *(int *)(param_1 + 0x10 + uVar1 * 4) = (int)param_7;
  LOCK();
  UNLOCK();
  *(int *)(param_1 + 0x14 + uVar1 * 4) = (int)((ulonglong)param_7 >> 0x20);
  LOCK();
  UNLOCK();
  *(uint *)(param_1 + uVar1 * 4) = ((param_4 & 1) * 2 | param_4 & 1) << 3 | param_3 & 1;
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005ec0 @ 140005ec0
// =============================================================================

void FUN_140005ec0(longlong param_1,int param_2,byte param_3,byte param_4)

{
  uint uVar1;
  
  uVar1 = (uint)param_4 << 0x1f | param_3 & 7;
  if (param_2 == 1) {
    *(uint *)(param_1 + 0x30) = uVar1;
  }
  else {
    *(uint *)(param_1 + 0x10) = uVar1;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005ee8 @ 140005ee8
// =============================================================================

void FUN_140005ee8(longlong param_1,int param_2,ulonglong param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  
  lVar1 = (param_3 & 0xff) * 0x200;
  uVar2 = (undefined4)((ulonglong)param_4 >> 0x20);
  if (param_2 == 0) {
    *(int *)(lVar1 + 0x214 + param_1) = (int)param_4;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar1 + 0x218 + param_1) = uVar2;
  }
  else {
    *(int *)(lVar1 + 0x314 + param_1) = (int)param_4;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar1 + 0x318 + param_1) = uVar2;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005f34 @ 140005f34
// =============================================================================

void FUN_140005f34(longlong param_1,int param_2,ulonglong param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  
  lVar1 = (param_3 & 0xff) * 0x200;
  uVar2 = (undefined4)((ulonglong)param_4 >> 0x20);
  if (param_2 == 0) {
    *(int *)(lVar1 + 0x21c + param_1) = (int)param_4;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar1 + 0x220 + param_1) = uVar2;
  }
  else {
    *(int *)(lVar1 + 0x31c + param_1) = (int)param_4;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar1 + 800 + param_1) = uVar2;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005f80 @ 140005f80
// =============================================================================

void FUN_140005f80(longlong param_1,int param_2,byte param_3,char param_4,char param_5)

{
  uint uVar1;
  uint uVar2;
  
  if (param_4 == '\0') {
    uVar1 = 1 << (param_3 & 0x1f) & 0xff;
  }
  else {
    uVar1 = 0x10000 << (param_3 & 0x1f) & 0xff0000;
  }
  uVar2 = ~uVar1;
  if (param_5 != '\0') {
    uVar2 = uVar1;
  }
  if (param_2 == 0) {
    if (param_5 == '\0') {
      uVar2 = *(uint *)(param_1 + 0x90) & uVar2;
    }
    else {
      uVar2 = *(uint *)(param_1 + 0x90) | uVar2;
    }
    *(uint *)(param_1 + 0x90) = uVar2;
  }
  else {
    if (param_5 == '\0') {
      uVar2 = *(uint *)(param_1 + 0xc4) & uVar2;
    }
    else {
      uVar2 = *(uint *)(param_1 + 0xc4) | uVar2;
    }
    *(uint *)(param_1 + 0xc4) = uVar2;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140005ff4 @ 140005ff4
// =============================================================================

void FUN_140005ff4(longlong param_1,int param_2,byte param_3,undefined8 param_4,byte param_5)

{
  uint uVar1;
  
  uVar1 = param_2 * 6;
  *(int *)(param_1 + 8 + (ulonglong)uVar1 * 4) = (int)param_4;
  LOCK();
  UNLOCK();
  *(int *)(param_1 + 0xc + (ulonglong)uVar1 * 4) = (int)((ulonglong)param_4 >> 0x20);
  LOCK();
  UNLOCK();
  *(uint *)(param_1 + (ulonglong)uVar1 * 4) = (param_5 & 1) * 2 | param_3 & 1 | 4;
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140006038 @ 140006038
// =============================================================================

void FUN_140006038(longlong param_1,int param_2,int param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong lVar2;
  
  if (param_2 == 0) {
    lVar2 = (ulonglong)(-(uint)(param_3 != 0) & 8) + 0x60;
    lVar1 = (ulonglong)(-(uint)(param_3 != 0) & 8) + 100;
  }
  else if (param_3 == 0) {
    lVar2 = 0xcc;
    lVar1 = 0xd0;
  }
  else {
    lVar2 = 0xd4;
    lVar1 = 0xd8;
  }
  *(int *)(lVar2 + param_1) = (int)param_4;
  LOCK();
  UNLOCK();
  *(int *)(lVar1 + param_1) = (int)((ulonglong)param_4 >> 0x20);
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_140006088 @ 140006088
// =============================================================================

void FUN_140006088(longlong param_1,int param_2,byte param_3,undefined2 param_4)

{
  if (param_2 == 0) {
    *(undefined2 *)(param_1 + 0x70 + (ulonglong)param_3 * 2) = param_4;
  }
  else {
    *(undefined2 *)(param_1 + 0xdc + (ulonglong)param_3 * 2) = param_4;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_1400060a8 @ 1400060a8
// =============================================================================

void FUN_1400060a8(longlong param_1,int param_2,char param_3)

{
  uint uVar1;
  char *pcVar2;
  int _Ch;
  int iVar3;
  uint *puVar4;
  
  puVar4 = (uint *)((ulonglong)(-(uint)(param_2 != 0) & 0x20) + 0xc + param_1);
  *puVar4 = (uint)(param_3 != '\0');
  LOCK();
  UNLOCK();
  if (param_3 == '\0') {
    uVar1 = *puVar4;
    iVar3 = 200;
    while (uVar1 != 0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                       ,0x5c);
      if (pcVar2 == (char *)0x0) {
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                         ,0x2f);
        if (pcVar2 != (char *)0x0) {
          _Ch = 0x2f;
          goto LAB_140006127;
        }
      }
      else {
        _Ch = 0x5c;
LAB_140006127:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                ,_Ch);
      }
      FUN_140001d50(5);
      if (iVar3 == 0) {
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                         ,0x5c);
        if (pcVar2 == (char *)0x0) {
          pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                           ,0x2f);
          if (pcVar2 == (char *)0x0) goto LAB_1400061aa;
          iVar3 = 0x2f;
        }
        else {
          iVar3 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dma.c"
                ,iVar3);
LAB_1400061aa:
        FUN_140001d50(1);
        return;
      }
      iVar3 = iVar3 + -1;
      uVar1 = *puVar4;
    }
  }
  return;
}



// =============================================================================
// Function: FUN_1400061e0 @ 1400061e0
// =============================================================================

void FUN_1400061e0(longlong param_1,int param_2,ulonglong param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  
  lVar1 = (param_3 & 0xff) * 0x200;
  uVar2 = (undefined4)((ulonglong)param_4 >> 0x20);
  if (param_2 == 0) {
    *(int *)(lVar1 + 0x20c + param_1) = (int)param_4;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar1 + 0x210 + param_1) = uVar2;
  }
  else {
    *(int *)(lVar1 + 0x30c + param_1) = (int)param_4;
    LOCK();
    UNLOCK();
    *(undefined4 *)(lVar1 + 0x310 + param_1) = uVar2;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_14000622c @ 14000622c
// =============================================================================

void FUN_14000622c(longlong param_1,int param_2,byte param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  
  lVar3 = (-(ulonglong)(param_3 < 4) & 0xfffffffffffffffc) + 0x3c;
  if (param_2 == 0) {
    lVar3 = (-(ulonglong)(param_3 < 4) & 0xfffffffffffffffc) + 0x1c;
  }
  uVar2 = *(uint *)(lVar3 + param_1);
  uVar1 = param_4 & 0x1f;
  if ((param_3 & 3) == 0) {
    uVar2 = uVar2 & 0xffffffe0;
  }
  else if ((param_3 & 3) == 1) {
    uVar1 = uVar1 << 5;
    uVar2 = uVar2 & 0xfffffc1f;
  }
  else {
    if ((param_3 & 3) == 2) {
      uVar1 = uVar2 & 0xffff83ff | uVar1 << 10;
      goto LAB_14000629f;
    }
    uVar1 = uVar1 << 0xf;
    uVar2 = uVar2 & 0xfff07fff;
  }
  uVar1 = uVar1 | uVar2;
LAB_14000629f:
  *(uint *)(lVar3 + param_1) = uVar1;
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_1400062a8 @ 1400062a8
// =============================================================================

void FUN_1400062a8(longlong param_1,int param_2,byte param_3,undefined4 param_4)

{
  if (param_2 == 0) {
    *(undefined4 *)((ulonglong)param_3 * 0x200 + 0x208 + param_1) = param_4;
  }
  else {
    *(undefined4 *)((ulonglong)param_3 * 0x200 + 0x308 + param_1) = param_4;
  }
  LOCK();
  UNLOCK();
  return;
}



// =============================================================================
// Function: FUN_1400062cc @ 1400062cc
// =============================================================================

uint FUN_1400062cc(longlong *param_1,undefined8 *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = *(int *)((longlong)param_1 + 0xc) - *(uint *)(param_1 + 2);
  if (uVar1 <= param_3) {
    param_3 = uVar1;
  }
  uVar2 = (int)param_1[1] - 1U & *(uint *)(param_1 + 2);
  uVar3 = (int)param_1[1] - uVar2;
  uVar1 = param_3;
  if (uVar3 <= param_3) {
    uVar1 = uVar3;
  }
  FUN_140011a80(param_2,(undefined8 *)((ulonglong)uVar2 + *param_1),(ulonglong)uVar1);
  if (param_3 != uVar1) {
    FUN_140011a80((undefined8 *)((ulonglong)uVar1 + (longlong)param_2),(undefined8 *)*param_1,
                  (ulonglong)(param_3 - uVar1));
  }
  *(uint *)(param_1 + 2) = (int)param_1[2] + param_3;
  return param_3;
}



// =============================================================================
// Function: FUN_140006354 @ 140006354
// =============================================================================

int FUN_140006354(longlong param_1)

{
  return *(int *)(param_1 + 0xc) - *(int *)(param_1 + 0x10);
}



// =============================================================================
// Function: FUN_14000635c @ 14000635c
// =============================================================================

uint FUN_14000635c(longlong *param_1,undefined8 *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  iVar1 = (int)param_1[1];
  uVar3 = ((int)param_1[2] - *(uint *)((longlong)param_1 + 0xc)) + iVar1;
  if (uVar3 <= param_3) {
    param_3 = uVar3;
  }
  uVar2 = iVar1 - 1U & *(uint *)((longlong)param_1 + 0xc);
  uVar4 = iVar1 - uVar2;
  uVar3 = param_3;
  if (uVar4 <= param_3) {
    uVar3 = uVar4;
  }
  FUN_140011a80((undefined8 *)((ulonglong)uVar2 + *param_1),param_2,(ulonglong)uVar3);
  if (param_3 != uVar3) {
    FUN_140011a80((undefined8 *)*param_1,(undefined8 *)((ulonglong)uVar3 + (longlong)param_2),
                  (ulonglong)(param_3 - uVar3));
  }
  *(int *)((longlong)param_1 + 0xc) = *(int *)((longlong)param_1 + 0xc) + param_3;
  return param_3;
}



// =============================================================================
// Function: FUN_1400063e4 @ 1400063e4
// =============================================================================

void FUN_1400063e4(longlong *param_1,uint param_2,longlong param_3,longlong param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if ((param_2 & param_2 - 1) != 0) {
    uVar3 = (ulonglong)param_2;
    uVar2 = 1;
    while (param_2 = param_2 >> 1, param_2 != 0) {
      uVar2 = uVar2 * 2;
    }
    param_2 = (uint)uVar2;
    if (uVar2 < uVar3) {
      param_2 = (uint)uVar2 * 2;
    }
  }
  lVar1 = ExAllocatePool2(0x40,param_2,0x6669666f);
  if (lVar1 != 0) {
    *(undefined4 *)(param_1 + 2) = 0;
    *(undefined4 *)((longlong)param_1 + 0xc) = 0;
    *param_1 = lVar1;
    *(uint *)(param_1 + 1) = param_2;
    param_1[3] = param_4;
    param_1[4] = param_3;
  }
  return;
}



// =============================================================================
// Function: FUN_14000646c @ 14000646c
// =============================================================================

void FUN_14000646c(longlong *param_1)

{
  if (*param_1 != 0) {
    ExFreePoolWithTag(*param_1,0);
  }
  return;
}



// =============================================================================
// Function: FUN_140006488 @ 140006488
// =============================================================================

uint FUN_140006488(longlong *param_1,undefined8 *param_2,uint param_3)

{
  uint uVar1;
  
  if (param_1[4] != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(1,param_1[3]);
  }
  uVar1 = FUN_1400062cc(param_1,param_2,param_3);
  if (*(int *)((longlong)param_1 + 0xc) == (int)param_1[2]) {
    *(undefined4 *)(param_1 + 2) = 0;
    *(undefined4 *)((longlong)param_1 + 0xc) = 0;
  }
  if (param_1[4] != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(0,param_1[3]);
  }
  return uVar1;
}



// =============================================================================
// Function: FUN_1400064fc @ 1400064fc
// =============================================================================

int FUN_1400064fc(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  
  lVar3 = 0;
  if (*(longlong *)(param_1 + 0x20) != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(1,*(undefined8 *)(param_1 + 0x18));
    lVar3 = *(longlong *)(param_1 + 0x20);
  }
  iVar1 = *(int *)(param_1 + 0xc);
  iVar2 = *(int *)(param_1 + 0x10);
  if (lVar3 != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(0,*(undefined8 *)(param_1 + 0x18));
  }
  return iVar1 - iVar2;
}



// =============================================================================
// Function: FUN_140006548 @ 140006548
// =============================================================================

uint FUN_140006548(longlong *param_1,undefined8 *param_2,uint param_3)

{
  uint uVar1;
  
  if (param_1[4] != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(1,param_1[3]);
  }
  uVar1 = FUN_14000635c(param_1,param_2,param_3);
  if (param_1[4] != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(0,param_1[3]);
  }
  return uVar1;
}



// =============================================================================
// Function: FUN_1400065ac @ 1400065ac
// =============================================================================

void FUN_1400065ac(longlong param_1)

{
  longlong lVar1;
  
  lVar1 = 0;
  if (*(longlong *)(param_1 + 0x20) != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(1,*(undefined8 *)(param_1 + 0x18));
    lVar1 = *(longlong *)(param_1 + 0x20);
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  if (lVar1 != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(0,*(undefined8 *)(param_1 + 0x18));
  }
  return;
}



// =============================================================================
// Function: FUN_1400065f0 @ 1400065f0
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_1400065f0(uint param_1)

{
  if (param_1 < 0xd) {
    if (DAT_14001a740 == (char *)0x0) {
      DAT_14001a740 = "Success";
      _DAT_14001a748 = "Channel is busy.";
      _DAT_14001a750 = "Channel is invalid.";
      _DAT_14001a758 = "Block size is invalid.";
      _DAT_14001a760 = "Linked list element length is invalid.";
      _DAT_14001a768 = "WaterMark element is invalid.";
      _DAT_14001a770 = "Weight value is invalid.";
      _DAT_14001a778 = "Argument is null.";
      _DAT_14001a780 = "Unknown failure.";
      _DAT_14001a788 = "Cannot find queuing jobs.";
      _DAT_14001a790 = "Cannot get more data from producer callback.";
      _DAT_14001a7a0 = "DMA fatal error! Unexpected input or output.";
    }
    return (&DAT_14001a740)[(int)param_1];
  }
  return "Invalid Error Code";
}



// =============================================================================
// Function: FUN_1400066cc @ 1400066cc
// =============================================================================

undefined4 FUN_1400066cc(longlong *param_1,byte *param_2,uint *param_3)

{
  int *piVar1;
  longlong lVar2;
  uint uVar3;
  char cVar4;
  byte bVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  char *pcVar8;
  byte bVar9;
  ulonglong uVar10;
  int iVar11;
  uint uVar12;
  byte local_res8 [8];
  byte *local_res10;
  uint *local_res18;
  uint local_res20 [2];
  uint local_68;
  int local_64;
  longlong *local_60 [2];
  undefined8 local_50;
  
  local_68 = 0;
  uVar12 = 0;
  if (param_1 == (longlong *)0x0) {
    uVar6 = 7;
  }
  else {
    local_res10 = param_2;
    local_res18 = param_3;
    uVar7 = FUN_140005c5c(*param_1,local_res20,local_res8,&local_64);
    cVar4 = (char)uVar7;
    bVar5 = local_res8[0];
    uVar3 = local_res20[0];
    while (cVar4 != '\0') {
      uVar10 = (ulonglong)bVar5;
      local_50 = 0;
      lVar2 = uVar10 * 0x68 + (ulonglong)(-(uint)(uVar3 != 0) & 0x340) + 0x108;
      local_res8[0] = bVar5;
      local_res20[0] = uVar3;
      local_60[0] = param_1;
      if (local_64 == 1) {
        piVar1 = (int *)((longlong)param_1 + lVar2 + 0x60);
        *piVar1 = *piVar1 + 1;
        piVar1 = (int *)((longlong)param_1 + lVar2 + 0x3c);
        uVar7 = FUN_140005bb4(*param_1,uVar3,bVar5,piVar1);
        FUN_140005a54(*param_1,local_res20[0],local_res8[0],1);
        FUN_140005a54(*param_1,local_res20[0],local_res8[0],0);
        if ((char)uVar7 == '\0') {
          iVar11 = 0x5c;
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                           ,0x5c);
          if (pcVar8 == (char *)0x0) {
            iVar11 = 0x2f;
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x2f);
            if (pcVar8 != (char *)0x0) goto LAB_14000694c;
          }
          else {
LAB_14000694c:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                    ,iVar11);
          }
          FUN_140001d50(1);
        }
        else {
          iVar11 = *piVar1;
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                           ,0x5c);
          if (pcVar8 == (char *)0x0) {
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x2f);
            if (pcVar8 != (char *)0x0) {
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                      ,0x2f);
            }
          }
          else {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                    ,0x5c);
          }
          FUN_140001d50(1);
          if (2 < iVar11 - 1U) {
            iVar11 = 0x5c;
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x5c);
            if (pcVar8 == (char *)0x0) {
              pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                               ,0x2f);
              if (pcVar8 != (char *)0x0) {
                iVar11 = 0x2f;
                goto LAB_14000688e;
              }
            }
            else {
LAB_14000688e:
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                      ,iVar11);
            }
LAB_1400068a8:
            FUN_140001d50(5);
            FUN_140005ec0(*param_1,uVar3,bVar5,0);
            goto LAB_140006901;
          }
          FUN_1400060a8(*param_1,local_res20[0],'\x01');
        }
LAB_1400068e2:
        if (param_1[0xf5] != 0) {
          (*(code *)PTR__guard_dispatch_icall_140016240)(local_res20[0],local_res8[0],param_1[0xf6])
          ;
        }
      }
      else {
        *local_res10 = bVar5;
        *param_3 = uVar3;
        while( true ) {
          bVar9 = (byte)uVar10;
          if ((byte)uVar10 == 0) {
            FUN_140005a98(*param_1,local_res20[0],1,&local_68);
            bVar9 = local_res8[0];
          }
          if (bVar9 == 1) {
            FUN_140005a98(*param_1,local_res20[0],0,&local_68);
          }
          if (local_68 != 1) goto LAB_140006a71;
          uVar12 = uVar12 + 1;
          if (100000 < uVar12) break;
          KeStallExecutionProcessor(1);
          uVar10 = (ulonglong)local_res8[0];
        }
        iVar11 = 0x5c;
        pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x5c);
        if (pcVar8 == (char *)0x0) {
          iVar11 = 0x2f;
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                           ,0x2f);
          if (pcVar8 != (char *)0x0) goto LAB_140006a3b;
        }
        else {
LAB_140006a3b:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                  ,iVar11);
        }
        FUN_140001d50(1);
LAB_140006a71:
        piVar1 = (int *)((longlong)param_1 + lVar2 + 0x5c);
        *piVar1 = *piVar1 + 1;
        pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x5c);
        if (pcVar8 == (char *)0x0) {
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                           ,0x2f);
          if (pcVar8 != (char *)0x0) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                    ,0x2f);
          }
        }
        else {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                  ,0x5c);
        }
        FUN_140001d50(5);
        FUN_140005a54(*param_1,local_res20[0],local_res8[0],0);
        if (*(int *)((longlong)param_1 + lVar2 + 8) == 0) goto LAB_1400068e2;
        iVar11 = *(int *)((longlong)param_1 + lVar2 + 0x10);
        if ((iVar11 == 0) || (*(uint *)((longlong)param_1 + lVar2 + 0x5c) < iVar11 * 2 - 1U)) {
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                           ,0x5c);
          if (pcVar8 == (char *)0x0) {
            iVar11 = 0x2f;
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x2f);
            if (pcVar8 != (char *)0x0) goto LAB_140006b88;
          }
          else {
            iVar11 = 0x5c;
LAB_140006b88:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                    ,iVar11);
          }
          FUN_140001d50(5);
          uVar7 = FUN_140008448((longlong)param_1,local_res20[0],local_res8[0]);
          if ((int)uVar7 != 0) {
            iVar11 = 0x5c;
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x5c);
            if ((pcVar8 != (char *)0x0) ||
               (pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                                 ,0x2f), iVar11 = 0x2f, pcVar8 != (char *)0x0)) {
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                      ,iVar11);
            }
            FUN_140001d50(1);
            return 0xc;
          }
          FUN_140007e18((longlong *)local_60);
          if (*(int *)((longlong)param_1 + lVar2 + 0x38) == 3) {
            iVar11 = 0x5c;
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x5c);
            if ((pcVar8 != (char *)0x0) ||
               (pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                                 ,0x2f), iVar11 = 0x2f, pcVar8 != (char *)0x0)) {
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                      ,iVar11);
            }
            goto LAB_1400068a8;
          }
        }
        else {
          FUN_140007e18((longlong *)local_60);
          bVar5 = local_res8[0];
          if (local_res20[0] == 1) {
            bVar5 = local_res8[0] + 4;
          }
          if (*(int *)((longlong)param_1 + lVar2 + 0x30) == (int)param_1[(ulonglong)bVar5 + 1])
          goto LAB_1400068e2;
        }
      }
LAB_140006901:
      uVar7 = FUN_140005c5c(*param_1,local_res20,local_res8,&local_64);
      param_3 = local_res18;
      bVar5 = local_res8[0];
      uVar3 = local_res20[0];
      cVar4 = (char)uVar7;
    }
    uVar6 = 0;
  }
  return uVar6;
}



// =============================================================================
// Function: FUN_140006ca8 @ 140006ca8
// =============================================================================

undefined4 FUN_140006ca8(longlong *param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  longlong lVar3;
  longlong lVar4;
  char *pcVar5;
  int iVar6;
  byte bVar7;
  byte bVar8;
  int _Ch;
  
  bVar8 = 0;
  if (param_1 == (longlong *)0x0) {
    return 7;
  }
  FUN_1400060a8(*param_1,0,'\0');
  FUN_1400060a8(*param_1,1,'\0');
  pbVar1 = (byte *)((longlong)param_1 + 0x7b9);
  pbVar2 = (byte *)(param_1 + 0xf7);
  FUN_140005a84(*param_1,pbVar2,pbVar1);
  _Ch = 0x5c;
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  iVar6 = _Ch;
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                       ,0x2f), iVar6 = 0x2f, pcVar5 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar6);
  }
  FUN_140001d50(5);
  if ((*pbVar2 == 0) && (*pbVar1 == 0)) {
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x5c);
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x2f), _Ch = 0x2f, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
              ,_Ch);
    }
    FUN_140001d50(5);
    return 0xc;
  }
  lVar3 = param_1[0xf1];
  lVar4 = param_1[0xf2];
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar5 == (char *)0x0) {
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar5 == (char *)0x0) goto LAB_140006e3f;
    iVar6 = 0x2f;
  }
  else {
    iVar6 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,iVar6);
LAB_140006e3f:
  FUN_140001d50(5);
  FUN_140006038(*param_1,0,0,lVar3);
  FUN_140006038(*param_1,0,1,lVar3);
  FUN_140006038(*param_1,1,0,lVar3);
  FUN_140006038(*param_1,1,1,lVar3);
  bVar7 = 0;
  if (*pbVar2 != 0) {
    do {
      FUN_140006088(*param_1,0,bVar7,(short)lVar4);
      bVar7 = bVar7 + 1;
    } while (bVar7 < *pbVar2);
  }
  if (*pbVar1 != 0) {
    do {
      FUN_140006088(*param_1,1,bVar8,(short)lVar4);
      bVar8 = bVar8 + 1;
    } while (bVar8 < *pbVar1);
  }
  FUN_140011880(param_1 + 0x21,0,(undefined1 *)0x680);
  FUN_1400060a8(*param_1,0,'\x01');
  FUN_1400060a8(*param_1,1,'\x01');
  return 0;
}



// =============================================================================
// Function: FUN_140006f50 @ 140006f50
// =============================================================================

void FUN_140006f50(longlong *param_1,byte param_2,undefined4 param_3,undefined1 param_4,
                  undefined4 param_5,byte param_6,char param_7,longlong param_8,undefined8 param_9)

{
  FUN_140007330(param_1,1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9);
  return;
}



// =============================================================================
// Function: FUN_140006fac @ 140006fac
// =============================================================================

void FUN_140006fac(longlong *param_1,byte param_2,byte param_3,int param_4,byte param_5,
                  undefined4 param_6,byte param_7,undefined1 param_8,undefined *param_9,
                  undefined8 param_10)

{
  undefined7 in_stack_ffffffffffffffd9;
  
  FUN_140007748(param_1,1,param_2,param_3,param_4,param_5,param_6,param_7,
                CONCAT71(in_stack_ffffffffffffffd9,param_8),param_9,param_10);
  return;
}



// =============================================================================
// Function: FUN_140007010 @ 140007010
// =============================================================================

void FUN_140007010(longlong *param_1,byte param_2,undefined4 param_3,undefined1 param_4,
                  undefined4 param_5,byte param_6,char param_7,longlong param_8,undefined8 param_9)

{
  FUN_140007330(param_1,0,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9);
  return;
}



// =============================================================================
// Function: FUN_140007068 @ 140007068
// =============================================================================

void FUN_140007068(longlong *param_1,byte param_2,byte param_3,int param_4,byte param_5,
                  undefined4 param_6,byte param_7,undefined1 param_8,undefined *param_9,
                  undefined8 param_10)

{
  undefined7 in_stack_ffffffffffffffd9;
  
  FUN_140007748(param_1,0,param_2,param_3,param_4,param_5,param_6,param_7,
                CONCAT71(in_stack_ffffffffffffffd9,param_8),param_9,param_10);
  return;
}



// =============================================================================
// Function: FUN_1400070cc @ 1400070cc
// =============================================================================

void FUN_1400070cc(longlong *param_1,byte param_2,ulonglong param_3,ulonglong param_4,uint param_5,
                  byte param_6,char param_7)

{
  FUN_140008200(param_1,1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}



// =============================================================================
// Function: FUN_140007108 @ 140007108
// =============================================================================

void FUN_140007108(longlong *param_1,byte param_2,ulonglong param_3,ulonglong param_4,uint param_5,
                  byte param_6,char param_7)

{
  FUN_140008200(param_1,0,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}



// =============================================================================
// Function: FUN_140007140 @ 140007140
// =============================================================================

undefined4
FUN_140007140(longlong param_1,int param_2,byte param_3,undefined4 *param_4,undefined4 *param_5,
             longlong *param_6,undefined4 *param_7,undefined4 *param_8)

{
  char *pcVar1;
  int _Ch;
  longlong *plVar2;
  longlong local_38;
  int local_30;
  byte local_2c;
  longlong *local_28;
  
  if (param_1 == 0) {
    return 7;
  }
  if (((param_2 == 0) && (*(byte *)(param_1 + 0x7b8) <= param_3)) ||
     ((param_2 == 1 && (*(byte *)(param_1 + 0x7b9) <= param_3)))) {
    return 2;
  }
  plVar2 = (longlong *)
           ((ulonglong)param_3 * 0x68 + param_1 + 0x108 + (ulonglong)(-(uint)(param_2 != 0) & 0x340)
           );
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_1400071fb;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,_Ch);
LAB_1400071fb:
  FUN_140001d50(5);
  if ((int)plVar2[7] == 4) {
    if (param_4 != (undefined4 *)0x0) {
      *param_4 = 4;
    }
    if (param_7 != (undefined4 *)0x0) {
      *param_7 = 0;
    }
    if (param_8 != (undefined4 *)0x0) {
      *param_8 = 0;
    }
    if (param_6 != (longlong *)0x0) {
      *param_6 = 0;
    }
    if (param_5 != (undefined4 *)0x0) {
      *param_5 = 0;
    }
  }
  else {
    local_28 = (longlong *)0x0;
    local_38 = param_1;
    local_30 = param_2;
    local_2c = param_3;
    FUN_140007e18(&local_38);
    if (param_4 != (undefined4 *)0x0) {
      *param_4 = (int)plVar2[7];
    }
    if (param_7 != (undefined4 *)0x0) {
      *param_7 = *(undefined4 *)((longlong)plVar2 + 0x5c);
    }
    if (param_8 != (undefined4 *)0x0) {
      *param_8 = (int)plVar2[0xc];
    }
    if (param_5 != (undefined4 *)0x0) {
      *param_5 = *(undefined4 *)((longlong)plVar2 + 0x3c);
    }
    if (param_6 != (longlong *)0x0) {
      if ((int)plVar2[1] == 0) {
        *param_6 = *plVar2 - (ulonglong)*(uint *)(plVar2 + 5);
      }
      else {
        local_28 = param_6;
        FUN_140007d08(&local_38);
      }
    }
  }
  return 0;
}



// =============================================================================
// Function: FUN_140007330 @ 140007330
// =============================================================================

undefined8
FUN_140007330(longlong *param_1,uint param_2,byte param_3,undefined4 param_4,undefined1 param_5,
             undefined4 param_6,byte param_7,char param_8,longlong param_9,undefined8 param_10)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  longlong *local_48;
  uint local_40;
  byte local_3c;
  undefined8 local_38;
  
  if ((param_1 == (longlong *)0x0) || (param_9 == 0)) {
    return 7;
  }
  if (((param_2 == 0) && (*(byte *)(param_1 + 0xf7) <= param_3)) ||
     ((param_2 == 1 && (*(byte *)((longlong)param_1 + 0x7b9) <= param_3)))) {
    return 2;
  }
  if (0x1f < param_7) {
    return 6;
  }
  local_38 = 0;
  local_48 = param_1;
  local_40 = param_2;
  local_3c = param_3;
  FUN_140007e18((longlong *)&local_48);
  puVar5 = (undefined8 *)
           ((longlong)param_1 +
           (ulonglong)param_3 * 0x68 + (ulonglong)(-(uint)(param_2 != 0) & 0x340) + 0x108);
  if (*(int *)(puVar5 + 7) == 1) {
    return 1;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar1 != (char *)0x0) {
      iVar2 = 0x2f;
      goto LAB_140007431;
    }
  }
  else {
    iVar2 = 0x5c;
LAB_140007431:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar2);
  }
  FUN_140001d50(5);
  *puVar5 = 0;
  *(undefined4 *)(puVar5 + 1) = param_4;
  *(byte *)((longlong)puVar5 + 0xd) = param_7;
  puVar5[3] = param_9;
  *(undefined1 *)((longlong)puVar5 + 0xc) = param_5;
  *(undefined4 *)(puVar5 + 2) = param_6;
  puVar5[4] = param_10;
  *(undefined2 *)(puVar5 + 8) = 1;
  puVar5[9] = 0;
  puVar5[10] = 0;
  *(undefined8 *)((longlong)puVar5 + 0x5c) = 0;
  *(undefined4 *)((longlong)puVar5 + 0x3c) = 0;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar1 != (char *)0x0) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
              ,0x2f);
    }
  }
  else {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,0x5c);
  }
  iVar2 = 0x2f;
  FUN_140001d50(5);
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    iVar3 = iVar2;
    if (pcVar1 != (char *)0x0) goto LAB_14000756d;
  }
  else {
    iVar3 = 0x5c;
LAB_14000756d:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar3);
  }
  FUN_140001d50(5);
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    iVar3 = iVar2;
    if (pcVar1 != (char *)0x0) goto LAB_1400075d4;
  }
  else {
    iVar3 = 0x5c;
LAB_1400075d4:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar3);
  }
  FUN_140001d50(5);
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    iVar3 = iVar2;
    if (pcVar1 != (char *)0x0) goto LAB_14000763c;
  }
  else {
    iVar3 = 0x5c;
LAB_14000763c:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar3);
  }
  FUN_140001d50(5);
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_1400076ac;
  }
  else {
    iVar2 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,iVar2);
LAB_1400076ac:
  uVar6 = 0x583;
  FUN_140001d50(5);
  uVar7 = CONCAT71((int7)((ulonglong)uVar6 >> 8),param_3);
  uVar4 = (ulonglong)param_2;
  uVar6 = FUN_140008448((longlong)param_1,param_2,param_3);
  if ((int)uVar6 == 0) {
    FUN_140007f74((longlong *)&local_48,uVar4,uVar7);
    if (param_8 == '\0') {
      FUN_140005ec0(*param_1,param_2,param_3,0);
    }
    else {
      *(undefined4 *)(puVar5 + 7) = 4;
    }
    uVar6 = 0;
  }
  return uVar6;
}



// =============================================================================
// Function: FUN_140007748 @ 140007748
// =============================================================================

undefined8
FUN_140007748(longlong *param_1,int param_2,byte param_3,byte param_4,int param_5,byte param_6,
             undefined4 param_7,byte param_8,undefined8 param_9,undefined *param_10,
             undefined8 param_11)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  int iVar7;
  byte bVar8;
  undefined4 *puVar9;
  undefined8 uVar10;
  byte bVar11;
  uint uVar12;
  int iVar13;
  uint local_res8;
  undefined4 local_res10 [2];
  byte local_res18;
  undefined4 local_res20 [2];
  undefined8 local_a8;
  undefined8 local_a0;
  uint local_98;
  longlong local_90;
  undefined8 local_88;
  longlong local_80;
  longlong *local_78;
  int local_70;
  byte local_6c;
  undefined8 local_68;
  ulonglong local_60;
  ulonglong local_58;
  
  local_res18 = 1;
  local_60 = (ulonglong)(param_3 + 4 & 0xff);
  if (param_2 != 1) {
    local_60 = (ulonglong)param_3;
  }
  local_90 = param_1[local_60 + 0x11];
  uVar12 = (uint)param_4;
  local_58 = (ulonglong)(param_4 + 4 & 0xff);
  if (param_2 != 1) {
    local_58 = (ulonglong)param_4;
  }
  iVar13 = 0;
  local_res8 = 0;
  local_res20[0] = 0;
  local_80 = param_1[local_58 + 0x11];
  local_88 = 0;
  local_res10[0] = 0;
  if ((param_1 == (longlong *)0x0) || (param_10 == (undefined *)0x0)) {
    return 7;
  }
  if (param_2 == 0) {
    if (*(byte *)(param_1 + 0xf7) <= param_3) {
      return 2;
    }
LAB_140007809:
    bVar11 = *(byte *)(param_1 + 0xf7);
LAB_140007810:
    if (bVar11 <= param_4) {
      return 2;
    }
  }
  else {
    if (param_2 == 1) {
      bVar11 = *(byte *)((longlong)param_1 + 0x7b9);
      if (bVar11 <= param_3) {
        return 2;
      }
      goto LAB_140007810;
    }
    if (param_2 == 0) goto LAB_140007809;
  }
  if (0x1f < param_8) {
    return 6;
  }
  local_68 = 0;
  local_78 = param_1;
  local_70 = param_2;
  local_6c = param_3;
  FUN_140007e18((longlong *)&local_78);
  lVar6 = (ulonglong)(-(uint)(param_2 != 0) & 0x340) + 0x140;
  if ((*(int *)((ulonglong)param_3 * 0x68 + lVar6 + (longlong)param_1) == 1) ||
     (local_6c = param_4, FUN_140007e18((longlong *)&local_78),
     *(int *)((ulonglong)param_4 * 0x68 + lVar6 + (longlong)param_1) == 1)) {
    return 1;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar3 != (char *)0x0) {
      iVar7 = 0x2f;
      goto LAB_1400078c0;
    }
  }
  else {
    iVar7 = 0x5c;
LAB_1400078c0:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar7);
  }
  FUN_140001d50(5);
  cVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (&local_a0,&local_a8,local_res20,param_2,local_res10,&local_88,param_11,uVar12,
                     param_7);
  if (cVar1 != '\0') {
    local_98 = param_5 - 2;
    iVar7 = iVar13;
    do {
      bVar2 = param_6 != 0 && local_res8 == param_6;
      if (local_res18 == 0) {
        if (iVar7 == 0) {
          if ((bVar2) || (local_res8 == local_98)) {
            bVar11 = 1;
          }
          else {
            bVar11 = 0;
          }
          bVar8 = 0;
          iVar4 = 0;
        }
        else {
          if ((bVar2) || (local_res8 == local_98)) {
            bVar11 = 1;
          }
          else {
            bVar11 = 0;
          }
          bVar8 = 1;
          iVar4 = iVar7;
        }
        FUN_140005e4c(local_80,iVar4,bVar8,bVar11,local_res20[0],local_a0,local_a8);
        iVar7 = iVar7 + 1;
      }
      else {
        if (iVar13 == 0) {
          if ((bVar2) || (local_res8 == local_98)) {
            bVar11 = 1;
          }
          else {
            bVar11 = 0;
          }
          bVar8 = 0;
          iVar4 = 0;
        }
        else {
          if ((bVar2) || (local_res8 == local_98)) {
            bVar11 = 1;
          }
          else {
            bVar11 = 0;
          }
          bVar8 = 1;
          iVar4 = iVar13;
        }
        FUN_140005e4c(local_90,iVar4,bVar8,bVar11,local_res20[0],local_a0,local_a8);
        iVar13 = iVar13 + 1;
      }
      if (local_res8 == local_98) {
        FUN_140005ff4(local_90,iVar13,0,param_1[local_60 + 1],0);
        iVar13 = iVar13 + 1;
        if (iVar7 != 0) {
          FUN_140005ff4(local_80,iVar7,0,param_1[local_58 + 1],0);
          iVar7 = iVar7 + 1;
        }
        puVar9 = local_res20;
        local_res10[0] = 0;
        local_88 = 0;
        cVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                          (&local_a0,&local_a8,puVar9,param_2,local_res10,&local_88,param_11);
        if (cVar1 == '\0') {
          iVar13 = 0x5c;
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                           ,0x5c);
          if (pcVar3 == (char *)0x0) {
            iVar13 = 0x2f;
            pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x2f);
            if (pcVar3 == (char *)0x0) goto LAB_140007aaf;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                  ,iVar13);
          goto LAB_140007aaf;
        }
        if ((iVar13 == iVar7) || (iVar13 != 2)) {
          bVar11 = 0;
        }
        else {
          bVar11 = 1;
        }
        uVar10 = CONCAT71((int7)((ulonglong)puVar9 >> 8),1);
        uVar5 = 0;
        FUN_140005e4c(local_90,0,1,bVar11,local_res20[0],local_a0,local_a8);
        if (iVar7 != 0) {
          puVar9 = local_res20;
          cVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (&local_a0,&local_a8,puVar9,param_2,local_res10,&local_88,param_11);
          if (cVar1 == '\0') {
            iVar13 = 0x5c;
            pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x5c);
            if (pcVar3 == (char *)0x0) {
              iVar13 = 0x2f;
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                               ,0x2f);
              if (pcVar3 == (char *)0x0) goto LAB_140007aaf;
            }
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                    ,iVar13);
            goto LAB_140007aaf;
          }
          if ((iVar13 == iVar7) && (iVar7 == 2)) {
            bVar11 = 1;
          }
          else {
            bVar11 = 0;
          }
          uVar10 = CONCAT71((int7)((ulonglong)puVar9 >> 8),1);
          uVar5 = 0;
          FUN_140005e4c(local_80,0,1,bVar11,local_res20[0],local_a0,local_a8);
        }
        local_6c = param_3;
        FUN_140007f74((longlong *)&local_78,uVar5,uVar10);
        local_6c = param_4;
        FUN_140007f74((longlong *)&local_78,uVar5,uVar10);
        FUN_140005ec0(*param_1,param_2,param_3,0);
        FUN_140005ec0(*param_1,param_2,param_4,0);
        return 0;
      }
      local_res18 = local_res18 ^ 1;
      local_res8 = local_res8 + 1;
      cVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (&local_a0,&local_a8,local_res20,param_2,local_res10,&local_88,param_11);
    } while (cVar1 != '\0');
  }
  iVar13 = 0x5c;
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    iVar13 = 0x2f;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_140007aaf;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,iVar13);
LAB_140007aaf:
  FUN_140001d50(1);
  return 0xc;
}



// =============================================================================
// Function: FUN_140007d08 @ 140007d08
// =============================================================================

void FUN_140007d08(longlong *param_1)

{
  byte bVar1;
  longlong *plVar2;
  longlong lVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  ulonglong uVar8;
  longlong lVar9;
  uint uVar10;
  uint uVar11;
  longlong lVar12;
  uint local_res8 [2];
  
  iVar5 = (int)param_1[1];
  bVar1 = *(byte *)((longlong)param_1 + 0xc);
  lVar7 = *param_1;
  plVar2 = (longlong *)param_1[2];
  lVar9 = (ulonglong)bVar1 * 0x68;
  lVar12 = lVar7 + 0x108 + (ulonglong)(-(uint)(iVar5 != 0) & 0x340);
  bVar4 = bVar1;
  if (iVar5 == 1) {
    bVar4 = bVar1 + 4;
  }
  uVar8 = (ulonglong)(byte)(bVar1 + 4);
  if (iVar5 != 1) {
    uVar8 = (ulonglong)bVar1;
  }
  lVar3 = *(longlong *)(lVar7 + 0x88 + uVar8 * 8);
  iVar5 = (int)*(undefined8 *)(lVar7 + 8 + (ulonglong)bVar4 * 8);
  if ((*(uint *)(lVar9 + 0x5c + lVar12) < *(int *)(lVar9 + 0x10 + lVar12) * 2 - 1U) ||
     (*(int *)(lVar9 + 0x30 + lVar12) != iVar5)) {
    iVar6 = *(int *)(lVar9 + 8 + lVar12);
    uVar11 = (uint)(*(int *)(lVar9 + 0x30 + lVar12) - iVar5) / 6;
  }
  else {
    iVar6 = *(int *)(lVar9 + 8 + lVar12);
    uVar11 = iVar6 - 2;
  }
  lVar7 = *(longlong *)(lVar9 + lVar12);
  for (uVar10 = iVar6 - 2; *plVar2 = lVar7, uVar11 < uVar10; uVar10 = uVar10 - 1) {
    local_res8[0] = 0;
    FUN_140005ac0(lVar3,uVar10,(byte *)0x0,(byte *)0x0,local_res8,(undefined4 *)0x0,
                  (undefined4 *)0x0);
    lVar7 = *plVar2 - (ulonglong)local_res8[0];
  }
  *plVar2 = lVar7 - (ulonglong)*(uint *)(lVar9 + 0x28 + lVar12);
  return;
}



// =============================================================================
// Function: FUN_140007e18 @ 140007e18
// =============================================================================

void FUN_140007e18(longlong *param_1)

{
  byte bVar1;
  int iVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  
  bVar1 = *(byte *)((longlong)param_1 + 0xc);
  iVar2 = (int)param_1[1];
  plVar3 = (longlong *)*param_1;
  lVar5 = (-(ulonglong)(iVar2 != 0) & 0x340) + 0x140;
  FUN_140005a98(*plVar3,iVar2,bVar1,(uint *)((longlong)plVar3 + lVar5 + (ulonglong)bVar1 * 0x68));
  lVar6 = (-(ulonglong)(iVar2 != 0) & 0x340) + 0x130;
  FUN_140005b94(*plVar3,iVar2,bVar1,
                (undefined4 *)((longlong)plVar3 + lVar6 + (ulonglong)bVar1 * 0x68));
  lVar4 = (-(ulonglong)(iVar2 != 0) & 0x340) + 0x138;
  FUN_140005b58(*plVar3,iVar2,bVar1,
                (undefined4 *)((longlong)plVar3 + lVar4 + (ulonglong)bVar1 * 0x68));
  if (bVar1 == 0) {
    FUN_140005a98(*plVar3,iVar2,1,
                  (uint *)((-(ulonglong)(iVar2 != 0) & 0x340) + 0x1a8 + (longlong)plVar3));
    FUN_140005b94(*plVar3,iVar2,1,
                  (undefined4 *)((-(ulonglong)(iVar2 != 0) & 0x340) + 0x198 + (longlong)plVar3));
    FUN_140005b58(*plVar3,iVar2,1,
                  (undefined4 *)((-(ulonglong)(iVar2 != 0) & 0x340) + 0x1a0 + (longlong)plVar3));
  }
  else if (bVar1 != 1) {
    return;
  }
  FUN_140005a98(*plVar3,iVar2,0,(uint *)(lVar5 + (longlong)plVar3));
  FUN_140005b94(*plVar3,iVar2,0,(undefined4 *)(lVar6 + (longlong)plVar3));
  FUN_140005b58(*plVar3,iVar2,0,(undefined4 *)(lVar4 + (longlong)plVar3));
  return;
}



// =============================================================================
// Function: FUN_140007f74 @ 140007f74
// =============================================================================

void FUN_140007f74(longlong *param_1,undefined8 param_2,undefined8 param_3)

{
  byte bVar1;
  undefined1 uVar2;
  longlong *plVar3;
  char *pcVar4;
  byte bVar5;
  int iVar6;
  undefined7 uVar7;
  longlong lVar8;
  
  iVar6 = (int)param_1[1];
  uVar7 = (undefined7)((ulonglong)param_3 >> 8);
  plVar3 = (longlong *)*param_1;
  bVar1 = *(byte *)((longlong)param_1 + 0xc);
  bVar5 = bVar1 + 4;
  if (iVar6 != 1) {
    bVar5 = bVar1;
  }
  lVar8 = plVar3[(ulonglong)bVar5 + 1];
  uVar2 = *(undefined1 *)
           ((longlong)plVar3 +
           (ulonglong)bVar1 * 0x68 + (ulonglong)(-(uint)(iVar6 != 0) & 0x340) + 0x115);
  FUN_1400060a8(*plVar3,iVar6,'\x01');
  FUN_140005f80(*plVar3,iVar6,bVar1,'\x01','\x01');
  FUN_140005f80(*plVar3,iVar6,bVar1,'\0','\x01');
  FUN_140005dec(*plVar3,iVar6,bVar1,1);
  FUN_140005f34(*plVar3,iVar6,CONCAT71(uVar7,bVar1),lVar8);
  FUN_14000622c(*plVar3,iVar6,bVar1,(uint)CONCAT71((int7)((ulonglong)lVar8 >> 8),uVar2));
  iVar6 = 0x5c;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    iVar6 = 0x2f;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar4 == (char *)0x0) goto LAB_14000806d;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,iVar6);
LAB_14000806d:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_1400080c0 @ 1400080c0
// =============================================================================

void FUN_1400080c0(longlong *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  longlong *plVar5;
  undefined8 uVar6;
  char *pcVar7;
  int _Ch;
  undefined4 *puVar8;
  undefined8 uVar9;
  undefined7 uVar11;
  ulonglong uVar10;
  undefined8 uVar12;
  
  iVar3 = (int)param_1[1];
  plVar5 = (longlong *)*param_1;
  bVar1 = *(byte *)((longlong)param_1 + 0xc);
  puVar8 = (undefined4 *)
           ((longlong)plVar5 +
           (ulonglong)bVar1 * 0x68 + (ulonglong)(-(uint)(iVar3 != 0) & 0x340) + 0x108);
  uVar4 = *puVar8;
  uVar6 = *(undefined8 *)(puVar8 + 0x12);
  uVar12 = *(undefined8 *)(puVar8 + 0x14);
  uVar2 = *(undefined1 *)((longlong)puVar8 + 0xd);
  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar7 == (char *)0x0) {
    pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar7 == (char *)0x0) goto LAB_140008157;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,_Ch);
LAB_140008157:
  uVar9 = 0x6f2;
  FUN_140001d50(5);
  uVar11 = (undefined7)((ulonglong)uVar9 >> 8);
  FUN_1400060a8(*plVar5,iVar3,'\x01');
  FUN_140005dec(*plVar5,iVar3,bVar1,0);
  FUN_1400062a8(*plVar5,iVar3,bVar1,uVar4);
  uVar10 = CONCAT71(uVar11,bVar1);
  FUN_1400061e0(*plVar5,iVar3,uVar10,uVar6);
  FUN_140005ee8(*plVar5,iVar3,CONCAT71((int7)(uVar10 >> 8),bVar1),uVar12);
  FUN_14000622c(*plVar5,iVar3,bVar1,(uint)CONCAT71((int7)((ulonglong)uVar12 >> 8),uVar2));
  return;
}



// =============================================================================
// Function: FUN_140008200 @ 140008200
// =============================================================================

undefined4
FUN_140008200(longlong *param_1,int param_2,byte param_3,ulonglong param_4,ulonglong param_5,
             uint param_6,byte param_7,char param_8)

{
  char *pcVar1;
  ulonglong *puVar2;
  int iVar3;
  longlong *local_48;
  int local_40;
  byte local_3c;
  undefined8 local_38;
  
  if (param_1 == (longlong *)0x0) {
    return 7;
  }
  if (((param_2 == 0) && (*(byte *)(param_1 + 0xf7) <= param_3)) ||
     ((param_2 == 1 && (*(byte *)((longlong)param_1 + 0x7b9) <= param_3)))) {
    return 2;
  }
  if (0x3ffffff < param_6 - 1) {
    return 3;
  }
  if (0x1f < param_7) {
    return 6;
  }
  local_38 = 0;
  local_48 = param_1;
  local_40 = param_2;
  local_3c = param_3;
  FUN_140007e18((longlong *)&local_48);
  puVar2 = (ulonglong *)
           ((longlong)param_1 +
           (ulonglong)param_3 * 0x68 + (ulonglong)(-(uint)(param_2 != 0) & 0x340) + 0x108);
  if ((int)puVar2[7] == 1) {
    return 1;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar1 != (char *)0x0) {
      iVar3 = 0x2f;
      goto LAB_140008311;
    }
  }
  else {
    iVar3 = 0x5c;
LAB_140008311:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,iVar3);
  }
  FUN_140001d50(5);
  puVar2[9] = param_4;
  *(byte *)((longlong)puVar2 + 0xd) = param_7;
  *puVar2 = (ulonglong)param_6;
  puVar2[10] = param_5;
  iVar3 = 0x5c;
  *(undefined4 *)(puVar2 + 1) = 0;
  *(undefined8 *)((longlong)puVar2 + 0x5c) = 0;
  *(undefined4 *)((longlong)puVar2 + 0x3c) = 0;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    iVar3 = 0x2f;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_1400083aa;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
          ,iVar3);
LAB_1400083aa:
  FUN_140001d50(5);
  FUN_1400080c0((longlong *)&local_48);
  if (param_8 == '\0') {
    FUN_140005ec0(*param_1,param_2,param_3,0);
  }
  else {
    *(undefined4 *)(puVar2 + 7) = 4;
  }
  return 0;
}



// =============================================================================
// Function: FUN_140008448 @ 140008448
// =============================================================================

undefined8 FUN_140008448(longlong param_1,int param_2,byte param_3)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  longlong *plVar5;
  char cVar6;
  byte bVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int _Ch;
  byte bVar12;
  bool local_res20;
  longlong lVar13;
  uint local_94;
  byte local_90;
  longlong local_88;
  longlong local_80;
  int local_78;
  longlong local_70;
  int local_68;
  longlong local_60;
  longlong local_58;
  ulonglong local_50;
  
  plVar5 = (longlong *)
           ((ulonglong)param_3 * 0x68 + param_1 + (ulonglong)(-(uint)(param_2 != 0) & 0x340) + 0x108
           );
  local_78 = (int)plVar5[1];
  local_90 = *(byte *)((longlong)plVar5 + 0xc);
  bVar1 = *(byte *)(plVar5 + 8);
  local_68 = *(int *)((longlong)plVar5 + 0x5c);
  local_50 = (ulonglong)(param_3 + 4 & 0xff);
  if (param_2 != 1) {
    local_50 = (ulonglong)param_3;
  }
  local_60 = plVar5[4];
  local_70 = *(longlong *)(param_1 + 0x88 + local_50 * 8);
  local_88 = plVar5[9];
  local_58 = plVar5[3];
  local_80 = plVar5[10];
  cVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (&local_88,&local_80,&local_94,param_2,param_3,local_60);
  cVar6 = '\0';
  _Ch = 0x5c;
  if (cVar2 != '\0') {
    *plVar5 = *plVar5 + (ulonglong)local_94;
    bVar7 = *(byte *)((longlong)plVar5 + 0x41);
    plVar5[9] = local_88;
    *(uint *)(plVar5 + 0xb) = local_94;
    plVar5[10] = local_80;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x5c);
    iVar4 = _Ch;
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) {
        iVar4 = 0x2f;
        goto LAB_1400085c0;
      }
    }
    else {
LAB_1400085c0:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
              ,iVar4);
    }
    FUN_140001d50(5);
    uVar8 = (uint)bVar7;
    bVar12 = bVar1 == 0;
    FUN_140005e4c(local_70,(uint)bVar7,bVar12,0,local_94,local_88,local_80);
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x5c);
    iVar11 = 0x2f;
    iVar4 = _Ch;
    if ((pcVar3 != (char *)0x0) ||
       (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x2f), iVar4 = iVar11, pcVar3 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
              ,iVar4);
    }
    lVar13 = local_80;
    uVar10 = local_94;
    FUN_140001d50(5);
    cVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                      (&local_88,&local_80,&local_94,param_2,param_3,local_60,lVar13,uVar10,uVar8);
    if (cVar2 != '\0') {
      uVar10 = local_78 - 2;
      uVar8 = (uint)bVar7;
      do {
        uVar9 = uVar8 + 1;
        *plVar5 = *plVar5 + (ulonglong)local_94;
        local_res20 = local_90 != 0 && uVar9 == local_90;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x5c);
        iVar4 = _Ch;
        if ((pcVar3 != (char *)0x0) ||
           (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x2f), iVar4 = iVar11, pcVar3 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                  ,iVar4);
        }
        FUN_140001d50(5);
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x5c);
        iVar4 = _Ch;
        if ((pcVar3 != (char *)0x0) ||
           (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                             ,0x2f), iVar4 = iVar11, pcVar3 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                  ,iVar4);
        }
        FUN_140001d50(5);
        if ((local_res20) || (bVar7 = 0, uVar9 == uVar10)) {
          bVar7 = 1;
        }
        FUN_140005e4c(local_70,uVar9,bVar1,bVar7,local_94,local_88,local_80);
        if (uVar9 == uVar10) {
          FUN_140005ff4(local_70,local_78 + -1,bVar12,*(undefined8 *)(param_1 + 8 + local_50 * 8),1)
          ;
LAB_1400088b5:
          FUN_140005e4c(local_70,(uint)*(byte *)((longlong)plVar5 + 0x41),bVar1,0,(int)plVar5[0xb],
                        plVar5[9],plVar5[10]);
          plVar5[9] = local_88;
          plVar5[10] = local_80;
          if (uVar9 != uVar10) {
            cVar6 = (char)uVar8 + '\x02';
            bVar12 = bVar1;
          }
          *(char *)((longlong)plVar5 + 0x41) = cVar6;
          *(byte *)(plVar5 + 8) = bVar12;
          return 0;
        }
        if ((local_68 != 0) && (local_res20)) goto LAB_1400088b5;
        cVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                          (&local_88,&local_80,&local_94,param_2,param_3,local_60);
        uVar8 = uVar9;
      } while (cVar2 != '\0');
    }
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x5c);
    if ((pcVar3 != (char *)0x0) ||
       (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                         ,0x2f), _Ch = iVar11, pcVar3 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
              ,_Ch);
    }
    uVar8 = 1;
    goto LAB_140008941;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
                     ,0x2f);
    if (pcVar3 != (char *)0x0) {
      _Ch = 0x2f;
      goto LAB_140008554;
    }
  }
  else {
LAB_140008554:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_dma.c"
            ,_Ch);
  }
  uVar8 = 5;
LAB_140008941:
  FUN_140001d50(uVar8);
  return 0xc;
}



// =============================================================================
// Function: FUN_140008970 @ 140008970
// =============================================================================

undefined8 FUN_140008970(longlong param_1,longlong *param_2,undefined8 param_3,longlong param_4)

{
  uint uVar1;
  char *pcVar2;
  int iVar3;
  int _Ch;
  int iVar4;
  longlong *plVar5;
  
  if (*(char *)(param_1 + 0xdb8) == '\x01') {
    iVar3 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140008cad;
      iVar3 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,iVar3);
    goto LAB_140008cad;
  }
  uVar1 = FUN_140006ca8(param_2);
  iVar3 = 0x5c;
  if (uVar1 != 0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140008a44;
      iVar3 = 0x2f;
    }
    else {
      iVar3 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,iVar3);
LAB_140008a44:
    FUN_1400065f0(uVar1);
    FUN_140001d50(5);
    return 0;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar3 = 0x2f;
      goto LAB_140008aa1;
    }
  }
  else {
LAB_140008aa1:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,iVar3);
  }
  FUN_140001d50(5);
  uVar1 = 0;
  plVar5 = param_2 + 0x11;
  do {
    _Ch = 0x5c;
    plVar5[-0x10] = (ulonglong)(uVar1 * 0x60000) + param_2[0xf9];
    *plVar5 = param_2[0xfa] + (ulonglong)(uVar1 * 0x18000) * 4;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    iVar4 = 0x2f;
    iVar3 = _Ch;
    if ((pcVar2 != (char *)0x0) ||
       (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f), iVar3 = iVar4, pcVar2 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar3);
    }
    FUN_140001d50(5);
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    iVar3 = _Ch;
    if ((pcVar2 != (char *)0x0) ||
       (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f), iVar3 = iVar4, pcVar2 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar3);
    }
    FUN_140001d50(5);
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    iVar3 = _Ch;
    if ((pcVar2 != (char *)0x0) ||
       (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f), iVar3 = iVar4, pcVar2 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar3);
    }
    FUN_140001d50(5);
    uVar1 = uVar1 + 1;
    plVar5 = plVar5 + 1;
  } while (uVar1 < 0x10);
  param_2[0xf5] = param_4;
  param_2[0xf6] = (longlong)param_2;
  *(undefined1 *)(param_1 + 0xdb8) = 1;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if ((pcVar2 != (char *)0x0) ||
     (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f), _Ch = iVar4, pcVar2 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
  }
LAB_140008cad:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_140008cdc @ 140008cdc
// =============================================================================

undefined8
FUN_140008cdc(longlong param_1,byte param_2,int param_3,ulonglong param_4,ulonglong param_5,
             uint param_6)

{
  longlong *plVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int _Ch;
  int local_res18 [2];
  ulonglong local_res20;
  
  plVar1 = (longlong *)(param_1 + 0x128);
  local_res20 = param_4;
  uVar2 = FUN_140007140((longlong)plVar1,param_3,param_2,local_res18,(undefined4 *)0x0,
                        (longlong *)0x0,(undefined4 *)0x0,(undefined4 *)0x0);
  _Ch = 0x5c;
  if (uVar2 != 0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_140008d86;
      _Ch = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
LAB_140008d86:
    FUN_1400065f0(uVar2);
    FUN_140001d50(1);
    return 0xc0000001;
  }
  if (local_res18[0] == 1) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_1400090a2;
      _Ch = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
    goto LAB_1400090a2;
  }
  *(undefined8 *)
   ((longlong)plVar1 + (-(ulonglong)(param_3 != 0) & 0x180) + 0x8e8 + (ulonglong)param_2 * 0x30) = 0
  ;
  *(undefined4 *)
   ((longlong)plVar1 + (-(ulonglong)(param_3 != 0) & 0x180) + 0x8f0 + (ulonglong)param_2 * 0x30) = 0
  ;
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  iVar5 = 0x2f;
  if (param_3 == 0) {
    iVar4 = _Ch;
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) {
        iVar4 = 0x2f;
        goto LAB_140008ea1;
      }
    }
    else {
LAB_140008ea1:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar4);
    }
    FUN_140001d50(5);
    uVar2 = FUN_140007108(plVar1,param_2,local_res20,param_5,param_6,0,'\0');
  }
  else {
    iVar4 = _Ch;
    if ((pcVar3 != (char *)0x0) ||
       (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f), iVar4 = iVar5, pcVar3 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar4);
    }
    FUN_140001d50(5);
    uVar2 = FUN_1400070cc(plVar1,param_2,param_5,local_res20,param_6,0,'\0');
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (uVar2 == 0) {
    if ((pcVar3 != (char *)0x0) ||
       (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f), _Ch = iVar5, pcVar3 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,_Ch);
    }
    FUN_140001d50(5);
    return 0;
  }
  if ((pcVar3 != (char *)0x0) ||
     (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f), _Ch = iVar5, pcVar3 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
  }
  FUN_1400065f0(uVar2);
LAB_1400090a2:
  FUN_140001d50(1);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_1400090d8 @ 1400090d8
// =============================================================================

undefined8 FUN_1400090d8(longlong param_1,byte param_2,int param_3,ulonglong param_4,uint *param_5)

{
  longlong *plVar1;
  longlong *plVar2;
  uint uVar3;
  char *pcVar4;
  ulonglong uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int _Ch;
  int local_68 [2];
  ulonglong local_60;
  longlong local_58;
  longlong lStack_50;
  
  plVar1 = (longlong *)(param_1 + 0x128);
  uVar7 = param_5[3];
  plVar2 = (longlong *)(*(longlong *)(param_5 + 4) + 0x10 + (ulonglong)param_5[2] * 0x18);
  local_58 = *plVar2;
  lStack_50 = plVar2[1];
  uVar3 = FUN_140007140((longlong)plVar1,param_3,param_2,local_68,(undefined4 *)0x0,(longlong *)0x0,
                        (undefined4 *)0x0,(undefined4 *)0x0);
  _Ch = 0x5c;
  if (uVar3 != 0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_1400091b1;
      _Ch = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
LAB_1400091b1:
    FUN_1400065f0(uVar3);
    FUN_140001d50(5);
    return 0xc0000001;
  }
  if (local_68[0] == 1) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_14000959e;
      _Ch = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
    goto LAB_14000959e;
  }
  *(undefined8 *)
   ((longlong)plVar1 + (-(ulonglong)(param_3 != 0) & 0x180) + 0x8e8 + (ulonglong)param_2 * 0x30) = 0
  ;
  *(undefined4 *)
   ((longlong)plVar1 + (-(ulonglong)(param_3 != 0) & 0x180) + 0x8f0 + (ulonglong)param_2 * 0x30) = 0
  ;
  iVar8 = 0x2f;
  if (param_5[3] == 1) {
    uVar7 = (int)lStack_50 - *param_5;
    uVar5 = (ulonglong)*param_5 + local_58;
    if (param_3 == 0) {
      local_60 = uVar5;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x5c);
      iVar6 = _Ch;
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f);
        if (pcVar4 != (char *)0x0) {
          iVar6 = 0x2f;
          goto LAB_14000931b;
        }
      }
      else {
LAB_14000931b:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                ,iVar6);
      }
      uVar5 = local_60;
      FUN_140001d50(5);
      uVar7 = FUN_140007108(plVar1,param_2,param_4,uVar5,uVar7,0,'\0');
    }
    else {
      local_60 = param_4;
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x5c);
      iVar6 = _Ch;
      if ((pcVar4 != (char *)0x0) ||
         (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                           ,0x2f), iVar6 = iVar8, pcVar4 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                ,iVar6);
      }
      FUN_140001d50(5);
      uVar7 = FUN_1400070cc(plVar1,param_2,uVar5,local_60,uVar7,0,'\0');
    }
  }
  else {
    *(ulonglong *)(param_1 + 0x8f0) = param_4;
    *(int *)(param_1 + 0x8f4) = (int)(param_4 >> 0x20);
    *(uint **)(param_1 + 0xd60) = param_5;
    if (param_3 == 0) {
      uVar7 = FUN_140007010(plVar1,param_2,uVar7 + 1,0,1,0,'\0',0x140009ef0,plVar1);
    }
    else {
      uVar7 = FUN_140006f50(plVar1,param_2,uVar7 + 1,0,1,0,'\0',0x140009ef0,plVar1);
    }
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (uVar7 == 0) {
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,_Ch);
    }
    FUN_140001d50(5);
    return 0;
  }
  if ((pcVar4 != (char *)0x0) ||
     (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,_Ch);
  }
  FUN_1400065f0(uVar7);
LAB_14000959e:
  FUN_140001d50(5);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_1400095dc @ 1400095dc
// =============================================================================

undefined8
FUN_1400095dc(longlong param_1,byte param_2,byte param_3,int param_4,ulonglong param_5,uint *param_6
             )

{
  longlong *plVar1;
  longlong lVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  int iVar9;
  
  puVar3 = param_6;
  plVar1 = (longlong *)(param_1 + 0x128);
  uVar5 = param_6[3];
  lVar2 = *(longlong *)(*(longlong *)(param_6 + 4) + 0x10 + (ulonglong)param_6[2] * 0x18);
  uVar4 = FUN_140007140((longlong)plVar1,param_4,param_2,(undefined4 *)&param_6,(undefined4 *)0x0,
                        (longlong *)0x0,(undefined4 *)0x0,(undefined4 *)0x0);
  if (uVar4 == 0) {
    if ((int)param_6 == 1) {
      iVar9 = 0x5c;
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x5c);
      if (pcVar6 == (char *)0x0) {
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f);
        if (pcVar6 == (char *)0x0) goto LAB_140009c59;
        iVar9 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar9);
      goto LAB_140009c59;
    }
    uVar4 = FUN_140007140((longlong)plVar1,param_4,param_3,(undefined4 *)&param_6,(undefined4 *)0x0,
                          (longlong *)0x0,(undefined4 *)0x0,(undefined4 *)0x0);
    if (uVar4 == 0) {
      if ((int)param_6 == 1) {
        iVar9 = 0x5c;
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x5c);
        if (pcVar6 == (char *)0x0) {
          pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                           ,0x2f);
          if (pcVar6 == (char *)0x0) goto LAB_140009c59;
          iVar9 = 0x2f;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                ,iVar9);
        goto LAB_140009c59;
      }
      uVar8 = -(ulonglong)(param_4 != 0) & 0x180;
      uVar7 = -(ulonglong)(param_4 != 0) & 0x180;
      *(undefined8 *)((longlong)plVar1 + uVar8 + 0x8e8 + (ulonglong)param_2 * 0x30) = 0;
      *(undefined4 *)((longlong)plVar1 + uVar7 + 0x8f0 + (ulonglong)param_2 * 0x30) = 0;
      *(undefined8 *)((longlong)plVar1 + uVar8 + 0x8e8 + (ulonglong)param_3 * 0x30) = 0;
      *(undefined4 *)((longlong)plVar1 + uVar7 + 0x8f0 + (ulonglong)param_3 * 0x30) = 0;
      if (puVar3[3] == 1) {
        uVar7 = (ulonglong)*puVar3 + lVar2;
        uVar5 = puVar3[1];
        if (param_4 == 0) {
          iVar9 = 0x5c;
          pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                           ,0x5c);
          if (pcVar6 == (char *)0x0) {
            pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                             ,0x2f);
            iVar9 = 0x2f;
            if (pcVar6 != (char *)0x0) goto LAB_140009941;
          }
          else {
LAB_140009941:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                    ,iVar9);
          }
          FUN_140001d50(5);
          uVar5 = FUN_140007108(plVar1,param_2,param_5,uVar7,uVar5,0,'\0');
        }
        else {
          pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                           ,0x5c);
          if (pcVar6 == (char *)0x0) {
            pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                             ,0x2f);
            if (pcVar6 != (char *)0x0) {
              iVar9 = 0x2f;
              goto LAB_140009a10;
            }
          }
          else {
            iVar9 = 0x5c;
LAB_140009a10:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                    ,iVar9);
          }
          FUN_140001d50(5);
          uVar5 = FUN_1400070cc(plVar1,param_2,uVar7,param_5,uVar5,0,'\0');
        }
      }
      else {
        *(ulonglong *)(param_1 + 0x8f0) = param_5;
        *(int *)(param_1 + 0x8f4) = (int)(param_5 >> 0x20);
        *(uint **)(param_1 + 0xd60) = puVar3;
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x5c);
        if (pcVar6 == (char *)0x0) {
          pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                           ,0x2f);
          if (pcVar6 != (char *)0x0) {
            iVar9 = 0x2f;
            goto LAB_140009adc;
          }
        }
        else {
          iVar9 = 0x5c;
LAB_140009adc:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                  ,iVar9);
        }
        FUN_140001d50(5);
        if (param_4 == 0) {
          uVar5 = FUN_140007068(plVar1,param_2,param_3,uVar5 + 1,0,1,0,0,FUN_140009c90,plVar1);
        }
        else {
          uVar5 = FUN_140006fac(plVar1,param_2,param_3,uVar5 + 1,0,1,0,0,FUN_140009c90,plVar1);
        }
      }
      iVar9 = 0x2f;
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x5c);
      if (uVar5 == 0) {
        if (pcVar6 == (char *)0x0) {
          pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                           ,0x2f);
          if (pcVar6 == (char *)0x0) goto LAB_140009bb1;
        }
        else {
          iVar9 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                ,iVar9);
LAB_140009bb1:
        FUN_140001d50(5);
        return 0;
      }
      if (pcVar6 == (char *)0x0) {
        pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                         ,0x2f);
        if (pcVar6 != (char *)0x0) goto LAB_140009c22;
      }
      else {
        iVar9 = 0x5c;
LAB_140009c22:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                ,iVar9);
      }
      FUN_1400065f0(uVar5);
LAB_140009c59:
      FUN_140001d50(1);
      return 0xc0000001;
    }
    iVar9 = 0x5c;
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar6 == (char *)0x0) {
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar6 != (char *)0x0) {
        iVar9 = 0x2f;
        goto LAB_1400097f2;
      }
    }
    else {
LAB_1400097f2:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
              ,iVar9);
    }
    FUN_1400065f0(uVar4);
    goto LAB_1400096d5;
  }
  iVar9 = 0x5c;
  pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar6 == (char *)0x0) {
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar6 != (char *)0x0) {
      iVar9 = 0x2f;
      goto LAB_1400096ba;
    }
  }
  else {
LAB_1400096ba:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,iVar9);
  }
  FUN_1400065f0(uVar4);
LAB_1400096d5:
  FUN_140001d50(1);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_140009c90 @ 140009c90
// =============================================================================

ulonglong FUN_140009c90(longlong *param_1,longlong *param_2,uint *param_3,int param_4,uint *param_5,
                       longlong *param_6,longlong param_7)

{
  longlong *plVar1;
  uint uVar2;
  uint uVar3;
  longlong lVar4;
  uint *puVar5;
  char *pcVar6;
  ulonglong uVar7;
  uint *puVar8;
  undefined8 uVar9;
  uint *puVar10;
  int iVar11;
  uint uVar12;
  
  puVar5 = param_5;
  puVar8 = *(uint **)(param_7 + 0xc38);
  uVar12 = *param_5;
  uVar2 = puVar8[3];
  if (uVar12 < uVar2) {
    uVar3 = puVar8[2];
    lVar4 = *(longlong *)(puVar8 + 4);
    if (uVar12 == 0) {
      plVar1 = (longlong *)(lVar4 + 0x10 + (ulonglong)uVar3 * 0x18);
      uVar12 = (int)plVar1[1] - *puVar8;
      puVar8 = (uint *)((ulonglong)*puVar8 + *plVar1);
    }
    else if (uVar12 == uVar2 - 1) {
      uVar12 = puVar8[1];
      puVar8 = *(uint **)(lVar4 + 0x10 + (ulonglong)((uVar3 - 1) + uVar2) * 0x18);
    }
    else {
      plVar1 = (longlong *)(lVar4 + 0x10 + (ulonglong)(uVar12 + uVar3) * 0x18);
      puVar8 = (uint *)*plVar1;
      uVar12 = (uint)plVar1[1];
    }
    puVar10 = (uint *)(*(longlong *)(param_7 + 0x7c8) + *param_6);
    param_5 = puVar10;
    param_7 = (longlong)puVar8;
    if (param_4 == 0) {
      param_5 = puVar8;
      param_7 = (longlong)puVar10;
    }
    *param_1 = param_7;
    iVar11 = 0x5c;
    *param_2 = (longlong)param_5;
    *param_3 = uVar12;
    *puVar5 = *puVar5 + 1;
    *param_6 = *param_6 + (ulonglong)uVar12;
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x5c);
    if (pcVar6 == (char *)0x0) {
      iVar11 = 0x2f;
      pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                       ,0x2f);
      if (pcVar6 == (char *)0x0) goto LAB_140009e74;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,iVar11);
LAB_140009e74:
    uVar9 = FUN_140001d50(5);
    return CONCAT71((int7)((ulonglong)uVar9 >> 8),1);
  }
  iVar11 = 0x5c;
  pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar6 == (char *)0x0) {
    iVar11 = 0x2f;
    pcVar6 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar6 == (char *)0x0) goto LAB_140009d14;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
          ,iVar11);
LAB_140009d14:
  uVar7 = FUN_140001d50(1);
  return uVar7 & 0xffffffffffffff00;
}



// =============================================================================
// Function: FUN_140009ef0 @ 140009ef0
// =============================================================================

undefined8
FUN_140009ef0(longlong *param_1,longlong *param_2,uint *param_3,int param_4,byte param_5,
             longlong param_6)

{
  longlong *plVar1;
  uint *puVar2;
  longlong lVar3;
  char *pcVar4;
  undefined8 uVar5;
  longlong lVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  longlong local_res8;
  
  puVar2 = *(uint **)(param_6 + 0xc38);
  puVar8 = (uint *)((ulonglong)param_5 * 0x30 +
                   param_6 + (ulonglong)(-(uint)(param_4 != 0) & 0x180) + 0x8e0);
  uVar9 = puVar8[4];
  if (uVar9 == 0) {
    plVar1 = (longlong *)(*(longlong *)(puVar2 + 4) + 0x10 + (ulonglong)puVar2[2] * 0x18);
    uVar9 = (int)plVar1[1] - *puVar2;
    lVar3 = (ulonglong)*puVar2 + *plVar1;
  }
  else if (uVar9 == puVar2[3] - 1) {
    lVar3 = *(longlong *)
             (*(longlong *)(puVar2 + 4) + 0x10 + (ulonglong)((puVar2[2] - 1) + puVar2[3]) * 0x18);
    uVar9 = puVar2[1];
  }
  else {
    plVar1 = (longlong *)(*(longlong *)(puVar2 + 4) + 0x10 + (ulonglong)(uVar9 + puVar2[2]) * 0x18);
    lVar3 = *plVar1;
    uVar9 = (uint)plVar1[1];
  }
  lVar6 = *(longlong *)(param_6 + 0x7c8) + *(longlong *)(puVar8 + 2);
  local_res8 = lVar6;
  param_6 = lVar3;
  if (param_4 == 0) {
    local_res8 = lVar3;
    param_6 = lVar6;
  }
  *param_1 = param_6;
  *param_2 = local_res8;
  *param_3 = uVar9;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) {
      iVar7 = 0x2f;
      goto LAB_14000a07f;
    }
  }
  else {
    iVar7 = 0x5c;
LAB_14000a07f:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
            ,iVar7);
  }
  FUN_140001d50(5);
  puVar8[4] = puVar8[4] + 1;
  *puVar8 = *param_3;
  *(ulonglong *)(puVar8 + 2) = *(longlong *)(puVar8 + 2) + (ulonglong)*param_3;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar4 == (char *)0x0) goto LAB_14000a118;
    iVar7 = 0x2f;
  }
  else {
    iVar7 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
          ,iVar7);
LAB_14000a118:
  uVar5 = FUN_140001d50(5);
  return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
}



// =============================================================================
// Function: FUN_14000a170 @ 14000a170
// =============================================================================

undefined8
FUN_14000a170(longlong param_1,uint *param_2,ulonglong param_3,undefined8 param_4,char param_5)

{
  undefined8 uVar1;
  char *pcVar2;
  int _Ch;
  undefined1 local_838 [2096];
  
  FUN_140008970(param_1,(longlong *)(param_1 + 0x128),local_838,0x140001d00);
  uVar1 = FUN_1400095dc(param_1,0,1,(uint)(param_5 != '\0'),param_3,param_2);
  if ((int)uVar1 != 0) {
    return 0;
  }
  _Ch = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    _Ch = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000a213;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
          ,_Ch);
LAB_14000a213:
  FUN_140001d50(5);
  return param_4;
}



// =============================================================================
// Function: FUN_14000a25c @ 14000a25c
// =============================================================================

undefined8
FUN_14000a25c(longlong param_1,uint *param_2,ulonglong param_3,undefined8 param_4,byte param_5,
             char param_6)

{
  undefined8 uVar1;
  char *pcVar2;
  int _Ch;
  undefined1 local_838 [2096];
  
  FUN_140008970(param_1,(longlong *)(param_1 + 0x128),local_838,0x140001d00);
  uVar1 = FUN_1400090d8(param_1,param_5,(uint)(param_6 != '\0'),param_3,param_2);
  if ((int)uVar1 != 0) {
    return 0;
  }
  _Ch = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    _Ch = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000a2ff;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
          ,_Ch);
LAB_14000a2ff:
  FUN_140001d50(5);
  return param_4;
}



// =============================================================================
// Function: FUN_14000a348 @ 14000a348
// =============================================================================

uint FUN_14000a348(longlong param_1,ulonglong param_2,ulonglong param_3,uint param_4,int param_5)

{
  undefined8 uVar1;
  char *pcVar2;
  int _Ch;
  undefined1 local_838 [2096];
  
  FUN_140008970(param_1,(longlong *)(param_1 + 0x128),local_838,0x140001d00);
  uVar1 = FUN_140008cdc(param_1,0,(uint)(param_5 != 0),param_3,param_2,param_4);
  if ((int)uVar1 != 0) {
    return 0;
  }
  _Ch = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    _Ch = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000a3f2;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_hal_pcie.c"
          ,_Ch);
LAB_14000a3f2:
  FUN_140001d50(5);
  return param_4;
}



// =============================================================================
// Function: FUN_14000a438 @ 14000a438
// =============================================================================

void FUN_14000a438(longlong param_1)

{
  char *pcVar1;
  int _Ch;
  
  if (param_1 != 0) {
    KeClearEvent();
    return;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto code_r0x00014000a4b7;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,_Ch);
code_r0x00014000a4b7:
  FUN_140001d50(1);
  return;
}



// =============================================================================
// Function: FUN_14000a4f4 @ 14000a4f4
// =============================================================================

int FUN_14000a4f4(longlong param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined8 local_58;
  code *pcStack_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  undefined8 uStack_18;
  undefined8 local_10;
  
  local_30 = 0;
  local_10 = 0;
  local_20 = *(undefined8 *)(param_1 + 0x10);
  uStack_38 = 0;
  uStack_18 = 0;
  local_40 = 0x38;
  uStack_28 = 0x100000001;
  FUN_1400063e4((longlong *)(param_1 + 0xf98),0x10000,0,0);
  local_48 = 1;
  local_58 = 0x18;
  pcStack_50 = FUN_14000b1c0;
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,&local_58,&local_40,param_1 + 0xf88);
  if (iVar1 < 0) {
    iVar3 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar3 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000a5f7;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar3);
LAB_14000a5f7:
    FUN_140001d50(5);
    return iVar1;
  }
  local_48 = 1;
  local_58 = 0x18;
  pcStack_50 = FUN_14000ae90;
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,&local_58,&local_40,param_1 + 0xf90);
  if (iVar1 < 0) {
    iVar3 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar3 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000a5f7;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar3);
    goto LAB_14000a5f7;
  }
  local_48 = 1;
  local_58 = 0x18;
  pcStack_50 = FUN_14000a7d0;
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,&local_58,&local_40,param_1 + 0xf80);
  iVar3 = 0x5c;
  if (iVar1 < 0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar3 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000a5f7;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar3);
    goto LAB_14000a5f7;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    iVar3 = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000a781;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,iVar3);
LAB_14000a781:
  FUN_140001d50(5);
  return iVar1;
}



// =============================================================================
// Function: FUN_14000a7c4 @ 14000a7c4
// =============================================================================

void FUN_14000a7c4(longlong param_1)

{
  FUN_14000646c((longlong *)(param_1 + 0xf98));
  return;
}



// =============================================================================
// Function: FUN_14000a7d0 @ 14000a7d0
// =============================================================================

void FUN_14000a7d0(undefined8 param_1)

{
  uint uVar1;
  char *pcVar2;
  undefined8 uVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  int iVar7;
  int _Ch;
  byte local_res10 [8];
  uint local_res18 [2];
  
  iVar7 = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  _Ch = 0x2f;
  if ((pcVar2 != (char *)0x0) ||
     (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f), iVar7 = _Ch, pcVar2 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar7);
  }
  FUN_140001d50(5);
  uVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  lVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar3,PTR_DAT_140019018);
  uVar1 = FUN_1400066cc((longlong *)(lVar4 + 0x128),local_res10,local_res18);
  if (uVar1 != 0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000a8f8;
    }
    else {
      _Ch = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,_Ch);
LAB_14000a8f8:
    FUN_1400065f0(uVar1);
    FUN_140001d50(1);
    return;
  }
  if (local_res18[0] == 0) {
    if (local_res10[0] < 2) {
      lVar5 = lVar4 + 0xe68;
    }
    else if (local_res10[0] == 2) {
      lVar5 = lVar4 + 0xec8;
    }
    else {
      if (local_res10[0] != 3) goto LAB_14000aaa2;
      lVar5 = lVar4 + 0xf28;
    }
    if (lVar5 == 0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x5c);
      if (pcVar2 == (char *)0x0) {
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                         ,0x2f);
        iVar7 = _Ch;
        if (pcVar2 != (char *)0x0) goto LAB_14000a9a1;
      }
      else {
        iVar7 = 0x5c;
LAB_14000a9a1:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                ,iVar7);
      }
      FUN_140001d50(1);
    }
    else {
      KeSetEvent(lVar5,0,0);
    }
  }
  if (local_res18[0] != 1) goto LAB_14000aaa2;
  if (local_res10[0] < 2) {
    lVar5 = lVar4 + 0xe38;
  }
  else if (local_res10[0] == 2) {
    lVar5 = lVar4 + 0xe98;
  }
  else {
    if (local_res10[0] != 3) goto LAB_14000aaa2;
    lVar5 = lVar4 + 0xef8;
  }
  if (lVar5 != 0) {
    KeSetEvent(lVar5,0,0);
    goto LAB_14000aaa2;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    iVar7 = _Ch;
    if (pcVar2 != (char *)0x0) goto LAB_14000aa53;
  }
  else {
    iVar7 = 0x5c;
LAB_14000aa53:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar7);
  }
  FUN_140001d50(1);
LAB_14000aaa2:
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(lVar4 + 0xf48));
  plVar6 = (longlong *)**(longlong **)(lVar4 + 0xf40);
  if (plVar6 != *(longlong **)(lVar4 + 0xf40)) {
    do {
      if ((*(byte *)((longlong)plVar6 + -0x84) & 1) != 0) {
        if (plVar6[-0x10] == 0) {
          pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                           ,0x5c);
          if (pcVar2 == (char *)0x0) {
            pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                             ,0x2f);
            iVar7 = _Ch;
            if (pcVar2 != (char *)0x0) goto LAB_14000ab14;
          }
          else {
            iVar7 = 0x5c;
LAB_14000ab14:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                    ,iVar7);
          }
          FUN_140001d50(1);
        }
        else {
          KeSetEvent(plVar6[-0x10],0,0);
        }
      }
      plVar6 = (longlong *)*plVar6;
    } while (plVar6 != (longlong *)*(longlong *)(lVar4 + 0xf40));
  }
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(lVar4 + 0xf48));
  return;
}



// =============================================================================
// Function: FUN_14000abb0 @ 14000abb0
// =============================================================================

undefined8 FUN_14000abb0(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000abf9;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,_Ch);
LAB_14000abf9:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14000ac30 @ 14000ac30
// =============================================================================

undefined8 FUN_14000ac30(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000ac79;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,_Ch);
LAB_14000ac79:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14000acb0 @ 14000acb0
// =============================================================================

undefined8 FUN_14000acb0(undefined8 param_1,uint param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  char *pcVar3;
  int iVar4;
  bool bVar5;
  
  uVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  lVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar1,PTR_DAT_140019018);
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar3 != (char *)0x0) {
      iVar4 = 0x2f;
      goto LAB_14000ad41;
    }
  }
  else {
    iVar4 = 0x5c;
LAB_14000ad41:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar4);
  }
  uVar1 = FUN_140001d50(5);
  if (param_2 < 0xb) {
    if (param_2 == 10) {
      uVar1 = *(undefined8 *)(lVar2 + 0xf90);
    }
    else {
      if (5 < param_2) {
        iVar4 = param_2 - 6;
        goto LAB_14000addd;
      }
      if (param_2 == 5) goto LAB_14000ae79;
      if (param_2 == 0) {
        uVar1 = *(undefined8 *)(lVar2 + 0xf80);
      }
      else {
        iVar4 = param_2 - 1;
        if (iVar4 != 0) goto LAB_14000ad93;
        uVar1 = *(undefined8 *)(lVar2 + 0xf88);
      }
    }
    uVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar1);
    goto LAB_14000ae79;
  }
  if (param_2 < 0x11) {
    if ((param_2 == 0x10) || (param_2 == 0xb)) goto LAB_14000ae79;
    iVar4 = param_2 - 0xc;
LAB_14000addd:
    if (iVar4 == 0) goto LAB_14000ae79;
LAB_14000ad93:
    if ((iVar4 == 1) || (iVar4 == 2)) goto LAB_14000ae79;
    bVar5 = iVar4 == 3;
  }
  else {
    if (((param_2 == 0x11) || (param_2 == 0x12)) || (param_2 == 0x13)) goto LAB_14000ae79;
    bVar5 = param_2 == 0x15;
  }
  if (bVar5) goto LAB_14000ae79;
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar3 != (char *)0x0) {
      iVar4 = 0x2f;
      goto LAB_14000ae4a;
    }
  }
  else {
    iVar4 = 0x5c;
LAB_14000ae4a:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar4);
  }
  uVar1 = FUN_140001d50(1);
LAB_14000ae79:
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// =============================================================================
// Function: FUN_14000ae90 @ 14000ae90
// =============================================================================

void FUN_14000ae90(undefined8 param_1)

{
  char *pcVar1;
  undefined8 uVar2;
  longlong lVar3;
  int _Ch;
  int iVar4;
  undefined4 local_res10 [2];
  int local_res18 [2];
  undefined4 local_res20 [2];
  
  iVar4 = 0x5c;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  _Ch = 0x2f;
  if ((pcVar1 != (char *)0x0) ||
     (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f), iVar4 = _Ch, pcVar1 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar4);
  }
  FUN_140001d50(5);
  local_res18[0] = 0;
  uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  lVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar2,PTR_DAT_140019018);
  uVar2 = FUN_14000edb8(lVar3,local_res18,local_res10,local_res20);
  if ((int)uVar2 != 0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      iVar4 = _Ch;
      if (pcVar1 != (char *)0x0) goto LAB_14000afaa;
    }
    else {
      iVar4 = 0x5c;
LAB_14000afaa:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
              ,iVar4);
    }
    FUN_140001d50(1);
  }
  *(int *)(lVar3 + 0x1088) = *(int *)(lVar3 + 0x1088) + 1;
  if (local_res18[0] == 1) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_14000b19c;
    }
    else {
      _Ch = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,_Ch);
LAB_14000b19c:
    FUN_140001d50(2);
    return;
  }
  if (local_res18[0] == 2) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_14000b19c;
    }
    else {
      _Ch = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,_Ch);
    goto LAB_14000b19c;
  }
  if (local_res18[0] != 3) {
    return;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000b033;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,_Ch);
LAB_14000b033:
  FUN_140001d50(1);
  return;
}



// =============================================================================
// Function: FUN_14000b1c0 @ 14000b1c0
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_14000b1c0(undefined8 param_1)

{
  uint uVar1;
  char *pcVar2;
  undefined8 uVar3;
  longlong lVar4;
  byte bVar5;
  longlong *plVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  int _Ch;
  undefined1 auStackY_108 [32];
  undefined8 local_c8 [2];
  undefined4 local_b8;
  undefined4 local_b4;
  uint local_b0;
  undefined4 local_a8 [8];
  undefined8 local_88;
  undefined8 local_78 [8];
  ulonglong local_38;
  
  local_38 = DAT_1400191d0 ^ (ulonglong)auStackY_108;
  iVar9 = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  iVar8 = 0x2f;
  if ((pcVar2 != (char *)0x0) ||
     (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f), iVar9 = iVar8, pcVar2 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar9);
  }
  FUN_140001d50(5);
  local_c8[0] = 0;
  uVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  lVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar3,PTR_DAT_140019018);
  KeQuerySystemTimePrecise(local_c8);
  local_b8 = 0;
  local_88 = local_c8[0];
  local_b4 = FUN_14000b7cc(lVar4,0x208016c);
  local_b0 = FUN_14000b7cc(lVar4,0x2080170);
  FUN_14000b8d4(lVar4,1,0x2080168);
  _Ch = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  iVar9 = _Ch;
  if ((pcVar2 != (char *)0x0) ||
     (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x2f), iVar9 = iVar8, pcVar2 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar9);
  }
  FUN_140001d50(5);
  if (local_b0 < 0x7ffffdc) {
    bVar5 = 0;
    puVar7 = local_a8;
    do {
      FUN_1400056cc(lVar4,0,'\0',4,local_b0 + (uint)bVar5 * 4,puVar7);
      bVar5 = bVar5 + 1;
      puVar7 = puVar7 + 1;
    } while (bVar5 < 8);
  }
  plVar6 = (longlong *)(lVar4 + 0xf98);
  uVar1 = FUN_140006354((longlong)plVar6);
  if (*(uint *)(lVar4 + 4000) <= uVar1) {
    uVar1 = FUN_140006488(plVar6,local_78,0x40);
    if (uVar1 == 0x40) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x5c);
      if ((pcVar2 != (char *)0x0) ||
         (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                           ,0x2f), _Ch = iVar8, pcVar2 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                ,_Ch);
      }
      FUN_140001d50(2);
    }
    else {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x5c);
      if (pcVar2 == (char *)0x0) {
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                         ,0x2f);
        iVar9 = iVar8;
        if (pcVar2 != (char *)0x0) goto LAB_14000b407;
      }
      else {
        iVar9 = 0x5c;
LAB_14000b407:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                ,iVar9);
      }
      FUN_140001d50(1);
    }
  }
  uVar1 = FUN_140006548(plVar6,(undefined8 *)&local_b8,0x40);
  if (uVar1 == 0x40) goto LAB_14000b50d;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    iVar9 = iVar8;
    if (pcVar2 != (char *)0x0) goto LAB_14000b4dc;
  }
  else {
    iVar9 = 0x5c;
LAB_14000b4dc:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
            ,iVar9);
  }
  FUN_140001d50(1);
LAB_14000b50d:
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(lVar4 + 0xf48));
  plVar6 = (longlong *)**(longlong **)(lVar4 + 0xf40);
  if (plVar6 != *(longlong **)(lVar4 + 0xf40)) {
    do {
      if ((*(byte *)((longlong)plVar6 + -0x84) & 2) != 0) {
        if (plVar6[-0xf] == 0) {
          pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                           ,0x5c);
          if (pcVar2 == (char *)0x0) {
            pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                             ,0x2f);
            iVar9 = iVar8;
            if (pcVar2 != (char *)0x0) goto LAB_14000b583;
          }
          else {
            iVar9 = 0x5c;
LAB_14000b583:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                    ,iVar9);
          }
          FUN_140001d50(1);
        }
        else {
          KeSetEvent(plVar6[-0xf],0,0);
        }
      }
      plVar6 = (longlong *)*plVar6;
    } while (plVar6 != (longlong *)*(longlong *)(lVar4 + 0xf40));
  }
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(lVar4 + 0xf48));
  return;
}



// =============================================================================
// Function: FUN_14000b634 @ 14000b634
// =============================================================================

void FUN_14000b634(longlong param_1)

{
  char *pcVar1;
  int _Ch;
  
  if (param_1 != 0) {
    KeSetEvent(param_1,0,0);
    return;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto code_r0x00014000b6b3;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,_Ch);
code_r0x00014000b6b3:
  FUN_140001d50(1);
  return;
}



// =============================================================================
// Function: FUN_14000b6f4 @ 14000b6f4
// =============================================================================

undefined8 FUN_14000b6f4(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  char *pcVar1;
  undefined8 uVar2;
  int _Ch;
  undefined8 local_res8;
  
  local_res8 = param_4;
  if (param_1 != 0) {
    uVar2 = KeWaitForSingleObject(param_1,0,0,0,&local_res8);
    return uVar2;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000b759;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
          ,_Ch);
LAB_14000b759:
  FUN_140001d50(1);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_14000b7cc @ 14000b7cc
// =============================================================================

undefined4 FUN_14000b7cc(longlong param_1,uint param_2)

{
  char *pcVar1;
  byte bVar2;
  int _Ch;
  undefined4 local_res10 [6];
  
  local_res10[0] = 0;
  if (*(char *)(param_1 + 0x98) != '\0') {
    if (0x6ffffff < param_2) {
      param_2 = param_2 + 0xf9000000;
      bVar2 = 4;
      goto LAB_14000b8ba;
    }
    if (param_2 < 0x2000000) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_14000b878;
        _Ch = 0x2f;
      }
      else {
        _Ch = 0x5c;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
              ,_Ch);
LAB_14000b878:
      FUN_140001d50(1);
      return local_res10[0];
    }
    param_2 = param_2 + 0xfe000000;
  }
  bVar2 = 2;
LAB_14000b8ba:
  FUN_1400056cc(param_1,bVar2,'\0',4,param_2,local_res10);
  return local_res10[0];
}



// =============================================================================
// Function: FUN_14000b8d4 @ 14000b8d4
// =============================================================================

void FUN_14000b8d4(longlong param_1,undefined4 param_2,uint param_3)

{
  char *pcVar1;
  byte bVar2;
  int _Ch;
  undefined4 local_res10 [6];
  
  local_res10[0] = param_2;
  if (*(char *)(param_1 + 0x98) != '\0') {
    if (0x6ffffff < param_3) {
      param_3 = param_3 + 0xf9000000;
      bVar2 = 4;
      goto LAB_14000b9c5;
    }
    if (param_3 < 0x2000000) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_14000b983;
        _Ch = 0x2f;
      }
      else {
        _Ch = 0x5c;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_isr.c"
              ,_Ch);
LAB_14000b983:
      FUN_140001d50(1);
      return;
    }
    param_3 = param_3 + 0xfe000000;
  }
  bVar2 = 2;
LAB_14000b9c5:
  FUN_1400056cc(param_1,bVar2,'\x01',4,param_3,local_res10);
  return;
}



// =============================================================================
// Function: FUN_14000b9d8 @ 14000b9d8
// =============================================================================

ulonglong FUN_14000b9d8(longlong param_1,ulonglong param_2,ulonglong param_3,uint param_4,
                       byte param_5,int param_6)

{
  longlong lVar1;
  uint uVar2;
  char *pcVar3;
  ulonglong uVar4;
  int iVar5;
  uint local_res8 [2];
  
  local_res8[0] = 0;
  lVar1 = *(longlong *)(param_1 + 0x128);
  if ((*(uint *)(param_1 + 0xf78) & 1) == 0) {
    iVar5 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14000ba7d;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
LAB_14000ba7d:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  iVar5 = 99999;
  do {
    FUN_140005a98(lVar1,(uint)param_5,0,local_res8);
    if (1 < local_res8[0] - 1) break;
    KeDelayExecutionThread(0,0);
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  if (param_6 == 0) {
    iVar5 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14000ba7d;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
    goto LAB_14000ba7d;
  }
  if (param_5 == 0) {
    uVar2 = FUN_14000a348(param_1,param_3,param_2,param_4,0);
    if ((longlong)(int)uVar2 == (ulonglong)param_4) goto LAB_14000bc3d;
    iVar5 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14000bc1f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
  }
  else {
    uVar2 = FUN_14000a348(param_1,param_3,param_2,param_4,1);
    if ((longlong)(int)uVar2 == (ulonglong)param_4) goto LAB_14000bc3d;
    iVar5 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14000bc1f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
  }
LAB_14000bc1f:
  FUN_140001d50(1);
LAB_14000bc3d:
  uVar4 = FUN_14000b6f4((-(ulonglong)(param_5 != 0) & 0xffffffffffffffd0) + 0xe68 + param_1,0,0,
                        0xfffffffffd050f80);
  while ((param_6 = param_6 + -1, param_6 != 0 &&
         (FUN_140005a98(lVar1,(uint)param_5,0,local_res8), local_res8[0] - 1 < 2))) {
    KeDelayExecutionThread(0,0);
  }
  if (param_6 != 0) {
    return uVar4 & 0xffffffff;
  }
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_14000bcd4 @ 14000bcd4
// =============================================================================

undefined4 FUN_14000bcd4(longlong param_1,int param_2)

{
  undefined8 uVar1;
  char *pcVar2;
  int _Ch;
  undefined8 local_res18 [2];
  
  local_res18[0] = 0xffffffffffffff9c;
  uVar1 = FUN_14000fd68(param_1,param_2);
  if ((int)uVar1 == 0) {
    KeDelayExecutionThread(0,0,local_res18);
    return 0;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000bd38;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,_Ch);
LAB_14000bd38:
  FUN_140001d50(1);
  return 0xffffffff;
}



// =============================================================================
// Function: FUN_14000bd88 @ 14000bd88
// =============================================================================

void FUN_14000bd88(undefined8 param_1,int param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
  }
  return;
}



// =============================================================================
// Function: FUN_14000bdb8 @ 14000bdb8
// =============================================================================

void FUN_14000bdb8(undefined8 param_1,int param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
  }
  return;
}



// =============================================================================
// Function: FUN_14000bde8 @ 14000bde8
// =============================================================================

void FUN_14000bde8(longlong param_1,byte param_2)

{
  char *pcVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  uint local_res10 [2];
  uint local_res18 [2];
  undefined8 local_res20;
  
  local_res10[0] = 0;
  local_res20 = 0xfffffffffffe7960;
  FUN_14000593c(param_1,'\0',4,0x80,local_res10);
  if (param_2 == ((byte)(local_res10[0] >> 0x10) & 0xf)) {
    return;
  }
  iVar4 = 0x5c;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar3 = 0x2f;
  if ((pcVar1 != (char *)0x0) ||
     (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar4 = iVar3, pcVar1 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar4);
  }
  FUN_140001d50(3);
  FUN_14000593c(param_1,'\0',4,0x80,local_res10);
  if (((local_res10[0] >> 4 ^ *(uint *)(param_1 + 0xf0)) & 0xf000) != 0) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if ((pcVar1 != (char *)0x0) ||
       (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar4 = iVar3, pcVar1 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar4);
    }
    FUN_140001d50(2);
    FUN_14000593c(param_1,'\0',4,4,local_res10);
    if (((local_res10[0] & 6) == 0) || (local_res10[0] == 0xffffffff)) {
      *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if ((pcVar1 != (char *)0x0) ||
         (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f), iVar4 = iVar3, pcVar1 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar4);
      }
      FUN_140001d50(1);
      return;
    }
  }
  local_res10[0] = 0;
  FUN_14000593c(param_1,'\0',4,0xa0,local_res10);
  local_res10[0] = local_res10[0] & 0xfffffff0 | (uint)param_2;
  FUN_14000593c(param_1,'\x01',4,0xa0,local_res10);
  local_res10[0] = 0;
  FUN_14000593c(param_1,'\0',4,0x80c,local_res10);
  local_res10[0] = local_res10[0] & 0xfffdffff;
  FUN_14000593c(param_1,'\x01',4,0x80c,local_res10);
  local_res10[0] = 0;
  FUN_14000593c(param_1,'\0',4,0x80c,local_res10);
  local_res10[0] = local_res10[0] | 0x20000;
  FUN_14000593c(param_1,'\x01',4,0x80c,local_res10);
  local_res10[0] = 0xffffffff;
  bVar2 = 0;
  local_res18[0] = 0xffffffff;
  do {
    KeDelayExecutionThread(0,0,&local_res20);
    FUN_14000593c(param_1,'\0',4,0x80c,local_res10);
    FUN_14000593c(param_1,'\0',4,0x80,local_res18);
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar1 != (char *)0x0) {
        iVar4 = 0x2f;
        goto LAB_14000c148;
      }
    }
    else {
      iVar4 = 0x5c;
LAB_14000c148:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar4);
    }
    FUN_140001d50(3);
    if ((local_res18[0] >> 0x10 & 0xf) == (uint)param_2) {
      FUN_14000593c(param_1,'\0',4,4,local_res10);
      if (((local_res10[0] & 6) != 0) && (local_res10[0] != 0xffffffff)) {
        iVar4 = 0x5c;
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar1 == (char *)0x0) {
          iVar4 = 0x2f;
          pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar1 != (char *)0x0) goto LAB_14000c26f;
        }
        else {
LAB_14000c26f:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,iVar4);
        }
        FUN_140001d50(3);
        if (bVar2 < 5) {
          return;
        }
        break;
      }
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        iVar4 = 0x2f;
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar1 != (char *)0x0) goto LAB_14000c1f8;
      }
      else {
LAB_14000c1f8:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar4);
      }
      FUN_140001d50(2);
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 5);
  if (((local_res10[0] & 6) != 0) && (local_res10[0] != 0xffffffff)) {
    return;
  }
  iVar4 = 0x5c;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    iVar4 = 0x2f;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000c2fe;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,iVar4);
LAB_14000c2fe:
  FUN_140001d50(1);
  *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
  return;
}



// =============================================================================
// Function: FUN_14000c348 @ 14000c348
// =============================================================================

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



// =============================================================================
// Function: FUN_14000e0d4 @ 14000e0d4
// =============================================================================

void FUN_14000e0d4(longlong param_1,byte param_2)

{
  char *pcVar1;
  int iVar2;
  char cVar3;
  uint local_res10 [2];
  uint local_res18 [2];
  undefined8 local_res20;
  
  local_res10[0] = 0;
  local_res20 = 0xfffffffffff0bdc0;
  cVar3 = '\x03';
  FUN_14000593c(param_1,'\0',4,0x80,local_res10);
  if (param_2 == ((byte)(local_res10[0] >> 0x10) & 0xf)) {
    return;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000e16f;
    iVar2 = 0x2f;
  }
  else {
    iVar2 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,iVar2);
LAB_14000e16f:
  FUN_140001d50(3);
  do {
    local_res10[0] = 0;
    cVar3 = cVar3 + -1;
    FUN_14000593c(param_1,'\0',4,0xa0,local_res10);
    local_res10[0] = local_res10[0] & 0xfffffff0 | (uint)param_2;
    FUN_14000593c(param_1,'\x01',4,0xa0,local_res10);
    local_res10[0] = 0;
    FUN_14000593c(param_1,'\0',4,0x80c,local_res10);
    local_res10[0] = local_res10[0] & 0xfffdffff;
    FUN_14000593c(param_1,'\x01',4,0x80c,local_res10);
    local_res10[0] = 0;
    FUN_14000593c(param_1,'\0',4,0x80c,local_res10);
    local_res10[0] = local_res10[0] | 0x20000;
    FUN_14000593c(param_1,'\x01',4,0x80c,local_res10);
    local_res10[0] = 0xffffffff;
    local_res18[0] = 0xffffffff;
    KeDelayExecutionThread(0,0,&local_res20);
    FUN_14000593c(param_1,'\0',4,0x80c,local_res10);
    FUN_14000593c(param_1,'\0',4,0x80,local_res18);
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar1 != (char *)0x0) {
        iVar2 = 0x2f;
        goto LAB_14000e2f2;
      }
    }
    else {
      iVar2 = 0x5c;
LAB_14000e2f2:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar2);
    }
    FUN_140001d50(3);
    if ((local_res18[0] >> 0x10 & 0xf) == (uint)param_2) {
      FUN_14000593c(param_1,'\0',4,4,local_res10);
      if (((local_res10[0] & 6) != 0) && (local_res10[0] != 0xffffffff)) {
        iVar2 = 0x5c;
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if ((pcVar1 != (char *)0x0) ||
           (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), iVar2 = 0x2f, pcVar1 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,iVar2);
        }
        FUN_140001d50(3);
        return;
      }
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar1 != (char *)0x0) {
          iVar2 = 0x2f;
          goto LAB_14000e39b;
        }
      }
      else {
        iVar2 = 0x5c;
LAB_14000e39b:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar2);
      }
      FUN_140001d50(1);
      *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
    }
    if (cVar3 == '\0') {
      return;
    }
  } while( true );
}



// =============================================================================
// Function: FUN_14000e45c @ 14000e45c
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_14000e45c(longlong param_1)

{
  undefined8 *puVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined8 uVar4;
  char *pcVar5;
  ulonglong uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined1 auStackY_148 [32];
  longlong *local_f8;
  ulonglong local_f0;
  longlong local_e8;
  longlong lStack_e0;
  longlong local_d8;
  longlong lStack_d0;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 local_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined *local_a8;
  char *local_a0;
  undefined *local_98;
  undefined *local_90;
  undefined1 *local_88;
  undefined1 *local_80;
  undefined1 *local_78;
  undefined1 *local_70;
  undefined1 *local_68;
  undefined1 *local_60;
  char *local_58;
  char *local_50;
  undefined *local_48;
  ulonglong local_38;
  
  local_38 = DAT_1400191d0 ^ (ulonglong)auStackY_148;
  local_f8 = (longlong *)0x0;
  local_88 = &LAB_140014e40;
  local_48 = &DAT_140014ec0;
  local_80 = &LAB_140014e50;
  local_90 = &DAT_140014ec0;
  local_78 = &LAB_140014e60;
  local_70 = &LAB_140014e70;
  local_68 = &LAB_140014e80;
  local_60 = &LAB_140014e90;
  local_58 = "A9-V1";
  local_50 = "A9-V2";
  local_a8 = &DAT_140014ed0;
  local_a0 = "EEPROM";
  local_98 = &DAT_140014ef0;
  FUN_140011880(&local_e8,0,(undefined1 *)0x40);
  if ((*(uint *)(param_1 + 0xfc0) < 3) || (*(int *)(param_1 + 0xfc4) == -2)) {
    puVar1 = *(undefined8 **)(param_1 + 0x20);
    uVar4 = puVar1[1];
    *(undefined8 *)(param_1 + 0xa8) = *puVar1;
    *(undefined8 *)(param_1 + 0xb0) = uVar4;
    uVar4 = puVar1[3];
    *(undefined8 *)(param_1 + 0xb8) = puVar1[2];
    *(undefined8 *)(param_1 + 0xc0) = uVar4;
    uVar4 = puVar1[5];
    *(undefined8 *)(param_1 + 200) = puVar1[4];
    *(undefined8 *)(param_1 + 0xd0) = uVar4;
    uVar4 = puVar1[7];
    *(undefined8 *)(param_1 + 0xd8) = puVar1[6];
    *(undefined8 *)(param_1 + 0xe0) = uVar4;
  }
  else {
    uVar4 = FUN_14000ed00(&local_f0,(longlong *)&local_f8,0x40);
    if ((int)uVar4 < 0) {
      iVar8 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_14000e5ad;
        iVar8 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar8);
LAB_14000e5ad:
      FUN_140001d50(1);
      return 0xffffffff;
    }
    uVar6 = FUN_14000f3a0(param_1,(ulonglong)*(uint *)(param_1 + 0xfc4) + 0x1010000000,local_f0,0x40
                          ,0,100000);
    plVar3 = local_f8;
    if ((int)uVar6 < 0) {
      if (local_f8 != (longlong *)0x0) {
        MmFreeContiguousMemory();
      }
      iVar8 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_14000e5ad;
        iVar8 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar8);
      goto LAB_14000e5ad;
    }
    lVar2 = local_f8[1];
    *(longlong *)(param_1 + 0xa8) = *local_f8;
    *(longlong *)(param_1 + 0xb0) = lVar2;
    lVar2 = local_f8[3];
    *(longlong *)(param_1 + 0xb8) = local_f8[2];
    *(longlong *)(param_1 + 0xc0) = lVar2;
    lVar2 = local_f8[5];
    *(longlong *)(param_1 + 200) = local_f8[4];
    *(longlong *)(param_1 + 0xd0) = lVar2;
    lVar2 = local_f8[7];
    *(longlong *)(param_1 + 0xd8) = local_f8[6];
    *(longlong *)(param_1 + 0xe0) = lVar2;
    uVar6 = FUN_14000f3a0(param_1,0x101004ff80,local_f0,0x40,0,100000);
    if ((int)uVar6 < 0) {
      MmFreeContiguousMemory();
      iVar8 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_14000e5ad;
        iVar8 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar8);
      goto LAB_14000e5ad;
    }
    local_e8 = *plVar3;
    lStack_e0 = plVar3[1];
    local_d8 = plVar3[2];
    lStack_d0 = plVar3[3];
    local_c8 = (undefined4)plVar3[4];
    uStack_c4 = *(undefined4 *)((longlong)plVar3 + 0x24);
    uStack_c0 = (undefined4)plVar3[5];
    uStack_bc = *(undefined4 *)((longlong)plVar3 + 0x2c);
    local_b8 = (undefined4)plVar3[6];
    uStack_b4 = *(undefined4 *)((longlong)plVar3 + 0x34);
    uStack_b0 = (undefined4)plVar3[7];
    uStack_ac = *(undefined4 *)((longlong)plVar3 + 0x3c);
    MmFreeContiguousMemory(plVar3);
  }
  iVar8 = 0x5c;
  if ((int)local_e8 == 0xcbaa) {
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = 0x2f, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
  }
  else {
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if (pcVar5 == (char *)0x0) {
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_14000e843;
      iVar7 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar7);
  }
LAB_14000e843:
  iVar9 = 0x2f;
  FUN_140001d50(3);
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar7 = iVar8;
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar7);
  }
  FUN_140001d50(3);
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar7 = iVar8;
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar7);
  }
  FUN_140001d50(3);
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar7 = iVar8;
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar7);
  }
  FUN_140001d50(3);
  if (*(int *)(param_1 + 0xb8) == 2) {
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
    FUN_140001d50(3);
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
    FUN_140001d50(3);
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
  }
  else {
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
    FUN_140001d50(3);
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar7 = iVar8;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
  }
  FUN_140001d50(3);
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar7 = iVar8;
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar7 = iVar9, pcVar5 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar7);
  }
  FUN_140001d50(3);
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar8 = iVar9, pcVar5 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar8);
  }
  FUN_140001d50(3);
  return 0;
}



// =============================================================================
// Function: FUN_14000ed00 @ 14000ed00
// =============================================================================

undefined8 FUN_14000ed00(undefined8 *param_1,longlong *param_2,undefined4 param_3)

{
  longlong lVar1;
  char *pcVar2;
  undefined8 uVar3;
  int _Ch;
  
  lVar1 = MmAllocateContiguousMemory(param_3,0xffffffffffffffff);
  *param_2 = lVar1;
  if (lVar1 != 0) {
    uVar3 = MmGetPhysicalAddress(lVar1);
    *param_1 = uVar3;
    return 0;
  }
  _Ch = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    _Ch = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000ed66;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,_Ch);
LAB_14000ed66:
  FUN_140001d50(1);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_14000edb8 @ 14000edb8
// =============================================================================

undefined8
FUN_14000edb8(longlong param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  char *pcVar1;
  int iVar2;
  
  if (*(uint *)(param_1 + 0xfc0) < 3) {
    FUN_1400056cc(param_1,0,'\0',4,0x60,param_2);
    FUN_1400056cc(param_1,0,'\0',4,0x70,param_3);
    FUN_1400056cc(param_1,0,'\0',4,0x18,param_4);
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_14000efb2;
      iVar2 = 0x2f;
    }
    else {
      iVar2 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar2);
LAB_14000efb2:
    FUN_140001d50(5);
    return 0;
  }
  if (*(int *)(param_1 + 0xfc4) == -2) {
    FUN_1400056cc(param_1,0,'\0',4,0x60,param_2);
    FUN_1400056cc(param_1,0,'\0',4,0x70,param_3);
    FUN_1400056cc(param_1,0,'\0',4,0x18,param_4);
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_14000efb2;
      iVar2 = 0x2f;
    }
    else {
      iVar2 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar2);
    goto LAB_14000efb2;
  }
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14000eedd;
    iVar2 = 0x2f;
  }
  else {
    iVar2 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,iVar2);
LAB_14000eedd:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14000f004 @ 14000f004
// =============================================================================

undefined8 FUN_14000f004(longlong param_1)

{
  uint *puVar1;
  char *pcVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar5;
  uint local_res8 [2];
  uint *local_res10;
  ulonglong local_res18 [2];
  
  local_res8[0] = 0;
  local_res10 = (uint *)0x0;
  if (*(uint *)(param_1 + 0xfc0) < 3) {
    FUN_1400056cc(param_1,0,'\0',4,100,local_res8);
    local_res8[0] = local_res8[0] & 0x3fff | 0xabcd4000;
    FUN_1400056cc(param_1,0,'\x01',4,100,local_res8);
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000f36b;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
LAB_14000f36b:
    FUN_140001d50(5);
    return 0;
  }
  if (*(int *)(param_1 + 0xfc4) == -2) {
    FUN_1400056cc(param_1,0,'\0',4,100,local_res8);
    local_res8[0] = local_res8[0] & 0x3fff | 0xabcd4000;
    FUN_1400056cc(param_1,0,'\x01',4,100,local_res8);
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000f36b;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
    goto LAB_14000f36b;
  }
  uVar3 = FUN_14000ed00(local_res18,(longlong *)&local_res10,4);
  if ((int)uVar3 < 0) {
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000f127;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
LAB_14000f127:
    FUN_140001d50(1);
    return 0xffffffff;
  }
  uVar4 = FUN_14000f3a0(param_1,(ulonglong)*(uint *)(param_1 + 0xfc4) + 0x1010000064,local_res18[0],
                        4,0,1000);
  puVar1 = local_res10;
  if ((int)uVar4 < 0) {
    if (local_res10 != (uint *)0x0) {
      MmFreeContiguousMemory();
    }
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000f127;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
    goto LAB_14000f127;
  }
  *local_res10 = *local_res10 & 0x3fff | 0xabcd4000;
  uVar4 = FUN_14000f3a0(param_1,(ulonglong)*(uint *)(param_1 + 0xfc4) + 0x1010000064,local_res18[0],
                        4,1,1000);
  if ((int)uVar4 < 0) {
    MmFreeContiguousMemory(puVar1);
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000f127;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
    goto LAB_14000f127;
  }
  iVar5 = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    iVar5 = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14000f2a6;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,iVar5);
LAB_14000f2a6:
  FUN_140001d50(5);
  MmFreeContiguousMemory(puVar1);
  return 0;
}



// =============================================================================
// Function: FUN_14000f3a0 @ 14000f3a0
// =============================================================================

ulonglong FUN_14000f3a0(longlong param_1,ulonglong param_2,ulonglong param_3,uint param_4,
                       byte param_5,int param_6)

{
  longlong lVar1;
  uint uVar2;
  char *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  uint local_res8 [2];
  
  local_res8[0] = 0;
  lVar1 = *(longlong *)(param_1 + 0x128);
  if ((*(uint *)(param_1 + 0xf78) & 1) == 0) {
    iVar6 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      iVar6 = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) goto LAB_14000f424;
    }
    else {
LAB_14000f424:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar6);
    }
    FUN_140001d50(1);
  }
  else {
    if (param_5 == 0) {
      uVar4 = FUN_14000b6f4(param_1 + 0xe50,0,0,0xfffffffffd050f80);
      uVar5 = uVar4 & 0xffffffff;
      if (((int)uVar4 != -0x3fffffff) && ((int)uVar4 != 0x102)) goto LAB_14000f507;
      iVar6 = 0x5c;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar3 == (char *)0x0) {
        iVar6 = 0x2f;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar3 == (char *)0x0) goto LAB_14000f77e;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar6);
LAB_14000f77e:
      FUN_140001d50(1);
      goto LAB_14000f797;
    }
    uVar4 = FUN_14000b6f4(param_1 + 0xe20,0,0,0xfffffffffd050f80);
    uVar5 = uVar4 & 0xffffffff;
    if (((int)uVar4 == -0x3fffffff) || ((int)uVar4 == 0x102)) {
      iVar6 = 0x5c;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar3 == (char *)0x0) {
        iVar6 = 0x2f;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar3 == (char *)0x0) goto LAB_14000f77e;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar6);
      goto LAB_14000f77e;
    }
LAB_14000f507:
    iVar6 = 99999;
    do {
      FUN_140005a98(lVar1,(uint)param_5,0,local_res8);
      if (1 < local_res8[0] - 1) break;
      KeDelayExecutionThread(0,0);
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    if (param_6 == 0) {
      iVar6 = 0x5c;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar3 == (char *)0x0) {
        iVar6 = 0x2f;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar3 == (char *)0x0) goto LAB_14000f77e;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar6);
      goto LAB_14000f77e;
    }
    if (param_5 == 0) {
      uVar2 = FUN_14000a348(param_1,param_3,param_2,param_4,0);
      if ((longlong)(int)uVar2 != (ulonglong)param_4) {
        iVar6 = 0x5c;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar3 == (char *)0x0) {
          iVar6 = 0x2f;
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar3 == (char *)0x0) goto LAB_14000f68d;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar6);
        goto LAB_14000f68d;
      }
    }
    else {
      uVar2 = FUN_14000a348(param_1,param_3,param_2,param_4,1);
      if ((longlong)(int)uVar2 != (ulonglong)param_4) {
        iVar6 = 0x5c;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar3 == (char *)0x0) {
          iVar6 = 0x2f;
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar3 == (char *)0x0) goto LAB_14000f68d;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar6);
LAB_14000f68d:
        FUN_140001d50(1);
      }
    }
    uVar5 = FUN_14000b6f4((-(ulonglong)(param_5 != 0) & 0xffffffffffffffd0) + 0xe68 + param_1,0,0,
                          0xfffffffffd050f80);
    iVar6 = param_6 + -1;
    uVar5 = uVar5 & 0xffffffff;
    if (iVar6 != 0) {
      do {
        FUN_140005a98(lVar1,(uint)param_5,0,local_res8);
        if (1 < local_res8[0] - 1) break;
        KeDelayExecutionThread(0,0);
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
      if (iVar6 != 0) goto LAB_14000f797;
    }
  }
  uVar5 = 0xc0000001;
LAB_14000f797:
  FUN_14000b634((-(ulonglong)(param_5 != 0) & 0xffffffffffffffd0) + param_1 + 0xe50);
  return uVar5;
}



// =============================================================================
// Function: FUN_14000f7d0 @ 14000f7d0
// =============================================================================

int FUN_14000f7d0(longlong param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  int _Ch;
  undefined8 local_res8;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar7;
  undefined8 uVar6;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  local_res8 = 0xffffffffff1b1e40;
  _Ch = 0x5c;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar1 = 0x2f;
  iVar3 = _Ch;
  if ((pcVar4 != (char *)0x0) ||
     (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar3 = iVar1, pcVar4 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar3);
  }
  uVar2 = (uint)*(byte *)(param_1 + 0xf5c);
  iVar3 = param_2[1];
  uVar5 = (uint)*(byte *)(param_1 + 0xf68);
  uVar6 = CONCAT44(uVar7,*param_2);
  uVar7 = 1;
  FUN_140001d50(5);
  if (*(char *)(param_1 + 0xf68) == '\0') {
    return 0;
  }
  if (*param_2 == 0) {
    if (*(char *)(param_1 + 0xf5c) == '\x01') {
      iVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),1,0,CONCAT44(uVar7,0x792),
                         "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                        );
      if (iVar3 < 0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if ((pcVar4 != (char *)0x0) ||
           (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), _Ch = iVar1, pcVar4 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,_Ch);
        }
        FUN_140001d50(1);
        return iVar3;
      }
      *(undefined1 *)(param_1 + 0xf5c) = 0;
      return iVar3;
    }
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), _Ch = iVar1, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,_Ch);
    }
    FUN_140001d50(2);
  }
  else {
    if (*param_2 != 1) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if ((pcVar4 != (char *)0x0) ||
         (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f), _Ch = iVar1, pcVar4 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,_Ch);
      }
      FUN_140001d50(1);
      return -0x3fffffff;
    }
    if ((*(char *)(param_1 + 0xf5c) == '\0') &&
       ((*(int *)(param_1 + 0xf58) == 0 || (param_2[1] != 0)))) {
      KeDelayExecutionThread(0,0,&local_res8);
      (*(code *)PTR__guard_dispatch_icall_140016240)
                (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),0,0x7a1,
                 "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                 ,uVar6,iVar3,uVar5,uVar2);
      *(undefined1 *)(param_1 + 0xf5c) = 1;
      return 0;
    }
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), _Ch = iVar1, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,_Ch);
    }
    FUN_140001d50(2);
  }
  return 0;
}



// =============================================================================
// Function: FUN_14000fb18 @ 14000fb18
// =============================================================================

undefined8 FUN_14000fb18(longlong param_1,int param_2)

{
  undefined8 uVar1;
  char *pcVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 local_res8;
  
  uVar4 = 0;
  local_res8 = 0xffffffffffffff9c;
  if (*(int *)(param_1 + 0xfc8) == param_2) {
    return 0;
  }
  uVar1 = FUN_14000b6f4(param_1 + 0xe20,0,0,0xfffffffffd050f80);
  if (((int)uVar1 == -0x3fffffff) || ((int)uVar1 == 0x102)) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14000fd1e;
      iVar3 = 0x2f;
    }
    else {
      iVar3 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar3);
LAB_14000fd1e:
    FUN_140001d50(1);
    return 0xffffffff;
  }
  uVar1 = FUN_14000b6f4(param_1 + 0xe50,0,0,0xfffffffffd050f80);
  if (((int)uVar1 != -0x3fffffff) && ((int)uVar1 != 0x102)) {
    uVar1 = FUN_14000fd68(param_1,param_2);
    if ((int)uVar1 == 0) {
      *(int *)(param_1 + 0xfc8) = param_2;
      KeDelayExecutionThread(0,0,&local_res8);
    }
    else {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar2 == (char *)0x0) {
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar2 != (char *)0x0) {
          iVar3 = 0x2f;
          goto LAB_14000fbff;
        }
      }
      else {
        iVar3 = 0x5c;
LAB_14000fbff:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar3);
      }
      FUN_140001d50(1);
      uVar4 = 0xffffffff;
    }
    FUN_14000b634(param_1 + 0xe50);
    goto LAB_14000fccc;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar3 = 0x2f;
      goto LAB_14000fc95;
    }
  }
  else {
    iVar3 = 0x5c;
LAB_14000fc95:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar3);
  }
  FUN_140001d50(1);
  uVar4 = 0xffffffff;
LAB_14000fccc:
  FUN_14000b634(param_1 + 0xe20);
  return uVar4;
}



// =============================================================================
// Function: FUN_14000fd68 @ 14000fd68
// =============================================================================

undefined8 FUN_14000fd68(longlong param_1,int param_2)

{
  longlong lVar1;
  char *pcVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar5;
  undefined4 *puVar6;
  int _Ch;
  int iVar7;
  bool bVar8;
  byte local_res8;
  undefined7 uStackX_9;
  int local_res10;
  int *local_res18;
  undefined4 *local_res20;
  undefined8 local_58 [3];
  
  local_58[0] = 0xfffffffffffb6c20;
  local_res20 = (undefined4 *)0x0;
  _Ch = 0x5c;
  local_res10 = param_2;
  if (*(uint *)(param_1 + 0xfc0) < 3) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14001028d;
      _Ch = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,_Ch);
LAB_14001028d:
    FUN_140001d50(1);
    return 0xffffffff;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  iVar7 = 0x2f;
  iVar5 = _Ch;
  if ((pcVar2 != (char *)0x0) ||
     (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x2f), iVar5 = iVar7, pcVar2 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
            ,iVar5);
  }
  FUN_140001d50(5);
  uVar3 = FUN_14000ed00((undefined8 *)&local_res8,(longlong *)&local_res20,0x10);
  puVar6 = local_res20;
  if ((int)uVar3 < 0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if ((pcVar2 != (char *)0x0) ||
       (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), _Ch = iVar7, pcVar2 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,_Ch);
    }
LAB_140010235:
    FUN_140001d50(1);
  }
  else {
    local_res20[1] = local_res10;
    local_res18 = local_res20 + 3;
    *local_res18 = -1;
    *local_res20 = 0xabcd4405;
    local_res20[2] = 0x89abcdef;
    if (*(uint *)(param_1 + 0xfc4) == 0xfffffffe) {
      FUN_1400056cc(param_1,0,'\x01',4,0x90,local_res20);
      FUN_1400056cc(param_1,0,'\x01',4,0x94,puVar6 + 1);
      FUN_1400056cc(param_1,0,'\x01',4,0x98,puVar6 + 2);
      local_res8 = 0;
      do {
        FUN_1400056cc(param_1,0,'\0',4,0x34,local_res18);
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        iVar5 = _Ch;
        if ((pcVar2 != (char *)0x0) ||
           (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), iVar5 = iVar7, pcVar2 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,iVar5);
        }
        FUN_140001d50(5);
        if (*local_res18 == 1) {
          bVar8 = local_res10 == 1;
LAB_14000ffcc:
          if (bVar8) goto LAB_14001017a;
        }
        else if (*local_res18 == 0) {
          bVar8 = local_res10 == 0;
          goto LAB_14000ffcc;
        }
        KeDelayExecutionThread(0);
        local_res8 = local_res8 + 1;
      } while (local_res8 < 0x1e);
    }
    else {
      uVar4 = FUN_14000b9d8(param_1,(ulonglong)*(uint *)(param_1 + 0xfc4) + 0x1010000090,
                            CONCAT71(uStackX_9,local_res8),0xc,1,1000);
      if ((int)uVar4 < 0) {
        MmFreeContiguousMemory(puVar6);
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if ((pcVar2 != (char *)0x0) ||
           (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), _Ch = iVar7, pcVar2 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,_Ch);
        }
        goto LAB_140010235;
      }
      lVar1 = CONCAT71(uStackX_9,local_res8);
      local_res8 = 0;
      do {
        uVar4 = FUN_14000b9d8(param_1,(ulonglong)*(uint *)(param_1 + 0xfc4) + 0x1010000034,
                              lVar1 + 0xc,4,0,1000);
        if ((int)uVar4 < 0) {
          MmFreeContiguousMemory(local_res20);
          pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x5c);
          if ((pcVar2 != (char *)0x0) ||
             (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                               ,0x2f), _Ch = iVar7, pcVar2 != (char *)0x0)) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                    ,_Ch);
          }
          goto LAB_140010235;
        }
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        iVar5 = _Ch;
        if ((pcVar2 != (char *)0x0) ||
           (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), iVar5 = iVar7, pcVar2 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,iVar5);
        }
        FUN_140001d50(5);
        if (*local_res18 == 1) {
          bVar8 = local_res10 == 1;
LAB_140010139:
          puVar6 = local_res20;
          if (bVar8) goto LAB_14001017a;
        }
        else if (*local_res18 == 0) {
          bVar8 = local_res10 == 0;
          goto LAB_140010139;
        }
        KeDelayExecutionThread(0,0,local_58);
        local_res8 = local_res8 + 1;
        puVar6 = local_res20;
      } while (local_res8 < 0x1e);
    }
LAB_14001015e:
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    if ((pcVar2 != (char *)0x0) ||
       (pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), _Ch = iVar7, pcVar2 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,_Ch);
    }
    FUN_140001d50(1);
    MmFreeContiguousMemory(puVar6);
  }
  return 0xffffffff;
LAB_14001017a:
  if (local_res8 < 0x1e) {
    MmFreeContiguousMemory(puVar6);
    return 0;
  }
  goto LAB_14001015e;
}



// =============================================================================
// Function: FUN_1400102d0 @ 1400102d0
// =============================================================================

undefined8 FUN_1400102d0(longlong param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  byte bVar3;
  char *pcVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  int iVar7;
  int iVar8;
  int _Ch;
  undefined4 *puVar9;
  undefined4 *local_res18;
  undefined4 *local_res20;
  ulonglong local_48 [3];
  
  local_res18 = (undefined4 *)0x0;
  _Ch = 0x5c;
  if (2 < *(uint *)(param_1 + 0xfc0)) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x5c);
    iVar8 = 0x2f;
    iVar7 = _Ch;
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f), iVar7 = iVar8, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
    FUN_140001d50(5);
    uVar5 = FUN_14000ed00(local_48,(longlong *)&local_res18,0x10);
    puVar9 = local_res18;
    if ((int)uVar5 < 0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if ((pcVar4 != (char *)0x0) ||
         (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,_Ch);
      }
LAB_1400103e2:
      FUN_140001d50(1);
      return 0xffffffff;
    }
    piVar1 = local_res18 + 1;
    *local_res18 = 0xabcd4406;
    *piVar1 = param_2;
    local_res20 = local_res18 + 2;
    *local_res20 = 0x89abcdef;
    piVar2 = local_res18 + 3;
    *piVar2 = -1;
    if (*(uint *)(param_1 + 0xfc4) == 0xfffffffe) {
      FUN_1400056cc(param_1,0,'\x01',4,0x90,local_res18);
      FUN_1400056cc(param_1,0,'\x01',4,0x94,piVar1);
      FUN_1400056cc(param_1,0,'\x01',4,0x98,local_res20);
      bVar3 = 0;
      do {
        FUN_1400056cc(param_1,0,'\0',4,0x38,piVar2);
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        iVar7 = _Ch;
        if ((pcVar4 != (char *)0x0) ||
           (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), iVar7 = iVar8, pcVar4 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,iVar7);
        }
        FUN_140001d50(5);
        if (*piVar2 == param_2) break;
        KeDelayExecutionThread(0);
        bVar3 = bVar3 + 1;
      } while (bVar3 < 0x1e);
      puVar9 = local_res18;
      if (0x1d < bVar3) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if ((pcVar4 != (char *)0x0) ||
           (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,_Ch);
        }
        FUN_140001d50(1);
        MmFreeContiguousMemory(puVar9);
        return 0xffffffff;
      }
    }
    else {
      uVar6 = FUN_14000b9d8(param_1,(ulonglong)*(uint *)(param_1 + 0xfc4) + 0x1010000090,local_48[0]
                            ,0xc,1,1000);
      if ((int)uVar6 < 0) {
        MmFreeContiguousMemory(puVar9);
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if ((pcVar4 != (char *)0x0) ||
           (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                  ,_Ch);
        }
        goto LAB_1400103e2;
      }
    }
    MmFreeContiguousMemory(puVar9);
    return 0;
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                     ,0x2f);
    if (pcVar4 == (char *)0x0) goto LAB_1400106dc;
    _Ch = 0x2f;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
          ,_Ch);
LAB_1400106dc:
  FUN_140001d50(1);
  return 0xffffffff;
}



// =============================================================================
// Function: FUN_140010720 @ 140010720
// =============================================================================

undefined8 FUN_140010720(longlong param_1,ulonglong param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  undefined8 uVar4;
  char *pcVar5;
  ulonglong uVar6;
  int iVar7;
  undefined8 uVar8;
  uint uVar9;
  uint uVar10;
  
  uVar10 = (uint)param_2;
  uVar8 = 0;
  if (*(uint *)(param_1 + 0xac) < 0x134da7b) {
    uVar4 = FUN_14000b6f4(param_1 + 0xe20,0,0,0xfffffffffd050f80);
    if (((int)uVar4 == -0x3fffffff) || ((int)uVar4 == 0x102)) {
      iVar7 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar7 = 0x2f;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_140010d0c;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
      goto LAB_140010d0c;
    }
    uVar4 = FUN_14000b6f4(param_1 + 0xe50,0,0,0xfffffffffd050f80);
    if (((int)uVar4 == -0x3fffffff) || ((int)uVar4 == 0x102)) {
      iVar7 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar7 = 0x2f;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 != (char *)0x0) goto LAB_140010cb5;
      }
      else {
LAB_140010cb5:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar7);
      }
      goto LAB_140010b4f;
    }
    uVar4 = FUN_1400102d0(param_1,uVar10);
    if ((int)uVar4 != 0) {
      iVar7 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar7 = 0x2f;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 != (char *)0x0) goto LAB_140010c6f;
      }
      else {
LAB_140010c6f:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar7);
      }
      goto LAB_1400109a7;
    }
LAB_1400109c8:
    *(uint *)(param_1 + 0xfcc) = uVar10;
  }
  else {
    if ((param_2 >> 3 & 0xf) == 0) {
      if (((param_2 & 4) != 0) &&
         ((0xfffffff < *(uint *)(param_1 + 0xf0) || (*(short *)(param_1 + 0xee) == 7)))) {
        uVar2 = *(uint *)(param_1 + 0xfd0) >> 3;
        bVar1 = (byte)uVar2 & 0xf;
        if ((uVar2 & 0xf) == 0) {
          bVar1 = 3;
        }
        uVar6 = (ulonglong)bVar1;
        if (*(short *)(param_1 + 0xee) == 7) {
          uVar9 = (uint)*(ushort *)(&DAT_140016cc2 + uVar6 * 4);
          uVar2 = (uint)(byte)(&DAT_140016cc0)[uVar6 * 4];
        }
        else if (*(short *)(param_1 + 0xee) == 8) {
          uVar9 = (uint)*(ushort *)(&DAT_140016d02 + uVar6 * 4);
          uVar2 = (uint)(byte)(&DAT_140016d00)[uVar6 * 4];
        }
        else {
          uVar9 = (uint)*(ushort *)(&DAT_140016d42 + uVar6 * 4);
          uVar2 = (uint)(byte)(&DAT_140016d40)[uVar6 * 4];
        }
        uVar10 = uVar9 << 0x11 | uVar2 << 8 | uVar10 & 3;
        goto LAB_1400108d5;
      }
    }
    else {
      if ((*(uint *)(param_1 + 0xf0) < 0x10000000) && (*(short *)(param_1 + 0xee) != 7)) {
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_14001084e;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar7);
LAB_14001084e:
        FUN_140001d50(1);
        return 0xffffffff;
      }
      uVar6 = (ulonglong)((uint)(param_2 >> 3) & 0xf);
      if (*(short *)(param_1 + 0xee) == 7) {
        uVar9 = (uint)*(ushort *)(&DAT_140016cc2 + uVar6 * 4);
        uVar2 = (uint)(byte)(&DAT_140016cc0)[uVar6 * 4];
      }
      else if (*(short *)(param_1 + 0xee) == 8) {
        uVar9 = (uint)*(ushort *)(&DAT_140016d02 + uVar6 * 4);
        uVar2 = (uint)(byte)(&DAT_140016d00)[uVar6 * 4];
      }
      else {
        uVar9 = (uint)*(ushort *)(&DAT_140016d42 + uVar6 * 4);
        uVar2 = (uint)(byte)(&DAT_140016d40)[uVar6 * 4];
      }
      uVar10 = uVar9 << 0x11 | uVar2 << 8 | uVar10 & 3;
LAB_1400108d5:
      uVar10 = uVar10 | 0x18;
    }
    uVar4 = FUN_14000b6f4(param_1 + 0xe20,0,0,0xfffffffffd050f80);
    if (((int)uVar4 == -0x3fffffff) || ((int)uVar4 == 0x102)) {
      iVar7 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar7 = 0x2f;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_140010d0c;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
LAB_140010d0c:
      FUN_140001d50(1);
      return 0xffffffff;
    }
    uVar4 = FUN_14000b6f4(param_1 + 0xe50,0,0,0xfffffffffd050f80);
    if (((int)uVar4 == -0x3fffffff) || ((int)uVar4 == 0x102)) {
      iVar7 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar7 = 0x2f;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_140010b4f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
LAB_140010b4f:
      FUN_140001d50(1);
      uVar8 = 0xffffffff;
      goto LAB_140010b77;
    }
    iVar7 = *(int *)(param_1 + 0xfc8);
    if (iVar7 == 0) {
      uVar4 = FUN_1400102d0(param_1,uVar10);
      if ((int)uVar4 == 0) goto LAB_1400109c8;
      iVar7 = 0x5c;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                       ,0x5c);
      if (pcVar5 == (char *)0x0) {
        iVar7 = 0x2f;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x2f);
        if (pcVar5 == (char *)0x0) goto LAB_1400109a7;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
              ,iVar7);
    }
    else {
      iVar3 = FUN_14000bcd4(param_1,0);
      if (iVar3 == 0) {
        uVar4 = FUN_1400102d0(param_1,uVar10);
        if ((int)uVar4 == 0) {
          *(uint *)(param_1 + 0xfcc) = uVar10;
          iVar7 = FUN_14000bcd4(param_1,iVar7);
          if (iVar7 == 0) goto LAB_140010aff;
          iVar7 = 0x5c;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                             ,0x2f);
            if (pcVar5 != (char *)0x0) goto LAB_140010ac9;
          }
          else {
LAB_140010ac9:
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                    ,iVar7);
          }
          FUN_140001d50(1);
          uVar8 = 0;
          goto LAB_140010aff;
        }
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_1400109a7;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar7);
      }
      else {
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_1400109a7;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_mod.c"
                ,iVar7);
      }
    }
LAB_1400109a7:
    FUN_140001d50(1);
    uVar8 = 0xffffffff;
  }
LAB_140010aff:
  FUN_14000b634(param_1 + 0xe50);
LAB_140010b77:
  FUN_14000b634(param_1 + 0xe20);
  return uVar8;
}



// =============================================================================
// Function: FUN_140010d58 @ 140010d58
// =============================================================================

void FUN_140010d58(longlong param_1,char param_2)

{
  byte *pbVar1;
  longlong lVar2;
  longlong lVar3;
  uint local_res10 [2];
  
  pbVar1 = (byte *)(param_1 + 0xfe8);
  lVar2 = param_1 + 0xfec;
  if (param_2 == '\0') {
    lVar3 = 7;
    do {
      FUN_14000593c(param_1,'\x01',4,(ulonglong)*pbVar1,lVar2);
      lVar2 = lVar2 + 8;
      pbVar1 = pbVar1 + 8;
      lVar3 = lVar3 + -1;
    } while (lVar3 != 0);
    local_res10[0] = *(uint *)(param_1 + 0x1024) & 0xff;
    FUN_14000593c(param_1,'\x01',1,(ulonglong)*(byte *)(param_1 + 0x1020),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x102c) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1028),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1034) & 0xff00;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1030),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x103c) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1038),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1044) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1040),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x104c) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1048),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1054) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1050),local_res10);
    FUN_14000593c(param_1,'\0',2,(ulonglong)*(byte *)(param_1 + 0x1030),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1034) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1030),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1034) & 0xffff | 0xf9000000;
    FUN_14000593c(param_1,'\x01',4,(ulonglong)*(byte *)(param_1 + 0x1030),local_res10);
    FUN_14000593c(param_1,'\0',2,(ulonglong)*(byte *)(param_1 + 0x1030),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1034) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1030),local_res10);
    FUN_14000593c(param_1,'\0',4,(ulonglong)*(byte *)(param_1 + 0x1058),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x105c) & 0xffff | 0x18a0000;
    FUN_14000593c(param_1,'\x01',4,(ulonglong)*(byte *)(param_1 + 0x1058),local_res10);
    FUN_14000593c(param_1,'\0',4,(ulonglong)*(byte *)(param_1 + 0x1058),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1064);
    FUN_14000593c(param_1,'\x01',4,(ulonglong)*(byte *)(param_1 + 0x1060),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x106c);
    FUN_14000593c(param_1,'\x01',4,(ulonglong)*(byte *)(param_1 + 0x1068),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1074) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1070),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x107c);
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1078),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x105c);
    FUN_14000593c(param_1,'\x01',4,(ulonglong)*(byte *)(param_1 + 0x1058),local_res10);
    local_res10[0] = *(uint *)(param_1 + 0x1084) & 0xffff;
    FUN_14000593c(param_1,'\x01',2,(ulonglong)*(byte *)(param_1 + 0x1080),local_res10);
  }
  else {
    lVar3 = 0x14;
    do {
      FUN_14000593c(param_1,'\0',4,(ulonglong)*pbVar1,lVar2);
      lVar2 = lVar2 + 8;
      pbVar1 = pbVar1 + 8;
      lVar3 = lVar3 + -1;
    } while (lVar3 != 0);
  }
  return;
}



// =============================================================================
// Function: __security_check_cookie @ 140011160
// =============================================================================

/* WARNING: This is an inlined function */

void __cdecl __security_check_cookie(uintptr_t _StackCookie)

{
  int in_EDX;
  
  if ((_StackCookie == DAT_1400191d0) && ((short)(_StackCookie >> 0x30) == 0)) {
    return;
  }
  FUN_140011190(_StackCookie,in_EDX);
  return;
}



// =============================================================================
// Function: _guard_check_icall @ 140011180
// =============================================================================

void _guard_check_icall(void)

{
  return;
}



// =============================================================================
// Function: FUN_140011190 @ 140011190
// =============================================================================

void FUN_140011190(undefined8 param_1,int param_2)

{
  code *pcVar1;
  char *_Str;
  
  _Str = (char *)0x2;
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)();
                    /* WARNING: Could not recover jumptable at 0x000140011197. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  strrchr(_Str,param_2);
  return;
}



// =============================================================================
// Function: strrchr @ 140011197
// =============================================================================

char * __cdecl strrchr(char *_Str,int _Ch)

{
  char *pcVar1;
  
                    /* WARNING: Could not recover jumptable at 0x000140011197. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pcVar1 = strrchr(_Str,_Ch);
  return pcVar1;
}



// =============================================================================
// Function: __GSHandlerCheck @ 1400111a0
// =============================================================================

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio 2019 Release */

undefined8
__GSHandlerCheck(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4);
  return 1;
}



// =============================================================================
// Function: __GSHandlerCheckCommon @ 1400111c0
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* Library Function - Single Match
    __GSHandlerCheckCommon
   
   Library: Visual Studio 2019 Release */

ulonglong __GSHandlerCheckCommon(undefined8 param_1,longlong param_2)

{
  byte bVar1;
  ulonglong uVar2;
  
  uVar2 = *(ulonglong *)(param_2 + 8);
  bVar1 = *(byte *)((ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8) + 3 + uVar2);
  if ((bVar1 & 0xf) != 0) {
    uVar2 = (ulonglong)(bVar1 & 0xfffffff0);
  }
  return uVar2;
}



// =============================================================================
// Function: DbgPrint @ 140011220
// =============================================================================

void DbgPrint(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011220. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DbgPrint();
  return;
}



// =============================================================================
// Function: _vsnprintf @ 140011226
// =============================================================================

int __cdecl _vsnprintf(char *_Dest,size_t _Count,char *_Format,va_list _Args)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x000140011226. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = _vsnprintf(_Dest,_Count,_Format,_Args);
  return iVar1;
}



// =============================================================================
// Function: swprintf_s @ 14001122c
// =============================================================================

int __cdecl swprintf_s(wchar_t *_Dst,size_t _SizeInWords,wchar_t *_Format,...)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00014001122c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = swprintf_s(_Dst,_SizeInWords,_Format);
  return iVar1;
}



// =============================================================================
// Function: wcsncpy @ 140011232
// =============================================================================

wchar_t * __cdecl wcsncpy(wchar_t *_Dest,wchar_t *_Source,size_t _Count)

{
  wchar_t *pwVar1;
  
                    /* WARNING: Could not recover jumptable at 0x000140011232. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pwVar1 = wcsncpy(_Dest,_Source,_Count);
  return pwVar1;
}



// =============================================================================
// Function: wcsstr @ 140011238
// =============================================================================

wchar_t * __cdecl wcsstr(wchar_t *_Str,wchar_t *_SubStr)

{
  wchar_t *pwVar1;
  
                    /* WARNING: Could not recover jumptable at 0x000140011238. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pwVar1 = wcsstr(_Str,_SubStr);
  return pwVar1;
}



// =============================================================================
// Function: wcstoul @ 14001123e
// =============================================================================

ulong __cdecl wcstoul(wchar_t *_Str,wchar_t **_EndPtr,int _Radix)

{
  ulong uVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00014001123e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = wcstoul(_Str,_EndPtr,_Radix);
  return uVar1;
}



// =============================================================================
// Function: sprintf @ 140011244
// =============================================================================

int __cdecl sprintf(char *_Dest,char *_Format,...)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x000140011244. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = sprintf(_Dest,_Format);
  return iVar1;
}



// =============================================================================
// Function: FUN_140011250 @ 140011250
// =============================================================================

/* WARNING: Removing unreachable block (ram,0x00014001128d) */
/* WARNING: Removing unreachable block (ram,0x000140011269) */
/* WARNING: Removing unreachable block (ram,0x00014001125a) */

undefined8 FUN_140011250(void)

{
  int *piVar1;
  longlong lVar2;
  uint uVar3;
  undefined8 uVar4;
  byte bVar5;
  byte in_XCR0;
  
  piVar1 = (int *)cpuid_basic_info(0);
  bVar5 = 0;
  lVar2 = cpuid_Version_info(1);
  uVar3 = *(uint *)(lVar2 + 0xc);
  if (6 < *piVar1) {
    bVar5 = 0;
    lVar2 = cpuid_Extended_Feature_Enumeration_info(7);
    if ((*(uint *)(lVar2 + 4) >> 9 & 1) != 0) {
      bVar5 = 2;
    }
  }
  if (((((uVar3 >> 0x14 & 1) != 0) && ((uVar3 >> 0x1b & 1) != 0)) && ((uVar3 >> 0x1c & 1) != 0)) &&
     (uVar4 = xinuse(0), (in_XCR0 & (byte)uVar4 & 6) == 6)) {
    bVar5 = bVar5 | 4;
  }
  DAT_140019200 = bVar5 | 1;
  return 0;
}



// =============================================================================
// Function: FxStubDriverUnloadCommon @ 1400112ec
// =============================================================================

/* Library Function - Single Match
    void __cdecl FxStubDriverUnloadCommon(void)
   
   Library: Visual Studio 2019 Release */

void __cdecl FxStubDriverUnloadCommon(void)

{
  FUN_14001172c(&DAT_140019208);
  WdfVersionUnbind(&DAT_14001a9c8,&DAT_140019208,DAT_14001a9e0);
  return;
}



// =============================================================================
// Function: entry @ 140011320
// =============================================================================

void entry(longlong param_1,undefined8 param_2)

{
  FUN_1400263c8();
  FxDriverEntryWorker(param_1,param_2);
  return;
}



// =============================================================================
// Function: FxDriverEntryWorker @ 14001134c
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    FxDriverEntryWorker
   
   Library: Visual Studio 2019 Release */

ulonglong FxDriverEntryWorker(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  
  if (param_1 == 0) {
    uVar2 = FUN_140026000(0,param_2);
  }
  else {
    _DAT_14001a9c8 = 0x2080000;
    _DAT_14001a9d0 = &DAT_14001a7b0;
    _DAT_14001a9e8 = param_1;
    RtlCopyUnicodeString(&DAT_14001a9c8);
    uVar2 = WdfVersionBind(param_1,&DAT_14001a9c8,&DAT_140019208,&DAT_14001a9e0);
    if (-1 < (int)uVar2) {
      _DAT_14001a9b8 = *(code **)(DAT_14001a9d8 + 0x648);
      uVar1 = FUN_1400115a8(&DAT_140019208);
      if (-1 < (int)uVar1) {
        uVar3 = FUN_1400114e0();
        uVar1 = (uint)uVar3;
        if (-1 < (int)uVar1) {
          uVar2 = FUN_140026000(param_1,param_2);
          uVar1 = (uint)uVar2;
          if (-1 < (int)uVar1) {
            if (*(char *)(DAT_14001a9e0 + 0x30) == '\0') {
              if ((*(uint *)(DAT_14001a9e0 + 8) & 2) != 0) {
                _DAT_14001a9b8 = FUN_1400114a0;
              }
            }
            else {
              if (*(longlong *)(param_1 + 0x68) != 0) {
                DAT_14001a9f0 = *(longlong *)(param_1 + 0x68);
              }
              *(code **)(param_1 + 0x68) = FxStubDriverUnload;
            }
            return 0;
          }
          DbgPrintEx(0x4d,0,"DriverEntry failed 0x%x for driver %wZ\n",uVar2 & 0xffffffff,
                     &DAT_14001a9c8);
        }
      }
      FxStubDriverUnloadCommon();
      uVar2 = (ulonglong)uVar1;
    }
  }
  return uVar2;
}



// =============================================================================
// Function: FUN_1400114a0 @ 1400114a0
// =============================================================================

void FUN_1400114a0(void)

{
  FxStubDriverUnloadCommon();
  return;
}



// =============================================================================
// Function: FxStubDriverUnload @ 1400114b0
// =============================================================================

/* Library Function - Single Match
    FxStubDriverUnload
   
   Library: Visual Studio 2019 Release */

void FxStubDriverUnload(void)

{
  if ((DAT_14001a9f0 != (code *)0x0) && (DAT_14001a9f0 != FxStubDriverUnload)) {
    (*(code *)PTR__guard_dispatch_icall_140016240)();
  }
  FxStubDriverUnloadCommon();
  return;
}



// =============================================================================
// Function: FUN_1400114e0 @ 1400114e0
// =============================================================================

/* WARNING: Removing unreachable block (ram,0x0001400114fd) */

undefined8 FUN_1400114e0(void)

{
  uint *puVar1;
  undefined8 uVar2;
  uint *puVar3;
  
  puVar1 = (uint *)&DAT_140019270;
LAB_140011543:
  puVar3 = puVar1;
  if (puVar3 + 2 < (uint *)((longlong)&DAT_140019270 + 1)) goto LAB_140011536;
  goto LAB_140011548;
LAB_140011536:
  puVar1 = puVar3 + 2;
  if (*(longlong *)puVar3 != 0) {
LAB_140011548:
    if ((uint *)0x14001926f < puVar3) {
      return 0;
    }
    if (((&DAT_140019270 < puVar3 + 10) || (*puVar3 != 0x28)) || (puVar3 == (uint *)0x0)) {
      DbgPrintEx(0x4d,0,"FxGetNextObjectContextTypeInfo failed\n");
      return 0xc000007b;
    }
    if (*(longlong *)(puVar3 + 8) != 0) {
      uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)();
      *(undefined8 *)(puVar3 + 6) = uVar2;
    }
    puVar1 = (uint *)((ulonglong)*puVar3 + (longlong)puVar3);
  }
  goto LAB_140011543;
}



// =============================================================================
// Function: FUN_1400115a8 @ 1400115a8
// =============================================================================

/* WARNING: Removing unreachable block (ram,0x0001400115d4) */

int FUN_1400115a8(undefined8 param_1)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  
  iVar2 = 0;
  puVar1 = (uint *)&DAT_140019250;
LAB_14001161b:
  puVar3 = puVar1;
  if (puVar3 + 2 < (uint *)((longlong)&DAT_140019250 + 1)) goto LAB_14001160e;
  goto LAB_140011620;
LAB_14001160e:
  puVar1 = puVar3 + 2;
  if (*(longlong *)puVar3 != 0) {
LAB_140011620:
    if ((uint *)0x14001924f < puVar3) {
      return iVar2;
    }
    if (((&DAT_140019250 < puVar3 + 0x14) || (*puVar3 != 0x50)) || (puVar3 == (uint *)0x0)) {
      DbgPrintEx(0x4d,0,"FxGetNextClassBindInfo failed\n");
      return -0x3fffff85;
    }
    PTR_DAT_140019258 = (undefined *)puVar3;
    if (*(longlong *)(puVar3 + 0xe) == 0) {
      iVar2 = WdfVersionBindClass(param_1,DAT_14001a9e0,puVar3);
      if (iVar2 < 0) {
        DbgPrintEx(0x4d,0,
                   "FxStubBindClasses: VersionBindClass WDF_CLASS_BIND_INFO 0x%p, class %S, returned status 0x%x\n"
                   ,puVar3,*(undefined8 *)(puVar3 + 2),iVar2);
        return iVar2;
      }
    }
    else {
      iVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (WdfVersionBindClass,param_1,DAT_14001a9e0,puVar3);
      if (iVar2 < 0) {
        DbgPrintEx(0x4d,0,
                   "FxStubBindClasses: ClientBindClass %p, WDF_CLASS_BIND_INFO 0x%p, class %S, returned status 0x%x\n"
                   ,*(undefined8 *)(puVar3 + 0xe),puVar3,*(undefined8 *)(puVar3 + 2),iVar2);
        return iVar2;
      }
    }
    puVar1 = (uint *)((ulonglong)*puVar3 + (longlong)puVar3);
  }
  goto LAB_14001161b;
}



// =============================================================================
// Function: FUN_14001172c @ 14001172c
// =============================================================================

void FUN_14001172c(undefined8 param_1)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  
  if (PTR_DAT_140019258 == &DAT_140019240) {
    return;
  }
  puVar3 = (uint *)(PTR_DAT_140019258 + 0x50);
  puVar2 = (uint *)&DAT_140019250;
LAB_140011773:
  puVar1 = puVar2;
  if (puVar1 + 2 <= puVar3) goto LAB_140011766;
  goto LAB_140011778;
LAB_140011766:
  puVar2 = puVar1 + 2;
  if (*(longlong *)puVar1 != 0) {
LAB_140011778:
    puVar2 = puVar3;
    if (((puVar1 < puVar3) && ((puVar3 < puVar1 + 0x14 || (puVar2 = puVar1, *puVar1 != 0x50)))) ||
       (puVar2 == (uint *)0x0)) {
      DbgPrintEx(0x4d,0,"FxGetNextClassBindInfo failed\n");
      return;
    }
    if (puVar3 <= puVar2) {
      return;
    }
    if (*(longlong *)(puVar2 + 0x10) == 0) {
      WdfVersionUnbindClass(param_1,DAT_14001a9e0,puVar2);
    }
    else {
      (*(code *)PTR__guard_dispatch_icall_140016240)
                (WdfVersionUnbindClass,param_1,DAT_14001a9e0,puVar2);
    }
    puVar2 = (uint *)((longlong)puVar2 + (ulonglong)*puVar2);
  }
  goto LAB_140011773;
}



// =============================================================================
// Function: WppAutoLogStart @ 140011801
// =============================================================================

void WppAutoLogStart(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011801. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  WppAutoLogStart();
  return;
}



// =============================================================================
// Function: WppAutoLogStop @ 140011807
// =============================================================================

void WppAutoLogStop(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011807. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  WppAutoLogStop();
  return;
}



// =============================================================================
// Function: imp_WppRecorderReplay @ 14001180d
// =============================================================================

void imp_WppRecorderReplay(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014001180d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  imp_WppRecorderReplay();
  return;
}



// =============================================================================
// Function: WdfVersionBind @ 140011813
// =============================================================================

void WdfVersionBind(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011813. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  WdfVersionBind();
  return;
}



// =============================================================================
// Function: WdfVersionUnbind @ 140011819
// =============================================================================

void WdfVersionUnbind(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011819. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  WdfVersionUnbind();
  return;
}



// =============================================================================
// Function: WdfVersionBindClass @ 140011820
// =============================================================================

void WdfVersionBindClass(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011820. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  WdfVersionBindClass();
  return;
}



// =============================================================================
// Function: WdfVersionUnbindClass @ 140011830
// =============================================================================

void WdfVersionUnbindClass(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140011830. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  WdfVersionUnbindClass();
  return;
}



// =============================================================================
// Function: _guard_dispatch_icall @ 140011850
// =============================================================================

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140011850. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}



// =============================================================================
// Function: _guard_dispatch_icall @ 140011870
// =============================================================================

/* WARNING: This is an inlined function */
/* WARNING: Switch with 1 destination removed at 0x000140011870 */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140011850. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}



// =============================================================================
// Function: FUN_140011880 @ 140011880
// =============================================================================

longlong * FUN_140011880(longlong *param_1,byte param_2,undefined1 *param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  undefined4 uVar3;
  longlong lVar4;
  undefined1 *puVar5;
  ulonglong uVar6;
  longlong lVar7;
  longlong *plVar8;
  longlong extraout_XMM0_Qa;
  longlong extraout_XMM0_Qb;
  
  plVar1 = param_1;
  lVar4 = (ulonglong)param_2 * 0x101010101010101;
  if (param_3 < (undefined1 *)0x40) {
    if (param_3 < (undefined1 *)0x10) {
      if ((undefined1 *)0x3 < param_3) {
        uVar3 = (undefined4)lVar4;
        *(undefined4 *)param_1 = uVar3;
        uVar6 = ((ulonglong)param_3 & 8) >> 1;
        *(undefined4 *)(param_3 + -4 + (longlong)param_1) = uVar3;
        *(undefined4 *)((longlong)param_1 + uVar6) = uVar3;
        *(undefined4 *)((longlong)(param_3 + -4 + (longlong)param_1) - uVar6) = uVar3;
        return plVar1;
      }
      if (param_3 != (undefined1 *)0x0) {
        *(char *)param_1 = (char)lVar4;
        if (param_3 != (undefined1 *)0x1) {
          *(short *)(param_3 + (longlong)param_1 + -2) = (short)lVar4;
        }
      }
      return plVar1;
    }
  }
  else {
    if (((DAT_140019200 & 2) != 0) && ((undefined1 *)0x31f < param_3)) {
      lVar7 = lVar4;
      if ((DAT_140019200 & 1) == 0) {
        param_1 = (longlong *)FUN_140011a40();
        lVar4 = extraout_XMM0_Qa;
        lVar7 = extraout_XMM0_Qb;
      }
      *plVar1 = lVar4;
      plVar1[1] = lVar7;
      plVar1[2] = lVar4;
      plVar1[3] = lVar7;
      plVar1[4] = lVar4;
      plVar1[5] = lVar7;
      plVar1[6] = lVar4;
      plVar1[7] = lVar7;
      puVar5 = (undefined1 *)((ulonglong)(plVar1 + 8) & 0xffffffffffffffc0);
      for (lVar7 = (longlong)(param_3 + (longlong)plVar1) -
                   (longlong)((ulonglong)(plVar1 + 8) & 0xffffffffffffffc0); lVar7 != 0;
          lVar7 = lVar7 + -1) {
        *puVar5 = (char)lVar4;
        puVar5 = puVar5 + 1;
      }
      return param_1;
    }
    *param_1 = lVar4;
    param_1[1] = lVar4;
    puVar5 = param_3 + (longlong)param_1;
    param_1 = (longlong *)((ulonglong)(param_1 + 2) & 0xfffffffffffffff0);
    param_3 = puVar5 + -(longlong)param_1;
    if ((undefined1 *)0x3f < param_3) {
      plVar8 = (longlong *)
               ((ulonglong)((longlong)(param_1 + -6) + (longlong)param_3) & 0xfffffffffffffff0);
      uVar6 = (ulonglong)param_3 >> 6;
      plVar2 = param_1;
      do {
        *plVar2 = lVar4;
        plVar2[1] = lVar4;
        plVar2[2] = lVar4;
        plVar2[3] = lVar4;
        uVar6 = uVar6 - 1;
        plVar2[4] = lVar4;
        plVar2[5] = lVar4;
        plVar2[6] = lVar4;
        plVar2[7] = lVar4;
        plVar2 = plVar2 + 8;
      } while (uVar6 != 0);
      *plVar8 = lVar4;
      plVar8[1] = lVar4;
      plVar8[2] = lVar4;
      plVar8[3] = lVar4;
      plVar8[4] = lVar4;
      plVar8[5] = lVar4;
      *(longlong *)((longlong)(param_1 + -2) + (longlong)param_3) = lVar4;
      ((longlong *)((longlong)(param_1 + -2) + (longlong)param_3))[1] = lVar4;
      return plVar1;
    }
  }
  plVar8 = (longlong *)(param_3 + -0x10 + (longlong)param_1);
  *param_1 = lVar4;
  param_1[1] = lVar4;
  uVar6 = ((ulonglong)param_3 & 0x20) >> 1;
  *plVar8 = lVar4;
  plVar8[1] = lVar4;
  plVar2 = (longlong *)((longlong)param_1 + uVar6);
  *plVar2 = lVar4;
  plVar2[1] = lVar4;
  plVar8 = (longlong *)((longlong)plVar8 - uVar6);
  *plVar8 = lVar4;
  plVar8[1] = lVar4;
  return plVar1;
}



// =============================================================================
// Function: FUN_1400119c0 @ 1400119c0
// =============================================================================

undefined8 FUN_1400119c0(undefined1 *param_1,undefined8 param_2,longlong param_3)

{
  undefined8 in_RAX;
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 in_XMM0_Ba;
  undefined1 extraout_XMM0_Ba;
  undefined1 in_XMM0_Bb;
  undefined1 extraout_XMM0_Bb;
  undefined1 in_XMM0_Bc;
  undefined1 extraout_XMM0_Bc;
  undefined1 in_XMM0_Bd;
  undefined1 extraout_XMM0_Bd;
  undefined1 in_XMM0_Be;
  undefined1 extraout_XMM0_Be;
  undefined1 in_XMM0_Bf;
  undefined1 extraout_XMM0_Bf;
  undefined1 in_XMM0_Bg;
  undefined1 extraout_XMM0_Bg;
  undefined1 in_XMM0_Bh;
  undefined1 extraout_XMM0_Bh;
  undefined1 in_XMM0_Bi;
  undefined1 extraout_XMM0_Bi;
  undefined1 in_XMM0_Bj;
  undefined1 extraout_XMM0_Bj;
  undefined1 in_XMM0_Bk;
  undefined1 extraout_XMM0_Bk;
  undefined1 in_XMM0_Bl;
  undefined1 extraout_XMM0_Bl;
  undefined1 in_XMM0_Bm;
  undefined1 extraout_XMM0_Bm;
  undefined1 in_XMM0_Bn;
  undefined1 extraout_XMM0_Bn;
  undefined1 in_XMM0_Bo;
  undefined1 extraout_XMM0_Bo;
  undefined1 in_XMM0_Bp;
  undefined1 extraout_XMM0_Bp;
  
  if ((DAT_140019200 & 1) == 0) {
    in_RAX = FUN_140011a40();
    in_XMM0_Ba = extraout_XMM0_Ba;
    in_XMM0_Bb = extraout_XMM0_Bb;
    in_XMM0_Bc = extraout_XMM0_Bc;
    in_XMM0_Bd = extraout_XMM0_Bd;
    in_XMM0_Be = extraout_XMM0_Be;
    in_XMM0_Bf = extraout_XMM0_Bf;
    in_XMM0_Bg = extraout_XMM0_Bg;
    in_XMM0_Bh = extraout_XMM0_Bh;
    in_XMM0_Bi = extraout_XMM0_Bi;
    in_XMM0_Bj = extraout_XMM0_Bj;
    in_XMM0_Bk = extraout_XMM0_Bk;
    in_XMM0_Bl = extraout_XMM0_Bl;
    in_XMM0_Bm = extraout_XMM0_Bm;
    in_XMM0_Bn = extraout_XMM0_Bn;
    in_XMM0_Bo = extraout_XMM0_Bo;
    in_XMM0_Bp = extraout_XMM0_Bp;
  }
  *param_1 = in_XMM0_Ba;
  param_1[1] = in_XMM0_Bb;
  param_1[2] = in_XMM0_Bc;
  param_1[3] = in_XMM0_Bd;
  param_1[4] = in_XMM0_Be;
  param_1[5] = in_XMM0_Bf;
  param_1[6] = in_XMM0_Bg;
  param_1[7] = in_XMM0_Bh;
  param_1[8] = in_XMM0_Bi;
  param_1[9] = in_XMM0_Bj;
  param_1[10] = in_XMM0_Bk;
  param_1[0xb] = in_XMM0_Bl;
  param_1[0xc] = in_XMM0_Bm;
  param_1[0xd] = in_XMM0_Bn;
  param_1[0xe] = in_XMM0_Bo;
  param_1[0xf] = in_XMM0_Bp;
  param_1[0x10] = in_XMM0_Ba;
  param_1[0x11] = in_XMM0_Bb;
  param_1[0x12] = in_XMM0_Bc;
  param_1[0x13] = in_XMM0_Bd;
  param_1[0x14] = in_XMM0_Be;
  param_1[0x15] = in_XMM0_Bf;
  param_1[0x16] = in_XMM0_Bg;
  param_1[0x17] = in_XMM0_Bh;
  param_1[0x18] = in_XMM0_Bi;
  param_1[0x19] = in_XMM0_Bj;
  param_1[0x1a] = in_XMM0_Bk;
  param_1[0x1b] = in_XMM0_Bl;
  param_1[0x1c] = in_XMM0_Bm;
  param_1[0x1d] = in_XMM0_Bn;
  param_1[0x1e] = in_XMM0_Bo;
  param_1[0x1f] = in_XMM0_Bp;
  param_1[0x20] = in_XMM0_Ba;
  param_1[0x21] = in_XMM0_Bb;
  param_1[0x22] = in_XMM0_Bc;
  param_1[0x23] = in_XMM0_Bd;
  param_1[0x24] = in_XMM0_Be;
  param_1[0x25] = in_XMM0_Bf;
  param_1[0x26] = in_XMM0_Bg;
  param_1[0x27] = in_XMM0_Bh;
  param_1[0x28] = in_XMM0_Bi;
  param_1[0x29] = in_XMM0_Bj;
  param_1[0x2a] = in_XMM0_Bk;
  param_1[0x2b] = in_XMM0_Bl;
  param_1[0x2c] = in_XMM0_Bm;
  param_1[0x2d] = in_XMM0_Bn;
  param_1[0x2e] = in_XMM0_Bo;
  param_1[0x2f] = in_XMM0_Bp;
  param_1[0x30] = in_XMM0_Ba;
  param_1[0x31] = in_XMM0_Bb;
  param_1[0x32] = in_XMM0_Bc;
  param_1[0x33] = in_XMM0_Bd;
  param_1[0x34] = in_XMM0_Be;
  param_1[0x35] = in_XMM0_Bf;
  param_1[0x36] = in_XMM0_Bg;
  param_1[0x37] = in_XMM0_Bh;
  param_1[0x38] = in_XMM0_Bi;
  param_1[0x39] = in_XMM0_Bj;
  param_1[0x3a] = in_XMM0_Bk;
  param_1[0x3b] = in_XMM0_Bl;
  param_1[0x3c] = in_XMM0_Bm;
  param_1[0x3d] = in_XMM0_Bn;
  param_1[0x3e] = in_XMM0_Bo;
  param_1[0x3f] = in_XMM0_Bp;
  puVar1 = (undefined1 *)((ulonglong)(param_1 + 0x40) & 0xffffffffffffffc0);
  for (puVar2 = param_1 + (param_3 - (longlong)((ulonglong)(param_1 + 0x40) & 0xffffffffffffffc0));
      puVar2 != (undefined1 *)0x0; puVar2 = puVar2 + -1) {
    *puVar1 = in_XMM0_Ba;
    puVar1 = puVar1 + 1;
  }
  return in_RAX;
}



// =============================================================================
// Function: FUN_140011a40 @ 140011a40
// =============================================================================

undefined8 FUN_140011a40(void)

{
  undefined8 in_RAX;
  
  FUN_140011250();
  return in_RAX;
}



// =============================================================================
// Function: FUN_140011a80 @ 140011a80
// =============================================================================

void FUN_140011a80(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined1 *puVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  longlong lVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  
  if (param_3 < 8) {
    if (param_3 != 0) {
      puVar10 = param_1;
      if (param_2 < param_1) {
        puVar9 = (undefined1 *)((longlong)param_1 + param_3);
        do {
          puVar2 = puVar9 + ((longlong)param_2 - (longlong)param_1) + -1;
          puVar9 = puVar9 + -1;
          param_3 = param_3 - 1;
          *puVar9 = *puVar2;
        } while (param_3 != 0);
        return;
      }
      do {
        param_3 = param_3 - 1;
        *(undefined1 *)puVar10 =
             *(undefined1 *)((longlong)puVar10 + ((longlong)param_2 - (longlong)param_1));
        puVar10 = (undefined8 *)((longlong)puVar10 + 1);
      } while (param_3 != 0);
    }
    return;
  }
  if (param_3 < 0x11) {
    uVar3 = *(undefined8 *)((longlong)param_2 + (param_3 - 8));
    *param_1 = *param_2;
    *(undefined8 *)((longlong)param_1 + (param_3 - 8)) = uVar3;
    return;
  }
  if (param_3 < 0x21) {
    uVar3 = param_2[1];
    puVar10 = (undefined8 *)((longlong)param_2 + (param_3 - 0x10));
    uVar4 = *puVar10;
    uVar5 = puVar10[1];
    *param_1 = *param_2;
    param_1[1] = uVar3;
    puVar10 = (undefined8 *)((longlong)param_1 + (param_3 - 0x10));
    *puVar10 = uVar4;
    puVar10[1] = uVar5;
    return;
  }
  lVar15 = (longlong)param_2 - (longlong)param_1;
  if ((param_2 < param_1) && (param_1 < (undefined8 *)((longlong)param_2 + param_3))) {
    puVar14 = (undefined4 *)((longlong)param_1 + lVar15 + (param_3 - 0x10));
    uVar18 = puVar14[1];
    uVar20 = puVar14[2];
    uVar22 = puVar14[3];
    puVar12 = (undefined4 *)((longlong)param_1 + (param_3 - 0x10));
    uVar16 = param_3 - 0x10;
    puVar13 = puVar12;
    uVar19 = *puVar14;
    uVar21 = uVar18;
    uVar23 = uVar20;
    uVar25 = uVar22;
    if (((ulonglong)puVar12 & 0xf) != 0) {
      puVar13 = (undefined4 *)((ulonglong)puVar12 & 0xfffffffffffffff0);
      puVar1 = (undefined4 *)((longlong)puVar13 + lVar15);
      uVar19 = *puVar1;
      uVar21 = puVar1[1];
      uVar23 = puVar1[2];
      uVar25 = puVar1[3];
      *puVar12 = *puVar14;
      *(undefined4 *)((longlong)param_1 + (param_3 - 0xc)) = uVar18;
      *(undefined4 *)((longlong)param_1 + (param_3 - 8)) = uVar20;
      *(undefined4 *)((longlong)param_1 + (param_3 - 4)) = uVar22;
      uVar16 = (longlong)puVar13 - (longlong)param_1;
    }
    uVar17 = uVar16 >> 6;
    if (uVar17 != 0) {
      uVar16 = uVar16 & 0x3f;
      puVar14 = puVar13;
      uVar18 = uVar19;
      uVar20 = uVar21;
      uVar22 = uVar23;
      uVar24 = uVar25;
      do {
        puVar10 = (undefined8 *)((longlong)puVar14 + lVar15 + -0x10);
        uVar3 = *puVar10;
        uVar4 = puVar10[1];
        puVar10 = (undefined8 *)((longlong)puVar14 + lVar15 + -0x20);
        uVar5 = *puVar10;
        uVar6 = puVar10[1];
        puVar10 = (undefined8 *)((longlong)puVar14 + lVar15 + -0x30);
        uVar7 = *puVar10;
        uVar8 = puVar10[1];
        puVar13 = (undefined4 *)((longlong)puVar14 + lVar15 + -0x40);
        uVar19 = *puVar13;
        uVar21 = puVar13[1];
        uVar23 = puVar13[2];
        uVar25 = puVar13[3];
        *puVar14 = uVar18;
        puVar14[1] = uVar20;
        puVar14[2] = uVar22;
        puVar14[3] = uVar24;
        puVar13 = puVar14 + -0x10;
        uVar17 = uVar17 - 1;
        *(undefined8 *)(puVar14 + -4) = uVar3;
        *(undefined8 *)(puVar14 + -2) = uVar4;
        *(undefined8 *)(puVar14 + -8) = uVar5;
        *(undefined8 *)(puVar14 + -6) = uVar6;
        *(undefined8 *)(puVar14 + -0xc) = uVar7;
        *(undefined8 *)(puVar14 + -10) = uVar8;
        puVar14 = puVar13;
        uVar18 = uVar19;
        uVar20 = uVar21;
        uVar22 = uVar23;
        uVar24 = uVar25;
      } while (uVar17 != 0);
    }
    for (uVar17 = uVar16 >> 4; uVar17 != 0; uVar17 = uVar17 - 1) {
      *puVar13 = uVar19;
      puVar13[1] = uVar21;
      puVar13[2] = uVar23;
      puVar13[3] = uVar25;
      puVar14 = (undefined4 *)((longlong)puVar13 + lVar15 + -0x10);
      uVar19 = *puVar14;
      uVar21 = puVar14[1];
      uVar23 = puVar14[2];
      uVar25 = puVar14[3];
      puVar13 = puVar13 + -4;
    }
    if ((uVar16 & 0xf) != 0) {
      puVar10 = (undefined8 *)((longlong)puVar13 - (uVar16 & 0xf));
      uVar3 = ((undefined8 *)((longlong)puVar10 + lVar15))[1];
      *puVar10 = *(undefined8 *)((longlong)puVar10 + lVar15);
      puVar10[1] = uVar3;
    }
    *puVar13 = uVar19;
    puVar13[1] = uVar21;
    puVar13[2] = uVar23;
    puVar13[3] = uVar25;
    return;
  }
  puVar14 = (undefined4 *)((longlong)param_1 + lVar15);
  uVar18 = puVar14[1];
  uVar20 = puVar14[2];
  uVar22 = puVar14[3];
  puVar10 = param_1 + 2;
  uVar19 = *puVar14;
  uVar21 = uVar18;
  uVar23 = uVar20;
  uVar25 = uVar22;
  if (((ulonglong)puVar10 & 0xf) != 0) {
    puVar13 = (undefined4 *)(((ulonglong)puVar10 & 0xfffffffffffffff0) + lVar15);
    uVar19 = *puVar13;
    uVar21 = puVar13[1];
    uVar23 = puVar13[2];
    uVar25 = puVar13[3];
    *(undefined4 *)param_1 = *puVar14;
    *(undefined4 *)((longlong)param_1 + 4) = uVar18;
    *(undefined4 *)(param_1 + 1) = uVar20;
    *(undefined4 *)((longlong)param_1 + 0xc) = uVar22;
    puVar10 = (undefined8 *)(((ulonglong)puVar10 & 0xfffffffffffffff0) + 0x10);
  }
  uVar16 = (longlong)param_1 + (param_3 - (longlong)puVar10);
  uVar17 = uVar16 >> 6;
  if (uVar17 != 0) {
    if (uVar17 < 0x1001) {
      uVar16 = uVar16 & 0x3f;
      puVar11 = puVar10;
      uVar18 = uVar19;
      uVar20 = uVar21;
      uVar22 = uVar23;
      uVar24 = uVar25;
      do {
        uVar3 = *(undefined8 *)((longlong)puVar11 + lVar15);
        uVar4 = ((undefined8 *)((longlong)puVar11 + lVar15))[1];
        puVar10 = (undefined8 *)((longlong)puVar11 + lVar15 + 0x10);
        uVar5 = *puVar10;
        uVar6 = puVar10[1];
        puVar10 = (undefined8 *)((longlong)puVar11 + lVar15 + 0x20);
        uVar7 = *puVar10;
        uVar8 = puVar10[1];
        puVar14 = (undefined4 *)((longlong)puVar11 + lVar15 + 0x30);
        uVar19 = *puVar14;
        uVar21 = puVar14[1];
        uVar23 = puVar14[2];
        uVar25 = puVar14[3];
        *(undefined4 *)(puVar11 + -2) = uVar18;
        *(undefined4 *)((longlong)puVar11 + -0xc) = uVar20;
        *(undefined4 *)(puVar11 + -1) = uVar22;
        *(undefined4 *)((longlong)puVar11 + -4) = uVar24;
        puVar10 = puVar11 + 8;
        uVar17 = uVar17 - 1;
        *puVar11 = uVar3;
        puVar11[1] = uVar4;
        puVar11[2] = uVar5;
        puVar11[3] = uVar6;
        puVar11[4] = uVar7;
        puVar11[5] = uVar8;
        puVar11 = puVar10;
        uVar18 = uVar19;
        uVar20 = uVar21;
        uVar22 = uVar23;
        uVar24 = uVar25;
      } while (uVar17 != 0);
    }
    else {
      uVar17 = uVar16 >> 6;
      uVar16 = uVar16 & 0x3f;
      puVar11 = puVar10;
      uVar18 = uVar19;
      uVar20 = uVar21;
      uVar22 = uVar23;
      uVar24 = uVar25;
      do {
        uVar3 = *(undefined8 *)((longlong)puVar11 + lVar15);
        uVar4 = ((undefined8 *)((longlong)puVar11 + lVar15))[1];
        puVar10 = (undefined8 *)((longlong)puVar11 + lVar15 + 0x10);
        uVar5 = *puVar10;
        uVar6 = puVar10[1];
        puVar10 = (undefined8 *)((longlong)puVar11 + lVar15 + 0x20);
        uVar7 = *puVar10;
        uVar8 = puVar10[1];
        puVar14 = (undefined4 *)((longlong)puVar11 + lVar15 + 0x30);
        uVar19 = *puVar14;
        uVar21 = puVar14[1];
        uVar23 = puVar14[2];
        uVar25 = puVar14[3];
        *(undefined4 *)(puVar11 + -2) = uVar18;
        *(undefined4 *)((longlong)puVar11 + -0xc) = uVar20;
        *(undefined4 *)(puVar11 + -1) = uVar22;
        *(undefined4 *)((longlong)puVar11 + -4) = uVar24;
        puVar10 = puVar11 + 8;
        uVar17 = uVar17 - 1;
        *puVar11 = uVar3;
        puVar11[1] = uVar4;
        puVar11[2] = uVar5;
        puVar11[3] = uVar6;
        puVar11[4] = uVar7;
        puVar11[5] = uVar8;
        puVar11 = puVar10;
        uVar18 = uVar19;
        uVar20 = uVar21;
        uVar22 = uVar23;
        uVar24 = uVar25;
      } while (uVar17 != 0);
    }
  }
  for (uVar17 = uVar16 >> 4; uVar17 != 0; uVar17 = uVar17 - 1) {
    *(undefined4 *)(puVar10 + -2) = uVar19;
    *(undefined4 *)((longlong)puVar10 + -0xc) = uVar21;
    *(undefined4 *)(puVar10 + -1) = uVar23;
    *(undefined4 *)((longlong)puVar10 + -4) = uVar25;
    puVar14 = (undefined4 *)((longlong)puVar10 + lVar15);
    uVar19 = *puVar14;
    uVar21 = puVar14[1];
    uVar23 = puVar14[2];
    uVar25 = puVar14[3];
    puVar10 = puVar10 + 2;
  }
  if ((uVar16 & 0xf) != 0) {
    puVar11 = (undefined8 *)((longlong)puVar10 + ((uVar16 & 0xf) - 0x10));
    uVar3 = ((undefined8 *)((longlong)puVar11 + lVar15))[1];
    *puVar11 = *(undefined8 *)((longlong)puVar11 + lVar15);
    puVar11[1] = uVar3;
  }
  *(undefined4 *)(puVar10 + -2) = uVar19;
  *(undefined4 *)((longlong)puVar10 + -0xc) = uVar21;
  *(undefined4 *)(puVar10 + -1) = uVar23;
  *(undefined4 *)((longlong)puVar10 + -4) = uVar25;
  return;
}



// =============================================================================
// Function: FUN_14001c000 @ 14001c000
// =============================================================================

ulonglong FUN_14001c000(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  int iVar2;
  ulong uVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  int iVar11;
  int _Ch;
  undefined8 local_res10;
  int local_res18 [2];
  undefined8 local_res20;
  undefined4 *puVar12;
  uint local_1e8;
  uint uStack_1e0;
  uint local_1d8;
  uint uStack_1d0;
  uint local_1c8;
  uint uStack_1c0;
  uint local_1b8;
  uint uStack_1b0;
  uint local_1a8;
  uint uStack_1a0;
  uint local_198;
  uint uStack_190;
  uint local_188;
  uint uStack_180;
  uint local_178;
  uint uStack_170;
  uint local_168;
  uint local_160;
  uint local_158;
  uint local_150;
  undefined8 local_148;
  code *local_140;
  undefined8 local_138;
  undefined4 local_130;
  undefined4 local_12c;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined *local_118;
  undefined8 local_108;
  code *local_100;
  code *local_f8;
  code *local_f0;
  code *local_e8;
  code *local_e0;
  code *local_d8;
  undefined8 local_d0;
  longlong local_c8;
  code *local_c0;
  code *local_b8;
  code *local_b0;
  code *local_a8;
  code *local_a0;
  code *local_98;
  code *local_90;
  code *local_80;
  code *local_78;
  code *local_70;
  
  local_res18[0] = 0;
  local_res10 = param_2;
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,3);
  FUN_140011880(&local_c8,0,(undefined1 *)0x90);
  local_a0 = FUN_14001cd00;
  local_98 = FUN_14001ce10;
  local_c0 = FUN_14001c8c0;
  local_b0 = FUN_14001cad0;
  local_b8 = FUN_14001c9b0;
  local_a8 = FUN_14001cc30;
  local_80 = FUN_14001cf40;
  local_90 = FUN_14001cec0;
  local_78 = FUN_14001d040;
  local_70 = FUN_14001cfc0;
  local_c8._0_4_ = 0x90;
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,local_res10,&local_c8);
  local_100 = FUN_14001d0c0;
  local_f8 = FUN_14001d1c0;
  local_f0 = FUN_14001d2c0;
  local_e8 = FUN_14001d140;
  local_e0 = FUN_14001d240;
  local_d8 = FUN_14001d340;
  local_108 = 0x40;
  local_d0 = 0;
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,local_res10,&local_108);
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,local_res10,1);
  local_118 = PTR_DAT_140019018;
  local_148 = 0x38;
  local_140 = FUN_14001c790;
  local_138 = 0;
  local_128 = 0;
  uStack_120 = 0;
  local_130 = 1;
  local_12c = 4;
  uVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,&local_res10,&local_148,&local_res20);
  uVar10 = (ulonglong)uVar1;
  if ((int)uVar1 < 0) {
    iVar2 = 0x5c;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_14001c75c;
      iVar2 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
            ,iVar2);
  }
  else {
    puVar4 = (undefined4 *)
             (*(code *)PTR__guard_dispatch_icall_140016240)
                       (DAT_14001a9e0,local_res20,PTR_DAT_140019018);
    _Ch = 0x5c;
    *(undefined8 *)(puVar4 + 4) = local_res20;
    *(undefined8 *)(puVar4 + 2) = param_1;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x5c);
    iVar11 = 0x2f;
    iVar2 = _Ch;
    if ((pcVar5 != (char *)0x0) ||
       (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                         ,0x2f), iVar2 = iVar11, pcVar5 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
              ,iVar2);
    }
    uVar6 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,local_res20);
    uVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,local_res20);
    uVar8 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,local_res20);
    pcVar5 = " PDO(0x%p) FDO(0x%p), Lower(0x%p) DevExt (0x%p)\n";
    puVar12 = puVar4;
    FUN_140001d50(5);
    *(undefined1 *)(puVar4 + 0x435) = 0;
    FUN_140011880((longlong *)(puVar4 + 0x424),0,(undefined1 *)0x44);
    *puVar4 = 0;
    puVar4[0x3d6] = 0;
    *(undefined8 *)(puVar4 + 0x3f8) = 0x10002900380004;
    *(undefined1 *)(puVar4 + 0x3d7) = 1;
    *(undefined2 *)(puVar4 + 0x3da) = 0;
    *(undefined8 *)(puVar4 + 0x3dc) = 0;
    puVar4[0x3de] = 0xfffffffc;
    iVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                      (DAT_14001a9e0,local_res20,&DAT_140016390,0,pcVar5,uVar8,uVar7,uVar6,puVar12);
    if (-1 < iVar2) {
      FUN_14001ee3c(local_res20);
    }
    uVar9 = FUN_140022328((longlong)puVar4);
    uVar10 = uVar9 & 0xffffffff;
    if ((int)uVar9 < 0) {
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                       ,0x5c);
      if ((pcVar5 != (char *)0x0) ||
         (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                           ,0x2f), _Ch = iVar11, pcVar5 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                ,_Ch);
      }
    }
    else {
      uVar1 = FUN_140002d70(local_res20);
      uVar10 = (ulonglong)uVar1;
      if ((int)uVar1 < 0) {
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                         ,0x5c);
        if ((pcVar5 != (char *)0x0) ||
           (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                             ,0x2f), _Ch = iVar11, pcVar5 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                  ,_Ch);
        }
      }
      else {
        FUN_14000593c((longlong)puVar4,'\0',4,0x2c,local_res18);
        uVar3 = FUN_14000280c(local_res20);
        puVar4[0x3d8] = uVar3;
        FUN_14000216c((longlong)puVar4);
        if ((puVar4[0x3d9] & 0x10) != 0) {
          puVar4[0x3d8] = local_res18[0];
          *(bool *)(puVar4 + 0x3da) = local_res18[0] == 0x380117aa;
        }
        if (((byte)puVar4[0x3d9] & 0xf) < 2) {
          *(byte *)(puVar4 + 0x3da) = *(byte *)(puVar4 + 0x3d9) & 0xf;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                           ,0x5c);
          iVar2 = _Ch;
          if ((pcVar5 != (char *)0x0) ||
             (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                               ,0x2f), iVar2 = iVar11, pcVar5 != (char *)0x0)) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                    ,iVar2);
          }
          FUN_140001d50(3);
        }
        uVar1 = FUN_140002fbc(local_res20);
        uVar10 = (ulonglong)uVar1;
        if (-1 < (int)uVar1) {
          local_1e8 = CONCAT31(local_1e8._1_3_,0x10);
          uStack_1e0 = CONCAT31(uStack_1e0._1_3_,0x14);
          uStack_190 = CONCAT31(uStack_190._1_3_,0x80);
          local_150 = CONCAT31(local_150._1_3_,0x80);
          local_1d8 = CONCAT31(local_1d8._1_3_,0x18);
          uStack_1d0 = CONCAT31(uStack_1d0._1_3_,0x1c);
          local_1c8 = CONCAT31(local_1c8._1_3_,0x20);
          uStack_1c0 = CONCAT31(uStack_1c0._1_3_,0x24);
          local_1b8 = CONCAT31(local_1b8._1_3_,0x30);
          uStack_1b0 = CONCAT31(uStack_1b0._1_3_,0x3c);
          local_1a8 = CONCAT31(local_1a8._1_3_,0xc);
          uStack_1a0 = CONCAT31(uStack_1a0._1_3_,4);
          local_198 = CONCAT31(local_198._1_3_,0x78);
          local_188 = CONCAT31(local_188._1_3_,0xa0);
          uStack_180 = CONCAT31(uStack_180._1_3_,0x98);
          local_178 = CONCAT31(local_178._1_3_,0x50);
          uStack_170 = CONCAT31(uStack_170._1_3_,0x54);
          local_168 = CONCAT31(local_168._1_3_,0x58);
          local_160 = CONCAT31(local_160._1_3_,0x5c);
          local_158 = CONCAT31(local_158._1_3_,0x60);
          *(ulonglong *)(puVar4 + 0x3fa) = (ulonglong)local_1e8;
          *(ulonglong *)(puVar4 + 0x3fc) = (ulonglong)uStack_1e0;
          *(ulonglong *)(puVar4 + 0x3fe) = (ulonglong)local_1d8;
          *(ulonglong *)(puVar4 + 0x400) = (ulonglong)uStack_1d0;
          *(ulonglong *)(puVar4 + 0x402) = (ulonglong)local_1c8;
          *(ulonglong *)(puVar4 + 0x404) = (ulonglong)uStack_1c0;
          *(ulonglong *)(puVar4 + 0x406) = (ulonglong)local_1b8;
          *(ulonglong *)(puVar4 + 0x408) = (ulonglong)uStack_1b0;
          *(ulonglong *)(puVar4 + 0x40a) = (ulonglong)local_1a8;
          *(ulonglong *)(puVar4 + 0x40c) = (ulonglong)uStack_1a0;
          *(ulonglong *)(puVar4 + 0x40e) = (ulonglong)local_198;
          *(ulonglong *)(puVar4 + 0x410) = (ulonglong)uStack_190;
          *(ulonglong *)(puVar4 + 0x412) = (ulonglong)local_188;
          *(ulonglong *)(puVar4 + 0x414) = (ulonglong)uStack_180;
          *(ulonglong *)(puVar4 + 0x416) = (ulonglong)local_178;
          *(ulonglong *)(puVar4 + 0x418) = (ulonglong)uStack_170;
          *(ulonglong *)(puVar4 + 0x41a) = (ulonglong)local_168;
          *(ulonglong *)(puVar4 + 0x41c) = (ulonglong)local_160;
          *(ulonglong *)(puVar4 + 0x41e) = (ulonglong)local_158;
          *(ulonglong *)(puVar4 + 0x420) = (ulonglong)local_150;
          (&DAT_14001aa90)[DAT_14001aa88] = puVar4;
          DAT_14001aa88 = DAT_14001aa88 + 1;
          return uVar10;
        }
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                         ,0x5c);
        if ((pcVar5 != (char *)0x0) ||
           (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                             ,0x2f), _Ch = iVar11, pcVar5 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                  ,_Ch);
        }
      }
    }
  }
LAB_14001c75c:
  FUN_140001d50(1);
  return uVar10;
}



// =============================================================================
// Function: FUN_14001c790 @ 14001c790
// =============================================================================

void FUN_14001c790(longlong param_1)

{
  longlong lVar1;
  char *pcVar2;
  int _Ch;
  ulonglong uVar3;
  ulonglong uVar4;
  byte bVar5;
  ulonglong uVar6;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
  uVar3 = 0;
  uVar4 = 0;
  if (DAT_14001aa88 != 0) {
    do {
      if (*(longlong *)((&DAT_14001aa90)[uVar4] + 0x10) == param_1) {
        (&DAT_14001aa90)[uVar4] = 0;
      }
      bVar5 = (char)uVar4 + 1;
      uVar4 = (ulonglong)bVar5;
    } while (bVar5 < DAT_14001aa88);
  }
  uVar6 = 0;
  uVar4 = uVar3;
  if (DAT_14001aa88 != 0) {
    do {
      uVar3 = uVar4;
      if ((&DAT_14001aa90)[uVar6] != 0) {
        uVar3 = (ulonglong)(byte)((char)uVar4 + 1);
        (&DAT_14001aa90)[uVar4] = (&DAT_14001aa90)[uVar6];
      }
      bVar5 = (char)uVar6 + 1;
      uVar6 = (ulonglong)bVar5;
      uVar4 = uVar3;
    } while (bVar5 < DAT_14001aa88);
  }
  for (; (byte)uVar3 < DAT_14001aa88; uVar3 = (ulonglong)(byte)((byte)uVar3 + 1)) {
    (&DAT_14001aa90)[uVar3] = 0;
  }
  DAT_14001aa88 = DAT_14001aa88 - 1;
  FUN_140004834(lVar1);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001c892;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001c892:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14001c8c0 @ 14001c8c0
// =============================================================================

undefined8 FUN_14001c8c0(undefined8 param_1,int param_2)

{
  byte bVar1;
  undefined1 uVar2;
  longlong lVar3;
  char *pcVar4;
  undefined7 uVar5;
  int _Ch;
  
  lVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  FUN_14000499c(lVar3);
  bVar1 = KeGetCurrentIrql();
  uVar5 = (undefined7)((ulonglong)lVar3 >> 8);
  if (bVar1 < 3) {
    uVar2 = KfRaiseIrql();
    KeLowerIrql(CONCAT71(uVar5,uVar2));
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar4 == (char *)0x0) goto LAB_14001c95e;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001c95e:
  FUN_140001000(param_2);
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001c9b0 @ 14001c9b0
// =============================================================================

undefined8 FUN_14001c9b0(undefined8 param_1)

{
  longlong lVar1;
  char *pcVar2;
  int iVar3;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  FUN_1400050d8(lVar1);
  *(longlong *)(lVar1 + 0xf70) = *(longlong *)(lVar1 + 0xf70) + 1;
  *(undefined1 *)(lVar1 + 0xf69) = 1;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar3 = 0x2f;
      goto LAB_14001ca2e;
    }
  }
  else {
    iVar3 = 0x5c;
LAB_14001ca2e:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
            ,iVar3);
  }
  FUN_140001d50(3);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001ca9d;
    iVar3 = 0x2f;
  }
  else {
    iVar3 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          iVar3);
LAB_14001ca9d:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001cad0 @ 14001cad0
// =============================================================================

undefined8 FUN_14001cad0(undefined8 param_1,int param_2)

{
  longlong lVar1;
  char *pcVar2;
  int iVar3;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  if ((((param_2 == 2) || (param_2 == 3)) || (param_2 == 4)) || ((param_2 == 5 || (param_2 == 6))))
  {
    *(undefined1 *)(lVar1 + 0xf69) = 0;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                       ,0x2f);
      if (pcVar2 != (char *)0x0) {
        iVar3 = 0x2f;
        goto LAB_14001cb6b;
      }
    }
    else {
      iVar3 = 0x5c;
LAB_14001cb6b:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
              ,iVar3);
    }
    FUN_140001d50(3);
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001cbda;
    iVar3 = 0x2f;
  }
  else {
    iVar3 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          iVar3);
LAB_14001cbda:
  FUN_140001000(param_2);
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001cc30 @ 14001cc30
// =============================================================================

undefined8 FUN_14001cc30(undefined8 param_1)

{
  longlong lVar1;
  char *pcVar2;
  int _Ch;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  if (*(char *)(lVar1 + 0xf68) != '\0') {
    FUN_140010d58(lVar1,'\x01');
    if (*(uint *)(lVar1 + 0xd8) < 0x20250223) {
      FUN_14000bde8(lVar1,1);
    }
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001ccca;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001ccca:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001cd00 @ 14001cd00
// =============================================================================

int FUN_14001cd00(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  char *pcVar3;
  uint uVar4;
  int _Ch;
  
  lVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  iVar1 = FUN_140022d60(lVar2,param_2,param_3);
  _Ch = 0x5c;
  if (-1 < iVar1) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      _Ch = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) goto LAB_14001cdbf;
    }
    else {
LAB_14001cdbf:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
              ,_Ch);
    }
    uVar4 = 5;
    goto LAB_14001cddc;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    _Ch = 0x2f;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar3 != (char *)0x0) goto LAB_14001cd81;
  }
  else {
LAB_14001cd81:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
            ,_Ch);
  }
  uVar4 = 1;
LAB_14001cddc:
  FUN_140001d50(uVar4);
  return iVar1;
}



// =============================================================================
// Function: FUN_14001ce10 @ 14001ce10
// =============================================================================

undefined8 FUN_14001ce10(undefined8 param_1)

{
  longlong lVar1;
  char *pcVar2;
  int _Ch;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  FUN_140023934(lVar1);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001ce86;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001ce86:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001cec0 @ 14001cec0
// =============================================================================

void FUN_14001cec0(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001cf09;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001cf09:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14001cf40 @ 14001cf40
// =============================================================================

undefined8 FUN_14001cf40(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001cf89;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001cf89:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001cfc0 @ 14001cfc0
// =============================================================================

undefined8 FUN_14001cfc0(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d009;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d009:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001d040 @ 14001d040
// =============================================================================

undefined8 FUN_14001d040(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d089;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d089:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001d0c0 @ 14001d0c0
// =============================================================================

undefined8 FUN_14001d0c0(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d109;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d109:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001d140 @ 14001d140
// =============================================================================

undefined8 FUN_14001d140(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d189;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d189:
  FUN_140001d50(5);
  return 0;
}



// =============================================================================
// Function: FUN_14001d1c0 @ 14001d1c0
// =============================================================================

void FUN_14001d1c0(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d209;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d209:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14001d240 @ 14001d240
// =============================================================================

void FUN_14001d240(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d289;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d289:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14001d2c0 @ 14001d2c0
// =============================================================================

void FUN_14001d2c0(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d309;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d309:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14001d340 @ 14001d340
// =============================================================================

void FUN_14001d340(void)

{
  char *pcVar1;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d389;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Device.c",
          _Ch);
LAB_14001d389:
  FUN_140001d50(5);
  return;
}



// =============================================================================
// Function: FUN_14001d3c0 @ 14001d3c0
// =============================================================================

ulonglong FUN_14001d3c0(undefined8 param_1,undefined8 param_2)

{
  char *pcVar1;
  ulonglong uVar2;
  int iVar3;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x2f);
    if (pcVar1 != (char *)0x0) {
      iVar3 = 0x2f;
      goto LAB_14001d40f;
    }
  }
  else {
    iVar3 = 0x5c;
LAB_14001d40f:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
            ,iVar3);
  }
  FUN_140001d50(5);
  uVar2 = FUN_14001c000(param_1,param_2);
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d490;
    iVar3 = 0x2f;
  }
  else {
    iVar3 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c",
          iVar3);
LAB_14001d490:
  FUN_140001d50(5);
  return uVar2 & 0xffffffff;
}



// =============================================================================
// Function: FUN_14001d4d0 @ 14001d4d0
// =============================================================================

void FUN_14001d4d0(undefined8 param_1)

{
  char *pcVar1;
  longlong *plVar2;
  undefined8 uVar3;
  int _Ch;
  
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x2f);
    if (pcVar1 == (char *)0x0) goto LAB_14001d520;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c",
          _Ch);
LAB_14001d520:
  FUN_140001d50(5);
  FUN_140001ac4(1);
  plVar2 = (longlong *)
           (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019068);
  if (*plVar2 != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
  }
  FUN_140001d00();
  uVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  FUN_14001d5cc(uVar3);
  return;
}



// =============================================================================
// Function: FUN_14001d5cc @ 14001d5cc
// =============================================================================

void FUN_14001d5cc(undefined8 param_1)

{
  undefined *puVar1;
  
  if ((undefined **)PTR_LOOP_140019078 != &PTR_LOOP_140019078) {
    puVar1 = PTR_LOOP_140019078;
    if (DAT_1400192a8 == 4) {
      for (; puVar1 != (undefined *)0x0; puVar1 = *(undefined **)(puVar1 + 0x10)) {
        if (*(longlong *)(puVar1 + 0x38) != 0) {
          (*(code *)PTR__guard_dispatch_icall_140016240)();
          *(undefined8 *)(puVar1 + 0x38) = 0;
        }
      }
    }
    else if (DAT_1400192a8 == 2) {
      IoWMIRegistrationControl(PTR_LOOP_140019078,0x80000002);
    }
    WppAutoLogStop(PTR_LOOP_140019078,param_1);
    PTR_LOOP_140019078 = (undefined *)&PTR_LOOP_140019078;
    PTR_LOOP_140019080 = (undefined *)&PTR_LOOP_140019080;
  }
  return;
}



// =============================================================================
// Function: FUN_14001d66c @ 14001d66c
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14001d66c(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  
  if (PTR_LOOP_140019078 != &DAT_14001aa20) {
    PTR_LOOP_140019078 = &DAT_14001aa20;
    if (DAT_1400192a8 == 4) {
      puVar1 = &DAT_14001aa20;
      do {
        *(undefined8 *)(puVar1 + 0x38) = 0;
        (*(code *)PTR__guard_dispatch_icall_140016240)
                  (*(undefined8 *)(puVar1 + 8),0,FUN_140001a80,puVar1,puVar1 + 0x38);
        puVar1 = *(undefined **)(puVar1 + 0x10);
      } while (puVar1 != (undefined *)0x0);
    }
    else if (DAT_1400192a8 == 2) {
      _DAT_14001aa20 = FUN_14001d830;
      IoWMIRegistrationControl(&DAT_14001aa20,0x80010001);
    }
    WppAutoLogStart(PTR_LOOP_140019078,param_1,param_2);
    PTR_LOOP_140019080 = &DAT_14001aa20;
  }
  return;
}



// =============================================================================
// Function: FUN_14001d734 @ 14001d734
// =============================================================================

void FUN_14001d734(void)

{
  uint local_res8 [8];
  undefined1 local_18 [16];
  
  local_res8[0] = 0;
  RtlInitUnicodeString(local_18,L"PsGetVersion");
  DAT_1400192a0 = MmGetSystemRoutineAddress(local_18);
  RtlInitUnicodeString(local_18,L"WmiTraceMessage");
  DAT_140019288 = MmGetSystemRoutineAddress(local_18);
  RtlInitUnicodeString(local_18,L"WmiQueryTraceInformation");
  DAT_140019280 = MmGetSystemRoutineAddress(local_18);
  DAT_1400192a8 = 2;
  if (DAT_1400192a0 != 0) {
    (*(code *)PTR__guard_dispatch_icall_140016240)(local_res8,0,0,0);
  }
  if (5 < local_res8[0]) {
    RtlInitUnicodeString(local_18,L"EtwRegisterClassicProvider");
    DAT_140019298 = MmGetSystemRoutineAddress(local_18);
    if (DAT_140019298 != 0) {
      RtlInitUnicodeString(local_18,L"EtwUnregister");
      DAT_140019290 = MmGetSystemRoutineAddress(local_18);
      DAT_1400192a8 = 4;
    }
  }
  return;
}



// =============================================================================
// Function: FUN_14001d830 @ 14001d830
// =============================================================================

undefined4
FUN_14001d830(byte param_1,undefined8 param_2,uint param_3,uint *param_4,longlong param_5,
             uint *param_6)

{
  uint *puVar1;
  undefined8 uVar2;
  ushort *puVar3;
  undefined8 uVar4;
  int iVar5;
  undefined4 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  uint uVar9;
  uint *puVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  undefined1 local_res8 [8];
  undefined1 uStack_36;
  undefined4 uStack_34;
  
  puVar1 = param_6;
  uVar11 = 0;
  uVar9 = 0;
  *param_6 = 0;
  if (param_1 < 6) {
    if ((param_1 == 5) ||
       ((((param_1 != 0 && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 == 4))))
       )) {
      if (param_5 != 0) {
        if (param_3 < 0x30) {
          return 0xc000000d;
        }
        do {
          puVar1 = *(uint **)(param_5 + 8);
          if (((*puVar1 == param_4[6]) && (puVar1[1] == param_4[7])) &&
             ((puVar1[2] == param_4[8] && (puVar1[3] == param_4[9])))) break;
          param_5 = *(longlong *)(param_5 + 0x10);
        } while (param_5 != 0);
        if (param_5 != 0) {
          if (param_1 == 5) {
            *(undefined4 *)(param_5 + 0x2c) = 0;
            *(undefined8 *)(param_5 + 0x18) = 0;
            *(undefined1 *)(param_5 + 0x29) = 0;
            return 0;
          }
          uVar2 = *(undefined8 *)(param_4 + 2);
          *(undefined8 *)(param_5 + 0x18) = uVar2;
          if (DAT_1400192a8 != 2) {
            uStack_34 = (undefined4)((ulonglong)uVar2 >> 0x20);
            *(undefined4 *)(param_5 + 0x2c) = uStack_34;
            uStack_36 = (undefined1)((ulonglong)uVar2 >> 0x10);
            *(undefined1 *)(param_5 + 0x29) = uStack_36;
            return 0;
          }
          iVar5 = (*(code *)PTR__guard_dispatch_icall_140016240)(3,local_res8,4,&param_6,param_4);
          if (iVar5 == 0) {
            *(undefined1 *)(param_5 + 0x29) = local_res8[0];
          }
          uVar6 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (2,param_5 + 0x2c,4,&param_6,param_4);
          return uVar6;
        }
      }
      return 0xc0000295;
    }
  }
  else {
    if (param_1 == 6) {
      return 0;
    }
    if (param_1 == 7) {
      return 0;
    }
    if (param_1 == 8) {
      puVar3 = *(ushort **)(param_5 + 0x20);
      lVar7 = param_5;
      do {
        lVar7 = *(longlong *)(lVar7 + 0x10);
        uVar11 = uVar11 + 1;
      } while (lVar7 != 0);
      if (0x3f < uVar11) {
        return 0xc000000d;
      }
      uVar12 = uVar11 * 0x20 + 0x18;
      uVar13 = uVar12;
      if (puVar3 != (ushort *)0x0) {
        uVar13 = *puVar3 + 2 + uVar12;
        uVar9 = uVar12;
      }
      if (param_3 < uVar13) {
        if (3 < param_3) {
          *param_4 = uVar13;
          *param_6 = 4;
          return 0xc0000023;
        }
        return 0xc0000023;
      }
      FUN_140011880((longlong *)param_4,0,(undefined1 *)(ulonglong)param_3);
      *param_4 = uVar13;
      param_4[2] = uVar9;
      param_4[4] = uVar11;
      if (puVar3 != (ushort *)0x0) {
        *(ushort *)((ulonglong)uVar9 + (longlong)param_4) = *puVar3;
        FUN_140011a80((undefined8 *)((ushort *)((ulonglong)uVar9 + (longlong)param_4) + 1),
                      *(undefined8 **)(puVar3 + 4),(ulonglong)*puVar3);
      }
      if (uVar11 != 0) {
        uVar8 = (ulonglong)uVar11;
        puVar10 = param_4 + 10;
        do {
          uVar2 = **(undefined8 **)(param_5 + 8);
          uVar4 = (*(undefined8 **)(param_5 + 8))[1];
          *puVar10 = 0x81000;
          *(undefined8 *)(puVar10 + -4) = uVar2;
          *(undefined8 *)(puVar10 + -2) = uVar4;
          *(undefined1 *)(param_5 + 0x29) = 0;
          *(undefined4 *)(param_5 + 0x2c) = 0;
          param_5 = *(longlong *)(param_5 + 0x10);
          uVar8 = uVar8 - 1;
          puVar10 = puVar10 + 8;
        } while (uVar8 != 0);
      }
      *puVar1 = uVar13;
      return 0;
    }
  }
  return 0xc0000010;
}



// =============================================================================
// Function: FUN_14001dab0 @ 14001dab0
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_14001dab0(ulonglong param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4,
                  uint param_5)

{
  byte bVar1;
  uint uVar2;
  undefined8 uVar3;
  longlong lVar4;
  char *pcVar5;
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
  uVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1);
  lVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar3,PTR_DAT_140019018);
  iVar7 = 0x5c;
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if ((pcVar5 != (char *)0x0) ||
     (pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                       ,0x2f), iVar7 = 0x2f, pcVar5 != (char *)0x0)) {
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
  uVar2 = FUN_1400013f8(lVar4,0,param_2,cVar6);
  if ((int)uVar2 < 0) {
    iVar7 = 0x5c;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      iVar7 = 0x2f;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                       ,0x2f);
      if (pcVar5 != (char *)0x0) goto LAB_14001dc45;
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
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 == (char *)0x0) goto LAB_14001ea8c;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
          goto LAB_14001ea8c;
        }
        local_218 = (char *)0x0;
        iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                          (DAT_14001a9e0,param_2,param_4,&local_1d8);
        if (-1 < iVar7) {
          uVar2 = FUN_140021938(lVar4,param_2,0,(longlong)local_1d8);
          param_3 = param_4;
          goto LAB_14001eb97;
        }
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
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
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar5 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar5 == (char *)0x0) goto LAB_14001e130;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001e130;
            }
            local_218 = (char *)0x0;
            iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                              (DAT_14001a9e0,param_2,param_4,&local_1d8);
            if (iVar7 < 0) {
              iVar7 = 0x5c;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar5 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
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
            iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                              (DAT_14001a9e0,param_2,param_3,&local_1d0);
            if (-1 < iVar7) {
              uVar3 = FUN_14001f440(lVar4,param_2,local_1d0,(byte *)&local_1c0);
              uVar2 = (uint)uVar3;
              goto LAB_14001e46d;
            }
            iVar7 = 0x5c;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar5 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar5 != (char *)0x0) goto LAB_14001e0ac;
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
                iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                                  (DAT_14001a9e0,param_2,param_4,&local_1d8);
                if (-1 < iVar7) {
                  uVar3 = FUN_1400043ac(lVar4,param_2,0,(int *)local_1d8);
                  uVar2 = (uint)uVar3;
                  param_3 = param_4;
                  goto LAB_14001eb97;
                }
                iVar7 = 0x5c;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x5c);
                if (pcVar5 == (char *)0x0) {
                  iVar7 = 0x2f;
                  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                   ,0x2f);
                  if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                        ,iVar7);
                goto LAB_14001eb39;
              }
              iVar7 = 0x5c;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar5 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar5 != (char *)0x0) goto LAB_14001dd0e;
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
              iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                                (DAT_14001a9e0,param_2,param_4,&local_1d8);
              if (-1 < iVar7) {
                uVar2 = FUN_140004018(lVar4,param_2,0,(int *)local_1d8);
                param_3 = param_4;
                goto LAB_14001eb97;
              }
              iVar7 = 0x5c;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar5 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001eb39;
            }
            iVar7 = 0x5c;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar5 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar5 != (char *)0x0) goto LAB_14001ddf5;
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
            iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                              (DAT_14001a9e0,param_2,param_3,&local_1d0);
            if (-1 < iVar7) {
              uVar3 = FUN_14001fbe0(lVar4,param_2,local_1d0);
              uVar2 = (uint)uVar3;
              goto LAB_14001eb97;
            }
            iVar7 = 0x5c;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar5 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar5 != (char *)0x0) goto LAB_14001df67;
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
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 != (char *)0x0) goto LAB_14001dedc;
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
          iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (DAT_14001a9e0,param_2,param_4,&local_1d8);
          if (iVar7 < 0) {
            iVar7 = 0x5c;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar5 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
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
          iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (DAT_14001a9e0,param_2,param_3,&local_1d0);
          if (-1 < iVar7) {
            uVar3 = FUN_14001f058(lVar4,param_2,local_1d0,(byte *)&local_198);
            uVar2 = (uint)uVar3;
            goto LAB_14001e46d;
          }
          iVar7 = 0x5c;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 != (char *)0x0) goto LAB_14001e270;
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
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_14001e130;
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
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) goto LAB_14001e4b5;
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
      iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (DAT_14001a9e0,param_2,param_4,&local_1d8);
      if (iVar7 < 0) {
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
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
      iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (DAT_14001a9e0,param_2,param_3,&local_1d0);
      if (iVar7 < 0) {
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) goto LAB_14001e438;
        }
        else {
LAB_14001e438:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
        }
        local_218 = " error WdfRequestRetrieveOutputBuffer\n";
        goto LAB_14001eb40;
      }
      uVar3 = FUN_14001f914(lVar4,param_2,local_1d0,&local_e8);
      uVar2 = (uint)uVar3;
LAB_14001e46d:
      if (param_4 < param_3) {
        param_4 = param_3;
      }
    }
    else {
      if (param_5 == 0x22e440) {
        if (param_4 < 0x40) {
          iVar7 = 0x5c;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 == (char *)0x0) goto LAB_14001ea8c;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
          goto LAB_14001ea8c;
        }
        local_218 = (char *)0x0;
        iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                          (DAT_14001a9e0,param_2,param_4,&local_1d8);
        if (-1 < iVar7) {
          uVar2 = FUN_140021188(lVar4,param_2,0,(longlong)local_1d8);
          param_3 = param_4;
          goto LAB_14001eb97;
        }
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                ,iVar7);
        goto LAB_14001eb39;
      }
      if (param_5 == 0x22e450) {
        if (0x87 < param_4) {
          local_218 = (char *)0x0;
          iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (DAT_14001a9e0,param_2,param_4,&local_1d8);
          if (-1 < iVar7) {
            uVar2 = FUN_14001fd1c(lVar4,param_2,0,local_1d8);
            param_3 = param_4;
            goto LAB_14001eb97;
          }
          iVar7 = 0x5c;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                  ,iVar7);
          goto LAB_14001eb39;
        }
        iVar7 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) goto LAB_14001e998;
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
          FUN_14001f59c(lVar4);
          goto LAB_14001eb59;
        }
        if (param_5 == 0x22e458) {
          FUN_14001f778(lVar4);
          goto LAB_14001eb59;
        }
        if (param_5 != 0x22e45e) {
          if (param_5 == 0x22e462) {
            if (param_4 < 0x40) {
              iVar7 = 0x5c;
              if (param_4 < param_3) {
                uVar8 = param_3;
              }
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar5 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar5 == (char *)0x0) goto LAB_14001ea8c;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                      ,iVar7);
              goto LAB_14001ea8c;
            }
            local_218 = (char *)0x0;
            iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                              (DAT_14001a9e0,param_2,param_4,&local_1d8);
            if (iVar7 < 0) {
              iVar7 = 0x5c;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x5c);
              if (pcVar5 == (char *)0x0) {
                iVar7 = 0x2f;
                pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                                 ,0x2f);
                if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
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
            iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2);
            if (-1 < iVar7) {
              uVar2 = FUN_140020898(lVar4,param_2,0,(longlong)&local_168);
              goto LAB_14001e46d;
            }
            iVar7 = 0x5c;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar5 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar5 != (char *)0x0) goto LAB_14001e785;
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
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 != (char *)0x0) goto LAB_14001e60f;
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
          iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (DAT_14001a9e0,param_2,param_4,&local_1d8);
          if (iVar7 < 0) {
            iVar7 = 0x5c;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x5c);
            if (pcVar5 == (char *)0x0) {
              iVar7 = 0x2f;
              pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                               ,0x2f);
              if (pcVar5 == (char *)0x0) goto LAB_14001eb39;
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
          iVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2);
          if (-1 < iVar7) {
            uVar2 = FUN_14001ffac(lVar4,param_2,0,(longlong)&local_128);
            goto LAB_14001e46d;
          }
          iVar7 = 0x5c;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar7 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                             ,0x2f);
            if (pcVar5 != (char *)0x0) goto LAB_14001e8f7;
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
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar7 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_14001ea8c;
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
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,uVar2,param_3);
    return;
  }
LAB_14001eb59:
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,0);
  return;
}



// =============================================================================
// Function: FUN_14001ebe0 @ 14001ebe0
// =============================================================================

/* WARNING: Switch with 1 destination removed at 0x00014001ed02 */

void FUN_14001ebe0(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  char *pcVar2;
  int _Ch;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019040);
  (*(code *)PTR__guard_dispatch_icall_140016240)
            (DAT_14001a9e0,*(undefined8 *)(lVar1 + 8),PTR_DAT_140019018);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001ec93;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c",
          _Ch);
LAB_14001ec93:
  FUN_140001d50(5);
                    /* WARNING: Could not recover jumptable at 0x000140011850. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(DAT_14001a9d8 + 0x838))(DAT_14001a9e0,param_2,0);
  return;
}



// =============================================================================
// Function: FUN_14001ed10 @ 14001ed10
// =============================================================================

/* WARNING: Switch with 1 destination removed at 0x00014001ee32 */

void FUN_14001ed10(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  char *pcVar2;
  int _Ch;
  
  lVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019040);
  (*(code *)PTR__guard_dispatch_icall_140016240)
            (DAT_14001a9e0,*(undefined8 *)(lVar1 + 8),PTR_DAT_140019018);
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001edc3;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c",
          _Ch);
LAB_14001edc3:
  FUN_140001d50(5);
                    /* WARNING: Could not recover jumptable at 0x000140011850. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(DAT_14001a9d8 + 0x838))(DAT_14001a9e0,param_2,0);
  return;
}



// =============================================================================
// Function: FUN_14001ee3c @ 14001ee3c
// =============================================================================

int FUN_14001ee3c(undefined8 param_1)

{
  int iVar1;
  char *pcVar2;
  longlong lVar3;
  int _Ch;
  undefined8 uVar4;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined *local_78;
  undefined8 local_68;
  undefined4 local_60;
  undefined1 local_5b;
  code *local_50;
  code *local_48;
  code *local_40;
  code *local_30;
  undefined4 local_18;
  
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar1 = 0x2f;
      goto LAB_14001ee94;
    }
  }
  else {
    iVar1 = 0x5c;
LAB_14001ee94:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
            ,iVar1);
  }
  uVar4 = param_1;
  FUN_140001d50(5);
  lVar3 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,PTR_DAT_140019018);
  FUN_140011880(&local_68,0,(undefined1 *)0x60);
  local_18 = 0xffffffff;
  local_60 = 2;
  local_68._4_4_ = 2;
  local_98 = 0;
  local_68._0_4_ = 0x60;
  local_50 = FUN_14001ebe0;
  uStack_a0 = 0;
  local_5b = 1;
  local_48 = FUN_14001ed10;
  local_40 = FUN_14001dab0;
  local_30 = FUN_140003170;
  local_78 = PTR_DAT_140019040;
  local_88 = 0;
  uStack_80 = 0;
  local_a8 = 0x38;
  uStack_90 = 0x400000001;
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,*(undefined8 *)(lVar3 + 0x10),&local_68,&local_a8,
                     (undefined8 *)(lVar3 + 0x18),uVar4);
  if (-1 < iVar1) {
    (*(code *)PTR__guard_dispatch_icall_140016240)
              (DAT_14001a9e0,*(undefined8 *)(lVar3 + 0x18),PTR_DAT_140019040);
    return iVar1;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001efeb;
    _Ch = 0x2f;
  }
  else {
    _Ch = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Queue.c",
          _Ch);
LAB_14001efeb:
  FUN_140001d50(1);
  return iVar1;
}



// =============================================================================
// Function: FUN_14001f058 @ 14001f058
// =============================================================================

undefined8 FUN_14001f058(longlong param_1,undefined8 param_2,undefined8 *param_3,byte *param_4)

{
  undefined4 uVar1;
  undefined8 uVar2;
  uint uVar3;
  char *pcVar4;
  longlong lVar5;
  int iVar6;
  ulonglong uVar7;
  
  if (2 < param_4[1]) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_14001f0de;
      iVar6 = 0x2f;
    }
    else {
      iVar6 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar6);
LAB_14001f0de:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  if ((*(uint *)(param_1 + 0xf78) & 1) == 0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_14001f0de;
      iVar6 = 0x2f;
    }
    else {
      iVar6 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar6);
    goto LAB_14001f0de;
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,0x2f);
    }
  }
  else {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,0x5c);
  }
  uVar3 = (uint)param_4[1];
  FUN_140001d50(5);
  uVar7 = (ulonglong)param_4[1];
  uVar1 = *(undefined4 *)(param_1 + 0x80 + uVar7 * 4);
  *(undefined4 *)(param_4 + 4) = uVar1;
  *(undefined8 *)(param_4 + 8) = *(undefined8 *)(param_1 + 0x50 + uVar7 * 8);
  uVar2 = *(undefined8 *)(param_1 + 0x20 + uVar7 * 8);
  *(undefined8 *)(param_4 + 0x10) = uVar2;
  uVar7 = 0;
  lVar5 = IoAllocateMdl(uVar2,uVar1,0,0,0,uVar3);
  *(longlong *)(param_4 + 0x20) = lVar5;
  if (lVar5 != 0) {
    MmBuildMdlForNonPagedPool(lVar5);
    lVar5 = MmMapLockedPagesSpecifyCache
                      (*(undefined8 *)(param_4 + 0x20),1,0,0,uVar7 & 0xffffffff00000000,
                       DAT_1400192b0 | 0x10);
    *(longlong *)(param_4 + 0x18) = lVar5;
    if (lVar5 != 0) {
      *param_4 = *param_4 | 1;
      uVar2 = *(undefined8 *)(param_4 + 8);
      *param_3 = *(undefined8 *)param_4;
      param_3[1] = uVar2;
      uVar2 = *(undefined8 *)(param_4 + 0x18);
      param_3[2] = *(undefined8 *)(param_4 + 0x10);
      param_3[3] = uVar2;
      param_3[4] = *(undefined8 *)(param_4 + 0x20);
      return 0;
    }
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_14001f2c2;
      iVar6 = 0x2f;
    }
    else {
      iVar6 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar6);
LAB_14001f2c2:
    FUN_140001d50(1);
    IoFreeMdl(*(undefined8 *)(param_4 + 0x20));
    return 0xc0000001;
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar4 == (char *)0x0) goto LAB_14001f22f;
    iVar6 = 0x2f;
  }
  else {
    iVar6 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
          ,iVar6);
LAB_14001f22f:
  FUN_140001d50(1);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_14001f440 @ 14001f440
// =============================================================================

undefined8 FUN_14001f440(undefined8 param_1,undefined8 param_2,undefined8 *param_3,byte *param_4)

{
  undefined8 uVar1;
  char *pcVar2;
  int iVar3;
  
  if ((*(longlong *)(param_4 + 0x18) == 0) || (*(longlong *)(param_4 + 0x20) == 0)) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14001f560;
      iVar3 = 0x2f;
    }
    else {
      iVar3 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar3);
LAB_14001f560:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14001f4ae;
    iVar3 = 0x2f;
  }
  else {
    iVar3 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
          ,iVar3);
LAB_14001f4ae:
  FUN_140001d50(5);
  MmUnmapLockedPages(*(undefined8 *)(param_4 + 0x18),*(undefined8 *)(param_4 + 0x20));
  IoFreeMdl(*(undefined8 *)(param_4 + 0x20));
  param_4[0x18] = 0;
  param_4[0x19] = 0;
  param_4[0x1a] = 0;
  param_4[0x1b] = 0;
  param_4[0x1c] = 0;
  param_4[0x1d] = 0;
  param_4[0x1e] = 0;
  param_4[0x1f] = 0;
  param_4[0x20] = 0;
  param_4[0x21] = 0;
  param_4[0x22] = 0;
  param_4[0x23] = 0;
  param_4[0x24] = 0;
  param_4[0x25] = 0;
  param_4[0x26] = 0;
  param_4[0x27] = 0;
  *param_4 = *param_4 & 0xfe;
  uVar1 = *(undefined8 *)(param_4 + 8);
  *param_3 = *(undefined8 *)param_4;
  param_3[1] = uVar1;
  uVar1 = *(undefined8 *)(param_4 + 0x18);
  param_3[2] = *(undefined8 *)(param_4 + 0x10);
  param_3[3] = uVar1;
  param_3[4] = *(undefined8 *)(param_4 + 0x20);
  return 0;
}



// =============================================================================
// Function: FUN_14001f59c @ 14001f59c
// =============================================================================

int FUN_14001f59c(longlong param_1)

{
  int iVar1;
  char *pcVar2;
  undefined8 uVar3;
  uint uVar4;
  int iVar5;
  
  iVar1 = 0;
  if (*(int *)(param_1 + 0xf58) != 0) goto LAB_14001f6ff;
  iVar1 = 0;
  if (*(char *)(param_1 + 0xf68) == '\0') {
    uVar3 = FUN_14000fb18(param_1,*(int *)(param_1 + 0xfd8));
    if ((int)uVar3 == 0) goto LAB_14001f6ff;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar2 != (char *)0x0) {
        iVar1 = 0x2f;
        goto LAB_14001f6be;
      }
    }
    else {
      iVar1 = 0x5c;
LAB_14001f6be:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar1);
    }
    FUN_140001d50(1);
    iVar1 = -0x3fffffff;
  }
  else if (*(char *)(param_1 + 0xf5c) == '\x01') {
    iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                      (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),1,0,0x7fb,
                       "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                      );
    if (iVar1 < 0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar2 == (char *)0x0) {
        pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar2 != (char *)0x0) {
          iVar5 = 0x2f;
          goto LAB_14001f650;
        }
      }
      else {
        iVar5 = 0x5c;
LAB_14001f650:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar5);
      }
      uVar4 = 1;
      goto LAB_14001f74d;
    }
    *(undefined1 *)(param_1 + 0xf5c) = 0;
  }
LAB_14001f6ff:
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar5 = 0x2f;
      goto LAB_14001f732;
    }
  }
  else {
    iVar5 = 0x5c;
LAB_14001f732:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar5);
  }
  uVar4 = 5;
LAB_14001f74d:
  FUN_140001d50(uVar4);
  return iVar1;
}



// =============================================================================
// Function: FUN_14001f778 @ 14001f778
// =============================================================================

undefined4 FUN_14001f778(longlong param_1)

{
  undefined4 uVar1;
  undefined8 uVar2;
  char *pcVar3;
  int iVar4;
  
  if (*(char *)(param_1 + 0xf68) == '\0') {
    if (*(int *)(param_1 + 0xf58) == 0) {
      *(undefined1 *)(param_1 + 0x10d4) = 0;
      FUN_140011880((longlong *)(param_1 + 0x1090),0,(undefined1 *)0x44);
      if (((*(int *)(param_1 + 0xf58) == 0) && (*(int *)(param_1 + 0xfc8) == 0)) &&
         (uVar2 = FUN_14000fb18(param_1,1), (int)uVar2 != 0)) {
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f);
          if (pcVar3 != (char *)0x0) {
            iVar4 = 0x2f;
            goto LAB_14001f860;
          }
        }
        else {
          iVar4 = 0x5c;
LAB_14001f860:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar4);
        }
        FUN_140001d50(1);
      }
    }
  }
  else if ((*(int *)(param_1 + 0xf58) == 0) && (*(char *)(param_1 + 0xf5c) == '\0')) {
    (*(code *)PTR__guard_dispatch_icall_140016240)
              (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),0,0x823,
               "C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              );
    *(undefined1 *)(param_1 + 0xf5c) = 1;
  }
  uVar1 = FUN_140002210();
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_14001f8de;
    iVar4 = 0x2f;
  }
  else {
    iVar4 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
          ,iVar4);
LAB_14001f8de:
  FUN_140001d50(5);
  return uVar1;
}



// =============================================================================
// Function: FUN_14001f914 @ 14001f914
// =============================================================================

undefined8 FUN_14001f914(longlong param_1,undefined8 param_2,longlong *param_3,longlong *param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  longlong lVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined8 in_stack_ffffffffffffffb8;
  
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  lVar6 = 0;
  lVar1 = *param_4;
  if (lVar1 != 1) {
    if (lVar1 == 2) {
      *(bool *)(param_4 + 1) = *(char *)(param_1 + 0x98) != '\0';
    }
    else {
      if (lVar1 == 3) goto LAB_14001fb67;
      if (lVar1 == 4) {
        puVar7 = (undefined4 *)(param_1 + 0x80);
        do {
          uVar2 = *puVar7;
          puVar7 = puVar7 + 1;
          *(undefined4 *)(param_4 + lVar6 + 1) = uVar2;
          lVar6 = lVar6 + 1;
        } while (lVar6 < 6);
        goto LAB_14001fb67;
      }
      if (lVar1 == 5) {
        lVar1 = *(longlong *)(param_1 + 0xf0);
        param_4[1] = *(longlong *)(param_1 + 0xe8);
        param_4[2] = lVar1;
        lVar1 = *(longlong *)(param_1 + 0x100);
        param_4[3] = *(longlong *)(param_1 + 0xf8);
        param_4[4] = lVar1;
        lVar1 = *(longlong *)(param_1 + 0x110);
        param_4[5] = *(longlong *)(param_1 + 0x108);
        param_4[6] = lVar1;
        lVar1 = *(longlong *)(param_1 + 0x120);
        param_4[7] = *(longlong *)(param_1 + 0x118);
        param_4[8] = lVar1;
        goto LAB_14001fb67;
      }
      if (lVar1 == 6) {
        uVar2 = *(undefined4 *)(param_1 + 0xfc8);
      }
      else {
        if (lVar1 != 7) {
          if (lVar1 == 8) {
            uVar3 = *(uint *)(param_1 + 0xf78);
            lVar1 = *(longlong *)(param_1 + 0xfe0);
            param_4[1] = (ulonglong)
                         CONCAT14(*(undefined1 *)(param_1 + 0xf68),(uint)*(byte *)(param_1 + 0xf5c))
            ;
            param_4[2] = (ulonglong)uVar3;
            param_4[3] = lVar1;
            goto LAB_14001fb67;
          }
          iVar8 = 0x5c;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x5c);
          if (pcVar5 == (char *)0x0) {
            iVar8 = 0x2f;
            pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                             ,0x2f);
            if (pcVar5 == (char *)0x0) goto LAB_14001f9ca;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar8);
LAB_14001f9ca:
          FUN_140001d50(2);
          return 0xc0000001;
        }
        uVar2 = *(undefined4 *)(param_1 + 0xfd0);
      }
      *(undefined4 *)(param_4 + 1) = uVar2;
    }
    goto LAB_14001fb67;
  }
  uVar3 = FUN_140002c20(*(undefined8 *)(param_1 + 0x10));
  uVar4 = FUN_140002ad0(*(undefined8 *)(param_1 + 0x10));
  sprintf((char *)(param_4 + 1),"%02x:%02x.%01x",(ulonglong)uVar4,(ulonglong)(uVar3 >> 0x10),
          CONCAT44(uVar2,uVar3) & 0xffffffff0000ffff);
  iVar8 = 0x5c;
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar5 == (char *)0x0) {
    iVar8 = 0x2f;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar5 != (char *)0x0) goto LAB_14001fb31;
  }
  else {
LAB_14001fb31:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
  }
  FUN_140001d50(5);
LAB_14001fb67:
  lVar1 = param_4[1];
  *param_3 = *param_4;
  param_3[1] = lVar1;
  lVar1 = param_4[3];
  param_3[2] = param_4[2];
  param_3[3] = lVar1;
  lVar1 = param_4[5];
  param_3[4] = param_4[4];
  param_3[5] = lVar1;
  lVar1 = param_4[7];
  param_3[6] = param_4[6];
  param_3[7] = lVar1;
  lVar1 = param_4[9];
  param_3[8] = param_4[8];
  param_3[9] = lVar1;
  lVar1 = param_4[0xb];
  param_3[10] = param_4[10];
  param_3[0xb] = lVar1;
  lVar1 = param_4[0xd];
  param_3[0xc] = param_4[0xc];
  param_3[0xd] = lVar1;
  lVar1 = param_4[0xf];
  param_3[0xe] = param_4[0xe];
  param_3[0xf] = lVar1;
  param_3[0x10] = param_4[0x10];
  return 0;
}



// =============================================================================
// Function: FUN_14001fbe0 @ 14001fbe0
// =============================================================================

undefined8 FUN_14001fbe0(longlong param_1,undefined8 param_2,undefined8 *param_3)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  undefined8 uVar4;
  
  uVar4 = 0;
  iVar1 = FUN_1400064fc(param_1 + 0xf98);
  if (iVar1 == 0) {
    return 0xc0000001;
  }
  uVar2 = FUN_140006488((longlong *)(param_1 + 0xf98),param_3,0x40);
  if (uVar2 != 0x40) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) {
        iVar1 = 0x2f;
        goto LAB_14001fc61;
      }
    }
    else {
      iVar1 = 0x5c;
LAB_14001fc61:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar1);
    }
    FUN_140001d50(1);
    uVar4 = 0xc0000001;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_14001fcd5;
    iVar1 = 0x2f;
  }
  else {
    iVar1 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
          ,iVar1);
LAB_14001fcd5:
  FUN_140001d50(5);
  return uVar4;
}



// =============================================================================
// Function: FUN_14001fd1c @ 14001fd1c
// =============================================================================

int FUN_14001fd1c(longlong param_1,undefined8 param_2,undefined8 param_3,longlong *param_4)

{
  uint *puVar1;
  longlong lVar2;
  int iVar3;
  char *pcVar4;
  undefined8 uVar5;
  uint uVar6;
  int _Ch;
  int _Ch_00;
  
  _Ch_00 = 0x5c;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  iVar3 = 0x2f;
  _Ch = _Ch_00;
  if ((pcVar4 != (char *)0x0) ||
     (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f), _Ch = iVar3, pcVar4 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,_Ch);
  }
  puVar1 = (uint *)(param_4 + 1);
  FUN_140001d50(5);
  lVar2 = *param_4;
  if (lVar2 == 0x10000) {
    uVar5 = FUN_14000fb18(param_1,*puVar1);
    if ((int)uVar5 == 0) {
      *(uint *)(param_1 + 0xfd8) = *puVar1;
      return 0;
    }
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f), _Ch_00 = iVar3, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,_Ch_00);
    }
  }
  else {
    if (lVar2 != 0x20000) {
      if (lVar2 == 0x30000) {
        iVar3 = FUN_14000f7d0(param_1,(int *)puVar1);
        return iVar3;
      }
      if (lVar2 == 0x7fff0000) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if ((pcVar4 != (char *)0x0) ||
           (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                             ,0x2f), _Ch_00 = iVar3, pcVar4 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,_Ch_00);
        }
        FUN_140001d50(5);
        return 0;
      }
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if ((pcVar4 != (char *)0x0) ||
         (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f), _Ch_00 = iVar3, pcVar4 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,_Ch_00);
      }
      uVar6 = 2;
      goto LAB_14001ff66;
    }
    uVar5 = FUN_140010720(param_1,(ulonglong)*puVar1);
    if ((int)uVar5 == 0) {
      *(uint *)(param_1 + 0xfd0) = *puVar1;
      return 0;
    }
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if ((pcVar4 != (char *)0x0) ||
       (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f), _Ch_00 = iVar3, pcVar4 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,_Ch_00);
    }
  }
  uVar6 = 1;
LAB_14001ff66:
  FUN_140001d50(uVar6);
  return -0x3fffffff;
}



// =============================================================================
// Function: FUN_14001ffac @ 14001ffac
// =============================================================================

uint FUN_14001ffac(longlong param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  char *pcVar1;
  undefined8 uVar2;
  longlong lVar3;
  int iVar4;
  uint local_res20 [2];
  ulonglong uVar5;
  uint local_38 [2];
  longlong local_30;
  
  local_38[0] = 0xffffffff;
  if (0x4000000 < *(uint *)(param_4 + 4)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020039;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_140020039:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  if (0x20000000 < *(ulonglong *)(param_4 + 0x18)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020039;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
    goto LAB_140020039;
  }
  FUN_14000593c(param_1,'\0',4,4,local_38);
  if (((local_38[0] & 6) == 0) || (local_38[0] == 0xffffffff)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020838;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_140020838:
    FUN_140001d50(1);
    *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
    return 0xc0000001;
  }
  if (*(char *)(param_4 + 0x38) != '\x02') {
    if (*(char *)(param_4 + 0x38) != '\x03') {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_140020039;
        iVar4 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
      goto LAB_140020039;
    }
    local_30 = param_1 + 0xf10;
    uVar2 = FUN_14000b6f4(local_30,0,0,0xfffffffffd050f80);
    local_res20[0] = (uint)uVar2;
    if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_1400203e8;
        iVar4 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
      goto LAB_1400203e8;
    }
    uVar5 = (ulonglong)*(uint *)(param_4 + 8);
    pcVar1 = *(char **)(param_4 + 0x20);
    local_res20[0] =
         (*(code *)PTR__guard_dispatch_icall_140016240)
                   (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde8),FUN_140003220,0,pcVar1,uVar5,
                    *(undefined4 *)(param_4 + 4));
    if ((int)local_res20[0] < 0) {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_1400201c6;
        iVar4 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
      goto LAB_1400201c6;
    }
    local_res20[0] = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
    if (-1 < (int)local_res20[0]) {
      uVar2 = FUN_14000b6f4(param_1 + 0xf28,0,0,0xfffffffffd050f80);
      local_res20[0] = (uint)uVar2;
      if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
        iVar4 = 0x5c;
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if ((pcVar1 != (char *)0x0) ||
           (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                             ,0x2f), iVar4 = 0x2f, pcVar1 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar4);
        }
        uVar5 = (ulonglong)local_res20[0];
        pcVar1 = " Timeout set too small or no register, status 0x%x\n";
        FUN_140001d50(1);
      }
      (*(code *)PTR__guard_dispatch_icall_140016240)
                (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde8),0,local_res20,pcVar1,uVar5);
      uVar2 = *(undefined8 *)(param_1 + 0xde8);
      goto LAB_140020679;
    }
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 != (char *)0x0) {
        iVar4 = 0x2f;
        goto LAB_140020556;
      }
    }
    else {
LAB_140020556:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
    }
    FUN_140001d50(1);
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde8));
    lVar3 = param_1 + 0xf10;
    goto LAB_1400201f1;
  }
  local_30 = param_1 + 0xeb0;
  uVar2 = FUN_14000b6f4(local_30,0,0,0xfffffffffd050f80);
  local_res20[0] = (uint)uVar2;
  if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_1400203e8;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_1400203e8:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  pcVar1 = *(char **)(param_4 + 0x20);
  uVar5 = 0;
  local_res20[0] =
       (*(code *)PTR__guard_dispatch_icall_140016240)
                 (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd8),FUN_140003220,0,pcVar1,0,
                  *(undefined4 *)(param_4 + 4));
  if ((int)local_res20[0] < 0) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_1400201c6;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_1400201c6:
    FUN_140001d50(1);
    lVar3 = local_30;
    goto LAB_1400201f1;
  }
  local_res20[0] = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
  if (-1 < (int)local_res20[0]) {
    uVar2 = FUN_14000b6f4(param_1 + 0xec8,0,0,0xfffffffffd050f80);
    local_res20[0] = (uint)uVar2;
    if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if ((pcVar1 != (char *)0x0) ||
         (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f), iVar4 = 0x2f, pcVar1 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar4);
      }
      uVar5 = (ulonglong)local_res20[0];
      pcVar1 = " Timeout set too small or no register, status 0x%x\n";
      FUN_140001d50(1);
    }
    (*(code *)PTR__guard_dispatch_icall_140016240)
              (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd8),0,local_res20,pcVar1,uVar5);
    uVar2 = *(undefined8 *)(param_1 + 0xdd8);
LAB_140020679:
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar2);
    FUN_14000b634(local_30);
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if ((pcVar1 != (char *)0x0) ||
       (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f), iVar4 = 0x2f, pcVar1 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
    }
    FUN_140001d50(4);
    return local_res20[0];
  }
  iVar4 = 0x5c;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar1 != (char *)0x0) {
      iVar4 = 0x2f;
      goto LAB_14002026b;
    }
  }
  else {
LAB_14002026b:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
  }
  FUN_140001d50(1);
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd8));
  lVar3 = param_1 + 0xeb0;
LAB_1400201f1:
  FUN_14000b634(lVar3);
  return local_res20[0];
}



// =============================================================================
// Function: FUN_140020898 @ 140020898
// =============================================================================

uint FUN_140020898(longlong param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  char *pcVar1;
  undefined8 uVar2;
  longlong lVar3;
  int iVar4;
  uint local_res20 [2];
  ulonglong uVar5;
  uint local_38 [2];
  longlong local_30;
  
  local_38[0] = 0xffffffff;
  if (0x4000000 < *(uint *)(param_4 + 4)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020925;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_140020925:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  if (0x20000000 < *(ulonglong *)(param_4 + 0x18)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020925;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
    goto LAB_140020925;
  }
  FUN_14000593c(param_1,'\0',4,4,local_38);
  if (((local_38[0] & 6) == 0) || (local_38[0] == 0xffffffff)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140021127;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_140021127:
    FUN_140001d50(1);
    *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
    return 0xc0000001;
  }
  if (*(char *)(param_4 + 0x38) != '\x02') {
    if (*(char *)(param_4 + 0x38) != '\x03') {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_140020925;
        iVar4 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
      goto LAB_140020925;
    }
    local_30 = param_1 + 0xee0;
    uVar2 = FUN_14000b6f4(local_30,0,0,0xfffffffffd050f80);
    local_res20[0] = (uint)uVar2;
    if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_140020cda;
        iVar4 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
      goto LAB_140020cda;
    }
    pcVar1 = *(char **)(param_4 + 0x20);
    uVar5 = 0;
    local_res20[0] =
         (*(code *)PTR__guard_dispatch_icall_140016240)
                   (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdf0),FUN_140003570,0,pcVar1,0,
                    *(undefined4 *)(param_4 + 4));
    if ((int)local_res20[0] < 0) {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar1 == (char *)0x0) goto LAB_140020ab8;
        iVar4 = 0x2f;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
      goto LAB_140020ab8;
    }
    local_res20[0] = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
    if (-1 < (int)local_res20[0]) {
      uVar2 = FUN_14000b6f4(param_1 + 0xef8,0,0,0xfffffffffd050f80);
      local_res20[0] = (uint)uVar2;
      if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
        iVar4 = 0x5c;
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if ((pcVar1 != (char *)0x0) ||
           (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                             ,0x2f), iVar4 = 0x2f, pcVar1 != (char *)0x0)) {
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar4);
        }
        uVar5 = (ulonglong)local_res20[0];
        pcVar1 = " Timeout set too small or no register, status 0x%x\n";
        FUN_140001d50(1);
      }
      (*(code *)PTR__guard_dispatch_icall_140016240)
                (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdf0),0,local_res20,pcVar1,uVar5);
      uVar2 = *(undefined8 *)(param_1 + 0xdf0);
      goto LAB_140020f68;
    }
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 != (char *)0x0) {
        iVar4 = 0x2f;
        goto LAB_140020e45;
      }
    }
    else {
LAB_140020e45:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
    }
    FUN_140001d50(1);
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdf0));
    lVar3 = param_1 + 0xee0;
    goto LAB_140020ae3;
  }
  local_30 = param_1 + 0xe80;
  uVar2 = FUN_14000b6f4(local_30,0,0,0xfffffffffd050f80);
  local_res20[0] = (uint)uVar2;
  if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020cda;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_140020cda:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  uVar5 = (ulonglong)*(uint *)(param_4 + 8);
  pcVar1 = *(char **)(param_4 + 0x20);
  local_res20[0] =
       (*(code *)PTR__guard_dispatch_icall_140016240)
                 (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde0),FUN_140003570,1,pcVar1,uVar5,
                  *(undefined4 *)(param_4 + 4));
  if ((int)local_res20[0] < 0) {
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar1 == (char *)0x0) goto LAB_140020ab8;
      iVar4 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
LAB_140020ab8:
    FUN_140001d50(1);
    lVar3 = local_30;
    goto LAB_140020ae3;
  }
  local_res20[0] = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
  if (-1 < (int)local_res20[0]) {
    uVar2 = FUN_14000b6f4(param_1 + 0xe98,0,0,0xfffffffffd050f80);
    local_res20[0] = (uint)uVar2;
    if ((local_res20[0] == 0xc0000001) || (local_res20[0] == 0x102)) {
      iVar4 = 0x5c;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if ((pcVar1 != (char *)0x0) ||
         (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f), iVar4 = 0x2f, pcVar1 != (char *)0x0)) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar4);
      }
      uVar5 = (ulonglong)local_res20[0];
      pcVar1 = " Timeout set too small or no register, status 0x%x\n";
      FUN_140001d50(1);
    }
    (*(code *)PTR__guard_dispatch_icall_140016240)
              (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde0),0,local_res20,pcVar1,uVar5);
    uVar2 = *(undefined8 *)(param_1 + 0xde0);
LAB_140020f68:
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,uVar2);
    FUN_14000b634(local_30);
    iVar4 = 0x5c;
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if ((pcVar1 != (char *)0x0) ||
       (pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f), iVar4 = 0x2f, pcVar1 != (char *)0x0)) {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,iVar4);
    }
    FUN_140001d50(4);
    return local_res20[0];
  }
  iVar4 = 0x5c;
  pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar1 != (char *)0x0) {
      iVar4 = 0x2f;
      goto LAB_140020b5d;
    }
  }
  else {
LAB_140020b5d:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar4);
  }
  FUN_140001d50(1);
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xde0));
  lVar3 = param_1 + 0xe80;
LAB_140020ae3:
  FUN_14000b634(lVar3);
  return local_res20[0];
}



// =============================================================================
// Function: FUN_140021188 @ 140021188
// =============================================================================

uint FUN_140021188(longlong param_1,longlong param_2,undefined8 param_3,longlong param_4)

{
  byte *pbVar1;
  longlong lVar2;
  longlong *plVar3;
  char *pcVar4;
  undefined8 uVar5;
  longlong lVar6;
  uint uVar7;
  int _Ch;
  int iVar8;
  int _Ch_00;
  uint local_res8 [2];
  uint local_res10 [2];
  ulonglong uVar9;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar11;
  undefined8 uVar10;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined4 uVar14;
  undefined8 uVar15;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  plVar3 = (longlong *)
           (*(code *)PTR__guard_dispatch_icall_140016240)
                     (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdc8),PTR_DAT_1400190a0);
  *plVar3 = param_4;
  plVar3[1] = param_2;
  local_res10[0] = 0xffffffff;
  if (0x4000000 < *(uint *)(*plVar3 + 4)) {
    iVar8 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140021250;
      iVar8 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
LAB_140021250:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  if (0x20000000 < *(ulonglong *)(*plVar3 + 0x18)) {
    iVar8 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140021250;
      iVar8 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
    goto LAB_140021250;
  }
  FUN_14000593c(param_1,'\0',4,4,local_res10);
  if (((local_res10[0] & 6) == 0) || (local_res10[0] == 0xffffffff)) {
    iVar8 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_1400218e2;
      iVar8 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
LAB_1400218e2:
    FUN_140001d50(1);
    *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
    return 0xc0000001;
  }
  if (*(int *)(param_1 + 0x1088) != *(int *)(param_1 + 0x108c)) {
    *(int *)(param_1 + 0x108c) = *(int *)(param_1 + 0x1088);
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 != (char *)0x0) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,0x2f);
      }
    }
    else {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,0x5c);
    }
    FUN_140001d50(2);
  }
  iVar8 = 0x2f;
  uVar5 = FUN_14000b6f4(param_1 + 0xe50,0,0,0xfffffffffd050f80);
  local_res8[0] = (uint)uVar5;
  if ((local_res8[0] == 0xc0000001) || (local_res8[0] == 0x102)) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140021250;
    }
    else {
      iVar8 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
    goto LAB_140021250;
  }
  _Ch_00 = 0x5c;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  _Ch = _Ch_00;
  if ((pcVar4 != (char *)0x0) ||
     (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,_Ch);
  }
  pbVar1 = (byte *)*plVar3;
  uVar5 = *(undefined8 *)(pbVar1 + 0x18);
  uVar7 = (uint)pbVar1[0x38];
  uVar15 = *(undefined8 *)(pbVar1 + 0x30);
  uVar14 = *(undefined4 *)(pbVar1 + 0x28);
  uVar13 = *(undefined8 *)(pbVar1 + 0x10);
  uVar12 = *(undefined4 *)(pbVar1 + 8);
  uVar10 = CONCAT44(uVar11,*(undefined4 *)(pbVar1 + 4));
  uVar9 = (ulonglong)*pbVar1;
  FUN_140001d50(4);
  lVar6 = IoAllocateMdl(*(undefined8 *)(*plVar3 + 0x10),*(undefined4 *)(*plVar3 + 0x18),0,0,0,uVar9,
                        uVar10,uVar12,uVar13,uVar14,uVar15,uVar7,uVar5);
  if (lVar6 != 0) {
    MmProbeAndLockPages(lVar6,1,2);
    *(longlong *)(*plVar3 + 0x20) = lVar6;
    lVar2 = *plVar3;
    uVar9 = *(ulonglong *)(lVar2 + 0x10);
    pcVar4 = *(char **)(lVar2 + 0x20);
    local_res8[0] =
         (*(code *)PTR__guard_dispatch_icall_140016240)
                   (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdc8),FUN_140003810,0,pcVar4,uVar9,
                    *(undefined8 *)(lVar2 + 0x18));
    if ((int)local_res8[0] < 0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar4 != (char *)0x0) goto LAB_1400215db;
      }
      else {
        iVar8 = 0x5c;
LAB_1400215db:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar8);
      }
      FUN_140001d50(1);
    }
    else {
      local_res8[0] = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
      if ((int)local_res8[0] < 0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f);
          if (pcVar4 != (char *)0x0) goto LAB_140021675;
        }
        else {
          iVar8 = 0x5c;
LAB_140021675:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar8);
        }
        FUN_140001d50(1);
      }
      else {
        uVar5 = FUN_14000b6f4(param_1 + 0xe68,0,0,0xfffffffffd050f80);
        local_res8[0] = (uint)uVar5;
        if ((local_res8[0] == 0xc0000001) || (local_res8[0] == 0x102)) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x5c);
          if ((pcVar4 != (char *)0x0) ||
             (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                               ,0x2f), _Ch_00 = iVar8, pcVar4 != (char *)0x0)) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                    ,_Ch_00);
          }
          uVar9 = (ulonglong)local_res8[0];
          pcVar4 = " Timeout set too small or no register, status 0x%x\n";
          FUN_140001d50(1);
        }
        (*(code *)PTR__guard_dispatch_icall_140016240)
                  (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdc8),0,local_res8,pcVar4,uVar9);
      }
      (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdc8))
      ;
    }
    MmUnlockPages(lVar6);
    IoFreeMdl(lVar6);
    goto LAB_1400217ab;
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) goto LAB_1400214de;
  }
  else {
    iVar8 = 0x5c;
LAB_1400214de:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
  }
  FUN_140001d50(1);
  local_res8[0] = 0xc0000001;
LAB_1400217ab:
  FUN_14000b634(param_1 + 0xe50);
  return local_res8[0];
}



// =============================================================================
// Function: FUN_140021938 @ 140021938
// =============================================================================

uint FUN_140021938(longlong param_1,longlong param_2,undefined8 param_3,longlong param_4)

{
  byte *pbVar1;
  longlong lVar2;
  longlong *plVar3;
  char *pcVar4;
  undefined8 uVar5;
  longlong lVar6;
  uint uVar7;
  int _Ch;
  int iVar8;
  int _Ch_00;
  uint local_res8 [2];
  uint local_res10 [2];
  ulonglong uVar9;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar11;
  undefined8 uVar10;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined4 uVar14;
  undefined8 uVar15;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  plVar3 = (longlong *)
           (*(code *)PTR__guard_dispatch_icall_140016240)
                     (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd0),PTR_DAT_1400190a0);
  *plVar3 = param_4;
  plVar3[1] = param_2;
  local_res10[0] = 0xffffffff;
  if (0x4000000 < *(uint *)(*plVar3 + 4)) {
    iVar8 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140021a00;
      iVar8 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
LAB_140021a00:
    FUN_140001d50(1);
    return 0xc0000001;
  }
  if (0x20000000 < *(ulonglong *)(*plVar3 + 0x18)) {
    iVar8 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140021a00;
      iVar8 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
    goto LAB_140021a00;
  }
  FUN_14000593c(param_1,'\0',4,4,local_res10);
  if (((local_res10[0] & 6) == 0) || (local_res10[0] == 0xffffffff)) {
    iVar8 = 0x5c;
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140022074;
      iVar8 = 0x2f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
LAB_140022074:
    FUN_140001d50(1);
    *(uint *)(param_1 + 0xf78) = *(uint *)(param_1 + 0xf78) & 0xfffffffe;
    return 0xc0000001;
  }
  if (*(int *)(param_1 + 0x1088) != *(int *)(param_1 + 0x108c)) {
    *(int *)(param_1 + 0x108c) = *(int *)(param_1 + 0x1088);
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 != (char *)0x0) {
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,0x2f);
      }
    }
    else {
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
              ,0x5c);
    }
    FUN_140001d50(2);
  }
  iVar8 = 0x2f;
  uVar5 = FUN_14000b6f4(param_1 + 0xe20,0,0,0xfffffffffd050f80);
  local_res8[0] = (uint)uVar5;
  if ((local_res8[0] == 0xc0000001) || (local_res8[0] == 0x102)) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x5c);
    if (pcVar4 == (char *)0x0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f);
      if (pcVar4 == (char *)0x0) goto LAB_140021a00;
    }
    else {
      iVar8 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
    goto LAB_140021a00;
  }
  _Ch_00 = 0x5c;
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  _Ch = _Ch_00;
  if ((pcVar4 != (char *)0x0) ||
     (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x2f), _Ch = iVar8, pcVar4 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,_Ch);
  }
  pbVar1 = (byte *)*plVar3;
  uVar5 = *(undefined8 *)(pbVar1 + 0x18);
  uVar7 = (uint)pbVar1[0x38];
  uVar15 = *(undefined8 *)(pbVar1 + 0x30);
  uVar14 = *(undefined4 *)(pbVar1 + 0x28);
  uVar13 = *(undefined8 *)(pbVar1 + 0x10);
  uVar12 = *(undefined4 *)(pbVar1 + 8);
  uVar10 = CONCAT44(uVar11,*(undefined4 *)(pbVar1 + 4));
  uVar9 = (ulonglong)*pbVar1;
  FUN_140001d50(4);
  lVar6 = IoAllocateMdl(*(undefined8 *)(*plVar3 + 0x10),*(undefined4 *)(*plVar3 + 0x18),0,0,0,uVar9,
                        uVar10,uVar12,uVar13,uVar14,uVar15,uVar7,uVar5);
  if (lVar6 != 0) {
    MmProbeAndLockPages(lVar6,1,2);
    *(longlong *)(*plVar3 + 0x20) = lVar6;
    lVar2 = *plVar3;
    uVar9 = *(ulonglong *)(lVar2 + 0x10);
    pcVar4 = *(char **)(lVar2 + 0x20);
    local_res8[0] =
         (*(code *)PTR__guard_dispatch_icall_140016240)
                   (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd0),FUN_140003c60,1,pcVar4,uVar9,
                    *(undefined8 *)(lVar2 + 0x18));
    if ((int)local_res8[0] < 0) {
      pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                       ,0x5c);
      if (pcVar4 == (char *)0x0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x2f);
        if (pcVar4 != (char *)0x0) goto LAB_140021d6d;
      }
      else {
        iVar8 = 0x5c;
LAB_140021d6d:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                ,iVar8);
      }
      FUN_140001d50(1);
    }
    else {
      local_res8[0] = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0);
      if ((int)local_res8[0] < 0) {
        pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                         ,0x5c);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x2f);
          if (pcVar4 != (char *)0x0) goto LAB_140021e07;
        }
        else {
          iVar8 = 0x5c;
LAB_140021e07:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                  ,iVar8);
        }
        FUN_140001d50(1);
      }
      else {
        uVar5 = FUN_14000b6f4(param_1 + 0xe38,0,0,0xfffffffffd050f80);
        local_res8[0] = (uint)uVar5;
        if ((local_res8[0] == 0xc0000001) || (local_res8[0] == 0x102)) {
          pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                           ,0x5c);
          if ((pcVar4 != (char *)0x0) ||
             (pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                               ,0x2f), _Ch_00 = iVar8, pcVar4 != (char *)0x0)) {
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                    ,_Ch_00);
          }
          uVar9 = (ulonglong)local_res8[0];
          pcVar4 = " Timeout set too small or no register, status 0x%x\n";
          FUN_140001d50(1);
        }
        (*(code *)PTR__guard_dispatch_icall_140016240)
                  (DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd0),0,local_res8,pcVar4,uVar9);
      }
      (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0xdd0))
      ;
    }
    MmUnlockPages(lVar6);
    IoFreeMdl(lVar6);
    goto LAB_140021f3d;
  }
  pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                   ,0x5c);
  if (pcVar4 == (char *)0x0) {
    pcVar4 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
                     ,0x2f);
    if (pcVar4 != (char *)0x0) goto LAB_140021c8a;
  }
  else {
    iVar8 = 0x5c;
LAB_140021c8a:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_cdev_ctrl.c"
            ,iVar8);
  }
  FUN_140001d50(1);
  local_res8[0] = 0xc0000001;
LAB_140021f3d:
  FUN_14000b634(param_1 + 0xe20);
  return local_res8[0];
}



// =============================================================================
// Function: FUN_1400220cc @ 1400220cc
// =============================================================================

void FUN_1400220cc(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  
  plVar4 = *(longlong **)(param_1 + 0xf40);
  while (plVar1 = (longlong *)*plVar4, plVar1 != plVar4) {
    if (((longlong *)plVar1[1] != plVar4) || (lVar2 = *plVar1, *(longlong **)(lVar2 + 8) != plVar1))
    goto LAB_140022162;
    *plVar4 = lVar2;
    *(longlong **)(lVar2 + 8) = plVar4;
    if (plVar1 + -0x11 != (longlong *)0x0) {
      ExFreePoolWithTag(plVar1 + -0x11,0);
    }
    plVar4 = *(longlong **)(param_1 + 0xf40);
  }
  while( true ) {
    if (plVar4 != (longlong *)0x0) {
      ExFreePoolWithTag(plVar4,0);
    }
    plVar1 = *(longlong **)(param_1 + 0xf50);
    plVar4 = (longlong *)*plVar1;
    if (plVar4 == plVar1) {
      if (plVar1 != (longlong *)0x0) {
        ExFreePoolWithTag(plVar1,0);
      }
      return;
    }
    if (((longlong *)plVar4[1] != plVar1) || (lVar2 = *plVar4, *(longlong **)(lVar2 + 8) != plVar4))
    break;
    *plVar1 = lVar2;
    *(longlong **)(lVar2 + 8) = plVar1;
    plVar4 = plVar4 + -1;
  }
LAB_140022162:
  pcVar3 = (code *)swi(0x29);
  (*pcVar3)(3);
  pcVar3 = (code *)swi(3);
  (*pcVar3)();
  return;
}



// =============================================================================
// Function: FUN_14002216c @ 14002216c
// =============================================================================

undefined4 FUN_14002216c(longlong param_1)

{
  undefined4 uVar1;
  char *pcVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  lVar4 = 6;
  lVar3 = param_1 + 0xe38;
  do {
    KeInitializeEvent(lVar3 + -0x18,1,1);
    KeInitializeEvent(lVar3,1,0);
    lVar3 = lVar3 + 0x30;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  lVar3 = ExAllocatePool2(0x40,0x10,0x75657665);
  *(longlong *)(param_1 + 0xf40) = lVar3;
  if (lVar3 == 0) {
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140022219;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar5);
  }
  else {
    *(longlong *)(lVar3 + 8) = lVar3;
    *(longlong *)lVar3 = lVar3;
    local_18 = 0;
    local_28 = *(undefined8 *)(param_1 + 0x10);
    local_38 = 0;
    uStack_20 = 0;
    uStack_40 = 0;
    local_48 = 0x38;
    uStack_30 = 0x100000001;
    uVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,&local_48,param_1 + 0xf48);
    lVar3 = ExAllocatePool2(0x40,0x10,0x7570726f);
    *(longlong *)(param_1 + 0xf50) = lVar3;
    if (lVar3 != 0) {
      *(longlong *)(lVar3 + 8) = lVar3;
      *(longlong *)lVar3 = lVar3;
      return uVar1;
    }
    iVar5 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140022219;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar5);
  }
LAB_140022219:
  FUN_140001d50(1);
  return 0xc0000001;
}



// =============================================================================
// Function: FUN_140022328 @ 140022328
// =============================================================================

ulonglong FUN_140022328(longlong param_1)

{
  uint uVar1;
  ulonglong uVar2;
  char *pcVar3;
  int iVar4;
  ulonglong uVar5;
  
  FUN_140004660(param_1);
  FUN_14002216c(param_1);
  uVar2 = FUN_14002288c(param_1);
  uVar5 = uVar2 & 0xffffffff;
  if ((int)uVar2 < 0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14002239c;
      iVar4 = 0x2f;
    }
    else {
      iVar4 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar4);
LAB_14002239c:
    FUN_140001d50(1);
    return uVar5;
  }
  uVar1 = FUN_14000a4f4(param_1);
  uVar5 = (ulonglong)uVar1;
  if ((int)uVar1 < 0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14002239c;
      iVar4 = 0x2f;
    }
    else {
      iVar4 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar4);
    goto LAB_14002239c;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_140022454;
    iVar4 = 0x2f;
  }
  else {
    iVar4 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar4);
LAB_140022454:
  FUN_140001d50(5);
  return uVar5;
}



// =============================================================================
// Function: FUN_14002248c @ 14002248c
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_14002248c(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined1 auStack_128 [32];
  char *local_108;
  int local_100;
  undefined4 local_f8;
  longlong local_e8 [2];
  undefined4 local_d8;
  undefined1 local_d3;
  code *local_d0;
  undefined8 local_c8;
  code *local_c0;
  code *local_b8;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined4 local_8c;
  longlong local_78 [3];
  undefined4 local_5c;
  ulonglong local_38;
  
  local_38 = DAT_1400191d0 ^ (ulonglong)auStack_128;
  FUN_140011880(local_e8,0,(undefined1 *)0x68);
  local_c8 = 0;
  local_d0 = FUN_14000acb0;
  local_d8 = 2;
  local_c0 = FUN_14000ac30;
  local_8c = 2;
  local_b8 = FUN_14000abb0;
  local_e8[0]._0_4_ = 0x68;
  local_d3 = 1;
  local_108 = (char *)param_2;
  local_a8 = param_3;
  local_a0 = param_4;
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),local_e8,0);
  local_100 = iVar1;
  if (-1 < iVar1) {
    FUN_140011880(local_78,0,(undefined1 *)0x40);
    local_78[0]._0_4_ = 0x40;
    (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*param_2,local_78);
    iVar3 = 0x5c;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      iVar3 = 0x2f;
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_14002261f;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar3);
LAB_14002261f:
    local_f8 = local_5c;
    local_108 = " --> status 0x%x MessageNumber 0x%x\n";
    FUN_140001d50(5);
    return iVar1;
  }
  iVar3 = 0x5c;
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    iVar3 = 0x2f;
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_14002257e;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar3);
LAB_14002257e:
  local_108 = " Failed status 0x%x\n";
  FUN_140001d50(1);
  return iVar1;
}



// =============================================================================
// Function: FUN_14002266c @ 14002266c
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_14002266c(longlong param_1)

{
  int iVar1;
  char *pcVar2;
  undefined1 auStack_158 [32];
  char *local_138;
  uint local_130;
  uint local_128;
  ushort local_118;
  ushort local_116;
  undefined1 uStack_110;
  undefined2 local_ec;
  undefined2 local_ea;
  undefined1 local_dc;
  undefined1 local_db;
  ulonglong local_18;
  
  local_18 = DAT_1400191d0 ^ (ulonglong)auStack_158;
  FUN_140011880((longlong *)&local_118,0,(undefined1 *)0x100);
  local_138 = (char *)CONCAT44(local_138._4_4_,0x100);
  iVar1 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (*(undefined8 *)(param_1 + 0xd70),0,&local_118,0);
  if (iVar1 != 0x100) {
    return 0xc0000010;
  }
  if (((local_118 != 0x16c3) || (local_116 != 0xabcd)) &&
     ((local_118 != 0x1f2e || (((local_116 - 0xa1 & 0xffcf) != 0 || (local_116 == 0xd1)))))) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar2 == (char *)0x0) goto LAB_140022828;
      iVar1 = 0x2f;
    }
    else {
      iVar1 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar1);
LAB_140022828:
    local_128 = (uint)local_118;
    local_130 = (uint)local_116;
    local_138 = " Rpp PCIe config incorrect deviceID 0x%x vendorID 0x%x\n";
    FUN_140001d50(1);
    return 0xc00000c0;
  }
  pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar2 == (char *)0x0) goto LAB_140022773;
    iVar1 = 0x2f;
  }
  else {
    iVar1 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar1);
LAB_140022773:
  local_128 = (uint)local_116;
  local_130 = (uint)local_118;
  local_138 = " VendorID 0x%x DeviceID 0x%x\n";
  FUN_140001d50(5);
  *(undefined1 *)(param_1 + 0xda8) = uStack_110;
  *(undefined2 *)(param_1 + 0xdb0) = local_ec;
  *(undefined2 *)(param_1 + 0xdb2) = local_ea;
  *(undefined1 *)(param_1 + 0xdaa) = local_dc;
  *(undefined1 *)(param_1 + 0xda9) = local_db;
  return 0;
}



// =============================================================================
// Function: FUN_14002288c @ 14002288c
// =============================================================================

ulonglong FUN_14002288c(longlong param_1)

{
  undefined8 *puVar1;
  uint uVar2;
  char *pcVar3;
  ulonglong uVar4;
  int iVar5;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined *local_68;
  undefined8 local_58;
  undefined8 local_50;
  
  (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),0x1f)
  ;
  FUN_140011880(&local_58,0,(undefined1 *)0x50);
  puVar1 = (undefined8 *)(param_1 + 0xdc0);
  local_58._0_4_ = 0x50;
  local_58._4_4_ = 4;
  local_50 = 0x20000000;
  uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                    (DAT_14001a9e0,*(undefined8 *)(param_1 + 0x10),&local_58,0,puVar1);
  if ((int)uVar2 < 0) {
    iVar5 = 0x5c;
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      iVar5 = 0x2f;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_140022d24;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar5);
  }
  else {
    local_88 = 0;
    local_68 = PTR_DAT_1400190a0;
    uStack_90 = 0;
    local_98 = 0x38;
    local_78 = 0;
    uStack_70 = 0;
    uStack_80 = 0x100000001;
    uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                      (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xdc8);
    if ((int)uVar2 < 0) {
      iVar5 = 0x5c;
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x5c);
      if (pcVar3 == (char *)0x0) {
        iVar5 = 0x2f;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x2f);
        if (pcVar3 == (char *)0x0) goto LAB_140022d24;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
              ,iVar5);
    }
    else {
      uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xdd0);
      if ((int)uVar2 < 0) {
        iVar5 = 0x5c;
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar3 == (char *)0x0) {
          iVar5 = 0x2f;
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar3 == (char *)0x0) goto LAB_140022d24;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar5);
      }
      else {
        uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                          (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xdd8);
        if ((int)uVar2 < 0) {
          iVar5 = 0x5c;
          pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x5c);
          if (pcVar3 == (char *)0x0) {
            iVar5 = 0x2f;
            pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f);
            if (pcVar3 == (char *)0x0) goto LAB_140022d24;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar5);
        }
        else {
          uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                            (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xde0);
          if ((int)uVar2 < 0) {
            iVar5 = 0x5c;
            pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x5c);
            if (pcVar3 == (char *)0x0) {
              iVar5 = 0x2f;
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x2f);
              if (pcVar3 == (char *)0x0) goto LAB_140022d24;
            }
            strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                    ,iVar5);
          }
          else {
            uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                              (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xde8);
            if ((int)uVar2 < 0) {
              iVar5 = 0x5c;
              pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar3 == (char *)0x0) {
                iVar5 = 0x2f;
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar3 == (char *)0x0) goto LAB_140022d24;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar5);
            }
            else {
              uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)
                                (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xdf0);
              if ((int)uVar2 < 0) {
                iVar5 = 0x5c;
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x5c);
                if (pcVar3 == (char *)0x0) {
                  iVar5 = 0x2f;
                  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                   ,0x2f);
                  if (pcVar3 == (char *)0x0) goto LAB_140022d24;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                        ,iVar5);
              }
              else {
                uVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)
                                  (DAT_14001a9e0,*puVar1,&local_98,param_1 + 0xdf8);
                uVar2 = (uint)uVar4;
                if (-1 < (int)uVar2) {
                  return uVar4;
                }
                iVar5 = 0x5c;
                pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x5c);
                if (pcVar3 == (char *)0x0) {
                  iVar5 = 0x2f;
                  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                   ,0x2f);
                  if (pcVar3 == (char *)0x0) goto LAB_140022d24;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                        ,iVar5);
              }
            }
          }
        }
      }
    }
  }
LAB_140022d24:
  FUN_140001d50(1);
  return (ulonglong)uVar2;
}



// =============================================================================
// Function: FUN_140022d60 @ 140022d60
// =============================================================================

int FUN_140022d60(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  undefined8 uVar6;
  longlong lVar7;
  char *pcVar8;
  ulonglong uVar9;
  undefined4 *puVar10;
  ushort uVar11;
  undefined8 *puVar12;
  byte bVar13;
  byte local_res8;
  ushort local_res20 [4];
  uint local_54;
  
  iVar3 = 0;
  bVar13 = 0;
  local_res8 = 0;
  local_54 = 0;
  iVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_3);
  if (iVar2 != 0) {
    do {
      pcVar5 = (char *)(*(code *)PTR__guard_dispatch_icall_140016240)
                                 (DAT_14001a9e0,param_3,local_54);
      if (pcVar5 == (char *)0x0) {
        iVar2 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar2 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_140023382;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar2);
LAB_140023382:
        FUN_140001d50(1);
        return -0x3ffffe7e;
      }
      cVar1 = *pcVar5;
      if (cVar1 == '\x01') {
        uVar9 = (ulonglong)bVar13;
        *(undefined8 *)(param_1 + 0x50 + uVar9 * 8) = *(undefined8 *)(pcVar5 + 4);
        *(undefined4 *)(param_1 + 0x80 + uVar9 * 4) = *(undefined4 *)(pcVar5 + 0xc);
        uVar6 = MmMapIoSpace(*(undefined8 *)(pcVar5 + 4),*(undefined4 *)(pcVar5 + 0xc),0);
        *(undefined8 *)(param_1 + 0x20 + uVar9 * 8) = uVar6;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_140023299;
          iVar2 = 0x2f;
        }
        else {
          iVar2 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar2);
LAB_140023299:
        FUN_140001d50(5);
        bVar13 = bVar13 + 1;
        local_res8 = bVar13;
      }
      else if (cVar1 == '\x02') {
        lVar7 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_2,local_54);
        if ((*(byte *)(lVar7 + 2) & 2) == 0) {
          iVar2 = 0x5c;
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x5c);
          if (pcVar8 == (char *)0x0) {
            iVar2 = 0x2f;
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f);
            if (pcVar8 == (char *)0x0) goto LAB_140022f98;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar2);
        }
        else {
          *(undefined2 *)(param_1 + 0x9a) = *(undefined2 *)(lVar7 + 6);
          pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x5c);
          if (pcVar8 == (char *)0x0) {
            pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f);
            if (pcVar8 == (char *)0x0) goto LAB_140022f98;
            iVar2 = 0x2f;
          }
          else {
            iVar2 = 0x5c;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar2);
        }
LAB_140022f98:
        uVar11 = 0;
        FUN_140001d50(5);
        local_res20[0] = 0;
        uVar6 = FUN_140002580(*(undefined8 *)(param_1 + 0x10),(short *)local_res20);
        iVar3 = (int)uVar6;
        if (local_res20[0] != 0) {
          do {
            if (uVar11 < 0x10) {
              iVar3 = FUN_14002248c(param_1,(undefined8 *)(param_1 + 0xa0),lVar7,pcVar5);
              if (iVar3 < 0) {
                iVar2 = 0x5c;
                pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x5c);
                if (pcVar8 == (char *)0x0) {
                  iVar2 = 0x2f;
                  pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                   ,0x2f);
                  if (pcVar8 == (char *)0x0) goto LAB_1400230e0;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                        ,iVar2);
                goto LAB_1400230e0;
              }
            }
            else {
              iVar2 = 0x5c;
              pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar8 == (char *)0x0) {
                iVar2 = 0x2f;
                pcVar8 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar8 == (char *)0x0) goto LAB_1400230e0;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar2);
LAB_1400230e0:
              FUN_140001d50(1);
            }
            uVar11 = uVar11 + 1;
            bVar13 = local_res8;
          } while (uVar11 < local_res20[0]);
        }
        iVar2 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar2 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) goto LAB_140023136;
        }
        else {
LAB_140023136:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar2);
        }
        FUN_140001d50(5);
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) {
            iVar2 = 0x2f;
            goto LAB_1400231b1;
          }
        }
        else {
          iVar2 = 0x5c;
LAB_1400231b1:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar2);
        }
        FUN_140001d50(5);
      }
      else if (cVar1 == '\x03') {
        uVar9 = (ulonglong)bVar13;
        *(undefined8 *)(param_1 + 0x50 + uVar9 * 8) = *(undefined8 *)(pcVar5 + 4);
        *(undefined4 *)(param_1 + 0x80 + uVar9 * 4) = *(undefined4 *)(pcVar5 + 0xc);
        uVar6 = MmMapIoSpace(*(undefined8 *)(pcVar5 + 4),*(undefined4 *)(pcVar5 + 0xc),0);
        *(undefined8 *)(param_1 + 0x20 + uVar9 * 8) = uVar6;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_140023299;
          iVar2 = 0x2f;
        }
        else {
          iVar2 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar2);
        goto LAB_140023299;
      }
      local_54 = local_54 + 1;
      uVar4 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_3);
    } while (local_54 < uVar4);
  }
  *(byte *)(param_1 + 0x99) = bVar13;
  if (bVar13 < 6) {
    puVar12 = (undefined8 *)(param_1 + 0x20 + (ulonglong)bVar13 * 8);
    uVar9 = (ulonglong)(ushort)(6 - bVar13);
    puVar10 = (undefined4 *)(param_1 + 0x80 + (ulonglong)bVar13 * 4);
    do {
      *puVar12 = 0;
      puVar12 = puVar12 + 1;
      *puVar10 = 0;
      puVar10 = puVar10 + 1;
      uVar9 = uVar9 - 1;
    } while (uVar9 != 0);
  }
  if (*(int *)(param_1 + 0x84) == 0x200000) {
    *(undefined1 *)(param_1 + 0x98) = 1;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      iVar2 = 0x2f;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_140023461;
    }
    else {
      iVar2 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar2);
  }
  else {
    *(undefined1 *)(param_1 + 0x98) = 0;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      iVar2 = 0x2f;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_140023461;
    }
    else {
      iVar2 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar2);
  }
LAB_140023461:
  FUN_140001d50(5);
  iVar2 = 0x5c;
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar5 == (char *)0x0) {
    iVar2 = 0x2f;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar5 == (char *)0x0) goto LAB_1400234b2;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar2);
LAB_1400234b2:
  FUN_140001d50(5);
  return iVar3;
}



// =============================================================================
// Function: FUN_140023508 @ 140023508
// =============================================================================

void FUN_140023508(longlong param_1)

{
  char cVar1;
  longlong lVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  int _Ch;
  int iVar6;
  uint local_res8 [2];
  
  FUN_140011880((longlong *)(param_1 + 0x128),0,(undefined1 *)0x7c0);
  FUN_140011880((longlong *)(param_1 + 0xd08),0,(undefined1 *)0x48);
  FUN_140011880((longlong *)(param_1 + 0xa08),0,(undefined1 *)0x180);
  FUN_140011880((longlong *)(param_1 + 0xb88),0,(undefined1 *)0x180);
  cVar1 = *(char *)(param_1 + 0x98);
  lVar2 = *(longlong *)((ulonglong)(-(uint)(cVar1 != '\0') & 8) + 0x28 + param_1);
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar3 == (char *)0x0) goto LAB_1400235dc;
    iVar5 = 0x2f;
  }
  else {
    iVar5 = 0x5c;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar5);
LAB_1400235dc:
  FUN_140001d50(5);
  iVar5 = 0x5c;
  *(longlong *)(param_1 + 0x128) =
       lVar2 + (-(ulonglong)(cVar1 != '\0') & 0xfffffffff9000000) + 0x7380000;
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  iVar6 = 0x2f;
  if ((pcVar3 != (char *)0x0) ||
     (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f), iVar5 = iVar6, pcVar3 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar5);
  }
  FUN_140001d50(5);
  *(uint *)(param_1 + 0x900) = *(uint *)(param_1 + 0x80);
  if (0x4000000 < *(uint *)(param_1 + 0x80)) {
    *(undefined4 *)(param_1 + 0x900) = 0x4000000;
  }
  *(undefined8 *)(param_1 + 0x8f0) = 0x10000;
  *(longlong *)(param_1 + 0x8f8) = *(longlong *)(param_1 + 0x20) + 0x10000;
  _Ch = 0x5c;
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  iVar5 = _Ch;
  if ((pcVar3 != (char *)0x0) ||
     (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f), iVar5 = iVar6, pcVar3 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar5);
  }
  FUN_140001d50(5);
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if ((pcVar3 != (char *)0x0) ||
     (pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f), _Ch = iVar6, pcVar3 != (char *)0x0)) {
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,_Ch);
  }
  FUN_140001d50(5);
  FUN_140011880((longlong *)(param_1 + 0x908),0,(undefined1 *)0x100);
  FUN_140011880((longlong *)(param_1 + 0xa08),0,(undefined1 *)0x180);
  FUN_140011880((longlong *)(param_1 + 0xb88),0,(undefined1 *)0x180);
  *(undefined4 *)(param_1 + 0x8e8) = 0;
  FUN_14000593c(param_1,'\0',4,0x78,local_res8);
  *(undefined4 *)(param_1 + 0xd58) = 0x80;
  *(undefined4 *)(param_1 + 0xd5c) = 0xfe000000;
  uVar4 = local_res8[0] >> 5 & 7;
  if (uVar4 != 0) {
    if (uVar4 == 1) {
      *(undefined4 *)(param_1 + 0xd58) = 0x100;
      *(undefined4 *)(param_1 + 0xd5c) = 0xff000000;
    }
    else if (uVar4 == 2) {
      *(undefined4 *)(param_1 + 0xd58) = 0x200;
      *(undefined4 *)(param_1 + 0xd5c) = 0xff800000;
    }
    else if (uVar4 == 3) {
      *(undefined4 *)(param_1 + 0xd58) = 0x400;
      *(undefined4 *)(param_1 + 0xd5c) = 0xffc00000;
    }
    else if (uVar4 == 4) {
      *(undefined4 *)(param_1 + 0xd58) = 0x800;
      *(undefined4 *)(param_1 + 0xd5c) = 0xffe00000;
    }
    else if (uVar4 == 5) {
      *(undefined4 *)(param_1 + 0xd58) = 0x1000;
      *(undefined4 *)(param_1 + 0xd5c) = 0xfff00000;
    }
  }
  *(undefined4 *)(param_1 + 0xd50) = 0x80;
  *(undefined4 *)(param_1 + 0xd54) = 0xfe000000;
  uVar4 = local_res8[0] >> 0xc & 7;
  if (uVar4 != 0) {
    if (uVar4 == 1) {
      *(undefined4 *)(param_1 + 0xd50) = 0x100;
      *(undefined4 *)(param_1 + 0xd54) = 0xff000000;
    }
    else if (uVar4 == 2) {
      *(undefined4 *)(param_1 + 0xd50) = 0x200;
      *(undefined4 *)(param_1 + 0xd54) = 0xff800000;
    }
    else if (uVar4 == 3) {
      *(undefined4 *)(param_1 + 0xd50) = 0x400;
      *(undefined4 *)(param_1 + 0xd54) = 0xffc00000;
    }
    else if (uVar4 == 4) {
      *(undefined4 *)(param_1 + 0xd50) = 0x800;
      *(undefined4 *)(param_1 + 0xd54) = 0xffe00000;
    }
    else if (uVar4 == 5) {
      *(undefined4 *)(param_1 + 0xd50) = 0x1000;
      *(undefined4 *)(param_1 + 0xd54) = 0xfff00000;
    }
  }
  return;
}



// =============================================================================
// Function: FUN_140023934 @ 140023934
// =============================================================================

void FUN_140023934(longlong param_1)

{
  char *pcVar1;
  int _Ch;
  longlong *plVar2;
  undefined4 *puVar3;
  byte bVar4;
  
  bVar4 = 0;
  plVar2 = (longlong *)(param_1 + 0x20);
  puVar3 = (undefined4 *)(param_1 + 0x80);
  do {
    if (*plVar2 != 0) {
      MmUnmapIoSpace(*plVar2,*puVar3);
      *plVar2 = 0;
      pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x5c);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x2f);
        if (pcVar1 != (char *)0x0) {
          _Ch = 0x2f;
          goto LAB_1400239a4;
        }
      }
      else {
        _Ch = 0x5c;
LAB_1400239a4:
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,_Ch);
      }
      FUN_140001d50(5);
    }
    bVar4 = bVar4 + 1;
    puVar3 = puVar3 + 1;
    plVar2 = plVar2 + 1;
    if (5 < bVar4) {
      return;
    }
  } while( true );
}



// =============================================================================
// Function: FUN_140026000 @ 140026000
// =============================================================================

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_140026000(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  undefined1 auStack_1f8 [32];
  char *local_1d8;
  undefined8 *local_1d0;
  undefined8 local_1c8;
  undefined8 local_1b8;
  undefined8 local_1b0;
  code *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  undefined4 local_194;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined *local_180;
  undefined8 local_178;
  code *local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined4 local_158;
  uint local_154;
  uint local_150;
  ulonglong local_38;
  
  local_38 = DAT_1400191d0 ^ (ulonglong)auStack_1f8;
  FUN_140001d04();
  local_158 = 0x114;
  iVar1 = RtlGetVersion(&local_158);
  if ((-1 < iVar1) && ((6 < local_154 || ((local_154 == 6 && (1 < local_150)))))) {
    DAT_1400192ac = 0x200;
    DAT_1400192b0 = 0x40000000;
  }
  _DAT_14001aa20 = 0;
  DAT_14001aa28 = &DAT_1400163a0;
  _DAT_14001aa48 = 1;
  DAT_14001aa30 = 0;
  _DAT_14001aa40 = 0;
  _DAT_14001aa60 = 0;
  _DAT_14001aa68 = 0;
  FUN_14001d734();
  _DAT_14001aa40 = 0;
  FUN_14001d66c(param_1,param_2);
  local_1d0 = &local_1b8;
  local_180 = PTR_DAT_140019068;
  local_1a8 = FUN_14001d4d0;
  local_1d8 = (char *)&local_178;
  local_1b0 = 0x38;
  local_1a0 = 0;
  local_170 = FUN_14001d3c0;
  local_190 = 0;
  uStack_188 = 0;
  local_198 = 1;
  local_194 = 1;
  local_178 = 0x20;
  local_168 = 0;
  uStack_160 = 0;
  uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,param_1,param_2,&local_1b0);
  if ((int)uVar2 < 0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x2f);
      if (pcVar3 == (char *)0x0) goto LAB_14002619d;
      iVar1 = 0x2f;
    }
    else {
      iVar1 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
            ,iVar1);
LAB_14002619d:
    local_1d0 = (undefined8 *)CONCAT44(local_1d0._4_4_,uVar2);
    local_1d8 = " WdfDriverCreate failed %d\n";
    FUN_140001d50(1);
    FUN_14001d5cc(param_1);
    return (ulonglong)uVar2;
  }
  local_1c8 = (*(code *)PTR__guard_dispatch_icall_140016240)
                        (DAT_14001a9e0,local_1b8,PTR_DAT_140019068);
  local_1d0 = (undefined8 *)CONCAT44(local_1d0._4_4_,0x44525050);
  local_1d8 = (char *)0x0;
  uVar2 = (*(code *)PTR__guard_dispatch_icall_140016240)(DAT_14001a9e0,0,0x50,DAT_1400192ac);
  uVar5 = (ulonglong)uVar2;
  if (-1 < (int)uVar2) {
    DAT_14001aa88 = 0;
    FUN_140011880(&DAT_14001aa90,0,(undefined1 *)0x100);
    KeInitializeEvent(&DAT_14001ab90,1,1);
    uVar4 = FUN_140001ac4(0);
    uVar5 = uVar4 & 0xffffffff;
    if (-1 < (int)uVar4) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x5c);
      if (pcVar3 == (char *)0x0) {
        pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                         ,0x2f);
        if (pcVar3 == (char *)0x0) goto LAB_140026376;
        iVar1 = 0x2f;
      }
      else {
        iVar1 = 0x5c;
      }
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
              ,iVar1);
LAB_140026376:
      local_1d8 = " Entry\n";
      FUN_140001d50(5);
      return uVar5;
    }
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x5c);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                       ,0x2f);
      if (pcVar3 != (char *)0x0) {
        iVar1 = 0x2f;
        goto LAB_140026327;
      }
    }
    else {
      iVar1 = 0x5c;
LAB_140026327:
      strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
              ,iVar1);
    }
    local_1d8 = " rpp_notify_process_alive_disable FALSE failed %d\n";
    goto LAB_14002628f;
  }
  pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                   ,0x5c);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
                     ,0x2f);
    if (pcVar3 != (char *)0x0) {
      iVar1 = 0x2f;
      goto LAB_140026279;
    }
  }
  else {
    iVar1 = 0x5c;
LAB_140026279:
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\Driver.c"
            ,iVar1);
  }
  local_1d8 = " Couldn\'t allocate lookaside list status %d\n";
LAB_14002628f:
  local_1d0 = (undefined8 *)CONCAT44(local_1d0._4_4_,(int)uVar5);
  FUN_140001d50(1);
  return uVar5;
}



// =============================================================================
// Function: FUN_1400263c8 @ 1400263c8
// =============================================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400263c8(void)

{
  code *pcVar1;
  
  if ((DAT_1400191d0 != 0) && (DAT_1400191d0 != 0x2b992ddfa232)) {
    _DAT_1400191d8 = ~DAT_1400191d0;
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(6);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}



