
xunknown8 F_3ED9A0(void)

{
  xunknown8 xVar1;
  int2 iVar2;
  xunknown4 *pxVar3;
  
  func_0x00011d12f2d0(xRam000000011ce23ac8);
  xVar1 = xRam000000011ce23ad0;
  pxVar3 = (xunknown4 *)0xe200100;
  do {
    func_0x00011d12f490(xVar1,pxVar3,*pxVar3,pxVar3[1],pxVar3[2],pxVar3[3]);
    pxVar3 = pxVar3 + 4;
  } while (pxVar3 != (xunknown4 *)0xe200260);
  func_0x00011d12f2d0(xRam000000011ce23ad8,0xe200260);
  func_0x00011d12f2d0(xRam000000011ce23ae0);
  xVar1 = xRam000000011ce23ad0;
  xRam000000000e200100 = 0;
  iVar2 = 0x69b3;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pxVar3 = (xunknown4 *)0xe200400;
  do {
    func_0x00011d12f490(xVar1,pxVar3,*pxVar3,pxVar3[1],pxVar3[2],pxVar3[3]);
    pxVar3 = pxVar3 + 4;
  } while (pxVar3 != (xunknown4 *)0xe200800);
  func_0x00011d12f2d0(xRam000000011ce23ad8,0xe200800);
  func_0x00011d12f2d0(xRam000000011ce23ae0);
  xRam000000000e200100 = 1;
  iVar2 = 0x69b3;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return 0;
}
