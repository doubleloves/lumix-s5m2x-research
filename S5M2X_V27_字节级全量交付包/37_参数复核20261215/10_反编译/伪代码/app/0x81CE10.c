
uint4 F_81CE10(xunknown1 param_1,int8 param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  
  uVar1 = func_0x00011dad67a0(param_1);
  if (uVar1 != 0) {
    func_0x00011d3c1440(0,xRam000000011d252e80,0x226);
  }
  uVar2 = func_0x00011dadc390(param_1,param_2 + 0x8b6);
  if (uVar2 != 0) {
    func_0x00011d3c1440(0,xRam000000011d252e80,0x22c);
  }
  return uVar1 | uVar2;
}
