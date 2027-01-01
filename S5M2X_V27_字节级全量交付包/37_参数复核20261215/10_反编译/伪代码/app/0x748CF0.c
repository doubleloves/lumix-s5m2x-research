
xunknown8 F_748CF0(void)

{
  xunknown4 xVar1;
  xunknown8 xVar2;
  xunknown2 *pxVar3;
  char cVar4;
  int4 iVar5;
  xunknown1 axStack_80 [128];
  
  cVar4 = func_0x00011ca3770c();
  if (cVar4 == '\0') {
    xVar1 = *pxRam000000011d17ee68;
    iVar5 = func_0x00011ca3656c(xVar1);
    xVar2 = xRam000000011d17ee58;
    func_0x00011d3c1460(iVar5 == 0,(int8)iVar5,xRam000000011d17ee58,0x324);
    func_0x00011ca370a4(axStack_80,xRam000000011d17ee70,0x80);
    func_0x00011d17e870(0x1700,axStack_80,0x20);
    F_748540(0x2d3,3);
    F_748540(0x293,7);
    F_748540(0x2a3,0x1103);
    F_748540(0x2c6,0);
    F_748540(0x1a06,0x15);
    F_748540(0x1ac0,7);
    pxVar3 = pxRam000000011d17ee78;
    F_748540(0x21c,*pxRam000000011d17ee78);
    F_748540(0x21e,pxVar3[1]);
    F_748540(0x200,5);
    F_748540(0x213,0x484);
    F_748540(0x218,0xe7);
    F_748540(0x219,0xe7);
    iVar5 = func_0x00011ca369ac(xVar1);
    func_0x00011d3c1460(iVar5 == 0,(int8)iVar5,xVar2,0x380);
    return 0;
  }
  func_0x00011d3c1450(0,xRam000000011d17ee60,xRam000000011d17ee58,800);
  return 3;
}
