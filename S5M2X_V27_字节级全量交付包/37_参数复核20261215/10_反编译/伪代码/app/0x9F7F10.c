
void F_9F7F10(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d42e078 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42e080 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d42e098,xRam000000011d42e090,0x1ccd,xRam000000011d42e088,0);
  }
  iVar3 = iRam000000011d42e0a0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) == 0) {
    xVar1 = *pxRam000000011d42e0b8;
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1100,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
      } while ((uStack_4 & 0x1100) == 0);
      func_0x00011d428ef0(*pxRam000000011d42e0c0,0);
    } while( true );
  }
  if ((((*puRam000000011d42e078 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42e080 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d42e0b0,0x1cd0,xRam000000011d42e0a8,xRam000000011d42e090,0x1cd0,xRam000000011d42e088,
              param_1,*(xunknown4 *)(iVar3 + 8),0);
  }
  func_0x00011ca36de4();
  return;
}
