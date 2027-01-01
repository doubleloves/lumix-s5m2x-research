
void F_A0C720(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d442920;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 8),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d442928 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d442930 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d442938 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d442938;
    }
    else {
      (*pcVar4)(xRam000000011d442950,xRam000000011d442948,0x9ac,xRam000000011d442940,2,*(xunknown4 *)(iVar2 + 8),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d442938 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d442938 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d442938;
    }
    iRam000000011d442938 = iVar1;
    if (iVar3 != 2) {
      if ((((*puRam000000011d442928 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442930 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d442960,0x9af,xRam000000011d442958,xRam000000011d442948,0x9af,xRam000000011d442940,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),2);
      }
      goto code_r0x00011d442824;
    }
    if (iStack_8 == 3) goto code_r0x00011d442824;
    iVar3 = func_0x00011d43c730(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d442928 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442930 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d442968,0x9bb,xRam000000011d442958,xRam000000011d442948,0x9bb,xRam000000011d442940,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),2);
  }
code_r0x00011d442824:
  func_0x00011ca36de4();
  return;
}
