
/* WARNING: Type propagation algorithm not settling */

int4 F_B29320(int8 param_1)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  int4 iVar4;
  int4 iVar5;
  int4 iVar6;
  int4 iVar7;
  xunknown8 xVar8;
  uint8 uVar9;
  xunknown4 *pxVar10;
  uint8 uVar11;
  uint8 uVar12;
  int8 iVar13;
  uint4 uVar14;
  uint8 uVar15;
  xunknown8 *pxVar16;
  uint8 uVar17;
  xunknown4 *pxVar18;
  xunknown1 xStack0000000000000000;
  uint4 uStack_50;
  xunknown4 xStack_4c;
  int4 iStack_48;
  int4 iStack_44;
  uint4 uStack_40;
  uint4 uStack_3c;
  xunknown4 xStack_38;
  xunknown4 xStack_34;
  uint4 uStack_30;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  uint4 uStack_24;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  uStack_50 = 0;
  xStack_4c = 0;
  iStack_48 = 0;
  iStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  xStack_38 = 0;
  xStack_34 = 0;
  uStack_30 = 0;
  xStack_2c = 0;
  xVar1 = *(xunknown4 *)(param_1 + 0x18);
  xVar8 = *(xunknown8 *)(param_1 + 0x10);
  func_0x00011d5513a0(0xc,xRam000000011d55fd18,xVar1,*(xunknown4 *)(param_1 + 0x1c),*(xunknown4 *)(param_1 + 0x20));
  iVar6 = *(int4 *)(param_1 + 0x4c);
  if (iVar6 == 0) {
    iVar6 = 1;
  }
  uStack_50 = 0;
  xStack_4c = 0;
  iStack_48 = 0;
  iStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  xStack_38 = 0;
  xStack_34 = 0;
  iVar4 = func_0x00011d568540(xVar8,xVar1,0x660,&uStack_40);
  if ((((-1 < iVar4) && (iVar4 = func_0x00011d568540(xVar8,xVar1,0x660,&uStack_40), -1 < iVar4)) &&
      (iVar4 = func_0x00011d568540(xVar8,xVar1,0x664,&iStack_48), -1 < iVar4)) &&
     (iVar4 = func_0x00011d568540(xVar8,xVar1,0x664,&iStack_48), -1 < iVar4)) {
    iVar4 = 500;
    do {
      iVar5 = func_0x00011d568540(xVar8,xVar1,0x660,&uStack_3c);
      if (iVar5 < 0) {
        return iVar5;
      }
      iVar5 = func_0x00011d568540(xVar8,xVar1,0x660,&uStack_3c);
      if (iVar5 < 0) {
        return iVar5;
      }
      iVar5 = func_0x00011d568540(xVar8,xVar1,0x664,&iStack_44);
      if (iVar5 < 0) {
        return iVar5;
      }
      iVar5 = func_0x00011d568540(xVar8,xVar1,0x664,&iStack_44);
      uVar14 = uStack_3c;
      if (iVar5 < 0) {
        return iVar5;
      }
    } while (((iStack_48 == iStack_44) && (uStack_40 == uStack_3c)) && (iVar4 = iVar4 + -1, iVar4 != 0));
    iVar4 = func_0x00011d568540(xVar8,xVar1,4,&uStack_50);
    if (((-1 < iVar4) && (iVar4 = func_0x00011d568540(xVar8,xVar1,0xc,&xStack_4c), -1 < iVar4)) &&
       ((iVar4 = func_0x00011d568540(xVar8,xVar1,0x668,&xStack_38), -1 < iVar4 &&
        (((iVar4 = func_0x00011d568540(xVar8,xVar1,0x668,&xStack_38), -1 < iVar4 &&
          (iVar4 = func_0x00011d568540(xVar8,xVar1,0x66c,&xStack_34), -1 < iVar4)) &&
         (iVar4 = func_0x00011d568540(xVar8,xVar1,0x66c,&xStack_34), xVar3 = xRam000000011d55fd20, -1 < iVar4)))))) {
      func_0x00011d5513a0(0,xRam000000011d55fd20);
      func_0x00011d5513a0(0,xRam000000011d55fd28);
      func_0x00011d5513a0(0,xVar3);
      func_0x00011d5513a0(4,xRam000000011d55fd30,xStack_4c);
      func_0x00011d5513a0(4,xRam000000011d55fd38,uStack_50);
      if ((uStack_50 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd40);
      }
      if ((uStack_50 >> 1 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd48);
      }
      if ((uStack_50 >> 2 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd50);
      }
      if ((uStack_50 >> 3 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd58);
      }
      if ((uStack_50 >> 4 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd60);
      }
      if ((uStack_50 >> 5 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd68);
      }
      if ((uStack_50 >> 6 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd70);
      }
      if ((uStack_50 >> 7 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd78);
      }
      if ((uStack_50 >> 8 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd80);
      }
      if ((uStack_50 >> 9 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd88);
      }
      if ((uStack_50 >> 10 & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd90);
      }
      if ((uStack_50 >> 0xb & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fd98);
      }
      if ((uStack_50 >> 0xc & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fda0);
      }
      if ((uStack_50 >> 0xd & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fda8);
      }
      if ((uStack_50 >> 0xe & 1) == 0) {
        func_0x00011d5513a0(0,xRam000000011d55fdb0);
      }
      if ((int4)uStack_50 < 0) {
        func_0x00011d5513a0(0,xRam000000011d55fdb8);
      }
      if (iStack_48 == iStack_44) {
        if (uStack_40 == uStack_3c) {
          func_0x00011d5513a0(0,xRam000000011d55fdc0);
          func_0x00011d5513a0(4,xRam000000011d55fdc8,iStack_48);
        }
        else {
          func_0x00011d5513a0(0,xRam000000011d55fdd0);
          xVar3 = xRam000000011d55fdc8;
          func_0x00011d5513a0(4,xRam000000011d55fdc8,uStack_40);
          func_0x00011d5513a0(4,xVar3,uStack_3c);
        }
      }
      else {
        func_0x00011d5513a0(0,xRam000000011d55fdd8);
        xVar3 = xRam000000011d55fdc8;
        func_0x00011d5513a0(4,xRam000000011d55fdc8,iStack_48);
        func_0x00011d5513a0(4,xVar3,iStack_44);
      }
      uVar17 = (uint8)(uVar14 >> 8) & 3;
      uVar15 = (uint8)(uVar14 >> 10) & 3;
      uVar12 = (uint8)(uVar14 >> 0xc) & 3;
      uVar9 = (uint8)(uVar14 >> 0xe) & 3;
      uVar11 = (uint8)(uVar14 >> 0x10) & 3;
      func_0x00011d5513a0(4,xRam000000011d55fde0,xStack_38);
      func_0x00011d5513a0(4,xRam000000011d55fde8,xStack_34);
      func_0x00011d5513a0(4,xRam000000011d55fdf0,uStack_3c);
      func_0x00011d5513a0(8,xRam000000011d55fe00,uVar14 & 0x1f,
                          *(xunknown8 *)(iRam000000011d55fdf8 + (uint8)(uVar14 & 0x1f) * 8));
      func_0x00011d5513a0(8,xRam000000011d55fe10,uVar17,*(xunknown8 *)(iRam000000011d55fe08 + uVar17 * 8));
      func_0x00011d5513a0(8,xRam000000011d55fe20,uVar15,*(xunknown8 *)(iRam000000011d55fe18 + uVar15 * 8));
      func_0x00011d5513a0(8,xRam000000011d55fe30,uVar12,*(xunknown8 *)(iRam000000011d55fe28 + uVar12 * 8));
      func_0x00011d5513a0(8,xRam000000011d55fe40,uVar9,*(xunknown8 *)(iRam000000011d55fe38 + uVar9 * 8));
      func_0x00011d5513a0(8,xRam000000011d55fe50,uVar11,*(xunknown8 *)(iRam000000011d55fe48 + uVar11 * 8));
      func_0x00011d5513a0(0,xRam000000011d55fe58);
      pxVar16 = pxRam000000011d55fe60;
      do {
        func_0x00011d568540(xVar8,xVar1,0,&xStack_28);
        iVar13 = 0;
        while( true ) {
          if ((1 << iVar13 & *(uint4 *)(pxVar16 + 3)) != 0) {
            func_0x00011d5513a0(8,xRam000000011d55fe68,*pxVar16,iVar13);
            iVar4 = func_0x00011d568540(xVar8,xVar1,0,&uStack_24);
            if (iVar4 < 0) {
              return iVar4;
            }
            uStack_24 = uStack_24 & 0xff0fffff | (int4)iVar13 << 0x14;
            iVar4 = func_0x00011d568600(xVar8,xVar1,0);
            if (iVar4 < 0) {
              return iVar4;
            }
            if (*(int4 *)((int8)pxVar16 + 0x14) != 0) {
              uVar14 = 0;
              do {
                pxVar10 = &xStack_20;
                iVar5 = uVar14 + *(int4 *)((int8)pxVar16 + 0x1c);
                iVar4 = iVar5;
                do {
                  iVar7 = func_0x00011d568600(xVar8,xVar1,*(xunknown4 *)(pxVar16 + 1),
                                              iVar4 << (uint8)(*(uint4 *)((int8)pxVar16 + 0xc) & 0x1f));
                  if (iVar7 < 0) {
                    return iVar7;
                  }
                  iVar7 = func_0x00011d568540(xVar8,xVar1,*(xunknown4 *)(pxVar16 + 2),pxVar10);
                  if (iVar7 < 0) {
                    return iVar7;
                  }
                  iVar4 = iVar4 + 1;
                  pxVar10 = pxVar10 + 1;
                } while ((xunknown4 *)&xStack0000000000000000 != pxVar10);
                uVar14 = uVar14 + 8;
                func_0x00011d5513a0(0x20,xRam000000011d55fe70,iVar5,xStack_20,xStack_1c,xStack_18,xStack_14,xStack_10,
                                    xStack_c,xStack_8,xStack_4);
              } while (uVar14 < *(uint4 *)((int8)pxVar16 + 0x14));
            }
          }
          if ((int4)iVar13 != 0) break;
          iVar13 = 1;
        }
        iVar4 = func_0x00011d568600(xVar8,xVar1,0,xStack_28);
        if (iVar4 < 0) {
          return iVar4;
        }
        pxVar16 = pxVar16 + 4;
      } while (pxRam000000011d55feb8 != pxVar16);
      func_0x00011d568540(xVar8,xVar1,0,&xStack_2c);
      xVar3 = xRam000000011d55fe78;
      uVar14 = 0;
      iVar4 = 0;
      do {
        func_0x00011d5513a0(4,xVar3,iVar4);
        iVar5 = func_0x00011d568540(xVar8,xVar1,0,&uStack_30);
        if (iVar5 < 0) {
          return iVar5;
        }
        uStack_30 = uStack_30 & 0xff0fffff | uVar14;
        iVar5 = func_0x00011d568600(xVar8,xVar1,0);
        if (iVar5 < 0) {
          return iVar5;
        }
        pxVar10 = pxRam000000011d55fe80 + 0xd;
        pxVar18 = pxRam000000011d55fe80;
        do {
          xVar2 = *pxVar18;
          iVar5 = func_0x00011d568540(xVar8,xVar1,xVar2,&xStack_20);
          if (iVar5 < 0) {
            return iVar5;
          }
          pxVar18 = pxVar18 + 1;
          func_0x00011d5513a0(0xc,xRam000000011d55fe88,xVar2,xStack_20);
        } while (pxVar18 != pxVar10);
        if (*(int4 *)(param_1 + 0xd0) != 0) {
          func_0x00011d551200(xRam000000011d55fe90,iVar4);
          func_0x00011d55f090(param_1);
        }
        iVar4 = iVar4 + 1;
        uVar14 = uVar14 + 0x100000;
      } while (iVar6 != iVar4);
      iVar4 = func_0x00011d568600(xVar8,xVar1,0,xStack_2c);
      if (-1 < iVar4) {
        iVar6 = func_0x00011d5586b0(param_1,0x6c);
        if (iVar6 != 0) {
          func_0x00011d5582d0(xVar8,xVar1);
        }
        func_0x00011d5584a8(xVar8,xVar1);
        xVar3 = xRam000000011d55fd20;
        func_0x00011d5513a0(0,xRam000000011d55fd20);
        func_0x00011d5513a0(0,xRam000000011d55fe98);
        func_0x00011d5513a0(0,xVar3);
        func_0x00011d5513a0(4,xRam000000011d55fea0,*(xunknown4 *)(param_1 + 0x228));
        func_0x00011d5513a0(4,xRam000000011d55fea8,*(xunknown4 *)(param_1 + 0x22c));
        func_0x00011d5513a0(4,xRam000000011d55feb0,*(xunknown4 *)(param_1 + 0xb8));
        func_0x00011d56a880(xVar8);
      }
    }
  }
  return iVar4;
}
