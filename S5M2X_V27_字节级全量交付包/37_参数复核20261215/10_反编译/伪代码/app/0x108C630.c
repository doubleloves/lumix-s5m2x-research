
xunknown8 F_108C630(int8 param_1,uint2 *param_2)

{
  *(uint8 *)(param_1 + 0x78) =
       (uint8)*param_2 & 0x3ff | ((uint8)param_2[1] & 0x3ff) << 0x10 | ((uint8)param_2[2] & 0x3ff) << 0x20;
  *(uint4 *)(param_1 + 0x80) =
       (uint1)param_2[3] & 0x1f | (*(uint1 *)((int8)param_2 + 7) & 0x1f) << 8 | ((uint1)param_2[4] & 0x1f) << 0x10 |
       (*(uint1 *)((int8)param_2 + 9) & 0x1f) << 0x18;
  return 0;
}
