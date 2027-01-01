
xunknown8 F_1355B0(int8 param_1,int8 param_2)

{
  xunknown8 *pxVar1;
  uint4 uVar2;
  int4 iVar3;
  uint4 uVar4;
  xunknown8 *pxVar5;
  xunknown8 *pxVar6;
  int8 iVar7;
  xunknown8 xVar8;
  int8 *piVar9;
  uint4 uVar10;
  
  if (*(int4 *)(param_1 + 0x72c) == 0) {
    *(xunknown8 *)(param_1 + 0x890) = 0;
    iVar7 = func_0x00011f555440();
    if (iVar7 != 0) {
      func_0x00011f555470(iVar7,3,param_2,0x11f54cb60,param_1);
      return 0;
    }
  }
  else {
    piVar9 = (int8 *)(param_1 + 0x5e8);
    uVar10 = 0;
    do {
      uVar2 = *(uint4 *)(param_1 + 0x704);
      uVar4 = 0;
      if (uVar2 != 0) {
        uVar4 = (uVar2 + 0x1f) / uVar2;
      }
      *(uint4 *)(param_1 + 0x6f8) = uVar4;
      pxVar5 = (xunknown8 *)func_0x00011f58b1a0(0x1d58,0x11ecabee8);
      if (pxVar5 == (xunknown8 *)0x0) {
        xVar8 = 0x27c;
        *(xunknown8 *)(param_1 + (uint8)uVar10 * 8 + 0x5e8) = 0;
code_r0x00011f54b914:
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f938340,xVar8);
        return 1;
      }
      func_0x00011f58b0e0();
      *(xunknown4 *)(pxVar5 + 1) = 0;
      *pxVar5 = 0x11f9b75c0;
      *(xunknown1 *)((int8)pxVar5 + 0xd) = 0;
      pxVar5[3] = 0;
      pxVar5[2] = 0;
      pxVar5[5] = 0;
      pxVar5[4] = 0;
      func_0x00011f41611c(pxVar5 + 6,0,8);
      func_0x00011f41611c(pxVar5 + 7,0,0x18);
      func_0x00011f41611c(pxVar5 + 10,0,0xc);
      *pxVar5 = 0x11f9b75f8;
      *(xunknown4 *)(pxVar5 + 1) = 0;
      *(xunknown1 *)((int8)pxVar5 + 0xc) = 0;
      *(xunknown1 *)((int8)pxVar5 + 0xd) = 0;
      pxVar5[3] = 0;
      pxVar5[2] = 0;
      pxVar5[5] = 0;
      pxVar5[4] = 0;
      func_0x00011f41611c(pxVar5 + 6,0,8);
      func_0x00011f41611c(pxVar5 + 7,0,0x18);
      func_0x00011f41611c(pxVar5 + 10,0,0xc);
      func_0x00011f41611c((int8)pxVar5 + 0x5c,0,0x18);
      func_0x00011f41611c(pxVar5 + 0xf,0,0xf0);
      func_0x00011f41611c(pxVar5 + 0x2d,0,0x18);
      func_0x00011f41611c(pxVar5 + 0x30,0,0x15f0);
      iVar3 = *(int4 *)(pxVar5 + 1);
      if (iVar3 != 0) {
        pxVar6 = pxVar5 + 0x2ef;
        do {
          *(xunknown2 *)pxVar6 = 0xffff;
          pxVar1 = pxVar6 + 2;
          *(xunknown1 *)((int8)pxVar6 + 2) = 0xff;
          *(xunknown1 *)((int8)pxVar6 + 3) = 0xff;
          *(xunknown1 *)((int8)pxVar6 + 4) = 0xff;
          *(xunknown1 *)((int8)pxVar6 + 5) = 0xff;
          *(xunknown1 *)((int8)pxVar6 + 6) = 0xff;
          pxVar6 = pxVar1;
        } while (pxVar5 + (uint8)(iVar3 - 1) * 2 + 0x2f1 != pxVar1);
      }
      pxVar6 = pxVar5 + 0x2fa;
      func_0x00011f41611c(pxVar6,0,0xc0);
      func_0x00011f41611c(pxVar5 + 0x312,0,0xd8);
      func_0x00011f41611c(pxVar5 + 0x32d,0,0x3f0);
      pxVar1 = pxVar5 + 0x2ee;
      pxVar5[0x4f] = pxVar1;
      pxVar5[0x139] = pxVar1;
      pxVar5[0x223] = pxVar1;
      *(xunknown1 *)((int8)pxVar5 + 0xc) = 0;
      pxVar5[2] = (int8)pxVar5 + 0x5c;
      pxVar5[3] = pxVar5 + 0x2d;
      pxVar5[5] = pxVar5 + 0xf;
      *(xunknown4 *)(pxVar5 + 1) = 1;
      pxVar5[7] = pxVar5 + 0x30;
      pxVar5[8] = pxVar5 + 0x11a;
      pxVar5[9] = pxVar5 + 0x204;
      pxVar5[0x52] = pxVar6;
      pxVar5[0x13c] = pxVar6;
      pxVar5[0x226] = pxVar6;
      pxVar5[0x2fc] = pxVar5 + 0x312;
      pxVar5[0x2fd] = pxVar5 + 0x32d;
      *piVar9 = (int8)pxVar5;
      pxVar5 = (xunknown8 *)func_0x00011f58b1a0(0x340,0x11ecabee8);
      if (pxVar5 != (xunknown8 *)0x0) {
        func_0x00011f58b0e0();
        pxVar5[1] = 0;
        *pxVar5 = 0x11f9b7958;
        func_0x00011f41611c(pxVar5 + 2,0,0x330);
        pxVar5[1] = pxVar5 + 2;
      }
      *(xunknown8 **)(*piVar9 + 0x20) = pxVar5;
      if (*(int8 *)(*piVar9 + 0x20) == 0) {
        xVar8 = 0x27e;
        goto code_r0x00011f54b914;
      }
      uVar10 = uVar10 + 1;
      piVar9 = piVar9 + 1;
    } while (uVar10 != 9);
    *(uint8 *)(param_1 + 0x890) = (uint8)*(uint4 *)(param_2 + 0x440);
    iVar7 = func_0x00011f555440();
    if (iVar7 != 0) {
      func_0x00011f555470(iVar7,2,param_2,0x11f54c930,param_1);
      func_0x00011f555470(iVar7,3,param_2,0x11f54cb60,param_1);
      return 0;
    }
  }
  return 3;
}
