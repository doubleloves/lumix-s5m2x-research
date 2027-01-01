
void F_3DFF00(int4 param_1)

{
  int4 iVar1;
  xunknown1 axStack_40 [48];
  
  F_3DFE80(0x172,8);
  F_3DFE80(0x173,0);
  F_3DFE80(0x174,1);
  F_3DFE80(0x175,0);
  F_3DFE80(0x176,0);
  F_3DFE80(0x179,0xc);
  F_3DFE80(0x17a,0x2906);
  F_3DFE80(0x171,1);
  F_3DFE80(0x100,0x42);
  F_3DFE80(0x101,0x444);
  F_3DFE80(0x120,0x444);
  if (param_1 == 3) {
    F_3DFE80(0x102,4);
    F_3DFE80(0x500,0xf);
    F_3DFE80(0x502,0);
    F_3DFE80(0x503,0);
    F_3DFE80(0x504,2);
    F_3DFE80(0x507,0x1820);
    F_3DFE80(0x508,0x1820);
    F_3DFE80(0x509,0);
    F_3DFE80(0x50a,1);
    F_3DFE80(0x511,0);
    F_3DFE80(0x512,1);
    F_3DFE80(0x519,3);
    F_3DFE80(0x51a,3);
    F_3DFE80(0x540,0xf);
  }
  else {
    F_3DFE80(0x102,3);
    F_3DFE80(0x500,0xd);
    F_3DFE80(0x502,0);
    F_3DFE80(0x503,0);
    F_3DFE80(0x504,2);
    F_3DFE80(0x507,0x1820);
    F_3DFE80(0x508,0x1820);
    F_3DFE80(0x509,0);
    F_3DFE80(0x50a,1);
    F_3DFE80(0x511,0);
    F_3DFE80(0x512,1);
    F_3DFE80(0x519,3);
    F_3DFE80(0x51a,3);
    F_3DFE80(0x540,0xd);
  }
  F_3DFE80(0x542,0);
  F_3DFE80(0x543,0);
  F_3DFE80(0x544,2);
  F_3DFE80(0x547,0x1820);
  F_3DFE80(0x548,0x1820);
  F_3DFE80(0x559,3);
  F_3DFE80(0x55a,3);
  F_3DFE80(0x549,0);
  F_3DFE80(0x54a,1);
  F_3DFE80(0x551,0);
  func_0x00011d17e460();
  iVar1 = func_0x00011d17e540(0x552,1);
  func_0x00011d17e4d0();
  if (iVar1 != 0) {
    func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,0x552,1,iVar1);
    func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
  }
  return;
}
