
void F_37D5C0(void)

{
  int4 iVar1;
  int4 iVar2;
  uint1 uVar3;
  uint2 uVar4;
  int2 iVar5;
  uint1 *puVar6;
  char *pcVar7;
  char cVar8;
  xunknown2 xVar9;
  int2 iVar10;
  xunknown4 xVar11;
  int8 iVar12;
  int8 iVar13;
  xunknown8 xVar14;
  int8 iVar15;
  uint8 uVar16;
  xunknown1 axStack_30 [16];
  char acStack_20 [16];
  char acStack_10 [16];
  
  pcVar7 = pcRam000000011cdb3978;
  uVar4 = *(uint2 *)(iRam000000011cdb3970 + 0x4a);
  iVar2 = *(int4 *)(iRam000000011cdb3970 + 0x38);
  if (*pcRam000000011cdb3978 == '\0') {
    *puRam000000011cdb3980 = 0;
    *puRam000000011cdb3988 = 0;
    *pcVar7 = '\x01';
  }
  if (*pcRam000000011cdb3990 == '\0') {
code_r0x00011cdb366c:
    cVar8 = func_0x00011d27f730();
    puVar6 = puRam000000011cdb3988;
  }
  else {
    iVar12 = iRam000000011cdb3998 + (uint8)*puRam000000011cdb3980 * 0x3498;
    if (*(int4 *)(iVar12 + 0x78) != 0) {
      iVar1 = *(int4 *)(iVar12 + 0x78) + 1;
      *(int4 *)(iVar12 + 0x7c) = *(int4 *)(iVar12 + 0x80) + (iVar2 - *(int4 *)(iVar12 + 0x80)) * iVar1;
      iVar1 = (uint4)*(uint2 *)(iVar12 + 0x8a) + ((uint4)uVar4 - (uint4)*(uint2 *)(iVar12 + 0x8a)) * iVar1;
      if (iVar1 < 0) {
        iVar1 = 0;
      }
      *(int2 *)(iVar12 + 0x88) = (int2)iVar1;
      goto code_r0x00011cdb366c;
    }
    *(uint2 *)(iVar12 + 0x88) = uVar4;
    *(int4 *)(iVar12 + 0x7c) = iVar2;
    cVar8 = func_0x00011d27f730();
    puVar6 = puRam000000011cdb3988;
  }
  puRam000000011cdb3988 = puVar6;
  if (cVar8 != '\0') {
    *pcRam000000011cdb3990 = '\0';
    return;
  }
  if (*(char *)(iRam000000011cdb39a0 + 0xcdd) != '\0') {
    uVar3 = *puVar6;
    *puRam000000011cdb3980 = uVar3;
    uVar3 = uVar3 + 1;
    if (7 < uVar3) {
      uVar3 = 0;
    }
    *puVar6 = uVar3;
  }
  iVar12 = iRam000000011cdb39a0;
  iVar13 = func_0x00011d26cae0(*(xunknown4 *)(iRam000000011cdb39a0 + 0xcc4));
  if ((*(char *)(iVar12 + 0xcdd) != '\0') || (*(char *)(iVar13 + 0x130) != '\0')) {
    uVar3 = *puRam000000011cdb3988;
    xVar9 = func_0x00011cd89ba0();
    iVar12 = iRam000000011cdb3998 + (uint8)uVar3 * 0x3498;
    *(xunknown2 *)(iVar12 + 0x6a) = xVar9;
    xVar9 = func_0x00011cd8cac0(*(xunknown2 *)(iRam000000011cdb39a0 + 0x144a));
    *(xunknown2 *)(iVar12 + 0x68) = xVar9;
    cVar8 = func_0x00011d1c47f0();
    *(char *)(iVar12 + 0x58) = cVar8;
    if (cVar8 == '\x01') {
      xVar11 = func_0x00011d1cc6d0();
      xVar14 = func_0x00011d1c4590(uVar4,xVar11);
      *(xunknown8 *)(iVar12 + 0x60) = xVar14;
    }
    iVar12 = iRam000000011cdb3998;
    iVar13 = iRam000000011cdb3998 + (uint8)uVar3 * 0x3498;
    *(uint2 *)(iVar13 + 0x8c) = uVar4;
    cVar8 = *(char *)(iRam000000011cdb39a0 + 0xcdd);
    *(int4 *)(iVar13 + 0x84) = iVar2;
    if (cVar8 == '\0') {
      cVar8 = *(char *)(iRam000000011cdb39a0 + 0xcdc);
      iVar12 = iRam000000011cdb39a0;
      goto joined_r0x00011cdb37b0;
    }
    uVar16 = (uint8)*puRam000000011cdb3980;
    cVar8 = func_0x00011cd7ca80(*(xunknown4 *)(iVar12 + uVar16 * 0x3498 + 0x70));
    if (cVar8 != '\0') {
      func_0x00011d2e4ba0(xRam000000011cdb39a8,axStack_30,acStack_20,acStack_10);
      func_0x00011cdb2090(xRam000000011cdb39b8,axStack_30,acStack_20,iRam000000011cdb39b0,iVar12 + uVar16 * 0x3498,
                          iVar12 + uVar16 * 0x3498 + 0xc);
    }
    iVar12 = iRam000000011cdb3998;
    iVar13 = iRam000000011cdb3998 + uVar16 * 0x3498;
    *(uint2 *)(iVar13 + 0x8a) = uVar4;
    puVar6 = puRam000000011cdb39c0;
    xVar11 = *(xunknown4 *)(iVar12 + (uint8)*puRam000000011cdb3980 * 0x3498 + 0x6c);
    uVar3 = *puRam000000011cdb39c0 + 1;
    uVar16 = (uint8)uVar3;
    *(int4 *)(iVar13 + 0x80) = iVar2;
    if (uVar3 < 0x10) {
      *puVar6 = uVar3;
    }
    else {
      *puVar6 = 0;
      uVar16 = 0;
    }
    iVar12 = iRam000000011cdb39c8 + uVar16 * 0x96b8;
    *(xunknown1 *)(iRam000000011cdb39c8 + uVar16 * 0x96b8) = 0;
    *(xunknown4 *)(iVar12 + 4) = xVar11;
  }
  cVar8 = *(char *)(iRam000000011cdb39a0 + 0xcdc);
  iVar12 = iRam000000011cdb39a0;
joined_r0x00011cdb37b0:
  iRam000000011cdb39a0 = iVar12;
  if (cVar8 != '\0') {
    uVar3 = *puRam000000011cdb3988;
    xVar14 = func_0x00011cf1cfd0();
    iVar13 = iRam000000011cdb39b0;
    func_0x00011ca370a4(iRam000000011cdb39b0,xVar14,0xa0);
    iVar15 = iRam000000011cdb3998 + (uint8)uVar3 * 0x3498;
    *(xunknown4 *)(iVar15 + 0x6c) = *(xunknown4 *)(iVar12 + 0xcc0);
    *(xunknown4 *)(iVar15 + 0x70) = *(xunknown4 *)(iVar12 + 0xcc4);
    iVar5 = *(int2 *)(iVar13 + 0x18);
    *(xunknown4 *)(iVar15 + 0x78) = *(xunknown4 *)(iVar13 + 8);
    iVar10 = func_0x00011cd2f780(xRam000000011cdb39d0);
    iVar10 = iVar10 + iVar5;
    *(int2 *)(iVar15 + 0x90) = iVar10;
    *(xunknown2 *)(iVar15 + 0x8e) = 0x2d;
    *(bool *)(iVar15 + 0x93) = 0x4d5 < iVar10;
    *(xunknown1 *)(iVar15 + 0x94) = 0;
    func_0x00011cea99b0(acStack_20,acStack_10);
    if (acStack_20[0] != '\0') {
      acStack_10[0] = acStack_20[0];
    }
    *(char *)(iVar15 + 0x95) = acStack_10[0];
  }
  *pcRam000000011cdb3990 = *(char *)(iRam000000011cdb39a0 + 0xcdd);
  return;
}
