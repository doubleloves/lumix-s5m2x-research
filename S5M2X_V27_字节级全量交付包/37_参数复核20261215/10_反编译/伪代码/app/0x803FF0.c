
void F_803FF0(void)

{
  xunknown8 *pxVar1;
  int4 iVar2;
  xunknown4 xStack_af4;
  xunknown1 axStack_af0 [2800];
  
  func_0x00011ca37334(&xStack_af4);
  iVar2 = 0;
  func_0x00011ca3680c(xStack_af4);
  *pxRam000000011d23a0a0 = 0;
  func_0x00011ca3625c(xRam000000011d23a0a8,0,0x158);
  func_0x00011d24c0d0();
  do {
    func_0x00011d2390b0(iVar2);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 8);
  func_0x00011d25e6c0();
  pxVar1 = pxRam000000011d23a0b0;
  *pxRam000000011d23a0b0 = 0;
  pxVar1[1] = 0;
  pxVar1[2] = 0;
  pxVar1[3] = 0;
  pxVar1[4] = 0;
  pxVar1[5] = 0;
  pxVar1[6] = 0;
  pxVar1[7] = 0;
  *(xunknown4 *)((int8)pxVar1 + 4) = 0x2e;
  *(xunknown2 *)((int8)pxVar1 + 0x1a) = 0x2a2a;
  *(xunknown1 *)pxVar1 = 1;
  func_0x00011ca3625c(axStack_af0,0,0xaf0);
  F_803A20(axStack_af0);
  return;
}
