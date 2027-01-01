
void F_5E8810(xunknown1 *param_1,char param_2)

{
  uint1 uVar1;
  char cVar2;
  xunknown1 xVar3;
  uint2 uVar4;
  char *pcVar5;
  int8 iVar6;
  bool bVar7;
  xunknown1 xVar8;
  char cVar9;
  uint1 uVar10;
  char cVar11;
  xunknown1 xVar12;
  xunknown2 xVar13;
  int2 iVar14;
  xunknown4 xVar15;
  int4 iVar16;
  xunknown4 xVar17;
  xunknown8 xVar18;
  int8 iVar19;
  int8 iVar20;
  int2 iVar21;
  int8 iVar22;
  xunknown2 xVar23;
  uint8 uVar24;
  uint1 uVar25;
  uint4 uVar26;
  uint1 uStack_70;
  xunknown2 axStack_54 [2];
  xunknown2 xStack_50;
  
  func_0x00011d0807e0(xRam000000011d022b38);
  func_0x00011d086130();
  func_0x00011d086170();
  func_0x00011d086320();
  func_0x00011d086360();
  iVar19 = iRam000000011d022b28;
  xVar8 = *param_1;
  *(xunknown1 *)(iRam000000011d022b28 + 0xf002) = xVar8;
  iVar20 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x4e36) = xVar8;
  *(xunknown1 *)(iVar20 + 0xdd0) = xVar8;
  xVar8 = param_1[1];
  *(xunknown1 *)(iVar19 + 0xf003) = xVar8;
  *(xunknown1 *)(iVar20 + 0x4e37) = xVar8;
  *(xunknown1 *)(iVar20 + 0xdd1) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5e12) = *(xunknown1 *)(iVar19 + 0xffde);
  *(uint1 *)(iVar20 + 0x6325) =
       *(uint1 *)(iVar20 + 0x6325) & 0x80 |
       *(uint1 *)(iVar20 + 0x6325) & 0x3f | (*(char *)(iVar20 + 0x6315) == '\x01') << 6;
  xVar8 = func_0x00011cfef610();
  *(xunknown1 *)(iVar20 + 0x6242) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5d1e) = *(xunknown1 *)(iVar19 + 0xfeea);
  *(xunknown1 *)(iVar20 + 0x5d44) = *(xunknown1 *)(iVar19 + 0xff10);
  *(xunknown1 *)(iVar20 + 0x5e42) = *(xunknown1 *)(iVar19 + 0x1000e);
  uVar10 = *(uint1 *)(iVar19 + 0xfad1) >> 1 & 1;
  cVar9 = func_0x00011cff4710();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5905) = *(uint1 *)(iVar20 + 0x5905) & 0xfc | *(uint1 *)(iVar20 + 0x5905) & 1 | uVar10 << 1;
  uVar10 = func_0x00011d007020();
  uVar26 = (uint4)uVar10;
  *(uint1 *)(iVar20 + 0x6323) = uVar10;
  if (pcRam000000011d022b40[0x1c] == '\0') {
    xVar8 = func_0x00011cff57d0();
  }
  else {
    xVar8 = (xunknown1)*(xunknown4 *)(pcRam000000011d022b40 + 0x20);
  }
  iVar19 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x6243) = xVar8;
  *(uint1 *)(iVar19 + 0x632a) = *(uint1 *)(iVar19 + 0x632a) & 0xfe | (uVar26 == 0 || uVar26 == 3);
  cVar9 = *(char *)(iRam000000011d022b28 + 0x10434);
  cVar11 = func_0x00011cfe7c70();
  if (cVar11 != '\0') {
    cVar9 = func_0x00011cff5fe0(cVar9);
  }
  iVar20 = iRam000000011d022b30;
  *(char *)(iRam000000011d022b30 + 0x6268) = cVar9;
  *(bool *)(iVar20 + 0x6320) = cVar9 == '9';
  xVar8 = func_0x00011d03f670(*param_1);
  *(xunknown1 *)(iVar20 + 0x122d) = xVar8;
  xVar8 = func_0x00011d03f6a0(*param_1,param_1[1]);
  *(xunknown1 *)(iVar20 + 0x122e) = xVar8;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iVar20 + 0x62c0) = *(xunknown1 *)(iRam000000011d022b28 + 0x1048c);
  uVar10 = param_1[2];
  uVar25 = *(uint1 *)(iVar19 + 0xfac9);
  *(uint1 *)(iVar19 + 0xfac9) = uVar25 & 0xf8 | uVar25 & 3 | (uint1)((uVar10 & 1) << 2);
  *(uint1 *)(iVar20 + 0x58fd) =
       *(uint1 *)(iVar20 + 0x58fd) & 0xf8 | *(uint1 *)(iVar20 + 0x58fd) & 3 | (uint1)((uVar10 & 1) << 2);
  cVar9 = func_0x00011d048de0();
  if (((cVar9 != '\0') || (cVar9 = func_0x00011d06c1f0(), cVar9 != '\0')) &&
     (cVar9 = func_0x00011d012c20(), cVar9 == '\0')) {
    *(xunknown1 *)(iRam000000011d022b48 + 9) = 0;
  }
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xffd8);
  cVar9 = func_0x00011d017700();
  iVar20 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5e0c) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10bd6);
  cVar9 = func_0x00011d0192d0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x6a0a) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x1007b);
  cVar9 = func_0x00011d06bcc0(*(xunknown1 *)(iVar20 + 0xdd0),*(uint1 *)(iVar20 + 0x58fd) >> 2 & 1);
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5eaf) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfc9e);
  cVar9 = func_0x00011cff76f0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5ad2) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5a0a) = 0;
  *(uint1 *)(iVar20 + 0x5905) = *(uint1 *)(iVar20 + 0x5905) & 0xbf;
  *(xunknown1 *)(iVar20 + 0x5aad) = 0;
  xVar8 = *(xunknown1 *)(iVar19 + 0xff41);
  cVar9 = func_0x00011d016f70();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d75) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff42);
  cVar9 = func_0x00011d017080();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d76) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff43);
  cVar9 = func_0x00011d017190();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d77) = xVar8;
  *(xunknown1 *)(iVar19 + 0x5d78) = 0;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff45);
  cVar9 = func_0x00011d017300();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d79) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x100ed);
  cVar9 = func_0x00011d017440();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5f21) = xVar8;
  *(xunknown1 *)(iVar19 + 0x58fa) = 0;
  func_0x00011d041da0(0);
  xVar8 = func_0x00011d0418b0(*param_1);
  *(xunknown1 *)(iVar19 + 0x4efa) = xVar8;
  xVar13 = func_0x00011d03bc20(*param_1);
  *(xunknown2 *)(iVar19 + 0x59ac) = xVar13;
  xVar13 = func_0x00011d03bc60(*param_1,*(xunknown1 *)(iVar19 + 0x4efa));
  *(xunknown2 *)(iVar19 + 0x59ae) = xVar13;
  xVar13 = func_0x00011d04d830(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b0) = xVar13;
  xVar13 = func_0x00011d04e550(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b2) = xVar13;
  xVar13 = func_0x00011d041a60(*param_1);
  *(xunknown2 *)(iVar19 + 0x5a96) = xVar13;
  xVar13 = func_0x00011d03bd50(*param_1);
  *(xunknown2 *)(iVar19 + 0x5c48) = xVar13;
  xVar13 = func_0x00011d0420e0(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b4) = xVar13;
  xVar13 = func_0x00011d03bda0(*param_1);
  *(xunknown2 *)(iVar19 + 0x609c) = xVar13;
  xVar13 = func_0x00011d041fc0(*param_1);
  *(xunknown2 *)(iVar19 + 0x5e2c) = xVar13;
  xVar8 = func_0x00011d01c760();
  *(xunknown1 *)(iVar19 + 0x58fa) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xf098);
  if ((*(uint1 *)(iVar19 + 0x58fd) & 4) == 0) {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar19 + 0x4ecc) = xVar8;
  func_0x00011d041da0();
  xVar8 = func_0x00011d0418b0(*param_1);
  *(xunknown1 *)(iVar19 + 0x4efa) = xVar8;
  xVar13 = func_0x00011d03bc20(*param_1);
  *(xunknown2 *)(iVar19 + 0x59ac) = xVar13;
  xVar13 = func_0x00011d03bc60(*param_1,*(xunknown1 *)(iVar19 + 0x4efa));
  *(xunknown2 *)(iVar19 + 0x59ae) = xVar13;
  xVar13 = func_0x00011d04d830(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b0) = xVar13;
  xVar13 = func_0x00011d04e550(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b2) = xVar13;
  xVar13 = func_0x00011d041a60(*param_1);
  *(xunknown2 *)(iVar19 + 0x5a96) = xVar13;
  xVar13 = func_0x00011d03bd50(*param_1);
  *(xunknown2 *)(iVar19 + 0x5c48) = xVar13;
  xVar13 = func_0x00011d0420e0(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b4) = xVar13;
  xVar13 = func_0x00011d03bda0(*param_1);
  *(xunknown2 *)(iVar19 + 0x609c) = xVar13;
  xVar13 = func_0x00011d041fc0(*param_1);
  *(xunknown2 *)(iVar19 + 0x5e2c) = xVar13;
  uVar10 = func_0x00011cff96f0();
  *(uint1 *)(iVar19 + 0x5905) =
       *(uint1 *)(iVar19 + 0x5905) & 0x80 | *(uint1 *)(iVar19 + 0x5905) & 0x3f | (uVar10 & 1) << 6;
  xVar8 = func_0x00011cff95b0(*param_1);
  *(xunknown1 *)(iVar19 + 0x53ca) = xVar8;
  xVar8 = func_0x00011cff9650(*param_1);
  *(xunknown1 *)(iVar19 + 0x121e) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0x53ca);
  cVar9 = func_0x00011d03fc70(*param_1);
  iVar20 = iRam000000011d022b30;
  xVar8 = 2;
  if (cVar9 != '\0') {
    xVar8 = *(xunknown1 *)(iVar19 + (uint8)uVar10 + 0x59be);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x121c) = xVar8;
  xVar8 = func_0x00011cff89c0();
  *(xunknown1 *)(iVar20 + 0x5a91) = xVar8;
  xVar13 = func_0x00011d01cd00();
  *(xunknown2 *)(iVar20 + 0x5a92) = xVar13;
  xVar8 = func_0x00011d014f00();
  *(xunknown1 *)(iVar20 + 0x5d71) = xVar8;
  iVar19 = iRam000000011d022b28;
  uVar26 = *(uint1 *)(iRam000000011d022b28 + 0xfad6) >> 2 & 1;
  cVar9 = func_0x00011cff77e0();
  if (cVar9 == '\0') {
    uVar26 = 0;
  }
  uVar26 = *(uint1 *)(iVar20 + 0x590a) & 0xfffffff8 | *(uint1 *)(iVar20 + 0x590a) & 3 | uVar26 << 2;
  *(char *)(iVar20 + 0x590a) = (char)uVar26;
  *(uint2 *)(iVar20 + 0x14b2) = (uint2)(uVar26 >> 2) & 1;
  uVar10 = *(uint1 *)(iVar19 + 0xfad6) >> 3 & 1;
  cVar9 = func_0x00011cff75e0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x590a) = *(uint1 *)(iVar20 + 0x590a) & 0xf0 | *(uint1 *)(iVar20 + 0x590a) & 7 | uVar10 << 3;
  *(uint1 *)(iVar20 + 0x14b4) = uVar10;
  xVar8 = func_0x00011cff7660();
  iVar22 = iRam000000011d022b50;
  *(xunknown1 *)(iRam000000011d022b50 + 0x67) = xVar8;
  xVar13 = func_0x00011d01cda0();
  *(xunknown2 *)(iVar22 + 0x68) = xVar13;
  *(xunknown1 *)(iVar20 + 0x5a0a) = 0;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x10dd3);
  if (*(char *)(iVar20 + 0x6bfa) == '\x01') {
    xVar8 = 0;
  }
  cVar9 = func_0x00011d01e530(xVar8);
  iVar22 = iRam000000011d022ba8;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022ba8 + 0xc07) = xVar8;
  *(xunknown1 *)(iVar20 + 0xdd3) = 0;
  *(xunknown1 *)(iVar22 + 0x321) = *(xunknown1 *)(iRam000000011d022bb0 + 0x4ed);
  xVar8 = func_0x00011d007870();
  *(xunknown1 *)(iRam000000011d022ba0 + 0xe38) = xVar8;
  xVar8 = func_0x00011d007910();
  *(xunknown1 *)(iVar20 + 0x5c2b) = xVar8;
  *(xunknown1 *)(iVar20 + 0x58f5) = *(xunknown1 *)(iVar19 + 0xfac1);
  xVar8 = func_0x00011d005f20();
  *(xunknown1 *)(iVar20 + 0x5d6a) = xVar8;
  xVar8 = *param_1;
  xVar15 = func_0x00011cfd1950();
  func_0x00011d038d70(xVar8,xVar15);
  xVar8 = func_0x00011d014400();
  *(xunknown1 *)(iVar20 + 0x5c22) = xVar8;
  xVar8 = func_0x00011d04ca20();
  *(xunknown1 *)(iVar20 + 0x16c8) = xVar8;
  xVar13 = func_0x00011d014540();
  *(xunknown2 *)(iRam000000011d022ba0 + 0x1c24) = xVar13;
  xVar8 = *(xunknown1 *)(iVar19 + 0xff2b);
  if (*(char *)(iVar20 + 0x5c28) == '\x01') {
    xVar8 = 1;
  }
  *(xunknown1 *)(iVar20 + 0x5d5f) = xVar8;
  uVar10 = func_0x00011cff96f0();
  *(uint1 *)(iVar20 + 0x5905) =
       *(uint1 *)(iVar20 + 0x5905) & 0x80 | *(uint1 *)(iVar20 + 0x5905) & 0x3f | (uVar10 & 1) << 6;
  xVar8 = func_0x00011cff95b0(*param_1);
  *(xunknown1 *)(iVar20 + 0x53ca) = xVar8;
  xVar8 = func_0x00011cff9650(*param_1);
  *(xunknown1 *)(iVar20 + 0x121e) = xVar8;
  uVar10 = *(uint1 *)(iVar20 + 0x53ca);
  cVar9 = func_0x00011d03fc70(*param_1);
  iVar19 = iRam000000011d022b30;
  xVar8 = 2;
  if (cVar9 != '\0') {
    xVar8 = *(xunknown1 *)(iVar20 + (uint8)uVar10 + 0x59be);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x121c) = xVar8;
  xVar8 = func_0x00011d00d8c0();
  *(xunknown1 *)(iVar19 + 0x5ab9) = xVar8;
  xVar8 = func_0x00011d00d960();
  *(xunknown1 *)(iVar19 + 0x5aba) = xVar8;
  xVar8 = func_0x00011d00da10();
  *(xunknown1 *)(iVar19 + 0x5abb) = xVar8;
  xVar13 = func_0x00011d074950();
  *(xunknown2 *)(iRam000000011d022b50 + 0x56) = xVar13;
  xVar8 = func_0x00011d002330();
  *(xunknown1 *)(iVar19 + 0x5ad6) = xVar8;
  xVar8 = func_0x00011d06bd30();
  *(xunknown1 *)(iVar19 + 0x1456) = xVar8;
  xVar8 = func_0x00011cff71b0();
  *(xunknown1 *)(iVar19 + 0x5ab8) = xVar8;
  iVar14 = *(int2 *)(iRam000000011d022b28 + 0xfdbc);
  if ((iVar14 == 0x178) && (cVar9 = func_0x00011cff5570(), cVar9 == '\0')) {
    iVar14 = 0x16;
  }
  iVar19 = iRam000000011d022b30;
  *(int2 *)(iRam000000011d022b30 + 0x5bf0) = iVar14;
  cVar9 = func_0x00011d06c1f0();
  iVar20 = iRam000000011d022b50;
  if (cVar9 == '\0') {
    cVar9 = *(char *)(iVar19 + 0x5ab8);
    *(char *)(iRam000000011d022b50 + 0x62) = cVar9;
    xVar13 = *(xunknown2 *)(iVar19 + 0x5bf0);
    *(xunknown2 *)(iVar20 + 0x1ae) = xVar13;
    uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad1);
    cVar11 = cVar9;
    if (cVar9 == '\x02') goto code_r0x00011d01fb38;
    uVar10 = 0;
code_r0x00011d01efe0:
    *(uint1 *)(iRam000000011d022b30 + 0x5905) =
         *(uint1 *)(iRam000000011d022b30 + 0x5905) & 0xf8 |
         *(uint1 *)(iRam000000011d022b30 + 0x5905) & 3 | uVar10 << 2;
    uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad6) >> 1 & 1;
    if (cVar11 != '\0') goto code_r0x00011d01ef90;
    uVar10 = 1;
  }
  else {
    *(xunknown1 *)(iRam000000011d022b50 + 0x62) = 3;
    cVar9 = *(char *)(iVar19 + 0x5ab8);
    xVar13 = *(xunknown2 *)(iVar19 + 0x5bf0);
    if (*(int2 *)(iVar19 + 0x5c02) == 4) {
      *(xunknown2 *)(iVar20 + 0x1ae) = 0x178;
    }
    else {
      xVar23 = 0x16;
      if (*(int2 *)(iVar19 + 0x5c02) != 2) {
        xVar23 = 0x18;
      }
      *(xunknown2 *)(iVar20 + 0x1ae) = xVar23;
    }
    iVar19 = iRam000000011d022b28;
    uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad1);
    if (cVar9 == '\x02') {
      cVar11 = '\x03';
code_r0x00011d01fb38:
      uVar10 = uVar10 >> 2 & 1;
      cVar9 = '\x02';
      goto code_r0x00011d01efe0;
    }
    *(uint1 *)(iRam000000011d022b30 + 0x5905) = *(uint1 *)(iRam000000011d022b30 + 0x5905) & 0xfb;
    uVar10 = *(uint1 *)(iVar19 + 0xfad6) >> 1;
code_r0x00011d01ef90:
    uVar10 = uVar10 & 1;
  }
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x590a) =
       *(uint1 *)(iRam000000011d022b30 + 0x590a) & 0xfc | *(uint1 *)(iRam000000011d022b30 + 0x590a) & 1 | uVar10 << 1;
  *(uint1 *)(iRam000000011d022b50 + 0x1b0) = uVar10;
  xVar8 = func_0x00011cff73d0(cVar9,xVar13);
  *(xunknown1 *)(iVar20 + 0x1508) = xVar8;
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0x104ff) >> 3 & 1;
  cVar9 = func_0x00011d00e8e0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x6333) = *(uint1 *)(iVar20 + 0x6333) & 0xf0 | *(uint1 *)(iVar20 + 0x6333) & 7 | uVar10 << 3;
  xVar8 = func_0x00011d015b20();
  *(xunknown1 *)(iVar20 + 0x15a6) = xVar8;
  xVar8 = func_0x00011d015b70();
  *(xunknown1 *)(iVar20 + 0x5d0c) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0xfacc) >> 4 & 1;
  if ((*(uint1 *)(iRam000000011d022b58 + 0xb) & 0x10) == 0) {
    uVar10 = 0;
  }
  if ((*(uint1 *)(iVar20 + 0x5905) & 2) != 0) {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5900) = *(uint1 *)(iVar20 + 0x5900) & 0xe0 | *(uint1 *)(iVar20 + 0x5900) & 0xf | uVar10 << 4;
  uVar10 = func_0x00011d014750();
  *(uint1 *)(iVar20 + 0x4eeb) = uVar10;
  *(uint1 *)(iVar20 + 0xddc) = uVar10;
  if (*(char *)(iVar20 + 0x15a6) != '\0') {
    if (uVar10 == 3) {
      uVar10 = 8;
    }
    else if (uVar10 < 4) {
      if (uVar10 == 0) {
        uVar10 = 6;
      }
      else if (uVar10 == 1) {
        uVar10 = 7;
      }
    }
    else if (uVar10 == 4) {
      uVar10 = 9;
    }
    else if (uVar10 == 5) {
      uVar10 = 10;
    }
  }
  *(uint1 *)(iRam000000011d022b50 + 0x1e0) = uVar10;
  xVar13 = func_0x00011cf7fa00(*param_1);
  iVar19 = iRam000000011d022b30;
  *(xunknown2 *)(iRam000000011d022b30 + 0x4ef8) = xVar13;
  *(xunknown2 *)(iVar19 + 0xde0) = xVar13;
  uVar10 = func_0x00011cfff290();
  uVar24 = (uint8)uVar10;
  *(uint1 *)(iVar19 + 0x4ece) = uVar10;
  *(uint1 *)(iVar19 + 0xdd6) = uVar10;
  xVar13 = func_0x00011d000350(uVar24);
  *(xunknown2 *)(iVar19 + 0x14b6) = xVar13;
  func_0x00011d09a160(uVar24 & 0xffffffff,xVar13,0,0);
  xVar13 = func_0x00011d000300(*(xunknown1 *)(iVar19 + 0xdd6));
  *(xunknown2 *)(iVar19 + 0xde8) = xVar13;
  *(xunknown2 *)(iVar19 + 0xde4) = xVar13;
  xVar13 = func_0x00011d001360(*(xunknown1 *)(iVar19 + 0xdd6));
  *(xunknown2 *)(iVar19 + 0xdea) = xVar13;
  *(xunknown2 *)(iVar19 + 0xde6) = xVar13;
  uVar26 = *(uint1 *)(iVar19 + 0xdd6) - 9;
  uVar24 = 0;
  if (uVar26 < 3) {
    uVar24 = (uint8)*(uint2 *)(iRam000000011d022b60 + (uint8)uVar26 * 2);
  }
  if (((*(uint1 *)(iRam000000011d022b58 + 6) & 1) == 0) || (*(char *)(iRam000000011d022b30 + 0x5d10) != '\x01')) {
    *(xunknown2 *)(iRam000000011d022b50 + 0x1f8) = *(xunknown2 *)(iRam000000011d022b28 + uVar24 * 2 + 0xfeec);
    xVar13 = *(xunknown2 *)(iRam000000011d022b28 + uVar24 * 2 + 0xfef4);
  }
  else {
    iVar19 = iRam000000011d022b28 + 0xe000;
    *(xunknown2 *)(iRam000000011d022b50 + 0x1f8) = *(xunknown2 *)(iVar19 + uVar24 * 2 + 0x1efc);
    xVar13 = *(xunknown2 *)(iVar19 + uVar24 * 2 + 0x1f04);
  }
  *(xunknown2 *)(iRam000000011d022b50 + 0x1fa) = xVar13;
  xVar8 = func_0x00011cff69c0();
  iVar19 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x4ef3) = xVar8;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad1) & 1;
  cVar9 = func_0x00011cff7d30();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x5905) = *(uint1 *)(iVar19 + 0x5905) & 0xfe | uVar10;
  *(xunknown1 *)(iVar19 + 0x5d68) = *(xunknown1 *)(iRam000000011d022b98 + 0xf34);
  xVar8 = func_0x00011d005fb0();
  *(xunknown1 *)(iVar19 + 0x5a0e) = xVar8;
  xVar12 = func_0x00011d0072f0();
  *(xunknown1 *)(iVar19 + 0x5a28) = xVar12;
  xVar8 = 0;
  if (pcRam000000011d022b40[0x3d] == '\0') {
    if (*(char *)(iVar19 + 0x5c22) == '\x01') {
      xVar8 = *(xunknown1 *)(iVar19 + 0x5c29);
    }
    else {
      xVar8 = xVar12;
      if ((uint1)(*(char *)(iVar19 + 0x16b7) - 2U) < 2) {
        xVar8 = *(xunknown1 *)(iVar19 + 0x5e16);
      }
    }
  }
  *(xunknown1 *)(iRam000000011d022b50 + 0x1bb) = xVar8;
  uVar10 = func_0x00011d012910();
  iVar19 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x5908) =
       *(uint1 *)(iRam000000011d022b30 + 0x5908) & 0x80 |
       *(uint1 *)(iRam000000011d022b30 + 0x5908) & 0x3f | (uVar10 & 1) << 6;
  xVar8 = func_0x00011d005bf0();
  *(xunknown1 *)(iVar19 + 0x5a0b) = xVar8;
  cVar9 = *(char *)(iRam000000011d022b28 + 0xfc67);
  cVar11 = func_0x00011d06bcc0(*(xunknown1 *)(iVar19 + 0xdd0),*(uint1 *)(iVar19 + 0x58fd) >> 2 & 1);
  if (cVar11 == '\0') {
    *(xunknown1 *)(iVar19 + 0x5a9b) = 0;
    *(xunknown1 *)(iVar19 + 0x13cf) = 0;
    bVar7 = false;
  }
  else {
    *(char *)(iVar19 + 0x5a9b) = cVar9;
    if (cVar9 == '\x01') {
      *(xunknown1 *)(iVar19 + 0x13cf) = 1;
      bVar7 = false;
    }
    else {
      *(xunknown1 *)(iVar19 + 0x13cf) = 0;
      bVar7 = cVar9 == '\x02';
    }
  }
  iVar20 = iRam000000011d022b30;
  *(bool *)(iRam000000011d022b30 + 0x13d2) = bVar7;
  xVar8 = func_0x00011cfa8de0(*param_1);
  *(xunknown1 *)(iVar20 + 0x4eff) = xVar8;
  *(xunknown1 *)(iVar20 + 0xe0c) = xVar8;
  xVar8 = func_0x00011cfaa6d0();
  *(xunknown1 *)(iVar20 + 0x1c50) = xVar8;
  xVar8 = func_0x00011cfaa7d0(*(xunknown1 *)(iVar20 + 0xe0c));
  *(xunknown1 *)(iVar20 + 0x1c51) = xVar8;
  xVar8 = func_0x00011cfab4f0(*(xunknown1 *)(iVar20 + 0xe0c),*(uint2 *)(iVar20 + 0xe24) - 1);
  *(xunknown1 *)(iVar20 + 0xe17) = xVar8;
  func_0x00011cfaec40(*param_1,*(xunknown1 *)(iVar20 + 0xe0c),iVar20 + 0xe0d,*(uint2 *)(iVar20 + 0xe24) - 1);
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x100ea);
  cVar9 = func_0x00011d01bd00();
  if (cVar9 == '\0') {
    xVar8 = 1;
  }
  *(xunknown1 *)(iVar20 + 0x5f1e) = xVar8;
  xVar8 = func_0x00011d01c3f0();
  *(xunknown1 *)(iVar20 + 0x5f20) = xVar8;
  func_0x00011cfadc00();
  xVar8 = func_0x00011d099b30(*param_1,param_1[1],param_1[2]);
  *(xunknown1 *)(iRam000000011d022ba0 + 0xef4) = xVar8;
  xVar8 = func_0x00011d099c80(*param_1,param_1[1],param_1[2]);
  *(xunknown1 *)(iVar20 + 0x5ae7) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5c4a) = *(xunknown1 *)(iVar19 + 0xfe16);
  *(xunknown1 *)(iVar20 + 0x5c4b) = *(xunknown1 *)(iVar19 + 0xfe17);
  uVar4 = *(uint2 *)(iVar19 + 0xfad8) >> 7;
  *(uint1 *)(iVar20 + 0x590c) = *(uint1 *)(iVar20 + 0x590c) & 0x7f | (uint1)((uVar4 & 1) << 7);
  *(uint1 *)(iVar20 + 0x590d) = *(uint1 *)(iVar20 + 0x590d) & 0xfe | (uint1)(((uint8)uVar4 & 3) >> 1);
  *(xunknown1 *)(iVar20 + 0x5c4c) = *(xunknown1 *)(iVar19 + 0xfe18);
  xVar8 = *(xunknown1 *)(iVar19 + 0xfc9e);
  cVar9 = func_0x00011cff76f0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5ad2) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b98 + 0xf41);
  cVar9 = func_0x00011d016f70();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d75) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff42);
  cVar9 = func_0x00011d017080();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d76) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff43);
  cVar9 = func_0x00011d017190();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d77) = xVar8;
  *(xunknown1 *)(iVar19 + 0x5d78) = 0;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff45);
  cVar9 = func_0x00011d017300();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d79) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x100ed);
  cVar9 = func_0x00011d017440();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5f21) = xVar8;
  xVar8 = func_0x00011d011fd0();
  *(xunknown1 *)(iVar19 + 0x5aad) = xVar8;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfac7) & 1;
  cVar9 = func_0x00011d003450();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x58fb) = *(uint1 *)(iVar19 + 0x58fb) & 0xfe | uVar10;
  *(xunknown1 *)(iVar19 + 0x58fa) = 0;
  func_0x00011d041da0(0);
  xVar8 = func_0x00011d0418b0(*param_1);
  *(xunknown1 *)(iVar19 + 0x4efa) = xVar8;
  xVar13 = func_0x00011d03bc20(*param_1);
  *(xunknown2 *)(iVar19 + 0x59ac) = xVar13;
  xVar13 = func_0x00011d03bc60(*param_1,*(xunknown1 *)(iVar19 + 0x4efa));
  *(xunknown2 *)(iVar19 + 0x59ae) = xVar13;
  xVar13 = func_0x00011d04d830(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b0) = xVar13;
  xVar13 = func_0x00011d04e550(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b2) = xVar13;
  xVar13 = func_0x00011d041a60(*param_1);
  *(xunknown2 *)(iVar19 + 0x5a96) = xVar13;
  xVar13 = func_0x00011d03bd50(*param_1);
  *(xunknown2 *)(iVar19 + 0x5c48) = xVar13;
  xVar13 = func_0x00011d0420e0(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b4) = xVar13;
  xVar13 = func_0x00011d03bda0(*param_1);
  *(xunknown2 *)(iVar19 + 0x609c) = xVar13;
  xVar8 = func_0x00011d01c760();
  *(xunknown1 *)(iVar19 + 0x58fa) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b98 + 0x98);
  if ((*(uint1 *)(iVar19 + 0x58fd) & 4) == 0) {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar19 + 0x4ecc) = xVar8;
  *(xunknown1 *)(iRam000000011d022b50 + 0x67) = xVar8;
  func_0x00011d041da0();
  xVar8 = func_0x00011d0418b0(*param_1);
  *(xunknown1 *)(iVar19 + 0x4efa) = xVar8;
  xVar13 = func_0x00011d03bc20(*param_1);
  *(xunknown2 *)(iVar19 + 0x59ac) = xVar13;
  xVar13 = func_0x00011d03bc60(*param_1,*(xunknown1 *)(iVar19 + 0x4efa));
  *(xunknown2 *)(iVar19 + 0x59ae) = xVar13;
  xVar13 = func_0x00011d04d830(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b0) = xVar13;
  xVar13 = func_0x00011d04e550(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b2) = xVar13;
  xVar13 = func_0x00011d041a60(*param_1);
  *(xunknown2 *)(iVar19 + 0x5a96) = xVar13;
  xVar13 = func_0x00011d03bd50(*param_1);
  *(xunknown2 *)(iVar19 + 0x5c48) = xVar13;
  xVar13 = func_0x00011d0420e0(*param_1);
  *(xunknown2 *)(iVar19 + 0x59b4) = xVar13;
  xVar13 = func_0x00011d03bda0(*param_1);
  *(xunknown2 *)(iRam000000011d022ba8 + 0x9c) = xVar13;
  iVar20 = iRam000000011d022b30;
  if (((*pcRam000000011d022b40 == '\0') || (*(char *)(iVar19 + 0x1456) != '\x01')) &&
     (*(char *)(iRam000000011d022b30 + 0x6a0a) != '\x01')) {
    xVar8 = func_0x00011d046800();
    *(xunknown1 *)(iVar20 + 0x5aed) = xVar8;
  }
  else {
    *(xunknown1 *)(iRam000000011d022b30 + 0x5aed) = 0;
  }
  iVar20 = iRam000000011d022b30;
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfacd) >> 6 & 1;
  if ((*(uint1 *)(iRam000000011d022b58 + 0xd) & 1) == 0) {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5901) =
       *(uint1 *)(iRam000000011d022b30 + 0x5901) & 0x80 |
       *(uint1 *)(iRam000000011d022b30 + 0x5901) & 0x3f | uVar10 << 6;
  xVar8 = func_0x00011cff89c0();
  *(xunknown1 *)(iVar20 + 0x5a91) = xVar8;
  xVar13 = func_0x00011d01cd00();
  *(xunknown2 *)(iVar20 + 0x5a92) = xVar13;
  iVar20 = iRam000000011d022b50;
  *(xunknown2 *)(iRam000000011d022b50 + 0x68) = xVar13;
  xVar13 = func_0x00011d03aec0(0);
  func_0x00011d00b900(xVar13);
  xVar8 = *(xunknown1 *)(iVar19 + 0xff41);
  cVar9 = func_0x00011d016f70();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iVar20 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d75) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff42);
  cVar9 = func_0x00011d017080();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d76) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff43);
  cVar9 = func_0x00011d017190();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d77) = xVar8;
  *(xunknown1 *)(iVar19 + 0x5d78) = 0;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff45);
  cVar9 = func_0x00011d017300();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d79) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x100ed);
  cVar9 = func_0x00011d017440();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  else if (*(char *)(iRam000000011d022b50 + 0x21c) != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5f21) = xVar8;
  iVar20 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x100ea);
  cVar9 = func_0x00011d01bd00();
  if (cVar9 == '\0') {
    xVar8 = 1;
  }
  *(xunknown1 *)(iVar19 + 0x5f1e) = xVar8;
  xVar8 = func_0x00011d01c360();
  *(xunknown1 *)(iVar19 + 0x5f1f) = xVar8;
  xVar8 = func_0x00011d01c3f0();
  *(xunknown1 *)(iVar19 + 0x5f20) = xVar8;
  func_0x00011d01bec0();
  uVar10 = *(uint1 *)(iVar20 + 0x104fd);
  if (pcRam000000011d022b40[0x36] == '\0') {
    *(uint1 *)(iVar19 + 0x6329) =
         *(uint1 *)(iVar19 + 0x6329) & 0xf0 |
         *(uint1 *)(iVar19 + 0x6329) & 7 | (*(uint1 *)(iVar20 + 0x104f5) >> 3 & 1) << 3;
    *(uint1 *)(iVar19 + 0x6331) =
         *(uint1 *)(iVar19 + 0x6331) & 0xf0 | (uVar10 >> 3 & 1) << 3 |
         *(uint1 *)(iVar19 + 0x6331) & 3 | (uVar10 >> 2 & 1) << 2;
    uVar10 = uVar10 >> 4 & 1;
  }
  else {
    *(uint1 *)(iVar19 + 0x6329) =
         *(uint1 *)(iVar19 + 0x6329) & 0xf0 |
         *(uint1 *)(iVar19 + 0x6329) & 7 | (*(uint1 *)(iVar20 + 0x104f5) >> 3 & 1) << 3;
    *(uint1 *)(iVar19 + 0x6331) =
         *(uint1 *)(iVar19 + 0x6331) & 0xf0 | *(uint1 *)(iVar19 + 0x6331) & 3 | (uVar10 >> 2 & 1) << 2;
    uVar10 = 0;
  }
  iVar19 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x6331) =
       *(uint1 *)(iRam000000011d022b30 + 0x6331) & 0xe0 |
       *(uint1 *)(iRam000000011d022b30 + 0x6331) & 0xf | uVar10 << 4;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0x104fa) >> 6 & 1;
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 != '\0') {
    uVar10 = 1;
  }
  *(uint1 *)(iVar19 + 0x632e) = *(uint1 *)(iVar19 + 0x632e) & 0x80 | *(uint1 *)(iVar19 + 0x632e) & 0x3f | uVar10 << 6;
  xVar8 = func_0x00011d03bbf0(*(xunknown1 *)(iVar19 + 0x4efa));
  *(xunknown1 *)(iVar19 + 0x1452) = xVar8;
  xVar13 = func_0x00011d03bd40(*(xunknown2 *)(iVar19 + 0x59b0));
  *(xunknown2 *)(iVar19 + 0x1454) = xVar13;
  xVar8 = *param_1;
  xVar15 = func_0x00011cfd18c0();
  xVar8 = func_0x00011cfb13b0(xVar8,xVar15,0);
  *(xunknown1 *)(iVar19 + 0x6245) = xVar8;
  *(xunknown1 *)(iRam000000011d022b48 + 5) = xVar8;
  xVar8 = func_0x00011d0064c0();
  *(xunknown1 *)(iVar19 + 22999) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfee6);
  if (*(char *)(iRam000000011d022b48 + 5) == '\x04') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022bb8 + 0x586) = xVar8;
  xVar13 = func_0x00011d00a550();
  *(xunknown2 *)(iVar19 + 0x5aa4) = xVar13;
  xVar13 = func_0x00011d0049e0();
  *(xunknown2 *)(iVar19 + 0x6318) = xVar13;
  *(xunknown2 *)(iVar19 + 0x13d0) = xVar13;
  *(xunknown1 *)(iVar19 + 0x60b9) = *(xunknown1 *)(iRam000000011d022bb0 + 0x285);
  if (((*(uint1 *)(iVar19 + 0x5901) >> 6 & 1) == 0) && (cVar9 = func_0x00011cff5640(0x8bd8), cVar9 == '\0')) {
    xVar13 = func_0x00011d004810(0x8bd8);
    *(xunknown2 *)(iVar19 + 0x13d6) = xVar13;
  }
  else {
    *(xunknown2 *)(iRam000000011d022b30 + 0x13d6) = 0x8bd8;
  }
  iVar19 = iRam000000011d022b28;
  cVar9 = *(char *)(iRam000000011d022b28 + 0x10dc1);
  cVar11 = func_0x00011cf8a530();
  iVar20 = iRam000000011d022b30;
  if (cVar11 == '\0') {
    iVar22 = iRam000000011d022b30 + 0x6000;
    *(char *)(iRam000000011d022b30 + 0x6bf5) = cVar9;
    if (cVar9 != '\x01') {
      uVar10 = *(uint1 *)(iVar19 + 0x10bf0);
      goto code_r0x00011d01fb98;
    }
    *(xunknown1 *)(iVar20 + 0x6a24) = 0;
    xVar8 = func_0x00011d01b850();
    *(xunknown1 *)(iVar22 + 0xa25) = xVar8;
    bVar7 = false;
  }
  else {
    *(xunknown1 *)(iRam000000011d022b30 + 0x6bf5) = 0;
    uVar10 = *(uint1 *)(iVar19 + 0x10bf0);
code_r0x00011d01fb98:
    uVar26 = (uint4)uVar10;
    iVar19 = iRam000000011d022b30 + 0x6000;
    *(uint1 *)(iRam000000011d022b30 + 0x6a24) = uVar10;
    xVar8 = func_0x00011d01b850();
    *(xunknown1 *)(iVar19 + 0xa25) = xVar8;
    bVar7 = uVar26 == 1;
  }
  *(bool *)(iRam000000011d022b50 + 0x29c) = bVar7;
  xVar13 = func_0x00011d019590();
  iVar19 = iRam000000011d022b30;
  *(xunknown2 *)(iRam000000011d022b30 + 0x6a0c) = xVar13;
  pcVar5 = pcRam000000011d022b68;
  if (*(char *)(iVar19 + 0x6a0a) != *pcRam000000011d022b68) {
    func_0x00011cf66850(0);
    *pcVar5 = *(char *)(iVar19 + 0x6a0a);
  }
  iVar19 = iRam000000011d022b30;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x10dc7);
  if (*(char *)(iRam000000011d022b30 + 0x6bf5) == '\x01') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x6bfb) = xVar8;
  cVar9 = func_0x00011d041860();
  if (cVar9 == '\0') {
    if (*pcRam000000011d022b40 == '\0') {
      func_0x00011d03aec0(0);
      xVar13 = func_0x00011d06dec0();
      *(xunknown2 *)(iVar19 + 0x145e) = xVar13;
      func_0x00011d03aec0(0);
      xVar8 = func_0x00011d06de70();
      *(xunknown1 *)(iVar19 + 0x145c) = xVar8;
      func_0x00011d03aec0(0);
      xVar8 = func_0x00011d06dfd0();
      *(xunknown1 *)(iVar19 + 0x145a) = xVar8;
      func_0x00011d03aec0(0);
      xVar8 = func_0x00011d06e2a0();
      *(xunknown1 *)(iVar19 + 0x1460) = xVar8;
      func_0x00011d03aec0(0);
      xVar8 = func_0x00011d06e2f0();
      *(xunknown1 *)(iVar19 + 0x1461) = xVar8;
      xVar8 = func_0x00011d03bc00(0);
      iVar20 = iRam000000011d022b50;
      *(xunknown1 *)(iRam000000011d022b50 + 0x4c) = xVar8;
      xVar13 = func_0x00011d03aec0(0);
      *(xunknown2 *)(iVar20 + 0x4e) = xVar13;
      cVar9 = func_0x00011d06bcc0(*(xunknown1 *)(iVar19 + 0xdd0),*(uint1 *)(iVar19 + 0x58fd) >> 2 & 1);
      xVar8 = *(xunknown1 *)(iVar19 + 0x59d4);
      if (cVar9 != '\0') {
        xVar8 = *(xunknown1 *)(iVar19 + 0x59d5);
      }
      *(xunknown1 *)(iVar20 + 0x50) = xVar8;
      iVar14 = func_0x00011cb8e9b0();
      if (iVar14 == 0x403e) {
        if (*(char *)(iVar19 + 0x1c9e) == '\0') {
          *(xunknown1 *)(iVar20 + 0x50) = *(xunknown1 *)(iVar19 + 0x59d4);
        }
        else {
          *(xunknown1 *)(iVar20 + 0x50) = *(xunknown1 *)(iVar19 + 0x59d5);
        }
      }
      cVar9 = *(char *)(iRam000000011d022b30 + 0x58fa);
      if ((-1 < *(int2 *)(iRam000000011d022b50 + 0x4e)) && (cVar9 == '\x01')) {
        *(xunknown1 *)(iRam000000011d022b50 + 0x51) = 1;
        goto code_r0x00011d01fcf8;
      }
      goto code_r0x00011d01fcf0;
    }
    func_0x00011d03aec0(0);
    xVar13 = func_0x00011d06dec0();
    *(xunknown2 *)(iVar19 + 0x145e) = xVar13;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06de70();
    *(xunknown1 *)(iVar19 + 0x145c) = xVar8;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06dfd0();
    *(xunknown1 *)(iVar19 + 0x145a) = xVar8;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06e2a0();
    *(xunknown1 *)(iVar19 + 0x1460) = xVar8;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06e2f0();
    *(xunknown1 *)(iVar19 + 0x1461) = xVar8;
    xVar8 = func_0x00011d03bc00(1);
    iVar20 = iRam000000011d022b50;
    *(xunknown1 *)(iRam000000011d022b50 + 0x4c) = xVar8;
    xVar13 = func_0x00011d03aec0(1);
    *(xunknown2 *)(iVar20 + 0x4e) = xVar13;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06e340();
    *(xunknown1 *)(iVar20 + 0x5e) = xVar8;
    if (*(char *)(iVar19 + 0x1456) == '\x01') {
      *(xunknown1 *)(iVar20 + 0x50) = *(xunknown1 *)(iVar19 + 0x59d4);
      *(xunknown1 *)(iVar20 + 0x51) = *(xunknown1 *)(iVar19 + 0x58fa);
    }
    else {
      *(xunknown1 *)(iVar20 + 0x50) = *(xunknown1 *)(iVar19 + 0x60ac);
      if ((*(int2 *)(iVar20 + 0x4e) < 0) || (*(char *)(iVar19 + 0x58fa) != '\x01')) {
        *(char *)(iRam000000011d022b50 + 0x51) = *(char *)(iVar19 + 0x58fa);
      }
      else {
        *(xunknown1 *)(iVar20 + 0x51) = 1;
      }
    }
  }
  else {
    xVar13 = func_0x00011d06dec0(0x18);
    *(xunknown2 *)(iVar19 + 0x145e) = xVar13;
    if (*(char *)(iVar19 + 0x58fa) == '\0') {
      xVar8 = func_0x00011d06de70(0x140);
      *(xunknown1 *)(iVar19 + 0x145c) = xVar8;
    }
    else if ((uint1)(*(char *)(iVar19 + 0x58fa) - 2U) < 2) {
      xVar8 = func_0x00011d06de70(0x18);
      *(xunknown1 *)(iVar19 + 0x145c) = xVar8;
    }
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06de70();
    iVar19 = iRam000000011d022b30;
    *(xunknown1 *)(iRam000000011d022b30 + 0x1774) = xVar8;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06dfd0();
    *(xunknown1 *)(iVar19 + 0x145a) = xVar8;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06e2a0();
    *(xunknown1 *)(iVar19 + 0x1460) = xVar8;
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06e2f0();
    *(xunknown1 *)(iVar19 + 0x1461) = xVar8;
    xVar8 = func_0x00011d03bc00(1);
    iVar20 = iRam000000011d022b50;
    *(xunknown1 *)(iRam000000011d022b50 + 0x4c) = xVar8;
    uVar26 = func_0x00011d03aec0(0);
    *(int2 *)(iVar20 + 0x4e) = (int2)uVar26;
    *(xunknown1 *)(iVar20 + 0x50) = *(xunknown1 *)(iVar19 + 0x59d4);
    if ((uVar26 >> 0xf & 1) == 0) {
      cVar9 = *(char *)(iVar19 + 0x58fa);
      if (cVar9 != '\x01') goto code_r0x00011d01fcf0;
      *(xunknown1 *)(iVar20 + 0x51) = 1;
    }
    else {
      cVar9 = *(char *)(iVar19 + 0x58fa);
code_r0x00011d01fcf0:
      *(char *)(iRam000000011d022b50 + 0x51) = cVar9;
    }
code_r0x00011d01fcf8:
    func_0x00011d03aec0(0);
    xVar8 = func_0x00011d06e340();
    *(xunknown1 *)(iRam000000011d022b50 + 0x5e) = xVar8;
  }
  func_0x00011d03aec0(0);
  xVar13 = func_0x00011d06dec0();
  iVar20 = iRam000000011d022b30;
  *(xunknown2 *)(iRam000000011d022b30 + 0x1cb4) = xVar13;
  iVar19 = iRam000000011d022b50;
  *(xunknown1 *)(iVar20 + 0x1560) = *(xunknown1 *)(iRam000000011d022b50 + 0x51);
  func_0x00011cff4510();
  xVar8 = func_0x00011d06de70(*(xunknown2 *)(iVar19 + 0x1ae));
  *(xunknown1 *)(iVar19 + 0x5b) = xVar8;
  xVar8 = func_0x00011d06e3e0(*(xunknown2 *)(iVar19 + 0x1ae));
  *(xunknown1 *)(iVar19 + 0x5a) = xVar8;
  xVar8 = func_0x00011d06e2a0(*(xunknown2 *)(iVar19 + 0x1ae));
  *(xunknown1 *)(iVar19 + 0x5c) = xVar8;
  xVar8 = func_0x00011d06e2f0(*(xunknown2 *)(iVar19 + 0x1ae));
  *(xunknown1 *)(iVar19 + 0x5d) = xVar8;
  *(xunknown1 *)(iVar19 + 0x5f) = 1;
  xVar8 = func_0x00011d071720();
  *(xunknown1 *)(iVar19 + 0x2a7) = xVar8;
  xVar8 = func_0x00011d071780();
  *(xunknown1 *)(iVar19 + 0x2a8) = xVar8;
  xVar8 = func_0x00011d071790();
  *(xunknown1 *)(iVar19 + 0x2a9) = xVar8;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iVar20 + 0x4e3a) = *(xunknown1 *)(iRam000000011d022b28 + 0xf006);
  uVar10 = *(uint1 *)(iVar19 + 0xfacf) >> 5 & 1;
  cVar9 = func_0x00011cffea40();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5903) = *(uint1 *)(iVar20 + 0x5903) & 0xc0 | *(uint1 *)(iVar20 + 0x5903) & 0x1f | uVar10 << 5;
  xVar8 = func_0x00011cff7aa0();
  *(xunknown1 *)(iVar20 + 0x6252) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0xfada);
  uVar25 = *(uint1 *)(iVar19 + 0xfad9);
  *(uint1 *)(iVar20 + 0x590d) =
       (uVar25 >> 6 & 1) << 6 | (uVar25 >> 5 & 1) << 5 | (uVar25 >> 4 & 1) << 4 | (uVar25 >> 3 & 1) << 3 |
       *(uint1 *)(iVar20 + 0x590d) & 3 | (uVar25 >> 2 & 1) << 2 | uVar25 & 0x80;
  *(uint1 *)(iVar20 + 0x590e) =
       *(uint1 *)(iVar20 + 0x590e) & 0xe0 | (uVar10 >> 4 & 1) << 4 | (uVar10 >> 3 & 1) << 3 | (uVar10 >> 2 & 1) << 2 |
       uVar10 & 1 | (uVar10 >> 1 & 1) << 1;
  *(uint1 *)(iVar20 + 0x590c) =
       *(uint1 *)(iVar20 + 0x590c) & 0xe0 |
       *(uint1 *)(iVar20 + 0x590c) & 0xf | (*(uint1 *)(iVar19 + 0xfad8) >> 4 & 1) << 4;
  iVar22 = iRam000000011d022b58;
  xVar13 = *(xunknown2 *)(iRam000000011d022b58 + 0x252);
  cVar9 = func_0x00011d001b50(xVar13);
  if (cVar9 == '\0') {
    xVar13 = 0;
  }
  *(char *)(iVar20 + 0x5aa7) = (char)xVar13;
  xVar8 = func_0x00011d0073e0();
  *(xunknown1 *)(iVar20 + 0x593d) = xVar8;
  uStack_70 = *(uint1 *)(iVar19 + 0xfacf) & 1;
  cVar9 = func_0x00011d06bb40(*(xunknown1 *)(iVar20 + 0xdd0));
  if (cVar9 != '\0') {
    uStack_70 = 0;
  }
  *(uint1 *)(iVar20 + 0x5903) = *(uint1 *)(iVar20 + 0x5903) & 0xfe | uStack_70;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfee1);
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  if (*(char *)(iVar20 + 0x5e0c) == '\x01') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d15) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfee2);
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  if (*(char *)(iVar20 + 0x5e0c) == '\x01') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d16) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfee3);
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  if (*(char *)(iVar20 + 0x5e0c) == '\x01') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d17) = xVar8;
  xVar8 = func_0x00011cfefcd0();
  *(xunknown1 *)(iVar20 + 0x591f) = xVar8;
  xVar8 = func_0x00011cfefe50();
  *(xunknown1 *)(iVar20 + 0x5960) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfed7);
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d0b) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0xfacc) >> 1 & 1;
  cVar9 = func_0x00011d096df0();
  if (cVar9 != '\0') {
    uVar10 = 1;
  }
  if ((*(uint1 *)(iVar22 + 10) & 2) == 0) {
    uVar10 = 1;
  }
  *(uint1 *)(iVar20 + 0x5900) = *(uint1 *)(iVar20 + 0x5900) & 0xfc | *(uint1 *)(iVar20 + 0x5900) & 1 | uVar10 << 1;
  xVar13 = *(xunknown2 *)(iRam000000011d022b28 + 0xfb72);
  iVar16 = func_0x00011cfd0f30();
  if (iVar16 == 1) {
    xVar13 = 200;
  }
  *(xunknown2 *)(iRam000000011d022ba0 + 0x19a6) = xVar13;
  uVar10 = *(uint1 *)(iVar19 + 0xfacf) >> 1 & 1;
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 == '\0') {
    if ((*(uint1 *)(iVar22 + 8) & 8) == 0) {
      uVar10 = 1;
    }
  }
  else {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5903) =
       *(uint1 *)(iRam000000011d022b30 + 0x5903) & 0xfc | *(uint1 *)(iRam000000011d022b30 + 0x5903) & 1 | uVar10 << 1;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfdcc);
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 == '\0') {
    if ((*(uint1 *)(iRam000000011d022b58 + 8) & 8) == 0) {
      xVar8 = 1;
    }
  }
  else {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5c00) = xVar8;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfdcd);
  cVar9 = func_0x00011cfe7ce0();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    if ((*(uint1 *)(iRam000000011d022b58 + 8) & 8) == 0) {
      xVar8 = 0;
    }
  }
  else {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5c01) = xVar8;
  iVar20 = iRam000000011d022b28;
  *(xunknown1 *)(iVar19 + 0x5eb0) = *(xunknown1 *)(iRam000000011d022b28 + 0x1007c);
  *(xunknown1 *)(iVar19 + 0x5eb1) = *(xunknown1 *)(iVar20 + 0x1007d);
  uVar10 = *(uint1 *)(iVar20 + 0xfac7) >> 4 & 1;
  cVar9 = func_0x00011d39ad20();
  if (cVar9 != '\0') {
    uVar10 = 1;
  }
  *(uint1 *)(iVar19 + 0x58fb) = *(uint1 *)(iVar19 + 0x58fb) & 0xe0 | *(uint1 *)(iVar19 + 0x58fb) & 0xf | uVar10 << 4;
  uVar10 = func_0x00011cff8fe0();
  *(uint1 *)(iVar19 + 0x58fb) =
       *(uint1 *)(iVar19 + 0x58fb) & 0xf8 | *(uint1 *)(iVar19 + 0x58fb) & 3 | (uVar10 & 1) << 2;
  uVar10 = func_0x00011d00bf80();
  *(uint1 *)(iVar19 + 0x58fb) =
       *(uint1 *)(iVar19 + 0x58fb) & 0xf0 | *(uint1 *)(iVar19 + 0x58fb) & 7 | (uVar10 & 1) << 3;
  uVar10 = *(uint1 *)(iVar20 + 0xface) >> 7;
  cVar9 = func_0x00011cfe7ce0();
  if (cVar9 == '\0') {
    if ((*(uint1 *)(iRam000000011d022b58 + 0xc) & 0x20) == 0) {
      uVar10 = 0;
    }
  }
  else {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5902) = *(uint1 *)(iRam000000011d022b30 + 0x5902) & 0x7f | uVar10 << 7;
  cVar9 = func_0x00011d06bd30();
  iVar19 = iRam000000011d022b50;
  if ((cVar9 == '\0') || (uVar10 = 0, *(char *)(iRam000000011d022b50 + 0x62) != '\x03')) {
    uVar10 = *(uint1 *)(iRam000000011d022b30 + 0x5902) >> 7;
  }
  *(uint1 *)(iRam000000011d022b50 + 99) = uVar10;
  xVar12 = func_0x00011d00e100();
  *(xunknown1 *)(iVar19 + 0x1ca) = xVar12;
  iVar22 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x155e) = xVar12;
  iVar20 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfe1a);
  *(xunknown1 *)(iVar19 + 0x1cb) = xVar8;
  *(xunknown1 *)(iVar22 + 0x155f) = xVar8;
  *(xunknown1 *)(iVar22 + 0x5c4d) = xVar12;
  *(xunknown1 *)(iVar22 + 0x5c4e) = xVar8;
  uVar26 = *(uint2 *)(iVar20 + 0xfad6) >> 7 & 3;
  cVar9 = func_0x00011d00dc70();
  if (cVar9 == '\0') {
    uVar26 = 0;
  }
  *(uint1 *)(iVar22 + 0x590a) = *(uint1 *)(iVar22 + 0x590a) & 0x7f | (uint1)((uVar26 & 1) << 7);
  *(uint1 *)(iVar22 + 0x590b) = *(uint1 *)(iVar22 + 0x590b) & 0xfe | (uint1)(uVar26 >> 1);
  cVar9 = func_0x00011d00dc70();
  if (cVar9 == '\0') {
    uVar26 = 0;
  }
  xVar8 = (xunknown1)uVar26;
  if ((*(uint1 *)(iVar22 + 0x58fd) & 4) == 0) {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x16a7) = xVar8;
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xac7) >> 7;
  cVar9 = func_0x00011d00acc0();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  else if (*pcRam000000011d022b70 != '\0') {
    uVar10 = 1;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x58fb) = *(uint1 *)(iRam000000011d022b30 + 0x58fb) & 0x7f | uVar10 << 7;
  xVar8 = func_0x00011d039260(*(xunknown1 *)(iVar19 + 0x6243),*(xunknown1 *)(iRam000000011d022b28 + 0xfb07),
                              *(xunknown1 *)(iRam000000011d022b28 + 0xfb08));
  *(xunknown1 *)(iVar19 + 0x593b) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10730);
  if ((pcRam000000011d022b40[10] == '\0') && (cVar9 = func_0x00011cf84b60(), cVar9 == '\0')) {
    xVar8 = *(xunknown1 *)(iVar19 + 0x593b);
  }
  iVar19 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x10730) = xVar8;
  *(uint1 *)(iVar19 + 0x5915) = *(uint1 *)(iVar19 + 0x5915) & 0xfe;
  xVar8 = func_0x00011d001f70();
  *(xunknown1 *)(iVar19 + 0x593a) = xVar8;
  uVar10 = func_0x00011cffa060();
  *(uint1 *)(iVar19 + 0x5903) =
       *(uint1 *)(iVar19 + 0x5903) & 0xe0 | *(uint1 *)(iVar19 + 0x5903) & 0xf | (uVar10 & 1) << 4;
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xad6) & 1;
  cVar9 = func_0x00011cffa110();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x590a) = *(uint1 *)(iVar19 + 0x590a) & 0xfe | uVar10;
  uVar10 = func_0x00011d00ea90();
  *(uint1 *)(iVar19 + 0x6334) =
       *(uint1 *)(iVar19 + 0x6334) & 0xf0 | *(uint1 *)(iVar19 + 0x6334) & 7 | (uVar10 & 1) << 3;
  uVar10 = func_0x00011d00e970();
  *(uint1 *)(iVar19 + 0x6334) =
       *(uint1 *)(iVar19 + 0x6334) & 0xf8 | *(uint1 *)(iVar19 + 0x6334) & 3 | (uVar10 & 1) << 2;
  uVar10 = func_0x00011d00ebb0();
  *(uint1 *)(iVar19 + 0x6334) =
       *(uint1 *)(iVar19 + 0x6334) & 0xe0 | *(uint1 *)(iVar19 + 0x6334) & 0xf | (uVar10 & 1) << 4;
  cVar9 = func_0x00011d00edf0();
  *(uint1 *)(iVar19 + 0x6334) = *(uint1 *)(iVar19 + 0x6334) & 0x7f | cVar9 << 7;
  uVar10 = func_0x00011d00ecd0();
  *(uint1 *)(iVar19 + 0x6334) =
       *(uint1 *)(iVar19 + 0x6334) & 0x80 | *(uint1 *)(iVar19 + 0x6334) & 0x3f | (uVar10 & 1) << 6;
  uVar10 = func_0x00011d00ef10();
  *(uint1 *)(iVar19 + 0x6335) = *(uint1 *)(iVar19 + 0x6335) & 0xfe | uVar10 & 1;
  *(uint1 *)(iVar19 + 0x5907) = *(uint1 *)(iVar19 + 0x5907) & 0xfe | *(uint1 *)(iRam000000011d022b98 + 0xad3) & 1;
  func_0x00011cffa170(*(xunknown1 *)(iVar19 + 0x13d2));
  xVar8 = func_0x00011cffbe60();
  *(xunknown1 *)(iVar19 + 0x4eee) = xVar8;
  xVar13 = func_0x00011d0051c0();
  *(xunknown2 *)(iVar19 + 0x631a) = xVar13;
  xVar8 = func_0x00011cffc900(0);
  *(xunknown1 *)(iVar19 + 0x4eec) = xVar8;
  xVar8 = func_0x00011cffbfc0(*(xunknown1 *)(iVar19 + 0x4eee));
  *(xunknown1 *)(iRam000000011d022bb8 + 0x1dd) = xVar8;
  xVar8 = func_0x00011d00f120();
  *(xunknown1 *)(iVar19 + 0x5aea) = xVar8;
  xVar8 = func_0x00011d00fb40(0);
  *(xunknown1 *)(iVar19 + 0x5aeb) = xVar8;
  xVar8 = func_0x00011cffc900(1);
  *(xunknown1 *)(iVar19 + 0x4eed) = xVar8;
  xVar8 = func_0x00011d00fb40(1);
  *(xunknown1 *)(iVar19 + 0x5aec) = xVar8;
  xVar13 = func_0x00011d0106d0();
  *(xunknown2 *)(iVar19 + 0x5be6) = xVar13;
  xVar13 = func_0x00011d010d50();
  *(xunknown2 *)(iVar19 + 0x5be8) = xVar13;
  xVar13 = func_0x00011cfa3730(*(xunknown2 *)(iVar19 + 0x631a));
  *(xunknown2 *)(iRam000000011d022b50 + 0x1c4) = xVar13;
  xVar13 = func_0x00011cfa3730(*(xunknown2 *)(iVar19 + 0x5be6));
  *(xunknown2 *)(iRam000000011d022b50 + 0x1c6) = xVar13;
  xVar13 = func_0x00011cfa3730(*(xunknown2 *)(iVar19 + 0x5be8));
  *(xunknown2 *)(iRam000000011d022b50 + 0x1c8) = xVar13;
  xVar8 = func_0x00011cff8110();
  *(xunknown1 *)(iVar19 + 0x4ecd) = xVar8;
  func_0x00011cf7f810();
  uVar10 = func_0x00011d00c690();
  *(uint1 *)(iVar19 + 0x5902) =
       *(uint1 *)(iVar19 + 0x5902) & 0x80 | *(uint1 *)(iVar19 + 0x5902) & 0x3f | (uVar10 & 1) << 6;
  xVar8 = func_0x00011d00c7f0();
  *(xunknown1 *)(iVar19 + 0x4ef0) = xVar8;
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xad5) >> 4 & 1;
  cVar9 = func_0x00011d00d810();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x5909) = *(uint1 *)(iVar19 + 0x5909) & 0xe0 | *(uint1 *)(iVar19 + 0x5909) & 0xf | uVar10 << 4;
  xVar8 = func_0x00011d01b3c0();
  *(xunknown1 *)(iVar19 + 0x5d72) = xVar8;
  xVar8 = func_0x00011d019bd0();
  *(xunknown1 *)(iVar19 + 0x5c17) = xVar8;
  *(xunknown1 *)(iVar19 + 0xe06) = xVar8;
  iVar20 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x1050b);
  cVar9 = func_0x00011d007a20();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar19 + 0x633f) = xVar8;
  *(xunknown1 *)(iVar19 + 0x6340) = *(xunknown1 *)(iVar20 + 0x1050c);
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xacb) >> 1 & 1;
  cVar9 = func_0x00011d007a20();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x58ff) = *(uint1 *)(iVar19 + 0x58ff) & 0xfc | *(uint1 *)(iVar19 + 0x58ff) & 1 | uVar10 << 1;
  uVar10 = *(uint1 *)(iVar20 + 0x1050d);
  if ((uVar10 - 2 < 2) && (cVar9 = func_0x00011cff5800(), cVar9 == '\0')) {
    uVar10 = 0;
  }
  iVar19 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x6341) = uVar10;
  *(uint1 *)(iRam000000011d022b50 + 0x35) = uVar10;
  *(xunknown1 *)(iVar19 + 0x6342) = *(xunknown1 *)(iRam000000011d022b28 + 0x1050e);
  pcVar5 = pcRam000000011d022b40;
  if ((pcRam000000011d022b40[0x26] != '\0') && (*(char *)(iVar19 + 0xdd3) == '\x01')) {
    *(xunknown1 *)(iVar19 + 0x1229) = 1;
    pcVar5[0x26] = '\0';
  }
  uVar10 = func_0x00011d009b50();
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x5900) =
       *(uint1 *)(iRam000000011d022b30 + 0x5900) & 0x80 |
       *(uint1 *)(iRam000000011d022b30 + 0x5900) & 0x3f | (uVar10 & 1) << 6;
  xVar8 = func_0x00011cffe920();
  *(xunknown1 *)(iVar20 + 0x5a16) = xVar8;
  func_0x00011cffe800(xVar8);
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfacf) >> 3 & 1;
  if (*(char *)(iVar20 + 0x5a16) != '\x02') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5903) = *(uint1 *)(iVar20 + 0x5903) & 0xf0 | *(uint1 *)(iVar20 + 0x5903) & 7 | uVar10 << 3;
  uVar26 = *(uint1 *)(iVar19 + 0xfad2) >> 2 & 1;
  cVar9 = func_0x00011cffe760();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    uVar26 = (uint4)*(uint2 *)(iRam000000011d022b58 + 0xba);
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5906) =
       *(uint1 *)(iRam000000011d022b30 + 0x5906) & 0xf8 |
       *(uint1 *)(iRam000000011d022b30 + 0x5906) & 3 | (uint1)((uVar26 & 1) << 2);
  xVar8 = func_0x00011cffe430();
  *(xunknown1 *)(iVar19 + 0x4e39) = xVar8;
  if (*(char *)(iVar19 + 0x5a16) == '\0') {
    xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xf0c3);
    cVar9 = func_0x00011cff5550();
    if (cVar9 == '\0') goto code_r0x00011d020540;
  }
  else {
code_r0x00011d020540:
    xVar8 = (xunknown1)*(xunknown2 *)(iRam000000011d022b58 + 0xca);
  }
  iVar20 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x4ef7) = xVar8;
  func_0x00011cff4770();
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfbe3);
  cVar9 = func_0x00011cffe9c0(xVar8);
  if (cVar9 == '\0') {
    xVar8 = 0x12;
  }
  *(xunknown1 *)(iVar20 + 0x5a17) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfbed);
  if ((*(uint1 *)(iVar20 + 0x5903) & 8) != 0) {
    xVar8 = 2;
  }
  *(xunknown1 *)(iVar20 + 0x5a21) = xVar8;
  xVar8 = func_0x00011cfff170();
  *(xunknown1 *)(iVar20 + 0x5a43) = xVar8;
  func_0x00011cff47e0(xVar8);
  uVar10 = *(uint1 *)(iVar19 + 0xfad0) >> 2 & 3;
  if (uVar10 == 1) {
    uVar10 = func_0x00011cff5590();
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5904) =
       *(uint1 *)(iRam000000011d022b30 + 0x5904) & 0xf0 |
       *(uint1 *)(iRam000000011d022b30 + 0x5904) & 3 | (uVar10 & 3) << 2;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad0) >> 4 & 3;
  if (uVar10 == 1) {
    uVar10 = func_0x00011cff5590();
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5904) =
       *(uint1 *)(iRam000000011d022b30 + 0x5904) & 0xc0 |
       *(uint1 *)(iRam000000011d022b30 + 0x5904) & 0xf | (uVar10 & 3) << 4;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad0) >> 6;
  if (uVar10 == 1) {
    uVar10 = func_0x00011cff5590();
  }
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x5904) = *(uint1 *)(iRam000000011d022b30 + 0x5904) & 0x3f | uVar10 << 6;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfc12);
  cVar9 = func_0x00011cffef70(xVar8);
  if (cVar9 == '\0') {
    xVar8 = 0x12;
  }
  *(xunknown1 *)(iVar20 + 0x5a46) = xVar8;
  *(xunknown1 *)(iVar20 + 0x62a8) = *(xunknown1 *)(iVar19 + 0x10474);
  xVar8 = func_0x00011d038b10(*param_1);
  *(xunknown1 *)(iVar20 + 0x62a7) = xVar8;
  iVar22 = iRam000000011d022b98;
  *(xunknown1 *)(iVar20 + 0x5c7d) = *(xunknown1 *)(iRam000000011d022b98 + 0xe49);
  *(xunknown1 *)(iVar20 + 0x5c7e) = *(xunknown1 *)(iVar22 + 0xe4a);
  *(xunknown1 *)(iVar20 + 0x5c7f) = *(xunknown1 *)(iVar22 + 0xe4b);
  *(xunknown1 *)(iVar20 + 0x6313) = *(xunknown1 *)(iRam000000011d022bb0 + 0x4df);
  xVar8 = func_0x00011cfd19c0();
  xVar8 = func_0x00011d002fa0(xVar8);
  *(xunknown1 *)(iVar20 + 0x5c14) = xVar8;
  xVar8 = func_0x00011cfa1800();
  *(xunknown1 *)(iVar20 + 0x11de) = xVar8;
  iVar22 = iRam000000011d022b98;
  *(xunknown1 *)(iVar20 + 0x5cad) = *(xunknown1 *)(iRam000000011d022b98 + 0xe79);
  *(xunknown1 *)(iVar20 + 0x5d14) = *(xunknown1 *)(iVar22 + 0xee0);
  xVar8 = func_0x00011d008730(*(xunknown1 *)(iVar20 + 0xde3));
  *(xunknown1 *)(iVar20 + 0x4ef1) = xVar8;
  *(xunknown2 *)(iVar20 + 0x5a36) = *(xunknown2 *)(iVar19 + 0xfc02);
  uVar10 = func_0x00011d01b340();
  *(uint1 *)(iVar20 + 0x58fe) = *(uint1 *)(iVar20 + 0x58fe) & 0xfe | uVar10 & 1;
  cVar9 = func_0x00011cf6cb70();
  *(uint1 *)(iVar20 + 0x58fc) = *(uint1 *)(iVar20 + 0x58fc) & 0x7f | cVar9 << 7;
  xVar8 = *(xunknown1 *)(iRam000000011d022b98 + 0xb83);
  cVar9 = func_0x00011d001f00();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = (xunknown1)*(xunknown2 *)(iRam000000011d022b58 + 0x1c2);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x59b7) = xVar8;
  iVar20 = iRam000000011d022b28;
  *(xunknown1 *)(iVar19 + 0x5c77) = *(xunknown1 *)(iRam000000011d022b28 + 0xfe43);
  *(uint1 *)(iVar19 + 0x5907) =
       *(uint1 *)(iVar19 + 0x5907) & 0xf8 | (*(uint1 *)(iVar20 + 0xfad3) >> 2 & 1) << 2 |
       *(uint1 *)(iVar19 + 0x5907) & 1 | (*(uint1 *)(iVar20 + 0xfad3) >> 1 & 1) << 1;
  *(uint1 *)(iVar19 + 0x58fb) =
       *(uint1 *)(iVar19 + 0x58fb) & 0xc0 |
       *(uint1 *)(iVar19 + 0x58fb) & 0x1f | (*(uint1 *)(iVar20 + 0xfac7) >> 5 & 1) << 5;
  *(xunknown1 *)(iVar19 + 0x5e17) = *(xunknown1 *)(iVar20 + 0xffe3);
  cVar9 = *(char *)(iVar20 + 0xfe0b);
  cVar11 = func_0x00011cff7940();
  if (cVar11 == '\0') {
    *(xunknown1 *)(iVar19 + 0x5c3f) = 0;
    xVar8 = 0;
  }
  else {
    *(char *)(iVar19 + 0x5c3f) = cVar9;
    xVar8 = *(xunknown1 *)(iVar20 + 0xfe0c);
    if (cVar9 == '\0') {
      xVar8 = 0;
    }
  }
  iVar19 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x5c40) = xVar8;
  cVar9 = func_0x00011d03ff40();
  iVar20 = iRam000000011d022b30;
  xVar8 = 0;
  if (cVar9 != '\0') {
    xVar8 = *(xunknown1 *)(iVar19 + 0x5c3f);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x15b4) = xVar8;
  uVar10 = func_0x00011d03ddb0(*param_1);
  *(uint1 *)(iVar20 + 0x5901) =
       *(uint1 *)(iVar20 + 0x5901) & 0xf0 | *(uint1 *)(iVar20 + 0x5901) & 7 | (uVar10 & 1) << 3;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x104db);
  cVar9 = func_0x00011d03d8e0();
  if (cVar9 != '\0') {
    if (*(char *)(iVar20 + 0x630f) == '\x02') {
      xVar8 = 0;
    }
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x630f) = xVar8;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xface) & 3;
  cVar9 = func_0x00011d39ad20();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    if (pcRam000000011d022b40[0x28] != '\0') {
      uVar10 = 0;
    }
  }
  else {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5902) = *(uint1 *)(iRam000000011d022b30 + 0x5902) & 0xfc | uVar10;
  if (uVar10 == 1) {
    *(uint1 *)(iVar19 + 0x58fd) = *(uint1 *)(iVar19 + 0x58fd) & 0x7f;
    uVar10 = 0;
  }
  else {
    uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfac9) >> 7;
    cVar9 = func_0x00011d03d8e0();
    uVar25 = *(uint1 *)(iVar19 + 0x5902);
    if ((cVar9 != '\0') && (*(char *)(iVar19 + 0x5a8f) == '\x01')) {
      uVar10 = 0;
    }
    *(uint1 *)(iRam000000011d022b30 + 0x58fd) = *(uint1 *)(iRam000000011d022b30 + 0x58fd) & 0x7f | uVar10 << 7;
    uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfacd) >> 4 & 1;
    if ((uVar25 & 3) == 1) {
      uVar10 = 0;
    }
  }
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x5901) =
       *(uint1 *)(iRam000000011d022b30 + 0x5901) & 0xe0 |
       *(uint1 *)(iRam000000011d022b30 + 0x5901) & 0xf | uVar10 << 4;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfbd8);
  cVar9 = func_0x00011cff9e20();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5a0c) = xVar8;
  *(uint1 *)(iVar20 + 0x58fb) = *(uint1 *)(iVar20 + 0x58fb) & 0xfd;
  uVar10 = func_0x00011d005a10();
  *(uint1 *)(iVar20 + 0x58fc) = *(uint1 *)(iVar20 + 0x58fc) & 0xfe | uVar10 & 1;
  func_0x00011cf6c6c0();
  iVar20 = iRam000000011d022b30;
  uVar10 = *(uint1 *)(iVar19 + 0x10287);
  if ((uVar10 < 10) && (*(char *)(iRam000000011d022b78 + (int8)(int4)(uint4)uVar10 * 0x32014 + 0x32004) == '\0')) {
    uVar10 = 10;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x60bb) = uVar10;
  xVar8 = func_0x00011d05e410();
  *(xunknown1 *)(iRam000000011d022b50 + 0x2ab) = xVar8;
  xVar8 = func_0x00011d038370(*param_1,param_1[1],*(uint1 *)(iVar20 + 0x58fb) & 1);
  *(xunknown1 *)(iVar20 + 0x5922) = xVar8;
  xVar13 = func_0x00011d038480();
  *(xunknown2 *)(iVar20 + 0x5958) = xVar13;
  xVar13 = func_0x00011d0384f0();
  *(xunknown2 *)(iVar20 + 0x595a) = xVar13;
  xVar8 = func_0x00011d038560();
  *(xunknown1 *)(iVar20 + 0x5f22) = xVar8;
  xVar13 = func_0x00011d0385d0();
  *(xunknown2 *)(iVar20 + 0x5f16) = xVar13;
  xVar13 = func_0x00011d038640();
  *(xunknown2 *)(iVar20 + 0x5f18) = xVar13;
  xVar13 = func_0x00011d0386b0();
  *(xunknown2 *)(iVar20 + 0x5f1a) = xVar13;
  xVar13 = func_0x00011d038720();
  *(xunknown2 *)(iVar20 + 0x5f1c) = xVar13;
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0x10510);
  *(uint1 *)(iVar20 + 0x6344) = uVar10 & 0x80 | uVar10 & 0xf | (uVar10 >> 4 & 7) << 4;
  if (*(char *)(iVar20 + 0x4ef3) == '\0') {
    cVar9 = *(char *)(iVar19 + 0xf0c7);
    if (cVar9 == '\0') {
      cVar9 = '\x01';
    }
    *(char *)(iVar20 + 0x4efb) = cVar9;
    uVar10 = *(uint1 *)(iVar19 + 0xf0c8);
  }
  else {
    *(xunknown1 *)(iVar20 + 0x4efb) = 0;
    uVar10 = *(uint1 *)(iVar19 + 0xf0c8);
    if (uVar10 < 6) {
      uVar24 = 1L << ((uint8)uVar10 & 0x3f);
      if ((uVar24 & 0x2a) == 0) {
        if ((uVar24 & 0x15) != 0) {
          uVar10 = 0;
        }
      }
      else {
        uVar10 = 1;
      }
    }
  }
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x4efc) = uVar10;
  iVar19 = iRam000000011d022b28;
  uVar25 = *(uint1 *)(iRam000000011d022b28 + 0xfad2);
  uVar10 = uVar25 >> 4 & 1;
  if ((*(uint1 *)(iRam000000011d022b58 + 7) & 4) == 0) {
    uVar10 = 1;
  }
  *(xunknown1 *)(iVar20 + 0x4efd) = *(xunknown1 *)(iRam000000011d022b28 + 0xf0c9);
  *(xunknown1 *)(iVar20 + 0x5ad3) = *(xunknown1 *)(iVar19 + 0xfc9f);
  *(uint1 *)(iVar20 + 0x5906) =
       *(uint1 *)(iVar20 + 0x5906) & 0xe0 | *(uint1 *)(iVar20 + 0x5906) & 0xe | uVar10 << 4 | uVar25 & 1;
  xVar13 = *(xunknown2 *)(iVar19 + 0xfca0);
  cVar9 = func_0x00011d048e00();
  if (cVar9 != '\0') {
    xVar13 = 0xb;
  }
  *(xunknown2 *)(iVar20 + 0x5ad4) = xVar13;
  uVar10 = *(uint1 *)(iVar19 + 0xfad5) >> 6 & 1;
  cVar9 = func_0x00011d048e00();
  if (cVar9 != '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5909) = *(uint1 *)(iVar20 + 0x5909) & 0x80 | *(uint1 *)(iVar20 + 0x5909) & 0x3f | uVar10 << 6;
  xVar8 = func_0x00011d003920();
  *(xunknown1 *)(iRam000000011d022b30 + 0x62ac) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0xfad4) >> 7;
  cVar9 = func_0x00011d0039b0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5908) = *(uint1 *)(iVar20 + 0x5908) & 0x7f | uVar10 << 7;
  *(xunknown1 *)(iVar20 + 0x5bff) = *(xunknown1 *)(iVar19 + 0xfdcb);
  xVar8 = *(xunknown1 *)(iVar19 + 0xffd7);
  iVar16 = func_0x00011d202f10();
  if (iVar16 == 2) {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5e0b) = xVar8;
  *(xunknown1 *)(iRam000000011d022b30 + 0x1698) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfc5b);
  if (*(char *)(iVar20 + 0x5e0c) == '\x01') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5a8f) = xVar8;
  xVar8 = func_0x00011d003b90();
  *(xunknown1 *)(iVar20 + 0x5a90) = xVar8;
  *(uint1 *)(iVar20 + 0x590f) =
       *(uint1 *)(iVar20 + 0x590f) & 0xf8 |
       *(uint1 *)(iVar20 + 0x590f) & 3 | (*(uint1 *)(iVar19 + 0xfadb) >> 2 & 1) << 2;
  *(xunknown1 *)(iVar20 + 0x5e13) = *(xunknown1 *)(iVar19 + 0xffdf);
  *(uint1 *)(iRam000000011d022ba8 + 0x32b) =
       *(uint1 *)(iRam000000011d022ba8 + 0x32b) & 0xf0 |
       *(uint1 *)(iRam000000011d022ba8 + 0x32b) & 7 | (*(uint1 *)(iVar19 + 0x104f7) >> 3 & 1) << 3;
  uVar10 = *(uint1 *)(iVar19 + 0xfadc);
  *(xunknown1 *)(iVar20 + 0x5e1f) = *(xunknown1 *)(iVar19 + 0xffeb);
  *(uint1 *)(iVar20 + 0x5910) =
       *(uint1 *)(iVar20 + 0x5910) & 0xf0 |
       *(uint1 *)(iVar20 + 0x5910) & 3 | (uVar10 >> 2 & 1) << 2 | (uVar10 >> 3 & 1) << 3;
  iVar22 = iRam000000011d022b30;
  cVar9 = *(char *)(iVar19 + 0xffec);
  if (cVar9 == '\x01') {
    cVar9 = *(char *)(iVar20 + 0x5e0c) != '\x01';
  }
  *(char *)(iRam000000011d022b30 + 0x5e20) = cVar9;
  xVar8 = func_0x00011d018170();
  *(xunknown1 *)(iVar22 + 0x5e1e) = xVar8;
  uVar10 = func_0x00011d018660();
  iVar19 = iRam000000011d022b28;
  *(uint1 *)(iVar22 + 0x5910) =
       *(uint1 *)(iVar22 + 0x5910) & 0xc0 |
       *(uint1 *)(iVar22 + 0x5910) & 0xc | uVar10 & 1 | (*(uint1 *)(iRam000000011d022b28 + 0xfadc) >> 1 & 1) << 1 |
       (*(uint1 *)(iRam000000011d022b28 + 0xfadc) >> 4 & 3) << 4;
  *(xunknown1 *)(iVar22 + 0x5e21) = *(xunknown1 *)(iVar19 + 0xffed);
  uVar10 = *(uint1 *)(iVar19 + 0xfacc) >> 7;
  cVar9 = func_0x00011d06bcd0(*(xunknown1 *)(iVar22 + 0xdd0),*(uint1 *)(iVar22 + 0x58fd) >> 2 & 1);
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x5900) = *(uint1 *)(iVar22 + 0x5900) & 0x7f | uVar10 << 7;
  uVar10 = func_0x00011d0097e0();
  *(uint1 *)(iVar22 + 0x590f) =
       *(uint1 *)(iVar22 + 0x590f) & 0xe0 | *(uint1 *)(iVar22 + 0x590f) & 0xf | (uVar10 & 1) << 4;
  xVar8 = *(xunknown1 *)(iRam000000011d022b98 + 0xe09);
  if (*(int4 *)(pcRam000000011d022b40 + 0xc) == 2) {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x5c3d) = xVar8;
  xVar8 = func_0x00011d00da70();
  *(xunknown1 *)(iVar22 + 0x5ae8) = xVar8;
  *(xunknown1 *)(iVar22 + 0x60bc) = *(xunknown1 *)(iVar19 + 0x10288);
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xae0) & 1;
  cVar9 = func_0x00011d018d40();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x5914) = *(uint1 *)(iVar22 + 0x5914) & 0xfe | uVar10;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10289);
  cVar9 = func_0x00011d018d40();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022ba8 + 0xbd) = xVar8;
  if (*(char *)(iVar22 + 0x1cb9) == '\x02') {
    *(xunknown1 *)(iVar22 + 0x1cb8) = xVar8;
  }
  else if (*(char *)(iVar22 + 0x1cb9) == '\x03') {
    *(xunknown1 *)(iVar22 + 0x1cb8) = 0;
  }
  else {
    *(uint1 *)(iVar22 + 0x1cb8) = *(uint1 *)(iVar22 + 0x5914) & 1;
  }
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfacc) & 1;
  cVar9 = func_0x00011d012020();
  iVar20 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5900) = *(uint1 *)(iRam000000011d022b30 + 0x5900) & 0xfe | uVar10;
  xVar8 = func_0x00011d00bd20();
  *(xunknown1 *)(iVar20 + 0x5923) = xVar8;
  xVar8 = func_0x00011d00be90();
  *(xunknown1 *)(iVar20 + 0x5ab7) = xVar8;
  xVar8 = func_0x00011d012410();
  *(xunknown1 *)(iVar20 + 0x5924) = xVar8;
  xVar8 = func_0x00011d01b160();
  *(xunknown1 *)(iVar20 + 0x5963) = xVar8;
  xVar8 = func_0x00011d0016b0();
  *(xunknown1 *)(iVar20 + 0x5925) = xVar8;
  uVar10 = func_0x00011d006890(*(xunknown1 *)(iRam000000011d022ba0 + 0xefa));
  *(uint1 *)(iVar20 + 0x58fe) =
       *(uint1 *)(iVar20 + 0x58fe) & 0xc0 | *(uint1 *)(iVar20 + 0x58fe) & 0x1f | (uVar10 & 1) << 5;
  uVar10 = func_0x00011d0066b0();
  *(uint1 *)(iVar20 + 0x5908) = *(uint1 *)(iVar20 + 0x5908) & 0xfe | uVar10 & 1;
  uVar10 = func_0x00011d006760();
  *(uint1 *)(iVar20 + 0x5908) =
       *(uint1 *)(iVar20 + 0x5908) & 0xfc | *(uint1 *)(iVar20 + 0x5908) & 1 | (uVar10 & 1) << 1;
  xVar8 = func_0x00011d086db0();
  *(xunknown1 *)(iVar20 + 0x125c) = xVar8;
  xVar8 = func_0x00011d00a0f0();
  *(xunknown1 *)(iVar20 + 0x5aa8) = xVar8;
  xVar8 = func_0x00011d009f00(xVar8,1);
  *(xunknown1 *)(iVar20 + 0x1c66) = xVar8;
  xVar8 = func_0x00011d009f00(*(xunknown1 *)(iVar20 + 0x5aa8),0);
  *(xunknown1 *)(iVar20 + 0x1c67) = xVar8;
  xVar8 = func_0x00011d00a200();
  *(xunknown1 *)(iVar20 + 0x5aa9) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfc76);
  if ((*(uint1 *)(iVar20 + 0x5905) & 2) != 0) {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5aaa) = xVar8;
  *(uint1 *)(iVar20 + 0x6329) =
       *(uint1 *)(iVar20 + 0x6329) & 0xf8 |
       *(uint1 *)(iVar20 + 0x6329) & 3 | (*(uint1 *)(iRam000000011d022b28 + 0x104f5) >> 2 & 1) << 2;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfdca);
  cVar9 = func_0x00011d00c590();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5bfe) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xff2e);
  cVar9 = func_0x00011d03f770();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d62) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xff2f);
  cVar9 = func_0x00011d03f770();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d63) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xff30);
  cVar9 = func_0x00011d03f770();
  iVar6 = iRam000000011d022bb0;
  iVar22 = iRam000000011d022ba8;
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d64) = xVar8;
  *(xunknown1 *)(iVar22 + 0x98e) = *(xunknown1 *)(iVar6 + 0xb5a);
  *(xunknown1 *)(iVar20 + 0x5c7c) = *(xunknown1 *)(iVar19 + 0xfe48);
  cVar9 = func_0x00011d06bd30();
  if (cVar9 == '\0') {
    *(xunknown1 *)(iVar20 + 0x150c) = *(xunknown1 *)(iVar20 + 0x5bfe);
    cVar9 = func_0x00011d06bcc0(*(xunknown1 *)(iVar20 + 0xdd0),*(uint1 *)(iVar20 + 0x58fd) >> 2 & 1);
    if ((((cVar9 == '\0') && (*(char *)(iRam000000011d022ba0 + 0xeeb) == '\x03')) && (*pcRam000000011d022b40 == '\0'))
       || (((*(char *)(iRam000000011d022b30 + 0x150c) == '\x01' &&
            ((uint1)(*(char *)(iRam000000011d022b30 + 0x145c) - 8U) < 4)) &&
           ((cVar9 = func_0x00011d04cbb0(), cVar9 != '\0' || (cVar9 = func_0x00011d04cb50(), cVar9 != '\0'))))))
    goto code_r0x00011d020e54;
  }
  else {
code_r0x00011d020e54:
    *(xunknown1 *)(iRam000000011d022b30 + 0x150c) = 0;
  }
  iVar20 = iRam000000011d022b30;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iRam000000011d022b30 + 0x60b1) = *(xunknown1 *)(iRam000000011d022b28 + 0x1027d);
  *(xunknown2 *)(iVar20 + 0x60b6) = *(xunknown2 *)(iVar19 + 0x10282);
  xVar8 = func_0x00011d01e330();
  *(xunknown1 *)(iVar20 + 0x60b5) = xVar8;
  *(xunknown1 *)(iVar20 + 0x60b2) = *(xunknown1 *)(iVar19 + 0x1027e);
  *(xunknown1 *)(iVar20 + 0x60b3) = *(xunknown1 *)(iVar19 + 0x1027f);
  *(xunknown1 *)(iVar20 + 0x60b4) = *(xunknown1 *)(iVar19 + 0x10280);
  xVar8 = func_0x00011d01e450();
  *(xunknown1 *)(iVar20 + 0x60b8) = xVar8;
  func_0x00011cfa2c40(*param_1,param_1[1],param_1[2],*(xunknown1 *)(iVar20 + 0x4ecc),*pcRam000000011d022b40,
                      *(xunknown1 *)(iVar20 + 0x5d0e));
  func_0x00011cfa34f0(*(uint1 *)(iVar20 + 0x6329) >> 4 & 1);
  if (*(char *)(iVar20 + 0x1204) == '\x01') {
    func_0x00011d3bd790(0x700);
    cVar9 = *(char *)(iRam000000011d022b30 + 0x5c22);
  }
  else {
    func_0x00011d3bd790(0x7fff);
    cVar9 = *(char *)(iRam000000011d022b30 + 0x5c22);
  }
  if (cVar9 == '\x01') {
    func_0x00011d3bd790(0x800);
  }
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfffa);
  cVar9 = func_0x00011cfea940();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5e2e) = xVar8;
  xVar8 = func_0x00011d018720(xVar8);
  *(xunknown1 *)(iRam000000011d022b50 + 0x222) = xVar8;
  cVar9 = func_0x00011cfe7940();
  if (((cVar9 != '\0') && (cVar9 = func_0x00011d3be1f0(), cVar9 != '\0')) &&
     (cVar9 = func_0x00011cfeab90(), cVar9 == '\0')) {
    xVar13 = func_0x00011d3be660();
    *(xunknown2 *)(iVar19 + 65000) = xVar13;
    *(xunknown2 *)(iVar19 + 0xfde6) = xVar13;
  }
  xVar13 = func_0x00011d003ff0();
  iVar19 = iRam000000011d022b30;
  *(xunknown2 *)(iRam000000011d022b30 + 0x5c1a) = xVar13;
  xVar13 = func_0x00011d3be1d0();
  *(xunknown2 *)(iVar19 + 0x5c1a) = xVar13;
  if ((*(uint1 *)(iRam000000011d022b58 + 6) & 1) == 0) {
code_r0x00011d022500:
    iVar19 = iRam000000011d022b50;
    xVar13 = *(xunknown2 *)(iRam000000011d022b28 + 0xfde6);
    *(xunknown2 *)(iRam000000011d022b50 + 0x52) = xVar13;
    *(xunknown2 *)(iVar19 + 0x54) = xVar13;
    cVar9 = func_0x00011d0337b0(xRam000000011d022b80);
  }
  else {
    cVar9 = func_0x00011cff58c0();
    iVar19 = iRam000000011d022b50;
    if (cVar9 == '\0') goto code_r0x00011d022500;
    xVar13 = *(xunknown2 *)(iRam000000011d022b28 + 65000);
    *(xunknown2 *)(iRam000000011d022b50 + 0x52) = xVar13;
    *(xunknown2 *)(iVar19 + 0x54) = xVar13;
    cVar9 = func_0x00011d0337b0(xRam000000011d022b80);
  }
  if (cVar9 != '\0') {
    iVar14 = func_0x00011d0043d0();
    iVar19 = iRam000000011d022b30;
    *(int2 *)(iRam000000011d022b30 + 0x5c1e) = iVar14;
    xVar15 = func_0x00011cfa07b0(*param_1);
    xVar13 = func_0x00011d3be150((int4)iVar14,xVar15);
    *(xunknown2 *)(iVar19 + 0x5c1e) = xVar13;
  }
  xVar8 = *(xunknown1 *)(iRam000000011d022b88 + 3);
  cVar9 = func_0x00011d008f90();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x12bd) = xVar8;
  uVar10 = func_0x00011d012510();
  *(uint1 *)(iVar19 + 0x5906) =
       *(uint1 *)(iVar19 + 0x5906) & 0xc0 | *(uint1 *)(iVar19 + 0x5906) & 0x1f | (uVar10 & 1) << 5;
  xVar8 = func_0x00011cff6ef0();
  *(xunknown1 *)(iVar19 + 0x5921) = xVar8;
  xVar8 = func_0x00011d0035a0();
  *(xunknown1 *)(iVar19 + 0x4ef5) = xVar8;
  uVar10 = func_0x00011d040b80(*param_1);
  *(uint1 *)(iVar19 + 0x58fd) = *(uint1 *)(iVar19 + 0x58fd) & 0xfe | uVar10 & 1;
  iVar20 = iRam000000011d022b28;
  *(uint1 *)(iVar19 + 0x58fc) =
       *(uint1 *)(iVar19 + 0x58fc) & 0xe0 |
       *(uint1 *)(iVar19 + 0x58fc) & 0xf | (*(uint1 *)(iRam000000011d022b28 + 0xfac8) >> 4 & 1) << 4;
  xVar8 = func_0x00011cff8e20();
  *(xunknown1 *)(iVar19 + 0x4efe) = xVar8;
  *(xunknown1 *)(iRam000000011d022bb8 + 0x2b2) = xVar8;
  uVar10 = *(uint1 *)(iVar20 + 0x104fa) >> 5 & 1;
  if ((*(uint1 *)(iVar20 + 0x104f5) & 0x40) == 0) {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x632e) = *(uint1 *)(iVar19 + 0x632e) & 0xc0 | *(uint1 *)(iVar19 + 0x632e) & 0x1f | uVar10 << 5;
  *(uint1 *)(iVar19 + 0x632d) =
       *(uint1 *)(iVar19 + 0x632d) & 0x80 |
       *(uint1 *)(iVar19 + 0x632d) & 0x3f | (*(uint1 *)(iVar20 + 0x104f9) >> 6 & 1) << 6;
  xVar8 = func_0x00011d38e4c0(*param_1);
  *(xunknown1 *)(iVar19 + 0xdd2) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x4e39);
  xVar15 = func_0x00011cfd1880();
  xVar17 = func_0x00011cfd18a0();
  xVar8 = func_0x00011cfb0bf0(xVar8,xVar15,xVar17);
  *(xunknown1 *)(iVar19 + 0xdd4) = xVar8;
  cVar9 = func_0x00011cfb0f90();
  if (cVar9 != '\0') {
    *(xunknown1 *)(iVar19 + 0xe31) = 0;
    *(xunknown1 *)(iRam000000011d022b50 + 8) = 4;
  }
  iVar19 = iRam000000011d022b30;
  cVar9 = func_0x00011cfb0f90(*(xunknown1 *)(iRam000000011d022b30 + 0xdd4));
  if (cVar9 == '\0') {
    *(xunknown2 *)(iRam000000011d022b50 + 10) = 0;
    *(xunknown2 *)(iVar19 + 4000) = 0;
  }
  iVar20 = iRam000000011d022b30;
  xVar13 = func_0x00011d000300(*(xunknown1 *)(iRam000000011d022b30 + 0xdd6));
  *(xunknown2 *)(iVar20 + 0xde8) = xVar13;
  *(xunknown2 *)(iVar20 + 0xde4) = xVar13;
  xVar13 = func_0x00011d001360(*(xunknown1 *)(iVar20 + 0xdd6));
  *(xunknown2 *)(iVar20 + 0xdea) = xVar13;
  *(xunknown2 *)(iVar20 + 0xde6) = xVar13;
  iVar19 = iRam000000011d022b28;
  *(xunknown2 *)(iVar20 + 0x6246) = *(xunknown2 *)(iRam000000011d022b28 + 0x10412);
  xVar13 = func_0x00011cf7f750(*param_1,*(xunknown2 *)(iVar20 + 0xde0),*(xunknown1 *)(iVar20 + 0xddc));
  *(xunknown2 *)(iVar20 + 0xdd8) = xVar13;
  xVar13 = func_0x00011d007340();
  *(xunknown2 *)(iRam000000011d022b50 + 0x1be) = xVar13;
  uVar10 = func_0x00011d00c110();
  *(uint1 *)(iVar20 + 0x5902) =
       *(uint1 *)(iVar20 + 0x5902) & 0xf0 | *(uint1 *)(iVar20 + 0x5902) & 7 | (uVar10 & 1) << 3;
  uVar10 = func_0x00011d00c200();
  *(uint1 *)(iVar20 + 0x590c) = *(uint1 *)(iVar20 + 0x590c) & 0xfe | uVar10 & 1;
  uVar26 = *(uint1 *)(iVar19 + 0xfad1) >> 3 & 1;
  cVar9 = func_0x00011d00c350();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    uVar26 = (uint4)*(uint2 *)(iRam000000011d022b58 + 0x272);
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5905) =
       *(uint1 *)(iRam000000011d022b30 + 0x5905) & 0xf0 |
       *(uint1 *)(iRam000000011d022b30 + 0x5905) & 7 | (uint1)((uVar26 & 1) << 3);
  xVar8 = func_0x00011cfe9550(*(xunknown1 *)(iVar19 + 0x4ef1),*(xunknown1 *)(iVar19 + 0xde3));
  *(xunknown1 *)(iVar19 + 0xddd) = xVar8;
  xVar8 = func_0x00011cfe7820();
  *(xunknown1 *)(iVar19 + 0xdde) = xVar8;
  *(uint1 *)(iVar19 + 0x120b) = *(uint1 *)(iVar19 + 0x5907) >> 3 & 1;
  xVar8 = func_0x00011cf954e0();
  *(xunknown1 *)(iVar19 + 0x120a) = xVar8;
  func_0x00011cf95650(axStack_54);
  iVar20 = iRam000000011d022b28;
  *(xunknown2 *)(iVar19 + 0x1206) = axStack_54[0];
  *(xunknown2 *)(iVar19 + 0x1208) = xStack_50;
  xVar13 = *(xunknown2 *)(iRam000000011d022b50 + 0x1a);
  *(xunknown2 *)(iVar19 + 0x1216) = xVar13;
  *(xunknown2 *)(iVar20 + 0x104c4) = xVar13;
  xVar8 = func_0x00011d001e10();
  *(xunknown1 *)(iVar19 + 0x59a8) = xVar8;
  xVar18 = func_0x00011cf6c6b0();
  func_0x00011cf75830(xVar18,*param_1,param_1[1]);
  xVar13 = func_0x00011cf6c710(*(xunknown1 *)(iVar19 + 0xe0b),*(xunknown1 *)(iVar19 + 0xe06),*param_1);
  *(xunknown2 *)(iVar19 + 0xebe) = xVar13;
  xVar13 = func_0x00011cf6e6c0();
  *(xunknown2 *)(iVar19 + 0x5d1c) = xVar13;
  xVar8 = func_0x00011cf6e740();
  *(xunknown1 *)(iVar19 + 0x5d19) = xVar8;
  cVar9 = func_0x00011d01b670();
  *(uint1 *)(iVar19 + 0x5913) = *(uint1 *)(iVar19 + 0x5913) & 0x7f | cVar9 << 7;
  cVar9 = *(char *)(iVar20 + 0x10015);
  cVar11 = func_0x00011d041860();
  if (cVar11 == '\0') {
    *(char *)(iVar19 + 0x5e49) = cVar9;
    if (cVar9 == '\x01') {
      xVar8 = func_0x00011d015f30();
      *(xunknown1 *)(iVar19 + 0x5f14) = xVar8;
    }
    else if (cVar9 == '\x02') {
      xVar8 = func_0x00011d015f30();
      *(xunknown1 *)(iVar19 + 0x609e) = xVar8;
    }
    else if (cVar9 == '\x03') {
      xVar8 = func_0x00011d015f30();
      *(xunknown1 *)(iVar19 + 0x609f) = xVar8;
    }
    else if (cVar9 == '\x04') {
      xVar8 = func_0x00011d015f30();
      *(xunknown1 *)(iVar19 + 0x60a0) = xVar8;
    }
    else {
      if (cVar9 != '\x05') goto code_r0x00011d02125c;
      xVar8 = func_0x00011d015f30();
      *(xunknown1 *)(iVar19 + 0x60a1) = xVar8;
    }
  }
  else {
    *(xunknown1 *)(iVar19 + 0x5e49) = 0;
code_r0x00011d02125c:
    xVar8 = func_0x00011d015f30();
    *(xunknown1 *)(iRam000000011d022b30 + 0x5f13) = xVar8;
  }
  xVar8 = func_0x00011d0161b0();
  iVar20 = iRam000000011d022b50;
  *(xunknown1 *)(iRam000000011d022b50 + 0x230) = xVar8;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iVar20 + 0x231) = *(xunknown1 *)(iRam000000011d022b28 + 0x10015);
  xVar13 = func_0x00011cf71400();
  iVar20 = iRam000000011d022b30;
  *(xunknown2 *)(iRam000000011d022b30 + 0x5cfe) = xVar13;
  xVar13 = func_0x00011cf71480();
  *(xunknown2 *)(iVar20 + 0x5d00) = xVar13;
  xVar13 = func_0x00011cf71500();
  *(xunknown2 *)(iVar20 + 0x5d02) = xVar13;
  xVar8 = func_0x00011cf6c740();
  *(xunknown1 *)(iVar20 + 0x5bee) = xVar8;
  xVar8 = func_0x00011cf94ce0(*(xunknown1 *)(iVar20 + 0x5a0b));
  *(xunknown1 *)(iVar20 + 0xe04) = xVar8;
  xVar8 = func_0x00011cf94d50(*(xunknown1 *)(iVar20 + 0x5a0b));
  *(xunknown1 *)(iVar20 + 0xe05) = xVar8;
  if ((param_2 != '\0') || (*(char *)(iVar19 + 0xfde2) == '$')) {
    xVar8 = func_0x00011d039b30(*param_1,param_1[1]);
    *(xunknown1 *)(iRam000000011d022b30 + 0x5c16) = xVar8;
    *(xunknown1 *)(iRam000000011d022b28 + 0xfde2) = xVar8;
  }
  xVar8 = func_0x00011d03e160();
  iVar20 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x5c16) = xVar8;
  cVar9 = func_0x00011d0126c0();
  *(uint1 *)(iVar20 + 0x5901) = *(uint1 *)(iVar20 + 0x5901) & 0x7f | cVar9 << 7;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfcb5);
  cVar9 = func_0x00011cfccd40();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5ae9) = xVar8;
  uVar10 = func_0x00011d012180();
  *(uint1 *)(iVar20 + 0x5901) = *(uint1 *)(iVar20 + 0x5901) & 0xfe | uVar10 & 1;
  xVar8 = func_0x00011d009a90();
  *(xunknown1 *)(iVar20 + 0x5aac) = xVar8;
  iVar22 = iRam000000011d022b30;
  uVar10 = *(uint1 *)(iVar19 + 0xfadb) >> 3 & 1;
  if ((*(char *)(iVar20 + 0x5c3d) == '\x02') && (*(int4 *)(pcRam000000011d022b40 + 0xc) == 1)) {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x590f) =
       *(uint1 *)(iRam000000011d022b30 + 0x590f) & 0xf0 | *(uint1 *)(iRam000000011d022b30 + 0x590f) & 7 | uVar10 << 3;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x1046d);
  cVar9 = func_0x00011d03f770();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x62a1) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10469);
  cVar9 = func_0x00011d03f770();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x629d) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x1046a);
  cVar9 = func_0x00011d03f770();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x629e) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10471);
  cVar9 = func_0x00011d03f770();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x62a5) = xVar8;
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad5) >> 1 & 1;
  cVar9 = func_0x00011cfd3fd0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x5909) = *(uint1 *)(iVar22 + 0x5909) & 0xfc | *(uint1 *)(iVar22 + 0x5909) & 1 | uVar10 << 1;
  uVar10 = *(uint1 *)(iVar19 + 0xfacb) >> 4 & 1;
  cVar9 = func_0x00011d009e30();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x58ff) = *(uint1 *)(iVar22 + 0x58ff) & 0xe0 | *(uint1 *)(iVar22 + 0x58ff) & 0xf | uVar10 << 4;
  xVar12 = func_0x00011d002990();
  *(xunknown1 *)(iVar22 + 0x5962) = xVar12;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfb2d);
  xVar15 = func_0x00011d03d060(*(xunknown1 *)(iVar22 + 0x59a8),*(uint1 *)(iVar22 + 0x58fd) >> 1 & 1,
                               *(xunknown1 *)(iVar22 + 0x5c17));
  xVar8 = func_0x00011d0380a0(xVar12,xVar8,xVar15);
  *(xunknown1 *)(iVar22 + 0x5961) = xVar8;
  uVar10 = func_0x00011d002d10();
  *(uint1 *)(iVar22 + 0x58fc) =
       *(uint1 *)(iVar22 + 0x58fc) & 0xf8 | *(uint1 *)(iVar22 + 0x58fc) & 3 | (uVar10 & 1) << 2;
  xVar8 = func_0x00011d002b80();
  *(xunknown1 *)(iVar22 + 0x5c04) = xVar8;
  xVar8 = func_0x00011d002c50();
  *(xunknown1 *)(iVar22 + 0x5c05) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0xfaca) >> 4 & 1;
  cVar9 = func_0x00011d06bcd0(*(xunknown1 *)(iVar22 + 0xdd0),*(uint1 *)(iVar22 + 0x58fd) >> 2 & 1);
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x58fe) = *(uint1 *)(iVar22 + 0x58fe) & 0xe0 | *(uint1 *)(iVar22 + 0x58fe) & 0xf | uVar10 << 4;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfb82);
  cVar9 = func_0x00011cff9c70();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x59b6) = xVar8;
  uVar10 = *(uint1 *)(iVar19 + 0xfacf) >> 6 & 1;
  cVar9 = func_0x00011d00a7b0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x5903) = *(uint1 *)(iVar22 + 0x5903) & 0x80 | *(uint1 *)(iVar22 + 0x5903) & 0x3f | uVar10 << 6;
  uVar10 = *(uint1 *)(iVar19 + 0xfad6) >> 4 & 1;
  cVar9 = func_0x00011d006910();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x590a) = *(uint1 *)(iVar22 + 0x590a) & 0xe0 | *(uint1 *)(iVar22 + 0x590a) & 0xf | uVar10 << 4;
  uVar10 = *(uint1 *)(iVar19 + 0xfadb) >> 7;
  cVar9 = func_0x00011d018470();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x590f) = *(uint1 *)(iVar22 + 0x590f) & 0x7f | uVar10 << 7;
  uVar10 = func_0x00011d003de0();
  *(uint1 *)(iVar22 + 0x590a) =
       *(uint1 *)(iVar22 + 0x590a) & 0xc0 | *(uint1 *)(iVar22 + 0x590a) & 0x1f | (uVar10 & 1) << 5;
  uVar10 = func_0x00011d018660();
  *(uint1 *)(iVar22 + 0x5910) = *(uint1 *)(iVar22 + 0x5910) & 0xfe | uVar10 & 1;
  iVar20 = iRam000000011d022b30;
  uVar10 = 0;
  if (((*(uint1 *)(iVar22 + 0x590a) >> 5 & 1) != 0) &&
     (uVar10 = *(uint1 *)(iVar19 + 0xfae0) >> 7, (*(uint1 *)(iVar22 + 0x5913) & 0x20) == 0)) {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5914) = *(uint1 *)(iRam000000011d022b30 + 0x5914) & 0x7f | uVar10 << 7;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iVar20 + 0x5e04) = *(xunknown1 *)(iRam000000011d022b28 + 0xffd0);
  xVar8 = func_0x00011d006ab0();
  *(xunknown1 *)(iVar20 + 0x5a25) = xVar8;
  uVar10 = func_0x00011d006b80();
  *(uint1 *)(iVar20 + 0x5908) =
       *(uint1 *)(iVar20 + 0x5908) & 0xf8 | *(uint1 *)(iVar20 + 0x5908) & 3 | (uVar10 & 1) << 2;
  xVar8 = func_0x00011d018990();
  *(xunknown1 *)(iVar20 + 0x5e43) = xVar8;
  *(uint1 *)(iVar20 + 0x5914) =
       *(uint1 *)(iVar20 + 0x5914) & 0xfc |
       *(uint1 *)(iVar20 + 0x5914) & 1 | (*(uint1 *)(iRam000000011d022b98 + 0xae0) >> 1 & 1) << 1;
  iVar22 = iRam000000011d022b30;
  uVar10 = *(uint1 *)(iVar19 + 0x10018);
  if (*(char *)(iVar20 + 0x1cb8) == '\0' && uVar10 < 0xb) {
    uVar25 = 1;
    if ((1L << ((uint8)uVar10 & 0x3f) & 0x6ccU) == 0) {
      uVar25 = uVar10;
    }
    uVar10 = uVar25;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5e4c) = uVar10;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iVar22 + 0x5e4d) = *(xunknown1 *)(iRam000000011d022b28 + 0x10019);
  uVar10 = *(uint1 *)(iVar19 + 0xfac9) >> 4 & 1;
  cVar9 = func_0x00011cfe78e0();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  else if (*pcRam000000011d022b40 != '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x58fd) =
       *(uint1 *)(iRam000000011d022b30 + 0x58fd) & 0xe0 |
       *(uint1 *)(iRam000000011d022b30 + 0x58fd) & 0xf | uVar10 << 4;
  iVar20 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfacf) >> 2 & 1;
  cVar9 = func_0x00011d06bb40(*(xunknown1 *)(iVar19 + 0xdd0));
  if (cVar9 != '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x5903) = *(uint1 *)(iVar19 + 0x5903) & 0xf8 | *(uint1 *)(iVar19 + 0x5903) & 3 | uVar10 << 2;
  uVar10 = *(uint1 *)(iVar20 + 0xfac9);
  *(uint1 *)(iVar19 + 0x58fd) =
       *(uint1 *)(iVar19 + 0x58fd) & 0xc0 | *(uint1 *)(iVar19 + 0x58fd) & 0x1f | (uVar10 >> 5 & 1) << 5;
  *(uint1 *)(iVar19 + 0x590f) =
       *(uint1 *)(iVar19 + 0x590f) & 0xc0 |
       *(uint1 *)(iVar19 + 0x590f) & 0x1f | (*(uint1 *)(iVar20 + 0xfadb) >> 5 & 1) << 5;
  uVar10 = uVar10 >> 6 & 1;
  cVar9 = func_0x00011cfe7900();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  uVar25 = *(uint1 *)(iVar19 + 0x58fd);
  *(uint1 *)(iVar19 + 0x58fd) = uVar25 & 0x80 | uVar25 & 0x3f | uVar10 << 6;
  *(uint1 *)(iVar19 + 0x5906) =
       *(uint1 *)(iVar19 + 0x5906) & 0xfc |
       *(uint1 *)(iVar19 + 0x5906) & 1 | (*(uint1 *)(iVar20 + 0xfad2) >> 1 & 1) << 1;
  iVar22 = iRam000000011d022b30;
  if ((*(char *)(iRam000000011d022b50 + 0x6f) == '\0') && (*(char *)(iRam000000011d022b50 + 0x70) == '\0')) {
    cVar9 = *(char *)(iVar20 + 0xfe47);
    *(char *)(iVar19 + 0x5c7b) = cVar9;
    if ((cVar9 != '\x01') || (xVar8 = 1, *(char *)(iVar22 + 0x6245) != '\x03')) goto code_r0x00011d021708;
  }
  else {
    *(xunknown1 *)(iRam000000011d022b30 + 0x5c7b) = 0;
code_r0x00011d021708:
    xVar8 = (char)((uVar25 & 0x20) >> 5);
  }
  *(xunknown1 *)(iRam000000011d022b50 + 0x1d8) = xVar8;
  iVar20 = iRam000000011d022b30;
  iVar19 = iRam000000011d022b28;
  *(xunknown1 *)(iRam000000011d022b30 + 0x62c2) = *(xunknown1 *)(iRam000000011d022b28 + 0x1048e);
  uVar10 = *(uint1 *)(iVar19 + 0xfacc) >> 2 & 1;
  cVar9 = func_0x00011cff9ee0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5900) = *(uint1 *)(iVar20 + 0x5900) & 0xf8 | *(uint1 *)(iVar20 + 0x5900) & 3 | uVar10 << 2;
  iVar22 = iRam000000011d022b30;
  uVar10 = *(uint1 *)(iVar19 + 0x104f2) >> 5 & 3;
  if (*(char *)(iVar20 + 0xdd0) == 'O') {
    uVar10 = *(uint1 *)(iRam000000011d022b88 + 2);
  }
  *(uint1 *)(iRam000000011d022b30 + 0x4dc4) = uVar10;
  func_0x00011d034e90();
  func_0x00011d034d30();
  xVar8 = func_0x00011d0092f0();
  *(xunknown1 *)(iVar22 + 0x5a8a) = xVar8;
  func_0x00011d04cd00();
  func_0x00011d02b500();
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfaca) >> 7;
  cVar9 = func_0x00011d096df0();
  if (cVar9 != '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x58fe) = *(uint1 *)(iVar22 + 0x58fe) & 0x7f | uVar10 << 7;
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xaca) >> 2 & 1;
  cVar9 = func_0x00011d006100();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x58fe) = *(uint1 *)(iVar22 + 0x58fe) & 0xf8 | *(uint1 *)(iVar22 + 0x58fe) & 3 | uVar10 << 2;
  uVar10 = *(uint1 *)(iRam000000011d022b98 + 0xaca) >> 3 & 1;
  cVar9 = func_0x00011d0061e0();
  iVar19 = iRam000000011d022b98;
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  uVar1 = *(uint1 *)(iVar22 + 0x58fe);
  uVar25 = *(uint1 *)(iRam000000011d022b98 + 0xaca) >> 1 & 1;
  if ((uVar1 & 4) != 0) {
    uVar25 = 1;
  }
  *(uint1 *)(iVar22 + 0x58fe) = uVar1 & 0xf0 | uVar1 & 4 | uVar10 << 3 | uVar1 & 1 | uVar25 << 1;
  *(xunknown1 *)(iVar22 + 0x5a9c) = *(xunknown1 *)(iVar19 + 0xc68);
  *(uint1 *)(iVar22 + 0x5905) =
       *(uint1 *)(iVar22 + 0x5905) & 0xc0 |
       *(uint1 *)(iVar22 + 0x5905) & 0x1f | (*(uint1 *)(iVar19 + 0xad1) >> 5 & 1) << 5;
  uVar10 = *(uint1 *)(iVar19 + 0xad5) & 1;
  if ((*(uint1 *)(iRam000000011d022b58 + 0xd) & 8) == 0) {
    uVar10 = 0;
  }
  *(uint1 *)(iVar22 + 0x5909) = *(uint1 *)(iVar22 + 0x5909) & 0xfe | uVar10;
  *(xunknown1 *)(iVar22 + 0x5aa6) = *(xunknown1 *)(iVar19 + 0xc72);
  *(uint1 *)(iVar22 + 0x590b) =
       *(uint1 *)(iVar22 + 0x590b) & 0xfc |
       *(uint1 *)(iVar22 + 0x590b) & 1 | (*(uint1 *)(iVar19 + 0xad7) >> 1 & 1) << 1;
  xVar8 = func_0x00011d059f80();
  *(xunknown1 *)(iVar22 + 0x6258) = xVar8;
  xVar13 = func_0x00011cf7ffb0();
  *(xunknown2 *)(iVar22 + 0x11ac) = xVar13;
  xVar8 = func_0x00011d00cef0(0);
  *(xunknown1 *)(iVar22 + 0x5a99) = xVar8;
  xVar8 = func_0x00011d00cef0(1);
  *(xunknown1 *)(iVar22 + 0x5a9a) = xVar8;
  xVar13 = func_0x00011d00d030(0);
  *(xunknown2 *)(iVar22 + 0x5df4) = xVar13;
  xVar13 = func_0x00011d00d030(1);
  *(xunknown2 *)(iVar22 + 0x5df8) = xVar13;
  iVar19 = iRam000000011d022b28;
  iVar14 = *(int2 *)(iRam000000011d022b28 + 0xffc8);
  *(int2 *)(iVar22 + 0x5dfc) = iVar14;
  iVar21 = *(int2 *)(iVar19 + 0xffcc);
  *(int2 *)(iVar22 + 0x5e00) = iVar21;
  *(xunknown2 *)(iVar22 + 0x5df6) = *(xunknown2 *)(iVar19 + 0xffc2);
  *(xunknown2 *)(iVar22 + 0x5dfa) = *(xunknown2 *)(iVar19 + 0xffc6);
  xVar13 = *(xunknown2 *)(iVar19 + 0xffca);
  if (iVar14 < 0) {
    xVar13 = 5;
  }
  *(xunknown2 *)(iVar22 + 0x5dfe) = xVar13;
  xVar13 = *(xunknown2 *)(iVar19 + 0xffce);
  if (iVar21 < 0) {
    xVar13 = 5;
  }
  *(xunknown2 *)(iVar22 + 0x5e02) = xVar13;
  xVar8 = func_0x00011d00d2d0(0);
  *(xunknown1 *)(iVar22 + 0x15c7) = xVar8;
  xVar8 = func_0x00011d00d2d0(1);
  *(xunknown1 *)(iVar22 + 0x15c8) = xVar8;
  xVar8 = func_0x00011d00d380(0);
  *(xunknown1 *)(iVar22 + 0x15c9) = xVar8;
  xVar8 = func_0x00011d00d380(1);
  *(xunknown1 *)(iVar22 + 0x15ca) = xVar8;
  xVar8 = func_0x00011d00cd70();
  *(xunknown1 *)(iVar22 + 0x5a98) = xVar8;
  cVar9 = func_0x00011cf99ba0();
  xVar8 = 0;
  if (cVar9 != '\0') {
    xVar8 = *(xunknown1 *)(iVar22 + 0x5a98);
  }
  *(xunknown1 *)(iRam000000011d022b50 + 0x31) = xVar8;
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0x104f1) >> 7;
  cVar9 = func_0x00011cfd3fb0();
  iVar20 = iRam000000011d022b30;
  if (cVar9 != '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x6325) = *(uint1 *)(iRam000000011d022b30 + 0x6325) & 0x7f | uVar10 << 7;
  *(uint1 *)(iVar20 + 0x6326) = *(uint1 *)(iVar20 + 0x6326) | 1;
  xVar8 = func_0x00011d007c90();
  *(xunknown1 *)(iVar20 + 0x62fe) = xVar8;
  pcVar5 = pcRam000000011d022b40;
  xVar8 = func_0x00011d007f40(pcRam000000011d022b40[0x2a]);
  *(xunknown1 *)(iVar20 + 0x62ff) = xVar8;
  iVar20 = iRam000000011d022b30;
  xVar8 = *(xunknown1 *)(iVar19 + 0x104cc);
  if (pcVar5[0x2a] == '\x01') {
    xVar8 = *(xunknown1 *)(iVar19 + 0x104cf);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x6300) = xVar8;
  xVar8 = func_0x00011d007f40(1);
  *(xunknown1 *)(iVar20 + 0x6302) = xVar8;
  *(uint1 *)(iVar20 + 0x5903) = *(uint1 *)(iVar20 + 0x5903) & 0x7f;
  xVar8 = func_0x00011d008c10();
  *(xunknown1 *)(iVar20 + 0x5f12) = xVar8;
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfe08) & 1;
  cVar9 = func_0x00011d008dd0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x5c3c) = *(uint1 *)(iVar20 + 0x5c3c) & 0xfe | uVar10;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfe11);
  cVar9 = func_0x00011d008e80();
  if (cVar9 == '\0') {
    xVar8 = 100;
  }
  *(xunknown1 *)(iVar20 + 0x5c45) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5a34) = *(xunknown1 *)(iVar19 + 0xfc00);
  *(uint1 *)(iVar20 + 0x5909) =
       *(uint1 *)(iVar20 + 0x5909) & 0xc0 |
       *(uint1 *)(iVar20 + 0x5909) & 0x1f | (*(uint1 *)(iVar19 + 0xfad5) >> 5 & 1) << 5;
  uVar10 = *(uint1 *)(iVar19 + 0x104fe) >> 2 & 1;
  cVar9 = func_0x00011d011450();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x6332) = *(uint1 *)(iVar20 + 0x6332) & 0xf8 | *(uint1 *)(iVar20 + 0x6332) & 3 | uVar10 << 2;
  func_0x00011cfa1fd0();
  func_0x00011cff3d20();
  func_0x00011cff1cc0();
  func_0x00011cff0cf0();
  func_0x00011cff0c50();
  func_0x00011cff0ba0();
  func_0x00011cff0ce0(2);
  func_0x00011cff2510();
  xVar8 = *(xunknown1 *)(iVar19 + 0xfe0d);
  cVar9 = func_0x00011d096df0();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5c41) = xVar8;
  func_0x00011cff1990();
  func_0x00011d067220();
  uVar10 = *(uint1 *)(iVar19 + 0x104f3);
  *(uint1 *)(iVar20 + 0x6327) =
       *(uint1 *)(iVar20 + 0x6327) & 0x80 |
       *(uint1 *)(iVar20 + 0x6327) & 0x1f | (uVar10 >> 5 & 1) << 5 | (uVar10 >> 6 & 1) << 6;
  cVar2 = *(char *)(iVar19 + 0xfc81);
  cVar11 = *(char *)(iVar19 + 0xfc82);
  cVar9 = cVar2;
  if (cVar11 == 'N') {
    cVar9 = 'N';
  }
  *(char *)(iVar20 + 0x5ab5) = cVar9;
  if (cVar2 == 'N') {
    cVar11 = 'N';
  }
  *(char *)(iVar20 + 0x5ab6) = cVar11;
  *(uint1 *)(iVar20 + 0x5905) =
       *(uint1 *)(iVar20 + 0x5905) & 0xe0 |
       *(uint1 *)(iVar20 + 0x5905) & 0xf | (*(uint1 *)(iVar19 + 0xfad1) >> 4 & 1) << 4;
  uVar10 = uVar10 >> 7;
  cVar9 = func_0x00011cff7550();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar20 + 0x6327) = *(uint1 *)(iVar20 + 0x6327) & 0x7f | uVar10 << 7;
  *(uint1 *)(iVar20 + 0x590a) =
       *(uint1 *)(iVar20 + 0x590a) & 0x80 |
       *(uint1 *)(iVar20 + 0x590a) & 0x3f | (*(uint1 *)(iVar19 + 0xfad6) >> 6 & 1) << 6;
  uVar10 = *(uint1 *)(iVar19 + 0xfdb9);
  if (uVar10 == 1) {
    uVar10 = func_0x00011cfe7c70();
    uVar10 = uVar10 ^ 1;
  }
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x5bed) = uVar10;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x1001a);
  cVar9 = func_0x00011cff8c60();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5e4e) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfdb6);
  cVar9 = func_0x00011d00dda0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5bea) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5beb) = *(xunknown1 *)(iVar19 + 0xfdb7);
  xVar8 = *(xunknown1 *)(iVar19 + 0xfdb8);
  if (*(char *)(iVar20 + 0x5e0c) == '\x01') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5bec) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5c74) = *(xunknown1 *)(iVar19 + 0xfe40);
  *(xunknown1 *)(iVar20 + 0x5c75) = *(xunknown1 *)(iVar19 + 0xfe41);
  *(xunknown1 *)(iVar20 + 0x5c2f) = 0x4e;
  if (*pcRam000000011d022b90 != 'N') {
    *pcRam000000011d022b90 = 'N';
    func_0x00011d079b90(0x4e);
  }
  iVar19 = iRam000000011d022b28;
  uVar10 = *(uint1 *)(iRam000000011d022b28 + 0xfad8) >> 2 & 1;
  cVar9 = func_0x00011d03da40();
  iVar20 = iRam000000011d022b30;
  if (cVar9 != '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x590c) =
       *(uint1 *)(iRam000000011d022b30 + 0x590c) & 0xf8 | *(uint1 *)(iRam000000011d022b30 + 0x590c) & 3 | uVar10 << 2;
  uVar10 = *(uint1 *)(iVar19 + 0xfad8) >> 3 & 1;
  cVar9 = func_0x00011d03da40();
  if (cVar9 != '\0') {
    uVar10 = 0;
  }
  uVar25 = *(uint1 *)(iVar20 + 0x590c);
  *(uint1 *)(iVar20 + 0x590c) = uVar25 & 0xf0 | uVar25 & 7 | uVar10 << 3;
  uVar10 = *(uint1 *)(iVar19 + 0xfacb) >> 7;
  cVar9 = func_0x00011d03dab0();
  iVar19 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    if ((*(uint1 *)(iRam000000011d022b58 + 0xd) & 0x20) == 0) {
      uVar10 = 0;
    }
  }
  else {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x58ff) = *(uint1 *)(iRam000000011d022b30 + 0x58ff) & 0x7f | uVar10 << 7;
  iVar20 = iRam000000011d022b28;
  *(xunknown1 *)(iVar19 + 0x6a08) = *(xunknown1 *)(iRam000000011d022b28 + 0x10bd4);
  xVar8 = *(xunknown1 *)(iVar20 + 0x1056e);
  cVar9 = func_0x00011d097880();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar19 + 0x63a2) = xVar8;
  cVar9 = func_0x00011d0977c0();
  iVar22 = iRam000000011d022b50;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b50 + 0x29d) = xVar8;
  xVar8 = func_0x00011d0115f0();
  *(xunknown1 *)(iVar19 + 0x6a23) = xVar8;
  uVar10 = *(uint1 *)(iVar20 + 0xfad7) >> 2 & 1;
  cVar9 = func_0x00011d00dcd0();
  if (cVar9 == '\0') {
    uVar10 = 0;
  }
  *(uint1 *)(iVar19 + 0x590b) = *(uint1 *)(iVar19 + 0x590b) & 0xf8 | *(uint1 *)(iVar19 + 0x590b) & 3 | uVar10 << 2;
  xVar8 = *(xunknown1 *)(iVar20 + 0xfe12);
  if (*(char *)(iVar19 + 0x5f1e) == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar19 + 0x5c46) = xVar8;
  *(xunknown1 *)(iVar19 + 0x5c47) = *(xunknown1 *)(iVar20 + 0xfe13);
  cVar9 = func_0x00011cff8ae0();
  if (cVar9 == '\0') {
    *(xunknown1 *)(iVar22 + 0x21d) = 0;
  }
  else {
    xVar8 = *(xunknown1 *)(iVar20 + 0xfe12);
    if (*(char *)(iVar19 + 0x5f1e) == '\0') {
      xVar8 = 0;
    }
    *(xunknown1 *)(iVar22 + 0x21d) = xVar8;
  }
  iVar19 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x5a2f) = *(xunknown1 *)(iRam000000011d022b28 + 0xfbfb);
  iVar20 = iRam000000011d022b30;
  if ((*(char *)(iVar19 + 0x4eee) == '\0') || (xVar8 = 0, *(char *)(iVar19 + 0xdd0) != '\x12')) {
    xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xfe78);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5cac) = xVar8;
  xVar8 = func_0x00011d014120();
  *(xunknown1 *)(iVar20 + 0x6391) = xVar8;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x1055e);
  cVar9 = func_0x00011d04e040();
  if (cVar9 != '\0') {
    xVar8 = 2;
  }
  *(xunknown1 *)(iVar20 + 0x6392) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10560);
  cVar9 = func_0x00011d04e040();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x6394) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10561);
  cVar9 = func_0x00011d04e040();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x6395) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10562);
  cVar9 = func_0x00011d04e040();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x6396) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10563);
  cVar9 = func_0x00011d04e040();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x6397) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10b62);
  if (*(char *)(iVar20 + 0x6bf5) == '\x01') {
    xVar8 = 3;
  }
  *(xunknown1 *)(iVar20 + 0x6996) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfee4);
  cVar9 = func_0x00011d0157a0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x5d18) = xVar8;
  func_0x00011d011770();
  func_0x00011d011990();
  func_0x00011d0872c0();
  func_0x00011d02b8f0();
  func_0x00011d063200();
  func_0x00011d041830();
  func_0x00011d017d00();
  func_0x00011d013f30();
  xVar8 = func_0x00011d048bc0();
  iVar22 = iRam000000011d022b50;
  *(xunknown1 *)(iRam000000011d022b50 + 0x1d9) = xVar8;
  *(xunknown1 *)(iVar20 + 0x63b8) = *(xunknown1 *)(iVar19 + 0x10584);
  xVar13 = func_0x00011d015ca0(*(xunknown1 *)(iVar20 + 0x15a6));
  *(xunknown2 *)(iVar22 + 0x1de) = xVar13;
  xVar13 = func_0x00011d004050();
  *(xunknown2 *)(iVar22 + 0x1e6) = xVar13;
  xVar13 = func_0x00011d0040e0();
  *(xunknown2 *)(iVar22 + 0x1e8) = xVar13;
  xVar13 = func_0x00011d004430();
  *(xunknown2 *)(iVar22 + 0x1ea) = xVar13;
  xVar13 = func_0x00011d0044d0();
  *(xunknown2 *)(iVar22 + 0x1ec) = xVar13;
  xVar8 = func_0x00011cffbed0();
  *(xunknown1 *)(iVar22 + 0x1ee) = xVar8;
  xVar8 = func_0x00011cffbf50();
  *(xunknown1 *)(iVar22 + 0x1ef) = xVar8;
  xVar8 = func_0x00011d0030c0();
  *(xunknown1 *)(iVar22 + 0x1f0) = xVar8;
  xVar8 = func_0x00011d003130();
  *(xunknown1 *)(iVar22 + 0x1f1) = xVar8;
  xVar8 = func_0x00011d003620();
  *(xunknown1 *)(iVar22 + 0x1f2) = xVar8;
  xVar8 = func_0x00011d003690();
  *(xunknown1 *)(iVar22 + 499) = xVar8;
  xVar8 = *param_1;
  xVar12 = param_1[2];
  xVar3 = *(xunknown1 *)(iVar20 + 0x4ecc);
  xVar15 = func_0x00011d06bd30();
  xVar13 = func_0x00011cfa24e0(xVar8,xVar12,xVar3,xVar15);
  *(xunknown2 *)(iVar22 + 0x1e2) = xVar13;
  xVar13 = func_0x00011cfa2de0();
  *(xunknown2 *)(iVar22 + 0x1e4) = xVar13;
  func_0x00011cfa9a20();
  xVar8 = func_0x00011d01e1c0();
  *(xunknown1 *)(iVar20 + 0x6c08) = xVar8;
  xVar8 = func_0x00011cf923a0();
  *(xunknown1 *)(iVar20 + 0x1cb3) = xVar8;
  iVar22 = iRam000000011d022b30;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10dd5);
  if (*(uint1 *)(iVar20 + 0x60bb) < 10) {
    xVar8 = *(xunknown1 *)(iRam000000011d022b78 + (uint8)*(uint1 *)(iVar20 + 0x60bb) * 0x32014 + 0x32009);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x6c09) = xVar8;
  xVar8 = func_0x00011d0096a0();
  *(xunknown1 *)(iVar22 + 0x6484) = xVar8;
  xVar8 = func_0x00011d04ef20();
  *(xunknown1 *)(iVar22 + 0x1587) = xVar8;
  xVar8 = 0;
  if (*(char *)(iVar22 + 0x5a16) == '\0') {
    xVar8 = func_0x00011cff5550();
  }
  iVar19 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x1583) = xVar8;
  xVar8 = func_0x00011d0159a0();
  *(xunknown1 *)(iVar19 + 0x5d40) = xVar8;
  func_0x00011cff5d60();
  cVar9 = func_0x00011d016580();
  iVar20 = iRam000000011d022b30;
  if ((cVar9 != '\0') || (xVar8 = 0, (uint1)(*(char *)(iVar19 + 0x16b7) - 2U) < 2)) {
    xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xff2d);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5d61) = xVar8;
  iVar19 = iRam000000011d022b28;
  *(uint1 *)(iVar20 + 0x58ff) = *(uint1 *)(iVar20 + 0x58ff) & 0xfe | *(uint1 *)(iRam000000011d022b28 + 0xfacb) & 1;
  iVar20 = iRam000000011d022b30;
  uVar10 = 0;
  if ((*(char *)(iRam000000011d022b50 + 0x6f) == '\0') &&
     (uVar10 = *(uint1 *)(iVar19 + 0xfadf) >> 4 & 1, *(char *)(iRam000000011d022b50 + 0x70) != '\0')) {
    uVar10 = 0;
  }
  *(uint1 *)(iRam000000011d022b30 + 0x5913) =
       *(uint1 *)(iRam000000011d022b30 + 0x5913) & 0xe0 |
       *(uint1 *)(iRam000000011d022b30 + 0x5913) & 0xf | uVar10 << 4;
  if (((*(uint1 *)(iVar20 + 0x58ff) & 1) == 0) || (uVar10 == 0)) {
    *(bool *)(iRam000000011d022b50 + 0x294) = *(char *)(iVar20 + 0x5c7b) == '\x01';
    xVar8 = 0;
  }
  else {
    *(xunknown1 *)(iRam000000011d022b50 + 0x294) = 1;
    xVar8 = 1;
  }
  *(xunknown1 *)(iRam000000011d022b50 + 0x297) = xVar8;
  iVar22 = iRam000000011d022b30;
  xVar8 = func_0x00011cffbfc0(*(xunknown1 *)(iRam000000011d022b30 + 0x4eee));
  *(xunknown1 *)(iVar22 + 0x15a7) = xVar8;
  iVar20 = iRam000000011d022b28;
  iVar19 = iRam000000011d022b28 + 0xf000;
  *(xunknown1 *)(iVar22 + 0x5d6c) = *(xunknown1 *)(iRam000000011d022b28 + 0xff38);
  *(xunknown1 *)(iVar22 + 0x5d6d) = *(xunknown1 *)(iVar20 + 0xff39);
  *(xunknown1 *)(iVar22 + 0x5d70) = *(xunknown1 *)(iVar20 + 0xff3c);
  xVar8 = *(xunknown1 *)(iVar20 + 0x10254);
  if ((*(uint1 *)(iVar22 + 0x5902) & 3) == 1) {
    xVar8 = 1;
  }
  *(xunknown1 *)(iVar22 + 0x6088) = xVar8;
  xVar8 = func_0x00011d017580();
  *(xunknown1 *)(iVar22 + 0x5d74) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0xfd1);
  cVar9 = func_0x00011cff5420();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar22 + 0x5e05) = xVar8;
  func_0x00011cfeb840();
  func_0x00011cfeb640();
  iVar19 = 0;
  do {
    *(xunknown1 *)(iVar19 + 0x6974 + iVar22) = *(xunknown1 *)(iVar19 + 0x10b40 + iVar20);
    iVar19 = iVar19 + 1;
  } while (iVar19 != 6);
  *(xunknown1 *)(iVar22 + 0x697a) = *(xunknown1 *)(iVar20 + 0x10b46);
  iVar19 = iRam000000011d022b30;
  if (*(int2 *)(iVar22 + 0x15c0) == 0) {
    xVar8 = *(xunknown1 *)(iVar20 + 0x10966);
  }
  else {
    xVar8 = *(xunknown1 *)(iVar22 + 0x15bc);
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x1697) = xVar8;
  xVar15 = func_0x00011d03aec0(0);
  xVar17 = func_0x00011d202f10();
  cVar9 = func_0x00011d03b650(xVar15,xVar17,*(xunknown1 *)(iVar19 + 0x4efa),*(xunknown1 *)(iVar19 + 0x58fa),1);
  *(char *)(iVar19 + 0x1699) = cVar9;
  if (((cVar9 == '\r') && (cVar9 = func_0x00011cc97840(), cVar9 == '\0')) &&
     (iVar14 = func_0x00011cb8e9b0(), iVar14 != 0x1150)) {
    func_0x00011d04c400();
  }
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0xffe1);
  cVar9 = func_0x00011d017b80();
  iVar20 = iRam000000011d022b30;
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iRam000000011d022b30 + 0x5e15) = xVar8;
  *(xunknown1 *)(iVar20 + 0x5e16) = *(xunknown1 *)(iVar19 + 0xffe2);
  iVar14 = *(int2 *)(iVar19 + 0xfdde);
  if (iVar14 == 4) {
    iVar14 = func_0x00011cff5fc0();
  }
  iVar19 = iRam000000011d022b30;
  *(int2 *)(iRam000000011d022b30 + 0x5c12) = iVar14;
  iVar21 = 0xc9;
  if ((*(char *)(iVar19 + 0x1364) != '\x04') && (iVar21 = iVar14, *(char *)(iVar19 + 0x1364) == '\x05')) {
    iVar21 = 0x50;
  }
  *(int2 *)(iRam000000011d022b50 + 0x220) = iVar21;
  iVar22 = iRam000000011d022b30;
  iVar20 = iRam000000011d022b28;
  iVar19 = iRam000000011d022b28 + 0xf000;
  *(xunknown1 *)(iRam000000011d022b30 + 0x5e23) = *(xunknown1 *)(iRam000000011d022b28 + 0xffef);
  *(xunknown2 *)(iVar22 + 0x5e24) = *(xunknown2 *)(iVar20 + 0xfff0);
  *(xunknown1 *)(iVar22 + 0x5e26) = *(xunknown1 *)(iVar20 + 0xfff2);
  *(xunknown1 *)(iVar22 + 0x60ba) = *(xunknown1 *)(iVar20 + 0x10286);
  xVar8 = func_0x00011cf9e9d0();
  *(xunknown1 *)(iVar22 + 0x174e) = xVar8;
  xVar8 = func_0x00011cf9e9f0();
  *(xunknown1 *)(iVar22 + 0x174f) = xVar8;
  cVar9 = func_0x00011d01ba40();
  *(char *)(iVar22 + 0x6a26) = cVar9;
  if (cVar9 == '\x02') {
    *(xunknown2 *)(iVar22 + 6000) = 0xa0a;
    cVar9 = '\0';
    uVar24 = (uint8)*(uint1 *)(iVar22 + 0x6a27);
  }
  else {
    uVar10 = *(uint1 *)(iVar22 + 0x6a27);
    if (cVar9 == '\x01') {
      uVar24 = (uint8)(int4)(uint4)uVar10;
      iVar19 = iVar19 + uVar24 * 0x24;
      *(xunknown1 *)(iVar22 + 0x1771) = *(xunknown1 *)(iVar19 + 0x1c17);
      *(xunknown1 *)(iVar22 + 6000) = *(xunknown1 *)(iVar19 + 0x1c16);
      cVar9 = uVar10 + 1;
    }
    else {
      if (cVar9 == '\x04') {
        *(xunknown1 *)(iVar22 + 0x1771) = *(xunknown1 *)(iVar20 + 0x10da7);
        xVar8 = *(xunknown1 *)(iVar20 + 0x10da6);
      }
      else {
        *(xunknown1 *)(iVar22 + 0x1771) = *(xunknown1 *)(iVar20 + 0x10da5);
        xVar8 = *(xunknown1 *)(iVar20 + 0x10da4);
      }
      *(xunknown1 *)(iRam000000011d022b30 + 6000) = xVar8;
      cVar9 = '\0';
      uVar24 = (uint8)(int4)(uint4)uVar10;
    }
  }
  iVar20 = iRam000000011d022b30;
  *(char *)(iRam000000011d022b30 + 0x1772) = cVar9;
  iVar22 = iRam000000011d022b30;
  iVar19 = iVar20 + uVar24;
  iVar20 = iVar20 + uVar24 * 0x24;
  *(bool *)(iRam000000011d022b30 + 0xdb6) =
       *(char *)(iVar19 + 0x6be8) != *(char *)(iVar20 + 0x6a4b) ||
       *(char *)(iVar19 + 0x6bdc) != *(char *)(iVar20 + 0x6a4a);
  iVar19 = iRam000000011d022b28;
  *(uint1 *)(iVar22 + 0x5913) =
       *(uint1 *)(iVar22 + 0x5913) & 0x80 |
       *(uint1 *)(iVar22 + 0x5913) & 0x3f | (*(uint1 *)(iRam000000011d022b28 + 0xfadf) >> 6 & 1) << 6;
  uVar25 = *(uint1 *)(iVar19 + 0xfae0);
  uVar10 = uVar25 >> 3 & 1;
  if (*(char *)(iVar22 + 0x5d6a) == '\x01') {
    uVar10 = 0;
  }
  uVar25 = uVar25 >> 4 & 1;
  if (uVar10 == 0) {
    uVar25 = 0;
  }
  *(uint1 *)(iVar22 + 0x5914) =
       *(uint1 *)(iVar22 + 0x5914) & 0xe0 | *(uint1 *)(iVar22 + 0x5914) & 7 | uVar10 << 3 | uVar25 << 4;
  cVar9 = *(char *)(iVar19 + 0x1001b);
  cVar11 = func_0x00011d016a60();
  if (cVar11 == '\0') {
    *(xunknown1 *)(iVar22 + 0x5e4f) = 0;
    xVar8 = 0;
    if (*(char *)(iRam000000011d022b50 + 0x70) == '\0') goto code_r0x00011d022300;
  }
  else {
    *(char *)(iVar22 + 0x5e4f) = cVar9;
    if (*(char *)(iRam000000011d022b50 + 0x70) == '\0') {
      xVar8 = cVar9 == '\x01';
      goto code_r0x00011d022300;
    }
  }
  xVar8 = *(xunknown1 *)(iRam000000011d022b30 + 0x173e);
code_r0x00011d022300:
  iVar22 = iRam000000011d022b50;
  *(xunknown1 *)(iRam000000011d022b50 + 0x23c) = xVar8;
  iVar19 = iRam000000011d022b28;
  func_0x00011ca370a4(axStack_54,iRam000000011d022b28 + 0x1001c,0x54);
  func_0x00011ca370a4(iVar22 + 0x240,axStack_54,0x54);
  func_0x00011d03aec0(0);
  xVar8 = func_0x00011d06ff90();
  iVar20 = iRam000000011d022b30;
  *(xunknown1 *)(iRam000000011d022b30 + 0x1751) = xVar8;
  func_0x00011cfea9c0(1);
  xVar8 = *(xunknown1 *)(iVar19 + 0x1007e);
  cVar9 = func_0x00011cfd3e80();
  if (cVar9 == '\0') {
    xVar8 = 2;
  }
  *(xunknown1 *)(iVar20 + 0x4bd2) = xVar8;
  xVar8 = func_0x00011d01b8c0();
  *(xunknown1 *)(iVar20 + 0x4bd3) = xVar8;
  xVar8 = func_0x00011d01b980();
  *(xunknown1 *)(iVar20 + 0x4bd4) = xVar8;
  xVar8 = func_0x00011cff3c10();
  *(xunknown1 *)(iVar20 + 0x1775) = xVar8;
  xVar8 = func_0x00011d01bc00();
  *(xunknown1 *)(iVar22 + 0x2a6) = xVar8;
  if (*(char *)(iVar20 + 0x6bfa) == '\0') {
    *(xunknown1 *)(iVar20 + 0x6bf8) = 0;
    uVar10 = *(uint1 *)(iVar19 + 0x104f6) >> 2 & 1;
  }
  else {
    *(xunknown1 *)(iVar20 + 0x6bf8) = *(xunknown1 *)(iVar19 + 0x10dc4);
    uVar10 = 0;
    if (*(char *)(iVar20 + 0x6bfa) != '\x01') {
      uVar10 = *(uint1 *)(iVar19 + 0x104f6) >> 2 & 1;
    }
  }
  iVar20 = iRam000000011d022b30;
  *(uint1 *)(iRam000000011d022b30 + 0x632a) =
       *(uint1 *)(iRam000000011d022b30 + 0x632a) & 0xf8 | *(uint1 *)(iRam000000011d022b30 + 0x632a) & 3 | uVar10 << 2;
  iVar19 = iRam000000011d022b28;
  xVar8 = *(xunknown1 *)(iRam000000011d022b28 + 0x1028b);
  cVar9 = func_0x00011d0414c0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x60bf) = xVar8;
  xVar8 = func_0x00011d01cf30();
  *(xunknown1 *)(iVar20 + 0x60be) = xVar8;
  *(xunknown1 *)(iVar20 + 0x60c0) = *(xunknown1 *)(iVar19 + 0x1028c);
  *(xunknown1 *)(iVar20 + 0x60c1) = *(xunknown1 *)(iVar19 + 0x1028d);
  *(xunknown1 *)(iVar20 + 0x60c2) = *(xunknown1 *)(iVar19 + 0x1028e);
  xVar8 = func_0x00011d01e780();
  *(xunknown1 *)(iVar20 + 0x60c3) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10275);
  cVar9 = F_5E6520();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x60a9) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x10276);
  cVar9 = F_5E65E0();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x60aa) = xVar8;
  xVar8 = func_0x00011d01c450();
  *(xunknown1 *)(iVar20 + 0x1c9c) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x1026e);
  cVar9 = func_0x00011d014a50();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x60a2) = xVar8;
  xVar8 = *(xunknown1 *)(iVar19 + 0x1026f);
  cVar9 = func_0x00011d00e730();
  if (cVar9 == '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x60a3) = xVar8;
  xVar8 = func_0x00011d014b10();
  *(xunknown1 *)(iVar20 + 0x1c8f) = xVar8;
  xVar8 = func_0x00011d00e420();
  *(xunknown1 *)(iVar20 + 0x1c90) = xVar8;
  *(bool *)(iVar20 + 0x1c91) = *(char *)(iVar20 + 0x60a8) == '\x01';
  xVar8 = *(xunknown1 *)(iVar19 + 0x10dcf);
  cVar9 = func_0x00011cf5fa60();
  if (cVar9 != '\0') {
    xVar8 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x6c03) = xVar8;
  uVar10 = func_0x00011d01e0c0();
  *(uint1 *)(iVar20 + 0x632a) =
       *(uint1 *)(iVar20 + 0x632a) & 0xe0 | *(uint1 *)(iVar20 + 0x632a) & 0xf | (uVar10 & 1) << 4;
  uVar10 = func_0x00011d01e150();
  *(uint1 *)(iVar20 + 0x632a) =
       *(uint1 *)(iVar20 + 0x632a) & 0xc0 | *(uint1 *)(iVar20 + 0x632a) & 0x1f | (uVar10 & 1) << 5;
  func_0x00011cbf8160();
  return;
}
