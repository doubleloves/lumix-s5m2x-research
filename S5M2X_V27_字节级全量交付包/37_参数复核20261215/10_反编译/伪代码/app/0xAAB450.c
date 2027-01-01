
void F_AAB450(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4e15b8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e15c0 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4e15d8,xRam000000011d4e15d0,0x1b46,xRam000000011d4e15c8,1);
  }
  iVar3 = iRam000000011d4e15e0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) == 1) {
    xVar1 = *(xunknown4 *)(iRam000000011d4e15f8 + 4);
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1100,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
      } while ((uStack_4 & 0x1100) == 0);
      func_0x00011d4dadf0(*(xunknown2 *)(iRam000000011d4e1600 + 0x3c8),1);
    } while( true );
  }
  if ((((*puRam000000011d4e15b8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e15c0 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4e15f0,0x1b49,xRam000000011d4e15e8,xRam000000011d4e15d0,0x1b49,xRam000000011d4e15c8,
              param_1,*(xunknown4 *)(iVar3 + 8),1);
  }
  func_0x00011ca36de4();
  return;
}
