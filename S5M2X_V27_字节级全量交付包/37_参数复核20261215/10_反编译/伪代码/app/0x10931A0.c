
xunknown8 F_10931A0(uint4 param_1,uint4 param_2,uint4 param_3)

{
  int8 iVar1;
  
  if ((param_1 < 4) && (iVar1 = (uint8)param_1 * 0x200 + 0xc00 + iRam000000011dac91d8, iVar1 != 0)) {
    *(uint4 *)(iVar1 + 0x54) = param_2 & 0x3fff;
    *(uint4 *)(iVar1 + 0x58) = param_3 & 0x3fff;
    return 0;
  }
  return 0xe000001;
}
