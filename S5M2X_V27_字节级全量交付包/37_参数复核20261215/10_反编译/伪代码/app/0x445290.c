
void F_445290(int8 param_1)

{
  xunknown2 *unaff_x19;
  xunknown4 *unaff_x20;
  xunknown1 xStack0000000000000028;
  int4 iStack000000000000002c;
  
  _xStack0000000000000028 = (uint4)*(uint2 *)(param_1 + 0x5e0) << 6;
  iStack000000000000002c = (uint4)*(uint2 *)(param_1 + 0x5e2) << 6;
  func_0x00011ce6bb80(&xStack0000000000000028,unaff_x20 + 1);
  if ((*pcRam000000011ce7b2e8 == '\0') || ((*(uint2 *)(iRam000000011ce7b2f0 + 2) >> 9 & 1) == 0)) {
    return;
  }
  func_0x00011d130240(xRam000000011ce7b300,xRam000000011ce7b2f8,0x17f,*unaff_x20,*unaff_x19,unaff_x19[1]);
  return;
}
