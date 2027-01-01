
void F_808B80(xunknown4 *param_1,xunknown4 *param_2)

{
  if (param_1 != (xunknown4 *)0x0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0x100;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[0xd] = 0;
    param_1[0x10] = 0;
    param_1[4] = 0xffffffff;
    param_1[5] = 0xffffffff;
    param_1[8] = 0x32ade3da;
    param_1[9] = 0x40808f04;
    param_1[10] = 0x446519fc;
    param_1[0xb] = 0x88b6a5d5;
    param_1[0xc] = 0xffff;
    param_1[0xe] = 0x1000100;
    param_1[0xf] = 0x1000100;
    param_1[0x11] = 0x100010;
    param_1[0x12] = 0x100010;
  }
  if (param_2 != (xunknown4 *)0x0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0x40004;
    param_2[3] = 0x40004;
    param_2[5] = 0;
    param_2[4] = 0x100010;
    param_2[6] = 0x200001;
    param_2[7] = 0x40001;
    *(xunknown2 *)(param_2 + 8) = 0x10;
  }
  return;
}
