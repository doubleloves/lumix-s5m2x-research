
xunknown8 F_107EF60(uint4 param_1)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dab4fa8;
  if (param_1 < 3) {
    *(xunknown4 *)(iRam000000011dab4fa8 + ((uint8)param_1 + 0x40) * 0x8000) = 0;
    *(xunknown4 *)(iVar1 + (uint8)param_1 * 0x8000 + 0x200ce0) = 0x100;
    return 0;
  }
  return 0xe000001;
}
