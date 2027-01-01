
uint4 F_982210(uint4 param_1,uint4 param_2,uint4 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  
  param_3 = param_3 & 0xffff;
  uVar2 = (param_1 & 0xffff) - (param_2 & 0xffff) & 0xffff;
  uVar1 = uVar2 % 0x18;
  if (uVar1 == 4) {
    uVar2 = param_3 + (int4)(uVar2 - 4) / 0xc & 0xffff;
  }
  else if (uVar1 < 5) {
    if (uVar1 == 0) {
      return param_3 + uVar2 / 0xc & 0xffff;
    }
    if (uVar1 != 2) {
      return 0;
    }
    uVar2 = param_3 + (int4)(uVar2 - 2) / 0xc & 0xffff;
  }
  else if (uVar1 == 7) {
    uVar2 = param_3 + (int4)(uVar2 - 7) / 0xc & 0xffff;
  }
  else if (uVar1 == 9) {
    uVar2 = param_3 + (int4)(uVar2 - 9) / 0xc & 0xffff;
  }
  else {
    if (uVar1 != 5) {
      return 0;
    }
    uVar2 = param_3 + (int4)(uVar2 - 5) / 0xc & 0xffff;
  }
  return uVar2;
}
