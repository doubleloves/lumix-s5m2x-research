
xunknown8 F_A2E7E0(int2 param_1)

{
  uint1 uVar1;
  int4 iVar2;
  uint1 uVar3;
  int2 iVar4;
  int2 iVar5;
  int4 iVar6;
  uint2 uVar7;
  uint1 *puVar8;
  int4 iVar9;
  code *pcVar10;
  char *pcVar11;
  uint4 uVar12;
  int8 iVar13;
  xunknown8 xVar14;
  char cVar15;
  uint2 uVar16;
  int8 iVar17;
  xunknown4 xVar18;
  int8 iVar19;
  int8 iVar20;
  int8 iVar21;
  int8 iVar22;
  uint1 uStack_18;
  uint1 uStack_17;
  uint1 uStack_16;
  xunknown2 xStack_14;
  uint1 uStack_12;
  uint2 uStack_10;
  uint2 uStack_e;
  uint2 uStack_c;
  uint2 uStack_a;
  xunknown8 xStack_8;
  
  iVar6 = (int4)param_1;
  if (iVar6 < 0) {
    if ((*puRam000000011d465208 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d465210 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return 2;
    }
    (*pcVar10)(xRam000000011d465230,0x844,xRam000000011d465228,xRam000000011d465220,0x844,xRam000000011d465218,iVar6);
    return 2;
  }
  iVar19 = (int8)iVar6;
  iVar20 = iRam000000011d465238 + iVar19 * 0x2d0;
  uVar3 = *(uint1 *)(iVar20 + 8);
  if (*(int4 *)(iRam000000011d465238 + iVar19 * 0x2d0) == 0xd) {
    uVar3 = 1 < uVar3;
  }
  else if (1 < uVar3) {
    if ((*puRam000000011d465208 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d465210 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return 2;
    }
    (*pcVar10)(xRam000000011d465240,0x860,xRam000000011d465228,xRam000000011d465220,0x860,xRam000000011d465218,
               (int8)*(int2 *)(iVar20 + 4));
    return 2;
  }
  iVar21 = iRam000000011d465238 + iVar19 * 0x2d0;
  iVar20 = *(int8 *)(iRam000000011d465238 + (int8)*(int2 *)(iVar21 + 0x52) * 0x2d0 + 0x28);
  iVar22 = *(int8 *)(iVar21 + 0x28);
  func_0x00011ca3625c(&uStack_18,0,0x18);
  puVar8 = puRam000000011d465278;
  if (*(int4 *)(iVar21 + 0x78) == 2) {
    uStack_18 = uStack_18 | 1;
  }
  else {
    uStack_18 = uStack_18 & 0xfe;
  }
  iVar4 = *(int2 *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x5a);
  iVar9 = (int4)iVar4;
  if ((*(int4 *)(iRam000000011d465238 + iVar19 * 0x2d0) == 0xb) &&
     ((iVar9 == -1 || (*(int4 *)(iRam000000011d465238 + (int8)iVar9 * 0x2d0) != 1)))) {
    uStack_18 = uStack_18 & 0xfd | 4;
  }
  else {
    uStack_18 = uStack_18 | 6;
  }
  iVar17 = (int8)*(int2 *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x52);
  iVar5 = *(int2 *)(iRam000000011d465238 + iVar17 * 0x2d0 + 0x52);
  cVar15 = '\x01';
  if ((iVar5 != -1) && (iVar13 = (int8)(int4)iVar5 * 0x2d0, *(int4 *)(iRam000000011d465238 + iVar13) == 10)) {
    cVar15 = *(char *)(iRam000000011d465238 + iVar13 + 0x124);
  }
  pcVar11 = (char *)(iRam000000011d465248 + (uint8)uVar3 * 0x100);
  uVar12 = 0;
  do {
    if (((*pcVar11 == cVar15) && (pcVar11[1] == *(char *)(iVar20 + 0x24))) &&
       (pcVar11[2] == *(char *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x124))) {
      iVar20 = iRam000000011d465248 + ((uint8)uVar3 * 0x10 + (uint8)uVar12) * 0x10;
      uStack_17 = (uint1)*(xunknown4 *)(iVar20 + 4) & 1 | (uint1)((*(uint4 *)(iVar20 + 8) & 3) << 2) |
                  (uint1)((*(uint4 *)(iVar20 + 0xc) & 1) << 4);
      break;
    }
    uVar12 = uVar12 + 1;
    pcVar11 = pcVar11 + 0x10;
  } while (uVar12 != 0x10);
  if ((*(uint4 *)(iVar22 + 0x94) & 1) != 0) {
    uStack_17 = 0;
  }
  uStack_18 = uStack_18 & 7;
  if ((*(int4 *)(iVar21 + 0x78) == 2) && (iVar5 != -1)) {
    iVar20 = (int8)(int4)iVar5 * 0x2d0;
    iVar2 = *(int4 *)(iRam000000011d465238 + iVar20);
    if (*(char *)(iRam000000011d465238 + iVar20 + 8) == '\0') {
      if (iVar2 == 10) {
        uStack_18 = uStack_18 | 0x28;
joined_r0x00011d4651fc:
        if ((uStack_17 & 1) == 0) goto code_r0x00011d464a0c;
      }
      else {
        if (iVar2 == 0xe) {
          uStack_18 = uStack_18 | 0x18;
        }
        else if (iVar2 == 9) {
          uStack_18 = uStack_18 | 8;
        }
code_r0x00011d464f38:
        if (((uStack_17 & 1) == 0) || (iVar2 != 10)) goto code_r0x00011d464a0c;
      }
      uStack_18 = uStack_18 | 0x40;
    }
    else {
      if (iVar2 == 10) {
        uStack_18 = uStack_18 | 0x30;
        goto joined_r0x00011d4651fc;
      }
      if (iVar2 != 0xe) {
        if (iVar2 == 9) {
          uStack_18 = uStack_18 | 0x10;
        }
        goto code_r0x00011d464f38;
      }
      uStack_18 = uStack_18 | 0x20;
    }
  }
code_r0x00011d464a0c:
  if ((iVar4 == -1) || (*(int4 *)(iRam000000011d465238 + (int8)(int4)iVar4 * 0x2d0) != 0xe)) {
    uStack_17 = uStack_17 & 0x1d | (*(char *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x138) + -1) * ' ' & 0x60U;
  }
  else {
    uStack_17 = uStack_17 & 0x9d;
  }
  uVar1 = uStack_17 & 0x7f;
  uStack_16 = uStack_16 & 0xf0 | 1;
  iVar20 = iRam000000011d465238 + iVar19 * 0x2d0;
  uVar7 = (uint2)*(xunknown4 *)(iRam000000011d465238 + iVar17 * 0x2d0 + 0x90) & 0x3fff;
  uVar16 = xStack_14 & 0xc000 | uVar7;
  uVar12 = *(uint4 *)(iVar20 + 0x128) & 0xf0;
  if (uVar12 == 0x10) {
    xStack_14 = xStack_14 & 0x8000 | uVar7;
  }
  else {
    if (uVar12 != 0x20) {
      uStack_17 = uVar1;
      xStack_14 = uVar16;
      if ((((*puRam000000011d465208 & 1) != 0) && ((*(uint2 *)*pxRam000000011d465210 >> 2 & 1) != 0)) &&
         (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d465250,0x8f5,xRam000000011d465228,xRam000000011d465220,0x8f5,xRam000000011d465218,
                   (int8)*(int2 *)(iVar20 + 4),*(xunknown4 *)(iVar20 + 0x128));
      }
      pcVar11 = (char *)func_0x00011d418e50(iVar6,1);
      if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d465258);
        iVar20 = func_0x00011d418e50(iVar6,0);
        if (iVar20 != 0) {
          func_0x00011db383d0(iVar20,0x20,xRam000000011d465268,xRam000000011d465260,0x8f6);
        }
      }
      pcVar11 = (char *)func_0x00011d418e50(iVar6,2);
      if (pcVar11 == (char *)0x0) {
        return 2;
      }
      if (*pcVar11 != '\0') {
        return 2;
      }
      iVar9 = *(int4 *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x128);
      xVar14 = xRam000000011d465270;
      goto code_r0x00011d465054;
    }
    xStack_14 = uVar16 | 0x4000;
  }
  if ((iVar9 == -1) || (*(int4 *)(iRam000000011d465238 + (int8)iVar9 * 0x2d0) != 1)) {
    xStack_14 = xStack_14 | 0x8000;
    uStack_12 = uStack_12 & 0xf9 | 1;
    uStack_e = uStack_e & 0xc000 | 1;
    uStack_c = uStack_c & 0xc000 | 1;
    uStack_a = uStack_a & 0xc000 | 1;
    uVar16 = (int2)*(xunknown4 *)
                    (iRam000000011d465238 +
                     ((uint8)*(uint1 *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x139) + iVar19 * 0x2d) * 0x10 + 0xe4)
             + 0xfU & 0x3ff0;
    uStack_10 = uStack_10 & 0xc000 | uVar16;
    if (iVar9 != -1) goto code_r0x00011d464eb4;
code_r0x00011d464c80:
    xVar18 = 0xfef0000;
    xStack_8 = 0xfef00000fe00000;
  }
  else {
    xStack_14 = xStack_14 & 0x7fff;
    uStack_12 = uStack_12 & 0xf8;
    uStack_e = uStack_e & 0xc000 | 1;
    uStack_c = uStack_c & 0xc000 | 1;
    uStack_a = uStack_a & 0xc000 | 1;
    uVar16 = (int2)*(xunknown4 *)
                    (iRam000000011d465238 +
                     ((uint8)*(uint1 *)(iRam000000011d465238 + iVar19 * 0x2d0 + 0x139) + iVar19 * 0x2d) * 0x10 + 0xe4)
             + 0xfU & 0x3ff0;
    uStack_10 = uStack_10 & 0xc000 | uVar16;
code_r0x00011d464eb4:
    if (*(int4 *)(iRam000000011d465238 + (int8)iVar9 * 0x2d0) != 1) goto code_r0x00011d464c80;
    xVar18 = 0xfe00000;
    xStack_8 = 0xfe000000fe00000;
  }
  if (uVar3 == 1) {
    *puRam000000011d465278 =
         *puRam000000011d465278 & 0xfc | *puRam000000011d465278 & 1 | (uint1)((uStack_18 & 1) << 1);
    puVar8[1] = puVar8[1] & 0xfc | uStack_18 >> 1 & 1 | (uint1)((uStack_18 >> 2 & 1) << 1);
    puVar8[8] = puVar8[8] & 0xc0 | puVar8[8] & 8 | uStack_18 >> 3 & 7 | (uStack_18 >> 6) << 4;
    puVar8[0x10] = puVar8[0x10] & 0x80 |
                   uStack_17 & 1 | (uint1)((uVar1 >> 2 & 3) << 2) | (uint1)((uVar1 >> 4 & 1) << 4) | (uVar1 >> 5) << 5
    ;
    puVar8[0x11] = puVar8[0x11] & 0xfd;
    puVar8[0x12] = puVar8[0x12] & 0xf0 | 1;
    *(uint2 *)(puVar8 + 0x18) = *(uint2 *)(puVar8 + 0x18) & 0xc000 | xStack_14 & 0x3fff;
    puVar8[0x20] = puVar8[0x20] & 0xc0 |
                   puVar8[0x20] & 0xe | xStack_14._1_1_ >> 6 & 1 | (xStack_14._1_1_ >> 7) << 4 |
                   (uint1)((uStack_12 & 1) << 5);
    puVar8[0x21] = puVar8[0x21] & 0xfc;
    *(uint2 *)(puVar8 + 0x28) = *(uint2 *)(puVar8 + 0x28) & 0xc000 | uVar16;
    *(uint2 *)(puVar8 + 0x2a) = *(uint2 *)(puVar8 + 0x2a) & 0xc000 | 1;
    *(uint2 *)(puVar8 + 0x2c) = *(uint2 *)(puVar8 + 0x2c) & 0xc000 | 1;
    *(uint2 *)(puVar8 + 0x2e) = *(uint2 *)(puVar8 + 0x2e) & 0xc000 | 1;
    puVar8[0x38] = 0;
    puVar8[0x39] = 0;
    puVar8[0x3a] = 0xe0;
    puVar8[0x3b] = 0xf;
    *(xunknown4 *)(puVar8 + 0x3c) = xVar18;
  }
  else {
    puRam000000011d465278[4] =
         puRam000000011d465278[4] & 0xfc | puRam000000011d465278[4] & 1 | (uint1)((uStack_18 & 1) << 1);
    puVar8[5] = puVar8[5] & 0xfc | uStack_18 >> 1 & 1 | (uint1)((uStack_18 >> 2 & 1) << 1);
    puVar8[0xc] = puVar8[0xc] & 0xc0 | puVar8[0xc] & 8 | uStack_18 >> 3 & 7 | (uStack_18 >> 6) << 4;
    puVar8[0x14] = puVar8[0x14] & 0x80 |
                   uStack_17 & 1 | (uint1)((uVar1 >> 2 & 3) << 2) | (uint1)((uVar1 >> 4 & 1) << 4) | (uVar1 >> 5) << 5
    ;
    puVar8[0x15] = puVar8[0x15] & 0xfd;
    puVar8[0x16] = puVar8[0x16] & 0xf0 | 1;
    *(uint2 *)(puVar8 + 0x1c) = *(uint2 *)(puVar8 + 0x1c) & 0xc000 | xStack_14 & 0x3fff;
    puVar8[0x24] = puVar8[0x24] & 0xc0 |
                   puVar8[0x24] & 0xe | xStack_14._1_1_ >> 6 & 1 | (xStack_14._1_1_ >> 7) << 4 |
                   (uint1)((uStack_12 & 1) << 5);
    puVar8[0x25] = puVar8[0x25] & 0xfc;
    *(uint2 *)(puVar8 + 0x30) = *(uint2 *)(puVar8 + 0x30) & 0xc000 | uVar16;
    *(uint2 *)(puVar8 + 0x32) = *(uint2 *)(puVar8 + 0x32) & 0xc000 | 1;
    *(uint2 *)(puVar8 + 0x34) = *(uint2 *)(puVar8 + 0x34) & 0xc000 | 1;
    *(uint2 *)(puVar8 + 0x36) = *(uint2 *)(puVar8 + 0x36) & 0xc000 | 1;
    puVar8[0x40] = 0;
    puVar8[0x41] = 0;
    puVar8[0x42] = 0xe0;
    puVar8[0x43] = 0xf;
    *(xunknown4 *)(puVar8 + 0x44) = xVar18;
  }
  uStack_17 = uVar1;
  iVar9 = func_0x00011db03bf0(puRam000000011d465278);
  if (iVar9 == 0x1000000) {
    return 0;
  }
  if ((((*puRam000000011d465208 & 1) != 0) && ((*(uint2 *)*pxRam000000011d465210 >> 2 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    (*pcVar10)(xRam000000011d465280,0x965,xRam000000011d465228,xRam000000011d465220,0x965,xRam000000011d465218,
               (int8)*(int2 *)(iRam000000011d465238 + iVar19 * 0x2d0 + 4),iVar9);
  }
  pcVar11 = (char *)func_0x00011d418e50(iVar6,1);
  if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
    func_0x00011db383d0(pcVar11,0x20,xRam000000011d465288);
    iVar20 = func_0x00011d418e50(iVar6,0);
    if (iVar20 != 0) {
      func_0x00011db383d0(iVar20,0x20,xRam000000011d465268,xRam000000011d465260,0x966);
    }
  }
  pcVar11 = (char *)func_0x00011d418e50(iVar6,2);
  if ((pcVar11 == (char *)0x0) || (*pcVar11 != '\0')) {
    return 2;
  }
  xVar14 = xRam000000011d465290;
code_r0x00011d465054:
  func_0x00011db383d0(pcVar11,0x20,xVar14,iVar9);
  return 2;
}
