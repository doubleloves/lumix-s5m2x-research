
void F_A2C350(void)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d462548;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*pxVar2,aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d462550 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d462558 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d462560 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d462560;
    }
    else {
      (*pcVar4)(xRam000000011d462578,xRam000000011d462570,0xb4b,xRam000000011d462568,0,*pxVar2,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d462560 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d462560 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d462560;
    }
    iRam000000011d462560 = iVar1;
    if (iVar3 != 0) {
      if ((((*puRam000000011d462550 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462558 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d462588,0xb4e,xRam000000011d462580,xRam000000011d462570,0xb4e,xRam000000011d462568,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
      }
      goto code_r0x00011d462450;
    }
    if (iStack_8 == 3) goto code_r0x00011d462450;
    iVar3 = F_A27600(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d462550 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462558 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d462590,0xb5a,xRam000000011d462580,xRam000000011d462570,0xb5a,xRam000000011d462568,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d462450:
  func_0x00011ca36de4();
  return;
}
