
xunknown8 F_3E2030(int4 param_1,xunknown8 *param_2)

{
  xunknown4 xVar1;
  int4 iVar2;
  xunknown8 *pxVar3;
  xunknown4 xStack_4;
  
  xStack_4 = 0;
  if (param_1 < 2) {
    func_0x00011d12f2d0(xRam000000011ce18108,*param_2);
    return 0;
  }
  pxVar3 = param_2 + 1;
  do {
    while( true ) {
      xVar1 = func_0x00011ca36bbc(*pxVar3,0,0);
      func_0x00011d17e460();
      iVar2 = func_0x00011d17e6b0(xVar1,&xStack_4);
      func_0x00011d17e4d0();
      if (iVar2 != 0) break;
      func_0x00011d12f2d0(xRam000000011ce18110,xVar1,xStack_4);
      pxVar3 = pxVar3 + 1;
      if (pxVar3 == param_2 + (uint8)(param_1 - 2) + 2) {
        return 0;
      }
    }
    func_0x00011d12f2d0(xRam000000011ce18118,iVar2);
    pxVar3 = pxVar3 + 1;
  } while (pxVar3 != param_2 + (uint8)(param_1 - 2) + 2);
  return 0;
}
