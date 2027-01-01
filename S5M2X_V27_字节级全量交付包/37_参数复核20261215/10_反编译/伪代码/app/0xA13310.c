
void F_A13310(xunknown4 param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown4 *pxVar3;
  int4 iVar4;
  code *pcVar5;
  char *pcVar6;
  int8 iVar7;
  uint8 uVar8;
  uint4 uVar9;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4496f0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4496f8 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d449710,xRam000000011d449708,0x91d,xRam000000011d449700,0);
  }
  pxVar3 = pxRam000000011d449730;
  iVar7 = iRam000000011d449718 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar7 + 8) != 0) {
    if ((((*puRam000000011d4496f0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4496f8 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d449728,0x923,xRam000000011d449720,xRam000000011d449708,0x923,xRam000000011d449700,
                param_1,*(xunknown4 *)(iVar7 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  do {
    while( true ) {
      do {
        func_0x00011ca364bc(*pxVar3,0x610,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(*pxVar3,~uStack_4);
        uVar1 = uStack_4;
      } while ((uStack_4 & 0x610) == 0);
      uVar8 = (uint8)*piRam000000011d449738;
      uVar9 = uStack_4 & 0x10;
      *(xunknown4 *)(iRam000000011d449718 + uVar8 * 0x2d0 + 0x154) = 0;
      if ((uStack_4 >> 4 & 1) != 0) break;
code_r0x00011d4494f4:
      if ((uVar1 >> 9 & 1) != 0) {
        if ((((*puRam000000011d4496f0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4496f8 >> 3 & 1) == 0)) ||
           (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
          uVar9 = uVar9 | 0x20;
        }
        else {
          (*pcVar5)(xRam000000011d449760,xRam000000011d449740,0x9e6,xRam000000011d449700,0);
          uVar9 = uVar9 | 0x20;
        }
      }
      if ((uVar1 >> 10 & 1) != 0) {
        if ((((*puRam000000011d4496f0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4496f8 >> 3 & 1) != 0)) &&
           (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
          (*pcVar5)(xRam000000011d449768,xRam000000011d449740,0x9eb,xRam000000011d449700,0);
        }
        uVar9 = uVar9 | 0x200;
      }
      pcVar6 = *(char **)(iRam000000011d449718 + uVar8 * 0x2d0 + 0x28);
      uVar1 = *pcVar6 != '\0' | 0x20;
      if (pcVar6[1] == '\0') {
        uVar1 = (uint4)(*pcVar6 != '\0');
      }
      uVar2 = uVar1 | 0x200;
      if (pcVar6[2] == '\0') {
        uVar2 = uVar1;
      }
      if ((uVar9 & uVar2) != 0) {
        func_0x00011d40b260(uVar8 & 0xffffffff,0x1e,uVar9 & uVar2);
      }
    }
    if ((((*puRam000000011d4496f0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4496f8 >> 3 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d449748,xRam000000011d449740,0x9ce,xRam000000011d449700,0);
    }
    iVar4 = func_0x00011d4458f0(uVar8 & 0xffffffff,0);
    if (iVar4 == 0) {
      iVar4 = func_0x00011d417a80(uVar8 & 0xffffffff);
      if (((iVar4 != 0) && ((*puRam000000011d4496f0 & 1) != 0)) &&
         (((*(uint2 *)*pxRam000000011d4496f8 >> 2 & 1) != 0 &&
          (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)))) {
        (*pcVar5)(xRam000000011d449758,0x9e1,xRam000000011d449720,xRam000000011d449740,0x9e1,xRam000000011d449700,0);
      }
      uVar9 = 1;
      goto code_r0x00011d4494f4;
    }
    if ((((*puRam000000011d4496f0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4496f8 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d449750,0x9da,xRam000000011d449720,xRam000000011d449740,0x9da,xRam000000011d449700,
                (int8)*(int2 *)(iRam000000011d449718 + uVar8 * 0x2d0 + 4));
    }
  } while( true );
}
