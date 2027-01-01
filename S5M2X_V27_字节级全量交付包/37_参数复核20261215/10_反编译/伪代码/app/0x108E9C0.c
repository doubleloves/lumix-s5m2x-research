
xunknown8 F_108E9C0(int8 param_1,uint1 *param_2)

{
  *(uint4 *)(param_1 + 0xc) = *param_2 & 0xf | (param_2[1] & 7) << 8 | (param_2[2] & 0xf) << 0x10;
  return 0;
}
