
xunknown8 F_108E840(int8 param_1,uint4 *param_2)

{
  *(uint4 *)(param_1 + 8) = *(uint4 *)(param_1 + 8) & 0xfffffff8 | *param_2 & 7;
  *(uint4 *)(param_1 + 0x14) =
       (uint1)param_2[1] & 0xf | (param_2[2] & 1) << 4 | (param_2[3] & 1) << 8 | ((uint1)param_2[4] & 0x1f) << 0x10;
  *(uint4 *)(param_1 + 0x18) = (uint4)*(uint2 *)((int8)param_2 + 0x12);
  *(uint4 *)(param_1 + 0x1c) = (uint4)(uint2)param_2[5];
  *(uint4 *)(param_1 + 0x20) = param_2[6] & 0x1ffff;
  *(uint4 *)(param_1 + 0x24) =
       param_2[7] & 1 | ((uint1)param_2[8] & 0xf) << 4 | (*(uint1 *)((int8)param_2 + 0x21) & 0xf) << 8 |
       (param_2[9] & 7) << 0xc;
  return 0;
}
