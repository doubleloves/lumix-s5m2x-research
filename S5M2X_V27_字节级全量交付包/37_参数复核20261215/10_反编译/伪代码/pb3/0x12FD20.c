
xunknown8 F_12FD20(int8 param_1)

{
  int4 iVar1;
  uint4 uVar2;
  xunknown8 *pxVar3;
  xunknown8 *pxVar4;
  xunknown8 *pxVar5;
  uint4 uVar6;
  xunknown8 *pxVar7;
  xunknown8 *pxVar8;
  xunknown8 *pxVar9;
  uint4 uVar10;
  xunknown8 *pxVar11;
  xunknown8 *pxVar12;
  uint4 uVar13;
  xunknown8 *pxVar14;
  
  uVar13 = *(uint4 *)(param_1 + 0x704);
  *(xunknown4 *)(param_1 + 0x6fc) = 0;
  uVar2 = 0;
  if (uVar13 != 0) {
    uVar2 = (uVar13 + 0x1f) / uVar13;
  }
  *(uint4 *)(param_1 + 0x6f8) = uVar2;
  if (uVar2 == 0) {
    return 0;
  }
  uVar13 = 0;
  pxVar14 = (xunknown8 *)(param_1 + 0x5e8);
  do {
    pxVar3 = (xunknown8 *)func_0x00011f58b1a0(0x1d58,0x11ecabee8);
    if (pxVar3 == (xunknown8 *)0x0) {
      *(xunknown8 *)(param_1 + (uint8)uVar13 * 8 + 0x5e8) = 0;
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9372f8,0x414);
      return 1;
    }
    pxVar12 = pxVar3 + 7;
    uVar2 = *(uint4 *)(param_1 + 0x704);
    func_0x00011f58b0e0();
    *pxVar3 = 0x11f9b75c0;
    *(xunknown4 *)(pxVar3 + 1) = 0;
    *(xunknown1 *)((int8)pxVar3 + 0xd) = 0;
    pxVar3[3] = 0;
    pxVar3[2] = 0;
    pxVar3[5] = 0;
    pxVar3[4] = 0;
    func_0x00011f41611c(pxVar3 + 6,0,8);
    func_0x00011f41611c(pxVar12,0,0x18);
    func_0x00011f41611c(pxVar3 + 10,0,0xc);
    *pxVar3 = 0x11f9b75f8;
    *(xunknown4 *)(pxVar3 + 1) = 0;
    *(xunknown1 *)((int8)pxVar3 + 0xc) = 0;
    *(xunknown1 *)((int8)pxVar3 + 0xd) = 0;
    pxVar3[3] = 0;
    pxVar3[2] = 0;
    pxVar3[5] = 0;
    pxVar3[4] = 0;
    func_0x00011f41611c(pxVar3 + 6,0,8);
    func_0x00011f41611c(pxVar12,0,0x18);
    func_0x00011f41611c(pxVar3 + 10,0,0xc);
    func_0x00011f41611c((int8)pxVar3 + 0x5c,0,0x18);
    func_0x00011f41611c(pxVar3 + 0xf,0,0xf0);
    pxVar11 = pxVar3 + 0x30;
    func_0x00011f41611c(pxVar3 + 0x2d,0,0x18);
    func_0x00011f41611c(pxVar11,0,0x15f0);
    iVar1 = *(int4 *)(pxVar3 + 1);
    if (iVar1 != 0) {
      pxVar4 = pxVar3 + 0x2ef;
      do {
        *(xunknown2 *)pxVar4 = 0xffff;
        pxVar9 = pxVar4 + 2;
        *(xunknown1 *)((int8)pxVar4 + 2) = 0xff;
        *(xunknown1 *)((int8)pxVar4 + 3) = 0xff;
        *(xunknown1 *)((int8)pxVar4 + 4) = 0xff;
        *(xunknown1 *)((int8)pxVar4 + 5) = 0xff;
        *(xunknown1 *)((int8)pxVar4 + 6) = 0xff;
        pxVar4 = pxVar9;
      } while (pxVar9 != pxVar3 + (uint8)(iVar1 - 1) * 2 + 0x2f1);
    }
    func_0x00011f41611c(pxVar3 + 0x2fa,0,0xc0);
    func_0x00011f41611c(pxVar3 + 0x312,0,0xd8);
    func_0x00011f41611c(pxVar3 + 0x32d,0,0x3f0);
    if (6 < uVar2) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9b7728,0x11f9370f8,0xf1);
    }
    pxVar3[2] = (int8)pxVar3 + 0x5c;
    pxVar3[3] = pxVar3 + 0x2d;
    uVar10 = uVar2;
    if (6 < uVar2) {
      uVar10 = 6;
    }
    *(uint4 *)(pxVar3 + 1) = uVar10;
    pxVar3[5] = pxVar3 + 0xf;
    do {
      *pxVar12 = pxVar11;
      if (uVar2 != 0) {
        pxVar4 = pxVar11 + 0x1f;
        uVar6 = 0;
        pxVar5 = pxVar3 + 0x2fa;
        pxVar7 = pxVar3 + 0x32d;
        pxVar8 = pxVar3 + 0x312;
        pxVar9 = pxVar3 + 0x2ee;
        do {
          *pxVar4 = pxVar9;
          uVar6 = uVar6 + 1;
          pxVar4[3] = pxVar5;
          pxVar5[2] = pxVar8;
          pxVar5[3] = pxVar7;
          pxVar9 = pxVar9 + 2;
          pxVar4 = pxVar4 + 0x27;
          pxVar5 = pxVar5 + 4;
          pxVar8 = (xunknown8 *)((int8)pxVar8 + 0x24);
          pxVar7 = pxVar7 + 0x15;
        } while (uVar6 < uVar10);
      }
      pxVar11 = pxVar11 + 0xea;
      pxVar12 = pxVar12 + 1;
    } while (pxVar11 != pxVar3 + 0x2ee);
    *(xunknown1 *)((int8)pxVar3 + 0xc) = 0;
    uVar13 = uVar13 + 1;
    *pxVar14 = pxVar3;
    pxVar14 = pxVar14 + 1;
  } while (uVar13 < *(uint4 *)(param_1 + 0x6f8));
  return 0;
}
