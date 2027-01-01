
xunknown8 F_748350(void)

{
  xunknown4 xVar1;
  int4 *piVar2;
  xunknown8 xVar3;
  char cVar4;
  int4 iVar5;
  xunknown8 xVar6;
  
  piVar2 = piRam000000011d17e440;
  xVar6 = 4;
  if (*piRam000000011d17e440 == 0) {
    cVar4 = func_0x00011ca3770c();
    if (cVar4 != '\0') {
      func_0x00011d3c1450(0,xRam000000011d17e450,xRam000000011d17e448,0x167);
      return 3;
    }
    xVar1 = *pxRam000000011d17e458;
    iVar5 = func_0x00011ca3656c(xVar1);
    xVar3 = xRam000000011d17e448;
    func_0x00011d3c1460(iVar5 == 0,(int8)iVar5,xRam000000011d17e448,0x16b);
    func_0x00011d229ca0(0xc,12500000,4,0,1);
    xVar6 = 0;
    *piVar2 = 1;
    iVar5 = func_0x00011ca369ac(xVar1);
    func_0x00011d3c1460(iVar5 == 0,(int8)iVar5,xVar3,0x174);
  }
  return xVar6;
}
