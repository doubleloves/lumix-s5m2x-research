
xunknown8 F_B32600(int8 param_1,uint8 param_2,uint4 param_3,xunknown4 param_4)

{
  int8 iVar1;
  int8 iVar2;
  xunknown8 xVar3;
  
  iVar1 = param_1 + 0x58;
  func_0x00011d56c6b0(iVar1);
  iVar2 = *(int8 *)(*(int8 *)(param_1 + 8) + (param_2 & 0xffffffff) * 8 + 0x110);
  if (iVar2 == 0) {
    func_0x00011d56c6d0(iVar1);
    xVar3 = 0xfffffff8;
  }
  else {
    *(xunknown4 *)(iVar2 + (uint8)param_3) = param_4;
    func_0x00011d56c6d0(iVar1);
    xVar3 = 0;
  }
  return xVar3;
}
