
uint4 F_981ED0(int2 param_1,int2 param_2,uint4 param_3)

{
  uint2 uVar1;
  uint4 uVar2;
  uint2 uVar3;
  
  param_3 = param_3 & 0xffff;
  uVar3 = param_1 - param_2;
  uVar2 = (uint4)uVar3;
  uVar1 = uVar3 & 3;
  if (uVar1 == 2) {
    return param_3 + (int4)(uVar2 - 2) / 2 & 0xffff;
  }
  if (uVar1 == 3) {
    return param_3 + 1 + (int4)(uVar2 - 3) / 2 & 0xffff;
  }
  if (uVar1 == 1) {
    return param_3 + 1 + (int4)(uVar2 - 1) / 2 & 0xffff;
  }
  return param_3 + (uVar3 >> 1) & 0xffff;
}
