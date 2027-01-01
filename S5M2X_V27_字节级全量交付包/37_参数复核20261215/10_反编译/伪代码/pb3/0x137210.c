
void F_137210(xunknown8 *param_1)

{
  F_12F020();
  param_1[0x105] = 0;
  param_1[0x108] = 0;
  *param_1 = 0x11f9b7aa8;
  param_1[0x107] = 0;
  param_1[0x106] = 0;
  param_1[0x10a] = 0;
  param_1[0x109] = 0;
  func_0x00011f41611c(param_1 + 0x106,0,8);
  func_0x00011f41611c(param_1 + 0x107,0,8);
  if (*(int4 *)((int8)param_1 + 0x734) != 0) {
    *(xunknown4 *)((int8)param_1 + 0x734) = 0;
  }
  return;
}
