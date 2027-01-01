
void F_3E0620(uint4 param_1,uint4 param_2)

{
  uint4 uVar1;
  int4 iVar2;
  xunknown1 axStack_40 [48];
  
  uVar1 = (param_1 & 0xff) << 8 | param_2 & 0xff;
  *pxRam000000011ce166b8 = 1;
  if (*pcRam000000011ce166c0 == '\0') {
    F_3DFE80(0x400,0x80);
    iVar2 = func_0x00011ce22390();
    if (iVar2 == 1) {
      F_3E0170(0,1);
    }
  }
  else {
    F_3DFE80(0x400,0x83);
  }
  F_3DFE80(0x409,0x22);
  func_0x00011ce3f3c0(2,xRam000000011ce166c8,uVar1);
  func_0x00011d17e460();
  iVar2 = func_0x00011d17e540(0x429,uVar1);
  func_0x00011d17e4d0();
  if (iVar2 != 0) {
    func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,0x429,uVar1,iVar2);
    func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
  }
  return;
}
