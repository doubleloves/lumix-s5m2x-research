
void F_A39410(int4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d46f548 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f550 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f568,xRam000000011d46f560,0x14ad,xRam000000011d46f558,1);
  }
  if (param_1 == 1) {
    xVar1 = *(xunknown4 *)(iRam000000011d46f580 + 4);
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1f,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~(uStack_4 & 0xfffffcff));
      } while ((uStack_4 & 0x1f) == 0);
      func_0x00011d4680d0(1);
    } while( true );
  }
  if ((((*puRam000000011d46f548 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f550 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d46f578,0x14b0,xRam000000011d46f570,xRam000000011d46f560,0x14b0,xRam000000011d46f558,1,
              param_1);
  }
  func_0x00011ca36de4();
  return;
}
