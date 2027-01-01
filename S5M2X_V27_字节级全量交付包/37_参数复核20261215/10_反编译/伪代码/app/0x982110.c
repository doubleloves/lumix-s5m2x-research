
uint4 F_982110(uint4 param_1,uint4 param_2,uint4 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  int4 iVar3;
  
  param_3 = param_3 & 0xffff;
  uVar1 = (param_1 & 0xffff) - (param_2 & 0xffff) & 0xffff;
  uVar2 = uVar1 % 0xc;
  if (uVar2 == 4) {
    iVar3 = uVar1 - 4;
  }
  else {
    if (4 < uVar2) {
      if (uVar2 == 7) {
        iVar3 = uVar1 - 7;
      }
      else if (uVar2 == 9) {
        iVar3 = uVar1 - 9;
      }
      else {
        if (uVar2 != 5) {
          return 0;
        }
        iVar3 = uVar1 - 5;
      }
      return iVar3 / 6 + param_3 + 1 & 0xffff;
    }
    if (uVar2 == 0) {
      return param_3 + uVar1 / 6 & 0xffff;
    }
    iVar3 = uVar1 - 2;
    if (uVar2 != 2) {
      return 0;
    }
  }
  return param_3 + iVar3 / 6 & 0xffff;
}
