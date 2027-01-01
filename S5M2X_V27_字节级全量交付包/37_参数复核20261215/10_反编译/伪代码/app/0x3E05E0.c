
void F_3E05E0(xunknown2 param_1)

{
  int4 iVar1;
  xunknown1 axStack_40 [48];
  
  *pxRam000000011ce16610 = param_1;
  F_3DFE80(0x411,param_1);
  func_0x00011d17e460();
  iVar1 = func_0x00011d17e540(0x415,param_1);
  func_0x00011d17e4d0();
  if (iVar1 != 0) {
    func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,0x415,param_1,iVar1);
    func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
  }
  return;
}
