
xunknown8 F_10A8020(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dade0d0 + (param_1 & 0xff) * 0x80000;
  *(uint4 *)(iVar1 + 0x2ec0) = *(uint4 *)(iVar1 + 0x2ec0) & 0xfffffffe | *param_2 & 1;
  *(uint4 *)(iVar1 + 0x2ec4) = *(uint2 *)(param_2 + 2) & 0x3ff | (*(uint2 *)(param_2 + 4) & 0x1ff) << 0x10;
  *(uint4 *)(iVar1 + 0x2ec8) = *(uint2 *)(param_2 + 6) & 0x3ff | (*(uint2 *)(param_2 + 8) & 0x3ff) << 0x10;
  return 0;
}
