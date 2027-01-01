
xunknown4 F_A2CA00(uint4 param_1,int4 param_2)

{
  uint4 uVar1;
  xunknown4 xVar2;
  
  uVar1 = param_1 & 0xf000;
  param_1 = param_1 & 0xf0000;
  if (param_2 == 0) {
    xVar2 = 0;
    if (uVar1 != 0) {
      if (uVar1 == 0x1000) {
        xVar2 = 4;
        if (param_1 != 0) {
          xVar2 = 2;
        }
      }
      else {
        xVar2 = 8;
        if (param_1 != 0) {
          xVar2 = 6;
        }
      }
    }
  }
  else {
    if (uVar1 == 0) {
      return 1;
    }
    if (uVar1 != 0x1000) {
      xVar2 = 9;
      if (param_1 != 0) {
        xVar2 = 7;
      }
      return xVar2;
    }
    xVar2 = 5;
    if (param_1 != 0) {
      xVar2 = 3;
    }
  }
  return xVar2;
}
