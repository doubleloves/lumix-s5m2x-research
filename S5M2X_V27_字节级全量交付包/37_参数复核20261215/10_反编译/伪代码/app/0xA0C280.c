
void F_A0C280(void)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d442478;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*pxVar2,aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d442480 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d442488 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d442490 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d442490;
    }
    else {
      (*pcVar4)(xRam000000011d4424a8,xRam000000011d4424a0,0x94d,xRam000000011d442498,0,*pxVar2,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d442490 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d442490 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d442490;
    }
    iRam000000011d442490 = iVar1;
    if (iVar3 != 0) {
      if ((((*puRam000000011d442480 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442488 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4424b8,0x950,xRam000000011d4424b0,xRam000000011d4424a0,0x950,xRam000000011d442498,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
      }
      goto code_r0x00011d442380;
    }
    if (iStack_8 == 3) goto code_r0x00011d442380;
    iVar3 = func_0x00011d43c730(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d442480 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442488 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4424c0,0x95c,xRam000000011d4424b0,xRam000000011d4424a0,0x95c,xRam000000011d442498,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d442380:
  func_0x00011ca36de4();
  return;
}
