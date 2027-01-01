
uint4 F_81D320(xunknown1 param_1,int8 param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  
  uVar1 = func_0x00011dad60d0(param_1,param_2 + 6);
  if (uVar1 != 0) {
    func_0x00011d3c1440(0,xRam000000011d253398,0x164);
  }
  uVar2 = func_0x00011dad61c0(param_1,param_2 + 0xc);
  if (uVar2 != 0) {
    func_0x00011d3c1440(0,xRam000000011d253398,0x16a);
  }
  return uVar1 | uVar2;
}
