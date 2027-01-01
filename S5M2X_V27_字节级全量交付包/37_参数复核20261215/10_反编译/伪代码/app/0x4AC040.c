
int8 F_4AC040(int4 param_1)

{
  uint4 uVar1;
  
  uVar1 = param_1 - 8;
  if (uVar1 < 0xfe) {
    return iRam000000011cee20a8 + (uint8)uVar1 * 0x128 + 0x68;
  }
  func_0x00011d3c1460(0,(uint8)uVar1,xRam000000011cee20a0,0x2d5);
  return iRam000000011cee20a8 + 0x68;
}
