
void F_15C090(xunknown8 *param_1,int8 param_2)

{
  int8 iVar1;
  xunknown1 axStack_28 [4];
  xunknown1 xStack_24;
  xunknown1 xStack_17;
  xunknown1 xStack_8;
  xunknown1 xStack_7;
  
  F_15B560();
  *param_1 = 0x11f9baec8;
  param_1[0x30] = 0;
  *(xunknown4 *)(param_1 + 0x31) = 0;
  *(xunknown1 *)((int8)param_1 + 0x18c) = 0;
  *(xunknown1 *)((int8)param_1 + 0x18d) = 0;
  *(xunknown1 *)((int8)param_1 + 0x18e) = 0;
  *(xunknown1 *)((int8)param_1 + 399) = 0;
  param_1[0x2d] = 0;
  param_1[0x2c] = 0;
  param_1[0x2f] = 0;
  param_1[0x2e] = 0;
  func_0x00011f41611c(axStack_28,0,0x24);
  xStack_8 = 1;
  xStack_7 = 0;
  if ((*(int4 *)(param_2 + 0x3c) == 4) && (*(int4 *)(param_2 + 0x20) == 0 || *(int4 *)(param_2 + 0x20) == 6)) {
    xStack_24 = func_0x00011f8b3f20();
  }
  xStack_17 = 0;
  iVar1 = func_0x00011f58b1a0(0x28,0x11ecabee8);
  if (iVar1 == 0) {
    param_1[0x30] = 0;
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93fdf0,0x35);
    return;
  }
  func_0x00011f592e00(iVar1,axStack_28);
  param_1[0x30] = iVar1;
  return;
}
