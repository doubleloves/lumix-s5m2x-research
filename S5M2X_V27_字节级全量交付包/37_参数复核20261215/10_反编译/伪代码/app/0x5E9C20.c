
void F_5E9C20(void)

{
  uint1 uVar1;
  char cVar2;
  char *pcVar3;
  int8 iVar4;
  bool bVar5;
  char cVar6;
  xunknown1 xVar7;
  char cVar8;
  uint1 uVar9;
  xunknown1 xVar10;
  xunknown2 xVar11;
  int2 iVar12;
  xunknown4 xVar13;
  int4 iVar14;
  xunknown4 xVar15;
  int8 iVar16;
  xunknown8 xVar17;
  uint8 uVar18;
  int2 iVar19;
  int8 iVar20;
  int8 unaff_x19;
  int8 unaff_x20;
  uint1 *unaff_x21;
  int8 unaff_x22;
  uint4 uVar21;
  int8 unaff_x24;
  int8 unaff_x25;
  uint1 uVar22;
  int8 iVar23;
  int8 in_stack_00000060;
  int4 in_stack_00000068;
  uint4 uStack000000000000006c;
  xunknown8 xStack0000000000000078;
  xunknown4 in_stack_00000080;
  
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5d75) = 0;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff42);
  cVar6 = func_0x00011d017080();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5d76) = xVar7;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff43);
  cVar6 = func_0x00011d017190();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5d77) = xVar7;
  *(xunknown1 *)(iVar16 + 0x5d78) = 0;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff45);
  cVar6 = func_0x00011d017300();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5d79) = xVar7;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0x100ed);
  cVar6 = func_0x00011d017440();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5f21) = xVar7;
  xVar7 = func_0x00011d011fd0();
  *(xunknown1 *)(iVar16 + 0x5aad) = xVar7;
  uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfac7) & 1;
  cVar6 = func_0x00011d003450();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x58fb) = *(uint1 *)(iVar16 + 0x58fb) & 0xfe | uVar9;
  *(xunknown1 *)(iVar16 + 0x58fa) = 0;
  func_0x00011d041da0(0);
  xVar7 = func_0x00011d0418b0(*unaff_x21);
  *(xunknown1 *)(iVar16 + 0x4efa) = xVar7;
  xVar11 = func_0x00011d03bc20(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59ac) = xVar11;
  xVar11 = func_0x00011d03bc60(*unaff_x21,*(xunknown1 *)(iVar16 + 0x4efa));
  *(xunknown2 *)(iVar16 + 0x59ae) = xVar11;
  xVar11 = func_0x00011d04d830(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59b0) = xVar11;
  xVar11 = func_0x00011d04e550(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59b2) = xVar11;
  xVar11 = func_0x00011d041a60(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x5a96) = xVar11;
  xVar11 = func_0x00011d03bd50(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x5c48) = xVar11;
  xVar11 = func_0x00011d0420e0(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59b4) = xVar11;
  xVar11 = func_0x00011d03bda0(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x609c) = xVar11;
  xVar7 = func_0x00011d01c760();
  *(xunknown1 *)(iVar16 + 0x58fa) = xVar7;
  xVar7 = *(xunknown1 *)(iRam000000011d022b98 + 0x98);
  if ((*(uint1 *)(iVar16 + 0x58fd) & 4) == 0) {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x4ecc) = xVar7;
  *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x67) = xVar7;
  func_0x00011d041da0();
  xVar7 = func_0x00011d0418b0(*unaff_x21);
  *(xunknown1 *)(iVar16 + 0x4efa) = xVar7;
  xVar11 = func_0x00011d03bc20(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59ac) = xVar11;
  xVar11 = func_0x00011d03bc60(*unaff_x21,*(xunknown1 *)(iVar16 + 0x4efa));
  *(xunknown2 *)(iVar16 + 0x59ae) = xVar11;
  xVar11 = func_0x00011d04d830(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59b0) = xVar11;
  xVar11 = func_0x00011d04e550(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59b2) = xVar11;
  xVar11 = func_0x00011d041a60(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x5a96) = xVar11;
  xVar11 = func_0x00011d03bd50(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x5c48) = xVar11;
  xVar11 = func_0x00011d0420e0(*unaff_x21);
  *(xunknown2 *)(iVar16 + 0x59b4) = xVar11;
  xVar11 = func_0x00011d03bda0(*unaff_x21);
  *(xunknown2 *)(iRam000000011d022ba8 + 0x9c) = xVar11;
  if (((**(char **)(unaff_x25 + 0xb40) == '\0') || (*(char *)(iVar16 + 0x1456) != '\x01')) &&
     (iVar16 = *(int8 *)(unaff_x19 + 0xb30), *(char *)(iVar16 + 0x6a0a) != '\x01')) {
    xVar7 = func_0x00011d046800();
    *(xunknown1 *)(iVar16 + 0x5aed) = xVar7;
  }
  else {
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5aed) = 0;
  }
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar16 + 0xfacd) >> 6 & 1;
  if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 0xd) & 1) == 0) {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x5901) = *(uint1 *)(iVar23 + 0x5901) & 0x80 | *(uint1 *)(iVar23 + 0x5901) & 0x3f | uVar9 << 6;
  xVar7 = func_0x00011cff89c0();
  *(xunknown1 *)(iVar23 + 0x5a91) = xVar7;
  xVar11 = func_0x00011d01cd00();
  *(xunknown2 *)(iVar23 + 0x5a92) = xVar11;
  iVar23 = *(int8 *)(unaff_x22 + 0xb50);
  *(xunknown2 *)(iVar23 + 0x68) = xVar11;
  xVar11 = func_0x00011d03aec0(0);
  func_0x00011d00b900(xVar11);
  xVar7 = *(xunknown1 *)(iVar16 + 0xff41);
  cVar6 = func_0x00011d016f70();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(iVar23 + 0x21c) != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5d75) = xVar7;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff42);
  cVar6 = func_0x00011d017080();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5d76) = xVar7;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff43);
  cVar6 = func_0x00011d017190();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5d77) = xVar7;
  *(xunknown1 *)(iVar16 + 0x5d78) = 0;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff45);
  cVar6 = func_0x00011d017300();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5d79) = xVar7;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0x100ed);
  cVar6 = func_0x00011d017440();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  else if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x21c) != '\0') {
    xVar7 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5f21) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  uStack000000000000006c = (uint4)*(uint1 *)(iVar23 + 0x100ea);
  cVar6 = func_0x00011d01bd00();
  uVar21 = uStack000000000000006c;
  if (cVar6 == '\0') {
    uVar21 = 1;
  }
  *(char *)(iVar16 + 0x5f1e) = (char)uVar21;
  xVar7 = func_0x00011d01c360();
  *(xunknown1 *)(iVar16 + 0x5f1f) = xVar7;
  xVar7 = func_0x00011d01c3f0();
  *(xunknown1 *)(iVar16 + 0x5f20) = xVar7;
  func_0x00011d01bec0();
  uVar9 = *(uint1 *)(iVar23 + 0x104fd);
  if (*(char *)(*(int8 *)(unaff_x25 + 0xb40) + 0x36) == '\0') {
    *(uint1 *)(iVar16 + 0x6329) =
         *(uint1 *)(iVar16 + 0x6329) & 0xf0 |
         *(uint1 *)(iVar16 + 0x6329) & 7 | (*(uint1 *)(iVar23 + 0x104f5) >> 3 & 1) << 3;
    *(uint1 *)(iVar16 + 0x6331) =
         *(uint1 *)(iVar16 + 0x6331) & 0xf0 | (uVar9 >> 3 & 1) << 3 |
         *(uint1 *)(iVar16 + 0x6331) & 3 | (uVar9 >> 2 & 1) << 2;
    uVar9 = uVar9 >> 4 & 1;
  }
  else {
    *(uint1 *)(iVar16 + 0x6329) =
         *(uint1 *)(iVar16 + 0x6329) & 0xf0 |
         *(uint1 *)(iVar16 + 0x6329) & 7 | (*(uint1 *)(iVar23 + 0x104f5) >> 3 & 1) << 3;
    *(uint1 *)(iVar16 + 0x6331) =
         *(uint1 *)(iVar16 + 0x6331) & 0xf0 | *(uint1 *)(iVar16 + 0x6331) & 3 | (uVar9 >> 2 & 1) << 2;
    uVar9 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x6331) = *(uint1 *)(iVar16 + 0x6331) & 0xe0 | *(uint1 *)(iVar16 + 0x6331) & 0xf | uVar9 << 4;
  uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0x104fa) >> 6 & 1;
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 != '\0') {
    uVar9 = 1;
  }
  *(uint1 *)(iVar16 + 0x632e) = *(uint1 *)(iVar16 + 0x632e) & 0x80 | *(uint1 *)(iVar16 + 0x632e) & 0x3f | uVar9 << 6;
  xVar7 = func_0x00011d03bbf0(*(xunknown1 *)(iVar16 + 0x4efa));
  *(xunknown1 *)(iVar16 + 0x1452) = xVar7;
  xVar11 = func_0x00011d03bd40(*(xunknown2 *)(iVar16 + 0x59b0));
  *(xunknown2 *)(iVar16 + 0x1454) = xVar11;
  uStack000000000000006c = (uint4)*unaff_x21;
  xVar13 = func_0x00011cfd18c0();
  xVar7 = func_0x00011cfb13b0(uStack000000000000006c,xVar13,0);
  *(xunknown1 *)(iVar16 + 0x6245) = xVar7;
  *(xunknown1 *)(*(int8 *)(in_stack_00000060 + 0xb48) + 5) = xVar7;
  xVar7 = func_0x00011d0064c0();
  *(xunknown1 *)(iVar16 + 22999) = xVar7;
  xVar7 = *(xunknown1 *)(iRam000000011d022b28 + 0xfee6);
  if (*(char *)(iRam000000011d022b48 + 5) == '\x04') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iRam000000011d022bb8 + 0x586) = xVar7;
  xVar11 = func_0x00011d00a550();
  *(xunknown2 *)(iVar16 + 0x5aa4) = xVar11;
  xVar11 = func_0x00011d0049e0();
  *(xunknown2 *)(iVar16 + 0x6318) = xVar11;
  *(xunknown2 *)(iVar16 + 0x13d0) = xVar11;
  *(xunknown1 *)(iVar16 + 0x60b9) = *(xunknown1 *)(iRam000000011d022bb0 + 0x285);
  if (((*(uint1 *)(iVar16 + 0x5901) >> 6 & 1) == 0) && (cVar6 = func_0x00011cff5640(0x8bd8), cVar6 == '\0')) {
    xVar11 = func_0x00011d004810(0x8bd8);
    *(xunknown2 *)(iVar16 + 0x13d6) = xVar11;
  }
  else {
    *(xunknown2 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x13d6) = 0x8bd8;
  }
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  cVar6 = *(char *)(iVar16 + 0x10dc1);
  cVar8 = func_0x00011cf8a530();
  if (cVar8 == '\0') {
    iVar20 = *(int8 *)(unaff_x19 + 0xb30);
    iVar23 = iVar20 + 0x6000;
    *(char *)(iVar20 + 0x6bf5) = cVar6;
    if (cVar6 != '\x01') {
      uVar9 = *(uint1 *)(iVar16 + 0x10bf0);
      goto code_r0x00011d01fb98;
    }
    *(xunknown1 *)(iVar20 + 0x6a24) = 0;
    xVar7 = func_0x00011d01b850();
    *(xunknown1 *)(iVar23 + 0xa25) = xVar7;
    bVar5 = false;
  }
  else {
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x6bf5) = 0;
    uVar9 = *(uint1 *)(iVar16 + 0x10bf0);
code_r0x00011d01fb98:
    uVar21 = (uint4)uVar9;
    iVar16 = *(int8 *)(unaff_x19 + 0xb30) + 0x6000;
    *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x6a24) = uVar9;
    xVar7 = func_0x00011d01b850();
    *(xunknown1 *)(iVar16 + 0xa25) = xVar7;
    bVar5 = uVar21 == 1;
  }
  *(bool *)(*(int8 *)(unaff_x22 + 0xb50) + 0x29c) = bVar5;
  xVar11 = func_0x00011d019590();
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown2 *)(iVar16 + 0x6a0c) = xVar11;
  pcVar3 = pcRam000000011d022b68;
  if (*(char *)(iVar16 + 0x6a0a) != *pcRam000000011d022b68) {
    func_0x00011cf66850(0);
    *pcVar3 = *(char *)(iVar16 + 0x6a0a);
  }
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0x10dc7);
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  if (*(char *)(iVar16 + 0x6bf5) == '\x01') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x6bfb) = xVar7;
  cVar6 = func_0x00011d041860();
  if (cVar6 == '\0') {
    if (**(char **)(unaff_x25 + 0xb40) == '\0') {
      func_0x00011d03aec0(0);
      xVar11 = func_0x00011d06dec0();
      *(xunknown2 *)(iVar16 + 0x145e) = xVar11;
      func_0x00011d03aec0(0);
      xVar7 = func_0x00011d06de70();
      *(xunknown1 *)(iVar16 + 0x145c) = xVar7;
      func_0x00011d03aec0(0);
      xVar7 = func_0x00011d06dfd0();
      *(xunknown1 *)(iVar16 + 0x145a) = xVar7;
      func_0x00011d03aec0(0);
      xVar7 = func_0x00011d06e2a0();
      *(xunknown1 *)(iVar16 + 0x1460) = xVar7;
      func_0x00011d03aec0(0);
      xVar7 = func_0x00011d06e2f0();
      *(xunknown1 *)(iVar16 + 0x1461) = xVar7;
      xVar7 = func_0x00011d03bc00(0);
      iVar23 = *(int8 *)(unaff_x22 + 0xb50);
      *(xunknown1 *)(iVar23 + 0x4c) = xVar7;
      xVar11 = func_0x00011d03aec0(0);
      *(xunknown2 *)(iVar23 + 0x4e) = xVar11;
      cVar6 = func_0x00011d06bcc0(*(xunknown1 *)(iVar16 + 0xdd0),*(uint1 *)(iVar16 + 0x58fd) >> 2 & 1);
      xVar7 = *(xunknown1 *)(iVar16 + 0x59d4);
      if (cVar6 != '\0') {
        xVar7 = *(xunknown1 *)(iVar16 + 0x59d5);
      }
      *(xunknown1 *)(iVar23 + 0x50) = xVar7;
      iVar12 = func_0x00011cb8e9b0();
      if (iVar12 == 0x403e) {
        if (*(char *)(iVar16 + 0x1c9e) == '\0') {
          *(xunknown1 *)(iVar23 + 0x50) = *(xunknown1 *)(iVar16 + 0x59d4);
        }
        else {
          *(xunknown1 *)(iVar23 + 0x50) = *(xunknown1 *)(iVar16 + 0x59d5);
        }
      }
      cVar6 = *(char *)(*(int8 *)(unaff_x19 + 0xb30) + 0x58fa);
      if ((-1 < *(int2 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x4e)) && (cVar6 == '\x01')) {
        *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x51) = 1;
        goto code_r0x00011d01fcf8;
      }
      goto code_r0x00011d01fcf0;
    }
    func_0x00011d03aec0(0);
    xVar11 = func_0x00011d06dec0();
    *(xunknown2 *)(iVar16 + 0x145e) = xVar11;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06de70();
    *(xunknown1 *)(iVar16 + 0x145c) = xVar7;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06dfd0();
    *(xunknown1 *)(iVar16 + 0x145a) = xVar7;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06e2a0();
    *(xunknown1 *)(iVar16 + 0x1460) = xVar7;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06e2f0();
    *(xunknown1 *)(iVar16 + 0x1461) = xVar7;
    xVar7 = func_0x00011d03bc00(1);
    iVar23 = *(int8 *)(unaff_x22 + 0xb50);
    *(xunknown1 *)(iVar23 + 0x4c) = xVar7;
    xVar11 = func_0x00011d03aec0(1);
    *(xunknown2 *)(iVar23 + 0x4e) = xVar11;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06e340();
    *(xunknown1 *)(iVar23 + 0x5e) = xVar7;
    if (*(char *)(iVar16 + 0x1456) == '\x01') {
      *(xunknown1 *)(iVar23 + 0x50) = *(xunknown1 *)(iVar16 + 0x59d4);
      *(xunknown1 *)(iVar23 + 0x51) = *(xunknown1 *)(iVar16 + 0x58fa);
    }
    else {
      *(xunknown1 *)(iVar23 + 0x50) = *(xunknown1 *)(iVar16 + 0x60ac);
      if ((*(int2 *)(iVar23 + 0x4e) < 0) || (*(char *)(iVar16 + 0x58fa) != '\x01')) {
        *(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x51) = *(char *)(iVar16 + 0x58fa);
      }
      else {
        *(xunknown1 *)(iVar23 + 0x51) = 1;
      }
    }
  }
  else {
    xVar11 = func_0x00011d06dec0(0x18);
    *(xunknown2 *)(iVar16 + 0x145e) = xVar11;
    if (*(char *)(iVar16 + 0x58fa) == '\0') {
      xVar7 = func_0x00011d06de70(0x140);
      *(xunknown1 *)(iVar16 + 0x145c) = xVar7;
    }
    else if ((uint1)(*(char *)(iVar16 + 0x58fa) - 2U) < 2) {
      xVar7 = func_0x00011d06de70(0x18);
      *(xunknown1 *)(iVar16 + 0x145c) = xVar7;
    }
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06de70();
    iVar16 = *(int8 *)(unaff_x19 + 0xb30);
    *(xunknown1 *)(iVar16 + 0x1774) = xVar7;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06dfd0();
    *(xunknown1 *)(iVar16 + 0x145a) = xVar7;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06e2a0();
    *(xunknown1 *)(iVar16 + 0x1460) = xVar7;
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06e2f0();
    *(xunknown1 *)(iVar16 + 0x1461) = xVar7;
    xVar7 = func_0x00011d03bc00(1);
    iVar23 = *(int8 *)(unaff_x22 + 0xb50);
    *(xunknown1 *)(iVar23 + 0x4c) = xVar7;
    uVar21 = func_0x00011d03aec0(0);
    *(int2 *)(iVar23 + 0x4e) = (int2)uVar21;
    *(xunknown1 *)(iVar23 + 0x50) = *(xunknown1 *)(iVar16 + 0x59d4);
    if ((uVar21 >> 0xf & 1) == 0) {
      cVar6 = *(char *)(iVar16 + 0x58fa);
      if (cVar6 != '\x01') goto code_r0x00011d01fcf0;
      *(xunknown1 *)(iVar23 + 0x51) = 1;
    }
    else {
      cVar6 = *(char *)(iVar16 + 0x58fa);
code_r0x00011d01fcf0:
      *(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x51) = cVar6;
    }
code_r0x00011d01fcf8:
    func_0x00011d03aec0(0);
    xVar7 = func_0x00011d06e340();
    *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x5e) = xVar7;
  }
  func_0x00011d03aec0(0);
  xVar11 = func_0x00011d06dec0();
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown2 *)(iVar23 + 0x1cb4) = xVar11;
  iVar16 = *(int8 *)(unaff_x22 + 0xb50);
  *(xunknown1 *)(iVar23 + 0x1560) = *(xunknown1 *)(iVar16 + 0x51);
  func_0x00011cff4510();
  xVar7 = func_0x00011d06de70(*(xunknown2 *)(iVar16 + 0x1ae));
  *(xunknown1 *)(iVar16 + 0x5b) = xVar7;
  xVar7 = func_0x00011d06e3e0(*(xunknown2 *)(iVar16 + 0x1ae));
  *(xunknown1 *)(iVar16 + 0x5a) = xVar7;
  xVar7 = func_0x00011d06e2a0(*(xunknown2 *)(iVar16 + 0x1ae));
  *(xunknown1 *)(iVar16 + 0x5c) = xVar7;
  xVar7 = func_0x00011d06e2f0(*(xunknown2 *)(iVar16 + 0x1ae));
  *(xunknown1 *)(iVar16 + 0x5d) = xVar7;
  *(xunknown1 *)(iVar16 + 0x5f) = 1;
  xVar7 = func_0x00011d071720();
  *(xunknown1 *)(iVar16 + 0x2a7) = xVar7;
  xVar7 = func_0x00011d071780();
  *(xunknown1 *)(iVar16 + 0x2a8) = xVar7;
  xVar7 = func_0x00011d071790();
  *(xunknown1 *)(iVar16 + 0x2a9) = xVar7;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar23 + 0x4e3a) = *(xunknown1 *)(iVar16 + 0xf006);
  uVar9 = *(uint1 *)(iVar16 + 0xfacf) >> 5 & 1;
  cVar6 = func_0x00011cffea40();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x5903) = *(uint1 *)(iVar23 + 0x5903) & 0xc0 | *(uint1 *)(iVar23 + 0x5903) & 0x1f | uVar9 << 5;
  xVar7 = func_0x00011cff7aa0();
  *(xunknown1 *)(iVar23 + 0x6252) = xVar7;
  uVar9 = *(uint1 *)(iVar16 + 0xfada);
  uVar22 = *(uint1 *)(iVar16 + 0xfad9);
  *(uint1 *)(iVar23 + 0x590d) =
       (uVar22 >> 6 & 1) << 6 | (uVar22 >> 5 & 1) << 5 | (uVar22 >> 4 & 1) << 4 | (uVar22 >> 3 & 1) << 3 |
       *(uint1 *)(iVar23 + 0x590d) & 3 | (uVar22 >> 2 & 1) << 2 | uVar22 & 0x80;
  *(uint1 *)(iVar23 + 0x590e) =
       *(uint1 *)(iVar23 + 0x590e) & 0xe0 | (uVar9 >> 4 & 1) << 4 | (uVar9 >> 3 & 1) << 3 | (uVar9 >> 2 & 1) << 2 |
       uVar9 & 1 | (uVar9 >> 1 & 1) << 1;
  *(uint1 *)(iVar23 + 0x590c) =
       *(uint1 *)(iVar23 + 0x590c) & 0xe0 |
       *(uint1 *)(iVar23 + 0x590c) & 0xf | (*(uint1 *)(iVar16 + 0xfad8) >> 4 & 1) << 4;
  iVar20 = *(int8 *)(unaff_x24 + 0xb58);
  xVar11 = *(xunknown2 *)(iVar20 + 0x252);
  cVar6 = func_0x00011d001b50(xVar11);
  if (cVar6 == '\0') {
    xVar11 = 0;
  }
  *(char *)(iVar23 + 0x5aa7) = (char)xVar11;
  xVar7 = func_0x00011d0073e0();
  *(xunknown1 *)(iVar23 + 0x593d) = xVar7;
  uVar9 = *(uint1 *)(iVar16 + 0xfacf) & 1;
  cVar6 = func_0x00011d06bb40(*(xunknown1 *)(iVar23 + 0xdd0));
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x5903) = *(uint1 *)(iVar23 + 0x5903) & 0xfe | uVar9;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfee1);
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  if (*(char *)(iVar23 + 0x5e0c) == '\x01') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d15) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfee2);
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  if (*(char *)(iVar23 + 0x5e0c) == '\x01') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d16) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfee3);
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  if (*(char *)(iVar23 + 0x5e0c) == '\x01') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d17) = xVar7;
  xVar7 = func_0x00011cfefcd0();
  *(xunknown1 *)(iVar23 + 0x591f) = xVar7;
  xVar7 = func_0x00011cfefe50();
  *(xunknown1 *)(iVar23 + 0x5960) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfed7);
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d0b) = xVar7;
  uVar9 = *(uint1 *)(iVar16 + 0xfacc) >> 1 & 1;
  cVar6 = func_0x00011d096df0();
  if (cVar6 != '\0') {
    uVar9 = 1;
  }
  if ((*(uint1 *)(iVar20 + 10) & 2) == 0) {
    uVar9 = 1;
  }
  *(uint1 *)(iVar23 + 0x5900) = *(uint1 *)(iVar23 + 0x5900) & 0xfc | *(uint1 *)(iVar23 + 0x5900) & 1 | uVar9 << 1;
  xVar11 = *(xunknown2 *)(iRam000000011d022b28 + 0xfb72);
  iVar14 = func_0x00011cfd0f30();
  if (iVar14 == 1) {
    xVar11 = 200;
  }
  *(xunknown2 *)(iRam000000011d022ba0 + 0x19a6) = xVar11;
  uVar9 = *(uint1 *)(iVar16 + 0xfacf) >> 1 & 1;
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 == '\0') {
    if ((*(uint1 *)(iVar20 + 8) & 8) == 0) {
      uVar9 = 1;
    }
  }
  else {
    uVar9 = 0;
  }
  uVar22 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5903);
  *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5903) = uVar22 & 0xfc | uVar22 & 1 | uVar9 << 1;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfdcc);
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 == '\0') {
    if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 8) & 8) == 0) {
      xVar7 = 1;
    }
  }
  else {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5c00) = xVar7;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfdcd);
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 == '\0') {
    if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 8) & 8) == 0) {
      xVar7 = 0;
    }
  }
  else {
    xVar7 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5c01) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar16 + 0x5eb0) = *(xunknown1 *)(iVar23 + 0x1007c);
  *(xunknown1 *)(iVar16 + 0x5eb1) = *(xunknown1 *)(iVar23 + 0x1007d);
  uVar9 = *(uint1 *)(iVar23 + 0xfac7) >> 4 & 1;
  cVar6 = func_0x00011d39ad20();
  if (cVar6 != '\0') {
    uVar9 = 1;
  }
  *(uint1 *)(iVar16 + 0x58fb) = *(uint1 *)(iVar16 + 0x58fb) & 0xe0 | *(uint1 *)(iVar16 + 0x58fb) & 0xf | uVar9 << 4;
  uVar9 = func_0x00011cff8fe0();
  *(uint1 *)(iVar16 + 0x58fb) =
       *(uint1 *)(iVar16 + 0x58fb) & 0xf8 | *(uint1 *)(iVar16 + 0x58fb) & 3 | (uVar9 & 1) << 2;
  uVar9 = func_0x00011d00bf80();
  *(uint1 *)(iVar16 + 0x58fb) =
       *(uint1 *)(iVar16 + 0x58fb) & 0xf0 | *(uint1 *)(iVar16 + 0x58fb) & 7 | (uVar9 & 1) << 3;
  uVar9 = *(uint1 *)(iVar23 + 0xface) >> 7;
  cVar6 = func_0x00011cfe7ce0();
  if (cVar6 == '\0') {
    if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 0xc) & 0x20) == 0) {
      uVar9 = 0;
    }
  }
  else {
    uVar9 = 0;
  }
  *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5902) =
       *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5902) & 0x7f | uVar9 << 7;
  cVar6 = func_0x00011d06bd30();
  if ((cVar6 == '\0') || (uVar9 = 0, *(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x62) != '\x03')) {
    uVar9 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5902) >> 7;
  }
  iVar23 = *(int8 *)(unaff_x22 + 0xb50);
  *(uint1 *)(iVar23 + 99) = uVar9;
  xVar10 = func_0x00011d00e100();
  *(xunknown1 *)(iVar23 + 0x1ca) = xVar10;
  iVar20 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar20 + 0x155e) = xVar10;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar16 + 0xfe1a);
  *(xunknown1 *)(iVar23 + 0x1cb) = xVar7;
  *(xunknown1 *)(iVar20 + 0x155f) = xVar7;
  *(xunknown1 *)(iVar20 + 0x5c4d) = xVar10;
  *(xunknown1 *)(iVar20 + 0x5c4e) = xVar7;
  uVar21 = *(uint2 *)(iVar16 + 0xfad6) >> 7 & 3;
  cVar6 = func_0x00011d00dc70();
  if (cVar6 == '\0') {
    uVar21 = 0;
  }
  *(uint1 *)(iVar20 + 0x590a) = *(uint1 *)(iVar20 + 0x590a) & 0x7f | (uint1)((uVar21 & 1) << 7);
  *(uint1 *)(iVar20 + 0x590b) = *(uint1 *)(iVar20 + 0x590b) & 0xfe | (uint1)(uVar21 >> 1);
  cVar6 = func_0x00011d00dc70();
  if (cVar6 == '\0') {
    uVar21 = 0;
  }
  xVar7 = (xunknown1)uVar21;
  if ((*(uint1 *)(iVar20 + 0x58fd) & 4) == 0) {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar20 + 0x16a7) = xVar7;
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xac7) >> 7;
  cVar6 = func_0x00011d00acc0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  else if (*pcRam000000011d022b70 != '\0') {
    uVar9 = 1;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x58fb) = *(uint1 *)(iVar16 + 0x58fb) & 0x7f | uVar9 << 7;
  xVar7 = func_0x00011d039260(*(xunknown1 *)(iVar16 + 0x6243),*(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfb07),
                              *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfb08));
  *(xunknown1 *)(iVar16 + 0x593b) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10730);
  if ((*(char *)(*(int8 *)(unaff_x25 + 0xb40) + 10) == '\0') && (cVar6 = func_0x00011cf84b60(), cVar6 == '\0')) {
    xVar7 = *(xunknown1 *)(iVar16 + 0x593b);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x10730) = xVar7;
  *(uint1 *)(iVar16 + 0x5915) = *(uint1 *)(iVar16 + 0x5915) & 0xfe;
  xVar7 = func_0x00011d001f70();
  *(xunknown1 *)(iVar16 + 0x593a) = xVar7;
  uVar9 = func_0x00011cffa060();
  *(uint1 *)(iVar16 + 0x5903) =
       *(uint1 *)(iVar16 + 0x5903) & 0xe0 | *(uint1 *)(iVar16 + 0x5903) & 0xf | (uVar9 & 1) << 4;
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xad6) & 1;
  cVar6 = func_0x00011cffa110();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x590a) = *(uint1 *)(iVar16 + 0x590a) & 0xfe | uVar9;
  uVar9 = func_0x00011d00ea90();
  *(uint1 *)(iVar16 + 0x6334) =
       *(uint1 *)(iVar16 + 0x6334) & 0xf0 | *(uint1 *)(iVar16 + 0x6334) & 7 | (uVar9 & 1) << 3;
  uVar9 = func_0x00011d00e970();
  *(uint1 *)(iVar16 + 0x6334) =
       *(uint1 *)(iVar16 + 0x6334) & 0xf8 | *(uint1 *)(iVar16 + 0x6334) & 3 | (uVar9 & 1) << 2;
  uVar9 = func_0x00011d00ebb0();
  *(uint1 *)(iVar16 + 0x6334) =
       *(uint1 *)(iVar16 + 0x6334) & 0xe0 | *(uint1 *)(iVar16 + 0x6334) & 0xf | (uVar9 & 1) << 4;
  cVar6 = func_0x00011d00edf0();
  *(uint1 *)(iVar16 + 0x6334) = *(uint1 *)(iVar16 + 0x6334) & 0x7f | cVar6 << 7;
  uVar9 = func_0x00011d00ecd0();
  *(uint1 *)(iVar16 + 0x6334) =
       *(uint1 *)(iVar16 + 0x6334) & 0x80 | *(uint1 *)(iVar16 + 0x6334) & 0x3f | (uVar9 & 1) << 6;
  uVar9 = func_0x00011d00ef10();
  *(uint1 *)(iVar16 + 0x6335) = *(uint1 *)(iVar16 + 0x6335) & 0xfe | uVar9 & 1;
  *(uint1 *)(iVar16 + 0x5907) = *(uint1 *)(iVar16 + 0x5907) & 0xfe | *(uint1 *)(iRam000000011d022b98 + 0xad3) & 1;
  func_0x00011cffa170(*(xunknown1 *)(iVar16 + 0x13d2));
  xVar7 = func_0x00011cffbe60();
  *(xunknown1 *)(iVar16 + 0x4eee) = xVar7;
  xVar11 = func_0x00011d0051c0();
  *(xunknown2 *)(iVar16 + 0x631a) = xVar11;
  xVar7 = func_0x00011cffc900(0);
  *(xunknown1 *)(iVar16 + 0x4eec) = xVar7;
  xVar7 = func_0x00011cffbfc0(*(xunknown1 *)(iVar16 + 0x4eee));
  *(xunknown1 *)(iRam000000011d022bb8 + 0x1dd) = xVar7;
  xVar7 = func_0x00011d00f120();
  *(xunknown1 *)(iVar16 + 0x5aea) = xVar7;
  xVar7 = func_0x00011d00fb40(0);
  *(xunknown1 *)(iVar16 + 0x5aeb) = xVar7;
  xVar7 = func_0x00011cffc900(1);
  *(xunknown1 *)(iVar16 + 0x4eed) = xVar7;
  xVar7 = func_0x00011d00fb40(1);
  *(xunknown1 *)(iVar16 + 0x5aec) = xVar7;
  xVar11 = func_0x00011d0106d0();
  *(xunknown2 *)(iVar16 + 0x5be6) = xVar11;
  xVar11 = func_0x00011d010d50();
  *(xunknown2 *)(iVar16 + 0x5be8) = xVar11;
  xVar11 = func_0x00011cfa3730(*(xunknown2 *)(iVar16 + 0x631a));
  *(xunknown2 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x1c4) = xVar11;
  xVar11 = func_0x00011cfa3730(*(xunknown2 *)(iVar16 + 0x5be6));
  *(xunknown2 *)(iRam000000011d022b50 + 0x1c6) = xVar11;
  xVar11 = func_0x00011cfa3730(*(xunknown2 *)(iVar16 + 0x5be8));
  *(xunknown2 *)(iRam000000011d022b50 + 0x1c8) = xVar11;
  xVar7 = func_0x00011cff8110();
  *(xunknown1 *)(iVar16 + 0x4ecd) = xVar7;
  func_0x00011cf7f810();
  uVar9 = func_0x00011d00c690();
  *(uint1 *)(iVar16 + 0x5902) =
       *(uint1 *)(iVar16 + 0x5902) & 0x80 | *(uint1 *)(iVar16 + 0x5902) & 0x3f | (uVar9 & 1) << 6;
  xVar7 = func_0x00011d00c7f0();
  *(xunknown1 *)(iVar16 + 0x4ef0) = xVar7;
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xad5) >> 4 & 1;
  cVar6 = func_0x00011d00d810();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5909) = *(uint1 *)(iVar16 + 0x5909) & 0xe0 | *(uint1 *)(iVar16 + 0x5909) & 0xf | uVar9 << 4;
  xVar7 = func_0x00011d01b3c0();
  *(xunknown1 *)(iVar16 + 0x5d72) = xVar7;
  xVar7 = func_0x00011d019bd0();
  *(xunknown1 *)(iVar16 + 0x5c17) = xVar7;
  *(xunknown1 *)(iVar16 + 0xe06) = xVar7;
  iVar23 = iRam000000011d022b28;
  xVar7 = *(xunknown1 *)(iRam000000011d022b28 + 0x1050b);
  cVar6 = func_0x00011d007a20();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x633f) = xVar7;
  *(xunknown1 *)(iVar16 + 0x6340) = *(xunknown1 *)(iVar23 + 0x1050c);
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xacb) >> 1 & 1;
  cVar6 = func_0x00011d007a20();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x58ff) = *(uint1 *)(iVar16 + 0x58ff) & 0xfc | *(uint1 *)(iVar16 + 0x58ff) & 1 | uVar9 << 1;
  uVar9 = *(uint1 *)(iVar23 + 0x1050d);
  if ((uVar9 - 2 < 2) && (cVar6 = func_0x00011cff5800(), cVar6 == '\0')) {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x6341) = uVar9;
  *(uint1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x35) = uVar9;
  *(xunknown1 *)(iVar23 + 0x6342) = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0x1050e);
  iVar16 = *(int8 *)(unaff_x25 + 0xb40);
  if ((*(char *)(iVar16 + 0x26) != '\0') && (*(char *)(iVar23 + 0xdd3) == '\x01')) {
    *(xunknown1 *)(iVar23 + 0x1229) = 1;
    *(xunknown1 *)(iVar16 + 0x26) = 0;
  }
  uVar9 = func_0x00011d009b50();
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x5900) =
       *(uint1 *)(iVar23 + 0x5900) & 0x80 | *(uint1 *)(iVar23 + 0x5900) & 0x3f | (uVar9 & 1) << 6;
  xVar7 = func_0x00011cffe920();
  *(xunknown1 *)(iVar23 + 0x5a16) = xVar7;
  func_0x00011cffe800(xVar7);
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar16 + 0xfacf) >> 3 & 1;
  if (*(char *)(iVar23 + 0x5a16) != '\x02') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x5903) = *(uint1 *)(iVar23 + 0x5903) & 0xf0 | *(uint1 *)(iVar23 + 0x5903) & 7 | uVar9 << 3;
  uVar21 = *(uint1 *)(iVar16 + 0xfad2) >> 2 & 1;
  cVar6 = func_0x00011cffe760();
  if (cVar6 == '\0') {
    uVar21 = (uint4)*(uint2 *)(*(int8 *)(unaff_x24 + 0xb58) + 0xba);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5906) =
       *(uint1 *)(iVar16 + 0x5906) & 0xf8 | *(uint1 *)(iVar16 + 0x5906) & 3 | (uint1)((uVar21 & 1) << 2);
  xVar7 = func_0x00011cffe430();
  *(xunknown1 *)(iVar16 + 0x4e39) = xVar7;
  if (*(char *)(iVar16 + 0x5a16) == '\0') {
    xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xf0c3);
    cVar6 = func_0x00011cff5550();
    if (cVar6 == '\0') goto code_r0x00011d020540;
  }
  else {
code_r0x00011d020540:
    xVar7 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x24 + 0xb58) + 0xca);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x4ef7) = xVar7;
  func_0x00011cff4770();
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar23 + 0xfbe3);
  cVar6 = func_0x00011cffe9c0(xVar7);
  if (cVar6 == '\0') {
    xVar7 = 0x12;
  }
  *(xunknown1 *)(iVar16 + 0x5a17) = xVar7;
  xVar7 = *(xunknown1 *)(iVar23 + 0xfbed);
  if ((*(uint1 *)(iVar16 + 0x5903) & 8) != 0) {
    xVar7 = 2;
  }
  *(xunknown1 *)(iVar16 + 0x5a21) = xVar7;
  xVar7 = func_0x00011cfff170();
  *(xunknown1 *)(iVar16 + 0x5a43) = xVar7;
  func_0x00011cff47e0(xVar7);
  uVar9 = *(uint1 *)(iVar23 + 0xfad0) >> 2 & 3;
  if (uVar9 == 1) {
    uVar9 = func_0x00011cff5590();
  }
  uVar22 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5904);
  *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5904) = uVar22 & 0xf0 | uVar22 & 3 | (uVar9 & 3) << 2;
  uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfad0) >> 4 & 3;
  if (uVar9 == 1) {
    uVar9 = func_0x00011cff5590();
  }
  uVar22 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5904);
  *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5904) = uVar22 & 0xc0 | uVar22 & 0xf | (uVar9 & 3) << 4;
  uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfad0) >> 6;
  if (uVar9 == 1) {
    uVar9 = func_0x00011cff5590();
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5904) = *(uint1 *)(iVar16 + 0x5904) & 0x3f | uVar9 << 6;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar23 + 0xfc12);
  cVar6 = func_0x00011cffef70(xVar7);
  if (cVar6 == '\0') {
    xVar7 = 0x12;
  }
  *(xunknown1 *)(iVar16 + 0x5a46) = xVar7;
  *(xunknown1 *)(iVar16 + 0x62a8) = *(xunknown1 *)(iVar23 + 0x10474);
  xVar7 = func_0x00011d038b10(*unaff_x21);
  *(xunknown1 *)(iVar16 + 0x62a7) = xVar7;
  iVar20 = iRam000000011d022b98;
  *(xunknown1 *)(iVar16 + 0x5c7d) = *(xunknown1 *)(iRam000000011d022b98 + 0xe49);
  *(xunknown1 *)(iVar16 + 0x5c7e) = *(xunknown1 *)(iVar20 + 0xe4a);
  *(xunknown1 *)(iVar16 + 0x5c7f) = *(xunknown1 *)(iVar20 + 0xe4b);
  *(xunknown1 *)(iVar16 + 0x6313) = *(xunknown1 *)(iRam000000011d022bb0 + 0x4df);
  xVar7 = func_0x00011cfd19c0();
  xVar7 = func_0x00011d002fa0(xVar7);
  *(xunknown1 *)(iVar16 + 0x5c14) = xVar7;
  xVar7 = func_0x00011cfa1800();
  *(xunknown1 *)(iVar16 + 0x11de) = xVar7;
  iVar20 = iRam000000011d022b98;
  *(xunknown1 *)(iVar16 + 0x5cad) = *(xunknown1 *)(iRam000000011d022b98 + 0xe79);
  *(xunknown1 *)(iVar16 + 0x5d14) = *(xunknown1 *)(iVar20 + 0xee0);
  xVar7 = func_0x00011d008730(*(xunknown1 *)(iVar16 + 0xde3));
  *(xunknown1 *)(iVar16 + 0x4ef1) = xVar7;
  *(xunknown2 *)(iVar16 + 0x5a36) = *(xunknown2 *)(iVar23 + 0xfc02);
  uVar9 = func_0x00011d01b340();
  *(uint1 *)(iVar16 + 0x58fe) = *(uint1 *)(iVar16 + 0x58fe) & 0xfe | uVar9 & 1;
  cVar6 = func_0x00011cf6cb70();
  *(uint1 *)(iVar16 + 0x58fc) = *(uint1 *)(iVar16 + 0x58fc) & 0x7f | cVar6 << 7;
  xVar7 = *(xunknown1 *)(iRam000000011d022b98 + 0xb83);
  cVar6 = func_0x00011d001f00();
  if (cVar6 == '\0') {
    xVar7 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x24 + 0xb58) + 0x1c2);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x59b7) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar16 + 0x5c77) = *(xunknown1 *)(iVar23 + 0xfe43);
  *(uint1 *)(iVar16 + 0x5907) =
       *(uint1 *)(iVar16 + 0x5907) & 0xf8 | (*(uint1 *)(iVar23 + 0xfad3) >> 2 & 1) << 2 |
       *(uint1 *)(iVar16 + 0x5907) & 1 | (*(uint1 *)(iVar23 + 0xfad3) >> 1 & 1) << 1;
  *(uint1 *)(iVar16 + 0x58fb) =
       *(uint1 *)(iVar16 + 0x58fb) & 0xc0 |
       *(uint1 *)(iVar16 + 0x58fb) & 0x1f | (*(uint1 *)(iVar23 + 0xfac7) >> 5 & 1) << 5;
  *(xunknown1 *)(iVar16 + 0x5e17) = *(xunknown1 *)(iVar23 + 0xffe3);
  cVar6 = *(char *)(iVar23 + 0xfe0b);
  cVar8 = func_0x00011cff7940();
  if (cVar8 == '\0') {
    *(xunknown1 *)(iVar16 + 0x5c3f) = 0;
    xVar7 = 0;
  }
  else {
    *(char *)(iVar16 + 0x5c3f) = cVar6;
    xVar7 = *(xunknown1 *)(iVar23 + 0xfe0c);
    if (cVar6 == '\0') {
      xVar7 = 0;
    }
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5c40) = xVar7;
  cVar6 = func_0x00011d03ff40();
  xVar7 = 0;
  if (cVar6 != '\0') {
    xVar7 = *(xunknown1 *)(iVar16 + 0x5c3f);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x15b4) = xVar7;
  uVar9 = func_0x00011d03ddb0(*unaff_x21);
  *(uint1 *)(iVar16 + 0x5901) =
       *(uint1 *)(iVar16 + 0x5901) & 0xf0 | *(uint1 *)(iVar16 + 0x5901) & 7 | (uVar9 & 1) << 3;
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0x104db);
  cVar6 = func_0x00011d03d8e0();
  if (cVar6 != '\0') {
    if (*(char *)(iVar16 + 0x630f) == '\x02') {
      xVar7 = 0;
    }
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x630f) = xVar7;
  uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xface) & 3;
  cVar6 = func_0x00011d39ad20();
  if (cVar6 == '\0') {
    if (*(char *)(*(int8 *)(unaff_x25 + 0xb40) + 0x28) != '\0') {
      uVar9 = 0;
    }
  }
  else {
    uVar9 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5902) = *(uint1 *)(iVar16 + 0x5902) & 0xfc | uVar9;
  if (uVar9 == 1) {
    *(uint1 *)(iVar16 + 0x58fd) = *(uint1 *)(iVar16 + 0x58fd) & 0x7f;
    uVar9 = 0;
  }
  else {
    uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfac9) >> 7;
    cVar6 = func_0x00011d03d8e0();
    uVar22 = *(uint1 *)(iVar16 + 0x5902);
    if ((cVar6 != '\0') && (*(char *)(iVar16 + 0x5a8f) == '\x01')) {
      uVar9 = 0;
    }
    *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x58fd) =
         *(uint1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x58fd) & 0x7f | uVar9 << 7;
    uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfacd) >> 4 & 1;
    if ((uVar22 & 3) == 1) {
      uVar9 = 0;
    }
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5901) = *(uint1 *)(iVar16 + 0x5901) & 0xe0 | *(uint1 *)(iVar16 + 0x5901) & 0xf | uVar9 << 4;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar23 + 0xfbd8);
  cVar6 = func_0x00011cff9e20();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5a0c) = xVar7;
  *(uint1 *)(iVar16 + 0x58fb) = *(uint1 *)(iVar16 + 0x58fb) & 0xfd;
  uVar9 = func_0x00011d005a10();
  *(uint1 *)(iVar16 + 0x58fc) = *(uint1 *)(iVar16 + 0x58fc) & 0xfe | uVar9 & 1;
  func_0x00011cf6c6c0();
  uVar9 = *(uint1 *)(iVar23 + 0x10287);
  if ((uVar9 < 10) && (*(char *)(iRam000000011d022b78 + (int8)(int4)(uint4)uVar9 * 0x32014 + 0x32004) == '\0')) {
    uVar9 = 10;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x60bb) = uVar9;
  xVar7 = func_0x00011d05e410();
  *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x2ab) = xVar7;
  xVar7 = func_0x00011d038370(*unaff_x21,unaff_x21[1],*(uint1 *)(iVar23 + 0x58fb) & 1);
  *(xunknown1 *)(iVar23 + 0x5922) = xVar7;
  xVar11 = func_0x00011d038480();
  *(xunknown2 *)(iVar23 + 0x5958) = xVar11;
  xVar11 = func_0x00011d0384f0();
  *(xunknown2 *)(iVar23 + 0x595a) = xVar11;
  xVar7 = func_0x00011d038560();
  *(xunknown1 *)(iVar23 + 0x5f22) = xVar7;
  xVar11 = func_0x00011d0385d0();
  *(xunknown2 *)(iVar23 + 0x5f16) = xVar11;
  xVar11 = func_0x00011d038640();
  *(xunknown2 *)(iVar23 + 0x5f18) = xVar11;
  xVar11 = func_0x00011d0386b0();
  *(xunknown2 *)(iVar23 + 0x5f1a) = xVar11;
  xVar11 = func_0x00011d038720();
  *(xunknown2 *)(iVar23 + 0x5f1c) = xVar11;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar16 + 0x10510);
  *(uint1 *)(iVar23 + 0x6344) = uVar9 & 0x80 | uVar9 & 0xf | (uVar9 >> 4 & 7) << 4;
  if (*(char *)(iVar23 + 0x4ef3) == '\0') {
    cVar6 = *(char *)(iVar16 + 0xf0c7);
    if (cVar6 == '\0') {
      cVar6 = '\x01';
    }
    *(char *)(iVar23 + 0x4efb) = cVar6;
    uVar9 = *(uint1 *)(iVar16 + 0xf0c8);
  }
  else {
    *(xunknown1 *)(iVar23 + 0x4efb) = 0;
    uVar9 = *(uint1 *)(iVar16 + 0xf0c8);
    if (uVar9 < 6) {
      uVar18 = 1L << ((uint8)uVar9 & 0x3f);
      if ((uVar18 & 0x2a) == 0) {
        if ((uVar18 & 0x15) != 0) {
          uVar9 = 0;
        }
      }
      else {
        uVar9 = 1;
      }
    }
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x4efc) = uVar9;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  uVar22 = *(uint1 *)(iVar23 + 0xfad2);
  uVar9 = uVar22 >> 4 & 1;
  if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 7) & 4) == 0) {
    uVar9 = 1;
  }
  *(xunknown1 *)(iVar16 + 0x4efd) = *(xunknown1 *)(iVar23 + 0xf0c9);
  *(xunknown1 *)(iVar16 + 0x5ad3) = *(xunknown1 *)(iVar23 + 0xfc9f);
  *(uint1 *)(iVar16 + 0x5906) =
       *(uint1 *)(iVar16 + 0x5906) & 0xe0 | *(uint1 *)(iVar16 + 0x5906) & 0xe | uVar9 << 4 | uVar22 & 1;
  xVar11 = *(xunknown2 *)(iVar23 + 0xfca0);
  cVar6 = func_0x00011d048e00();
  if (cVar6 != '\0') {
    xVar11 = 0xb;
  }
  *(xunknown2 *)(iVar16 + 0x5ad4) = xVar11;
  uVar9 = *(uint1 *)(iVar23 + 0xfad5) >> 6 & 1;
  cVar6 = func_0x00011d048e00();
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5909) = *(uint1 *)(iVar16 + 0x5909) & 0x80 | *(uint1 *)(iVar16 + 0x5909) & 0x3f | uVar9 << 6;
  xVar7 = func_0x00011d003920();
  *(xunknown1 *)(iRam000000011d022b30 + 0x62ac) = xVar7;
  uVar9 = *(uint1 *)(iVar23 + 0xfad4) >> 7;
  cVar6 = func_0x00011d0039b0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5908) = *(uint1 *)(iVar16 + 0x5908) & 0x7f | uVar9 << 7;
  *(xunknown1 *)(iVar16 + 0x5bff) = *(xunknown1 *)(iVar23 + 0xfdcb);
  xVar7 = *(xunknown1 *)(iVar23 + 0xffd7);
  iVar14 = func_0x00011d202f10();
  if (iVar14 == 2) {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5e0b) = xVar7;
  *(xunknown1 *)(iRam000000011d022b30 + 0x1698) = xVar7;
  xVar7 = *(xunknown1 *)(iVar23 + 0xfc5b);
  if (*(char *)(iVar16 + 0x5e0c) == '\x01') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5a8f) = xVar7;
  xVar7 = func_0x00011d003b90();
  *(xunknown1 *)(iVar16 + 0x5a90) = xVar7;
  *(uint1 *)(iVar16 + 0x590f) =
       *(uint1 *)(iVar16 + 0x590f) & 0xf8 |
       *(uint1 *)(iVar16 + 0x590f) & 3 | (*(uint1 *)(iVar23 + 0xfadb) >> 2 & 1) << 2;
  *(xunknown1 *)(iVar16 + 0x5e13) = *(xunknown1 *)(iVar23 + 0xffdf);
  *(uint1 *)(iRam000000011d022ba8 + 0x32b) =
       *(uint1 *)(iRam000000011d022ba8 + 0x32b) & 0xf0 |
       *(uint1 *)(iRam000000011d022ba8 + 0x32b) & 7 | (*(uint1 *)(iVar23 + 0x104f7) >> 3 & 1) << 3;
  uVar9 = *(uint1 *)(iVar23 + 0xfadc);
  *(xunknown1 *)(iVar16 + 0x5e1f) = *(xunknown1 *)(iVar23 + 0xffeb);
  *(uint1 *)(iVar16 + 0x5910) =
       *(uint1 *)(iVar16 + 0x5910) & 0xf0 |
       *(uint1 *)(iVar16 + 0x5910) & 3 | (uVar9 >> 2 & 1) << 2 | (uVar9 >> 3 & 1) << 3;
  cVar6 = *(char *)(iVar23 + 0xffec);
  if (cVar6 == '\x01') {
    cVar6 = *(char *)(iVar16 + 0x5e0c) != '\x01';
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(char *)(iVar16 + 0x5e20) = cVar6;
  xVar7 = func_0x00011d018170();
  *(xunknown1 *)(iVar16 + 0x5e1e) = xVar7;
  uVar9 = func_0x00011d018660();
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(uint1 *)(iVar16 + 0x5910) =
       *(uint1 *)(iVar16 + 0x5910) & 0xc0 |
       *(uint1 *)(iVar16 + 0x5910) & 0xc | uVar9 & 1 | (*(uint1 *)(iVar23 + 0xfadc) >> 1 & 1) << 1 |
       (*(uint1 *)(iVar23 + 0xfadc) >> 4 & 3) << 4;
  *(xunknown1 *)(iVar16 + 0x5e21) = *(xunknown1 *)(iVar23 + 0xffed);
  uVar9 = *(uint1 *)(iVar23 + 0xfacc) >> 7;
  cVar6 = func_0x00011d06bcd0(*(xunknown1 *)(iVar16 + 0xdd0),*(uint1 *)(iVar16 + 0x58fd) >> 2 & 1);
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5900) = *(uint1 *)(iVar16 + 0x5900) & 0x7f | uVar9 << 7;
  uVar9 = func_0x00011d0097e0();
  *(uint1 *)(iVar16 + 0x590f) =
       *(uint1 *)(iVar16 + 0x590f) & 0xe0 | *(uint1 *)(iVar16 + 0x590f) & 0xf | (uVar9 & 1) << 4;
  xVar7 = *(xunknown1 *)(iRam000000011d022b98 + 0xe09);
  if (*(int4 *)(*(int8 *)(unaff_x25 + 0xb40) + 0xc) == 2) {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5c3d) = xVar7;
  xVar7 = func_0x00011d00da70();
  *(xunknown1 *)(iVar16 + 0x5ae8) = xVar7;
  *(xunknown1 *)(iVar16 + 0x60bc) = *(xunknown1 *)(iVar23 + 0x10288);
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xae0) & 1;
  cVar6 = func_0x00011d018d40();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5914) = *(uint1 *)(iVar16 + 0x5914) & 0xfe | uVar9;
  xVar7 = *(xunknown1 *)(iVar23 + 0x10289);
  cVar6 = func_0x00011d018d40();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iRam000000011d022ba8 + 0xbd) = xVar7;
  if (*(char *)(iVar16 + 0x1cb9) == '\x02') {
    *(xunknown1 *)(iVar16 + 0x1cb8) = xVar7;
  }
  else if (*(char *)(iVar16 + 0x1cb9) == '\x03') {
    *(xunknown1 *)(iVar16 + 0x1cb8) = 0;
  }
  else {
    *(uint1 *)(iVar16 + 0x1cb8) = *(uint1 *)(iVar16 + 0x5914) & 1;
  }
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar16 + 0xfacc) & 1;
  cVar6 = func_0x00011d012020();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x5900) = *(uint1 *)(iVar23 + 0x5900) & 0xfe | uVar9;
  xVar7 = func_0x00011d00bd20();
  *(xunknown1 *)(iVar23 + 0x5923) = xVar7;
  xVar7 = func_0x00011d00be90();
  *(xunknown1 *)(iVar23 + 0x5ab7) = xVar7;
  xVar7 = func_0x00011d012410();
  *(xunknown1 *)(iVar23 + 0x5924) = xVar7;
  xVar7 = func_0x00011d01b160();
  *(xunknown1 *)(iVar23 + 0x5963) = xVar7;
  xVar7 = func_0x00011d0016b0();
  *(xunknown1 *)(iVar23 + 0x5925) = xVar7;
  uVar9 = func_0x00011d006890(*(xunknown1 *)(iRam000000011d022ba0 + 0xefa));
  *(uint1 *)(iVar23 + 0x58fe) =
       *(uint1 *)(iVar23 + 0x58fe) & 0xc0 | *(uint1 *)(iVar23 + 0x58fe) & 0x1f | (uVar9 & 1) << 5;
  uVar9 = func_0x00011d0066b0();
  *(uint1 *)(iVar23 + 0x5908) = *(uint1 *)(iVar23 + 0x5908) & 0xfe | uVar9 & 1;
  uVar9 = func_0x00011d006760();
  *(uint1 *)(iVar23 + 0x5908) =
       *(uint1 *)(iVar23 + 0x5908) & 0xfc | *(uint1 *)(iVar23 + 0x5908) & 1 | (uVar9 & 1) << 1;
  xVar7 = func_0x00011d086db0();
  *(xunknown1 *)(iVar23 + 0x125c) = xVar7;
  xVar7 = func_0x00011d00a0f0();
  *(xunknown1 *)(iVar23 + 0x5aa8) = xVar7;
  xVar7 = func_0x00011d009f00(xVar7,1);
  *(xunknown1 *)(iVar23 + 0x1c66) = xVar7;
  xVar7 = func_0x00011d009f00(*(xunknown1 *)(iVar23 + 0x5aa8),0);
  *(xunknown1 *)(iVar23 + 0x1c67) = xVar7;
  xVar7 = func_0x00011d00a200();
  *(xunknown1 *)(iVar23 + 0x5aa9) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfc76);
  if ((*(uint1 *)(iVar23 + 0x5905) & 2) != 0) {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5aaa) = xVar7;
  *(uint1 *)(iVar23 + 0x6329) =
       *(uint1 *)(iVar23 + 0x6329) & 0xf8 |
       *(uint1 *)(iVar23 + 0x6329) & 3 | (*(uint1 *)(iRam000000011d022b28 + 0x104f5) >> 2 & 1) << 2;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfdca);
  cVar6 = func_0x00011d00c590();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5bfe) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xff2e);
  cVar6 = func_0x00011d03f770();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d62) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xff2f);
  cVar6 = func_0x00011d03f770();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d63) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xff30);
  cVar6 = func_0x00011d03f770();
  iVar4 = iRam000000011d022bb0;
  iVar20 = iRam000000011d022ba8;
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d64) = xVar7;
  *(xunknown1 *)(iVar20 + 0x98e) = *(xunknown1 *)(iVar4 + 0xb5a);
  *(xunknown1 *)(iVar23 + 0x5c7c) = *(xunknown1 *)(iVar16 + 0xfe48);
  cVar6 = func_0x00011d06bd30();
  if (cVar6 == '\0') {
    *(xunknown1 *)(iVar23 + 0x150c) = *(xunknown1 *)(iVar23 + 0x5bfe);
    cVar6 = func_0x00011d06bcc0(*(xunknown1 *)(iVar23 + 0xdd0),*(uint1 *)(iVar23 + 0x58fd) >> 2 & 1);
    if ((((cVar6 == '\0') && (*(char *)(iRam000000011d022ba0 + 0xeeb) == '\x03')) &&
        (**(char **)(unaff_x25 + 0xb40) == '\0')) ||
       (((*(char *)(*(int8 *)(unaff_x19 + 0xb30) + 0x150c) == '\x01' &&
         ((uint1)(*(char *)(*(int8 *)(unaff_x19 + 0xb30) + 0x145c) - 8U) < 4)) &&
        ((cVar6 = func_0x00011d04cbb0(), cVar6 != '\0' || (cVar6 = func_0x00011d04cb50(), cVar6 != '\0'))))))
    goto code_r0x00011d020e54;
  }
  else {
code_r0x00011d020e54:
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x150c) = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar23 + 0x60b1) = *(xunknown1 *)(iVar16 + 0x1027d);
  *(xunknown2 *)(iVar23 + 0x60b6) = *(xunknown2 *)(iVar16 + 0x10282);
  xVar7 = func_0x00011d01e330();
  *(xunknown1 *)(iVar23 + 0x60b5) = xVar7;
  *(xunknown1 *)(iVar23 + 0x60b2) = *(xunknown1 *)(iVar16 + 0x1027e);
  *(xunknown1 *)(iVar23 + 0x60b3) = *(xunknown1 *)(iVar16 + 0x1027f);
  *(xunknown1 *)(iVar23 + 0x60b4) = *(xunknown1 *)(iVar16 + 0x10280);
  xVar7 = func_0x00011d01e450();
  *(xunknown1 *)(iVar23 + 0x60b8) = xVar7;
  func_0x00011cfa2c40(*unaff_x21,unaff_x21[1],unaff_x21[2],*(xunknown1 *)(iVar23 + 0x4ecc),
                      **(xunknown1 **)(unaff_x25 + 0xb40),*(xunknown1 *)(iVar23 + 0x5d0e));
  func_0x00011cfa34f0(*(uint1 *)(iVar23 + 0x6329) >> 4 & 1);
  if (*(char *)(iVar23 + 0x1204) == '\x01') {
    func_0x00011d3bd790(0x700);
    cVar6 = *(char *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5c22);
  }
  else {
    func_0x00011d3bd790(0x7fff);
    cVar6 = *(char *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5c22);
  }
  if (cVar6 == '\x01') {
    func_0x00011d3bd790(0x800);
  }
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar16 + 0xfffa);
  cVar6 = func_0x00011cfea940();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5e2e) = xVar7;
  xVar7 = func_0x00011d018720(xVar7);
  *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x222) = xVar7;
  cVar6 = func_0x00011cfe7940();
  if (((cVar6 != '\0') && (cVar6 = func_0x00011d3be1f0(), cVar6 != '\0')) &&
     (cVar6 = func_0x00011cfeab90(), cVar6 == '\0')) {
    xVar11 = func_0x00011d3be660();
    *(xunknown2 *)(iVar16 + 65000) = xVar11;
    *(xunknown2 *)(iVar16 + 0xfde6) = xVar11;
  }
  xVar11 = func_0x00011d003ff0();
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown2 *)(iVar16 + 0x5c1a) = xVar11;
  xVar11 = func_0x00011d3be1d0();
  *(xunknown2 *)(iVar16 + 0x5c1a) = xVar11;
  if (((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 6) & 1) == 0) || (cVar6 = func_0x00011cff58c0(), cVar6 == '\0')) {
    xVar11 = *(xunknown2 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfde6);
    iVar16 = *(int8 *)(unaff_x22 + 0xb50);
    *(xunknown2 *)(iVar16 + 0x52) = xVar11;
    *(xunknown2 *)(iVar16 + 0x54) = xVar11;
    cVar6 = func_0x00011d0337b0(xRam000000011d022b80);
  }
  else {
    xVar11 = *(xunknown2 *)(*(int8 *)(unaff_x20 + 0xb28) + 65000);
    iVar16 = *(int8 *)(unaff_x22 + 0xb50);
    *(xunknown2 *)(iVar16 + 0x52) = xVar11;
    *(xunknown2 *)(iVar16 + 0x54) = xVar11;
    cVar6 = func_0x00011d0337b0(xRam000000011d022b80);
  }
  if (cVar6 != '\0') {
    iVar12 = func_0x00011d0043d0();
    iVar16 = *(int8 *)(unaff_x19 + 0xb30);
    *(int2 *)(iVar16 + 0x5c1e) = iVar12;
    xVar13 = func_0x00011cfa07b0(*unaff_x21);
    xVar11 = func_0x00011d3be150((int4)iVar12,xVar13);
    *(xunknown2 *)(iVar16 + 0x5c1e) = xVar11;
  }
  xVar7 = *(xunknown1 *)(iRam000000011d022b88 + 3);
  cVar6 = func_0x00011d008f90();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x12bd) = xVar7;
  uVar9 = func_0x00011d012510();
  *(uint1 *)(iVar16 + 0x5906) =
       *(uint1 *)(iVar16 + 0x5906) & 0xc0 | *(uint1 *)(iVar16 + 0x5906) & 0x1f | (uVar9 & 1) << 5;
  xVar7 = func_0x00011cff6ef0();
  *(xunknown1 *)(iVar16 + 0x5921) = xVar7;
  xVar7 = func_0x00011d0035a0();
  *(xunknown1 *)(iVar16 + 0x4ef5) = xVar7;
  uVar9 = func_0x00011d040b80(*unaff_x21);
  *(uint1 *)(iVar16 + 0x58fd) = *(uint1 *)(iVar16 + 0x58fd) & 0xfe | uVar9 & 1;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(uint1 *)(iVar16 + 0x58fc) =
       *(uint1 *)(iVar16 + 0x58fc) & 0xe0 |
       *(uint1 *)(iVar16 + 0x58fc) & 0xf | (*(uint1 *)(iVar23 + 0xfac8) >> 4 & 1) << 4;
  xVar7 = func_0x00011cff8e20();
  *(xunknown1 *)(iVar16 + 0x4efe) = xVar7;
  *(xunknown1 *)(iRam000000011d022bb8 + 0x2b2) = xVar7;
  uVar9 = *(uint1 *)(iVar23 + 0x104fa) >> 5 & 1;
  if ((*(uint1 *)(iVar23 + 0x104f5) & 0x40) == 0) {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x632e) = *(uint1 *)(iVar16 + 0x632e) & 0xc0 | *(uint1 *)(iVar16 + 0x632e) & 0x1f | uVar9 << 5;
  *(uint1 *)(iVar16 + 0x632d) =
       *(uint1 *)(iVar16 + 0x632d) & 0x80 |
       *(uint1 *)(iVar16 + 0x632d) & 0x3f | (*(uint1 *)(iVar23 + 0x104f9) >> 6 & 1) << 6;
  xVar7 = func_0x00011d38e4c0(*unaff_x21);
  *(xunknown1 *)(iVar16 + 0xdd2) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x4e39);
  xVar13 = func_0x00011cfd1880();
  xVar15 = func_0x00011cfd18a0();
  xVar7 = func_0x00011cfb0bf0(xVar7,xVar13,xVar15);
  *(xunknown1 *)(iVar16 + 0xdd4) = xVar7;
  cVar6 = func_0x00011cfb0f90();
  if (cVar6 != '\0') {
    *(xunknown1 *)(iVar16 + 0xe31) = 0;
    *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 8) = 4;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  cVar6 = func_0x00011cfb0f90(*(xunknown1 *)(iVar16 + 0xdd4));
  if (cVar6 == '\0') {
    *(xunknown2 *)(*(int8 *)(unaff_x22 + 0xb50) + 10) = 0;
    *(xunknown2 *)(iVar16 + 4000) = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  xVar11 = func_0x00011d000300(*(xunknown1 *)(iVar16 + 0xdd6));
  *(xunknown2 *)(iVar16 + 0xde8) = xVar11;
  *(xunknown2 *)(iVar16 + 0xde4) = xVar11;
  xVar11 = func_0x00011d001360(*(xunknown1 *)(iVar16 + 0xdd6));
  *(xunknown2 *)(iVar16 + 0xdea) = xVar11;
  *(xunknown2 *)(iVar16 + 0xde6) = xVar11;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown2 *)(iVar16 + 0x6246) = *(xunknown2 *)(iVar23 + 0x10412);
  xVar11 = func_0x00011cf7f750(*unaff_x21,*(xunknown2 *)(iVar16 + 0xde0),*(xunknown1 *)(iVar16 + 0xddc));
  *(xunknown2 *)(iVar16 + 0xdd8) = xVar11;
  xVar11 = func_0x00011d007340();
  *(xunknown2 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x1be) = xVar11;
  uVar9 = func_0x00011d00c110();
  *(uint1 *)(iVar16 + 0x5902) =
       *(uint1 *)(iVar16 + 0x5902) & 0xf0 | *(uint1 *)(iVar16 + 0x5902) & 7 | (uVar9 & 1) << 3;
  uVar9 = func_0x00011d00c200();
  *(uint1 *)(iVar16 + 0x590c) = *(uint1 *)(iVar16 + 0x590c) & 0xfe | uVar9 & 1;
  uVar21 = *(uint1 *)(iVar23 + 0xfad1) >> 3 & 1;
  cVar6 = func_0x00011d00c350();
  if (cVar6 == '\0') {
    uVar21 = (uint4)*(uint2 *)(*(int8 *)(unaff_x24 + 0xb58) + 0x272);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5905) =
       *(uint1 *)(iVar16 + 0x5905) & 0xf0 | *(uint1 *)(iVar16 + 0x5905) & 7 | (uint1)((uVar21 & 1) << 3);
  xVar7 = func_0x00011cfe9550(*(xunknown1 *)(iVar16 + 0x4ef1),*(xunknown1 *)(iVar16 + 0xde3));
  *(xunknown1 *)(iVar16 + 0xddd) = xVar7;
  xVar7 = func_0x00011cfe7820();
  *(xunknown1 *)(iVar16 + 0xdde) = xVar7;
  *(uint1 *)(iVar16 + 0x120b) = *(uint1 *)(iVar16 + 0x5907) >> 3 & 1;
  xVar7 = func_0x00011cf954e0();
  *(xunknown1 *)(iVar16 + 0x120a) = xVar7;
  func_0x00011cf95650((int8)&xStack0000000000000078 + 4);
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown2 *)(iVar16 + 0x1206) = xStack0000000000000078._4_2_;
  *(int2 *)(iVar16 + 0x1208) = (int2)in_stack_00000080;
  xVar11 = *(xunknown2 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x1a);
  *(xunknown2 *)(iVar16 + 0x1216) = xVar11;
  *(xunknown2 *)(iVar23 + 0x104c4) = xVar11;
  xVar7 = func_0x00011d001e10();
  *(xunknown1 *)(iVar16 + 0x59a8) = xVar7;
  xVar17 = func_0x00011cf6c6b0();
  func_0x00011cf75830(xVar17,*unaff_x21,unaff_x21[1]);
  xVar11 = func_0x00011cf6c710(*(xunknown1 *)(iVar16 + 0xe0b),*(xunknown1 *)(iVar16 + 0xe06),*unaff_x21);
  *(xunknown2 *)(iVar16 + 0xebe) = xVar11;
  xVar11 = func_0x00011cf6e6c0();
  *(xunknown2 *)(iVar16 + 0x5d1c) = xVar11;
  xVar7 = func_0x00011cf6e740();
  *(xunknown1 *)(iVar16 + 0x5d19) = xVar7;
  cVar6 = func_0x00011d01b670();
  *(uint1 *)(iVar16 + 0x5913) = *(uint1 *)(iVar16 + 0x5913) & 0x7f | cVar6 << 7;
  cVar6 = *(char *)(iVar23 + 0x10015);
  cVar8 = func_0x00011d041860();
  if (cVar8 == '\0') {
    *(char *)(iVar16 + 0x5e49) = cVar6;
    if (cVar6 == '\x01') {
      xVar7 = func_0x00011d015f30();
      *(xunknown1 *)(iVar16 + 0x5f14) = xVar7;
    }
    else if (cVar6 == '\x02') {
      xVar7 = func_0x00011d015f30();
      *(xunknown1 *)(iVar16 + 0x609e) = xVar7;
    }
    else if (cVar6 == '\x03') {
      xVar7 = func_0x00011d015f30();
      *(xunknown1 *)(iVar16 + 0x609f) = xVar7;
    }
    else if (cVar6 == '\x04') {
      xVar7 = func_0x00011d015f30();
      *(xunknown1 *)(iVar16 + 0x60a0) = xVar7;
    }
    else {
      if (cVar6 != '\x05') goto code_r0x00011d02125c;
      xVar7 = func_0x00011d015f30();
      *(xunknown1 *)(iVar16 + 0x60a1) = xVar7;
    }
  }
  else {
    *(xunknown1 *)(iVar16 + 0x5e49) = 0;
code_r0x00011d02125c:
    xVar7 = func_0x00011d015f30();
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5f13) = xVar7;
  }
  xVar7 = func_0x00011d0161b0();
  iVar16 = *(int8 *)(unaff_x22 + 0xb50);
  *(xunknown1 *)(iVar16 + 0x230) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar16 + 0x231) = *(xunknown1 *)(iVar23 + 0x10015);
  xVar11 = func_0x00011cf71400();
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown2 *)(iVar16 + 0x5cfe) = xVar11;
  xVar11 = func_0x00011cf71480();
  *(xunknown2 *)(iVar16 + 0x5d00) = xVar11;
  xVar11 = func_0x00011cf71500();
  *(xunknown2 *)(iVar16 + 0x5d02) = xVar11;
  xVar7 = func_0x00011cf6c740();
  *(xunknown1 *)(iVar16 + 0x5bee) = xVar7;
  xVar7 = func_0x00011cf94ce0(*(xunknown1 *)(iVar16 + 0x5a0b));
  *(xunknown1 *)(iVar16 + 0xe04) = xVar7;
  xVar7 = func_0x00011cf94d50(*(xunknown1 *)(iVar16 + 0x5a0b));
  *(xunknown1 *)(iVar16 + 0xe05) = xVar7;
  if ((in_stack_00000068 != 0) || (*(char *)(iVar23 + 0xfde2) == '$')) {
    xVar7 = func_0x00011d039b30(*unaff_x21,unaff_x21[1]);
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5c16) = xVar7;
    *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfde2) = xVar7;
  }
  xVar7 = func_0x00011d03e160();
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5c16) = xVar7;
  cVar6 = func_0x00011d0126c0();
  *(uint1 *)(iVar16 + 0x5901) = *(uint1 *)(iVar16 + 0x5901) & 0x7f | cVar6 << 7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar23 + 0xfcb5);
  cVar6 = func_0x00011cfccd40();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5ae9) = xVar7;
  uVar9 = func_0x00011d012180();
  *(uint1 *)(iVar16 + 0x5901) = *(uint1 *)(iVar16 + 0x5901) & 0xfe | uVar9 & 1;
  xVar7 = func_0x00011d009a90();
  *(xunknown1 *)(iVar16 + 0x5aac) = xVar7;
  uVar9 = *(uint1 *)(iVar23 + 0xfadb) >> 3 & 1;
  if ((*(char *)(iVar16 + 0x5c3d) == '\x02') && (*(int4 *)(*(int8 *)(unaff_x25 + 0xb40) + 0xc) == 1)) {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x590f) = *(uint1 *)(iVar23 + 0x590f) & 0xf0 | *(uint1 *)(iVar23 + 0x590f) & 7 | uVar9 << 3;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar16 + 0x1046d);
  cVar6 = func_0x00011d03f770();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x62a1) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10469);
  cVar6 = func_0x00011d03f770();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x629d) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x1046a);
  cVar6 = func_0x00011d03f770();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x629e) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10471);
  cVar6 = func_0x00011d03f770();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x62a5) = xVar7;
  iVar16 = iRam000000011d022b28;
  uVar9 = *(uint1 *)(iRam000000011d022b28 + 0xfad5) >> 1 & 1;
  cVar6 = func_0x00011cfd3fd0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x5909) = *(uint1 *)(iVar23 + 0x5909) & 0xfc | *(uint1 *)(iVar23 + 0x5909) & 1 | uVar9 << 1;
  uVar9 = *(uint1 *)(iVar16 + 0xfacb) >> 4 & 1;
  cVar6 = func_0x00011d009e30();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x58ff) = *(uint1 *)(iVar23 + 0x58ff) & 0xe0 | *(uint1 *)(iVar23 + 0x58ff) & 0xf | uVar9 << 4;
  xVar10 = func_0x00011d002990();
  *(xunknown1 *)(iVar23 + 0x5962) = xVar10;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfb2d);
  xVar13 = func_0x00011d03d060(*(xunknown1 *)(iVar23 + 0x59a8),*(uint1 *)(iVar23 + 0x58fd) >> 1 & 1,
                               *(xunknown1 *)(iVar23 + 0x5c17));
  xVar7 = func_0x00011d0380a0(xVar10,xVar7,xVar13);
  *(xunknown1 *)(iVar23 + 0x5961) = xVar7;
  uVar9 = func_0x00011d002d10();
  *(uint1 *)(iVar23 + 0x58fc) =
       *(uint1 *)(iVar23 + 0x58fc) & 0xf8 | *(uint1 *)(iVar23 + 0x58fc) & 3 | (uVar9 & 1) << 2;
  xVar7 = func_0x00011d002b80();
  *(xunknown1 *)(iVar23 + 0x5c04) = xVar7;
  xVar7 = func_0x00011d002c50();
  *(xunknown1 *)(iVar23 + 0x5c05) = xVar7;
  uVar9 = *(uint1 *)(iVar16 + 0xfaca) >> 4 & 1;
  cVar6 = func_0x00011d06bcd0(*(xunknown1 *)(iVar23 + 0xdd0),*(uint1 *)(iVar23 + 0x58fd) >> 2 & 1);
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x58fe) = *(uint1 *)(iVar23 + 0x58fe) & 0xe0 | *(uint1 *)(iVar23 + 0x58fe) & 0xf | uVar9 << 4;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfb82);
  cVar6 = func_0x00011cff9c70();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x59b6) = xVar7;
  uVar9 = *(uint1 *)(iVar16 + 0xfacf) >> 6 & 1;
  cVar6 = func_0x00011d00a7b0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x5903) = *(uint1 *)(iVar23 + 0x5903) & 0x80 | *(uint1 *)(iVar23 + 0x5903) & 0x3f | uVar9 << 6;
  uVar9 = *(uint1 *)(iVar16 + 0xfad6) >> 4 & 1;
  cVar6 = func_0x00011d006910();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x590a) = *(uint1 *)(iVar23 + 0x590a) & 0xe0 | *(uint1 *)(iVar23 + 0x590a) & 0xf | uVar9 << 4;
  uVar9 = *(uint1 *)(iVar16 + 0xfadb) >> 7;
  cVar6 = func_0x00011d018470();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x590f) = *(uint1 *)(iVar23 + 0x590f) & 0x7f | uVar9 << 7;
  uVar9 = func_0x00011d003de0();
  *(uint1 *)(iVar23 + 0x590a) =
       *(uint1 *)(iVar23 + 0x590a) & 0xc0 | *(uint1 *)(iVar23 + 0x590a) & 0x1f | (uVar9 & 1) << 5;
  uVar9 = func_0x00011d018660();
  *(uint1 *)(iVar23 + 0x5910) = *(uint1 *)(iVar23 + 0x5910) & 0xfe | uVar9 & 1;
  uVar9 = 0;
  if (((*(uint1 *)(iVar23 + 0x590a) >> 5 & 1) != 0) &&
     (uVar9 = *(uint1 *)(iVar16 + 0xfae0) >> 7, (*(uint1 *)(iVar23 + 0x5913) & 0x20) == 0)) {
    uVar9 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5914) = *(uint1 *)(iVar16 + 0x5914) & 0x7f | uVar9 << 7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar16 + 0x5e04) = *(xunknown1 *)(iVar23 + 0xffd0);
  xVar7 = func_0x00011d006ab0();
  *(xunknown1 *)(iVar16 + 0x5a25) = xVar7;
  uVar9 = func_0x00011d006b80();
  *(uint1 *)(iVar16 + 0x5908) =
       *(uint1 *)(iVar16 + 0x5908) & 0xf8 | *(uint1 *)(iVar16 + 0x5908) & 3 | (uVar9 & 1) << 2;
  xVar7 = func_0x00011d018990();
  *(xunknown1 *)(iVar16 + 0x5e43) = xVar7;
  *(uint1 *)(iVar16 + 0x5914) =
       *(uint1 *)(iVar16 + 0x5914) & 0xfc |
       *(uint1 *)(iVar16 + 0x5914) & 1 | (*(uint1 *)(iRam000000011d022b98 + 0xae0) >> 1 & 1) << 1;
  uVar9 = *(uint1 *)(iVar23 + 0x10018);
  if (*(char *)(iVar16 + 0x1cb8) == '\0' && uVar9 < 0xb) {
    uVar22 = 1;
    if ((1L << ((uint8)uVar9 & 0x3f) & 0x6ccU) == 0) {
      uVar22 = uVar9;
    }
    uVar9 = uVar22;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x5e4c) = uVar9;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar23 + 0x5e4d) = *(xunknown1 *)(iVar16 + 0x10019);
  uVar9 = *(uint1 *)(iVar16 + 0xfac9) >> 4 & 1;
  cVar6 = func_0x00011cfe78e0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  else if (**(char **)(unaff_x25 + 0xb40) != '\0') {
    uVar9 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x58fd) = *(uint1 *)(iVar16 + 0x58fd) & 0xe0 | *(uint1 *)(iVar16 + 0x58fd) & 0xf | uVar9 << 4;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar23 + 0xfacf) >> 2 & 1;
  cVar6 = func_0x00011d06bb40(*(xunknown1 *)(iVar16 + 0xdd0));
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5903) = *(uint1 *)(iVar16 + 0x5903) & 0xf8 | *(uint1 *)(iVar16 + 0x5903) & 3 | uVar9 << 2;
  uVar9 = *(uint1 *)(iVar23 + 0xfac9);
  *(uint1 *)(iVar16 + 0x58fd) =
       *(uint1 *)(iVar16 + 0x58fd) & 0xc0 | *(uint1 *)(iVar16 + 0x58fd) & 0x1f | (uVar9 >> 5 & 1) << 5;
  *(uint1 *)(iVar16 + 0x590f) =
       *(uint1 *)(iVar16 + 0x590f) & 0xc0 |
       *(uint1 *)(iVar16 + 0x590f) & 0x1f | (*(uint1 *)(iVar23 + 0xfadb) >> 5 & 1) << 5;
  uVar9 = uVar9 >> 6 & 1;
  cVar6 = func_0x00011cfe7900();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  uVar22 = *(uint1 *)(iVar16 + 0x58fd);
  *(uint1 *)(iVar16 + 0x58fd) = uVar22 & 0x80 | uVar22 & 0x3f | uVar9 << 6;
  *(uint1 *)(iVar16 + 0x5906) =
       *(uint1 *)(iVar16 + 0x5906) & 0xfc |
       *(uint1 *)(iVar16 + 0x5906) & 1 | (*(uint1 *)(iVar23 + 0xfad2) >> 1 & 1) << 1;
  iVar20 = iRam000000011d022b30;
  if ((*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x6f) == '\0') &&
     (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x70) == '\0')) {
    cVar6 = *(char *)(iVar23 + 0xfe47);
    *(char *)(iVar16 + 0x5c7b) = cVar6;
    if ((cVar6 != '\x01') || (xVar7 = 1, *(char *)(iVar20 + 0x6245) != '\x03')) goto code_r0x00011d021708;
  }
  else {
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x5c7b) = 0;
code_r0x00011d021708:
    xVar7 = (char)((uVar22 & 0x20) >> 5);
  }
  *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x1d8) = xVar7;
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar23 + 0x62c2) = *(xunknown1 *)(iVar16 + 0x1048e);
  uVar9 = *(uint1 *)(iVar16 + 0xfacc) >> 2 & 1;
  cVar6 = func_0x00011cff9ee0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x5900) = *(uint1 *)(iVar23 + 0x5900) & 0xf8 | *(uint1 *)(iVar23 + 0x5900) & 3 | uVar9 << 2;
  uVar9 = *(uint1 *)(iVar16 + 0x104f2) >> 5 & 3;
  if (*(char *)(iVar23 + 0xdd0) == 'O') {
    uVar9 = *(uint1 *)(iRam000000011d022b88 + 2);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x4dc4) = uVar9;
  func_0x00011d034e90();
  func_0x00011d034d30();
  xVar7 = func_0x00011d0092f0();
  *(xunknown1 *)(iVar16 + 0x5a8a) = xVar7;
  func_0x00011d04cd00();
  func_0x00011d02b500();
  uVar9 = *(uint1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfaca) >> 7;
  cVar6 = func_0x00011d096df0();
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x58fe) = *(uint1 *)(iVar16 + 0x58fe) & 0x7f | uVar9 << 7;
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xaca) >> 2 & 1;
  cVar6 = func_0x00011d006100();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x58fe) = *(uint1 *)(iVar16 + 0x58fe) & 0xf8 | *(uint1 *)(iVar16 + 0x58fe) & 3 | uVar9 << 2;
  uVar9 = *(uint1 *)(iRam000000011d022b98 + 0xaca) >> 3 & 1;
  cVar6 = func_0x00011d0061e0();
  iVar23 = iRam000000011d022b98;
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  uVar1 = *(uint1 *)(iVar16 + 0x58fe);
  uVar22 = *(uint1 *)(iRam000000011d022b98 + 0xaca) >> 1 & 1;
  if ((uVar1 & 4) != 0) {
    uVar22 = 1;
  }
  *(uint1 *)(iVar16 + 0x58fe) = uVar1 & 0xf0 | uVar1 & 4 | uVar9 << 3 | uVar1 & 1 | uVar22 << 1;
  *(xunknown1 *)(iVar16 + 0x5a9c) = *(xunknown1 *)(iVar23 + 0xc68);
  *(uint1 *)(iVar16 + 0x5905) =
       *(uint1 *)(iVar16 + 0x5905) & 0xc0 |
       *(uint1 *)(iVar16 + 0x5905) & 0x1f | (*(uint1 *)(iVar23 + 0xad1) >> 5 & 1) << 5;
  uVar9 = *(uint1 *)(iVar23 + 0xad5) & 1;
  if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 0xd) & 8) == 0) {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5909) = *(uint1 *)(iVar16 + 0x5909) & 0xfe | uVar9;
  *(xunknown1 *)(iVar16 + 0x5aa6) = *(xunknown1 *)(iVar23 + 0xc72);
  *(uint1 *)(iVar16 + 0x590b) =
       *(uint1 *)(iVar16 + 0x590b) & 0xfc |
       *(uint1 *)(iVar16 + 0x590b) & 1 | (*(uint1 *)(iVar23 + 0xad7) >> 1 & 1) << 1;
  xVar7 = func_0x00011d059f80();
  *(xunknown1 *)(iVar16 + 0x6258) = xVar7;
  xVar11 = func_0x00011cf7ffb0();
  *(xunknown2 *)(iVar16 + 0x11ac) = xVar11;
  xVar7 = func_0x00011d00cef0(0);
  *(xunknown1 *)(iVar16 + 0x5a99) = xVar7;
  xVar7 = func_0x00011d00cef0(1);
  *(xunknown1 *)(iVar16 + 0x5a9a) = xVar7;
  xVar11 = func_0x00011d00d030(0);
  *(xunknown2 *)(iVar16 + 0x5df4) = xVar11;
  xVar11 = func_0x00011d00d030(1);
  *(xunknown2 *)(iVar16 + 0x5df8) = xVar11;
  iVar23 = iRam000000011d022b28;
  iVar12 = *(int2 *)(iRam000000011d022b28 + 0xffc8);
  *(int2 *)(iVar16 + 0x5dfc) = iVar12;
  iVar19 = *(int2 *)(iVar23 + 0xffcc);
  *(int2 *)(iVar16 + 0x5e00) = iVar19;
  *(xunknown2 *)(iVar16 + 0x5df6) = *(xunknown2 *)(iVar23 + 0xffc2);
  *(xunknown2 *)(iVar16 + 0x5dfa) = *(xunknown2 *)(iVar23 + 0xffc6);
  xVar11 = *(xunknown2 *)(iVar23 + 0xffca);
  if (iVar12 < 0) {
    xVar11 = 5;
  }
  *(xunknown2 *)(iVar16 + 0x5dfe) = xVar11;
  xVar11 = *(xunknown2 *)(iVar23 + 0xffce);
  if (iVar19 < 0) {
    xVar11 = 5;
  }
  *(xunknown2 *)(iVar16 + 0x5e02) = xVar11;
  xVar7 = func_0x00011d00d2d0(0);
  *(xunknown1 *)(iVar16 + 0x15c7) = xVar7;
  xVar7 = func_0x00011d00d2d0(1);
  *(xunknown1 *)(iVar16 + 0x15c8) = xVar7;
  xVar7 = func_0x00011d00d380(0);
  *(xunknown1 *)(iVar16 + 0x15c9) = xVar7;
  xVar7 = func_0x00011d00d380(1);
  *(xunknown1 *)(iVar16 + 0x15ca) = xVar7;
  xVar7 = func_0x00011d00cd70();
  *(xunknown1 *)(iVar16 + 0x5a98) = xVar7;
  cVar6 = func_0x00011cf99ba0();
  xVar7 = 0;
  if (cVar6 != '\0') {
    xVar7 = *(xunknown1 *)(iVar16 + 0x5a98);
  }
  *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x31) = xVar7;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar16 + 0x104f1) >> 7;
  cVar6 = func_0x00011cfd3fb0();
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x6325) = *(uint1 *)(iVar23 + 0x6325) & 0x7f | uVar9 << 7;
  *(uint1 *)(iVar23 + 0x6326) = *(uint1 *)(iVar23 + 0x6326) | 1;
  xVar7 = func_0x00011d007c90();
  *(xunknown1 *)(iVar23 + 0x62fe) = xVar7;
  iVar20 = *(int8 *)(unaff_x25 + 0xb40);
  xVar7 = func_0x00011d007f40(*(xunknown1 *)(iVar20 + 0x2a));
  *(xunknown1 *)(iVar23 + 0x62ff) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x104cc);
  if (*(char *)(iVar20 + 0x2a) == '\x01') {
    xVar7 = *(xunknown1 *)(iVar16 + 0x104cf);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x6300) = xVar7;
  xVar7 = func_0x00011d007f40(1);
  *(xunknown1 *)(iVar16 + 0x6302) = xVar7;
  *(uint1 *)(iVar16 + 0x5903) = *(uint1 *)(iVar16 + 0x5903) & 0x7f;
  xVar7 = func_0x00011d008c10();
  *(xunknown1 *)(iVar16 + 0x5f12) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar23 + 0xfe08) & 1;
  cVar6 = func_0x00011d008dd0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x5c3c) = *(uint1 *)(iVar16 + 0x5c3c) & 0xfe | uVar9;
  xVar7 = *(xunknown1 *)(iVar23 + 0xfe11);
  cVar6 = func_0x00011d008e80();
  if (cVar6 == '\0') {
    xVar7 = 100;
  }
  *(xunknown1 *)(iVar16 + 0x5c45) = xVar7;
  *(xunknown1 *)(iVar16 + 0x5a34) = *(xunknown1 *)(iVar23 + 0xfc00);
  *(uint1 *)(iVar16 + 0x5909) =
       *(uint1 *)(iVar16 + 0x5909) & 0xc0 |
       *(uint1 *)(iVar16 + 0x5909) & 0x1f | (*(uint1 *)(iVar23 + 0xfad5) >> 5 & 1) << 5;
  uVar9 = *(uint1 *)(iVar23 + 0x104fe) >> 2 & 1;
  cVar6 = func_0x00011d011450();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x6332) = *(uint1 *)(iVar16 + 0x6332) & 0xf8 | *(uint1 *)(iVar16 + 0x6332) & 3 | uVar9 << 2;
  func_0x00011cfa1fd0();
  func_0x00011cff3d20();
  func_0x00011cff1cc0();
  func_0x00011cff0cf0();
  func_0x00011cff0c50();
  func_0x00011cff0ba0();
  func_0x00011cff0ce0(2);
  func_0x00011cff2510();
  xVar7 = *(xunknown1 *)(iVar23 + 0xfe0d);
  cVar6 = func_0x00011d096df0();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5c41) = xVar7;
  func_0x00011cff1990();
  func_0x00011d067220();
  uVar9 = *(uint1 *)(iVar23 + 0x104f3);
  *(uint1 *)(iVar16 + 0x6327) =
       *(uint1 *)(iVar16 + 0x6327) & 0x80 |
       *(uint1 *)(iVar16 + 0x6327) & 0x1f | (uVar9 >> 5 & 1) << 5 | (uVar9 >> 6 & 1) << 6;
  cVar2 = *(char *)(iVar23 + 0xfc81);
  cVar8 = *(char *)(iVar23 + 0xfc82);
  cVar6 = cVar2;
  if (cVar8 == 'N') {
    cVar6 = 'N';
  }
  *(char *)(iVar16 + 0x5ab5) = cVar6;
  if (cVar2 == 'N') {
    cVar8 = 'N';
  }
  *(char *)(iVar16 + 0x5ab6) = cVar8;
  *(uint1 *)(iVar16 + 0x5905) =
       *(uint1 *)(iVar16 + 0x5905) & 0xe0 |
       *(uint1 *)(iVar16 + 0x5905) & 0xf | (*(uint1 *)(iVar23 + 0xfad1) >> 4 & 1) << 4;
  uVar9 = uVar9 >> 7;
  cVar6 = func_0x00011cff7550();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar16 + 0x6327) = *(uint1 *)(iVar16 + 0x6327) & 0x7f | uVar9 << 7;
  *(uint1 *)(iVar16 + 0x590a) =
       *(uint1 *)(iVar16 + 0x590a) & 0x80 |
       *(uint1 *)(iVar16 + 0x590a) & 0x3f | (*(uint1 *)(iVar23 + 0xfad6) >> 6 & 1) << 6;
  uVar9 = *(uint1 *)(iVar23 + 0xfdb9);
  if (uVar9 == 1) {
    uVar9 = func_0x00011cfe7c70();
    uVar9 = uVar9 ^ 1;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5bed) = uVar9;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar23 + 0x1001a);
  cVar6 = func_0x00011cff8c60();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5e4e) = xVar7;
  xVar7 = *(xunknown1 *)(iVar23 + 0xfdb6);
  cVar6 = func_0x00011d00dda0();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5bea) = xVar7;
  *(xunknown1 *)(iVar16 + 0x5beb) = *(xunknown1 *)(iVar23 + 0xfdb7);
  xVar7 = *(xunknown1 *)(iVar23 + 0xfdb8);
  if (*(char *)(iVar16 + 0x5e0c) == '\x01') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar16 + 0x5bec) = xVar7;
  *(xunknown1 *)(iVar16 + 0x5c74) = *(xunknown1 *)(iVar23 + 0xfe40);
  *(xunknown1 *)(iVar16 + 0x5c75) = *(xunknown1 *)(iVar23 + 0xfe41);
  *(xunknown1 *)(iVar16 + 0x5c2f) = 0x4e;
  if (*pcRam000000011d022b90 != 'N') {
    *pcRam000000011d022b90 = 'N';
    func_0x00011d079b90(0x4e);
  }
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  uVar9 = *(uint1 *)(iVar16 + 0xfad8) >> 2 & 1;
  cVar6 = func_0x00011d03da40();
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x590c) = *(uint1 *)(iVar23 + 0x590c) & 0xf8 | *(uint1 *)(iVar23 + 0x590c) & 3 | uVar9 << 2;
  uVar9 = *(uint1 *)(iVar16 + 0xfad8) >> 3 & 1;
  cVar6 = func_0x00011d03da40();
  if (cVar6 != '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x590c) = *(uint1 *)(iVar23 + 0x590c) & 0xf0 | *(uint1 *)(iVar23 + 0x590c) & 7 | uVar9 << 3;
  uVar9 = *(uint1 *)(iVar16 + 0xfacb) >> 7;
  cVar6 = func_0x00011d03dab0();
  if (cVar6 == '\0') {
    if ((*(uint1 *)(*(int8 *)(unaff_x24 + 0xb58) + 0xd) & 0x20) == 0) {
      uVar9 = 0;
    }
  }
  else {
    uVar9 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x58ff) = *(uint1 *)(iVar23 + 0x58ff) & 0x7f | uVar9 << 7;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar23 + 0x6a08) = *(xunknown1 *)(iVar16 + 0x10bd4);
  xVar7 = *(xunknown1 *)(iVar16 + 0x1056e);
  cVar6 = func_0x00011d097880();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x63a2) = xVar7;
  cVar6 = func_0x00011d0977c0();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  iVar20 = *(int8 *)(unaff_x22 + 0xb50);
  *(xunknown1 *)(iVar20 + 0x29d) = xVar7;
  xVar7 = func_0x00011d0115f0();
  *(xunknown1 *)(iVar23 + 0x6a23) = xVar7;
  uVar9 = *(uint1 *)(iVar16 + 0xfad7) >> 2 & 1;
  cVar6 = func_0x00011d00dcd0();
  if (cVar6 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar23 + 0x590b) = *(uint1 *)(iVar23 + 0x590b) & 0xf8 | *(uint1 *)(iVar23 + 0x590b) & 3 | uVar9 << 2;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfe12);
  if (*(char *)(iVar23 + 0x5f1e) == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5c46) = xVar7;
  *(xunknown1 *)(iVar23 + 0x5c47) = *(xunknown1 *)(iVar16 + 0xfe13);
  cVar6 = func_0x00011cff8ae0();
  if (cVar6 == '\0') {
    *(xunknown1 *)(iVar20 + 0x21d) = 0;
  }
  else {
    xVar7 = *(xunknown1 *)(iVar16 + 0xfe12);
    if (*(char *)(iVar23 + 0x5f1e) == '\0') {
      xVar7 = 0;
    }
    *(xunknown1 *)(iVar20 + 0x21d) = xVar7;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5a2f) = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfbfb);
  if ((*(char *)(iVar16 + 0x4eee) == '\0') || (xVar7 = 0, *(char *)(iVar16 + 0xdd0) != '\x12')) {
    xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xfe78);
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar23 + 0x5cac) = xVar7;
  xVar7 = func_0x00011d014120();
  *(xunknown1 *)(iVar23 + 0x6391) = xVar7;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar16 + 0x1055e);
  cVar6 = func_0x00011d04e040();
  if (cVar6 != '\0') {
    xVar7 = 2;
  }
  *(xunknown1 *)(iVar23 + 0x6392) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10560);
  cVar6 = func_0x00011d04e040();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x6394) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10561);
  cVar6 = func_0x00011d04e040();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x6395) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10562);
  cVar6 = func_0x00011d04e040();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x6396) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10563);
  cVar6 = func_0x00011d04e040();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x6397) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10b62);
  if (*(char *)(iVar23 + 0x6bf5) == '\x01') {
    xVar7 = 3;
  }
  *(xunknown1 *)(iVar23 + 0x6996) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfee4);
  cVar6 = func_0x00011d0157a0();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5d18) = xVar7;
  func_0x00011d011770();
  func_0x00011d011990();
  func_0x00011d0872c0();
  func_0x00011d02b8f0();
  func_0x00011d063200();
  func_0x00011d041830();
  func_0x00011d017d00();
  func_0x00011d013f30();
  xVar7 = func_0x00011d048bc0();
  iVar20 = *(int8 *)(unaff_x22 + 0xb50);
  *(xunknown1 *)(iVar20 + 0x1d9) = xVar7;
  *(xunknown1 *)(iVar23 + 0x63b8) = *(xunknown1 *)(iVar16 + 0x10584);
  xVar11 = func_0x00011d015ca0(*(xunknown1 *)(iVar23 + 0x15a6));
  *(xunknown2 *)(iVar20 + 0x1de) = xVar11;
  xVar11 = func_0x00011d004050();
  *(xunknown2 *)(iVar20 + 0x1e6) = xVar11;
  xVar11 = func_0x00011d0040e0();
  *(xunknown2 *)(iVar20 + 0x1e8) = xVar11;
  xVar11 = func_0x00011d004430();
  *(xunknown2 *)(iVar20 + 0x1ea) = xVar11;
  xVar11 = func_0x00011d0044d0();
  *(xunknown2 *)(iVar20 + 0x1ec) = xVar11;
  xVar7 = func_0x00011cffbed0();
  *(xunknown1 *)(iVar20 + 0x1ee) = xVar7;
  xVar7 = func_0x00011cffbf50();
  *(xunknown1 *)(iVar20 + 0x1ef) = xVar7;
  xVar7 = func_0x00011d0030c0();
  *(xunknown1 *)(iVar20 + 0x1f0) = xVar7;
  xVar7 = func_0x00011d003130();
  *(xunknown1 *)(iVar20 + 0x1f1) = xVar7;
  xVar7 = func_0x00011d003620();
  *(xunknown1 *)(iVar20 + 0x1f2) = xVar7;
  xVar7 = func_0x00011d003690();
  *(xunknown1 *)(iVar20 + 499) = xVar7;
  uVar9 = *unaff_x21;
  uVar22 = unaff_x21[2];
  xVar7 = *(xunknown1 *)(iVar23 + 0x4ecc);
  xVar13 = func_0x00011d06bd30();
  xVar11 = func_0x00011cfa24e0(uVar9,uVar22,xVar7,xVar13);
  *(xunknown2 *)(iVar20 + 0x1e2) = xVar11;
  xVar11 = func_0x00011cfa2de0();
  *(xunknown2 *)(iVar20 + 0x1e4) = xVar11;
  func_0x00011cfa9a20();
  xVar7 = func_0x00011d01e1c0();
  *(xunknown1 *)(iVar23 + 0x6c08) = xVar7;
  xVar7 = func_0x00011cf923a0();
  *(xunknown1 *)(iVar23 + 0x1cb3) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10dd5);
  if (*(uint1 *)(iVar23 + 0x60bb) < 10) {
    xVar7 = *(xunknown1 *)(iRam000000011d022b78 + (uint8)*(uint1 *)(iVar23 + 0x60bb) * 0x32014 + 0x32009);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x6c09) = xVar7;
  xVar7 = func_0x00011d0096a0();
  *(xunknown1 *)(iVar16 + 0x6484) = xVar7;
  xVar7 = func_0x00011d04ef20();
  *(xunknown1 *)(iVar16 + 0x1587) = xVar7;
  xVar7 = 0;
  if (*(char *)(iVar16 + 0x5a16) == '\0') {
    xVar7 = func_0x00011cff5550();
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x1583) = xVar7;
  xVar7 = func_0x00011d0159a0();
  *(xunknown1 *)(iVar16 + 0x5d40) = xVar7;
  func_0x00011cff5d60();
  cVar6 = func_0x00011d016580();
  if ((cVar6 != '\0') || (xVar7 = 0, (uint1)(*(char *)(iVar16 + 0x16b7) - 2U) < 2)) {
    xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x20 + 0xb28) + 0xff2d);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x5d61) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  *(uint1 *)(iVar16 + 0x58ff) = *(uint1 *)(iVar16 + 0x58ff) & 0xfe | *(uint1 *)(iVar23 + 0xfacb) & 1;
  uVar9 = 0;
  if ((*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x6f) == '\0') &&
     (uVar9 = *(uint1 *)(iVar23 + 0xfadf) >> 4 & 1, *(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x70) != '\0')) {
    uVar9 = 0;
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar16 + 0x5913) = *(uint1 *)(iVar16 + 0x5913) & 0xe0 | *(uint1 *)(iVar16 + 0x5913) & 0xf | uVar9 << 4;
  if (((*(uint1 *)(iVar16 + 0x58ff) & 1) == 0) || (uVar9 == 0)) {
    *(bool *)(*(int8 *)(unaff_x22 + 0xb50) + 0x294) = *(char *)(iVar16 + 0x5c7b) == '\x01';
    xVar7 = 0;
  }
  else {
    *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x294) = 1;
    xVar7 = 1;
  }
  *(xunknown1 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x297) = xVar7;
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  xVar7 = func_0x00011cffbfc0(*(xunknown1 *)(iVar23 + 0x4eee));
  *(xunknown1 *)(iVar23 + 0x15a7) = xVar7;
  iVar20 = *(int8 *)(unaff_x20 + 0xb28);
  iVar16 = iVar20 + 0xf000;
  *(xunknown1 *)(iVar23 + 0x5d6c) = *(xunknown1 *)(iVar20 + 0xff38);
  *(xunknown1 *)(iVar23 + 0x5d6d) = *(xunknown1 *)(iVar20 + 0xff39);
  *(xunknown1 *)(iVar23 + 0x5d70) = *(xunknown1 *)(iVar20 + 0xff3c);
  xVar7 = *(xunknown1 *)(iVar20 + 0x10254);
  if ((*(uint1 *)(iVar23 + 0x5902) & 3) == 1) {
    xVar7 = 1;
  }
  *(xunknown1 *)(iVar23 + 0x6088) = xVar7;
  xVar7 = func_0x00011d017580();
  *(xunknown1 *)(iVar23 + 0x5d74) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0xfd1);
  cVar6 = func_0x00011cff5420();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x5e05) = xVar7;
  func_0x00011cfeb840();
  func_0x00011cfeb640();
  iVar16 = 0;
  do {
    *(xunknown1 *)(iVar16 + 0x6974 + iVar23) = *(xunknown1 *)(iVar16 + 0x10b40 + iVar20);
    iVar16 = iVar16 + 1;
  } while (iVar16 != 6);
  *(xunknown1 *)(iVar23 + 0x697a) = *(xunknown1 *)(iVar20 + 0x10b46);
  if (*(int2 *)(iVar23 + 0x15c0) == 0) {
    xVar7 = *(xunknown1 *)(iVar20 + 0x10966);
  }
  else {
    xVar7 = *(xunknown1 *)(iVar23 + 0x15bc);
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x1697) = xVar7;
  xVar13 = func_0x00011d03aec0(0);
  xVar15 = func_0x00011d202f10();
  cVar6 = func_0x00011d03b650(xVar13,xVar15,*(xunknown1 *)(iVar16 + 0x4efa),*(xunknown1 *)(iVar16 + 0x58fa),1);
  *(char *)(iVar16 + 0x1699) = cVar6;
  if (((cVar6 == '\r') && (cVar6 = func_0x00011cc97840(), cVar6 == '\0')) &&
     (iVar12 = func_0x00011cb8e9b0(), iVar12 != 0x1150)) {
    func_0x00011d04c400();
  }
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar16 + 0xffe1);
  cVar6 = func_0x00011d017b80();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar23 + 0x5e15) = xVar7;
  *(xunknown1 *)(iVar23 + 0x5e16) = *(xunknown1 *)(iVar16 + 0xffe2);
  iVar12 = *(int2 *)(iVar16 + 0xfdde);
  if (iVar12 == 4) {
    iVar12 = func_0x00011cff5fc0();
  }
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(int2 *)(iVar16 + 0x5c12) = iVar12;
  cVar6 = *(char *)(iVar16 + 0x1364);
  iVar19 = 0xc9;
  if ((cVar6 != '\x04') && (iVar19 = iVar12, cVar6 == '\x05')) {
    iVar19 = 0x50;
  }
  *(int2 *)(*(int8 *)(unaff_x22 + 0xb50) + 0x220) = iVar19;
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(xunknown1 *)(iVar23 + 0x5e23) = *(xunknown1 *)(iVar16 + 0xffef);
  *(xunknown2 *)(iVar23 + 0x5e24) = *(xunknown2 *)(iVar16 + 0xfff0);
  *(xunknown1 *)(iVar23 + 0x5e26) = *(xunknown1 *)(iVar16 + 0xfff2);
  *(xunknown1 *)(iVar23 + 0x60ba) = *(xunknown1 *)(iVar16 + 0x10286);
  xVar7 = func_0x00011cf9e9d0();
  *(xunknown1 *)(iVar23 + 0x174e) = xVar7;
  xVar7 = func_0x00011cf9e9f0();
  *(xunknown1 *)(iVar23 + 0x174f) = xVar7;
  cVar6 = func_0x00011d01ba40();
  *(char *)(iVar23 + 0x6a26) = cVar6;
  if (cVar6 == '\x02') {
    *(xunknown2 *)(iVar23 + 6000) = 0xa0a;
    cVar6 = '\0';
    uVar18 = (uint8)*(uint1 *)(iVar23 + 0x6a27);
  }
  else {
    uVar9 = *(uint1 *)(iVar23 + 0x6a27);
    if (cVar6 == '\x01') {
      uVar18 = (uint8)(int4)(uint4)uVar9;
      iVar16 = iVar16 + 0xf000 + uVar18 * 0x24;
      *(xunknown1 *)(iVar23 + 0x1771) = *(xunknown1 *)(iVar16 + 0x1c17);
      *(xunknown1 *)(iVar23 + 6000) = *(xunknown1 *)(iVar16 + 0x1c16);
      cVar6 = uVar9 + 1;
    }
    else {
      if (cVar6 == '\x04') {
        *(xunknown1 *)(iVar23 + 0x1771) = *(xunknown1 *)(iVar16 + 0x10da7);
        xVar7 = *(xunknown1 *)(iVar16 + 0x10da6);
      }
      else {
        *(xunknown1 *)(iVar23 + 0x1771) = *(xunknown1 *)(iVar16 + 0x10da5);
        xVar7 = *(xunknown1 *)(iVar16 + 0x10da4);
      }
      *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 6000) = xVar7;
      cVar6 = '\0';
      uVar18 = (uint8)(int4)(uint4)uVar9;
    }
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(char *)(iVar23 + 0x1772) = cVar6;
  iVar16 = iVar23 + uVar18 * 0x24;
  iVar20 = *(int8 *)(unaff_x19 + 0xb30);
  *(bool *)(iVar20 + 0xdb6) =
       *(char *)(iVar23 + uVar18 + 0x6be8) != *(char *)(iVar16 + 0x6a4b) ||
       *(char *)(iVar23 + uVar18 + 0x6bdc) != *(char *)(iVar16 + 0x6a4a);
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  *(uint1 *)(iVar20 + 0x5913) =
       *(uint1 *)(iVar20 + 0x5913) & 0x80 |
       *(uint1 *)(iVar20 + 0x5913) & 0x3f | (*(uint1 *)(iVar16 + 0xfadf) >> 6 & 1) << 6;
  uVar9 = *(uint1 *)(iVar16 + 0xfae0) >> 3 & 1;
  if (*(char *)(iVar20 + 0x5d6a) == '\x01') {
    uVar9 = 0;
  }
  uVar22 = *(uint1 *)(iVar16 + 0xfae0) >> 4 & 1;
  if (uVar9 == 0) {
    uVar22 = 0;
  }
  *(uint1 *)(iVar20 + 0x5914) =
       *(uint1 *)(iVar20 + 0x5914) & 0xe0 | *(uint1 *)(iVar20 + 0x5914) & 7 | uVar9 << 3 | uVar22 << 4;
  cVar6 = *(char *)(iVar16 + 0x1001b);
  cVar8 = func_0x00011d016a60();
  if (cVar8 == '\0') {
    *(xunknown1 *)(iVar20 + 0x5e4f) = 0;
    xVar7 = 0;
    if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x70) == '\0') goto code_r0x00011d022300;
  }
  else {
    *(char *)(iVar20 + 0x5e4f) = cVar6;
    if (*(char *)(*(int8 *)(unaff_x22 + 0xb50) + 0x70) == '\0') {
      xVar7 = cVar6 == '\x01';
      goto code_r0x00011d022300;
    }
  }
  xVar7 = *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xb30) + 0x173e);
code_r0x00011d022300:
  iVar20 = *(int8 *)(unaff_x22 + 0xb50);
  *(xunknown1 *)(iVar20 + 0x23c) = xVar7;
  iVar23 = *(int8 *)(unaff_x20 + 0xb28);
  func_0x00011ca370a4((int8)&xStack0000000000000078 + 4,iVar23 + 0x1001c,0x54);
  func_0x00011ca370a4(iVar20 + 0x240,(int8)&xStack0000000000000078 + 4,0x54);
  func_0x00011d03aec0(0);
  xVar7 = func_0x00011d06ff90();
  iVar16 = *(int8 *)(unaff_x19 + 0xb30);
  *(xunknown1 *)(iVar16 + 0x1751) = xVar7;
  func_0x00011cfea9c0(1);
  xVar7 = *(xunknown1 *)(iVar23 + 0x1007e);
  cVar6 = func_0x00011cfd3e80();
  if (cVar6 == '\0') {
    xVar7 = 2;
  }
  *(xunknown1 *)(iVar16 + 0x4bd2) = xVar7;
  xVar7 = func_0x00011d01b8c0();
  *(xunknown1 *)(iVar16 + 0x4bd3) = xVar7;
  xVar7 = func_0x00011d01b980();
  *(xunknown1 *)(iVar16 + 0x4bd4) = xVar7;
  xVar7 = func_0x00011cff3c10();
  *(xunknown1 *)(iVar16 + 0x1775) = xVar7;
  xVar7 = func_0x00011d01bc00();
  *(xunknown1 *)(iVar20 + 0x2a6) = xVar7;
  if (*(char *)(iVar16 + 0x6bfa) == '\0') {
    *(xunknown1 *)(iVar16 + 0x6bf8) = 0;
    uVar9 = *(uint1 *)(iVar23 + 0x104f6) >> 2 & 1;
  }
  else {
    *(xunknown1 *)(iVar16 + 0x6bf8) = *(xunknown1 *)(iVar23 + 0x10dc4);
    uVar9 = 0;
    if (*(char *)(iVar16 + 0x6bfa) != '\x01') {
      uVar9 = *(uint1 *)(iVar23 + 0x104f6) >> 2 & 1;
    }
  }
  iVar23 = *(int8 *)(unaff_x19 + 0xb30);
  *(uint1 *)(iVar23 + 0x632a) = *(uint1 *)(iVar23 + 0x632a) & 0xf8 | *(uint1 *)(iVar23 + 0x632a) & 3 | uVar9 << 2;
  iVar16 = *(int8 *)(unaff_x20 + 0xb28);
  xVar7 = *(xunknown1 *)(iVar16 + 0x1028b);
  cVar6 = func_0x00011d0414c0();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x60bf) = xVar7;
  xVar7 = func_0x00011d01cf30();
  *(xunknown1 *)(iVar23 + 0x60be) = xVar7;
  *(xunknown1 *)(iVar23 + 0x60c0) = *(xunknown1 *)(iVar16 + 0x1028c);
  *(xunknown1 *)(iVar23 + 0x60c1) = *(xunknown1 *)(iVar16 + 0x1028d);
  *(xunknown1 *)(iVar23 + 0x60c2) = *(xunknown1 *)(iVar16 + 0x1028e);
  xVar7 = func_0x00011d01e780();
  *(xunknown1 *)(iVar23 + 0x60c3) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10275);
  cVar6 = func_0x00011d01c520();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x60a9) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x10276);
  cVar6 = func_0x00011d01c5e0();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x60aa) = xVar7;
  xVar7 = func_0x00011d01c450();
  *(xunknown1 *)(iVar23 + 0x1c9c) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x1026e);
  cVar6 = func_0x00011d014a50();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x60a2) = xVar7;
  xVar7 = *(xunknown1 *)(iVar16 + 0x1026f);
  cVar6 = func_0x00011d00e730();
  if (cVar6 == '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x60a3) = xVar7;
  xVar7 = func_0x00011d014b10();
  *(xunknown1 *)(iVar23 + 0x1c8f) = xVar7;
  xVar7 = func_0x00011d00e420();
  *(xunknown1 *)(iVar23 + 0x1c90) = xVar7;
  *(bool *)(iVar23 + 0x1c91) = *(char *)(iVar23 + 0x60a8) == '\x01';
  xVar7 = *(xunknown1 *)(iVar16 + 0x10dcf);
  cVar6 = func_0x00011cf5fa60();
  if (cVar6 != '\0') {
    xVar7 = 0;
  }
  *(xunknown1 *)(iVar23 + 0x6c03) = xVar7;
  uVar9 = func_0x00011d01e0c0();
  *(uint1 *)(iVar23 + 0x632a) =
       *(uint1 *)(iVar23 + 0x632a) & 0xe0 | *(uint1 *)(iVar23 + 0x632a) & 0xf | (uVar9 & 1) << 4;
  uVar9 = func_0x00011d01e150();
  *(uint1 *)(iVar23 + 0x632a) =
       *(uint1 *)(iVar23 + 0x632a) & 0xc0 | *(uint1 *)(iVar23 + 0x632a) & 0x1f | (uVar9 & 1) << 5;
  func_0x00011cbf8160();
  return;
}
