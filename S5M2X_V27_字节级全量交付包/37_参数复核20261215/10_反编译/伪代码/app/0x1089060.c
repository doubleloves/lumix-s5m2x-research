
xunknown8 F_1089060(int8 param_1,uint4 *param_2)

{
  *(uint4 *)(param_1 + 0x18) = *(uint4 *)(param_1 + 0x18) & 0xfffffffe | *param_2 & 1;
  *(uint4 *)(param_1 + 0x1c) =
       (param_2[1] & 3) << 0xe | ((uint1)param_2[2] & 0xf) << 8 | (*(uint1 *)((int8)param_2 + 9) & 0xf) << 4 |
       param_2[3] & 1;
  return 0;
}
