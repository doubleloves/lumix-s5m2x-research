
uint4 F_981F50(uint4 param_1,uint4 param_2,uint4 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  int4 iVar3;
  
  param_3 = param_3 & 0xffff;
  uVar1 = (param_1 & 0xffff) - (param_2 & 0xffff) & 0xffff;
  uVar2 = uVar1 % 6;
  if (uVar2 == 2) {
    return param_3 + (int4)(uVar1 - 2) / 3 & 0xffff;
  }
  if (uVar2 < 3) {
    if (uVar2 == 0) {
      return param_3 + uVar1 / 3 & 0xffff;
    }
    return 0;
  }
  if (uVar2 == 3) {
    iVar3 = uVar1 - 3;
  }
  else {
    iVar3 = uVar1 - 5;
    if (uVar2 != 5) {
      return 0;
    }
  }
  return iVar3 / 3 + param_3 + 1 & 0xffff;
}
