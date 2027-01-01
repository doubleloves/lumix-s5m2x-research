
void F_8AF4B0(xunknown8 param_1,xunknown4 *param_2,xunknown1 *param_3)

{
  xunknown1 xVar1;
  xunknown4 xVar2;
  xunknown1 xStack_21;
  xunknown1 xStack_20;
  xunknown1 xStack_1d;
  uint2 uStack_1c;
  uint2 uStack_1a;
  uint2 uStack_18;
  uint2 uStack_16;
  uint2 uStack_12;
  uint2 uStack_10;
  uint2 uStack_e;
  uint2 uStack_c;
  uint2 uStack_a;
  uint2 uStack_8;
  uint2 uStack_4;
  uint2 uStack_2;
  
  func_0x00011d3ae2c0(param_1,&xStack_21);
  *param_3 = xStack_1d;
  param_3[1] = xStack_21;
  param_3[2] = xStack_20;
  func_0x00011d3ae300(param_1,&uStack_1c,&uStack_e);
  *(uint4 *)(param_3 + 4) = (uint4)uStack_1c;
  *(uint4 *)(param_3 + 8) = (uint4)uStack_1a;
  *(uint4 *)(param_3 + 0xc) = (uint4)uStack_18;
  *(uint4 *)(param_3 + 0x10) = (uint4)uStack_16;
  *(uint4 *)(param_3 + 0x14) = (uint4)uStack_12;
  *(uint4 *)(param_3 + 0x18) = (uint4)uStack_10;
  *(uint4 *)(param_3 + 0x20) = (uint4)uStack_e;
  *(uint4 *)(param_3 + 0x24) = (uint4)uStack_c;
  *(uint4 *)(param_3 + 0x28) = (uint4)uStack_a;
  *(uint4 *)(param_3 + 0x2c) = (uint4)uStack_8;
  *(uint4 *)(param_3 + 0x30) = (uint4)uStack_4;
  *(uint4 *)(param_3 + 0x34) = (uint4)uStack_2;
  xVar1 = func_0x00011cdb1d20();
  param_3[0x3c] = xVar1;
  xVar2 = func_0x00011cdb1d40();
  *(xunknown4 *)(param_3 + 0x40) = xVar2;
  xVar1 = func_0x00011cdb1d30();
  param_3[0x44] = xVar1;
  xVar2 = func_0x00011cdb1d70();
  *(xunknown4 *)(param_3 + 0x48) = xVar2;
  *(xunknown4 *)(param_3 + 0x4c) = *param_2;
  *(xunknown4 *)(param_3 + 0x50) = param_2[1];
  *(xunknown4 *)(param_3 + 0x54) = param_2[2];
  *(xunknown4 *)(param_3 + 0x58) = param_2[3];
  return;
}
