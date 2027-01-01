
int8 F_836AE0(uint4 param_1)

{
  uint4 uVar1;
  
  if (param_1 < 8) {
    return iRam000000011d26cb28 + (uint8)(param_1 & 7) * 0x2c0;
  }
  uVar1 = func_0x00011ca371f4();
  return iRam000000011d26cb28 + (uint8)(uVar1 & 7) * 0x2c0;
}
