
xunknown8 * F_165220(xunknown8 *param_1)

{
  *param_1 = 0x11f9bbbf0;
  if ((int8 *)param_1[0x31] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x31] + 8))();
    param_1[0x31] = 0;
  }
  if ((int8 *)param_1[0x2d] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x2d] + 8))();
    param_1[0x2d] = 0;
  }
  if ((int8 *)param_1[0x2e] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x2e] + 8))();
    param_1[0x2e] = 0;
  }
  if ((int8 *)param_1[0x2f] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x2f] + 8))();
    param_1[0x2f] = 0;
  }
  if ((int8 *)param_1[0x30] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x30] + 0x80))();
    param_1[0x30] = 0;
  }
  *param_1 = 0x11f9bac30;
  if (param_1[1] != 0) {
    func_0x00011f5718d0(param_1,1);
  }
  func_0x00011f562cc0(param_1 + 2);
  return param_1;
}
