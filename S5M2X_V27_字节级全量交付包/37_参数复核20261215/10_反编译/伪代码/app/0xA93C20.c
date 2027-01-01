
void F_A93C20(void)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d4c9e18;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*pxVar2,aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d4c9e20 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4c9e28 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4c9e30 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4c9e30;
    }
    else {
      (*pcVar4)(xRam000000011d4c9e48,xRam000000011d4c9e40,0x151a,xRam000000011d4c9e38,0,*pxVar2,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d4c9e30 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4c9e30 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4c9e30;
    }
    iRam000000011d4c9e30 = iVar1;
    if (iVar3 != 0) {
      if ((((*puRam000000011d4c9e20 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4c9e28 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4c9e58,0x151d,xRam000000011d4c9e50,xRam000000011d4c9e40,0x151d,xRam000000011d4c9e38,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
      }
      goto code_r0x00011d4c9d20;
    }
    if (iStack_8 == 3) goto code_r0x00011d4c9d20;
    iVar3 = func_0x00011d4c63e0(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d4c9e20 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4c9e28 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4c9e60,0x1537,xRam000000011d4c9e50,xRam000000011d4c9e40,0x1537,xRam000000011d4c9e38,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d4c9d20:
  func_0x00011ca36de4();
  return;
}
