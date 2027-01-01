
void F_A39590(int4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d46f6c8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f6d0 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f6e8,xRam000000011d46f6e0,0x14f7,xRam000000011d46f6d8,2);
  }
  if (param_1 == 2) {
    xVar1 = *(xunknown4 *)(iRam000000011d46f700 + 8);
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1f,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~(uStack_4 & 0xfffffcff));
      } while ((uStack_4 & 0x1f) == 0);
      func_0x00011d4680d0(2);
    } while( true );
  }
  if ((((*puRam000000011d46f6c8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f6d0 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f6f8,0x14fa,xRam000000011d46f6f0,xRam000000011d46f6e0,0x14fa,xRam000000011d46f6d8,2,
              param_1);
  }
  func_0x00011ca36de4();
  return;
}
