
xunknown8 F_108E9F0(int8 param_1,uint4 *param_2)

{
  *(uint4 *)(param_1 + 0x14) = *param_2 & 1 | ((uint2)param_2[1] & 0xfff) << 0x10;
  return 0;
}
