
int8 F_4AC2F0(uint4 param_1)

{
  if (param_1 - 8 < 0xfe) {
    return iRam000000011cee2350 + (uint8)param_1 * 0x5c;
  }
  func_0x00011d3c1460(0,param_1,xRam000000011cee2348,0x386);
  return iRam000000011cee2350 + 0x2e0;
}
