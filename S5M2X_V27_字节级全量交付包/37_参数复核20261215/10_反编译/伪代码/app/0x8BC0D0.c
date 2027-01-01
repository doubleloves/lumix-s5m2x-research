
void F_8BC0D0(xunknown1 *param_1)

{
  xunknown8 *pxVar1;
  uint4 uVar2;
  xunknown8 xVar3;
  xunknown8 *pxVar4;
  xunknown8 xVar5;
  xunknown8 *pxVar6;
  xunknown8 *pxVar7;
  int8 iVar8;
  int8 iVar9;
  xunknown8 xStack_270;
  xunknown8 xStack_268;
  xunknown4 xStack_260;
  xunknown1 xStack_25c;
  xunknown8 axStack_258 [16];
  xunknown8 axStack_1d8 [16];
  xunknown8 xStack_158;
  xunknown8 axStack_150 [4];
  xunknown1 axStack_130 [96];
  xunknown8 xStack_d0;
  xunknown4 xStack_c8;
  xunknown1 axStack_c0 [192];
  
  uVar2 = *(uint4 *)(param_1 + 0x194);
  if (4 < uVar2) {
    return;
  }
  func_0x00011d2d6fd0();
  *piRam000000011d2f2300 = *piRam000000011d2f2300 + 1;
  func_0x00011d2d6ff0();
  xVar3 = func_0x00011d336410();
  iVar8 = iRam000000011d2f2308;
  iVar9 = iRam000000011d2f2308 + (uint8)uVar2 * 0xe2b0;
  pxVar4 = (xunknown8 *)func_0x00011d2d71a0(*(xunknown4 *)(param_1 + 0x194));
  *pxVar4 = 0;
  pxVar4[1] = 0;
  pxVar4[2] = 0;
  pxVar4[3] = 0;
  pxVar4[4] = 0;
  pxVar4[5] = 0;
  pxVar4[6] = 0;
  pxVar4[7] = 0;
  pxVar4[8] = 0;
  pxVar4[9] = 0;
  func_0x00011ca3625c(iVar8 + (uint8)uVar2 * 0xe2b0,0);
  xStack_270 = 0;
  xStack_268 = 0;
  xVar5 = func_0x00011d14a800();
  func_0x00011d2d71c0(xVar5,pxVar4 + 2);
  func_0x00011ca3625c(&xStack_260,0,0x260);
  pxVar7 = (xunknown8 *)(param_1 + 0x90);
  pxVar6 = axStack_1d8;
  iVar8 = 0;
  do {
    pxVar6[-0x10] = pxVar7[-0x10];
    pxVar6[-0xf] = pxVar7[-0xf];
    pxVar6[-0xe] = pxVar7[-0xe];
    pxVar6[-0xd] = pxVar7[-0xd];
    *pxVar6 = *pxVar7;
    pxVar6[1] = pxVar7[1];
    pxVar6[2] = pxVar7[2];
    pxVar1 = pxVar7 + 3;
    pxVar7 = pxVar7 + 4;
    pxVar6[3] = *pxVar1;
    *(xunknown8 *)((int8)&xStack_260 + iVar8 + 0x110) = *(xunknown8 *)(param_1 + iVar8 + 0x118);
    pxVar6 = pxVar6 + 4;
    iVar8 = iVar8 + 8;
  } while (iVar8 != 0x20);
  xStack_158 = *(xunknown8 *)(param_1 + 0x110);
  xStack_d0 = pxVar4[3];
  xStack_c8 = *(xunknown4 *)(pxVar4 + 4);
  func_0x00011ca370a4(axStack_130,param_1 + 0x138,0x5c);
  func_0x00011ca370a4(axStack_c0,param_1 + 0x1c0,0xa8);
  xStack_260 = func_0x00011d2d7050();
  xStack_25c = *param_1;
  *(xunknown4 *)pxVar4 = *(xunknown4 *)(param_1 + 4);
  pxVar4[1] = xVar3;
  pxVar4[8] = *(xunknown8 *)(param_1 + 0x198);
  pxVar4[9] = *(xunknown8 *)(param_1 + 0x1a0);
  func_0x00011d2d7140(pxVar4,&xStack_270);
  func_0x00011d2d7160(&xStack_260,iVar9,&xStack_270);
  func_0x00011d300cd0(xVar3,1,0);
  func_0x00011d3364c0(xVar3);
  func_0x00011d300c00(param_1 + 0x1a8,0);
  func_0x00011d2d6fd0();
  *piRam000000011d2f2300 = *piRam000000011d2f2300 + -1;
  func_0x00011d2d6ff0();
  func_0x00011d2d6fd0();
  func_0x00011d337de0(*(xunknown8 *)(param_1 + 0x1b8),param_1);
  func_0x00011d2d6ff0();
  return;
}
