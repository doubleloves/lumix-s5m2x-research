
void F_9F80D0(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d42e238 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42e240 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d42e258,xRam000000011d42e250,0x1d1e,xRam000000011d42e248,1);
  }
  iVar3 = iRam000000011d42e260 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) == 1) {
    xVar1 = *(xunknown4 *)(iRam000000011d42e278 + 4);
    do {
      do {
        func_0x00011ca364bc(xVar1,0x1100,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
      } while ((uStack_4 & 0x1100) == 0);
      func_0x00011d428ef0(*(xunknown2 *)(iRam000000011d42e280 + 2),1);
    } while( true );
  }
  if ((((*puRam000000011d42e238 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42e240 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d42e270,0x1d21,xRam000000011d42e268,xRam000000011d42e250,0x1d21,xRam000000011d42e248,
              param_1,*(xunknown4 *)(iVar3 + 8),1);
  }
  func_0x00011ca36de4();
  return;
}
