
void F_3465C0(void)

{
  char cVar1;
  xunknown8 xVar2;
  char *pcVar3;
  char cVar4;
  uint4 uVar5;
  int8 iVar6;
  int8 iVar7;
  char cVar8;
  int4 iVar9;
  char acStack_2c [4];
  xunknown4 xStack_28;
  xunknown4 xStack_24;
  int4 iStack_20;
  xunknown1 xStack_1c;
  xunknown1 xStack_18;
  xunknown4 xStack_14;
  int8 iStack_10;
  xunknown1 axStack_8 [8];
  
  acStack_2c[0] = '\0';
  iVar6 = func_0x00011cdb39e0();
  cVar4 = func_0x00011cdb1d30();
  xVar2 = xRam000000011cd7ca18;
  iStack_10 = iVar6;
  if (cVar4 == '\0') {
code_r0x00011cd7c5ec:
    iVar9 = 0;
    iStack_10 = *piRam000000011cd7ca10;
    if (*piRam000000011cd7ca10 == 0) {
      iStack_10 = iVar6;
    }
  }
  else {
    uVar5 = func_0x00011d272ca0(xRam000000011cd7ca18);
    if (uVar5 < 0x1f) {
      iVar9 = 1;
    }
    else if ((((*(int4 *)(iRam000000011cd7ca20 + 0xd64) != 6) && (cVar4 = func_0x00011d272110(xVar2), cVar4 == '\0'))
             || ((*(uint4 *)(iRam000000011cd7ca20 + 0x1764) >> 8 & 0x7f) != 3)) ||
            (iVar9 = 1, (*(uint4 *)(iRam000000011cd7ca20 + 0x1764) & 0x7f) != 1)) {
      if (*(int4 *)(iVar6 + 0x78) == 0) goto code_r0x00011cd7c5ec;
      iVar9 = 1;
    }
  }
  cVar4 = *(char *)(iRam000000011cd7ca20 + 0x1d);
  if (*(char *)(iRam000000011cd7ca28 + 0x104) != '\0') {
    cVar8 = *(char *)(iRam000000011cd7ca20 + 0xcdd);
    *piRam000000011cd7ca10 = iVar6;
    *pcRam000000011cd7ca30 = cVar8;
    *pcRam000000011cd7ca38 = cVar4;
    goto code_r0x00011cd7c644;
  }
  if (((*(uint1 *)(iRam000000011cd7ca40 + 0x706) >> 2 & 1) == 0) && (cVar4 == '\0')) {
    if ((*pcRam000000011cd7ca38 != '\0') || (*(int4 *)(iRam000000011cd7ca20 + 0xca0) != 0)) {
      cVar8 = *(char *)(iRam000000011cd7ca20 + 0xcdd);
      goto code_r0x00011cd7c6b4;
    }
    if (*(int4 *)(iStack_10 + 0x6c) == *piRam000000011cd7ca48) {
      cVar8 = *(char *)(iRam000000011cd7ca20 + 0xcdd);
      goto code_r0x00011cd7c6b4;
    }
    if (iVar9 == 0) {
      if (*pcRam000000011cd7ca30 == '\0') {
        cVar8 = *(char *)(iRam000000011cd7ca20 + 0xcdd);
        cVar4 = '\0';
        goto code_r0x00011cd7c6b4;
      }
    }
    else if (*(char *)(iRam000000011cd7ca20 + 0xcdd) == '\0') {
      cVar4 = '\0';
      cVar8 = '\0';
      goto code_r0x00011cd7c6b4;
    }
    iVar7 = func_0x00011d26cae0(*(xunknown4 *)(iStack_10 + 0x70));
    if (((*(int2 *)(iVar7 + 0x120) == 0x101) &&
        (cVar4 = func_0x00011d27f730(), iVar7 = iRam000000011cd7ca20, cVar4 == '\0')) &&
       (2 < *(int4 *)(iRam000000011cd7ca20 + 0xd64) - 1U)) {
      xStack_18 = 0;
      *piRam000000011cd7ca48 = *(int4 *)(iStack_10 + 0x6c);
      if (*(int4 *)(iVar7 + 0xca8) == 5) {
        xStack_1c = true;
      }
      else {
        xStack_1c = *(char *)(iRam000000011cd7ca50 + 0x10a) == '\x01';
      }
      xStack_14 = 0;
      iStack_20 = iVar9;
      func_0x00011cdbb9d0(axStack_8);
      func_0x00011cdaf800(&iStack_20);
    }
    cVar4 = *(char *)(iRam000000011cd7ca20 + 0xcdd);
    cVar8 = *(char *)(iRam000000011cd7ca20 + 0x1d);
    cVar1 = *(char *)(iRam000000011cd7ca28 + 0x104);
    *piRam000000011cd7ca10 = iVar6;
    *pcRam000000011cd7ca30 = cVar4;
    *pcRam000000011cd7ca38 = cVar8;
    if (cVar1 != '\0') goto code_r0x00011cd7c644;
  }
  else {
    cVar8 = *(char *)(iRam000000011cd7ca20 + 0xcdd);
code_r0x00011cd7c6b4:
    *piRam000000011cd7ca10 = iVar6;
    *pcRam000000011cd7ca30 = cVar8;
    *pcRam000000011cd7ca38 = cVar4;
  }
  pcVar3 = pcRam000000011cd7ca58;
  if (*(char *)(iRam000000011cd7ca20 + 0xd70) == '\0') {
    if (*(char *)(iRam000000011cd7ca20 + 0xcd5) != '\0') {
      *pcRam000000011cd7ca58 = '\0';
    }
    goto code_r0x00011cd7c644;
  }
  if (*pcRam000000011cd7ca58 == '\0') {
    acStack_2c[0] = '\x01';
    acStack_2c[1] = 1;
    xStack_28 = func_0x00011d2d0e20();
    xStack_24 = func_0x00011d2d0e40();
    func_0x00011cd80520(acStack_2c);
    *pcVar3 = '\x01';
    goto code_r0x00011cd7c644;
  }
  if (*pcRam000000011cd7ca60 == '\0') {
    if ((*(char *)(iRam000000011cd7ca20 + 0xd71) != '\0') && (*pcRam000000011cd7ca68 != '\0'))
    goto code_r0x00011cd7c8fc;
code_r0x00011cd7c898:
    acStack_2c[0] = *pcRam000000011cd7ca70;
    acStack_2c[1] = 1;
  }
  else if ((*(char *)(iRam000000011cd7ca20 + 0xd71) == '\0') || (*pcRam000000011cd7ca68 == '\0')) {
    if ((((*(uint1 *)(*(int8 *)(iRam000000011cd7ca40 + 0x7b8) + 1) >> 3 & 1) != 0) ||
        (*(char *)(iRam000000011cd7ca28 + 0x106) != '\0')) ||
       (uVar5 = func_0x00011d272ca0(xRam000000011cd7ca18), uVar5 < 0x3d)) goto code_r0x00011cd7c898;
    acStack_2c[0] = '\0';
    acStack_2c[1] = 0;
  }
  else {
code_r0x00011cd7c8fc:
    acStack_2c[0] = '\x01';
    acStack_2c[1] = 1;
  }
  xStack_28 = func_0x00011d2d0e20();
  xStack_24 = func_0x00011d2d0e40();
  func_0x00011cd80520(acStack_2c);
  *pcRam000000011cd7ca58 = '\x01';
code_r0x00011cd7c644:
  if (*(char *)(iRam000000011cd7ca20 + 0xd71) == '\0') {
    *pcRam000000011cd7ca68 = *pcRam000000011cd7ca70;
  }
  if (acStack_2c[0] != '\0') {
    *pcRam000000011cd7ca70 = '\0';
  }
  return;
}
