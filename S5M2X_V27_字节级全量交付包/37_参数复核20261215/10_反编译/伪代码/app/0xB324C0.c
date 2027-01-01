
xunknown8 F_B324C0(int8 param_1,int8 param_2,int8 param_3,int8 param_4)

{
  int8 iVar1;
  int8 iVar2;
  
  if ((param_2 == 0 || param_4 == 0) || param_3 == 0) {
    return 0xffffffff;
  }
  func_0x00011d56b2a0(param_1 + 0x50,0xffffffff);
  iVar1 = *(int8 *)(param_3 + 0x28);
  iVar2 = *(int8 *)(param_3 + 0x30);
  *(int8 *)(iVar1 + 0x30) = iVar2;
  *(int8 *)(iVar2 + 0x28) = iVar1;
  func_0x00011d56b300(param_1 + 0x50);
  func_0x00011d56c2c0(*(xunknown8 *)(param_3 + 0x10));
  func_0x00011d56b6f0(param_3);
  func_0x00011d56c510(param_1 + 0x54);
  return 0;
}
