
xunknown8 F_4C3D60(int8 param_1,uint4 param_2,int8 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown8 xVar3;
  
  uVar1 = *(int4 *)(param_3 + 8) - 0xc;
  if (uVar1 < param_2) {
    func_0x00011d3c1440(0,xRam000000011f8d9e58,0x119);
    return 0xb;
  }
  if (param_2 < uVar1) {
    func_0x00011f8e10e0(param_1 + (uint8)param_2,0xffffffff,uVar1 - param_2);
  }
  xVar3 = 0;
  if (*(int4 *)(param_3 + 0x28) != 0) {
    uVar2 = *(int4 *)(param_3 + 0x28) - 2;
    uVar1 = uVar1 + *(int4 *)(param_3 + 0xc);
    if (uVar2 < uVar1) {
      func_0x00011d3c1440(0,xRam000000011f8d9e58,0x12e);
      xVar3 = 0xb;
    }
    else if (uVar1 < uVar2) {
      func_0x00011f8e10e0(param_1 + (uint8)uVar1,0xffffffff,uVar2 - uVar1);
      return 0;
    }
  }
  return xVar3;
}
