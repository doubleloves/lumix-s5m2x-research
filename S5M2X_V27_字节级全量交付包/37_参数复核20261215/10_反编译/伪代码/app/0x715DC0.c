
void F_715DC0(void)

{
  xunknown4 xVar1;
  xunknown8 *pxStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  int4 *piStack_10;
  xunknown8 xStack_8;
  
  xVar1 = *pxRam000000011d14be30;
  do {
    while( true ) {
      func_0x00011ca365ac(xVar1,&pxStack_28);
      xStack_20 = *pxStack_28;
      xStack_18 = pxStack_28[1];
      piStack_10 = (int4 *)pxStack_28[2];
      xStack_8 = pxStack_28[3];
      if (*piStack_10 == 0) break;
      func_0x00011d3c1440(0,xRam000000011d14be38,0x4c);
    }
    func_0x00011d149580(&xStack_20);
  } while( true );
}
