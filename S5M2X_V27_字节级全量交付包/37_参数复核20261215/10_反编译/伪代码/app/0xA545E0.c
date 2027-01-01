
void F_A545E0(xunknown4 param_1)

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
  if ((((*puRam000000011d48aad0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48aad8 >> 3 & 1) != 0)) &&
     (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
    (*pcVar9)(xRam000000011d48aaf0,xRam000000011d48aae8,0xe74,xRam000000011d48aae0,0);
  }
  iVar11 = iRam000000011d48aaf8 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar11 + 8) != 0) {
    if ((((*puRam000000011d48aad0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48aad8 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d48ab08,0xe7a,xRam000000011d48ab00,xRam000000011d48aae8,0xe7a,xRam000000011d48aae0,
                param_1,*(xunknown4 *)(iVar11 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar4 = *pxRam000000011d48ab10;
code_r0x00011d48a6a8:
  do {
    func_0x00011ca364bc(xVar4,0x101,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar4,~uStack_4);
    if ((uStack_4 & 1) != 0) goto code_r0x00011d48a6f0;
  } while ((uStack_4 >> 8 & 1) == 0);
  goto code_r0x00011d48a6dc;
code_r0x00011d48a6f0:
  iVar11 = iRam000000011d48aaf8 + (int8)*piRam000000011d48ab18 * 0x2d0;
  uVar12 = 0;
  uVar5 = *(uint4 *)(iVar11 + 0x154);
  iVar7 = (int4)(int2)*(xunknown4 *)(iVar11 + 0x158);
  *(xunknown4 *)(iVar11 + 0x154) = 0;
  if ((uVar5 & 1) != 0) {
    if ((((*puRam000000011d48aad0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48aad8 >> 3 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d48ab28,xRam000000011d48ab20,0xfce,xRam000000011d48aae0,0);
    }
    iVar8 = func_0x00011d417a80(iVar7);
    if ((((iVar8 == 0) || ((*puRam000000011d48aad0 & 1) == 0)) || ((*(uint2 *)*pxRam000000011d48aad8 >> 2 & 1) == 0))
       || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = 1;
    }
    else {
      (*pcVar9)(xRam000000011d48ab30,0xfdd,xRam000000011d48ab00,xRam000000011d48ab20,0xfdd,xRam000000011d48aae0,0);
      uVar12 = 1;
    }
  }
  if ((uVar5 >> 1 & 1) != 0) {
    if ((((*puRam000000011d48aad0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48aad8 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 2;
    }
    else {
      (*pcVar9)(xRam000000011d48ab38,xRam000000011d48ab20,0xfe4,xRam000000011d48aae0,0);
      uVar12 = uVar12 | 2;
    }
  }
  if ((uVar5 >> 2 & 1) != 0) {
    if ((((*puRam000000011d48aad0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48aad8 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 4;
    }
    else {
      (*pcVar9)(xRam000000011d48ab40,xRam000000011d48ab20,0xfea,xRam000000011d48aae0,0);
      uVar12 = uVar12 | 4;
    }
  }
  if ((uVar5 >> 3 & 1) != 0) {
    if ((((*puRam000000011d48aad0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48aad8 >> 2 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 8;
    }
    else {
      (*pcVar9)(xRam000000011d48ab48,0xff0,xRam000000011d48ab00,xRam000000011d48ab20,0xff0,xRam000000011d48aae0,0);
      uVar12 = uVar12 | 8;
    }
  }
  if ((uVar5 >> 4 & 1) != 0) {
    if ((((*puRam000000011d48aad0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48aad8 >> 2 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar12 = uVar12 | 0x10;
    }
    else {
      (*pcVar9)(xRam000000011d48ab50,0xff6,xRam000000011d48ab00,xRam000000011d48ab20,0xff6,xRam000000011d48aae0,0);
      uVar12 = uVar12 | 0x10;
    }
  }
  if ((uVar5 >> 5 & 1) != 0) {
    if ((((*puRam000000011d48aad0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48aad8 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d48ab58,0xffc,xRam000000011d48ab00,xRam000000011d48ab20,0xffc,xRam000000011d48aae0,0);
    }
    uVar12 = uVar12 | 0x20;
  }
  pcVar10 = *(char **)(iRam000000011d48aaf8 + (int8)iVar7 * 0x2d0 + 0x28);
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
code_r0x00011d48a6dc:
    func_0x00011d4874a0(*(xunknown2 *)(iRam000000011d48ab60 + 0x18));
  }
  goto code_r0x00011d48a6a8;
}
