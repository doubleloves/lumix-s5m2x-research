
void F_499E60(void)

{
  bool bVar1;
  xunknown4 *pxVar2;
  xunknown8 *pxVar3;
  int8 iVar4;
  uint4 uVar5;
  xunknown4 xVar6;
  int4 iVar7;
  int4 iVar8;
  uint1 uVar9;
  uint2 uVar10;
  uint2 uVar11;
  int4 iVar12;
  int4 iVar13;
  int4 iVar14;
  int4 iVar15;
  int4 iVar16;
  uint4 uVar17;
  bool bVar18;
  int4 *piVar19;
  char *pcVar20;
  bool bVar21;
  char cVar22;
  int2 iVar23;
  xunknown2 xVar24;
  int4 iVar25;
  uint4 uVar26;
  uint4 *puVar27;
  int8 iVar28;
  xunknown8 xVar29;
  int8 iVar30;
  int8 iVar31;
  uint1 uVar32;
  char cVar33;
  int2 iVar34;
  uint4 uVar35;
  int2 iVar36;
  uint4 uVar37;
  uint4 uVar38;
  uint4 uVar39;
  int2 iVar40;
  uint2 *puVar41;
  uint4 uVar42;
  uint4 uVar43;
  uint4 uVar44;
  int4 iVar45;
  uint2 uVar46;
  uint2 uVar47;
  xunknown1 axStack_20 [12];
  uint2 uStack_14;
  uint2 uStack_12;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  iVar30 = iRam000000011ced1648;
  if (*(int8 *)(iRam000000011ced1648 + 0x17f8) == 0) {
    return;
  }
  if (*(int8 *)(iRam000000011ced1648 + 0x1800) == 0) {
    return;
  }
  cVar22 = func_0x00011d36d010();
  if (((cVar22 == '\0') ||
      (((cVar22 = func_0x00011d370970(), cVar22 == '\0' && (cVar22 = func_0x00011cda7a80(), cVar22 == '\0')) &&
       (*(int4 *)(iVar30 + 0x9ec) != 0)))) ||
     ((((uint1)(*(char *)(iRam000000011ced1650 + 0x1d4) - 1U) < 2 &&
       ((*(int4 *)(iRam000000011ced1648 + 0xca8) == 5 || ((uint1)(*(char *)(iRam000000011ced1650 + 0xcc) - 5U) < 2))))
      || (cVar22 = func_0x00011d272180(xRam000000011ced1658), cVar22 != '\0')))) {
    iVar30 = iRam000000011ced1648;
    *(uint1 *)(iRam000000011ced1648 + 0x2ea8) = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0xf7;
    cVar22 = *(char *)(iVar30 + 0x2ecd);
code_r0x00011cecfeb0:
    if (cVar22 == '\x04') goto code_r0x00011ced0660;
code_r0x00011cecfeb8:
    iVar23 = 0;
  }
  else {
    cVar22 = *(char *)(iRam000000011ced1648 + 0x2ecd);
    if (*(char *)(iRam000000011ced1648 + 0x2f31) == '\x01') {
      *(uint1 *)(iRam000000011ced1648 + 0x2ea8) = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0xf7;
      goto code_r0x00011cecfeb0;
    }
    if (cVar22 != '\x04') goto code_r0x00011cecfeb8;
    if (*(char *)(iRam000000011ced1650 + 0xb0) == '\t') {
      *(uint1 *)(iRam000000011ced1648 + 0x2ea8) = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) | 8;
    }
code_r0x00011ced0660:
    iVar23 = *(int2 *)(iRam000000011ced1648 + 0x2ece) + 1;
  }
  iVar30 = iRam000000011ced1648;
  *(int2 *)(iRam000000011ced1648 + 0x2ece) = iVar23;
  iVar28 = iRam000000011ced1648;
  uVar32 = 0;
  iVar31 = *(int8 *)(iVar30 + 0x1800);
  if ((*(int4 *)(iVar31 + 4) != *piRam000000011ced1660) &&
     (uVar32 = 1, *(uint2 *)(iVar31 + 0x26) != (uint2)*(uint1 *)(iVar30 + 0x2f22))) {
    uVar32 = *(uint1 *)(iVar31 + 0x28);
  }
  *(uint1 *)(iRam000000011ced1648 + 0x2ea8) =
       *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0xc0 |
       *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0x1f | (uVar32 & 1) << 5;
  piVar19 = piRam000000011ced1660;
  cVar22 = *(char *)(iVar31 + 0x24);
  iVar25 = *(int4 *)(iVar31 + 4);
  *(char *)(iVar28 + 0x2f20) = cVar22;
  *piVar19 = iVar25;
  bVar21 = false;
  if (cVar22 != '\0') {
    iVar23 = func_0x00011cecfd50();
    bVar21 = false;
    if (iVar23 != -1) {
      if (*pcRam000000011ced1668 == '\0') {
        iVar25 = func_0x00011d1fd610();
        *piRam000000011ced1670 = iVar25;
        bVar21 = false;
      }
      else {
        iVar25 = func_0x00011d1fd610();
        bVar21 = 3000 < (uint4)(iVar25 - *piRam000000011ced1670);
      }
    }
  }
  iVar28 = iRam000000011ced1680;
  iVar30 = iRam000000011ced1648;
  cVar22 = *(char *)(iRam000000011ced1648 + 0x2f30);
  if ((cVar22 == '\x01') || (cVar33 = *(char *)(iRam000000011ced1648 + 0x2f22), cVar33 == '\x01')) {
    cVar33 = *(char *)(iRam000000011ced1650 + 0xb0);
    if ((cVar33 != '\t') ||
       ((((*(char *)(iRam000000011ced1650 + 0xcc) == '\x03' ||
          (*(char *)(iRam000000011ced1648 + 0x27c0) != '\0' || cVar22 == '\0')) ||
         ((cVar22 == '\x01' & (*puRam000000011ced1678 ^ 1)) != 0)) || (bVar21)))) {
      *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 0;
      uVar32 = 1;
code_r0x00011cecffa4:
      if (uVar32 != 0 && cVar33 == '\t') {
        *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 1;
      }
      iVar30 = iRam000000011ced1648;
      *(xunknown1 *)(iRam000000011ced1648 + 0x2f22) = 0;
      if (*(int2 *)(iVar30 + 0x2f30) != 0x101) goto code_r0x00011cecffc8;
      *(xunknown1 *)(iVar30 + 0x2f22) = 1;
      *(xunknown1 *)(iVar30 + 0x2ecd) = 2;
      goto code_r0x00011ced01d0;
    }
    uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ecd);
    if (uVar32 == 2) {
      *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 3;
      uVar32 = *(uint1 *)(iVar30 + 0x2ea8) & 0x20;
code_r0x00011ced0748:
      *(xunknown1 *)(iRam000000011ced1648 + 0x2ecc) = 2;
      if (uVar32 != 0) {
code_r0x00011ced0764:
        iVar30 = iRam000000011ced1648;
        *(uint1 *)(iRam000000011ced1648 + 0x2ea9) = *(uint1 *)(iRam000000011ced1648 + 0x2ea9) | 2;
        iVar28 = iRam000000011ced1648;
        bVar21 = false;
        if ((*(char *)(iRam000000011ced1650 + 0xb0) != '\t') && (bVar21 = false, *(char *)(iVar30 + 0x2f20) != '\0'))
        {
          bVar21 = *(char *)(iVar30 + 0x2f22) != '\x04';
        }
        *(bool *)(iRam000000011ced1648 + 0x2f21) = bVar21;
        iVar30 = iRam000000011ced1648;
        if (((*(int2 *)(iRam000000011ced16b8 + 0xb220) == 1) || (*(char *)(iVar28 + 0xcd5) != '\0')) ||
           ((*puRam000000011ced1678 == 0 && (*(char *)(iVar28 + 0x2f30) == '\x01')))) {
          iVar28 = *(int8 *)(iRam000000011ced1648 + 0x1800);
          *(xunknown4 *)(iRam000000011ced1648 + 0x2ef4) = *(xunknown4 *)(iVar28 + 0x14);
          *(xunknown4 *)(iVar30 + 0x2ef8) = *(xunknown4 *)(iVar28 + 0x18);
          *(xunknown4 *)(iVar30 + 0x2f04) = *(xunknown4 *)(iVar28 + 0x1c);
          *(xunknown4 *)(iVar30 + 0x2f08) = *(xunknown4 *)(iVar28 + 0x20);
          *(xunknown2 *)(iVar30 + 0x2efc) = *(xunknown2 *)(iVar28 + 0xc);
          *(xunknown2 *)(iVar30 + 0x2efe) = *(xunknown2 *)(iVar28 + 0xe);
          uVar46 = *(uint2 *)(iVar28 + 0x10);
          *(uint2 *)(iVar30 + 0x2f00) = uVar46;
          uVar47 = *(uint2 *)(iVar28 + 0x12);
          *(uint2 *)(iVar30 + 0x2f02) = uVar47;
          if (uVar46 < *(uint2 *)(iRam000000011ced16b8 + 0xb232)) {
            *(uint2 *)(iVar30 + 0x2f00) = *(uint2 *)(iRam000000011ced16b8 + 0xb232);
          }
          if (uVar47 < *(uint2 *)(iRam000000011ced16b8 + 0xb234)) {
            *(uint2 *)(iRam000000011ced1648 + 0x2f02) = *(uint2 *)(iRam000000011ced16b8 + 0xb234);
          }
        }
        else {
          iVar28 = *(int8 *)(iRam000000011ced1648 + 0x1800);
          uVar35 = *(uint4 *)(iVar28 + 0x14);
          if ((uVar35 == *puRam000000011ced16d0) && (*(uint4 *)(iVar28 + 0x18) == *puRam000000011ced16d8)) {
            uVar39 = *(uint4 *)(iRam000000011ced1648 + 0x2f18);
            uVar38 = *(uint4 *)(iRam000000011ced1648 + 0x2f1c);
          }
          else {
            *(xunknown2 *)(iRam000000011ced1648 + 0x2efc) = *(xunknown2 *)(iVar28 + 0xc);
            *(xunknown2 *)(iVar30 + 0x2efe) = *(xunknown2 *)(iVar28 + 0xe);
            uVar39 = (uint4)*(uint2 *)(iVar28 + 0xc);
            *(uint4 *)(iVar30 + 0x2f18) = (uint4)*(uint2 *)(iVar28 + 0xc);
            uVar38 = (uint4)*(uint2 *)(iVar28 + 0xe);
            *(uint4 *)(iVar30 + 0x2f1c) = (uint4)*(uint2 *)(iVar28 + 0xe);
            uVar35 = *(uint4 *)(iVar28 + 0x14);
          }
          iVar30 = iRam000000011ced1648;
          *(uint4 *)(iRam000000011ced1648 + 0x2ef4) = uVar35;
          *(xunknown4 *)(iVar30 + 0x2ef8) = *(xunknown4 *)(iVar28 + 0x18);
          *(xunknown4 *)(iVar30 + 0x2f04) = *(xunknown4 *)(iVar28 + 0x1c);
          *(xunknown4 *)(iVar30 + 0x2f08) = *(xunknown4 *)(iVar28 + 0x20);
          uVar46 = *(uint2 *)(iVar28 + 0xc);
          iVar45 = uVar38 - *(uint2 *)(iVar28 + 0xe);
          iVar25 = -iVar45;
          if (-1 < iVar45) {
            iVar25 = iVar45;
          }
          iVar13 = uVar39 - uVar46;
          iVar45 = -iVar13;
          if (-1 < iVar13) {
            iVar45 = iVar13;
          }
          if (iVar25 + iVar45 <
              (int4)((uint4)*(uint2 *)(iVar30 + 0x2f02) * (uint4)*(uint2 *)(iRam000000011ced16b8 + 0xb224) >> 7 &
                    0xffff)) {
            *(int2 *)(iVar30 + 0x2efc) = (int2)(uVar46 + uVar39 >> 1);
            *(int2 *)(iVar30 + 0x2efe) = (int2)(*(uint2 *)(iVar28 + 0xe) + uVar38 >> 1);
          }
          else {
            *(uint2 *)(iVar30 + 0x2efc) = uVar46;
            *(xunknown2 *)(iVar30 + 0x2efe) = *(xunknown2 *)(iVar28 + 0xe);
          }
          iVar30 = iRam000000011ced1648;
          *(uint4 *)(iRam000000011ced1648 + 0x2f18) = (uint4)*(uint2 *)(iVar28 + 0xc);
          *(uint4 *)(iVar30 + 0x2f1c) = (uint4)*(uint2 *)(iVar28 + 0xe);
          uVar46 = *(uint2 *)(iVar28 + 0x10);
          *(uint2 *)(iVar30 + 0x2f00) = uVar46;
          uVar47 = *(uint2 *)(iVar28 + 0x12);
          *(uint2 *)(iVar30 + 0x2f02) = uVar47;
          if (uVar46 < *(uint2 *)(iRam000000011ced16b8 + 0xb232)) {
            *(uint2 *)(iVar30 + 0x2f00) = *(uint2 *)(iRam000000011ced16b8 + 0xb232);
          }
          if (uVar47 < *(uint2 *)(iRam000000011ced16b8 + 0xb234)) {
            *(uint2 *)(iRam000000011ced1648 + 0x2f02) = *(uint2 *)(iRam000000011ced16b8 + 0xb234);
          }
        }
        xVar29 = func_0x00011ca370a4(axStack_20,iRam000000011ced1648 + 0x2ef4,0x20);
        if (uStack_14 < *(uint2 *)(iRam000000011ced16b8 + 0xb236)) {
          uStack_14 = *(uint2 *)(iRam000000011ced16b8 + 0xb236);
        }
        if (uStack_12 < *(uint2 *)(iRam000000011ced16b8 + 0xb238)) {
          uStack_12 = *(uint2 *)(iRam000000011ced16b8 + 0xb238);
        }
        func_0x00011ceec3d0(xVar29);
        iVar30 = iRam000000011ced1648;
        *(xunknown4 *)(iRam000000011ced1648 + 0x2f0c) = xStack_8;
        *(xunknown4 *)(iVar30 + 0x2f10) = xStack_4;
        iVar30 = *(int8 *)(iVar30 + 0x1800);
        uVar35 = *(uint4 *)(iVar30 + 0x18);
        *puRam000000011ced16d0 = *(uint4 *)(iVar30 + 0x14);
        *puRam000000011ced16d8 = uVar35;
      }
code_r0x00011ced0994:
      iVar30 = iRam000000011ced1648;
      if (*(char *)(iRam000000011ced1648 + 0x2ea9) < '\0') {
        *(xunknown1 *)(iRam000000011ced1648 + 0x2f24) = 1;
        if (*(int4 *)(iVar30 + 0x2e28) == 2) {
          *(xunknown2 *)(iVar30 + 0x2f26) = *(xunknown2 *)(iVar30 + 0x2e2c);
          *(xunknown2 *)(iVar30 + 0x2f28) = *(xunknown2 *)(iVar30 + 0x2e2e);
          *(uint2 *)(iVar30 + 0x2f2a) = *(uint2 *)(iVar30 + 0x2e30) >> 1;
          *(uint2 *)(iVar30 + 0x2f2c) = *(uint2 *)(iVar30 + 0x2e32) >> 1;
          uVar32 = *(uint1 *)(iVar30 + 0x2ecd);
          cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
        }
        else {
          *(xunknown8 *)(iVar30 + 0x2f26) = *(xunknown8 *)(iVar30 + 0x2e2c);
          uVar32 = *(uint1 *)(iVar30 + 0x2ecd);
          cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
        }
      }
      else {
        *(xunknown1 *)(iRam000000011ced1648 + 0x2f24) = 0;
        uVar32 = *(uint1 *)(iVar30 + 0x2ecd);
        cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
      }
      goto code_r0x00011ced09b4;
    }
    if (uVar32 < 2) {
      uVar32 = (uVar32 ^ 1) & 1;
      goto code_r0x00011cecffa4;
    }
    if (uVar32 == 3) {
      if ((*(uint1 *)(iRam000000011ced1648 + 0x2ea8) >> 5 & 1) == 0) {
        *(xunknown1 *)(iRam000000011ced1648 + 0x2ecc) = 2;
        goto code_r0x00011ced0994;
      }
      if (**(int2 **)(iRam000000011ced1648 + 0x1800) != 1) {
        *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 4;
        goto code_r0x00011ced0e04;
      }
      xVar24 = *(xunknown2 *)(iRam000000011ced1680 + 0xc3e);
      *(uint1 *)(iRam000000011ced1680 + 0xc3e) = (uint1)xVar24 | 1;
      *(char *)(iVar28 + 0xc3f) = (char)((uint2)xVar24 >> 8);
      iVar30 = iRam000000011ced1648;
      *(xunknown2 *)(iRam000000011ced1648 + 0x2ecc) = 0x100;
      *(xunknown1 *)(iVar30 + 0x2f21) = 0;
      *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) & 0xbb;
      uVar32 = 1;
    }
    else if (uVar32 == 4) {
      uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0x20;
      if (((*(uint1 *)(iRam000000011ced1648 + 0x2ea8) >> 5 & 1) == 0) ||
         (**(int2 **)(iRam000000011ced1648 + 0x1800) != 1)) {
        uVar9 = *(uint1 *)(iRam000000011ced1648 + 0x2408);
        if ((uint4)*puRam000000011ced1688 < (uint4)uVar9) {
          uVar46 = *(uint2 *)(iRam000000011ced1648 + 0x2efc);
          uVar47 = *(uint2 *)(iRam000000011ced1648 + 0x2f00);
          iVar25 = (uint4)uVar46 + (uint4)(uVar47 >> 1);
          uVar10 = *(uint2 *)(iRam000000011ced1648 + 0x2efe);
          uVar11 = *(uint2 *)(iRam000000011ced1648 + 0x2f02);
          iVar45 = (uint4)uVar10 + (uint4)(uVar11 >> 1);
          uVar35 = (uint4)uVar47 + (uint4)uVar47 * 2;
          iVar13 = (uint4)uVar46 + (uVar35 >> 2);
          iVar12 = (uint4)uVar10 - (uint4)(uVar11 >> 1);
          iVar14 = (uint4)uVar46 - (uint4)(uVar47 >> 1);
          if (iVar14 < 0) {
            iVar14 = 0;
          }
          iVar7 = *(int4 *)(iRam000000011ced1648 + 0x2eac);
          iVar8 = *(int4 *)(iRam000000011ced1648 + 0x2eb0);
          if (iVar7 < iVar25) {
            iVar25 = iVar7;
          }
          iVar15 = (uint4)uVar10 - ((uint4)uVar11 * 3 >> 1);
          if (iVar15 < 0) {
            iVar15 = 0;
          }
          if (iVar8 < iVar45) {
            iVar45 = iVar8;
          }
          iVar16 = (uint4)uVar46 - (uVar35 >> 2);
          if (iVar16 < 0) {
            iVar16 = 0;
          }
          if (iVar7 < iVar13) {
            iVar13 = iVar7;
          }
          if (iVar8 < iVar12) {
            iVar12 = iVar8;
          }
          if (uVar9 != 0) {
            iVar30 = 0;
            puVar41 = puRam000000011ced1690;
            do {
              uVar46 = *puVar41;
              if (((int4)(uint4)uVar46 <= iVar25 && iVar14 <= (int4)(uint4)uVar46) &&
                 (uVar47 = puVar41[1], iVar15 <= (int4)(uint4)uVar47 && (int4)(uint4)uVar47 <= iVar45)) {
                *puRam000000011ced1698 = uVar46;
                *puRam000000011ced16a0 = uVar47;
                iVar30 = iRam000000011ced1648 + (int8)(int4)iVar30 * 0x10;
                goto code_r0x00011ced1270;
              }
              iVar30 = iVar30 + 1;
              puVar41 = puVar41 + 8;
            } while (((uint8)(uVar9 - 1) & 0xff) + 1 != iVar30);
            iVar28 = 0;
            puVar41 = puRam000000011ced1690;
code_r0x00011ced1350:
            uVar46 = *puVar41;
            if ((iVar13 < (int4)(uint4)uVar46 || (int4)(uint4)uVar46 < iVar16) ||
               (uVar47 = puVar41[1], iVar12 < (int4)(uint4)uVar47 || (int4)(uint4)uVar47 < iVar15))
            goto code_r0x00011ced1340;
            *puRam000000011ced1698 = uVar46;
            *puRam000000011ced16a0 = uVar47;
            iVar30 = iRam000000011ced1648 + (int8)(int4)iVar28 * 0x10;
code_r0x00011ced1270:
            *pxRam000000011ced16a8 = *(xunknown2 *)(iVar30 + 0x231c);
            if (*pcRam000000011ced16b0 != '\x02') {
              *puRam000000011ced1688 = (uint2)uVar9;
              uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0x20;
              goto code_r0x00011ced0728;
            }
            *puRam000000011ced1688 = (uint2)uVar9;
            iVar30 = iRam000000011ced1648;
            *(uint1 *)(iRam000000011ced1648 + 0x2ea9) = *(uint1 *)(iRam000000011ced1648 + 0x2ea9) | 4;
            *(xunknown1 *)(iVar30 + 0x2ecd) = 2;
            goto code_r0x00011ced01d0;
          }
code_r0x00011ced1394:
          *puRam000000011ced1688 = (uint2)uVar9;
        }
        else {
          *puRam000000011ced1688 = (uint2)uVar9;
        }
code_r0x00011ced0728:
        *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 4;
        iVar30 = iRam000000011ced1680;
        *(xunknown1 *)(iRam000000011ced1680 + 0xc3e) = 0;
        *(xunknown1 *)(iVar30 + 0xc3f) = 0;
        goto code_r0x00011ced0748;
      }
      xVar24 = *(xunknown2 *)(iRam000000011ced1680 + 0xc3e);
      *(uint1 *)(iRam000000011ced1680 + 0xc3e) = (uint1)xVar24 | 1;
      *(char *)(iVar28 + 0xc3f) = (char)((uint2)xVar24 >> 8);
      *(xunknown2 *)(iVar30 + 0x2ecc) = 0x100;
      *(xunknown1 *)(iVar30 + 0x2f21) = 0;
      *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) & 0xbb;
      uVar32 = 1;
    }
    else {
      *(xunknown2 *)(iRam000000011ced1648 + 0x2ecc) = 0;
      *(xunknown1 *)(iVar30 + 0x2f21) = 0;
      *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) & 0xbb;
      uVar32 = 0;
    }
code_r0x00011ced0b54:
    iVar30 = iRam000000011ced1648;
    if ((*(uint1 *)(iRam000000011ced1648 + 0x2ea8) >> 3 & 1) == 0) {
      if ((uVar32 < 2) || (*(char *)(iRam000000011ced1648 + 0x2f22) != '\x01')) {
        iVar34 = 0;
        iVar36 = 0;
        iVar40 = 0;
        iVar23 = 0;
        uVar39 = 0;
        uVar35 = 0;
        *(xunknown8 *)(iRam000000011ced1648 + 0x10f8) = 0;
        *(xunknown8 *)(iVar30 + 0x1100) = 0;
      }
      else {
        uVar46 = *(uint2 *)(iRam000000011ced1648 + 0x2efc);
        uVar47 = *(uint2 *)(iRam000000011ced1648 + 0x2efe);
        uVar39 = (uint4)uVar47;
        iVar23 = *(int2 *)(iRam000000011ced1648 + 0x2f00);
        *(int2 *)(iRam000000011ced1648 + 0x1100) = iVar23;
        iVar40 = *(int2 *)(iVar30 + 0x2f02);
        *(int2 *)(iVar30 + 0x1102) = iVar40;
        iVar36 = *(int2 *)(iVar30 + 0x2ef4);
        *(int2 *)(iVar30 + 0x1104) = iVar36;
        iVar34 = *(int2 *)(iVar30 + 0x2ef8);
        *(int2 *)(iVar30 + 0x1106) = iVar34;
        uVar35 = (uint4)uVar46;
        *(uint4 *)(iVar30 + 0x10f8) = uVar35;
        *(uint4 *)(iVar30 + 0x10fc) = (uint4)uVar47;
      }
      if ((((*puRam000000011ced16e0 != uVar35) || (*puRam000000011ced16e8 != uVar39)) ||
          (*piRam000000011ced16f0 != iVar23)) ||
         (((*piRam000000011ced16f8 != iVar40 || (*piRam000000011ced1700 != iVar36)) ||
          (*piRam000000011ced1708 != iVar34)))) {
        *(xunknown1 *)(iRam000000011ced1648 + 0xd61) = 1;
        *puRam000000011ced16e0 = uVar35;
        *puRam000000011ced16e8 = uVar39;
        *piRam000000011ced16f0 = iVar23;
        *piRam000000011ced16f8 = iVar40;
        *piRam000000011ced1700 = iVar36;
        *piRam000000011ced1708 = iVar34;
      }
    }
code_r0x00011cecfffc:
    iVar30 = iRam000000011ced1648;
    cVar33 = *(char *)(iRam000000011ced1648 + 0x2f30);
    *puRam000000011ced1678 = cVar33 != '\0';
    cVar22 = *(char *)(iVar30 + 0x2f20);
    *pcRam000000011ced1668 = cVar22;
    if (cVar33 == '\0') {
code_r0x00011ced0028:
      iVar30 = iRam000000011ced1680;
      *(xunknown1 *)(iRam000000011ced1680 + 0xc3e) = 0;
      *(xunknown1 *)(iVar30 + 0xc3f) = 0;
    }
    iVar28 = iRam000000011ced1680;
    iVar30 = iRam000000011ced1648;
    if (1 < uVar32) {
      if (uVar32 < 4) goto code_r0x00011ced09f0;
      if (uVar32 == 4) {
        xVar24 = *(xunknown2 *)(iRam000000011ced1648 + 0x2ece);
        *(char *)(iRam000000011ced1680 + 0xc22) = (char)xVar24;
        *(char *)(iVar28 + 0xc23) = (char)((uint2)xVar24 >> 8);
        xVar24 = *(xunknown2 *)(iVar30 + 0x2efc);
        *(char *)(iVar28 + 0xc24) = (char)xVar24;
        *(char *)(iVar28 + 0xc25) = (char)((uint2)xVar24 >> 8);
        xVar24 = *(xunknown2 *)(iVar30 + 0x2efe);
        *(char *)(iVar28 + 0xc26) = (char)xVar24;
        *(char *)(iVar28 + 0xc27) = (char)((uint2)xVar24 >> 8);
        xVar24 = *(xunknown2 *)(iVar30 + 0x2f00);
        *(char *)(iVar28 + 0xc28) = (char)xVar24;
        *(char *)(iVar28 + 0xc29) = (char)((uint2)xVar24 >> 8);
        xVar24 = *(xunknown2 *)(iVar30 + 0x2f02);
        *(char *)(iVar28 + 0xc2a) = (char)xVar24;
        *(char *)(iVar28 + 0xc2b) = (char)((uint2)xVar24 >> 8);
        xVar6 = *(xunknown4 *)(iVar30 + 0x2ef4);
        *(char *)(iVar28 + 0xc78) = (char)xVar6;
        *(char *)(iVar28 + 0xc79) = (char)((uint4)xVar6 >> 8);
        xVar6 = *(xunknown4 *)(iVar30 + 0x2ef8);
        *(char *)(iVar28 + 0xc7a) = (char)xVar6;
        *(char *)(iVar28 + 0xc7b) = (char)((uint4)xVar6 >> 8);
        iVar31 = iRam000000011ced16c8;
        xVar24 = *(xunknown2 *)(iRam000000011ced16c8 + 0xa2);
        *(char *)(iVar28 + 0xc36) = (char)xVar24;
        *(char *)(iVar28 + 0xc37) = (char)((uint2)xVar24 >> 8);
        xVar24 = *(xunknown2 *)(iVar31 + 0x1ea);
        *(char *)(iVar28 + 0xc38) = (char)xVar24;
        *(char *)(iVar28 + 0xc39) = (char)((uint2)xVar24 >> 8);
        xVar24 = *(xunknown2 *)(iVar31 + 0x1ec);
        *(char *)(iVar28 + 0xc3a) = (char)xVar24;
        *(char *)(iVar28 + 0xc3b) = (char)((uint2)xVar24 >> 8);
        if ((*(uint1 *)(iVar30 + 0x2ea8) >> 5 & 1) != 0) {
          iVar25 = *(uint2 *)(iVar28 + 0xc20) + 1;
          *(char *)(iVar28 + 0xc20) = (char)iVar25;
          *(char *)(iVar28 + 0xc21) = (char)((uint4)iVar25 >> 8);
        }
        goto code_r0x00011ced0128;
      }
    }
    *(xunknown1 *)(iRam000000011ced1680 + 0xc2c) = 0;
    *(xunknown1 *)(iVar28 + 0xc2d) = 0;
    *(xunknown1 *)(iVar28 + 0xc2e) = 0;
    *(xunknown1 *)(iVar28 + 0xc2f) = 0;
    *(xunknown1 *)(iVar28 + 0xc30) = 0;
    *(xunknown1 *)(iVar28 + 0xc31) = 0;
    *(xunknown1 *)(iVar28 + 0xc32) = 0;
    *(xunknown1 *)(iVar28 + 0xc33) = 0;
    *(xunknown1 *)(iVar28 + 0xc34) = 0;
    *(xunknown1 *)(iVar28 + 0xc35) = 0;
    *(xunknown1 *)(iVar28 + 0xc22) = 0;
    *(xunknown1 *)(iVar28 + 0xc23) = 0;
    *(xunknown1 *)(iVar28 + 0xc20) = 0;
    *(xunknown1 *)(iVar28 + 0xc21) = 0;
    *(xunknown1 *)(iVar28 + 0xc24) = 0;
    *(xunknown1 *)(iVar28 + 0xc25) = 0;
    *(xunknown1 *)(iVar28 + 0xc26) = 0;
    *(xunknown1 *)(iVar28 + 0xc27) = 0;
    *(xunknown1 *)(iVar28 + 0xc28) = 0;
    *(xunknown1 *)(iVar28 + 0xc29) = 0;
    *(xunknown1 *)(iVar28 + 0xc2a) = 0;
    *(xunknown1 *)(iVar28 + 0xc2b) = 0;
    *(xunknown1 *)(iVar28 + 0xc78) = 0;
    *(xunknown1 *)(iVar28 + 0xc79) = 0;
    *(xunknown1 *)(iVar28 + 0xc7a) = 0;
    *(xunknown1 *)(iVar28 + 0xc7b) = 0;
    *(xunknown1 *)(iVar28 + 0xc7c) = 0;
    *(xunknown1 *)(iVar28 + 0xc7d) = 0;
    *(xunknown1 *)(iVar28 + 0xc7e) = 0;
    *(xunknown1 *)(iVar28 + 0xc7f) = 0;
    *(xunknown1 *)(iVar28 + 0xca8) = 0;
    *(xunknown1 *)(iVar28 + 0xca9) = 0;
    *(xunknown1 *)(iVar28 + 0xcaa) = 0;
    *(xunknown1 *)(iVar28 + 0xcab) = 0;
    *(xunknown1 *)(iVar28 + 0xc36) = 0;
    *(xunknown1 *)(iVar28 + 0xc37) = 0;
    *(xunknown1 *)(iVar28 + 0xc38) = 0;
    *(xunknown1 *)(iVar28 + 0xc39) = 0;
    *(xunknown1 *)(iVar28 + 0xc3a) = 0;
    *(xunknown1 *)(iVar28 + 0xc3b) = 0;
  }
  else {
    if (!bVar21 && *(char *)(iRam000000011ced1650 + 0xcc) != '\x03') {
      if (((uint1)(cVar33 - 3U) < 2) && ((*(uint1 *)(iRam000000011ced1648 + 0x2ea9) & 1) != 0)) {
        *(uint1 *)(iRam000000011ced1648 + 0x2ea9) = *(uint1 *)(iRam000000011ced1648 + 0x2ea9) & 0xfe;
      }
      iVar30 = iRam000000011ced1648;
      uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ecd);
      if (uVar32 < 4) {
        if (uVar32 < 2) {
          if (uVar32 == 0) goto code_r0x00011ced0178;
        }
        else {
          if (uVar32 == 2) {
            *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 3;
          }
          if ((cVar33 != '\x03') || ((*(uint1 *)(iRam000000011ced1648 + 0x2ea8) >> 6 & 1) == 0)) {
            if ((*(uint1 *)(iRam000000011ced1648 + 0x2ea8) >> 5 & 1) == 0) goto code_r0x00011cecffc8;
            if (**(int2 **)(iRam000000011ced1648 + 0x1800) == 1) goto code_r0x00011ced0c5c;
            *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 4;
code_r0x00011ced0e04:
            *(xunknown1 *)(iRam000000011ced1648 + 0x2ecc) = 2;
            goto code_r0x00011ced0764;
          }
        }
code_r0x00011ced0c5c:
        *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 0;
        cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
      }
      else {
        if (uVar32 != 4) goto code_r0x00011ced0c5c;
        if (cVar33 == '\x02') {
          if ((*(uint1 *)(iRam000000011ced1648 + 0x2ea9) & 1) == 0) {
            uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea8);
            goto code_r0x00011ced0ccc;
          }
          *(uint1 *)(iRam000000011ced1648 + 0x2ea9) = *(uint1 *)(iRam000000011ced1648 + 0x2ea9) & 0xfe;
          *(xunknown1 *)(iVar30 + 0x2ecd) = 0;
          cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
        }
        else {
          if (cVar33 == '\x03') {
            if (((*(uint2 *)(iRam000000011ced1648 + 0x2ea8) & 0x1040) != 0) ||
               (cVar22 = func_0x00011cdaa360(), cVar22 == '\0')) {
              *(xunknown1 *)(iVar30 + 0x2ecd) = 0;
              cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
              goto code_r0x00011ced0c70;
            }
            cVar33 = *(char *)(iVar30 + 0x2f22);
          }
          iVar30 = iRam000000011ced1648;
          uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea8);
          if (cVar33 != '\x04') {
code_r0x00011ced0ccc:
            if ((uVar32 & 0x20) == 0) {
              *(xunknown2 *)(iRam000000011ced1648 + 0x2ecc) = 0x402;
              goto code_r0x00011ced0994;
            }
            if (**(int2 **)(iRam000000011ced1648 + 0x1800) != 1) {
              uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0x20;
              *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 4;
              goto code_r0x00011ced0748;
            }
            goto code_r0x00011ced0c5c;
          }
          if ((uVar32 & 0x20) == 0) {
            *(xunknown2 *)(iRam000000011ced1648 + 0x2ecc) = 0x402;
            goto code_r0x00011ced0994;
          }
          if (**(int2 **)(iRam000000011ced1648 + 0x1800) == 1) goto code_r0x00011ced0c5c;
          uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea9);
          if ((uVar32 & 0x30) == 0) {
            *(uint1 *)(iRam000000011ced1648 + 0x2ea9) = uVar32 | 0x40;
            goto code_r0x00011cecffc8;
          }
          *(xunknown1 *)(iRam000000011ced1648 + 0x2ecd) = 0;
          *(uint1 *)(iVar30 + 0x2ea9) = uVar32 & 0xdf;
          cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
        }
      }
code_r0x00011ced0c70:
      uVar32 = 0;
code_r0x00011ced0c78:
      iVar30 = iRam000000011ced1648;
      *(xunknown1 *)(iRam000000011ced1648 + 0x2ecc) = 0;
      *(xunknown1 *)(iVar30 + 0x2f21) = 0;
      *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) & 0xbb;
code_r0x00011cecfff0:
      if (cVar22 == '\t') goto code_r0x00011ced0b54;
      goto code_r0x00011cecfffc;
    }
    *(xunknown2 *)(iRam000000011ced1648 + 0x2ecc) = 0;
    *(uint1 *)(iVar30 + 0x2ea8) = *(uint1 *)(iVar30 + 0x2ea8) & 0x3f;
    *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) & 0xfe;
code_r0x00011ced0178:
    iVar30 = iRam000000011ced1648;
    *(xunknown1 *)(iRam000000011ced1648 + 0x2f22) = 0;
    cVar22 = func_0x00011d36f730();
    if (cVar22 != '\0') {
code_r0x00011cecffc8:
      uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ecd);
      if (uVar32 == 2) goto code_r0x00011ced01d0;
      if (uVar32 < 2) {
        cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
        goto code_r0x00011ced0c78;
      }
      if (uVar32 < 5) {
        uVar32 = *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0x20;
        goto code_r0x00011ced0748;
      }
      cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
      goto code_r0x00011cecfff0;
    }
    uVar32 = *(uint1 *)(iVar30 + 0x2ea8);
    if ((uVar32 >> 6 & 1) == 0) {
      if ((*(uint1 *)(iVar30 + 0x2ea9) >> 4 & 1) == 0) {
        cVar22 = func_0x00011cdaa360();
        if (cVar22 == '\0') goto code_r0x00011cecffc8;
        *(xunknown1 *)(iVar30 + 0x2f22) = 3;
        *(xunknown1 *)(iVar30 + 0x2ecd) = 2;
        *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) | 8;
      }
      else {
        *(uint1 *)(iVar30 + 0x2ea9) = *(uint1 *)(iVar30 + 0x2ea9) & 0xef;
        *(uint1 *)(iVar30 + 0x2ea8) = uVar32 | 0x80;
        *(xunknown1 *)(iVar30 + 0x2f22) = 4;
        *(xunknown1 *)(iVar30 + 0x2ecd) = 2;
      }
    }
    else {
      *(uint1 *)(iVar30 + 0x2ea8) = uVar32 & 0xbf | 0x80;
      *(xunknown1 *)(iVar30 + 0x2f22) = 2;
      *(xunknown1 *)(iVar30 + 0x2ecd) = 2;
    }
code_r0x00011ced01d0:
    pcVar20 = pcRam000000011ced16b0;
    iVar30 = iRam000000011ced1648;
    if (*(char *)(iRam000000011ced1648 + 0x2ea8) < '\0') {
      if (*(char *)(iRam000000011ced1648 + 0x2f22) == '\x04') {
        *(xunknown8 *)(iRam000000011ced1648 + 0x2eb4) = *(xunknown8 *)(iRam000000011ced1648 + 0x2e2c);
        if (*(uint4 *)(iVar30 + 0x2e28) < 2) {
          *pcRam000000011ced16b0 = '\x01';
        }
        else if (*(uint4 *)(iVar30 + 0x2e28) == 2) {
          *pcRam000000011ced16b0 = '\x02';
        }
        else {
          *pcRam000000011ced16b0 = '\0';
        }
      }
      else {
        pxVar3 = (xunknown8 *)(iRam000000011ced1648 + 0x1808);
        *(int2 *)(iRam000000011ced1648 + 0x2eb4) =
             (int2)((uint4)((int4)*(int2 *)(iRam000000011ced1648 + 0x8d4) * *(int4 *)*pxVar3) >> 8);
        *(int2 *)(iVar30 + 0x2eb6) = (int2)((uint4)((int4)*(int2 *)(iVar30 + 0x8d6) * ((int4 *)*pxVar3)[1]) >> 8);
      }
    }
    else {
      *pcRam000000011ced16b0 = '\0';
      iVar28 = iRam000000011ced1648;
      uVar32 = *(uint1 *)(iVar30 + 0x2408);
      if ((*(uint1 *)(iVar30 + 0x2ea9) >> 2 & 1) == 0) {
        puVar41 = *(uint2 **)(iVar30 + 0x17f8);
        uVar46 = *puVar41;
        uVar35 = (uint4)uVar46;
        if (uVar32 != 0) {
          iVar31 = 0;
          do {
            iVar4 = iVar31 + iVar30;
            uVar47 = *(uint2 *)(iVar4 + 0x231c);
            if ((uint4)uVar47 * 2 <= (uint4)*(uint2 *)(iRam000000011ced16b8 + 0xb260)) {
              iVar23 = *(int2 *)(iVar4 + 0x2318);
              uVar10 = uVar47 >> 1;
              if ((uVar46 <= (uint2)(iVar23 + uVar10) && (uint2)(iVar23 - uVar10) <= uVar46) &&
                 (iVar40 = *(int2 *)(iVar4 + 0x231a),
                 puVar41[1] <= (uint2)(uVar10 + iVar40) && (uint2)(iVar40 - uVar10) <= puVar41[1])) {
                *pcRam000000011ced16b0 = '\x01';
                *(uint8 *)(iVar30 + 0x2eb4) = CONCAT44(CONCAT22(uVar47,uVar47),CONCAT22(iVar40,iVar23));
                goto code_r0x00011ced02e8;
              }
            }
            iVar31 = iVar31 + 0x10;
          } while (((uint8)(uVar32 - 1) & 0xffff) * 0x10 + 0x10 != iVar31);
        }
code_r0x00011ced0208:
        if (*(uint1 *)(iRam000000011ced1648 + 0x2d1c) != 0) {
          puVar27 = puRam000000011ced16c0;
          do {
            uVar39 = *puVar27;
            uVar5 = puVar27[1];
            uVar38 = puVar27[2];
            uVar26 = puVar27[3];
            if ((((int4)(((uVar38 & 0xffff) - (uVar39 & 0xffff)) + ((uVar26 & 0xffff) - (uVar5 & 0xffff))) <=
                  (int4)(uint4)*(uint2 *)(iRam000000011ced16b8 + 0xb262)) &&
                ((uVar39 & 0xffff) <= uVar35 && uVar35 <= (uVar38 & 0xffff))) &&
               ((uVar5 & 0xffff) <= (uint4)puVar41[1] && (uint4)puVar41[1] <= (uVar26 & 0xffff))) {
              *(int2 *)(iRam000000011ced1648 + 0x2eb4) = (int2)((int4)((uVar38 & 0xffff) + (uVar39 & 0xffff)) >> 1);
              *(int2 *)(iVar28 + 0x2eb6) = (int2)((int4)((uVar26 & 0xffff) + (uVar5 & 0xffff)) >> 1);
              *(int2 *)(iVar28 + 0x2eb8) = (int2)uVar38 - (int2)uVar39;
              *(int2 *)(iVar28 + 0x2eba) = (int2)uVar26 - (int2)uVar5;
              *pcRam000000011ced16b0 = '\x02';
              goto code_r0x00011ced02e8;
            }
            puVar27 = puVar27 + 6;
          } while (puVar27 !=
                   puRam000000011ced16c0 + (uint8)(*(uint1 *)(iRam000000011ced1648 + 0x2d1c) - 1 & 0xffff) * 6 + 6);
        }
        *(int2 *)(iRam000000011ced1648 + 0x2eb4) = (int2)uVar35;
        *(uint2 *)(iVar28 + 0x2eb6) = puVar41[1];
        *(uint2 *)(iVar28 + 0x2eb8) = puVar41[2];
        *(uint2 *)(iVar28 + 0x2eba) = puVar41[3];
      }
      else {
        if (uVar32 == 0) {
          puVar41 = *(uint2 **)(iVar30 + 0x17f8);
          uVar35 = (uint4)*puVar41;
          goto code_r0x00011ced0208;
        }
        xVar24 = *pxRam000000011ced16a8;
        uVar46 = *puRam000000011ced1698;
        uVar47 = *puRam000000011ced16a0;
        *pcVar20 = '\x01';
        *(uint8 *)(iVar30 + 0x2eb4) = CONCAT44(CONCAT22(xVar24,xVar24),CONCAT22(uVar47,uVar46));
      }
code_r0x00011ced02e8:
      iVar30 = iRam000000011ced1648;
      pxVar3 = (xunknown8 *)(iRam000000011ced1648 + 0x1808);
      *(xunknown4 *)(iRam000000011ced1648 + 0x2eac) = *(xunknown4 *)*pxVar3;
      *(xunknown4 *)(iVar30 + 0x2eb0) = ((xunknown4 *)*pxVar3)[1];
    }
    iVar30 = iRam000000011ced1648;
    if (*(char *)(iRam000000011ced1648 + 0x24) == '\0') {
      uVar47 = *(uint2 *)(iRam000000011ced16c8 + 0x248);
      uVar46 = *(uint2 *)(iRam000000011ced16c8 + 0x24a);
    }
    else {
      uVar47 = *(uint2 *)(iRam000000011ced1648 + 0x4da);
      uVar46 = *(uint2 *)(iRam000000011ced1648 + 0x4dc);
    }
    *(uint4 *)(iRam000000011ced1648 + 0x2ebc) = (uint4)uVar47;
    *(uint4 *)(iVar30 + 0x2ec0) = (uint4)uVar46;
    xVar29 = func_0x00011ca370a4(axStack_20,iVar30 + 0x2eac,0x20);
    if (uStack_14 < *(uint2 *)(iRam000000011ced16b8 + 0xb23a)) {
      uStack_14 = *(uint2 *)(iRam000000011ced16b8 + 0xb23a);
    }
    if (uStack_12 < *(uint2 *)(iRam000000011ced16b8 + 0xb23c)) {
      uStack_12 = *(uint2 *)(iRam000000011ced16b8 + 0xb23c);
    }
    func_0x00011ceec3d0(xVar29);
    iVar30 = iRam000000011ced1648;
    pxVar2 = (xunknown4 *)(iRam000000011ced1648 + 0x2eac);
    *(xunknown4 *)(iRam000000011ced1648 + 0x2ec4) = xStack_8;
    *(xunknown4 *)(iVar30 + 0x2ef4) = *pxVar2;
    *(xunknown4 *)(iVar30 + 0x2ec8) = xStack_4;
    *(xunknown4 *)(iVar30 + 0x2ef8) = *(xunknown4 *)(iVar30 + 0x2eb0);
    *(xunknown1 *)(iVar30 + 0x2ecc) = 1;
    *(uint2 *)(iVar30 + 0x2efc) = *(uint2 *)(iVar30 + 0x2eb4);
    *(uint2 *)(iVar30 + 0x2efe) = *(uint2 *)(iVar30 + 0x2eb6);
    uVar46 = *(uint2 *)(iVar30 + 0x2eb8);
    *(uint2 *)(iVar30 + 0x2f00) = uVar46;
    uVar47 = *(uint2 *)(iVar30 + 0x2eba);
    *(uint2 *)(iVar30 + 0x2f02) = uVar47;
    *(uint4 *)(iVar30 + 0x2f18) = (uint4)*(uint2 *)(iVar30 + 0x2eb4);
    *(uint4 *)(iVar30 + 0x2f1c) = (uint4)*(uint2 *)(iVar30 + 0x2eb6);
    if (*pcRam000000011ced16b0 == '\x01') {
      *(xunknown1 *)(iVar30 + 0x2eec) = 0;
      *(uint2 *)(iVar30 + 0x2ed4) = uVar46;
      *(uint2 *)(iVar30 + 0x2ed6) = uVar47;
      cVar22 = *(char *)(iVar30 + 0x2f22);
    }
    else {
      cVar22 = *(char *)(iVar30 + 0x2f22);
      if (*pcRam000000011ced16b0 == '\x02') {
        *(xunknown1 *)(iVar30 + 0x2eec) = 0;
        *(uint2 *)(iVar30 + 0x2ed4) = uVar46 >> 1;
        *(uint2 *)(iVar30 + 0x2ed6) = uVar47 >> 1;
      }
      else if (cVar22 == '\x02') {
        *(xunknown1 *)(iVar30 + 0x2eec) = 0;
        *(xunknown4 *)(iVar30 + 0x2ed4) = 0x110019;
      }
      else {
        *(xunknown1 *)(iVar30 + 0x2eec) = 1;
      }
    }
    iVar31 = iRam000000011ced16b8;
    iVar30 = iRam000000011ced1648;
    *(xunknown2 *)(iRam000000011ced1648 + 0x2ee6) = *(xunknown2 *)(iRam000000011ced16b8 + 0xb214);
    *(char *)(iVar30 + 0x2eed) = cVar22;
    *(xunknown4 *)(iVar30 + 0x2f14) = 0x10000;
    xVar24 = func_0x00011cecfde0();
    *(xunknown2 *)(iVar30 + 0x2ef0) = xVar24;
    *(xunknown1 *)(iVar30 + 0x2eee) = 0;
    iVar28 = iRam000000011ced1648;
    if (*(char *)(iVar30 + 0x2408) == '\0') {
      uVar35 = *(uint4 *)(iVar30 + 0x2eac);
      uVar39 = *(uint4 *)(iVar30 + 0x2eb0);
    }
    else {
      cVar22 = *(char *)(iVar30 + 0x241c);
      uVar35 = *(uint4 *)(iVar30 + 0x2eac);
      uVar39 = *(uint4 *)(iVar30 + 0x2eb0);
      puVar41 = puRam000000011ced1690;
      do {
        uVar38 = 0;
        if (uVar35 != 0) {
          uVar38 = ((uint4)puVar41[2] * *(int4 *)(iVar30 + 0x240c)) / uVar35;
        }
        uVar5 = 0;
        if (uVar39 != 0) {
          uVar5 = ((uint4)puVar41[2] * *(int4 *)(iVar30 + 0x2410)) / uVar39;
        }
        uVar26 = 0;
        if (uVar35 != 0) {
          uVar26 = ((uint4)*puVar41 * *(int4 *)(iVar30 + 0x240c)) / uVar35;
        }
        uVar17 = 0;
        if (uVar39 != 0) {
          uVar17 = ((uint4)puVar41[1] * *(int4 *)(iVar30 + 0x2410)) / uVar39;
        }
        uVar37 = (uint4)*(uint2 *)(iVar30 + 0x2eb4);
        uVar43 = (uint4)*(uint2 *)(iVar31 + 0xb22a);
        uVar44 = (uint4)*(uint2 *)(iVar31 + 0xb228);
        uVar42 = (uint4)*(uint2 *)(iVar31 + 0xb22c);
        if (cVar22 == '\x02') {
          uVar43 = uVar38 * uVar43 >> 7;
          iVar25 = uVar26 - (uVar43 * uVar42 >> 7);
          uVar43 = uVar43 + iVar25;
          iVar45 = uVar17 - (uVar5 * uVar44 >> 8);
          uVar38 = iVar45 + (uVar5 * uVar44 >> 7);
          uVar5 = uVar35;
          if ((int4)uVar43 < (int4)uVar35) {
            uVar5 = uVar43;
          }
          if (iVar25 < 0) {
            iVar25 = 0;
          }
          if ((int4)uVar37 <= (int4)uVar5 && iVar25 <= (int4)uVar37) {
code_r0x00011ced0554:
            uVar5 = uVar39;
            if ((int4)uVar38 < (int4)uVar39) {
              uVar5 = uVar38;
            }
            bVar21 = (int4)(uint4)*(uint2 *)(iVar30 + 0x2eb6) <= (int4)uVar5;
            if (iVar45 < 0) {
              iVar45 = 0;
            }
            bVar1 = iVar45 <= (int4)(uint4)*(uint2 *)(iVar30 + 0x2eb6);
            bVar18 = bVar21 && bVar1;
            if (bVar21 && bVar1) goto code_r0x00011ced0580;
          }
        }
        else {
          if (cVar22 == '\x01') {
            uVar38 = uVar38 * uVar43 >> 7;
            uVar26 = uVar26 + (uVar38 * uVar42 >> 7);
            iVar25 = uVar26 - uVar38;
            iVar45 = uVar17 - (uVar5 * uVar44 >> 8);
            uVar38 = iVar45 + (uVar5 * uVar44 >> 7);
          }
          else {
            uVar5 = uVar5 * uVar43 >> 7;
            iVar25 = uVar26 - (uVar38 * uVar44 >> 8);
            uVar26 = iVar25 + (uVar38 * uVar44 >> 7);
            uVar42 = uVar5 * uVar42 >> 7;
            iVar45 = uVar17 - uVar42;
            uVar38 = iVar45 + uVar5;
            if (cVar22 == '\x03') {
              uVar38 = uVar17 + uVar42;
              iVar45 = uVar38 - uVar5;
            }
          }
          uVar5 = uVar35;
          if ((int4)uVar26 < (int4)uVar35) {
            uVar5 = uVar26;
          }
          if (iVar25 < 0) {
            iVar25 = 0;
          }
          if ((int4)(uint4)*(uint2 *)(iVar30 + 0x2eb4) <= (int4)uVar5 && iVar25 <= (int4)uVar37)
          goto code_r0x00011ced0554;
        }
        puVar41 = puVar41 + 8;
      } while (puRam000000011ced1690 + (uint8)(uint1)(*(char *)(iVar30 + 0x2408) - 1) * 8 + 8 != puVar41);
    }
    bVar18 = false;
code_r0x00011ced0580:
    *(uint1 *)(iRam000000011ced1648 + 0x2ea8) =
         *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0xe0 |
         *(uint1 *)(iRam000000011ced1648 + 0x2ea8) & 0xf | bVar18 << 4;
    uVar32 = *(uint1 *)(iVar28 + 0x2ecd);
    *puRam000000011ced16d0 = uVar35;
    *puRam000000011ced16d8 = uVar39;
    cVar22 = *(char *)(iRam000000011ced1650 + 0xb0);
code_r0x00011ced09b4:
    iVar30 = iRam000000011ced1648;
    if (cVar22 != '\t') goto code_r0x00011cecfffc;
    if (uVar32 != 3) goto code_r0x00011ced0b54;
    cVar33 = *(char *)(iRam000000011ced1648 + 0x2f30);
    *puRam000000011ced1678 = cVar33 != '\0';
    cVar22 = *(char *)(iVar30 + 0x2f20);
    *pcRam000000011ced1668 = cVar22;
    if (cVar33 == '\0') goto code_r0x00011ced0028;
code_r0x00011ced09f0:
    iVar28 = iRam000000011ced1680;
    iVar30 = iRam000000011ced1648;
    xVar6 = *(xunknown4 *)(iRam000000011ced1648 + 0xdd8);
    *(char *)(iRam000000011ced1680 + 0xc2e) = (char)xVar6;
    *(char *)(iVar28 + 0xc2f) = (char)((uint4)xVar6 >> 8);
    iVar31 = iRam000000011ced16c8;
    xVar24 = *(xunknown2 *)(iRam000000011ced16c8 + 0xa2);
    *(char *)(iVar28 + 0xc30) = (char)xVar24;
    *(char *)(iVar28 + 0xc31) = (char)((uint2)xVar24 >> 8);
    xVar24 = *(xunknown2 *)(iVar31 + 0x1ea);
    *(char *)(iVar28 + 0xc32) = (char)xVar24;
    *(char *)(iVar28 + 0xc33) = (char)((uint2)xVar24 >> 8);
    xVar24 = *(xunknown2 *)(iVar31 + 0x1ec);
    *(char *)(iVar28 + 0xc34) = (char)xVar24;
    *(char *)(iVar28 + 0xc35) = (char)((uint2)xVar24 >> 8);
    xVar6 = *(xunknown4 *)(iVar30 + 0x2ef4);
    *(char *)(iVar28 + 0xc78) = (char)xVar6;
    *(char *)(iVar28 + 0xc79) = (char)((uint4)xVar6 >> 8);
    xVar6 = *(xunknown4 *)(iVar30 + 0x2ef8);
    *(char *)(iVar28 + 0xc7a) = (char)xVar6;
    *(char *)(iVar28 + 0xc7b) = (char)((uint4)xVar6 >> 8);
    xVar24 = *(xunknown2 *)(iVar30 + 0x8d4);
    *(char *)(iVar28 + 0xc7c) = (char)xVar24;
    *(char *)(iVar28 + 0xc7d) = (char)((uint2)xVar24 >> 8);
    xVar24 = *(xunknown2 *)(iVar30 + 0x8d6);
    *(char *)(iVar28 + 0xc7e) = (char)xVar24;
    *(char *)(iVar28 + 0xc7f) = (char)((uint2)xVar24 >> 8);
    *(xunknown1 *)(iVar28 + 0xc20) = 0;
    *(xunknown1 *)(iVar28 + 0xc21) = 0;
  }
code_r0x00011ced0128:
  iVar30 = iRam000000011ced1680;
  *(char *)(iRam000000011ced1680 + 0xc3c) = cVar22;
  *(xunknown1 *)(iVar30 + 0xc3d) = 0;
  return;
code_r0x00011ced1340:
  iVar28 = iVar28 + 1;
  puVar41 = puVar41 + 8;
  if (iVar30 == iVar28) goto code_r0x00011ced1394;
  goto code_r0x00011ced1350;
}
