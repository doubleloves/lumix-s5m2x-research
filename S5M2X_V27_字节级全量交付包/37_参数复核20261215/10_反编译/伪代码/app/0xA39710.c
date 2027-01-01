
void F_A39710(int4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d46f848 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f850 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f868,xRam000000011d46f860,0x1541,xRam000000011d46f858,3);
  }
  if (param_1 == 3) {
    xVar1 = *(xunknown4 *)(iRam000000011d46f880 + 0xc);
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1f,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~(uStack_4 & 0xfffffcff));
      } while ((uStack_4 & 0x1f) == 0);
      func_0x00011d4680d0(3);
    } while( true );
  }
  if ((((*puRam000000011d46f848 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f850 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f878,0x1544,xRam000000011d46f870,xRam000000011d46f860,0x1544,xRam000000011d46f858,3,
              param_1);
  }
  func_0x00011ca36de4();
  return;
}
