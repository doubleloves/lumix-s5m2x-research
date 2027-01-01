
void F_A54B70(xunknown4 param_1)

{
  uint1 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  xunknown4 xVar4;
  uint4 uVar5;
  uint1 uVar6;
  int4 iVar7;
  int4 iVar8;
  code *pcVar9;
  char *pcVar10;
  int8 iVar11;
  uint1 uVar12;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d48b068 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48b070 >> 3 & 1) != 0)) &&
     (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
    (*pcVar9)(xRam000000011d48b088,xRam000000011d48b080,0xeef,xRam000000011d48b078,1);
  }
  iVar11 = iRam000000011d48b090 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar11 + 8) != 1) {
    if ((((*puRam000000011d48b068 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48b070 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d48b0a0,0xef5,xRam000000011d48b098,xRam000000011d48b080,0xef5,xRam000000011d48b078,
                param_1,*(xunknown4 *)(iVar11 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar4 = *(xunknown4 *)(iRam000000011d48b0a8 + 4);
code_r0x00011d48ac38:
  do {
    func_0x00011ca364bc(xVar4,0x101,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar4,~uStack_4);
    if ((uStack_4 & 1) != 0) goto code_r0x00011d48ac80;
  } while ((uStack_4 >> 8 & 1) == 0);
  goto code_r0x00011d48ac6c;
code_r0x00011d48ac80:
  iVar11 = iRam000000011d48b090 + (int8)*(int2 *)(iRam000000011d48b0b0 + 2) * 0x2d0;
  uVar5 = *(uint4 *)(iVar11 + 0x154);
  iVar7 = (int4)(int2)*(xunknown4 *)(iVar11 + 0x158);
  uVar12 = 0;
  *(xunknown4 *)(iVar11 + 0x154) = 0;
  if ((uVar5 >> 8 & 1) != 0) {
    if ((((*puRam000000011d48b068 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48b070 >> 3 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d48b0c0,xRam000000011d48b0b8,0x100c,xRam000000011d48b078,1);
    }
    iVar8 = func_0x00011d417a80(iVar7);
    if ((((iVar8 == 0) || ((*puRam000000011d48b068 & 1) == 0)) || ((*(uint2 *)*pxRam000000011d48b070 >> 2 & 1) == 0))
       || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = 1;
    }
    else {
      (*pcVar9)(xRam000000011d48b0c8,0x1019,xRam000000011d48b098,xRam000000011d48b0b8,0x1019,xRam000000011d48b078,1);
      uVar12 = 1;
    }
  }
  if ((uVar5 >> 9 & 1) != 0) {
    if ((((*puRam000000011d48b068 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48b070 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 2;
    }
    else {
      (*pcVar9)(xRam000000011d48b0d0,xRam000000011d48b0b8,0x101f,xRam000000011d48b078,1);
      uVar12 = uVar12 | 2;
    }
  }
  if ((uVar5 >> 10 & 1) != 0) {
    if ((((*puRam000000011d48b068 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48b070 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 4;
    }
    else {
      (*pcVar9)(xRam000000011d48b0d8,xRam000000011d48b0b8,0x1025,xRam000000011d48b078,1);
      uVar12 = uVar12 | 4;
    }
  }
  if ((uVar5 >> 0xb & 1) != 0) {
    if ((((*puRam000000011d48b068 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48b070 >> 2 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 8;
    }
    else {
      (*pcVar9)(xRam000000011d48b0e0,0x102b,xRam000000011d48b098,xRam000000011d48b0b8,0x102b,xRam000000011d48b078,1);
      uVar12 = uVar12 | 8;
    }
  }
  if ((uVar5 >> 0xc & 1) != 0) {
    if ((((*puRam000000011d48b068 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48b070 >> 2 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 0x10;
    }
    else {
      (*pcVar9)(xRam000000011d48b0e8,0x1031,xRam000000011d48b098,xRam000000011d48b0b8,0x1031,xRam000000011d48b078,1);
      uVar12 = uVar12 | 0x10;
    }
  }
  if ((uVar5 >> 0xd & 1) != 0) {
    if ((((*puRam000000011d48b068 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48b070 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d48b0f0,0x1037,xRam000000011d48b098,xRam000000011d48b0b8,0x1037,xRam000000011d48b078,1);
    }
    uVar12 = uVar12 | 0x20;
  }
  pcVar10 = *(char **)(iRam000000011d48b090 + (int8)iVar7 * 0x2d0 + 0x28);
  uVar1 = *pcVar10 != '\0' | 2;
  if (pcVar10[1] == '\0') {
    uVar1 = *pcVar10 != '\0';
  }
  uVar3 = (pcVar10[2] != '\0') << 2;
  uVar2 = uVar3 | 8;
  if (pcVar10[3] == '\0') {
    uVar2 = uVar3;
  }
  uVar6 = (pcVar10[4] != '\0') << 4;
  uVar3 = uVar6 | 0x20;
  if (pcVar10[5] == '\0') {
    uVar3 = uVar6;
  }
  uVar12 = (uVar1 | uVar2 | uVar3) & uVar12;
  if (uVar12 != 0) {
    func_0x00011d40b260(iVar7,0x13,uVar12);
  }
  if ((uStack_4 >> 8 & 1) != 0) {
code_r0x00011d48ac6c:
    func_0x00011d4874a0(*(xunknown2 *)(iRam000000011d48b0f8 + 0x38));
  }
  goto code_r0x00011d48ac38;
}
