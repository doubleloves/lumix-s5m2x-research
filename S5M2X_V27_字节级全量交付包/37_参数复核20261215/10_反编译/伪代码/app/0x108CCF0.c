
xunknown8 F_108CCF0(int8 param_1,uint2 *param_2)

{
  *(uint8 *)(param_1 + 0x150) =
       ((uint8)*param_2 & 0x3ff) << 0x10 | (uint8)param_2[1] & 0x3ff | ((uint8)param_2[2] & 0x3ff) << 0x30;
  return 0;
}
