
void F_325E90(int4 param_1,uint4 param_2,xunknown1 param_3,int4 param_4)

{
  xunknown4 xVar1;
  uint2 uVar2;
  int4 iVar3;
  int4 iVar4;
  uint1 uVar5;
  xunknown1 *pxVar6;
  xunknown1 *pxVar7;
  char *pcVar8;
  int8 iVar9;
  bool bVar10;
  xunknown1 xVar11;
  char cVar12;
  char cVar13;
  int4 iVar14;
  uint4 uVar15;
  uint4 uVar16;
  int4 iVar17;
  int4 *piVar18;
  int4 *piVar19;
  uint2 uVar20;
  xunknown2 xVar21;
  int8 iVar22;
  float8 *pfVar23;
  int4 iVar24;
  int8 iVar25;
  uint1 uVar26;
  uint4 *puVar27;
  uint8 uVar28;
  int2 iVar29;
  int4 iVar30;
  uint1 uVar31;
  int4 iVar32;
  int4 iVar33;
  xunknown2 xVar34;
  int4 iVar35;
  float8 fVar36;
  float8 fVar37;
  xunknown1 xStack_e;
  xunknown1 xStack_d;
  uint2 uStack_c;
  uint2 uStack_a;
  float8 fStack_8;
  
  func_0x00011cdc09d0();
  iVar25 = iRam000000011cd5cc68;
  **(uint1 **)(iRam000000011cd5cc68 + 0x7f8) = **(uint1 **)(iRam000000011cd5cc68 + 0x7f8) & 0xfb;
  **(uint1 **)(iVar25 + 0x7f8) = **(uint1 **)(iVar25 + 0x7f8) & 0xfd;
  iVar22 = iRam000000011cd5cc70;
  *(xunknown1 *)(iRam000000011cd5cc70 + 0xd) = 0;
  *(xunknown4 *)(iVar22 + 0x14) = *(xunknown4 *)(iVar22 + 0x10);
  uVar26 = *(uint1 *)(iVar22 + 5);
  if (uVar26 == 0) {
    xVar11 = 1;
    if (param_4 != 1) {
      xVar11 = 0xff;
    }
    *(xunknown1 *)(iVar25 + 0x57a) = xVar11;
code_r0x00011cd5bf24:
    cVar13 = '\x01';
code_r0x00011cd5bf28:
    *(char *)(iRam000000011cd5cc70 + 5) = cVar13;
  }
  else {
    xVar11 = 1;
    if ((int4)(param_1 - (uint4)*(uint2 *)(iVar25 + 10)) <= *piRam000000011cd5cc78) {
      xVar11 = 0xff;
    }
    *(xunknown1 *)(iVar25 + 0x57a) = xVar11;
    if ((uint4)*(uint2 *)(iRam000000011cd5ccc0 + 0x5938) < param_2 - *puRam000000011cd5cc80) {
      **(uint1 **)(iVar25 + 0x7f8) = **(uint1 **)(iVar25 + 0x7f8) | 4;
      goto code_r0x00011cd5bf24;
    }
    if (uVar26 < 10) {
      cVar13 = uVar26 + 1;
      goto code_r0x00011cd5bf28;
    }
  }
  pcVar8 = pcRam000000011cd5cca8;
  pfVar23 = pfRam000000011cd5cca0;
  pxVar7 = pxRam000000011cd5cc98;
  piVar18 = piRam000000011cd5cc90;
  pxVar6 = pxRam000000011cd5cc88;
  puVar27 = puRam000000011cd5cc80;
  piVar19 = piRam000000011cd5cc78;
  iVar22 = 9;
  iVar25 = 8;
  do {
    piVar19[iVar22] = piVar19[iVar25];
    puVar27[iVar22] = puVar27[iVar25];
    pxVar6[iVar22] = pxVar6[iVar25];
    piVar18[iVar22] = piVar18[iVar25];
    pxVar7[iVar22] = pxVar7[iVar25];
    pfVar23[iVar22] = pfVar23[iVar25];
    pcVar8[iVar22] = pcVar8[iVar25];
    iVar22 = iVar22 + -1;
    bVar10 = iVar25 != 0;
    iVar25 = iVar25 + -1;
  } while (bVar10);
  *pxVar6 = param_3;
  *pxVar7 = 1;
  *piVar18 = param_4;
  *puVar27 = param_2;
  *piVar19 = param_1;
  iVar14 = func_0x00011d1ce9e0(1);
  piVar19 = piRam000000011cd5ccb0;
  fVar37 = 1.0;
  if (0 < param_1 - iVar14) {
    fVar37 = 1.0 / (float8)(param_1 - iVar14);
  }
  pfVar23 = pfRam000000011cd5ccb8 + 7;
  *pfRam000000011cd5cca0 = fVar37;
  piVar18 = piVar19 + 7;
  do {
    fVar37 = *pfVar23;
    piVar18[1] = *piVar18;
    piVar18 = piVar18 + -1;
    pfVar23[1] = fVar37;
    pfVar23 = pfVar23 + -1;
  } while (piVar18 != piVar19 + -1);
  iVar29 = *(int2 *)(iRam000000011cd5ccc0 + 0x5da0);
  uVar15 = func_0x00011cd89bd0();
  uVar26 = *(uint1 *)(iRam000000011cd5cc70 + 5);
  if (uVar26 < 2) {
    *piRam000000011cd5ccb0 = 0;
    *pfRam000000011cd5ccb8 = 0.0;
    uVar16 = *puRam000000011cd5cc80;
  }
  else {
    uVar16 = puRam000000011cd5cc80[1];
    if (uVar16 == *puRam000000011cd5cc80) {
      *piRam000000011cd5ccb0 = 0;
      *pfRam000000011cd5ccb8 = 0.0;
    }
    else {
      iVar24 = (int4)iVar29 * (uVar15 & 0xffff);
      iVar33 = uVar16 - *puRam000000011cd5cc80;
      iVar14 = *piRam000000011cd5cc78;
      iVar17 = 0;
      if (iVar33 != 0) {
        iVar17 = ((piRam000000011cd5cc78[1] - iVar14) * 1000) / iVar33;
      }
      *piRam000000011cd5ccb0 = iVar17;
      iVar17 = func_0x00011d1ce9e0(1);
      if ((iVar14 - iVar17 < iVar24) ||
         (iVar14 = piRam000000011cd5cc78[1], iVar17 = func_0x00011d1ce9e0(1), iVar14 - iVar17 < iVar24)) {
        *pfRam000000011cd5ccb8 = 0.0;
        uVar26 = *(uint1 *)(iRam000000011cd5cc70 + 5);
        uVar16 = *puRam000000011cd5cc80;
      }
      else {
        uVar16 = *puRam000000011cd5cc80;
        uVar26 = *(uint1 *)(iRam000000011cd5cc70 + 5);
        *pfRam000000011cd5ccb8 =
             ((pfRam000000011cd5cca0[1] - *pfRam000000011cd5cca0) * 1000.0) /
             ((float8)puRam000000011cd5cc80[1] - (float8)uVar16);
      }
    }
  }
  piVar19 = piRam000000011cd5ccc8 + 6;
  pfVar23 = pfRam000000011cd5ccd0 + 6;
  piVar18 = piRam000000011cd5ccc8 + -1;
  do {
    fVar37 = *pfVar23;
    piVar19[1] = *piVar19;
    piVar19 = piVar19 + -1;
    pfVar23[1] = fVar37;
    pfVar23 = pfVar23 + -1;
  } while (piVar18 != piVar19);
  if (uVar26 < 3) {
    xVar11 = *pxRam000000011cd5cc88;
    *piRam000000011cd5ccc8 = 0;
    *pfRam000000011cd5ccd0 = 0.0;
    iVar25 = iRam000000011cd5cc70;
    *(xunknown1 *)(iRam000000011cd5cc70 + 0xc) = xVar11;
    *(uint4 *)(iVar25 + 8) = uVar16;
code_r0x00011cd5c0f8:
    xStack_d = 0;
    xStack_e = 0;
    if (uVar26 != 3) {
      *pcRam000000011cd5cca8 = '\x04';
      iVar25 = iRam000000011cd5ccd8;
      *(xunknown1 *)(iRam000000011cd5ccd8 + 0x102e) = 0;
      *(xunknown1 *)(iVar25 + 0x102f) = 0;
      goto code_r0x00011cd5c124;
    }
    cVar13 = func_0x00011cd59d80(param_1,1,&xStack_e);
    *pcRam000000011cd5cca8 = cVar13;
code_r0x00011cd5c4f4:
    iVar25 = iRam000000011cd5ccd8;
    *(xunknown1 *)(iRam000000011cd5ccd8 + 0x102e) = xStack_e;
    *(xunknown1 *)(iVar25 + 0x102f) = xStack_d;
    if (cVar13 != '\0') goto code_r0x00011cd5c124;
    **(uint1 **)(iRam000000011cd5cc68 + 0x7f8) = **(uint1 **)(iRam000000011cd5cc68 + 0x7f8) | 2;
    *(xunknown1 *)(iRam000000011cd5cc70 + 0xd) = 1;
    cVar13 = *pcRam000000011cd5cce0;
    iVar14 = *(int4 *)(iRam000000011cd5cc68 + 0x6f0);
    if (cVar13 != '\x05') goto code_r0x00011cd5c140;
code_r0x00011cd5c548:
    if (iVar14 == 2) {
      iVar14 = 6;
      uVar26 = 4;
code_r0x00011cd5cb0c:
      func_0x00011cdc0330(&uStack_c,&uStack_a,&fStack_8);
    }
    else {
      cVar12 = *(char *)(iRam000000011cd5cce8 + 0x24b);
      iVar14 = 6;
      uVar26 = 4;
      if (cVar12 == '\0') {
code_r0x00011cd5c5d8:
        uStack_c = *(uint2 *)(iRam000000011cd5ccc0 + 0x595a);
        uStack_a = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da2);
        uVar20 = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da8);
      }
      else {
code_r0x00011cd5c56c:
        if (cVar12 == '\x02') {
          uStack_c = *(uint2 *)(iRam000000011cd5ccc0 + 0x595e);
          uStack_a = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da6);
          uVar20 = *(uint2 *)(iRam000000011cd5ccc0 + 0x5dac);
        }
        else {
          uStack_c = *(uint2 *)(iRam000000011cd5ccc0 + 0x595c);
          uStack_a = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da4);
          uVar20 = *(uint2 *)(iRam000000011cd5ccc0 + 0x5daa);
        }
      }
      fStack_8 = (float8)uVar20 / 100.0;
    }
  }
  else {
    uVar15 = puRam000000011cd5cc80[1];
    if (uVar15 == uVar16) {
      *piRam000000011cd5ccc8 = 0;
      *pfRam000000011cd5ccd0 = 0.0;
    }
    else {
      iVar24 = piRam000000011cd5ccb0[1];
      iVar14 = *piRam000000011cd5ccb0 - iVar24;
      if (-1 < iVar24) {
        iVar14 = iVar24 - *piRam000000011cd5ccb0;
      }
      iVar24 = 0;
      if (uVar15 - uVar16 != 0) {
        iVar24 = (iVar14 * 1000) / (int4)(uVar15 - uVar16);
      }
      *piRam000000011cd5ccc8 = iVar24;
      *pfRam000000011cd5ccd0 =
           ((pfRam000000011cd5ccb8[1] - *pfRam000000011cd5ccb8) * 1000.0) / ((float8)uVar15 - (float8)uVar16);
    }
    iVar25 = iRam000000011cd5cc70;
    *(xunknown1 *)(iRam000000011cd5cc70 + 0xc) = *pxRam000000011cd5cc88;
    xStack_e = 0;
    xStack_d = 0;
    *(uint4 *)(iVar25 + 8) = uVar16;
    if (uVar26 < 4) goto code_r0x00011cd5c0f8;
    cVar13 = func_0x00011cd59d80(param_1,1,&xStack_e);
    cVar12 = func_0x00011cd59d80(param_1,2,&xStack_d);
    pcVar8 = pcRam000000011cd5cca8;
    if (cVar13 != '\x04') {
      if (cVar12 == '\x04') {
        cVar13 = pcRam000000011cd5cca8[2];
        *pcRam000000011cd5cca8 = cVar13;
        pcVar8[1] = '\0';
      }
      else {
        *pcRam000000011cd5cca8 = cVar13;
      }
      goto code_r0x00011cd5c4f4;
    }
    *pcRam000000011cd5cca8 = '\x04';
    iVar25 = iRam000000011cd5ccd8;
    *(xunknown1 *)(iRam000000011cd5ccd8 + 0x102e) = xStack_e;
    *(xunknown1 *)(iVar25 + 0x102f) = xStack_d;
code_r0x00011cd5c124:
    cVar13 = *pcRam000000011cd5cce0;
    iVar14 = *(int4 *)(iRam000000011cd5cc68 + 0x6f0);
    if (cVar13 == '\x05') goto code_r0x00011cd5c548;
code_r0x00011cd5c140:
    if (iVar14 == 2) {
      iVar14 = 10;
      uVar26 = 3;
      goto code_r0x00011cd5cb0c;
    }
    cVar12 = *(char *)(iRam000000011cd5cce8 + 0x24b);
    if (1 < (uint1)(cVar13 - 0xeU)) {
      iVar14 = 10;
      uVar26 = 3;
      if (cVar12 != '\0') goto code_r0x00011cd5c56c;
      goto code_r0x00011cd5c5d8;
    }
    if (cVar12 == '\0') {
      uStack_c = *(uint2 *)(iRam000000011cd5ccc0 + 0x5d56);
      uStack_a = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da2);
      uVar20 = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da8);
    }
    else if (cVar12 == '\x02') {
      uStack_c = *(uint2 *)(iRam000000011cd5ccc0 + 0x5d5a);
      uStack_a = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da6);
      uVar20 = *(uint2 *)(iRam000000011cd5ccc0 + 0x5dac);
    }
    else {
      uStack_c = *(uint2 *)(iRam000000011cd5ccc0 + 0x5d58);
      uStack_a = *(uint2 *)(iRam000000011cd5ccc0 + 0x5da4);
      uVar20 = *(uint2 *)(iRam000000011cd5ccc0 + 0x5daa);
    }
    fStack_8 = (float8)uVar20 / 100.0;
    iVar14 = 10;
    uVar26 = 3;
  }
  iVar22 = iRam000000011cd5ccd8;
  iVar25 = iRam000000011cd5ccc0;
  *(xunknown1 *)(iRam000000011cd5ccd8 + 0x106e) = 1;
  *(xunknown1 *)(iVar22 + 0x106f) = 0;
  *(char *)(iVar22 + 0x106c) = (char)uStack_c;
  *(char *)(iVar22 + 0x106d) = (char)(uStack_c >> 8);
  uVar20 = *(uint2 *)(iVar25 + 0x5954);
  uVar15 = func_0x00011cd89bd0();
  uVar2 = *(uint2 *)(iVar25 + 0x5956);
  uVar16 = func_0x00011cd89bd0();
  iVar17 = (uVar16 & 0xffff) * (uint4)uVar2;
  iVar24 = (uint4)uVar20 * (uVar15 & 0xffff);
  if (*(int4 *)(iRam000000011cd5cc68 + 0x6f0) == 2) {
    iVar24 = iVar17;
  }
  func_0x00011cd89bd0();
  uVar20 = *(uint2 *)(iVar25 + 0x5926);
  uVar15 = func_0x00011cd89bd0();
  iVar22 = iRam000000011cd5ccf8;
  iVar25 = iRam000000011cd5cc70;
  uVar31 = *(uint1 *)(iRam000000011cd5cc70 + 5);
  if (uVar31 < uVar26) {
    xVar34 = 0;
    iVar33 = 0;
    *(xunknown4 *)(iRam000000011cd5cc70 + 0x10) = 0;
    *(xunknown4 *)(iVar25 + 0x18) = 0;
    *(xunknown1 *)(iVar22 + 0x28) = 0;
    *(xunknown1 *)(iVar22 + 0x29) = 0;
    *(xunknown1 *)(iVar22 + 0x2c) = 0;
    *(xunknown1 *)(iVar22 + 0x2d) = 0;
code_r0x00011cd5c268:
    iVar25 = iRam000000011cd5cc70;
    *(xunknown8 *)(iRam000000011cd5cc70 + 0x20) = 0;
    *(xunknown8 *)(iVar25 + 0x28) = 0;
  }
  else {
    uVar28 = (uint8)(uVar31 - 2);
    iVar22 = 1;
    uVar16 = 0;
    iVar33 = 0;
    iVar35 = 0;
    iVar30 = 0;
    iVar32 = 0;
    do {
      if (param_2 - puRam000000011cd5cc80[iVar22] <= (uint4)uStack_c) {
        if ((((int4)iVar22 < iVar14) && (pxRam000000011cd5cc98[iVar22 + -1] != '\0')) &&
           (pxRam000000011cd5cc98[iVar22] != '\0')) {
          iVar4 = puRam000000011cd5cc80[iVar22] - puRam000000011cd5cc80[iVar22 + -1];
          iVar3 = 0;
          if (iVar4 != 0) {
            iVar3 = ((piRam000000011cd5cc78[iVar22] - piRam000000011cd5cc78[iVar22 + -1]) * 1000) / iVar4;
          }
          iVar4 = -iVar3;
          if (-1 < iVar3) {
            iVar4 = iVar3;
          }
          if (iVar4 < iVar24) {
            iVar32 = iVar32 + iVar3;
            iVar30 = iVar30 + iVar3;
            uVar16 = uVar16 + 1 & 0xff;
          }
          else if (iVar4 < iVar17) {
            iVar4 = iVar24;
            if (iVar3 < 0) {
              iVar4 = -iVar24;
            }
            iVar32 = iVar32 + iVar4;
            iVar30 = iVar30 + iVar3;
            uVar16 = uVar16 + 1 & 0xff;
          }
          if ((int4)iVar22 + -1 < (int4)(uVar31 - 2)) {
            iVar3 = piRam000000011cd5ccc8[iVar22 + -1];
            if (iVar35 < iVar3) {
              iVar35 = iVar3;
            }
            else if (iVar3 < iVar33) {
              iVar33 = iVar3;
            }
          }
        }
      }
      iVar22 = iVar22 + 1;
    } while (iVar22 != uVar28 + 2);
    if (uVar16 == 0) {
      iVar32 = 0;
      iVar24 = 0;
    }
    else {
      iVar24 = 0;
      if (uVar16 != 0) {
        iVar24 = iVar32 / (int4)uVar16;
      }
      iVar32 = 0;
      if (uVar16 != 0) {
        iVar32 = iVar30 / (int4)uVar16;
      }
    }
    if (0xffff < iVar35) {
      iVar35 = 0xffff;
    }
    xVar34 = (xunknown2)iVar35;
    *(int4 *)(iRam000000011cd5cc70 + 0x10) = iVar24;
    *(int4 *)(iVar25 + 0x18) = iVar32;
    iVar9 = iRam000000011cd5ccd8;
    iVar22 = iRam000000011cd5cc68;
    if ((((*(int4 *)(iRam000000011cd5cc68 + 0x6f0) == 2) && (*(char *)(iRam000000011cd5ccf0 + 0xcd5) != '\0')) &&
        ((*(char *)(iRam000000011cd5cce8 + 0x24b) != '\0' &&
         ((0 < *piRam000000011cd5ccb0 && (0 < piRam000000011cd5ccb0[1])))))) &&
       (*piRam000000011cd5ccc8 < (int4)-((uVar15 & 0xffff) * (uint4)uVar20))) {
      *(xunknown1 *)(iVar25 + 5) = 0;
      *(xunknown1 *)(iVar25 + 0xd) = 0;
      *(xunknown8 *)(iVar25 + 0x20) = 0;
      *(xunknown8 *)(iVar25 + 0x28) = 0;
      *(xunknown1 *)(iVar22 + 0x57a) = 1;
      iVar22 = iRam000000011cd5ccd8;
      *(xunknown8 *)(iVar25 + 0x10) = 0;
      *(xunknown4 *)(iVar25 + 0x18) = 0;
      *(xunknown1 *)(iVar22 + 0xf3e) = 0;
      *(xunknown1 *)(iVar22 + 0xf3f) = 0;
      *(xunknown1 *)(iVar22 + 0xf3c) = 0;
      *(xunknown1 *)(iVar22 + 0xf3d) = 0;
      func_0x00011cdc09f0();
      uVar31 = *(uint1 *)(iRam000000011cd5cc70 + 5);
      *(xunknown1 *)(iVar22 + 0x1028) = 0;
      *(xunknown1 *)(iVar22 + 0x1029) = 0;
      *(xunknown1 *)(iVar22 + 0x102c) = 0;
      *(xunknown1 *)(iVar22 + 0x102d) = 0;
      if (uVar31 < uVar26) goto code_r0x00011cd5c268;
      uVar28 = (uint8)(uVar31 - 2);
    }
    else {
      *(xunknown1 *)(iRam000000011cd5ccd8 + 0x1028) = 0;
      *(xunknown1 *)(iVar9 + 0x1029) = 0;
      *(xunknown1 *)(iVar9 + 0x102c) = 0;
      *(xunknown1 *)(iVar9 + 0x102d) = 0;
    }
    puVar27 = puRam000000011cd5cc80;
    iVar22 = 1;
    iVar25 = 0;
    bVar10 = false;
    fVar37 = 0.0;
    uVar26 = 0;
    uVar20 = 0;
    do {
      iVar9 = iRam000000011cd5ccd8;
      if ((param_2 - puVar27[iVar22] <= (uint4)uStack_a) && ((int4)iVar22 < iVar14)) {
        iVar32 = piRam000000011cd5ccb0[iVar25];
        iVar24 = -iVar32;
        if (-1 < iVar32) {
          iVar24 = iVar32;
        }
        if (iVar24 < iVar17) {
          fVar37 = fVar37 + (float8)(uint1)pcRam000000011cd5cca8[iVar25] * pfRam000000011cd5ccb8[iVar25];
          uVar26 = pcRam000000011cd5cca8[iVar25] + uVar26;
          uVar20 = uVar20 + 1 & 0xff;
        }
        else {
          bVar10 = true;
        }
        if ((int4)iVar25 != 8) {
          uVar15 = (int4)iVar25 * 2;
          if ((uint1)pcRam000000011cd5cca8[iVar25] == 4) {
            iVar24 = (uint4)*(uint2 *)(iRam000000011cd5ccd8 + 0x102c) + (3 << (uint8)(uVar15 & 0x1f));
            *(char *)(iRam000000011cd5ccd8 + 0x102c) = (char)iVar24;
            *(char *)(iVar9 + 0x102d) = (char)((uint4)iVar24 >> 8);
          }
          else {
            iVar24 = (uint4)*(uint2 *)(iRam000000011cd5ccd8 + 0x102c) +
                     ((uint4)(uint1)pcRam000000011cd5cca8[iVar25] << (uint8)(uVar15 & 0x1f));
            *(char *)(iRam000000011cd5ccd8 + 0x102c) = (char)iVar24;
            *(char *)(iVar9 + 0x102d) = (char)((uint4)iVar24 >> 8);
          }
        }
      }
      iVar25 = iVar25 + 1;
      iVar22 = iVar22 + 1;
    } while (iVar22 != uVar28 + 2);
    fVar36 = 0.0;
    if (uVar26 != 0) {
      fVar36 = fVar37 / (float8)uVar26;
    }
    iVar29 = uVar20 * 0x100;
    *(float8 *)(iRam000000011cd5cc70 + 0x20) = fVar36;
    fVar37 = 0.0;
    if (!bVar10) {
      iVar25 = 0;
      fVar37 = 0.0;
      uVar20 = 0;
      puVar27 = puRam000000011cd5cc80 + 2;
      uVar26 = 0;
      do {
        if ((param_2 - *puVar27 <= (uint4)uStack_a) && ((int4)iVar25 + 2 < iVar14)) {
          uVar5 = pcRam000000011cd5cca8[iVar25 + 1];
          if ((uint1)pcRam000000011cd5cca8[iVar25] < (uint1)pcRam000000011cd5cca8[iVar25 + 1]) {
            uVar5 = pcRam000000011cd5cca8[iVar25];
          }
          fVar37 = fVar37 + (float8)uVar5 * pfRam000000011cd5ccd0[iVar25];
          uVar26 = uVar26 + uVar5;
          uVar20 = uVar20 + 1 & 0xff;
        }
        iVar25 = iVar25 + 1;
        puVar27 = puVar27 + 1;
      } while ((int4)iVar25 < (int4)uVar28);
      iVar29 = iVar29 + uVar20;
      if (uVar26 == 0) {
        fVar37 = 0.0;
      }
      else {
        fVar37 = (fVar37 / (float8)uVar26) * fStack_8;
      }
    }
    *(float8 *)(iRam000000011cd5cc70 + 0x28) = fVar37;
    iVar25 = iRam000000011cd5ccd8;
    *(char *)(iRam000000011cd5ccd8 + 0x1028) = (char)iVar29;
    *(char *)(iVar25 + 0x1029) = (char)((uint2)iVar29 >> 8);
    if ((uVar31 == 3) && ((0.0 < *pfRam000000011cd5ccb8 || (0.0 < pfRam000000011cd5ccb8[1])))) {
      *(xunknown1 *)(iRam000000011cd5cc70 + 0xd) = 1;
    }
  }
  iVar25 = iRam000000011cd5ccd8;
  xVar21 = 0x8000;
  if ((-0x8000 < param_1) && (xVar21 = (xunknown2)param_1, 0x7ffe < param_1)) {
    xVar21 = 0x7fff;
  }
  *(char *)(iRam000000011cd5ccd8 + 0x1024) = (char)xVar21;
  *(char *)(iVar25 + 0x1025) = (char)((uint2)xVar21 >> 8);
  *(char *)(iVar25 + 0x1026) = (char)param_2;
  *(char *)(iVar25 + 0x1027) = (char)(param_2 >> 8);
  iVar22 = iRam000000011cd5cc70;
  xVar1 = *(xunknown4 *)(iRam000000011cd5cc70 + 0x10);
  *(char *)(iVar25 + 0xf3e) = (char)xVar1;
  *(char *)(iVar25 + 0xf3f) = (char)((uint4)xVar1 >> 8);
  xVar1 = *(xunknown4 *)(iVar22 + 0x18);
  *(char *)(iVar25 + 0xf3c) = (char)xVar1;
  *(char *)(iVar25 + 0xf3d) = (char)((uint4)xVar1 >> 8);
  *(char *)(iVar25 + 0x103c) = (char)xVar34;
  *(char *)(iVar25 + 0x103d) = (char)((uint2)xVar34 >> 8);
  if (iVar33 < -0xffff) {
    *(xunknown1 *)(iVar25 + 0x103a) = 0xff;
    *(xunknown1 *)(iVar25 + 0x103b) = 0xff;
    return;
  }
  iVar29 = -(int2)iVar33;
  if (iVar33 == 0) {
    iVar29 = 0;
  }
  *(char *)(iVar25 + 0x103a) = (char)iVar29;
  *(char *)(iVar25 + 0x103b) = (char)((uint2)iVar29 >> 8);
  return;
}
