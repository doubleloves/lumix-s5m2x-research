
void F_1692A0(xunknown8 *param_1,xunknown4 *param_2)

{
  char cVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint8 uVar4;
  int8 iVar5;
  xunknown4 xVar6;
  int4 *piVar7;
  int4 iVar8;
  xunknown1 axStack_28 [4];
  xunknown1 xStack_24;
  xunknown1 xStack_17;
  int4 aiStack_14 [3];
  xunknown1 xStack_8;
  xunknown1 xStack_7;
  
  F_15B560();
  *param_1 = 0x11f9bc208;
  func_0x00011f596370(param_1 + 0x2c);
  *(xunknown4 *)(param_1 + 0x2e) = 0;
  *(xunknown4 *)((int8)param_1 + 0x174) = param_2[0x112];
  uVar3 = param_2[2];
  if ((uVar3 == 0) || ((xVar6 = 0, 2 < uVar3 && (xVar6 = 1, uVar3 != 3)))) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f944a98,0x9e0);
    xVar6 = 0;
  }
  *(xunknown4 *)(param_1 + 0x2f) = xVar6;
  xVar6 = 1;
  iVar8 = param_2[2];
  if (iVar8 != 2) {
    if ((iVar8 != 3) && (iVar8 != 1)) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f944ae8,0xa07);
    }
    xVar6 = 0;
  }
  *(xunknown4 *)((int8)param_1 + 0x17c) = xVar6;
  uVar2 = func_0x00011f57f220(param_1,param_2);
  *(uint4 *)(param_1 + 0x30) = uVar2;
  uVar3 = uVar2 * 2;
  if (*(int4 *)(param_1 + 0x2f) != 1) {
    uVar3 = uVar2;
  }
  if (3 < uVar3) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f944b28,0xa36);
    uVar3 = 0;
  }
  *(uint4 *)((int8)param_1 + 0x184) = uVar3;
  param_1[0x32] = 0;
  param_1[0x31] = 0;
  param_1[0x34] = 0;
  param_1[0x33] = 0;
  piVar7 = param_2 + 0xa7;
  param_1[0x36] = 0;
  param_1[0x35] = 0;
  param_1[0x38] = 0;
  param_1[0x37] = 0;
  param_1[0x39] = 0;
  *(xunknown4 *)(param_1 + 0x3a) = 0;
  param_1[0x3b] = 0;
  *(xunknown4 *)(param_1 + 0x3c) = 0;
  *(xunknown4 *)((int8)param_1 + 0x1e4) = *param_2;
  *(xunknown4 *)(param_1 + 0x3d) = param_2[1];
  *(xunknown4 *)((int8)param_1 + 0x1ec) = param_2[0x61];
  param_1[0x3e] = 0;
  param_1[0x3f] = 0;
  param_1[0x40] = 0;
  param_1[0x41] = 0;
  param_1[0x42] = 0;
  param_1[0x43] = 0;
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  param_1[0x46] = 0;
  param_1[0x47] = 0;
  param_1[0x48] = 0;
  param_1[0x49] = 0;
  param_1[0x4a] = 0;
  param_1[0x4b] = 0;
  param_1[0x4c] = 0;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  param_1[0x4f] = 0;
  param_1[0x50] = 0;
  param_1[0x51] = 0;
  param_1[0x52] = 0;
  param_1[0x53] = 0;
  *(xunknown4 *)(param_1 + 0x54) = 0;
  param_1[0x56] = 0;
  param_1[0x55] = 0;
  *(xunknown1 *)(param_1 + 0x57) = 0;
  *(xunknown1 *)((int8)param_1 + 0x2b9) = 0;
  *(xunknown1 *)((int8)param_1 + 0x2ba) = 0;
  *(xunknown1 *)((int8)param_1 + 699) = 0;
  *(xunknown1 *)((int8)param_1 + 700) = 0;
  *(xunknown1 *)((int8)param_1 + 0x2bd) = 0;
  *(xunknown1 *)((int8)param_1 + 0x2be) = 0;
  *(xunknown1 *)((int8)param_1 + 0x2bf) = 0;
  param_1[0x58] = 0;
  *(xunknown1 *)(param_1 + 0x59) = 0;
  param_1[0x5a] = 0;
  param_1[0x5b] = 0;
  *(xunknown4 *)(param_1 + 0x5c) = 0;
  param_1[0x5e] = 0;
  param_1[0x5d] = 0;
  param_1[0x5f] = 0;
  param_1[0x60] = 0;
  *(xunknown1 *)(param_1 + 0x61) = 0;
  *(xunknown8 *)((int8)param_1 + 0x314) = 0;
  *(xunknown8 *)((int8)param_1 + 0x30c) = 0;
  param_1[100] = 0x11f7e5b40;
  param_1[0x65] = 0;
  *(xunknown1 *)(param_1 + 0x66) = 0;
  *(xunknown4 *)((int8)param_1 + 0x334) = 0;
  func_0x00011f56fff0(param_1 + 0x67);
  param_1[0x67] = 0x11f9bc178;
  func_0x00011f56fff0(param_1 + 0x6d);
  param_1[0x6d] = 0x11f9bc1d0;
  func_0x00011f41611c(param_1 + 0x34,0,0x18);
  func_0x00011f41611c(param_1 + 0x3f,0,0x48);
  func_0x00011f41611c(param_1 + 0x48,0,0x60);
  func_0x00011f41611c(param_1 + 0x54,0,0x18);
  func_0x00011f41611c(param_1 + 0x59,0,0x18);
  func_0x00011f41611c(param_1 + 0x62,0,8);
  func_0x00011f41611c(axStack_28,0,0x24);
  iVar8 = param_2[0xaa];
  xStack_8 = 0;
  axStack_28[(int4)param_2[0xa7]] = 1;
  axStack_28[iVar8] = 1;
  do {
    iVar8 = *piVar7;
    if (iVar8 != 0) {
      axStack_28[iVar8] = 1;
      cVar1 = func_0x00011f56f0e0(iVar8);
      if ((cVar1 == '\0') && (cVar1 = func_0x00011f56f0f0(*piVar7), cVar1 == '\0')) {
        iVar8 = 0;
        cVar1 = func_0x00011f56f110(*piVar7);
        if (cVar1 != '\0') goto code_r0x00011f57f548;
      }
      else {
code_r0x00011f57f548:
        iVar8 = piVar7[2];
      }
      uVar4 = func_0x00011f56f160(*piVar7);
      aiStack_14[uVar4 & 0xffffffff] = iVar8;
    }
    piVar7 = piVar7 + 3;
    if (param_2 + 0xb0 == piVar7) {
      if ((param_2[0x107] == 4) && (param_2[0x100] == 0 || param_2[0x100] == 6)) {
        xStack_24 = func_0x00011f8b3f20();
      }
      xStack_17 = *(xunknown1 *)(param_2 + 0xe5);
      xStack_7 = *(xunknown1 *)((int8)param_2 + 0x395);
      iVar5 = func_0x00011f58b1a0(0x28,0x11ecabee8);
      if (iVar5 == 0) {
        param_1[0x31] = 0;
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f944b80,0x83);
        return;
      }
      func_0x00011f592e00(iVar5,axStack_28);
      param_1[0x31] = iVar5;
      return;
    }
  } while( true );
}
