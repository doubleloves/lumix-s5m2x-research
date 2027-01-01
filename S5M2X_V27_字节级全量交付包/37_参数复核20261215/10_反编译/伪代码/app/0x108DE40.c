
xunknown8 F_108DE40(int8 param_1,uint4 *param_2)

{
  uint2 uVar1;
  uint4 uVar2;
  
  *(uint4 *)(param_1 + 0x104) = *(uint4 *)(param_1 + 0x104) & 0xfffffffe | *param_2 & 1;
  *(uint4 *)(param_1 + 0x114) = (uint2)param_2[1] & 0x3fff | (*(uint2 *)((int8)param_2 + 6) & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x118) = (uint2)param_2[2] & 0x7fff | (*(uint2 *)((int8)param_2 + 10) & 0x7fff) << 0x10;
  uVar2 = param_2[4];
  uVar1 = *(uint2 *)((int8)param_2 + 0x12);
  *(uint4 *)(param_1 + 0x11c) = (uint2)param_2[3] & 0x1ff | (*(uint2 *)((int8)param_2 + 0xe) & 0x1ff) << 0x10;
  *(uint4 *)(param_1 + 0x120) = (uint2)uVar2 & 0x1ff | (uint4)((((uint8)uVar1 & 0x1ff) << 0x30) >> 0x20);
  return 0;
}
