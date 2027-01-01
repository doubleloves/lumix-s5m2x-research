
xunknown8 F_104D8D0(uint4 param_1,xunknown8 *param_2)

{
  int8 iVar1;
  xunknown8 *pxVar2;
  xunknown8 xVar3;
  char cVar4;
  uint2 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  code *pcVar8;
  uint4 uVar9;
  uint4 uVar10;
  int4 iVar11;
  uint4 uVar12;
  uint8 uVar13;
  int8 iVar14;
  uint4 uVar15;
  uint2 uVar16;
  int8 iVar17;
  int8 iVar18;
  int8 iVar19;
  uint4 uVar20;
  
  if (param_2 == (xunknown8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da83d90 >> 3 & 1) == 0) ||
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 == (code *)0x0)) {
      return 0x2000001;
    }
    (*pcVar8)(xRam000000011da83d98);
    return 0x2000001;
  }
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011da83d90 >> 3 & 1) == 0) {
      return 0x2000001;
    }
    pcVar8 = (code *)func_0x00011ca368dc();
    if (pcVar8 == (code *)0x0) {
      return 0x2000001;
    }
    (*pcVar8)(xRam000000011da83da0);
    return 0x2000001;
  }
  if (param_1 == 0) {
    uVar20 = 0;
  }
  else {
    if (param_1 == 1) {
      uVar20 = 1;
      uVar6 = 1;
      goto code_r0x00011da8399c;
    }
    uVar20 = 1;
  }
  uVar6 = 0;
code_r0x00011da8399c:
  uVar7 = uVar6;
  do {
    iVar19 = (int8)(int4)uVar6;
    iVar14 = iRam000000011da83da8 + iVar19 * 0x58;
    *(xunknown8 *)(iVar14 + 0x42) = *param_2;
    *(xunknown4 *)(iVar14 + 0x4a) = *(xunknown4 *)(param_2 + 1);
    *(uint2 *)(iVar14 + 0x46) = *(uint2 *)(iVar14 + 0x46) & 0xfffe;
    iVar18 = iRam000000011da83db8;
    if (*(char *)(iVar14 + 1) == '\x01') {
      uVar12 = (uint4)*(uint2 *)(iVar14 + 0x42);
      if (0x3f70 < *(uint2 *)(iVar14 + 0x42)) {
        uVar12 = 0x3f70;
      }
      uVar9 = (uint4)*(uint2 *)(iVar14 + 0x44);
      if (0x14b8 < *(uint2 *)(iVar14 + 0x44)) {
        uVar9 = 0x14b8;
      }
      uVar10 = (uint4)*(uint2 *)(iVar14 + 0x48);
      if (0x3fb8 < *(uint2 *)(iVar14 + 0x48)) {
        uVar10 = 0x3fb8;
      }
      if (uVar10 <= *(uint1 *)(iVar14 + 0x40) + 0x48) {
        uVar10 = *(uint1 *)(iVar14 + 0x40) + 0x48;
      }
      iVar18 = iRam000000011da83da8 + iVar19 * 0x58;
      uVar15 = (uint4)*(uint2 *)(iVar18 + 0x46);
      if (0x1518 < *(uint2 *)(iVar18 + 0x46)) {
        uVar15 = 0x1518;
      }
      if (uVar15 <= *(uint1 *)(iVar18 + 0x40) + 0x60) {
        uVar15 = *(uint1 *)(iVar18 + 0x40) + 0x60;
      }
      iVar18 = iRam000000011da83db0 + iVar19 * 0x1000;
      *(uint4 *)(iVar18 + 0xab8) = uVar12;
      *(uint4 *)(iVar18 + 0xab4) = uVar9;
      *(uint4 *)(iVar18 + 0xac0) = uVar10;
      *(uint4 *)(iVar18 + 0xabc) = uVar15;
      func_0x00011da82690(uVar7);
    }
    else {
      iVar17 = iVar19 * 8;
      iVar1 = iRam000000011da83db8 + iVar17;
      *(xunknown2 *)(iRam000000011da83db8 + iVar17) = *(xunknown2 *)(iVar14 + 0x44);
      *(xunknown2 *)(iVar1 + 2) = *(xunknown2 *)(iVar14 + 0x42);
      cVar4 = *(char *)(iVar14 + 0x2c);
      if (cVar4 == '\x02') {
        iVar11 = (uint4)*(uint2 *)(iVar1 + 2) * *(int4 *)(iVar14 + 0x38);
        uVar12 = (int4)((uint4)*(uint2 *)(iVar18 + iVar17) + (uint4)*(uint2 *)(iVar18 + iVar17) * 2) >> 1;
      }
      else if (cVar4 == '\x03') {
        iVar11 = (uint4)*(uint2 *)(iVar1 + 2) * *(int4 *)(iVar14 + 0x38);
        uVar12 = (uint4)*(uint2 *)(iVar18 + iVar17) << 1;
      }
      else if (cVar4 == '\x01') {
        iVar11 = (uint4)*(uint2 *)(iVar1 + 2) * *(int4 *)(iVar14 + 0x38);
        uVar12 = (int4)((uint4)*(uint2 *)(iVar18 + iVar17) + (uint4)*(uint2 *)(iVar18 + iVar17) * 4) >> 2;
      }
      else {
        iVar11 = (uint4)*(uint2 *)(iVar1 + 2) * *(int4 *)(iVar14 + 0x38);
        uVar12 = (uint4)*(uint2 *)(iVar18 + iVar17);
      }
      iVar18 = iRam000000011da83da8 + iVar19 * 0x58;
      *(uint4 *)(iRam000000011da83db8 + iVar19 * 8 + 4) = iVar11 + uVar12;
      uVar12 = (uint4)*(uint2 *)(iVar18 + 0x46);
      if (0x1518 < *(uint2 *)(iVar18 + 0x46)) {
        uVar12 = 0x1518;
      }
      if (uVar12 <= *(uint1 *)(iVar18 + 0x40) + 0x60) {
        uVar12 = *(uint1 *)(iVar18 + 0x40) + 0x60;
      }
      iVar18 = iRam000000011da83da8 + iVar19 * 0x58;
      uVar9 = (uint4)*(uint2 *)(iVar18 + 0x48);
      if (0x3fb8 < *(uint2 *)(iVar18 + 0x48)) {
        uVar9 = 0x3fb8;
      }
      if (uVar9 <= *(uint1 *)(iVar18 + 0x40) + 0x48) {
        uVar9 = *(uint1 *)(iVar18 + 0x40) + 0x48;
      }
      iVar18 = iRam000000011da83db0 + iVar19 * 0x1000;
      iVar14 = iRam000000011da83da8 + iVar19 * 0x58;
      uVar5 = *(uint2 *)(iVar14 + 0x4a);
      uVar16 = *(uint2 *)(iVar14 + 0x4c);
      if (0x1518 < uVar16) {
        uVar16 = 0x1518;
      }
      *(uint4 *)(iVar18 + 0xaa0) = uVar12;
      *(uint4 *)(iVar18 + 0xaa4) = uVar9;
      uVar12 = (uint4)uVar5;
      if (0x14b8 < uVar5) {
        uVar12 = 0x14b8;
      }
      if (uVar16 < 0x60) {
        uVar16 = 0x60;
      }
      *(uint4 *)(iVar18 + 0xaa8) = uVar12 & 0x3fff | (uint4)(uVar16 & 0x3fff) << 0x10;
      func_0x00011da82690(uVar7);
      cVar4 = *(char *)(iVar14 + 0x2c);
      if (cVar4 == '\x01') {
        uVar7 = (uint4)*(uint1 *)((uint8)*(uint1 *)(iVar14 + 0x3c) + iRam000000011da83dc0);
        uVar12 = 4;
        iVar18 = iRam000000011da83d80;
      }
      else if ((cVar4 == '\0') || (cVar4 == '\x03')) {
        uVar12 = 1;
        uVar7 = 0;
        iVar18 = iRam000000011da83d78;
      }
      else {
        uVar7 = (uint4)(*(char *)(iVar14 + 0x3c) != '\0');
        uVar12 = 2;
        iVar18 = iRam000000011da83d88;
      }
      uVar16 = *(uint2 *)(iRam000000011da83da8 + iVar19 * 0x58 + 0x44);
      uVar9 = 0;
      if (uVar12 != 0) {
        uVar9 = uVar16 / uVar12;
      }
      iVar14 = iRam000000011da83db0 + iVar19 * 0x1000;
      uVar13 = *(uint8 *)(iVar14 + 0xa90);
      *(uint8 *)(iVar14 + 0xa90) =
           uVar13 & 0xfff8000000000000 |
           uVar13 & 0xffffffffffff |
           ((uint8)*(uint1 *)(iVar18 + ((uint8)(uVar7 + ((uint4)uVar16 - uVar9 * uVar12)) & 0xffff)) & 7) << 0x30;
    }
    pxVar2 = (xunknown8 *)(iRam000000011da83dc8 + iVar19 * 0x10);
    xVar3 = param_2[1];
    *pxVar2 = *param_2;
    pxVar2[1] = xVar3;
    uVar6 = uVar6 + 1;
    uVar7 = uVar6 & 0xff;
  } while (uVar7 <= uVar20);
  *(xunknown4 *)(iRam000000011da83db0 + (uint8)param_1 * 0x1000 + 0xc80) = *(xunknown4 *)((int8)param_2 + 0xc);
  return 0;
}
