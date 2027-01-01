
void F_3DFE80(xunknown4 param_1,xunknown4 param_2)

{
  int4 iVar1;
  xunknown1 axStack_40 [64];
  
  func_0x00011d17e460();
  iVar1 = func_0x00011d17e540(param_1,param_2);
  func_0x00011d17e4d0();
  if (iVar1 != 0) {
    func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,param_1,param_2,iVar1);
    func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
  }
  return;
}
