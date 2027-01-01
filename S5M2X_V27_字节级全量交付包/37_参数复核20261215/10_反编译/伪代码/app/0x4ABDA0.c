
int8 F_4ABDA0(int4 param_1)

{
  uint4 uVar1;
  
  uVar1 = param_1 - 8;
  if (uVar1 < 0xfe) {
    return iRam000000011cee1df0 + (uint8)uVar1 * 0x128;
  }
  func_0x00011d3c1460(0,(uint8)uVar1,xRam000000011cee1df8,0x1ad);
  return iRam000000011cee1df0;
}
