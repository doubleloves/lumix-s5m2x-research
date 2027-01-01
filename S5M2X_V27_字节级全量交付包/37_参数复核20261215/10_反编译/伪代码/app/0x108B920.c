
xunknown8 F_108B920(int8 param_1,xunknown4 *param_2)

{
  *(xunknown4 *)(param_1 + 0xc) = param_2[1];
  *(xunknown4 *)(param_1 + 0x10) = *param_2;
  *(xunknown4 *)(param_1 + 0x14) = param_2[3];
  *(xunknown4 *)(param_1 + 0x18) = param_2[2];
  *(uint4 *)(param_1 + 0x34) = *(uint2 *)(param_2 + 4) & 0xfff | (*(uint2 *)((int8)param_2 + 0x12) & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x38) = *(uint2 *)(param_2 + 5) & 0x3ff | (*(uint2 *)((int8)param_2 + 0x16) & 0x3ff) << 0x10;
  *(uint4 *)(param_1 + 0x3c) = (uint4)*(uint2 *)(param_2 + 6) | (*(uint2 *)((int8)param_2 + 0x1a) & 0xf) << 0x10;
  *(uint4 *)(param_1 + 0x40) = *(uint2 *)(param_2 + 7) & 0x3ff | (*(uint2 *)((int8)param_2 + 0x1e) & 0x3ff) << 0x10;
  *(uint4 *)(param_1 + 0x80) = param_2[8] & 1;
  *(uint4 *)(param_1 + 0x80) = param_2[8] & 1;
  *(uint4 *)(param_1 + 0x88) = *(uint2 *)(param_2 + 9) & 0x3fff;
  *(uint4 *)(param_1 + 0x84) = *(uint2 *)((int8)param_2 + 0x26) & 0xff;
  *(uint4 *)(param_1 + 0xa0) = *(uint2 *)(param_2 + 10) & 0x1fff;
  return 0;
}
