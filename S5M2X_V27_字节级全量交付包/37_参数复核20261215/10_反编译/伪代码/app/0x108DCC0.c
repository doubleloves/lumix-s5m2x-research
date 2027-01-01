
xunknown8 F_108DCC0(int8 param_1,uint4 *param_2)

{
  uint2 uVar1;
  uint4 uVar2;
  
  *(uint4 *)(param_1 + 8) =
       *(uint4 *)(param_1 + 8) & 0xfffffe00 | *(uint4 *)(param_1 + 8) & 0xfc | *param_2 & 3 | (param_2[1] & 1) << 8;
  *(uint4 *)(param_1 + 0xc) = param_2[2] & 1;
  *(uint4 *)(param_1 + 0x24) = (uint2)param_2[3] & 0x3ff | (*(uint2 *)((int8)param_2 + 0xe) & 0x3ff) << 0x10;
  uVar2 = param_2[5];
  uVar1 = *(uint2 *)((int8)param_2 + 0x16);
  *(uint4 *)(param_1 + 0x28) = param_2[4];
  *(uint4 *)(param_1 + 0x2c) = (uint4)(uint2)uVar2 | (uint4)(((uint8)uVar1 << 0x30) >> 0x20);
  *(uint4 *)(param_1 + 0x30) = param_2[6];
  *(uint4 *)(param_1 + 0x34) = param_2[7];
  *(uint4 *)(param_1 + 0x38) = param_2[8];
  *(uint4 *)(param_1 + 0x3c) = param_2[9];
  *(uint4 *)(param_1 + 0x40) = param_2[10];
  *(uint4 *)(param_1 + 0x44) = param_2[0xb];
  *(uint4 *)(param_1 + 0x48) = param_2[0xc];
  *(uint4 *)(param_1 + 0x4c) = param_2[0xd];
  uVar2 = param_2[0xf];
  uVar1 = *(uint2 *)((int8)param_2 + 0x3e);
  *(uint4 *)(param_1 + 0x60) = (uint2)param_2[0xe] & 0x1ff | (*(uint2 *)((int8)param_2 + 0x3a) & 0x1ff) << 0x10;
  *(uint4 *)(param_1 + 100) = (uint2)uVar2 & 0x1ff | (uint4)((((uint8)uVar1 & 0x1ff) << 0x30) >> 0x20);
  *(uint4 *)(param_1 + 0x68) = param_2[0x10];
  uVar2 = param_2[0x12];
  uVar1 = *(uint2 *)((int8)param_2 + 0x4a);
  *(uint4 *)(param_1 + 0x6c) = (uint2)param_2[0x11] & 0xfff | (*(uint2 *)((int8)param_2 + 0x46) & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x70) = (uint2)uVar2 & 0xfff | (uint4)((((uint8)uVar1 & 0xfff) << 0x30) >> 0x20);
  return 0;
}
