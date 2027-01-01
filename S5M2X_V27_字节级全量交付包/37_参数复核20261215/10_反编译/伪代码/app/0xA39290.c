
void F_A39290(int4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d46f3c8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f3d0 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f3e8,xRam000000011d46f3e0,0x1463,xRam000000011d46f3d8,0);
  }
  if (param_1 == 0) {
    xVar1 = *pxRam000000011d46f400;
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1f,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~(uStack_4 & 0xfffffcff));
      } while ((uStack_4 & 0x1f) == 0);
      func_0x00011d4680d0(0);
    } while( true );
  }
  if ((((*puRam000000011d46f3c8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f3d0 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f3f8,0x1466,xRam000000011d46f3f0,xRam000000011d46f3e0,0x1466,xRam000000011d46f3d8,0,
              param_1);
  }
  func_0x00011ca36de4();
  return;
}
