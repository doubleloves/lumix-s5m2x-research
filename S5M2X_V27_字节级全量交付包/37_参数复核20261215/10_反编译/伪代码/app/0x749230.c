
bool F_749230(void)

{
  xunknown4 xVar1;
  xunknown8 xVar2;
  xunknown1 *pxVar3;
  char cVar4;
  int4 iVar5;
  int4 iVar6;
  int4 iVar7;
  uint4 uStack_c;
  uint4 uStack_8;
  uint4 uStack_4;
  
  cVar4 = func_0x00011ca3770c();
  if (cVar4 != '\0') {
    func_0x00011d3c1450(0,xRam000000011d17f438,xRam000000011d17f430,0x4e5);
    return (bool)3;
  }
  xVar1 = *pxRam000000011d17f440;
  uStack_c = 0;
  uStack_8 = 0;
  iVar5 = func_0x00011ca3656c(xVar1);
  func_0x00011d3c1460(iVar5 == 0,(int8)iVar5,xRam000000011d17f430,0x5b1);
  iVar5 = func_0x00011d17e6b0(0x1886,&uStack_c);
  uStack_4 = 0;
  iVar6 = func_0x00011d17e6b0(0x2a5);
  if (iVar6 == 0) {
    if ((uStack_4 >> 1 & 1) == 0) {
      uStack_8 = 0xffffffff;
      iVar6 = 0;
    }
    else {
      func_0x00011d17e540(0x2a3,0x1102);
      iVar6 = func_0x00011d17e6b0(0x2ab,&uStack_8);
      func_0x00011d17e540(0x2a3,0x1103);
    }
  }
  else {
    iVar6 = 1;
  }
  iVar7 = func_0x00011ca369ac(xVar1);
  xVar2 = xRam000000011d17f430;
  func_0x00011d3c1460(iVar7 == 0,(int8)iVar7,xRam000000011d17f430,0x5bd);
  pxVar3 = pxRam000000011d17f448;
  if (iVar5 == 0) {
    pxRam000000011d17f448[2] = (uint1)uStack_c & 1;
    pxVar3[1] = (uStack_c & 4) == 0;
  }
  else {
    pxRam000000011d17f448[2] = 0;
    pxVar3[1] = 0;
    func_0x00011d3c1450(0,xRam000000011d17f450,xVar2,0x5dc);
  }
  if (iVar6 != 0) {
    *pxRam000000011d17f448 = 0;
    func_0x00011d3c1450(0,xRam000000011d17f458,xRam000000011d17f430,0x5f4);
    return true;
  }
  if (uStack_8 != 0xffffffff) {
    if ((((uStack_8 >> 8) - 0x1d & 0xff) < 199) || (0x15 < ((uStack_8 & 0x7f) - 0x29 & 0xff))) {
      *pxRam000000011d17f448 = 0;
    }
    else {
      *pxRam000000011d17f448 = 1;
    }
  }
  return iVar5 != 0;
}
