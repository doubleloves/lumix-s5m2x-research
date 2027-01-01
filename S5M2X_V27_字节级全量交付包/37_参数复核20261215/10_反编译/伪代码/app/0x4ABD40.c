
int8 F_4ABD40(int4 param_1)

{
  uint4 uVar1;
  
  uVar1 = param_1 - 8;
  if (uVar1 < 0xfe) {
    return iRam000000011cee1d90 + (uint8)uVar1 * 0xe34;
  }
  func_0x00011d3c1460(0,(uint8)uVar1,xRam000000011cee1d98,0x193);
  return iRam000000011cee1d90;
}
