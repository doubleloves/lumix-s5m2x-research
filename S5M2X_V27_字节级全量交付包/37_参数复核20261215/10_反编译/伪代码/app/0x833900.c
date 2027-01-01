
xunknown8 F_833900(xunknown2 *param_1,uint2 param_2,xunknown4 param_3,xunknown8 param_4,xunknown8 param_5,
                  xunknown8 param_6,xunknown1 param_7,char param_8,uint1 param_9,xunknown2 param_10)

{
  xunknown2 *pxVar1;
  int4 iVar2;
  xunknown4 xVar3;
  xunknown2 xVar4;
  xunknown2 xVar5;
  int8 iVar6;
  int8 iVar7;
  uint4 uVar8;
  xunknown8 xVar9;
  
  uVar8 = (uint4)param_2;
  if (param_2 != 0) {
    if ((uVar8 - 1 & 0xffff) < 8) {
      func_0x00011ca370a4(param_1,iRam000000011d269da0 + (int4)((uVar8 - 1) * 0x400),0x400);
      return 0x400;
    }
    if ((uVar8 - 9 & 0xffff) < 0x20) {
      func_0x00011ca370a4(param_1,iRam000000011d269da8 + (int4)((uVar8 - 9) * 0x400),0x400);
      return 0x400;
    }
    xVar9 = 0;
    if ((uVar8 - 0x29 & 0xffff) < 4) {
      func_0x00011ca370a4(param_1,iRam000000011d269db0 + (int4)((uVar8 - 0x29) * 0x400),0x400);
      xVar9 = 0x400;
    }
    return xVar9;
  }
  xVar4 = *(xunknown2 *)(iRam000000011d269d30 + 0xa8);
  xVar5 = *(xunknown2 *)(iRam000000011d269d30 + 0xaa);
  func_0x00011ca3625c(param_1,0,0x400);
  *param_1 = 0xb400;
  param_1[4] = (int2)((uint8)param_6 >> 0x20);
  param_1[5] = (int2)param_4;
  param_1[6] = (int2)((uint8)param_4 >> 0x20);
  iVar6 = iRam000000011d269d38;
  pxVar1 = param_1 + 7;
  param_1[1] = (int2)param_5;
  param_1[2] = (int2)((uint8)param_5 >> 0x20);
  param_1[3] = (int2)param_6;
  iVar2 = *(int4 *)(*(int8 *)(iVar6 + 0x240) + 8);
  if (iVar2 == 1) {
    func_0x00011ca37374(pxVar1,xRam000000011d269d48);
  }
  else if (iVar2 == 0) {
    func_0x00011ca37374(pxVar1,xRam000000011d269d50);
  }
  else if (iVar2 == 2) {
    func_0x00011ca37374(pxVar1,xRam000000011d269d58);
  }
  else if (iVar2 == 3) {
    func_0x00011ca37374(pxVar1,xRam000000011d269d40);
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d269d60,200);
    func_0x00011ca37374(pxVar1,xRam000000011d269d40);
  }
  pxVar1 = param_1 + 0x1c;
  iVar2 = **(int4 **)(iRam000000011d269d38 + 0x240);
  if (iVar2 == 1) {
    func_0x00011ca37374(pxVar1,xRam000000011d269d48);
    goto code_r0x00011d269a54;
  }
  if (iVar2 != 0) {
    if (iVar2 == 2) {
      func_0x00011ca37374(pxVar1,xRam000000011d269d50);
      goto code_r0x00011d269a54;
    }
    if (iVar2 == 3) {
      func_0x00011ca37374(pxVar1,xRam000000011d269d58);
      goto code_r0x00011d269a54;
    }
    func_0x00011d3c1440(0,xRam000000011d269d60,0xd4);
  }
  func_0x00011ca37374(pxVar1,xRam000000011d269d40);
code_r0x00011d269a54:
  iVar7 = iRam000000011d269d38;
  *(bool *)((int8)param_1 + 0x13) = *(char *)(iRam000000011d269d38 + 0x138) == '\x01';
  *(xunknown1 *)(param_1 + 10) = param_7;
  *(char *)((int8)param_1 + 0x15) = (param_8 != '\0') + -0x7e;
  func_0x00011d3c1440(param_9 ^ 1,xRam000000011d269d60,0xdb);
  param_1[0xb] = 0x48;
  param_1[0xc] = 0x400;
  param_1[0xd] = 0xffff;
  param_1[0xe] = 0xffff;
  pxVar1 = pxRam000000011d269d68;
  param_1[0xf] = *pxRam000000011d269d68;
  param_1[0x10] = pxVar1[1];
  param_1[0x11] = pxVar1[2];
  param_1[0x12] = pxVar1[3];
  param_1[0x13] = 0xb400;
  *(xunknown1 *)(param_1 + 0x14) = 0x10;
  param_1[0x15] = xVar4;
  param_1[0x16] = xVar5;
  iVar6 = iRam000000011d269d30;
  param_1[0x19] = *(xunknown2 *)(iRam000000011d269d30 + 0x40);
  param_1[0x1a] = *(xunknown2 *)(iVar6 + 0x42);
  *(xunknown4 *)(param_1 + 0x20) = 0x3ff;
  *(xunknown4 *)(param_1 + 0x22) = 0xfff;
  func_0x00011ca37374(param_1 + 0x24,xRam000000011d269d70);
  func_0x00011ca37374(param_1 + 0x34,xRam000000011d269d78);
  func_0x00011ca37374(param_1 + 0x44,xRam000000011d269d80);
  func_0x00011ca370a4(param_1 + 0x54,xRam000000011d269d88,0x1a);
  func_0x00011ca37374(param_1 + 100,xRam000000011d269d90);
  func_0x00011ca37374(param_1 + 0x74,xRam000000011d269d98);
  param_1[0x84] = param_10;
  xVar3 = *(xunknown4 *)(iVar7 + 0x94);
  *(xunknown4 *)(param_1 + 0x86) = param_3;
  *(xunknown4 *)(param_1 + 0xf6) = xVar3;
  *(xunknown4 *)(param_1 + 0xf8) = *(xunknown4 *)(iVar7 + 0x130);
  param_1[0xfa] = *(xunknown2 *)(iVar7 + 0xa4);
  param_1[0xfb] = *(xunknown2 *)(iVar7 + 0xb4);
  param_1[0xfc] = *(xunknown2 *)(iVar7 + 0xbc);
  uVar8 = *(uint4 *)(iVar7 + 0x2f0);
  if (0xffff < uVar8) {
    uVar8 = 0xffff;
  }
  param_1[0xfd] = (int2)uVar8;
  *(xunknown4 *)(param_1 + 0xfe) = 0x2000000;
  func_0x00011ca370a4(param_1 + 0x100,iVar6);
  return 0x400;
}
