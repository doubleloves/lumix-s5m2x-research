
void F_3CC460(int8 param_1,uint4 param_2)

{
  *(xunknown4 *)(param_1 + 8) = 0;
  *(xunknown1 *)(param_1 + 0xd) = 0;
  *(xunknown8 *)(param_1 + 0x18) = 0;
  *(xunknown8 *)(param_1 + 0x10) = 0;
  *(xunknown8 *)(param_1 + 0x28) = 0;
  *(xunknown8 *)(param_1 + 0x20) = 0;
  func_0x00011f41611c(param_1 + 0x30,0,8);
  func_0x00011f41611c(param_1 + 0x38,0,0x18);
  func_0x00011f41611c(param_1 + 0x50,0,0xc);
  if (6 < param_2) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9b7728,0x11f9370f8,0xf1);
  }
  *(xunknown1 *)(param_1 + 0xc) = 0;
  if (6 < param_2) {
    param_2 = 6;
  }
  *(uint4 *)(param_1 + 8) = param_2;
  return;
}
