
void F_15B560(xunknown8 *param_1,xunknown4 *param_2)

{
  xunknown8 xVar1;
  
  func_0x00011f58b0e0();
  *param_1 = 0x11f9bac30;
  param_1[1] = 0;
  func_0x00011f58b0e0();
  param_1[2] = 0x11f9b8520;
  param_1[3] = *(xunknown8 *)(param_2 + 4);
  param_1[4] = *(xunknown8 *)(param_2 + 6);
  xVar1 = func_0x00011f41611c(param_1 + 5,0,0x138);
  func_0x00011f41611c(xVar1,0,0x138);
  *(xunknown4 *)(param_1 + 6) = *param_2;
  *(xunknown4 *)((int8)param_1 + 0x34) = param_2[1];
  return;
}
