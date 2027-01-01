
xunknown8 F_3E2120(int4 param_1,xunknown8 *param_2)

{
  xunknown4 xVar1;
  int4 iVar2;
  xunknown4 xStack_4;
  
  xStack_4 = 0;
  if (param_1 < 3) {
    func_0x00011d12f2d0(xRam000000011ce18230,*param_2);
    return 0;
  }
  xVar1 = func_0x00011ca36bbc(param_2[1],0,0);
  xStack_4 = func_0x00011ca36bbc(param_2[2],0,0);
  func_0x00011d17e460();
  iVar2 = func_0x00011d17e540(xVar1,xStack_4);
  func_0x00011d17e4d0();
  if (iVar2 == 0) {
    func_0x00011d17e460();
    iVar2 = func_0x00011d17e6b0(xVar1,&xStack_4);
    func_0x00011d17e4d0();
  }
  else {
    func_0x00011d12f2d0(xRam000000011ce18238,iVar2);
    func_0x00011d17e460();
    iVar2 = func_0x00011d17e6b0(xVar1,&xStack_4);
    func_0x00011d17e4d0();
  }
  if (iVar2 == 0) {
    func_0x00011d12f2d0(xRam000000011ce18240,xVar1,xStack_4);
    return 0;
  }
  func_0x00011d12f2d0(xRam000000011ce18248,iVar2);
  return 0;
}
