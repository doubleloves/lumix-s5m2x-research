
uint4 F_4B8F20(int8 param_1)

{
  uint4 uVar1;
  
  uVar1 = (uint4)(0x402081000 >> ((uint8)*(uint1 *)(param_1 + 0xbf) & 0x3f)) & 1;
  if (0x22 < *(uint1 *)(param_1 + 0xbf)) {
    uVar1 = 0;
  }
  return uVar1;
}
