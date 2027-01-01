
xunknown8 F_131F90(void)

{
  int4 iVar1;
  xunknown8 xStack_8;
  
  xStack_8 = 0xdeadcafebeef0001;
  iVar1 = func_0x00011ca36d24(0x400080c08,&xStack_8,8);
  if (iVar1 == 0) {
    func_0x00011cb679c0();
    *pxRam000000011cb68028 = 3;
    func_0x00011d208a80();
    func_0x00011ca36aec(*pxRam000000011cb68030,2);
    return 1;
  }
  func_0x00011d3c1440(0,xRam000000011cb68020,0x3c1);
  return 0;
}
