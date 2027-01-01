
uint4 F_81CE90(xunknown1 param_1,int8 param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  
  uVar1 = func_0x00011dae7470(param_1);
  if (uVar1 != 0) {
    func_0x00011d3c1440(0,xRam000000011d252f00,0x32a);
  }
  uVar2 = func_0x00011dae7820(param_1,param_2 + 0xec);
  if (uVar2 != 0) {
    func_0x00011d3c1440(0,xRam000000011d252f00,0x330);
  }
  return uVar1 | uVar2;
}
