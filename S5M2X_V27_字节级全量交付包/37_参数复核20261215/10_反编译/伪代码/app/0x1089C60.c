
xunknown8 F_1089C60(int8 param_1,uint4 *param_2)

{
  *(uint4 *)(param_1 + 4) = *param_2 & 1 | (param_2[1] & 1) << 4;
  *(uint4 *)(param_1 + 8) = (uint2)param_2[2] & 0x3fff;
  *(uint4 *)(param_1 + 0xc) = *(uint2 *)((int8)param_2 + 10) & 0x3fff;
  *(uint4 *)(param_1 + 0x10) = (uint2)param_2[3] & 0x3fff;
  *(uint4 *)(param_1 + 0x14) = *(uint2 *)((int8)param_2 + 0xe) & 0x3fff;
  *(uint4 *)(param_1 + 0x18) = (uint2)param_2[4] & 0x3fff;
  return 0;
}
