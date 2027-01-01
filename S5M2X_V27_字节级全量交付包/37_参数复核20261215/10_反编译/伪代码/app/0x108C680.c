
xunknown8 F_108C680(int8 param_1,uint2 *param_2)

{
  *(uint4 *)(param_1 + 0x84) = *param_2 & 0x1f | (param_2[1] & 0x1f) << 8 | (param_2[2] & 0x1f) << 0x10;
  *(uint4 *)(param_1 + 0x88) = (uint4)param_2[3];
  *(uint4 *)(param_1 + 0x8c) = (uint4)param_2[4];
  *(uint4 *)(param_1 + 0x90) = (uint4)param_2[5];
  *(uint4 *)(param_1 + 0x94) = (uint4)param_2[6];
  *(uint4 *)(param_1 + 0x98) = (uint4)param_2[7];
  *(uint4 *)(param_1 + 0x9c) = (uint4)param_2[8];
  *(uint4 *)(param_1 + 0xa0) = (uint4)param_2[9];
  return 0;
}
