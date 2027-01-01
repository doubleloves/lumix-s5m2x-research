
void F_374770(void)

{
  uint1 uVar1;
  uint1 uVar2;
  int8 iVar3;
  int8 iVar4;
  char cVar5;
  xunknown2 xVar6;
  int4 iVar7;
  uint4 uVar8;
  int4 iVar9;
  int4 iVar10;
  xunknown4 xVar11;
  
  iVar7 = func_0x00011cd839d0();
  *piRam000000011cdaab50 = iVar7;
  iVar3 = iRam000000011cdaab60;
  if (*(char *)(iRam000000011cdaab58 + 0xcd8) == '\0') {
code_r0x00011cdaa7f8:
    iVar10 = *(int4 *)(iRam000000011cdaab60 + 0x6f0);
code_r0x00011cdaa800:
    *(uint1 *)(iRam000000011cdaab58 + 0xde4) = *(uint1 *)(iRam000000011cdaab58 + 0xde4) & 0xfe;
    *(xunknown4 *)(iRam000000011cdaab60 + 0x5cc) = 0;
  }
  else {
    uVar1 = *(uint1 *)(iRam000000011cdaab60 + 0x706);
    *(uint1 *)(iRam000000011cdaab60 + 0x706) = uVar1 | 4;
    if ((uVar1 >> 4 & 1) != 0) {
      *(uint1 *)(iVar3 + 0x706) = uVar1 & 0xcd | 4;
    }
    iVar3 = iRam000000011cdaab60;
    if ((**(uint1 **)(iRam000000011cdaab60 + 0x818) >> 5 & 1) == 0) {
      cVar5 = F_3746C0();
      if (((cVar5 != '\0') || ((*(uint1 *)(iVar3 + 0x706) >> 1 & 1) != 0)) || (iVar10 = F_374450(), iVar10 != 0)) {
        *(uint1 *)(iRam000000011cdaab60 + 0x706) = *(uint1 *)(iRam000000011cdaab60 + 0x706) | 2;
      }
      if (*(char *)(iRam000000011cdaab58 + 0xcd8) == '\0') goto code_r0x00011cdaa7f8;
    }
    else {
      *(uint1 *)(iRam000000011cdaab60 + 0x706) = *(uint1 *)(iRam000000011cdaab60 + 0x706) & 0xfb;
    }
    if ((((*(char *)(iRam000000011cdaab58 + 0x1462) != '\0') &&
         ((*(uint4 *)(iRam000000011cdaab58 + 0x2fd8) >> 9 & 1) == 0)) ||
        ((cVar5 = func_0x00011d370970(), iVar3 = iRam000000011cdaab58, cVar5 != '\0' ||
         ((*(char *)(iRam000000011cdaab68 + 0x30) == '\x01' ||
          ((*(uint1 *)(iRam000000011cdaab58 + 0xddc) >> 2 & 1) != 0)))))) ||
       ((cVar5 = func_0x00011d1ccab0(), cVar5 != '\0' ||
        (((*(int4 *)(iVar3 + 0x14f8) == 6 && (*(int2 *)(iVar3 + 0xba4) == 0x1001)) ||
         (cVar5 = func_0x00011d1ccc40(), cVar5 != '\0')))))) goto code_r0x00011cdaa7f8;
    iVar9 = func_0x00011d1b1130();
    iVar3 = iRam000000011cdaab58;
    iVar10 = *(int4 *)(iRam000000011cdaab60 + 0x6f0);
    if ((iVar9 == 2) || (*(char *)(iRam000000011cdaab58 + 0xcf2) != '\0')) goto code_r0x00011cdaa800;
    if (*(char *)(iRam000000011cdaab58 + 0xaa0) == '\b') {
      if (iVar10 != 2) goto code_r0x00011cdaa800;
    }
    else if (((iVar10 == 1) && (*(int4 *)(iRam000000011cdaab58 + 0x14f8) == 2)) &&
            (*(int2 *)(iRam000000011cdaab58 + 0xba4) == 0x1005)) goto code_r0x00011cdaa800;
    *(uint1 *)(iRam000000011cdaab58 + 0xde4) = *(uint1 *)(iRam000000011cdaab58 + 0xde4) | 1;
    func_0x00011cd51490();
    func_0x00011cd70b90();
    func_0x00011cd9cc80();
    func_0x00011cd9cb70();
    *(uint1 *)(iVar3 + 0x2ea9) = *(uint1 *)(iVar3 + 0x2ea9) & 0xfd;
    func_0x00011cd899c0();
    iVar4 = iRam000000011cdaab58;
    if (*(char *)(iVar3 + 0xaa2) == '\0') {
      uVar1 = *(uint1 *)(iRam000000011cdaab60 + 0x700);
      iVar10 = *(int4 *)(iRam000000011cdaab60 + 0x6f0);
      if ((((uVar1 >> 6 & 1) == 0) && (uVar2 = *(uint1 *)(iRam000000011cdaab60 + 0x706), (uVar2 & 6) != 4)) &&
         (((iVar10 != 2 || ((uVar2 >> 2 & 1) != 0)) &&
          ((*(char *)(iRam000000011cdaab58 + 0xaa0) != '\b' || ((uVar2 >> 1 & 1) == 0)))))) {
        if (*(char *)(iRam000000011cdaab58 + 0xcd5) == '\0') {
          if (((uVar1 >> 3 & 1) == 0) || (*(char *)(iRam000000011cdaab70 + 2) == '\x06')) goto code_r0x00011cdaaabc;
        }
        else if ((*(char *)(iRam000000011cdaab58 + 0xcdb) == '\0') &&
                (((uVar1 >> 3 & 1) == 0 ||
                 (*(uint2 *)(iRam000000011cdaab58 + 0xcb6) < *(uint2 *)(iRam000000011cdaab78 + 0x592c))))) {
code_r0x00011cdaaabc:
          *(xunknown1 *)(iRam000000011cdaab58 + 0x16a8) = 1;
          iVar3 = iRam000000011cdaab60;
          *(uint1 *)(iRam000000011cdaab60 + 0x701) = *(uint1 *)(iRam000000011cdaab60 + 0x701) | 8;
          *(bool *)(iVar4 + 0xa20) = *(char *)(iVar3 + 0x57a) == '\x01';
          xVar11 = func_0x00011cd51b20(*(xunknown4 *)(iVar3 + 0x584),iVar7);
          *(xunknown4 *)(iVar4 + 0xa18) = xVar11;
          xVar6 = func_0x00011d1e6760();
          *(xunknown2 *)(iVar4 + 0xa2e) = xVar6;
          iVar10 = *(int4 *)(iVar3 + 0x6f0);
          goto code_r0x00011cdaa824;
        }
      }
    }
    else {
      iVar10 = *(int4 *)(iRam000000011cdaab60 + 0x6f0);
    }
  }
  *(xunknown1 *)(iRam000000011cdaab58 + 0x16a8) = 0;
code_r0x00011cdaa824:
  iVar3 = iRam000000011cdaab60;
  if ((uint1)(*(char *)(iRam000000011cdaab58 + 0xd68) - 5U) < 2) {
    *(uint1 *)(iRam000000011cdaab60 + 0x6fd) = *(uint1 *)(iRam000000011cdaab60 + 0x6fd) & 0xbf | 0x80;
    *(uint1 *)(iVar3 + 0x6fe) = *(uint1 *)(iVar3 + 0x6fe) & 0xfe;
  }
  *(xunknown4 *)(iRam000000011cdaab58 + 0x9ec) = 0;
  if (iVar10 == 2) {
    func_0x00011cdc0a10();
  }
  iVar4 = iRam000000011cdaab80;
  iVar3 = iRam000000011cdaab58;
  uVar8 = iVar7 - *(int4 *)(iRam000000011cdaab60 + 0x598);
  if (0xffff < uVar8) {
    uVar8 = 0xffff;
  }
  *(char *)(iRam000000011cdaab80 + 0xfea) = (char)uVar8;
  *(char *)(iVar4 + 0xfeb) = (char)(uVar8 >> 8);
  xVar11 = *(xunknown4 *)(iVar3 + 0xb94);
  *(char *)(iVar4 + 0xfc6) = (char)xVar11;
  *(char *)(iVar4 + 0xfc7) = (char)((uint4)xVar11 >> 8);
  if (*(char *)(iVar3 + 0xaa0) != '\x02') {
    uVar8 = func_0x00011d1cc6d0();
    *(uint4 *)(iVar3 + 0xdd8) = uVar8;
    if (uVar8 < 0x10000) {
      *(char *)(iVar4 + 0xfc8) = (char)uVar8;
      *(char *)(iVar4 + 0xfc9) = (char)(uVar8 >> 8);
    }
    else {
      *(xunknown1 *)(iVar4 + 0xfc8) = 0xff;
      *(xunknown1 *)(iVar4 + 0xfc9) = 0xff;
    }
  }
  xVar6 = func_0x00011d1e6630();
  iVar3 = iRam000000011cdaab80;
  *(char *)(iRam000000011cdaab80 + 0xfee) = (char)xVar6;
  *(char *)(iVar3 + 0xfef) = (char)((uint2)xVar6 >> 8);
  return;
}
