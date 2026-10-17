
/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_140022d60(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined8 uVar4;
  char *pcVar5;
  longlong lVar6;
  char *pcVar7;
  ulonglong uVar8;
  undefined4 *puVar9;
  ushort uVar10;
  int iVar11;
  undefined8 *puVar12;
  byte bVar13;
  byte local_res8;
  ushort local_res20 [4];
  uint local_54;
  
  iVar2 = 0;
  bVar13 = 0;
  local_res8 = 0;
  local_54 = 0;
  iVar11 = (**(code **)(DAT_14001a9d8 + 0x980))(DAT_14001a9e0,param_3);
  if (iVar11 != 0) {
    do {
      pcVar5 = (char *)(**(code **)(DAT_14001a9d8 + 0x988))(DAT_14001a9e0,param_3,local_54);
      if (pcVar5 == (char *)0x0) {
        iVar11 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar11 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_140023382;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar11);
LAB_140023382:
        FUN_140001d50(1);
        return -0x3ffffe7e;
      }
      cVar1 = *pcVar5;
      if (cVar1 == '\x01') {
        uVar8 = (ulonglong)bVar13;
        *(undefined8 *)(param_1 + 0x50 + uVar8 * 8) = *(undefined8 *)(pcVar5 + 4);
        *(undefined4 *)(param_1 + 0x80 + uVar8 * 4) = *(undefined4 *)(pcVar5 + 0xc);
        uVar4 = MmMapIoSpace(*(undefined8 *)(pcVar5 + 4),*(undefined4 *)(pcVar5 + 0xc),0);
        *(undefined8 *)(param_1 + 0x20 + uVar8 * 8) = uVar4;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_140023299;
          iVar11 = 0x2f;
        }
        else {
          iVar11 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar11);
LAB_140023299:
        FUN_140001d50(5);
        bVar13 = bVar13 + 1;
        local_res8 = bVar13;
      }
      else if (cVar1 == '\x02') {
        lVar6 = (**(code **)(DAT_14001a9d8 + 0x988))(DAT_14001a9e0,param_2,local_54);
        if ((*(byte *)(lVar6 + 2) & 2) == 0) {
          iVar11 = 0x5c;
          pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x5c);
          if (pcVar7 == (char *)0x0) {
            iVar11 = 0x2f;
            pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f);
            if (pcVar7 == (char *)0x0) goto LAB_140022f98;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar11);
        }
        else {
          *(undefined2 *)(param_1 + 0x9a) = *(undefined2 *)(lVar6 + 6);
          pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x5c);
          if (pcVar7 == (char *)0x0) {
            pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                             ,0x2f);
            if (pcVar7 == (char *)0x0) goto LAB_140022f98;
            iVar11 = 0x2f;
          }
          else {
            iVar11 = 0x5c;
          }
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar11);
        }
LAB_140022f98:
        uVar10 = 0;
        FUN_140001d50(5);
        local_res20[0] = 0;
        uVar4 = FUN_140002580(*(undefined8 *)(param_1 + 0x10),(short *)local_res20);
        iVar2 = (int)uVar4;
        if (local_res20[0] != 0) {
          do {
            if (uVar10 < 0x10) {
              iVar2 = FUN_14002248c(param_1,(undefined8 *)(param_1 + 0xa0),lVar6,pcVar5);
              if (iVar2 < 0) {
                iVar11 = 0x5c;
                pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x5c);
                if (pcVar7 == (char *)0x0) {
                  iVar11 = 0x2f;
                  pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                   ,0x2f);
                  if (pcVar7 == (char *)0x0) goto LAB_1400230e0;
                }
                strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                        ,iVar11);
                goto LAB_1400230e0;
              }
            }
            else {
              iVar11 = 0x5c;
              pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                               ,0x5c);
              if (pcVar7 == (char *)0x0) {
                iVar11 = 0x2f;
                pcVar7 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                                 ,0x2f);
                if (pcVar7 == (char *)0x0) goto LAB_1400230e0;
              }
              strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                      ,iVar11);
LAB_1400230e0:
              FUN_140001d50(1);
            }
            uVar10 = uVar10 + 1;
            bVar13 = local_res8;
          } while (uVar10 < local_res20[0]);
        }
        iVar11 = 0x5c;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          iVar11 = 0x2f;
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) goto LAB_140023136;
        }
        else {
LAB_140023136:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar11);
        }
        FUN_140001d50(5);
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 != (char *)0x0) {
            iVar11 = 0x2f;
            goto LAB_1400231b1;
          }
        }
        else {
          iVar11 = 0x5c;
LAB_1400231b1:
          strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                  ,iVar11);
        }
        FUN_140001d50(5);
      }
      else if (cVar1 == '\x03') {
        uVar8 = (ulonglong)bVar13;
        *(undefined8 *)(param_1 + 0x50 + uVar8 * 8) = *(undefined8 *)(pcVar5 + 4);
        *(undefined4 *)(param_1 + 0x80 + uVar8 * 4) = *(undefined4 *)(pcVar5 + 0xc);
        uVar4 = MmMapIoSpace(*(undefined8 *)(pcVar5 + 4),*(undefined4 *)(pcVar5 + 0xc),0);
        *(undefined8 *)(param_1 + 0x20 + uVar8 * 8) = uVar4;
        pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                         ,0x5c);
        if (pcVar5 == (char *)0x0) {
          pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                           ,0x2f);
          if (pcVar5 == (char *)0x0) goto LAB_140023299;
          iVar11 = 0x2f;
        }
        else {
          iVar11 = 0x5c;
        }
        strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                ,iVar11);
        goto LAB_140023299;
      }
      local_54 = local_54 + 1;
      uVar3 = (**(code **)(DAT_14001a9d8 + 0x980))(DAT_14001a9e0,param_3);
    } while (local_54 < uVar3);
  }
  *(byte *)(param_1 + 0x99) = bVar13;
  if (bVar13 < 6) {
    puVar12 = (undefined8 *)(param_1 + 0x20 + (ulonglong)bVar13 * 8);
    uVar8 = (ulonglong)(ushort)(6 - bVar13);
    puVar9 = (undefined4 *)(param_1 + 0x80 + (ulonglong)bVar13 * 4);
    do {
      *puVar12 = 0;
      puVar12 = puVar12 + 1;
      *puVar9 = 0;
      puVar9 = puVar9 + 1;
      uVar8 = uVar8 - 1;
    } while (uVar8 != 0);
  }
  if (*(int *)(param_1 + 0x84) == 0x200000) {
    *(undefined1 *)(param_1 + 0x98) = 1;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      iVar11 = 0x2f;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_140023461;
    }
    else {
      iVar11 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar11);
  }
  else {
    *(undefined1 *)(param_1 + 0x98) = 0;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x5c);
    if (pcVar5 == (char *)0x0) {
      iVar11 = 0x2f;
      pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                       ,0x2f);
      if (pcVar5 == (char *)0x0) goto LAB_140023461;
    }
    else {
      iVar11 = 0x5c;
    }
    strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
            ,iVar11);
  }
LAB_140023461:
  FUN_140001d50(5);
  iVar11 = 0x5c;
  pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                   ,0x5c);
  if (pcVar5 == (char *)0x0) {
    iVar11 = 0x2f;
    pcVar5 = strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
                     ,0x2f);
    if (pcVar5 == (char *)0x0) goto LAB_1400234b2;
  }
  strrchr("C:\\Users\\Azure\\Desktop\\rpp\\win_drivers_dev\\rebuild\\rpp_drv_win\\driver\\rpp_dev.c"
          ,iVar11);
LAB_1400234b2:
  FUN_140001d50(5);
  return iVar2;
}


