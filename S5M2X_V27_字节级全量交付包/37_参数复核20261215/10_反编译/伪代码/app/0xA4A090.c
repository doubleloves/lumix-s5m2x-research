
void F_A4A090(void)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d480288;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*pxVar2,aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d480290 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d480298 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4802a0 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4802a0;
    }
    else {
      (*pcVar4)(xRam000000011d4802b8,xRam000000011d4802b0,0xad0,xRam000000011d4802a8,0,*pxVar2,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d4802a0 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4802a0 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4802a0;
    }
    iRam000000011d4802a0 = iVar1;
    if (iVar3 != 0) {
      if ((((*puRam000000011d480290 & 1) != 0) && ((*(uint2 *)*pxRam000000011d480298 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4802c8,0xad3,xRam000000011d4802c0,xRam000000011d4802b0,0xad3,xRam000000011d4802a8,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
      }
      goto code_r0x00011d480190;
    }
    if (iStack_8 == 3) goto code_r0x00011d480190;
    iVar3 = func_0x00011d47c070(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d480290 & 1) != 0) && ((*(uint2 *)*pxRam000000011d480298 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4802d0,0xaed,xRam000000011d4802c0,xRam000000011d4802b0,0xaed,xRam000000011d4802a8,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d480190:
  func_0x00011ca36de4();
  return;
}
