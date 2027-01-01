
xunknown8 F_108C710(int8 param_1,uint2 *param_2)

{
  *(uint8 *)(param_1 + 0xa8) =
       (uint8)*param_2 & 0xfff | ((uint8)param_2[1] & 0xfff) << 0x10 | ((uint8)param_2[2] & 0xfff) << 0x20 |
       ((uint8)param_2[3] & 0xfff) << 0x30;
  *(uint4 *)(param_1 + 0xa4) =
       (uint1)param_2[4] & 0x1f | (*(uint1 *)((int8)param_2 + 9) & 0x1f) << 8 | (*(uint4 *)(param_2 + 6) & 1) << 0x10
       | (*(uint4 *)(param_2 + 8) & 1) << 0x14 | (*(uint4 *)(param_2 + 10) & 1) << 0x18;
  *(uint8 *)(param_1 + 0xb0) =
       (uint8)(uint1)param_2[0xc] & 0x1f | ((uint8)*(uint1 *)((int8)param_2 + 0x19) & 0x1f) << 8 |
       ((uint8)param_2[0xd] & 0xfff) << 0x10 | ((uint8)param_2[0xe] & 0xfff) << 0x20 |
       ((uint8)param_2[0xf] & 0xfff) << 0x30;
  *(uint4 *)(param_1 + 0xb8) = param_2[0x10] & 0xfff | (param_2[0x11] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0xbc) = param_2[0x12] & 0x1ff | (param_2[0x13] & 0x1ff) << 0x10;
  return 0;
}
