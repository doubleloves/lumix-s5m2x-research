
xunknown8 F_108C470(int8 param_1,uint2 *param_2)

{
  uint2 uVar1;
  uint2 uVar2;
  
  uVar1 = param_2[2];
  uVar2 = param_2[3];
  *(uint4 *)(param_1 + 0x30) = *param_2 & 0xfff | (param_2[1] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x34) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[6];
  uVar2 = param_2[7];
  *(uint4 *)(param_1 + 0x48) = param_2[4] & 0xfff | (param_2[5] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x4c) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[10];
  uVar2 = param_2[0xb];
  *(uint4 *)(param_1 + 0x60) = param_2[8] & 0xfff | (param_2[9] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 100) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0xe];
  uVar2 = param_2[0xf];
  *(uint4 *)(param_1 + 0x38) = param_2[0xc] & 0xfff | (param_2[0xd] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x3c) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0x12];
  uVar2 = param_2[0x13];
  *(uint4 *)(param_1 + 0x50) = param_2[0x10] & 0xfff | (param_2[0x11] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x54) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0x16];
  uVar2 = param_2[0x17];
  *(uint4 *)(param_1 + 0x68) = param_2[0x14] & 0xfff | (param_2[0x15] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x6c) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0x1a];
  uVar2 = param_2[0x1b];
  *(uint4 *)(param_1 + 0x40) = param_2[0x18] & 0x3fff | (param_2[0x19] & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x44) = uVar1 & 0x3fff | (uint4)((((uint8)uVar2 & 0x3fff) << 0x30) >> 0x20);
  uVar1 = param_2[0x1e];
  uVar2 = param_2[0x1f];
  *(uint4 *)(param_1 + 0x58) = param_2[0x1c] & 0x3fff | (param_2[0x1d] & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x5c) = uVar1 & 0x3fff | (uint4)((((uint8)uVar2 & 0x3fff) << 0x30) >> 0x20);
  uVar1 = param_2[0x22];
  uVar2 = param_2[0x23];
  *(uint4 *)(param_1 + 0x70) = param_2[0x20] & 0x3fff | (param_2[0x21] & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x74) = uVar1 & 0x3fff | (uint4)((((uint8)uVar2 & 0x3fff) << 0x30) >> 0x20);
  return 0;
}
