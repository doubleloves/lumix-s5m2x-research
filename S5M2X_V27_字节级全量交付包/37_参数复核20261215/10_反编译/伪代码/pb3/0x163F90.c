
xunknown8 * F_163F90(xunknown8 *param_1)

{
  *param_1 = 0x11f9bb280;
  if ((int8 *)param_1[0x32] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x32] + 8))();
    param_1[0x32] = 0;
  }
  func_0x00011f574550(param_1);
  func_0x00011f563950(param_1 + 0x41);
  param_1[0x36] = 0x11f9bb260;
  func_0x00011f5aaeb0(param_1 + 0x36);
  func_0x00011f596330(param_1 + 0x34);
  *param_1 = 0x11f9bac30;
  if (param_1[1] != 0) {
    func_0x00011f5718d0(param_1,1);
  }
  func_0x00011f562cc0(param_1 + 2);
  return param_1;
}
