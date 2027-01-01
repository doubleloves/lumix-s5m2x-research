
xunknown8 * F_16E080(xunknown8 *param_1)

{
  *param_1 = 0x11f9bc7f0;
  if ((int8 *)param_1[0x2d] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x2d] + 8))();
    param_1[0x2d] = 0;
  }
  *param_1 = 0x11f9bac30;
  if (param_1[1] != 0) {
    func_0x00011f5718d0(param_1,1);
  }
  func_0x00011f562cc0(param_1 + 2);
  return param_1;
}
