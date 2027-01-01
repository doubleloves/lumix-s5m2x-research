
uint8 F_1010FF0(int4 param_1,int8 *param_2,int8 param_3)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown4 xVar3;
  int4 iVar4;
  int4 iVar5;
  uint8 uVar6;
  xunknown8 *pxVar7;
  xunknown4 *pxVar8;
  xunknown4 *pxVar9;
  xunknown4 *pxVar10;
  xunknown8 xVar11;
  int8 iVar12;
  uint8 uVar13;
  xunknown8 *pxVar14;
  xunknown8 *extraout_x8;
  xunknown8 *extraout_x8_00;
  xunknown8 *extraout_x8_01;
  xunknown8 *pxVar15;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  pxVar15 = (xunknown8 *)param_2[2];
  if (param_1 != 0) {
    if (param_1 != 1) {
      return 0;
    }
    iVar5 = (int4)param_2[1];
    if (iVar5 == 1) {
      uVar13 = 0;
      xVar11 = 1;
      xVar3 = 1;
      pxVar9 = pxRam000000011da47bf8;
      pxVar8 = pxRam000000011da47bf8;
      pxVar14 = pxRam000000011da47c00;
      while( true ) {
        pxVar7 = pxVar15 + (uVar13 + 9) * 4;
        pxVar9[0xc] = xVar3;
        *pxVar14 = pxVar15;
        pxVar9[0xd] = *(xunknown4 *)(*(int8 *)(*param_2 + 0x30) + 0x78);
        pxVar9[0xe] = *(xunknown4 *)(*(int8 *)(*param_2 + 0x30) + 0x7c);
        pxVar9[0xf] = *(xunknown4 *)(*param_2 + 0xc);
        pxVar9[0x10] = *(xunknown4 *)*param_2;
        pxVar9[0x11] = (int4)xVar11;
        uVar6 = -(uVar13 >> 0x1f & 1) & 0xffffffc000000000 | (uVar13 & 0xffffffff) << 6;
        xVar3 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + uVar6 + 0x16));
        *pxVar8 = xVar3;
        xVar3 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + uVar6 + 0x36));
        uVar13 = uVar13 + 1;
        pxVar8[1] = xVar3;
        pxVar8 = pxVar8 + 2;
        if (uVar13 == 4) break;
        xVar3 = (xunknown4)param_2[1];
        pxVar15 = (xunknown8 *)param_2[2];
        pxVar14 = extraout_x8_01;
      }
      iVar5 = 0;
      do {
        iVar4 = func_0x00011d4f7b00(iVar5,0);
        if (iVar4 != 0) {
          return 3;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 4);
      func_0x00011da464f0();
      iVar5 = 0;
      do {
        iVar4 = func_0x00011d4f7b00(iVar5,1);
        iVar2 = iRam000000011da47c28;
        pxVar15 = pxRam000000011da47c08;
        if (iVar4 != 0) {
          return 3;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 4);
      iVar12 = 0;
      *pxRam000000011da47c08 = 0;
      pxVar15[1] = 0;
      pxVar8 = pxRam000000011da47c20;
      pxVar9 = pxRam000000011da47c18;
      pxVar10 = pxRam000000011da47c10;
      do {
        *(xunknown4 *)(iVar2 + iVar12 * 4) = 0;
        iVar12 = iVar12 + 1;
        *pxVar8 = 0;
        pxVar8[1] = 0;
        pxVar8[2] = 0;
        pxVar8 = pxVar8 + 3;
        *pxVar9 = 0;
        pxVar9[1] = 0;
        pxVar9[2] = 0;
        pxVar9 = pxVar9 + 3;
        *pxVar10 = 0;
        pxVar10[1] = 0;
        pxVar10[2] = 0;
        pxVar10 = pxVar10 + 3;
      } while (iVar12 != 4);
    }
    else {
      if (iVar5 == 0) {
        uVar13 = 0;
        xVar11 = 1;
        xVar3 = 0;
        pxVar9 = pxRam000000011da47bf8;
        pxVar8 = pxRam000000011da47bf8;
        pxVar14 = pxRam000000011da47c00;
        while( true ) {
          pxVar7 = pxVar15 + (uVar13 + 9) * 4;
          pxVar9[0xc] = xVar3;
          *pxVar14 = pxVar15;
          pxVar9[0xd] = *(xunknown4 *)(*(int8 *)(*param_2 + 0x30) + 0x78);
          pxVar9[0xe] = *(xunknown4 *)(*(int8 *)(*param_2 + 0x30) + 0x7c);
          pxVar9[0xf] = *(xunknown4 *)(*param_2 + 0xc);
          pxVar9[0x10] = *(xunknown4 *)*param_2;
          pxVar9[0x11] = (int4)xVar11;
          uVar6 = -(uVar13 >> 0x1f & 1) & 0xffffffc000000000 | (uVar13 & 0xffffffff) << 6;
          xVar3 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + uVar6 + 0x16));
          *pxVar8 = xVar3;
          xVar3 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + uVar6 + 0x36));
          uVar13 = uVar13 + 1;
          pxVar8[1] = xVar3;
          iVar2 = iRam000000011da47c28;
          pxVar15 = pxRam000000011da47c08;
          pxVar8 = pxVar8 + 2;
          if (uVar13 == 4) break;
          xVar3 = (xunknown4)param_2[1];
          pxVar15 = (xunknown8 *)param_2[2];
          pxVar14 = extraout_x8_00;
        }
        iVar12 = 0;
        *pxRam000000011da47c08 = 0;
        pxVar15[1] = 0;
        pxVar8 = pxRam000000011da47c20;
        pxVar9 = pxRam000000011da47c18;
        pxVar10 = pxRam000000011da47c10;
        do {
          *(xunknown4 *)(iVar2 + iVar12 * 4) = 0;
          iVar12 = iVar12 + 1;
          *pxVar8 = 0;
          pxVar8[1] = 0;
          pxVar8[2] = 0;
          pxVar8 = pxVar8 + 3;
          *pxVar9 = 0;
          pxVar9[1] = 0;
          pxVar9[2] = 0;
          pxVar9 = pxVar9 + 3;
          *pxVar10 = 0;
          pxVar10[1] = 0;
          pxVar10[2] = 0;
          pxVar10 = pxVar10 + 3;
        } while (iVar12 != 4);
        func_0x00011da413b0();
        xStack_20 = *pxRam000000011da47c30;
        xStack_18 = pxRam000000011da47c30[1];
        xStack_10 = pxRam000000011da47c30[2];
        xStack_8 = pxRam000000011da47c30[3];
        iVar5 = func_0x00011da3c5d0(1,&xStack_20);
        if (((iVar5 == 0) &&
            (iVar5 = func_0x00011da3c9d0(1,(uint8)*(uint4 *)(*(int8 *)(*param_2 + 0x30) + 0x78) +
                                           (uint8)*(uint4 *)(*(int8 *)(*param_2 + 0x30) + 0x7c) + 1,
                                         xRam000000011da47c38), iVar5 == 0)) &&
           (iVar5 = func_0x00011da3d420(1), iVar5 == 0)) {
          return 0;
        }
        return 3;
      }
      if (iVar5 != 2) {
        return 0;
      }
      uVar13 = 0;
      xVar11 = 1;
      xVar3 = 2;
      pxVar9 = pxRam000000011da47bf8;
      pxVar8 = pxRam000000011da47bf8;
      pxVar14 = pxRam000000011da47c00;
      while( true ) {
        pxVar7 = pxVar15 + (uVar13 + 9) * 4;
        pxVar9[0xc] = xVar3;
        *pxVar14 = pxVar15;
        pxVar9[0xd] = *(xunknown4 *)(*(int8 *)(*param_2 + 0x30) + 0x78);
        pxVar9[0xe] = *(xunknown4 *)(*(int8 *)(*param_2 + 0x30) + 0x7c);
        pxVar9[0xf] = *(xunknown4 *)(*param_2 + 0xc);
        pxVar9[0x10] = *(xunknown4 *)*param_2;
        pxVar9[0x11] = (int4)xVar11;
        uVar6 = -(uVar13 >> 0x1f & 1) & 0xffffffc000000000 | (uVar13 & 0xffffffff) << 6;
        xVar3 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + uVar6 + 0x16));
        *pxVar8 = xVar3;
        xVar3 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + uVar6 + 0x36));
        uVar13 = uVar13 + 1;
        pxVar8[1] = xVar3;
        pxVar8 = pxVar8 + 2;
        if (uVar13 == 4) break;
        xVar3 = (xunknown4)param_2[1];
        pxVar15 = (xunknown8 *)param_2[2];
        pxVar14 = extraout_x8;
      }
      iVar5 = 0;
      do {
        func_0x00011d4f7b00(iVar5,0);
        uVar13 = func_0x00011da40050();
        if ((int4)uVar13 != 0) {
          return uVar13;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 4);
      xStack_20 = 0;
      xStack_18 = 0;
      xStack_10 = 0;
      func_0x00011d4fc0f0(&xStack_20);
      uVar13 = func_0x00011da40050();
      if ((int4)uVar13 != 0) {
        return uVar13;
      }
      iVar5 = 0;
      do {
        func_0x00011d4fc590(iVar5,0);
        uVar13 = func_0x00011da40050();
        if ((int4)uVar13 != 0) {
          return uVar13;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 6);
      iVar5 = 0;
      do {
        func_0x00011d4fc720(iVar5,0);
        uVar13 = func_0x00011da40050();
        if ((int4)uVar13 != 0) {
          return uVar13;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 6);
      iVar5 = 0;
      do {
        iVar4 = func_0x00011d4f7b00(iVar5,1);
        iVar2 = iRam000000011da47c28;
        pxVar15 = pxRam000000011da47c08;
        if (iVar4 != 0) {
          return 3;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 4);
      iVar12 = 0;
      *pxRam000000011da47c08 = 0;
      pxVar15[1] = 0;
      pxVar8 = pxRam000000011da47c20;
      pxVar9 = pxRam000000011da47c18;
      pxVar10 = pxRam000000011da47c10;
      do {
        *(xunknown4 *)(iVar2 + iVar12 * 4) = 0;
        iVar12 = iVar12 + 1;
        *pxVar8 = 0;
        pxVar8[1] = 0;
        pxVar8[2] = 0;
        pxVar8 = pxVar8 + 3;
        *pxVar9 = 0;
        pxVar9[1] = 0;
        pxVar9[2] = 0;
        pxVar9 = pxVar9 + 3;
        *pxVar10 = 0;
        pxVar10[1] = 0;
        pxVar10[2] = 0;
        pxVar10 = pxVar10 + 3;
      } while (iVar12 != 4);
    }
    func_0x00011da413b0();
    pxRam000000011da47bf8[0x11] = 2;
    func_0x00011da41480();
    return 0;
  }
  iVar5 = (int4)param_2[1];
  if (iVar5 == 1) {
    pxVar14 = (xunknown8 *)(param_3 + 0x68);
    uVar13 = 0;
    do {
      uVar1 = (uint4)uVar13 & 0xffff;
      xStack_20 = *pxVar15;
      xStack_18 = pxVar15[1];
      xStack_10 = pxVar15[2];
      xStack_8 = pxVar15[3];
      if (param_2 == (int8 *)0x0) {
        func_0x00011d4f8620(uVar13 & 0xffffffff,&xStack_20);
        uVar6 = func_0x00011da40050();
        if ((int4)uVar6 != 0) {
          return uVar6;
        }
        xStack_20 = pxVar15[4];
        xStack_18 = pxVar15[5];
        xStack_10 = pxVar15[6];
        xStack_8 = pxVar15[7];
      }
      else {
        func_0x00011da437d0(param_2,uVar1,&xStack_20);
        func_0x00011d4f8620(uVar13 & 0xffffffff,&xStack_20);
        uVar6 = func_0x00011da40050();
        if ((int4)uVar6 != 0) {
          return uVar6;
        }
        xStack_20 = pxVar15[4];
        xStack_18 = pxVar15[5];
        xStack_10 = pxVar15[6];
        xStack_8 = pxVar15[7];
        func_0x00011da437d0(param_2,uVar1,&xStack_20);
      }
      func_0x00011d4f8620(uVar13 & 0xffffffff,&xStack_20);
      uVar6 = func_0x00011da40050();
      if ((int4)uVar6 != 0) {
        return uVar6;
      }
      iVar5 = func_0x00011d4f8360(uVar13 & 0xffffffff,*pxVar14);
      if (iVar5 != 0) {
        return 3;
      }
      uVar13 = uVar13 + 1;
      pxVar15 = pxVar15 + 8;
      pxVar14 = pxVar14 + 1;
    } while (uVar13 != 4);
    uVar13 = func_0x00011da44fc0();
    if ((int4)uVar13 == 0) {
      func_0x00011da414c0();
      return uVar13 & 0xffffffff;
    }
    return uVar13;
  }
  if (iVar5 != 0) {
    if (iVar5 == 2) {
      uVar13 = func_0x00011da44fc0();
      return uVar13;
    }
    return 0;
  }
  uVar13 = 0;
  pxVar14 = pxVar15;
  do {
    iVar5 = func_0x00011d4f8930(uVar13 & 0xffffffff,*(xunknown4 *)pxVar14,0);
    if (iVar5 != 0) {
      return 3;
    }
    uVar13 = uVar13 + 1;
    pxVar14 = pxVar14 + 8;
  } while (uVar13 != 4);
  uVar13 = 0;
  pxVar14 = pxVar15 + 4;
  pxVar7 = pxVar14;
  do {
    iVar5 = func_0x00011d4f8930(uVar13 & 0xffffffff,*(xunknown4 *)pxVar7,0);
    if (iVar5 != 0) {
      return 3;
    }
    uVar13 = uVar13 + 1;
    pxVar7 = pxVar7 + 8;
  } while (uVar13 != 4);
  iVar5 = 0;
  do {
    iVar4 = func_0x00011d4f7b00(iVar5,0);
    if (iVar4 != 0) {
      return 3;
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 != 4);
  pxVar7 = &xStack_20;
  do {
    *(xunknown1 *)pxVar7 = 0;
    *(xunknown1 *)((int8)pxVar7 + 1) = 0;
    *(xunknown1 *)((int8)pxVar7 + 2) = 0;
    *(xunknown1 *)((int8)pxVar7 + 3) = 0;
    pxVar7 = (xunknown8 *)((int8)pxVar7 + 5);
  } while (pxVar7 != (xunknown8 *)((int8)&xStack_8 + 6));
  func_0x00011d4fc470(&xStack_20);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  func_0x00011d4fc470(pxVar15 + 0x5d);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  uVar13 = 0;
  pxVar8 = (xunknown4 *)((int8)pxVar15 + 0x42c);
  do {
    func_0x00011d4fc720(uVar13 & 0xffffffff,*pxVar8);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) {
      return uVar6;
    }
    uVar13 = uVar13 + 1;
    pxVar8 = pxVar8 + 1;
  } while (uVar13 != 6);
  pxVar7 = pxVar15 + 0x36;
  uVar13 = 0;
  do {
    func_0x00011d4f81d0(uVar13 & 0xffffffff,*(xunknown4 *)pxVar7);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) {
      return uVar6;
    }
    uVar13 = uVar13 + 1;
    pxVar7 = (xunknown8 *)((int8)pxVar7 + 4);
  } while (uVar13 != 4);
  func_0x00011ca3663c(5);
  func_0x00011d4fbfe0((int8)pxVar15 + 0x2ac);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  func_0x00011d4fc350(pxVar15 + 0x80);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  pxVar8 = (xunknown4 *)((int8)pxVar15 + 0x444);
  iVar5 = 0;
  do {
    if (*(uint4 *)(*param_2 + 0xc) < 0x69780) {
      *pxVar8 = 1;
    }
    else {
      *pxVar8 = 0;
    }
    func_0x00011d4fc8b0(iVar5,pxVar8);
    uVar13 = func_0x00011da40050();
    if ((int4)uVar13 != 0) {
      return uVar13;
    }
    iVar5 = iVar5 + 1;
    pxVar8 = pxVar8 + 2;
  } while (iVar5 != 6);
  pxVar8 = (xunknown4 *)((int8)pxVar15 + 0x474);
  uVar13 = 0;
  do {
    func_0x00011d4fca50(uVar13 & 0xffffffff,*pxVar8);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) {
      return uVar6;
    }
    uVar13 = uVar13 + 1;
    pxVar8 = pxVar8 + 1;
  } while (uVar13 != 6);
  func_0x00011d4fcbe0(pxVar15 + 0x61);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  func_0x00011d4fccf0((int8)pxVar15 + 0x48c);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  func_0x00011d4fcf50((int8)pxVar15 + 0x4da);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  if (*(int4 *)(pxVar15 + 0x57) == 1) {
    *(uint4 *)(iRam000000011da47bf0 + 0x1a0) =
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xffffffe0 | *(uint4 *)((int8)pxVar15 + 0x50c) & 0x1f;
  }
  if (*(int4 *)((int8)pxVar15 + 700) == 1) {
    *(uint4 *)(iRam000000011da47bf0 + 0x1a0) =
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xffffe000 |
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xff | (*(uint4 *)(pxVar15 + 0xa2) & 0x1f) << 8;
  }
  if (*(int4 *)(pxVar15 + 0x58) == 1) {
    *(uint4 *)(iRam000000011da47bf0 + 0x1a0) =
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xffe00000 |
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xffff | (*(uint4 *)((int8)pxVar15 + 0x514) & 0x1f) << 0x10;
  }
  if (*(int4 *)((int8)pxVar15 + 0x2c4) == 1) {
    *(uint4 *)(iRam000000011da47bf0 + 0x1a0) =
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xe0000000 |
         *(uint4 *)(iRam000000011da47bf0 + 0x1a0) & 0xffffff | (*(uint4 *)(pxVar15 + 0xa3) & 0x1f) << 0x18;
  }
  if (*(int4 *)(pxVar15 + 0x59) == 1) {
    *(uint4 *)(iRam000000011da47bf0 + 0x1a4) =
         *(uint4 *)(iRam000000011da47bf0 + 0x1a4) & 0xffffffe0 | *(uint4 *)((int8)pxVar15 + 0x51c) & 0x1f;
  }
  if (*(int4 *)((int8)pxVar15 + 0x2cc) == 1) {
    *(uint4 *)(iRam000000011da47bf0 + 0x1a4) =
         *(uint4 *)(iRam000000011da47bf0 + 0x1a4) & 0xffffe000 |
         *(uint4 *)(iRam000000011da47bf0 + 0x1a4) & 0xff | (*(uint4 *)(pxVar15 + 0xa4) & 0x1f) << 8;
  }
  func_0x00011d4fc220(pxVar15 + 0x5a);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  func_0x00011d4fc0f0(pxVar15 + 0x57);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  pxVar7 = pxVar15 + 0x20;
  iVar5 = 0;
  do {
    func_0x00011d4f7cf0(iVar5,pxVar7);
    uVar13 = func_0x00011da40050();
    if ((int4)uVar13 != 0) {
      return uVar13;
    }
    iVar5 = iVar5 + 1;
    pxVar7 = pxVar7 + 1;
  } while (iVar5 != 4);
  pxVar8 = (xunknown4 *)((int8)pxVar15 + 0x414);
  uVar13 = 0;
  do {
    func_0x00011d4fc590(uVar13 & 0xffffffff,*pxVar8);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) {
      return uVar6;
    }
    uVar13 = uVar13 + 1;
    pxVar8 = pxVar8 + 1;
  } while (uVar13 != 6);
  pxVar7 = pxVar15 + 0x34;
  uVar13 = 0;
  do {
    func_0x00011d4f8040(uVar13 & 0xffffffff,*(xunknown4 *)pxVar7);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) {
      return uVar6;
    }
    uVar13 = uVar13 + 1;
    pxVar7 = (xunknown8 *)((int8)pxVar7 + 4);
  } while (uVar13 != 4);
  func_0x00011ca3663c(100);
  func_0x00011d4fce40(pxVar15 + 0x73);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  pxVar7 = (xunknown8 *)(param_3 + 0x68);
  uVar13 = 0;
  do {
    func_0x00011d4f8360(uVar13 & 0xffffffff,*pxVar7);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) {
      return uVar6;
    }
    uVar13 = uVar13 + 1;
    pxVar7 = pxVar7 + 1;
  } while (uVar13 != 4);
  func_0x00011d4fbd10((int8)pxVar15 + 0x1fc);
  uVar13 = func_0x00011da40050();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  uVar13 = func_0x00011da44fc0();
  if ((int4)uVar13 != 0) {
    return uVar13;
  }
  func_0x00011da41230();
  func_0x00011da414c0();
  uVar13 = 0;
  while( true ) {
    uVar1 = (uint4)uVar13 & 0xffff;
    xStack_20 = pxVar14[-4];
    xStack_18 = pxVar14[-3];
    xStack_10 = pxVar14[-2];
    xStack_8 = pxVar14[-1];
    if (param_2 == (int8 *)0x0) {
      func_0x00011d4f8620(uVar13 & 0xffffffff,&xStack_20);
      uVar6 = func_0x00011da40050();
      if ((int4)uVar6 != 0) {
        return uVar6;
      }
      xStack_20 = *pxVar14;
      xStack_18 = pxVar14[1];
      xStack_10 = pxVar14[2];
      xStack_8 = pxVar14[3];
    }
    else {
      func_0x00011da437d0(param_2,uVar1,&xStack_20);
      func_0x00011d4f8620(uVar13 & 0xffffffff,&xStack_20);
      uVar6 = func_0x00011da40050();
      if ((int4)uVar6 != 0) {
        return uVar6;
      }
      xStack_20 = *pxVar14;
      xStack_18 = pxVar14[1];
      xStack_10 = pxVar14[2];
      xStack_8 = pxVar14[3];
      func_0x00011da437d0(param_2,uVar1,&xStack_20);
    }
    func_0x00011d4f8620(uVar13 & 0xffffffff,&xStack_20);
    uVar6 = func_0x00011da40050();
    if ((int4)uVar6 != 0) break;
    uVar13 = uVar13 + 1;
    pxVar14 = pxVar14 + 8;
    if (uVar13 == 4) {
      xStack_20 = 0;
      xStack_18 = 0;
      func_0x00011d4fa1c0(&xStack_20);
      uVar13 = func_0x00011da40050();
      if ((int4)uVar13 != 0) {
        return uVar13;
      }
      pxVar14 = pxVar15 + 0x24;
      uVar13 = 0;
      pxVar7 = pxVar14;
      do {
        iVar5 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + 0x16));
        if (iVar5 == 1) {
          xStack_20 = CONCAT44(xStack_20._4_4_,*(xunknown4 *)pxVar15);
          func_0x00011d4f8e80(uVar13 & 0xffffffff,&xStack_20);
          uVar6 = func_0x00011da40050();
          if ((int4)uVar6 != 0) {
            return uVar6;
          }
        }
        iVar5 = func_0x00011da46f60(pxVar7,*(xunknown1 *)((int8)pxVar15 + 0x36));
        if (iVar5 == 1) {
          xStack_20 = CONCAT44(xStack_20._4_4_,*(xunknown4 *)(pxVar15 + 4));
          func_0x00011d4f8e80(uVar13 & 0xffffffff,&xStack_20);
          uVar6 = func_0x00011da40050();
          if ((int4)uVar6 != 0) {
            return uVar6;
          }
        }
        uVar13 = uVar13 + 1;
        pxVar15 = pxVar15 + 8;
        pxVar7 = pxVar7 + 4;
      } while (uVar13 != 4);
      iVar5 = 0;
      do {
        func_0x00011d4f7e80(iVar5,pxVar14);
        uVar13 = func_0x00011da40050();
        if ((int4)uVar13 != 0) {
          return uVar13;
        }
        iVar5 = iVar5 + 1;
        pxVar14 = pxVar14 + 4;
      } while (iVar5 != 4);
      return uVar13;
    }
  }
  return uVar6;
}
