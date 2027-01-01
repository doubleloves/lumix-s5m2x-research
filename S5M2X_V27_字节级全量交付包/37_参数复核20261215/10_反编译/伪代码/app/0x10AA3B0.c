
xunknown8 F_10AA3B0(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dae0498 + (param_1 & 0xff) * 0x80000;
  *(uint4 *)(iVar1 + 0x3100) = *param_2 & 1 | (param_2[1] & 1) << 4;
  *(uint4 *)(iVar1 + 0x3104) = *(uint2 *)(param_2 + 2) & 0x3ff | (*(uint2 *)(param_2 + 4) & 0x3ff) << 0x10;
  *(uint4 *)(iVar1 + 0x3108) = param_2[6] & 0xf | (param_2[7] & 0xf) << 4;
  *(uint4 *)(iVar1 + 0x310c) = *(uint2 *)(param_2 + 8) & 0x3ff | (*(uint2 *)(param_2 + 10) & 0x3ff) << 0x10;
  *(uint4 *)(iVar1 + 0x3110) = param_2[0xc] & 0xf | (param_2[0xd] & 0xf) << 4;
  return 0;
}
