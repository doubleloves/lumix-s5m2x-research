
xunknown8 * F_15B960(xunknown8 *param_1)

{
  *param_1 = 0x11f9baec8;
  if ((int8 *)param_1[0x30] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x30] + 8))();
    param_1[0x30] = 0;
  }
  *param_1 = 0x11f9bac30;
  if (param_1[1] != 0) {
    func_0x00011f5718d0(param_1,1);
  }
  func_0x00011f562cc0(param_1 + 2);
  return param_1;
}
