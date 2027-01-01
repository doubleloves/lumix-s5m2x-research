
void F_937050(int8 param_1)

{
  int4 iVar1;
  int8 iVar2;
  uint4 *puVar3;
  bool bVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  uint1 uVar8;
  uint1 uVar9;
  uint1 uVar10;
  int4 iVar11;
  xunknown4 xVar12;
  uint4 uVar13;
  int4 iVar14;
  char *pcVar15;
  int8 iVar16;
  uint4 uStack_4;
  
  iVar11 = func_0x00011d370900();
  cVar5 = func_0x00011d378ab0();
  uVar9 = 1;
  if (cVar5 != '\0') {
    uVar9 = func_0x00011d370df0();
  }
  xVar12 = func_0x00011d370930();
  func_0x00011d370e20(uVar9);
  if (iVar11 == 1) {
code_r0x00011d36d0ac:
    uVar13 = func_0x00011d36ca80(iVar11,xVar12);
    *puRam000000011d36d508 = uVar13;
  }
  else if (iVar11 == 0) {
    func_0x00011d370a40();
    uVar13 = func_0x00011d36ca80(0,xVar12);
    *puRam000000011d36d508 = uVar13;
  }
  else {
    if (iVar11 == 2) goto code_r0x00011d36d0ac;
    func_0x00011d269dc0(0x1224);
  }
  cVar5 = *pcRam000000011d36d510;
  uVar10 = 0;
  iVar11 = *(int4 *)(iRam000000011d36d518 + 0xd3c);
  iVar1 = *(int4 *)(iRam000000011d36d518 + 0xd40);
  cVar6 = func_0x00011d26de30();
  if (cVar6 == '\0') {
    uVar10 = func_0x00011d26def0();
    uVar10 = uVar10 ^ 1;
    cVar6 = func_0x00011d26ded0();
    iVar14 = *(int4 *)(iRam000000011d36d518 + 0xd64);
  }
  else {
    cVar6 = func_0x00011d26ded0();
    iVar14 = *(int4 *)(iRam000000011d36d518 + 0xd64);
  }
  uVar8 = 0;
  if (iVar14 == 1) {
    uVar8 = func_0x00011d26da70();
    uVar8 = uVar8 ^ 1;
    iVar14 = *(int4 *)(iRam000000011d36d518 + 0xd64);
  }
  if (iVar14 - 5U < 2) {
    uVar13 = func_0x00011d26da40();
    uStack_4 = uVar13 & 0xff ^ 1;
  }
  else {
    uStack_4 = 0;
  }
  cVar7 = func_0x00011d26de30();
  if (((((cVar7 == '\0') || (cVar7 = func_0x00011d26e970(), cVar7 == '\0')) ||
       (cVar7 = func_0x00011d26d9e0(0xf), cVar7 == '\0')) ||
      ((cVar7 = func_0x00011d26dde0(0xf), cVar7 != '\0' || (*(int4 *)(iRam000000011d36d520 + 4) != 2)))) &&
     (uVar10 == 0)) {
code_r0x00011d36d144:
    if ((iVar11 == 3 && iVar1 == 1) && cVar5 != '\0') goto code_r0x00011d36d280;
    uVar10 = 0;
    uVar13 = *puRam000000011d36d508;
    iVar11 = *(int4 *)(iRam000000011d36d518 + 0xd3c);
    cVar5 = func_0x00011d26de30();
    if (cVar5 == '\0') {
      uVar10 = func_0x00011d26def0();
      uVar10 = uVar10 ^ 1;
    }
    uVar8 = func_0x00011d26ded0();
    cVar5 = *(char *)(param_1 + 0x161);
    bVar4 = false;
    if (*(int4 *)(iRam000000011d36d530 + 0xc) != 1) {
      bVar4 = *(int4 *)(iRam000000011d36d518 + 0xd3c) == 2;
    }
    cVar6 = func_0x00011d378e70();
    if (((cVar6 != '\0' || (uVar9 & 1) != 0) || (cVar6 = func_0x00011d38cac0(), cVar6 != '\0')) ||
       ((cVar6 = func_0x00011d370e60(), cVar6 != '\0' ||
        ((cVar6 = func_0x00011d2768c0(0xd), cVar6 != '\0' || (cVar6 = func_0x00011d2768c0(0xe), cVar6 != '\0')))))) {
code_r0x00011d36d1c4:
      *(xunknown4 *)(iRam000000011d36d518 + 0xd38) = 2;
      *pxRam000000011d36d528 = 1;
      *pcRam000000011d36d510 = '\0';
      pcVar15 = *(char **)(param_1 + 0x210);
      iVar2 = iRam000000011d36d518;
      goto joined_r0x00011d36d2a4;
    }
    if (uVar13 < 2) {
      if (*(char *)(iRam000000011d36d518 + 0xcd5) == '\0') {
        if (uVar13 != 1) goto code_r0x00011d36d494;
        cVar5 = func_0x00011d26c150();
        if (((cVar5 != '\0') || (cVar5 = func_0x00011d26c1a0(), cVar5 != '\0')) ||
           (((uVar10 & (uVar8 ^ 1)) != 0 && (iVar11 == 2)))) goto code_r0x00011d36d1c4;
code_r0x00011d36d420:
        cVar5 = func_0x00011d379220();
        if ((cVar5 == '\0') && (cVar5 = func_0x00011d1e69e0(), cVar5 == '\0')) {
code_r0x00011d36d438:
          cVar5 = func_0x00011cd4f000();
          if (cVar5 == '\0') goto code_r0x00011d36d444;
        }
      }
      goto code_r0x00011d36d1c4;
    }
code_r0x00011d36d494:
    if ((uVar10 & (uVar8 ^ 1)) != 0) {
      if (iVar11 == 2) goto code_r0x00011d36d1c4;
      if (uVar13 == 1) goto code_r0x00011d36d420;
    }
    if (bVar4 && uVar13 == 3) goto code_r0x00011d36d1c4;
    if (uVar13 == 3) {
      if ((cVar5 == '\0' && *(char *)(iRam000000011d36d518 + 0xcd8) == '\x01') ||
         ((*(char *)(iRam000000011d36d518 + 0xcd8) != '\0' &&
          ((*(uint4 *)(*(int8 *)(iRam000000011d36d518 + 0xc98) + 4) & 0xfffffffd) == 1)))) goto code_r0x00011d36d1c4;
    }
    else if (uVar13 == 1) goto code_r0x00011d36d438;
code_r0x00011d36d444:
    iVar2 = iRam000000011d36d518;
    puVar3 = puRam000000011d36d508;
    *pxRam000000011d36d528 = 0;
    *pcRam000000011d36d510 = '\0';
    uVar13 = *puVar3;
    *(uint4 *)(iVar2 + 0xd38) = uVar13;
    if ((uVar13 == 1) && (*pxRam000000011d36d538 = 0, *(int4 *)(iVar2 + 0xd3c) == 3)) {
      func_0x00011d269dc0(0x1215);
    }
  }
  else {
    uStack_4 = uStack_4 & 1;
    if (cVar6 != '\0' || uVar8 != 0) {
      uStack_4 = 1;
    }
    uStack_4 = uStack_4 ^ 1;
    if (iVar11 == 2) {
      uStack_4 = 0;
    }
    if (uStack_4 == 0) goto code_r0x00011d36d144;
code_r0x00011d36d280:
    *(xunknown4 *)(iRam000000011d36d518 + 0xd38) = 0;
    *pxRam000000011d36d528 = 0;
    *pcRam000000011d36d510 = '\x01';
  }
  pcVar15 = *(char **)(param_1 + 0x210);
  iVar2 = iRam000000011d36d518;
joined_r0x00011d36d2a4:
  iRam000000011d36d518 = iVar2;
  if (pcVar15 == (char *)0x0) {
    *(xunknown1 *)(iVar2 + 0xd70) = 0;
    *(xunknown1 *)(iVar2 + 0xd71) = 0;
  }
  else {
    cVar5 = *pcVar15;
    *(char *)(iVar2 + 0xd70) = cVar5;
    *(xunknown1 *)(iVar2 + 0xd71) = *(xunknown1 *)(*(int8 *)(param_1 + 0x210) + 0x10);
    if ((cVar5 != '\0') && (iVar16 = *(int8 *)(param_1 + 0x210), iVar16 != 0)) {
      *(xunknown4 *)(iVar2 + 0xd74) = *(xunknown4 *)(iVar16 + 4);
      *(xunknown4 *)(iVar2 + 0xd78) = *(xunknown4 *)(iVar16 + 8);
      *(xunknown4 *)(iVar2 + 0xd7c) = *(xunknown4 *)(iVar16 + 0xc);
      return;
    }
  }
  return;
}
