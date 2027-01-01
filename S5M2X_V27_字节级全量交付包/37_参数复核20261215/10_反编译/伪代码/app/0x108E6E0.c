
xunknown8 F_108E6E0(int8 param_1,uint4 *param_2)

{
  *(uint4 *)(param_1 + 8) = *param_2 & 1 | (param_2[1] & 3) << 4 | (param_2[2] & 7) << 8;
  *(uint4 *)(param_1 + 0xc) = (uint2)param_2[3] & 0x7fff;
  *(uint4 *)(param_1 + 0x10) = *(uint1 *)((int8)param_2 + 0xe) & 0xf;
  *(uint4 *)(param_1 + 0x14) = (uint4)(uint2)param_2[4];
  *(uint4 *)(param_1 + 0x18) =
       (uint1)param_2[5] & 0xf | (*(uint1 *)((int8)param_2 + 0x15) & 0xf) << 4 | (param_2[6] & 7) << 8;
  *(uint4 *)(param_1 + 0x50) = param_2[8] & 0x3fff;
  *(uint4 *)(param_1 + 0x54) = param_2[7] & 0x3fff;
  *(uint4 *)(param_1 + 0x58) = param_2[10] & 0xffff;
  *(uint4 *)(param_1 + 0x5c) = param_2[9] & 0xffffff;
  *(uint4 *)(param_1 + 0x78) = param_2[0x10] & 1;
  return 0;
}
