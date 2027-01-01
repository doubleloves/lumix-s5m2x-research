
void F_A80B00(void)

{
  xunknown4 *pxVar1;
  int4 iVar2;
  code *pcVar3;
  int8 iVar4;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar1 = pxRam000000011d4b6c60;
  while( true ) {
    do {
      iVar2 = func_0x00011ca363ec(*pxVar1,aiStack_c);
    } while (iVar2 < 1);
    if ((((*puRam000000011d4b6c68 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b6c70 >> 3 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      iVar4 = (int8)aiStack_c[0] * 0x2d0;
      (*pcVar3)(xRam000000011d4b6c90,xRam000000011d4b6c88,0x1746,xRam000000011d4b6c80,
                *(int4 *)(iRam000000011d4b6c78 + iVar4) + -0x11,*pxVar1,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d4b6c78 + iVar4 + 4),iStack_8,iVar2);
    }
    if (iStack_8 == 3) break;
    iVar2 = func_0x00011d4b13d0(aiStack_c[0]);
    if (((iVar2 != 0) && ((*puRam000000011d4b6c68 & 1) != 0)) &&
       (((*(uint2 *)*pxRam000000011d4b6c70 >> 2 & 1) != 0 &&
        (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)))) {
      (*pcVar3)(xRam000000011d4b6ca0,0x1754,xRam000000011d4b6c98,xRam000000011d4b6c88,0x1754,xRam000000011d4b6c80,
                *(xunknown4 *)(iRam000000011d4b6c78 + (int8)aiStack_c[0] * 0x2d0 + 8));
    }
  }
  func_0x00011ca36de4();
  return;
}
