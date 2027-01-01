
void F_8CEAA0(xunknown8 param_1,xunknown1 param_2,xunknown1 param_3,xunknown4 *param_4)

{
  xunknown4 xVar1;
  int8 iVar2;
  
  iVar2 = func_0x00011cf1cfd0();
  xVar1 = func_0x00011d272cf0(param_1);
  *param_4 = xVar1;
  func_0x00011d274c90(param_1,param_4 + 2);
  func_0x00011d272d50(param_1,param_4 + 5,param_4 + 4);
  *(int8 *)(param_4 + 6) = iVar2 + 0x38;
  func_0x00011cf208f0(param_4 + 8,param_1);
  xVar1 = func_0x00011cf215c0(param_3);
  param_4[0x18] = xVar1;
  *(xunknown2 *)(param_4 + 0x19) = *(xunknown2 *)(iVar2 + 0x32);
  *(xunknown1 *)(param_4 + 0x1b) = param_2;
  param_4[0x1a] = 0;
  *(xunknown2 *)((int8)param_4 + 0x6e) = *(xunknown2 *)(iVar2 + 0x4a);
  *(xunknown2 *)(param_4 + 0x1c) = *(xunknown2 *)(iVar2 + 0x16);
  *(xunknown1 *)((int8)param_4 + 0x72) = *(xunknown1 *)(iVar2 + 0x7c);
  *(xunknown1 *)((int8)param_4 + 0x73) = *(xunknown1 *)(iVar2 + 0x9a);
  *(xunknown2 *)(param_4 + 0x1d) = *(xunknown2 *)(iVar2 + 0x9c);
  return;
}
