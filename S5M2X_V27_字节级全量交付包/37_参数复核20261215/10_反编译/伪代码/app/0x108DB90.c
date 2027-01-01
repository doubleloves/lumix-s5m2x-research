
xunknown8 F_108DB90(int8 param_1,uint4 *param_2)

{
  uint4 uVar1;
  
  uVar1 = *(uint4 *)(param_1 + 8);
  *(uint4 *)(param_1 + 8) =
       uVar1 & 0xfffe0000 | uVar1 & 0xc000 | uVar1 & 0xfef | (*param_2 & 3) << 0xc | (param_2[1] & 1) << 0x10;
  *(uint4 *)(param_1 + 0x10) = param_2[3] & 0x3fff;
  *(uint4 *)(param_1 + 0x14) = param_2[2] & 0x3fff;
  *(uint4 *)(param_1 + 0x18) = param_2[5] & 0x3fff;
  *(uint4 *)(param_1 + 0x1c) = param_2[4] & 0x3fff;
  *(uint4 *)(param_1 + 0x20) = (uint2)param_2[6] & 0x3fff | (*(uint2 *)((int8)param_2 + 0x1a) & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x50) = (uint2)param_2[7] & 0xfff | (*(uint2 *)((int8)param_2 + 0x1e) & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x54) = (uint2)param_2[8] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x22) & 0x3ff) << 0x10;
  *(uint4 *)(param_1 + 0x58) = (uint4)(uint2)param_2[9] | (*(uint2 *)((int8)param_2 + 0x26) & 0xf) << 0x10;
  *(uint4 *)(param_1 + 0x5c) = (uint2)param_2[10] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x2a) & 0x3ff) << 0x10;
  *(uint4 *)(param_1 + 0x74) = (uint2)param_2[0xb] & 0xff;
  *(uint4 *)(param_1 + 0x78) = *(uint2 *)((int8)param_2 + 0x2e) & 0x3fff;
  *(uint4 *)(param_1 + 0x7c) = (uint2)param_2[0xc] & 0xff;
  *(uint4 *)(param_1 + 0x80) = *(uint2 *)((int8)param_2 + 0x32) & 0x3fff;
  *(uint4 *)(param_1 + 0x88) = (uint2)param_2[0xd] & 0x1fff;
  return 0;
}
