
xunknown8 F_108C6E0(int8 param_1,uint2 *param_2)

{
  *(uint8 *)(param_1 + 0xd8) =
       (uint8)*param_2 & 0xfff | ((uint8)param_2[1] & 0xfff) << 0x10 | ((uint8)param_2[2] & 0xfff) << 0x20 |
       ((uint8)param_2[3] & 0xfff) << 0x30;
  return 0;
}
