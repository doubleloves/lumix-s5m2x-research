
void F_164790(xunknown8 *param_1,int8 param_2)

{
  int8 iVar1;
  
  F_15B560();
  *(xunknown4 *)(param_1 + 0x2c) = 0;
  *param_1 = 0x11f9bb958;
  param_1[0x2d] = 0;
  *(xunknown4 *)(param_1 + 0x2f) = 0;
  param_1[0x2e] = 0;
  iVar1 = func_0x00011f58b1a0(0x50,0x11ecabee8);
  if (iVar1 != 0) {
    func_0x00011f58c910(iVar1,param_1,*(xunknown4 *)(param_2 + 4));
  }
  param_1[0x2d] = iVar1;
  func_0x00011f41611c((int8)param_1 + 0x174,0,8);
  *(xunknown4 *)((int8)param_1 + 0x174) = 0;
  return;
}
