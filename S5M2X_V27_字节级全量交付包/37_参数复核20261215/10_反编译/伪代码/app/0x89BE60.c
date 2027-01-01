
void F_89BE60(int8 param_1,xunknown8 param_2,xunknown4 param_3,xunknown1 *param_4)

{
  char cVar1;
  char cVar2;
  int4 iVar3;
  xunknown4 xVar4;
  uint4 uVar5;
  xunknown1 *pxVar6;
  xunknown1 *pxVar7;
  uint4 uVar8;
  
  cVar1 = func_0x00011d272180(*(xunknown8 *)(param_1 + 200));
  cVar2 = func_0x00011d272360(*(xunknown8 *)(param_1 + 200));
  iVar3 = func_0x00011d272cf0(*(xunknown8 *)(param_1 + 200));
  if (cVar2 == '\0' || iVar3 != 0xc) {
    uVar8 = 0;
  }
  else {
    uVar8 = (uint4)(*pcRam000000011d2d20d0 != '\x01');
  }
  cVar2 = func_0x00011d2d1470(cVar1,*(xunknown4 *)(*(int8 *)(param_1 + 0x80) + 8),param_2,
                              *(xunknown8 *)(param_1 + 0x1b0),*(xunknown8 *)(param_1 + 200));
  if (cVar1 == '\0') {
    *param_4 = 0;
    *(uint4 *)(param_4 + 0x1c) = uVar8;
    *(uint4 *)(param_4 + 0x20) = (uint4)*(uint1 *)(param_1 + 0x1a);
    param_4[0x24] = *(xunknown1 *)(param_1 + 0x31);
    *(uint4 *)(param_4 + 0x28) = (uint4)(cVar2 != '\0') << 1;
    *(xunknown4 *)(param_4 + 0x2c) = 6;
    xVar4 = func_0x00011d302aa0(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 4));
    param_4[0x34] = 0;
    *(xunknown4 *)(param_4 + 0x30) = xVar4;
    xVar4 = func_0x00011d302b00(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 8));
    *(xunknown4 *)(param_4 + 0x38) = xVar4;
    *(xunknown4 *)(param_4 + 0x3c) = param_3;
    *(uint4 *)(param_4 + 0x40) = uVar8;
    *(uint4 *)(param_4 + 0x44) = (uint4)*(uint1 *)(param_1 + 0x1a);
  }
  else {
    *param_4 = *(xunknown1 *)(param_1 + 0x31);
    *(uint4 *)(param_4 + 4) = (uint4)(cVar2 != '\0') << 1;
    *(xunknown4 *)(param_4 + 8) = 0;
    xVar4 = func_0x00011d302aa0(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 4));
    param_4[0x10] = 0;
    *(xunknown4 *)(param_4 + 0xc) = xVar4;
    xVar4 = func_0x00011d302b00(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 8));
    param_4[0x24] = 0;
    *(xunknown4 *)(param_4 + 0x14) = xVar4;
    *(xunknown4 *)(param_4 + 0x18) = param_3;
    *(xunknown4 *)(param_4 + 0x1c) = 1;
    *(xunknown4 *)(param_4 + 0x20) = 0;
    *(xunknown4 *)(param_4 + 0x40) = 1;
    *(xunknown4 *)(param_4 + 0x44) = 0;
  }
  param_4[0x48] = *(xunknown1 *)(param_1 + 0x32);
  *(uint4 *)(param_4 + 0x4c) = (uint4)(cVar2 != '\0') << 1;
  *(xunknown4 *)(param_4 + 0x50) = 10;
  xVar4 = func_0x00011d302b20(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 0x10));
  *(xunknown4 *)(param_4 + 0x54) = xVar4;
  xVar4 = func_0x00011d302b50(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 0xc));
  *(xunknown4 *)(param_4 + 0x58) = xVar4;
  xVar4 = func_0x00011d302b60(*(xunknown4 *)(*(int8 *)(param_1 + 0x68) + 0x14));
  *(xunknown4 *)(param_4 + 0x5c) = xVar4;
  uVar5 = 1;
  if (cVar1 == '\0') {
    uVar5 = *(uint1 *)(param_1 + 0x1a) | uVar8;
  }
  *(uint4 *)(param_4 + 0x60) = uVar5;
  *(xunknown4 *)(param_4 + 100) = 0;
  param_4[0x68] = 0;
  *(xunknown4 *)(param_4 + 0x6c) = 0;
  *(xunknown4 *)(param_4 + 0x70) = 10;
  *(uint4 *)(param_4 + 0x80) = uVar8;
  *(xunknown4 *)(param_4 + 0x84) = 0;
  param_4[0x98] = *(xunknown1 *)(param_1 + 0x34);
  *(xunknown4 *)(param_4 + 0x9c) = 0;
  *(xunknown4 *)(param_4 + 0xa0) = 0;
  param_4[0xa4] = *(xunknown1 *)(param_1 + 0x36);
  param_4[0xa8] = *(xunknown1 *)(param_1 + 0x37);
  *(xunknown4 *)(param_4 + 0xb0) = 0;
  *(xunknown4 *)(param_4 + 0xb4) = 0;
  param_4[0xb8] = *(xunknown1 *)(param_1 + 0x38);
  param_4[0xb9] = *(xunknown1 *)(param_1 + 0x39);
  param_4[0xba] = *(xunknown1 *)(param_1 + 0x3a);
  param_4[0xbb] = *(xunknown1 *)(param_1 + 0x3b);
  pxVar6 = param_4 + 0xbc;
  pxVar7 = (xunknown1 *)(param_1 + 0x3c);
  do {
    *pxVar6 = *pxVar7;
    *(xunknown4 *)(pxVar6 + 4) = 0;
    *(xunknown4 *)(pxVar6 + 8) = 0;
    pxVar6 = pxVar6 + 0xc;
    pxVar7 = pxVar7 + 1;
  } while (pxVar6 != param_4 + 0xec);
  param_4[0xec] = *(xunknown1 *)(param_1 + 0x40);
  param_4[0xf4] = *(xunknown1 *)(param_1 + 0x41);
  param_4[0xfc] = *(xunknown1 *)(param_1 + 0x42);
  param_4[0x104] = *(xunknown1 *)(param_1 + 0x43);
  param_4[0x105] = *(xunknown1 *)(param_1 + 0x44);
  return;
}
