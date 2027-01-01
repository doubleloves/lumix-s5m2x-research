
void F_270DE0(xunknown8 *param_1,xunknown8 param_2,int8 param_3)

{
  *param_1 = 0x11f9e1040;
  *(xunknown4 *)(param_1 + 1) = 0xffffffff;
  if (param_3 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f98f4d8,0x15);
    *(xunknown4 *)(param_1 + 4) = 0;
    param_1[5] = 0;
    param_1[3] = 0;
    param_1[2] = 0;
    return;
  }
  param_1[2] = param_2;
  param_1[3] = *(xunknown8 *)(param_3 + 0x38);
  *(xunknown4 *)(param_1 + 4) = *(xunknown4 *)(param_3 + 0x30);
  param_1[5] = param_2;
  return;
}
