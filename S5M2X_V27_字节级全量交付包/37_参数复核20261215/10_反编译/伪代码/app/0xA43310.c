
void F_A43310(xunknown4 param_1)

{
  uint1 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  xunknown4 xVar4;
  int2 iVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint4 uVar8;
  int4 iVar9;
  code *pcVar10;
  char *pcVar11;
  int8 iVar12;
  uint1 uVar13;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d479970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479978 >> 3 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    (*pcVar10)(xRam000000011d479990,xRam000000011d479988,0xed9,xRam000000011d479980,1);
  }
  iVar12 = iRam000000011d479998 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar12 + 8) != 1) {
    if ((((*puRam000000011d479970 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d4799a8,0xedf,xRam000000011d4799a0,xRam000000011d479988,0xedf,xRam000000011d479980,
                 param_1,*(xunknown4 *)(iVar12 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar4 = *(xunknown4 *)(iRam000000011d4799b0 + 4);
code_r0x00011d4793e0:
  do {
    func_0x00011ca364bc(xVar4,0x1ff,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar4,~uStack_4);
    uVar8 = uStack_4;
    if ((uStack_4 & 0xff) != 0) goto code_r0x00011d479428;
  } while ((uStack_4 >> 8 & 1) == 0);
  goto code_r0x00011d479418;
code_r0x00011d479428:
  iVar5 = *(int2 *)(iRam000000011d4799b8 + 2);
  uVar13 = 0;
  if ((uStack_4 & 1) != 0) {
    if ((((*puRam000000011d479970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479978 >> 3 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d4799c8,xRam000000011d4799c0,0x1002,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + (int8)(int4)iVar5 * 0x2d0 + 4),1);
    }
    iVar9 = func_0x00011d417a80((int4)iVar5);
    if ((((iVar9 == 0) || ((*puRam000000011d479970 & 1) == 0)) || ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) == 0))
       || (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = 1;
    }
    else {
      (*pcVar10)(xRam000000011d4799d0,0x1010,xRam000000011d4799a0,xRam000000011d4799c0,0x1010,xRam000000011d479980,1);
      uVar13 = 1;
    }
  }
  iVar12 = (int8)(int4)iVar5;
  if (((uVar8 & 0xffffff) >> 1 & 1) != 0) {
    if ((((*puRam000000011d479970 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479978 >> 3 & 1) == 0)) ||
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = uVar13 | 2;
    }
    else {
      (*pcVar10)(xRam000000011d4799d8,xRam000000011d4799c0,0x1016,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
      uVar13 = uVar13 | 2;
    }
  }
  if (((uVar8 & 0xffffff) >> 2 & 1) != 0) {
    if ((((*puRam000000011d479970 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479978 >> 3 & 1) == 0)) ||
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = uVar13 | 4;
    }
    else {
      (*pcVar10)(xRam000000011d4799e0,xRam000000011d4799c0,0x101c,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
      uVar13 = uVar13 | 4;
    }
  }
  if (((uVar8 & 0xffffff) >> 3 & 1) != 0) {
    if ((((*puRam000000011d479970 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) == 0)) ||
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = uVar13 | 8;
    }
    else {
      (*pcVar10)(xRam000000011d4799e8,0x1022,xRam000000011d4799a0,xRam000000011d4799c0,0x1022,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
      uVar13 = uVar13 | 8;
    }
  }
  if (((uVar8 & 0xffffff) >> 4 & 1) != 0) {
    if ((((*puRam000000011d479970 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) == 0)) ||
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = uVar13 | 0x10;
    }
    else {
      (*pcVar10)(xRam000000011d4799f0,0x1028,xRam000000011d4799a0,xRam000000011d4799c0,0x1028,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
      uVar13 = uVar13 | 0x10;
    }
  }
  if (((uVar8 & 0xffffff) >> 5 & 1) != 0) {
    if ((((*puRam000000011d479970 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) == 0)) ||
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = uVar13 | 0x20;
    }
    else {
      (*pcVar10)(xRam000000011d4799f8,0x102e,xRam000000011d4799a0,xRam000000011d4799c0,0x102e,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
      uVar13 = uVar13 | 0x20;
    }
  }
  if (((uVar8 & 0xffffff) >> 6 & 1) != 0) {
    if ((((*puRam000000011d479970 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) == 0)) ||
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
      uVar13 = uVar13 | 0x40;
    }
    else {
      (*pcVar10)(xRam000000011d479a00,0x1034,xRam000000011d4799a0,xRam000000011d4799c0,0x1034,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
      uVar13 = uVar13 | 0x40;
    }
  }
  if (((uVar8 & 0xffffff) >> 7 & 1) != 0) {
    if ((((*puRam000000011d479970 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479978 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d479a08,0x103a,xRam000000011d4799a0,xRam000000011d4799c0,0x103a,xRam000000011d479980,
                 (int8)*(int2 *)(iRam000000011d479998 + iVar12 * 0x2d0 + 4),1);
    }
    uVar13 = uVar13 | 0x80;
  }
  pcVar11 = *(char **)(iRam000000011d479998 + iVar12 * 0x2d0 + 0x28);
  uVar1 = *pcVar11 != '\0' | 2;
  if (pcVar11[1] == '\0') {
    uVar1 = *pcVar11 != '\0';
  }
  uVar3 = (pcVar11[2] != '\0') << 2;
  uVar2 = uVar3 | 8;
  if (pcVar11[3] == '\0') {
    uVar2 = uVar3;
  }
  uVar6 = (pcVar11[4] != '\0') << 4;
  uVar3 = uVar6 | 0x20;
  if (pcVar11[5] == '\0') {
    uVar3 = uVar6;
  }
  uVar7 = (pcVar11[6] != '\0') << 6;
  uVar6 = uVar7 | 0x80;
  if (pcVar11[7] == '\0') {
    uVar6 = uVar7;
  }
  uVar13 = (uVar6 | uVar3 | uVar2 | uVar1) & uVar13;
  if (uVar13 != 0) {
    func_0x00011d40b260((int4)iVar5,0x12,uVar13);
  }
  if ((uStack_4 >> 8 & 1) != 0) {
code_r0x00011d479418:
    func_0x00011d476760(*(xunknown2 *)(iRam000000011d4799b8 + 2));
  }
  goto code_r0x00011d4793e0;
}
