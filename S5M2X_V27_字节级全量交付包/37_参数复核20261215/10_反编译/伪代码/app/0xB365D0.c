
uint4 F_B365D0(uint4 *param_1,uint4 param_2)

{
  uint4 uVar1;
  xunknown8 xVar2;
  xunknown4 xVar3;
  
  xVar2 = xRam000000011d56c628;
  xVar3 = func_0x00011ca363ac(xRam000000011d56c628);
  uVar1 = *param_1;
  *param_1 = uVar1 | param_2;
  func_0x00011ca379dc(xVar2);
  func_0x00011ca368cc(xVar3);
  return uVar1;
}
