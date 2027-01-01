
void F_9F7050(void)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d42d248;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*pxVar2,aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d42d250 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d42d258 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d42d260 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d42d260;
    }
    else {
      (*pcVar4)(xRam000000011d42d278,xRam000000011d42d270,0x19d5,xRam000000011d42d268,0,*pxVar2,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d42d260 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d42d260 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d42d260;
    }
    iRam000000011d42d260 = iVar1;
    if (iVar3 != 0) {
      if ((((*puRam000000011d42d250 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42d258 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d42d288,0x19d8,xRam000000011d42d280,xRam000000011d42d270,0x19d8,xRam000000011d42d268,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
      }
      goto code_r0x00011d42d150;
    }
    if (iStack_8 == 3) goto code_r0x00011d42d150;
    iVar3 = func_0x00011d421320(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d42d250 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42d258 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d42d290,0x19f2,xRam000000011d42d280,xRam000000011d42d270,0x19f2,xRam000000011d42d268,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d42d150:
  func_0x00011ca36de4();
  return;
}
