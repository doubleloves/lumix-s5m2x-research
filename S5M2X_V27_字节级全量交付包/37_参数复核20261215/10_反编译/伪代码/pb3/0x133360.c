
void F_133360(xunknown8 *param_1)

{
  F_12F020();
  *param_1 = 0x11f9b7808;
  *(xunknown1 *)((int8)param_1 + 0x824) = 0;
  *(xunknown1 *)((int8)param_1 + 0x825) = 0;
  *(xunknown1 *)((int8)param_1 + 0x826) = 0;
  *(xunknown1 *)((int8)param_1 + 0x827) = 0;
  *(xunknown4 *)(param_1 + 0x105) = 0;
  param_1[0x106] = 0;
  *(xunknown4 *)(param_1 + 0x107) = 0;
  func_0x00011f41611c(param_1 + 0x106,0,0x10);
  if (*(int4 *)((int8)param_1 + 0x734) != 0) {
    *(xunknown4 *)((int8)param_1 + 0x734) = 0;
  }
  return;
}
