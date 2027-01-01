
xunknown8 F_108D7D0(int8 param_1,uint2 *param_2)

{
  uint2 uVar1;
  uint2 uVar2;
  int8 iVar3;
  uint8 uStack_18;
  uint8 uStack_10;
  uint2 uStack_8;
  uint2 uStack_6;
  uint2 uStack_4;
  uint2 uStack_2;
  
  uVar1 = param_2[2];
  uVar2 = param_2[3];
  *(uint4 *)(param_1 + 0x3f0) = *param_2 & 0xfff | (param_2[1] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x3f4) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[6];
  uVar2 = param_2[7];
  *(uint4 *)(param_1 + 0x408) = param_2[4] & 0xfff | (param_2[5] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x40c) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[10];
  uVar2 = param_2[0xb];
  *(uint4 *)(param_1 + 0x420) = param_2[8] & 0xfff | (param_2[9] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x424) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0xe];
  uVar2 = param_2[0xf];
  *(uint4 *)(param_1 + 0x3f8) = param_2[0xc] & 0xfff | (param_2[0xd] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x3fc) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0x12];
  uVar2 = param_2[0x13];
  *(uint4 *)(param_1 + 0x410) = param_2[0x10] & 0xfff | (param_2[0x11] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x414) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0x16];
  uVar2 = param_2[0x17];
  *(uint4 *)(param_1 + 0x428) = param_2[0x14] & 0xfff | (param_2[0x15] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x42c) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  uVar1 = param_2[0x1a];
  uVar2 = param_2[0x1b];
  *(uint4 *)(param_1 + 0x400) = param_2[0x18] & 0x3fff | (param_2[0x19] & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x404) = uVar1 & 0x3fff | (uint4)((((uint8)uVar2 & 0x3fff) << 0x30) >> 0x20);
  uVar1 = param_2[0x1e];
  uVar2 = param_2[0x1f];
  *(uint4 *)(param_1 + 0x418) = param_2[0x1c] & 0x3fff | (param_2[0x1d] & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x41c) = uVar1 & 0x3fff | (uint4)((((uint8)uVar2 & 0x3fff) << 0x30) >> 0x20);
  uVar1 = param_2[0x22];
  uVar2 = param_2[0x23];
  *(uint4 *)(param_1 + 0x430) = param_2[0x20] & 0x3fff | (param_2[0x21] & 0x3fff) << 0x10;
  *(uint4 *)(param_1 + 0x434) = uVar1 & 0x3fff | (uint4)((((uint8)uVar2 & 0x3fff) << 0x30) >> 0x20);
  uVar1 = param_2[0x26];
  *(uint4 *)(param_1 + 0x438) = param_2[0x24] & 0xfff | (param_2[0x25] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x43c) = uVar1 & 0xfff;
  uStack_18 = *(uint8 *)(param_2 + 0x27) & 0x1ff01ff01ff01ff;
  uStack_10 = *(uint8 *)(param_2 + 0x2b) & 0x1ff01ff01ff01ff;
  uStack_8 = param_2[0x2f] & 0x1ff;
  uStack_6 = param_2[0x30] & 0x1ff;
  uStack_4 = param_2[0x31] & 0x1ff;
  uStack_2 = param_2[0x32] & 0x1ff;
  iVar3 = 0;
  do {
    *(xunknown4 *)(param_1 + ((int8)(int4)iVar3 + 0x110) * 4) = *(xunknown4 *)((int8)&uStack_18 + iVar3 * 4);
    iVar3 = iVar3 + 1;
  } while (iVar3 != 6);
  uVar1 = param_2[0x35];
  uVar2 = param_2[0x36];
  *(uint4 *)(param_1 + 0x460) = param_2[0x33] & 0xfff | (param_2[0x34] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x464) = uVar1 & 0xfff | (uint4)((((uint8)uVar2 & 0xfff) << 0x30) >> 0x20);
  *(uint4 *)(param_1 + 0x468) = param_2[0x37] & 0xfff | (param_2[0x38] & 0xfff) << 0x10;
  *(uint4 *)(param_1 + 0x46c) = param_2[0x39] & 0x1ff | (param_2[0x3a] & 0x1ff) << 0x10;
  *(uint4 *)(param_1 + 0x470) = param_2[0x3b] & 0xfff | (param_2[0x3c] & 0xfff) << 0x10;
  return 0;
}
