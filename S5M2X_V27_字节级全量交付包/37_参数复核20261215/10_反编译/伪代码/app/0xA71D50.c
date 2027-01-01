
void F_A71D50(xunknown4 param_1)

{
  xunknown4 xVar1;
  int2 iVar2;
  code *pcVar3;
  int8 iVar4;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4a7ec8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7ed0 >> 3 & 1) != 0)) &&
     (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d4a7ee8,xRam000000011d4a7ee0,0x1515,xRam000000011d4a7ed8,0);
  }
  iVar4 = iRam000000011d4a7ef0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar4 + 8) == 0) {
    xVar1 = *pxRam000000011d4a7f08;
    do {
      do {
        func_0x00011ca364bc(xVar1,0x7fff,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
      } while ((uStack_4 & 0x7fff) == 0);
      iVar2 = *piRam000000011d4a7f10;
      *(xunknown4 *)(iRam000000011d4a7ef0 + (int8)iVar2 * 0x2d0 + 0x154) = 0;
      F_A6CA90((int8)iVar2,0);
    } while( true );
  }
  if ((((*puRam000000011d4a7ec8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7ed0 >> 2 & 1) != 0)) &&
     (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d4a7f00,0x151b,xRam000000011d4a7ef8,xRam000000011d4a7ee0,0x151b,xRam000000011d4a7ed8,
              param_1,*(xunknown4 *)(iVar4 + 8),0);
  }
  func_0x00011ca36de4();
  return;
}
