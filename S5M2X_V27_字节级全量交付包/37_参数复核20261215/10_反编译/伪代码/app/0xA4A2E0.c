
void F_A4A2E0(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d4804e0;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 4),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d4804e8 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4804f0 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4804f8 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4804f8;
    }
    else {
      (*pcVar4)(xRam000000011d480510,xRam000000011d480508,0xb2a,xRam000000011d480500,1,*(xunknown4 *)(iVar2 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d4804f8 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4804f8 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4804f8;
    }
    iRam000000011d4804f8 = iVar1;
    if (iVar3 != 1) {
      if ((((*puRam000000011d4804e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4804f0 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d480520,0xb2d,xRam000000011d480518,xRam000000011d480508,0xb2d,xRam000000011d480500,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
      }
      goto code_r0x00011d4803e4;
    }
    if (iStack_8 == 3) goto code_r0x00011d4803e4;
    iVar3 = func_0x00011d47c070(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d4804e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4804f0 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d480528,0xb47,xRam000000011d480518,xRam000000011d480508,0xb47,xRam000000011d480500,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d4803e4:
  func_0x00011ca36de4();
  return;
}
