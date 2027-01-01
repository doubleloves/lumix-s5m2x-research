
void F_28E290(xunknown4 param_1,xunknown4 param_2,xunknown4 *param_3)

{
  uint4 uVar1;
  
  uVar1 = func_0x00011f04bb50();
  if (uVar1 == 0x400) {
    *param_3 = 1;
    param_3[1] = 1;
    return;
  }
  if (uVar1 < 0x401) {
    if (uVar1 == 0x200) {
      *param_3 = 3;
      param_3[1] = 2;
      return;
    }
    if (uVar1 == 0x300) {
      *param_3 = 0x10;
      param_3[1] = 9;
      return;
    }
    if (uVar1 == 0x100) {
      *param_3 = 4;
      param_3[1] = 3;
      return;
    }
  }
  else {
    if (uVar1 == 0x900) {
      *param_3 = 0x41;
      param_3[1] = 0x18;
      return;
    }
    if (uVar1 == 0xa00) {
      *param_3 = 2;
      param_3[1] = 1;
      return;
    }
    if (uVar1 == 0x600) {
      *param_3 = 0x100;
      param_3[1] = 0x87;
      return;
    }
  }
  *param_3 = param_1;
  param_3[1] = param_2;
  return;
}
