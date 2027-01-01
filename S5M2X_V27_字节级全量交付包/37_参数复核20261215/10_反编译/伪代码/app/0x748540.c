
xunknown8 F_748540(uint8 param_1,uint4 param_2)

{
  int4 *piVar1;
  char cVar2;
  uint4 uVar3;
  xunknown8 xVar4;
  xunknown2 *pxVar5;
  int4 iVar6;
  xunknown2 xStack_a;
  xunknown2 xStack_8;
  xunknown2 xStack_6;
  xunknown2 xStack_4;
  xunknown2 xStack_2;
  
  xStack_a = 0;
  xStack_8 = 0;
  xStack_6 = 0;
  xStack_4 = 0;
  xStack_2 = 0;
  iVar6 = 4;
  if ((uint4)param_1 < 0x3000) {
    iVar6 = 2;
  }
  if (*piRam000000011d17e690 == 1) {
    param_1 = param_1 & 0xffffffff;
    cVar2 = func_0x00011ca3770c();
    if (cVar2 == '\0') {
      xStack_a._0_1_ = (char)(param_1 >> 0x18);
      xStack_a._1_1_ = (xunknown1)(param_1 >> 0x10);
      xStack_8 = CONCAT11((char)param_1,(char)(param_1 >> 8));
      uVar3 = iVar6 * 8 - 8;
      pxVar5 = &xStack_4;
      do {
        *(char *)pxVar5 = (char)(param_2 >> (uint8)(uVar3 & 0x1f));
        uVar3 = uVar3 - 8;
        pxVar5 = (xunknown2 *)((int8)pxVar5 + 1);
      } while (uVar3 != 0xfffffff8);
      func_0x00011d3c1450((uint4)~(int4)(char)xStack_a >> 0x1f,xRam000000011d17e6a8,xRam000000011d17e698,0x1e1);
      xStack_a = CONCAT11(xStack_a._1_1_,(char)xStack_a) & 0xff7f;
      func_0x00011d228ee0(0x132,0);
      piVar1 = piRam000000011d17e690;
      *piRam000000011d17e690 = 2;
      func_0x00011d229d50(0xc,&xStack_a,0,iVar6 + 6);
      *piVar1 = 1;
      func_0x00011d228ee0(0x132);
      return 0;
    }
    func_0x00011d3c1450(0,xRam000000011d17e6a0,xRam000000011d17e698,0x1d2);
    xVar4 = 3;
  }
  else {
    xVar4 = 4;
  }
  return xVar4;
}
