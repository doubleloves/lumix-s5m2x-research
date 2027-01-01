
void F_A71F20(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4a80a0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a80a8 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4a80c0,xRam000000011d4a80b8,0x156a,xRam000000011d4a80b0,1);
  }
  iVar3 = iRam000000011d4a80c8 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) == 1) {
    xVar1 = *(xunknown4 *)(iRam000000011d4a80e0 + 4);
    do {
      do {
        func_0x00011ca364bc(xVar1,0x7fff0000,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
      } while ((uStack_4 & 0x7fff0000) == 0);
      iVar3 = iRam000000011d4a80c8 + (int8)*(int2 *)(iRam000000011d4a80e8 + 2) * 0x2d0;
      *(xunknown4 *)(iVar3 + 0x154) = 0;
      F_A6CA90((int8)*(int2 *)(iVar3 + 0x158),1);
    } while( true );
  }
  if ((((*puRam000000011d4a80a0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a80a8 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4a80d8,0x1570,xRam000000011d4a80d0,xRam000000011d4a80b8,0x1570,xRam000000011d4a80b0,
              param_1,*(xunknown4 *)(iVar3 + 8),1);
  }
  func_0x00011ca36de4();
  return;
}
