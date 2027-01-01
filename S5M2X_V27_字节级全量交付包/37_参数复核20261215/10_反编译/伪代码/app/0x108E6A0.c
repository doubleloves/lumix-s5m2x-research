
xunknown8 F_108E6A0(int8 param_1,int8 param_2)

{
  *(uint4 *)(param_1 + 0x60) = *(uint1 *)(param_2 + 0x2c) & 0x3f;
  *(uint4 *)(param_1 + 100) = *(uint1 *)(param_2 + 0x2d) & 0x3f;
  *(xunknown8 *)(param_1 + 0x68) = *(xunknown8 *)(param_2 + 0x30);
  *(xunknown8 *)(param_1 + 0x70) = *(xunknown8 *)(param_2 + 0x38);
  return 0;
}
