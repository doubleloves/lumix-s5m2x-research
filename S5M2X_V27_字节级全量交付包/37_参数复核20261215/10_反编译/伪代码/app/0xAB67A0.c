
int8 F_AB67A0(uint4 param_1)

{
  if ((param_1 & 0xffff) < 0x141) {
    return iRam000000011d4ec7c8 + (uint8)(param_1 & 0xffff) * 0x2d0;
  }
  return 0;
}
