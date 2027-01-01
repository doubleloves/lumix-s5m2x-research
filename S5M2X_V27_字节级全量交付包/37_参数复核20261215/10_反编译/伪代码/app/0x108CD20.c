
xunknown8 F_108CD20(int8 param_1,xunknown4 *param_2)

{
  *(xunknown4 *)(param_1 + 0x1e4) = *param_2;
  *(uint8 *)(param_1 + 0x1e8) =
       (uint8)*(uint2 *)(param_2 + 1) & 0x3ff | ((uint8)*(uint2 *)((int8)param_2 + 6) & 0x3ff) << 0x10 |
       ((uint8)*(uint2 *)(param_2 + 2) & 0x3ff) << 0x20;
  *(uint4 *)(param_1 + 0x1f0) =
       *(uint1 *)((int8)param_2 + 10) & 0x1f | (*(uint1 *)((int8)param_2 + 0xb) & 0x1f) << 8 |
       (*(uint1 *)(param_2 + 3) & 0x1f) << 0x10 | (*(uint1 *)((int8)param_2 + 0xd) & 0x1f) << 0x18;
  *(uint4 *)(param_1 + 500) =
       *(uint1 *)((int8)param_2 + 0xe) & 0x1f | (*(uint1 *)((int8)param_2 + 0xf) & 0x1f) << 8 |
       (*(uint1 *)(param_2 + 4) & 0x1f) << 0x10;
  *(uint4 *)(param_1 + 0x1f8) = *(uint2 *)((int8)param_2 + 0x12) & 0xff;
  *(uint4 *)(param_1 + 0x1fc) = *(uint2 *)(param_2 + 5) & 0x3ff;
  *(uint4 *)(param_1 + 0x200) = *(uint2 *)((int8)param_2 + 0x16) & 0x3ff;
  *(uint4 *)(param_1 + 0x204) = *(uint2 *)(param_2 + 6) & 0x3ff;
  return 0;
}
