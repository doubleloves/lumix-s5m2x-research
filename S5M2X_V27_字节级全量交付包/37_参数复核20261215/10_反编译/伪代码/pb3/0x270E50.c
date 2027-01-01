
void F_270E50(xunknown8 *param_1,xunknown8 param_2,xunknown8 param_3,xunknown4 param_4)

{
  *param_1 = 0x11f9e1040;
  *(xunknown4 *)(param_1 + 1) = 0xffffffff;
  param_1[2] = param_2;
  param_1[3] = param_3;
  *(xunknown4 *)(param_1 + 4) = param_4;
  param_1[5] = param_2;
  return;
}
