
void F_82CB60(int8 param_1,uint4 param_2,xunknown8 *param_3,xunknown8 *param_4)

{
  xunknown8 xVar1;
  
  xVar1 = xRam000000011d262c08;
  func_0x00011d3c1440(*(uint4 *)((int8)param_3 + 0x1c) == (param_2 & 0xffff),xRam000000011d262c08,100);
  func_0x00011d3c1440(param_3[1] != 0,xVar1,0x65);
  *param_4 = *param_3;
  param_4[1] = param_3[1];
  param_4[2] = param_3[2];
  param_4[3] = param_3[3];
  param_4[1] = *(xunknown8 *)(param_1 + (uint8)*(uint4 *)(param_3 + 3) * 0x10 + 8);
  param_4[2] = *(xunknown8 *)(param_1 + (uint8)(*(int4 *)(param_3 + 3) + 1) * 0x10 + 8);
  return;
}
