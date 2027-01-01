
xunknown8 F_108C7D0(int8 param_1,uint2 *param_2)

{
  *(uint8 *)(param_1 + 0xc0) =
       (uint8)*param_2 & 0xfff | ((uint8)param_2[1] & 0xfff) << 0x10 | ((uint8)param_2[2] & 0xfff) << 0x20 |
       ((uint8)param_2[3] & 0xfff) << 0x30;
  *(uint4 *)(param_1 + 200) = (uint1)param_2[4] & 0x1f | (*(uint1 *)((int8)param_2 + 9) & 0x1f) << 8;
  *(uint4 *)(param_1 + 0xcc) = param_2[5] & 0xfff | (param_2[6] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0xd0) = param_2[7] & 0x1ff | (param_2[8] & 0x1ff) << 0x10;
  return 0;
}
