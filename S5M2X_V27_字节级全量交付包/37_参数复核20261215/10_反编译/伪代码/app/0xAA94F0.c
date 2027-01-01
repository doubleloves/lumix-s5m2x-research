
void F_AA94F0(void)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d4df6e8;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*pxVar2,aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d4df6f0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4df6f8 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4df700 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4df700;
    }
    else {
      (*pcVar4)(xRam000000011d4df718,xRam000000011d4df710,0x1807,xRam000000011d4df708,0,*pxVar2,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d4df700 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4df700 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4df700;
    }
    iRam000000011d4df700 = iVar1;
    if (iVar3 != 0) {
      if ((((*puRam000000011d4df6f0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4df6f8 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4df728,0x180a,xRam000000011d4df720,xRam000000011d4df710,0x180a,xRam000000011d4df708,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
      }
      goto code_r0x00011d4df5f0;
    }
    if (iStack_8 == 3) goto code_r0x00011d4df5f0;
    iVar3 = func_0x00011d4cd900(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d4df6f0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4df6f8 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4df730,0x1824,xRam000000011d4df720,xRam000000011d4df710,0x1824,xRam000000011d4df708,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d4df5f0:
  func_0x00011ca36de4();
  return;
}
