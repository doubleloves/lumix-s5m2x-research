
xunknown8 F_10100E0(int4 param_1,int8 *param_2,int8 param_3)

{
  xunknown8 xVar1;
  xunknown8 *pxVar2;
  int8 iVar3;
  int8 iVar4;
  int4 iVar5;
  int8 *piVar6;
  uint8 uVar7;
  xunknown4 *pxVar8;
  int8 iVar9;
  xunknown8 xStack_12c;
  uint8 uStack_124;
  xunknown8 xStack_11c;
  xunknown8 xStack_114;
  xunknown8 xStack_10c;
  xunknown4 xStack_104;
  xunknown8 axStack_100 [3];
  xunknown8 axStack_e2 [12];
  xunknown8 axStack_80 [16];
  
  if ((param_1 != 0) || ((int4)param_2[1] != 0)) {
    return 0;
  }
  pxVar2 = axStack_100;
  iVar9 = param_2[2];
  do {
    *(xunknown1 *)pxVar2 = 0;
    *(xunknown1 *)((int8)pxVar2 + 1) = 0;
    *(xunknown1 *)((int8)pxVar2 + 2) = 0;
    *(xunknown1 *)((int8)pxVar2 + 3) = 0;
    pxVar2 = (xunknown8 *)((int8)pxVar2 + 5);
  } while (pxVar2 != axStack_e2);
  func_0x00011d4fc470(axStack_100);
  xVar1 = func_0x00011da40050();
  if ((int4)xVar1 == 0) {
    func_0x00011d4fc470(iVar9 + 0x160);
    xVar1 = func_0x00011da40050();
    if ((int4)xVar1 == 0) {
      pxVar8 = (xunknown4 *)(iVar9 + 0x2a4);
      uVar7 = 0;
      do {
        func_0x00011d4fc720(uVar7 & 0xffffffff,*pxVar8);
        xVar1 = func_0x00011da40050();
        if ((int4)xVar1 != 0) {
          return xVar1;
        }
        uVar7 = uVar7 + 1;
        pxVar8 = pxVar8 + 1;
      } while (uVar7 != 6);
      func_0x00011ca3663c(5);
      func_0x00011d4fc350(iVar9 + 0x278);
      xVar1 = func_0x00011da40050();
      if ((int4)xVar1 == 0) {
        pxVar8 = (xunknown4 *)(iVar9 + 700);
        iVar5 = 0;
        do {
          if (*(uint4 *)(*param_2 + 0xc) < 0x69780) {
            *pxVar8 = 1;
          }
          else {
            *pxVar8 = 0;
          }
          func_0x00011d4fc8b0(iVar5,pxVar8);
          xVar1 = func_0x00011da40050();
          if ((int4)xVar1 != 0) {
            return xVar1;
          }
          iVar5 = iVar5 + 1;
          pxVar8 = pxVar8 + 2;
        } while (iVar5 != 6);
        pxVar8 = (xunknown4 *)(iVar9 + 0x2ec);
        uVar7 = 0;
        do {
          func_0x00011d4fca50(uVar7 & 0xffffffff,*pxVar8);
          xVar1 = func_0x00011da40050();
          if ((int4)xVar1 != 0) {
            return xVar1;
          }
          uVar7 = uVar7 + 1;
          pxVar8 = pxVar8 + 1;
        } while (uVar7 != 6);
        func_0x00011d4fcbe0(iVar9 + 0x180);
        xVar1 = func_0x00011da40050();
        if ((int4)xVar1 == 0) {
          func_0x00011d4fccf0(iVar9 + 0x304);
          xVar1 = func_0x00011da40050();
          if ((int4)xVar1 == 0) {
            func_0x00011d4fcf50(iVar9 + 0x352);
            xVar1 = func_0x00011da40050();
            iVar3 = iRam000000011da46468;
            if ((int4)xVar1 == 0) {
              pxVar8 = (xunknown4 *)(iVar9 + 0x28c);
              uVar7 = 0;
              *(uint4 *)(iRam000000011da46468 + 0x1a0) =
                   *(uint4 *)(iRam000000011da46468 + 0x1a0) & 0xffffffe0 | *(uint4 *)(iVar9 + 900) & 0x1f;
              *(uint4 *)(iVar3 + 0x1a0) =
                   *(uint4 *)(iVar3 + 0x1a0) & 0xffffe000 |
                   *(uint4 *)(iVar3 + 0x1a0) & 0xff | (*(uint4 *)(iVar9 + 0x388) & 0x1f) << 8;
              *(uint4 *)(iVar3 + 0x1a0) =
                   *(uint4 *)(iVar3 + 0x1a0) & 0xffe00000 |
                   *(uint4 *)(iVar3 + 0x1a0) & 0xffff | (*(uint4 *)(iVar9 + 0x38c) & 0x1f) << 0x10;
              *(uint4 *)(iVar3 + 0x1a0) =
                   *(uint4 *)(iVar3 + 0x1a0) & 0xe0000000 |
                   *(uint4 *)(iVar3 + 0x1a0) & 0xffffff | (*(uint4 *)(iVar9 + 0x390) & 0x1f) << 0x18;
              *(uint4 *)(iVar3 + 0x1a4) = *(uint4 *)(iVar3 + 0x1a4) & 0xffffffe0 | *(uint4 *)(iVar9 + 0x394) & 0x1f;
              *(uint4 *)(iVar3 + 0x1a4) =
                   *(uint4 *)(iVar3 + 0x1a4) & 0xffffe000 |
                   *(uint4 *)(iVar3 + 0x1a4) & 0xff | (*(uint4 *)(iVar9 + 0x398) & 0x1f) << 8;
              do {
                func_0x00011d4fc590(uVar7 & 0xffffffff,*pxVar8);
                xVar1 = func_0x00011da40050();
                if ((int4)xVar1 != 0) {
                  return xVar1;
                }
                uVar7 = uVar7 + 1;
                pxVar8 = pxVar8 + 1;
              } while (uVar7 != 6);
              func_0x00011d4fbd10(iVar9 + 0xe0);
              xVar1 = func_0x00011da40050();
              if (((int4)xVar1 == 0) && (xVar1 = func_0x00011da44fc0(), (int4)xVar1 == 0)) {
                piVar6 = (int8 *)(param_3 + 0x48);
                uVar7 = 0;
                func_0x00011da41100();
                func_0x00011da41380();
                do {
                  pxVar2 = (xunknown8 *)(iVar9 + uVar7 * 0x2c);
                  xStack_12c = *pxVar2;
                  xStack_11c = pxVar2[2];
                  xStack_114 = pxVar2[3];
                  xStack_10c = pxVar2[4];
                  xStack_104 = *(xunknown4 *)(pxVar2 + 5);
                  uStack_124._0_4_ = (xunknown4)pxVar2[1];
                  uStack_124 = (uint8)CONCAT14(*(int4 *)(param_2[4] + (int8)(int4)uVar7 * 4) != 0,
                                               (xunknown4)uStack_124);
                  func_0x00011d4f7040(uVar7 & 0xffffffff,&xStack_12c);
                  xVar1 = func_0x00011da40050();
                  if ((int4)xVar1 != 0) {
                    return xVar1;
                  }
                  iVar3 = param_2[4] + uVar7 * 2;
                  func_0x00011d4f7570(uVar7 & 0xffffffff,*(xunknown2 *)(iVar3 + 0x10),*(xunknown2 *)(iVar3 + 0x18));
                  xVar1 = func_0x00011da40050();
                  if ((int4)xVar1 != 0) {
                    return xVar1;
                  }
                  iVar3 = 0;
                  iVar4 = *piVar6;
                  do {
                    pxVar2 = (xunknown8 *)(iVar4 + (int8)(int4)iVar3 * 0x20);
                    xVar1 = pxVar2[1];
                    axStack_100[iVar3 * 4] = *pxVar2;
                    axStack_100[iVar3 * 4 + 1] = xVar1;
                    xVar1 = pxVar2[3];
                    axStack_100[iVar3 * 4 + 2] = pxVar2[2];
                    axStack_100[iVar3 * 4 + 3] = xVar1;
                    pxVar2 = (xunknown8 *)(iVar4 + ((int8)(int4)iVar3 + 4) * 0x20);
                    xVar1 = pxVar2[1];
                    axStack_80[iVar3 * 4] = *pxVar2;
                    axStack_80[iVar3 * 4 + 1] = xVar1;
                    xVar1 = pxVar2[3];
                    axStack_80[iVar3 * 4 + 2] = pxVar2[2];
                    axStack_80[iVar3 * 4 + 3] = xVar1;
                    iVar3 = iVar3 + 1;
                  } while (iVar3 != 4);
                  func_0x00011d4f7780(uVar7 & 0xffffffff,axStack_100);
                  xVar1 = func_0x00011da40050();
                  if ((int4)xVar1 != 0) {
                    return xVar1;
                  }
                  uVar7 = uVar7 + 1;
                  piVar6 = piVar6 + 1;
                } while (uVar7 != 4);
                iVar5 = 0;
                do {
                  func_0x00011d4f72e0(iVar5,1);
                  xVar1 = func_0x00011da40050();
                  if ((int4)xVar1 != 0) {
                    return xVar1;
                  }
                  iVar5 = iVar5 + 1;
                } while (iVar5 != 4);
              }
            }
          }
        }
      }
    }
  }
  return xVar1;
}
