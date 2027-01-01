
void F_9D4820(void)

{
  uint2 uVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 iVar8;
  code *pcVar9;
  uint4 uVar10;
  int4 iVar11;
  int8 iVar12;
  uint2 auStack_c [2];
  int4 iStack_8;
  
  pxVar2 = pxRam000000011d40ab90;
code_r0x00011d40a860:
  do {
    iVar3 = func_0x00011ca363ec(*pxVar2,auStack_c);
  } while (iVar3 < 1);
  iVar11 = -1;
  uVar1 = auStack_c[0];
  if (iStack_8 == 2) {
    iVar8 = iRam000000011d40ab98 + (int8)(int4)(int2)auStack_c[0] * 0x2d0;
    uVar1 = *(uint2 *)(iVar8 + 0x50);
    iVar11 = (int4)*(int2 *)(iVar8 + 4);
  }
  uVar10 = (uint4)uVar1;
  if ((((*puRam000000011d40aba0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40aba8 >> 3 & 1) != 0)) &&
     (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
    (*pcVar9)(xRam000000011d40abc0,xRam000000011d40abb8,0x13fc,xRam000000011d40abb0,*pxRam000000011d40ab90,uVar10,
              iVar11,iStack_8,iVar3);
  }
  iVar8 = iRam000000011d40abc8;
  iVar12 = (int8)(int4)uVar10;
  iVar3 = *(int4 *)(iRam000000011d40abc8 + iVar12 * 0x2e0);
  if (iVar3 != 5) goto code_r0x00011d40a8dc;
  iVar3 = func_0x00011d3fbdb0(uVar10,0x11);
  if (iVar3 != 0) {
    if ((((*puRam000000011d40aba0 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d40aba8 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
code_r0x00011d40aab0:
      iVar3 = *(int4 *)(iVar8 + iVar12 * 0x2e0);
    }
    else {
      (*pcVar9)(xRam000000011d40abf8,xRam000000011d40abd0,0x1432,xRam000000011d40abb0,uVar10);
      iVar3 = *(int4 *)(iVar8 + iVar12 * 0x2e0);
    }
    goto code_r0x00011d40a8dc;
  }
  if ((((*puRam000000011d40aba0 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40aba8 >> 3 & 1) != 0)) &&
     (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
    (*pcVar9)(xRam000000011d40abd8,xRam000000011d40abd0,0x141e,xRam000000011d40abb0,uVar10);
  }
  uVar4 = func_0x00011d3fbdb0(uVar10,0xb);
  uVar5 = func_0x00011d3fbdb0(uVar10,5);
  uVar6 = func_0x00011d3fbdb0(uVar10,3);
  uVar7 = func_0x00011d3fbdb0(uVar10,0xe);
  iVar8 = iRam000000011d40abc8;
  uVar4 = uVar6 | uVar7 | uVar4 | uVar5;
  if (uVar4 != 0) {
    if (((*puRam000000011d40aba0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40aba8 >> 2 & 1) != 0)) {
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 != (code *)0x0) {
        (*pcVar9)(xRam000000011d40abe8,0x142a,xRam000000011d40abe0,xRam000000011d40abd0,0x142a,xRam000000011d40abb0,
                  uVar10,uVar4);
      }
      if ((((*puRam000000011d40aba0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40aba8 >> 2 & 1) != 0)) &&
         (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
        (*pcVar9)(xRam000000011d40ac00,0x1401,xRam000000011d40abe0,xRam000000011d40abb8,0x1401,xRam000000011d40abb0,
                  uVar10);
      }
    }
    func_0x00011ca36de4();
    return;
  }
  *(xunknown4 *)(iRam000000011d40abc8 + iVar12 * 0x2e0) = 6;
  if (((*puRam000000011d40aba0 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40aba8 >> 3 & 1) != 0)) {
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) goto code_r0x00011d40aab0;
    (*pcVar9)(xRam000000011d40abf0,xRam000000011d40abd0,0x142f,xRam000000011d40abb0,uVar10);
    iVar3 = *(int4 *)(iVar8 + iVar12 * 0x2e0);
    goto code_r0x00011d40a8dc;
  }
  goto code_r0x00011d40a8e4;
code_r0x00011d40a8dc:
  if (iVar3 == 6) {
code_r0x00011d40a8e4:
    *(xunknown4 *)(iRam000000011d40abc8 + iVar12 * 0x2e0) = 0;
  }
  goto code_r0x00011d40a860;
}
