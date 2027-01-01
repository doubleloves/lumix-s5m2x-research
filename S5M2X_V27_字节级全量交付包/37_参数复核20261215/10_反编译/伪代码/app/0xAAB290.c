
void F_AAB290(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4e13f8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e1400 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4e1418,xRam000000011d4e1410,0x1af5,xRam000000011d4e1408,0);
  }
  iVar3 = iRam000000011d4e1420 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) == 0) {
    xVar1 = *pxRam000000011d4e1438;
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1100,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
      } while ((uStack_4 & 0x1100) == 0);
      func_0x00011d4dadf0(*(xunknown2 *)(iRam000000011d4e1440 + 0x1e0),0);
    } while( true );
  }
  if ((((*puRam000000011d4e13f8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e1400 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4e1430,0x1af8,xRam000000011d4e1428,xRam000000011d4e1410,0x1af8,xRam000000011d4e1408,
              param_1,*(xunknown4 *)(iVar3 + 8),0);
  }
  func_0x00011ca36de4();
  return;
}
