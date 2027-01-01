
void F_3843B0(int8 *param_1,xunknown1 *param_2)

{
  bool bVar1;
  uint1 *puVar2;
  int2 *piVar3;
  int2 *piVar4;
  uint4 uVar5;
  uint4 uVar6;
  int8 iVar7;
  int4 iVar8;
  uint1 uVar9;
  int4 iVar10;
  uint4 uVar11;
  xunknown8 xVar12;
  char cVar13;
  int2 iVar14;
  int4 iVar15;
  uint4 uVar16;
  uint4 *puVar17;
  uint4 *puVar18;
  int8 iVar19;
  int8 iVar20;
  uint4 *puVar21;
  uint1 uVar22;
  uint4 uVar23;
  int8 iVar24;
  int2 *piVar25;
  int8 iVar26;
  uint2 uVar27;
  uint4 uStack_44;
  uint4 uStack_38;
  int4 iStack_34;
  uint4 uStack_20;
  xunknown8 xStack_8;
  
  puVar18 = puRam000000011cdbb000;
  iVar20 = *param_1;
  iVar7 = param_1[1];
  puVar17 = (uint4 *)param_1[3];
  iVar15 = *(int4 *)(iVar7 + 0x61b8);
  puVar2 = (uint1 *)((int8)puRam000000011cdbb000 + 10);
  puRam000000011cdbb000[0xb] =
       (uint4)(((int8)(int4)(((uint4)*(uint2 *)(iVar7 + 0x625e) +
                             *(int4 *)(iVar7 + 0x7aec) * (uint4)*(uint2 *)(iVar7 + 0x625e)) * 10) * (int8)iVar15 +
                0x8000U >> 0x10 & 0xffffffff) * 0x8000 + 0x8000 >> 0x10);
  iVar24 = param_1[5];
  iVar26 = param_1[2];
  uVar22 = *(uint1 *)(iVar26 + 0x56);
  if (*puVar2 != uVar22) {
code_r0x00011cdba43c:
    if (*puRam000000011cdbb000 != 0) {
      *(xunknown2 *)(puRam000000011cdbb000 + 7) = 0;
    }
    xVar12 = xRam000000011cdbb008;
    puVar18 = puRam000000011cdbb000;
    *puRam000000011cdbb000 = 0;
    func_0x00011d3c1460(uVar22 < 3,uVar22,xVar12,0x13b);
    uVar9 = *(uint1 *)(iVar26 + 0x56);
    uVar22 = uVar9;
    if (2 < uVar9) {
      uVar22 = 2;
    }
    *(uint1 *)((int8)puVar18 + 10) = uVar22;
    if (uVar9 != 0) {
      puVar18[3] = *(uint4 *)(iVar26 + 0x14);
      puVar18[4] = *(uint4 *)(iVar26 + 0x18);
      if (1 < uVar9) {
        puVar18[5] = *(uint4 *)(iVar26 + 0x1c);
        puVar18[6] = *(uint4 *)(iVar26 + 0x20);
        goto code_r0x00011cdba4c0;
      }
    }
    uVar16 = *puRam000000011cdbb000;
    if (*(char *)((int8)param_1 + 0x2f) != '\0') goto code_r0x00011cdba4d4;
code_r0x00011cdba568:
    iVar24 = *param_1;
    uVar23 = uVar16;
    if (uVar16 == 0) goto code_r0x00011cdba4ec;
    puVar18 = puRam000000011cdbb000;
    if (uVar16 != 7) goto joined_r0x00011cdba5e0;
    if (puRam000000011cdbb000[0xc] == 0) goto code_r0x00011cdba52c;
    iVar15 = *(int4 *)(iVar24 + 0xc);
    if (iVar15 != 0) goto code_r0x00011cdba588;
code_r0x00011cdba4f4:
    puVar18 = puRam000000011cdbb000;
    if (*(uint4 *)(param_1[1] + (uint8)*(uint4 *)(iVar24 + 0x14) * 0x186c + 0x6280) < 3) {
      *(xunknown2 *)(puRam000000011cdbb000 + 7) = 0;
      uVar16 = *puVar18;
      puVar18 = puRam000000011cdbb000;
    }
    else {
code_r0x00011cdba514:
      uVar16 = *puRam000000011cdbb000;
      puVar18 = puRam000000011cdbb000;
    }
    goto joined_r0x00011cdba5e0;
  }
  if (uVar22 != 0) {
    if ((((*(int2 *)(iVar26 + 0x14) == (int2)puVar18[3]) && (*(int2 *)(iVar26 + 0x18) == (int2)puVar18[4])) &&
        (*(int2 *)(iVar26 + 0x16) == *(int2 *)((int8)puVar18 + 0xe))) &&
       (*(int2 *)((int8)puVar18 + 0x12) == *(int2 *)(iVar26 + 0x1a))) {
      puVar18 = puVar18 + 5;
      piVar25 = (int2 *)(iVar26 + 0x1c);
      do {
        if ((int2 *)(iVar26 + 0x1c) + (uint8)(uVar22 - 1) * 4 == piVar25) goto code_r0x00011cdba4c0;
        if ((((int2)*puVar18 != *piVar25) || ((int2)puVar18[1] != piVar25[2])) ||
           (*(int2 *)((int8)puVar18 + 2) != piVar25[1])) break;
        piVar3 = (int2 *)((int8)puVar18 + 6);
        piVar4 = piVar25 + 3;
        puVar18 = puVar18 + 2;
        piVar25 = piVar25 + 4;
      } while (*piVar3 == *piVar4);
    }
    goto code_r0x00011cdba43c;
  }
code_r0x00011cdba4c0:
  uVar16 = *puRam000000011cdbb000;
  if (*(char *)((int8)param_1 + 0x2f) == '\0') goto code_r0x00011cdba568;
code_r0x00011cdba4d4:
  puVar18 = puRam000000011cdbb000;
  if (uVar16 == 8) {
    if (*(uint4 *)(iVar20 + 0xc) < 2) {
      uVar23 = *(uint4 *)(iVar20 + 8);
      uVar16 = *puVar17;
      if (((int4)uVar16 < (int4)uVar23) && (uVar16 = puVar17[1], (int4)uVar23 < (int4)puVar17[1])) {
        uVar16 = uVar23;
      }
      iVar10 = (int4)iVar24 - uVar16;
      iVar8 = -iVar10;
      if (-1 < iVar10) {
        iVar8 = iVar10;
      }
      if (iVar8 <= (int4)((uint8)((int8)iVar15 * (int8)(int4)((uint4)*(uint1 *)(iRam000000011cdbb010 + 0x5c3c) * 10) +
                                 0x8000) >> 0x10)) {
        uVar27 = *(int2 *)((int8)puRam000000011cdbb000 + 0x1e) + 1;
        *(uint2 *)((int8)puRam000000011cdbb000 + 0x1e) = uVar27;
        if (uVar27 < *(uint2 *)((int8)param_1 + 0x32)) goto code_r0x00011cdba52c;
        *(xunknown2 *)(puVar18 + 7) = 0;
        *puVar18 = 0;
        iVar24 = *param_1;
        uVar23 = 0;
        goto code_r0x00011cdba4ec;
      }
    }
    *(xunknown2 *)((int8)puRam000000011cdbb000 + 0x1e) = 0;
    goto code_r0x00011cdba52c;
  }
  iVar24 = *param_1;
  if (uVar16 != 7) {
    uVar23 = 0;
    if (uVar16 == 0) goto code_r0x00011cdba4ec;
    goto joined_r0x00011cdba5e0;
  }
  *(xunknown2 *)(puRam000000011cdbb000 + 7) = 0;
  *puVar18 = 0;
  uVar23 = 0;
code_r0x00011cdba4ec:
  iVar15 = *(int4 *)(iVar24 + 0xc);
  uVar16 = uVar23;
  if (iVar15 == 0) goto code_r0x00011cdba4f4;
code_r0x00011cdba588:
  puVar18 = puRam000000011cdbb000;
  if (iVar15 == 1) goto code_r0x00011cdba514;
  iVar14 = (int2)puRam000000011cdbb000[7];
  if ((iVar15 == 3 & *(uint1 *)(param_1[4] + 4)) == 0) {
    *(uint2 *)(puRam000000011cdbb000 + 7) = iVar14 + 1U;
    puVar21 = puRam000000011cdbb000;
    if ((uint2)(iVar14 + 1U) < *(uint2 *)(param_1 + 6) || *(uint2 *)(param_1 + 6) == 0xffff) {
      uVar16 = *puVar18;
      puVar18 = puRam000000011cdbb000;
      goto joined_r0x00011cdba5e0;
    }
    if (uVar16 != 0) {
      func_0x00011d3c1460(puVar18[0xc] - 1 < 4,puVar18[0xc],xRam000000011cdbb008,0x180);
      puVar21 = puRam000000011cdbb000;
      uVar16 = puVar18[0xc];
      if (uVar16 == 3) {
        if (*puVar18 != 3) goto code_r0x00011cdbaf74;
      }
      else if (uVar16 < 4) {
        if (uVar16 == 1) {
          if (*puVar18 != 1) {
code_r0x00011cdbaf74:
            *(xunknown2 *)(puRam000000011cdbb000 + 8) = 0;
            *(xunknown8 *)(puVar21 + 9) = xRam000000011cdbb018;
            puVar21[0xe] = 0;
            puVar21[0xf] = 0;
          }
        }
        else if (uVar16 < 2) {
          if (*puVar18 != 0) {
code_r0x00011cdbaf10:
            *(xunknown2 *)(puRam000000011cdbb000 + 7) = 0;
          }
        }
        else if (*puVar18 != 2) goto code_r0x00011cdbaf74;
      }
      else if (uVar16 == 6) {
        if (*puVar18 != 6) {
          puVar18[0xc] = 0;
          puVar18[0xd] = 0xff800000;
        }
      }
      else if (uVar16 < 7) {
        if ((uVar16 == 4) && (*puRam000000011cdbb000 != 4)) goto code_r0x00011cdbaf74;
      }
      else if (uVar16 == 7) {
        if (*puRam000000011cdbb000 != 7) goto code_r0x00011cdbaf10;
      }
      else if ((uVar16 == 8) && (*puRam000000011cdbb000 != 8)) {
        *(xunknown2 *)((int8)puRam000000011cdbb000 + 0x1e) = 0;
        puVar21[0xc] = 0;
        puVar21[0xd] = 0xff800000;
      }
      *puRam000000011cdbb000 = uVar16;
      puVar18 = puRam000000011cdbb000;
      goto joined_r0x00011cdba5e0;
    }
    puVar18 = puRam000000011cdbb000;
    if ((*(char *)((int8)param_1 + 0x2c) == '\0') &&
       ((*(char *)((int8)param_1 + 0x2d) != '\0' || (*(char *)((int8)param_1 + 0x34) == -1)))) {
      *(xunknown2 *)(puRam000000011cdbb000 + 8) = 0;
      uVar16 = 3;
      *(xunknown8 *)(puVar21 + 9) = xRam000000011cdbb018;
      puVar18[0xe] = 0;
      puVar18[0xf] = 0;
    }
    else {
      *(xunknown2 *)(puRam000000011cdbb000 + 8) = 0;
      uVar16 = 1;
      *(xunknown8 *)(puVar21 + 9) = xRam000000011cdbb018;
      puVar18[0xe] = 0;
      puVar18[0xf] = 0;
    }
    *(xunknown2 *)(puVar21 + 2) = 0;
    *puVar21 = uVar16;
    puVar21[1] = 0xff800000;
    puVar21[0xc] = 0;
    puVar21[0xd] = 0xff800000;
code_r0x00011cdba5fc:
    iVar24 = *param_1;
    iVar26 = param_1[1];
    uVar23 = *(uint4 *)(iVar24 + 0xc);
    if (1 < uVar23) {
      *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
code_r0x00011cdba618:
      puVar18 = puRam000000011cdbb000;
      if (1 < uVar16 - 5) {
        *(xunknown2 *)(puRam000000011cdbb000 + 8) = 0;
        *(xunknown8 *)(puVar18 + 9) = xRam000000011cdbb018;
      }
      goto code_r0x00011cdba63c;
    }
    iVar14 = (int2)puRam000000011cdbb000[8];
    bVar1 = false;
    if (iVar14 == 0) {
code_r0x00011cdba7e0:
      if (*(int8 *)(puRam000000011cdbb000 + 0xe) == 0) {
code_r0x00011cdbaa14:
        *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
      }
      else {
        iVar19 = ((uint8)*(uint1 *)(iVar24 + 5) + 0x1858) * 4;
        iVar15 = *(int4 *)(iVar26 + iVar19 + 0xc);
        iVar8 = *(int4 *)(*(int8 *)(puRam000000011cdbb000 + 0xe) + iVar19 + 0xc);
        if (uVar16 == 1 || uVar16 == 4) {
          if ((iVar8 < iVar15) && (*(int4 *)(iVar24 + 8) < iVar8)) {
            *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
joined_r0x00011cdbad18:
            if (bVar1) goto code_r0x00011cdba63c;
            goto code_r0x00011cdba618;
          }
          goto code_r0x00011cdbaa14;
        }
        if ((1 < uVar16 - 2) || (iVar8 <= iVar15)) goto code_r0x00011cdbaa14;
        iVar15 = *(int4 *)(iVar24 + 8);
        *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
        if (iVar8 < iVar15) goto joined_r0x00011cdbad18;
      }
      iVar14 = 0;
      if (bVar1) goto code_r0x00011cdba63c;
    }
    else {
      *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
    }
code_r0x00011cdbaa20:
    puVar18 = puRam000000011cdbb000;
    uVar27 = iVar14 + 1;
    uVar6 = (uint4)uVar27;
    *(uint2 *)(puRam000000011cdbb000 + 8) = uVar27;
    uVar5 = puVar18[9] + *(int4 *)(iVar20 + 8);
    puVar18[9] = uVar5;
    puVar18 = puRam000000011cdbb000;
    if ((int4)uVar5 < 0) {
      uVar11 = 0;
      if (uVar6 != 0) {
        uVar11 = (int4)(uVar5 - (((int4)(uVar6 + 1) >> 1) + -1)) / (int4)uVar6;
      }
    }
    else {
      uVar11 = 0;
      if (uVar6 != 0) {
        uVar11 = (uVar5 + (uVar27 >> 1)) / uVar6;
      }
    }
    puRam000000011cdbb000[10] = uVar11;
    if (uVar6 < 2) goto code_r0x00011cdba63c;
    if (1 < uVar16 - 5) {
      puVar18[0xc] = uVar16;
      puVar18[0xd] = *(uint4 *)(param_1 + 5);
    }
    *puRam000000011cdbb000 = 5;
code_r0x00011cdbaa8c:
    cVar13 = func_0x00011cdba110(param_1);
    puVar18 = puRam000000011cdbb000;
    if (cVar13 != '\0') {
      *(xunknown2 *)(puRam000000011cdbb000 + 7) = 0;
      *puVar18 = 7;
code_r0x00011cdba52c:
      *param_2 = 0;
      *(xunknown4 *)(param_2 + 4) = 0xff800000;
      return;
    }
code_r0x00011cdbad88:
    *param_2 = 1;
code_r0x00011cdba6b0:
    uVar23 = puRam000000011cdbb000[10];
    puVar21 = puRam000000011cdbb000;
    if (uVar23 != 0xff800000) {
      uVar16 = *puVar17;
      if (((int4)uVar16 < (int4)uVar23) && (uVar16 = puVar17[1], (int4)uVar23 < (int4)puVar17[1])) {
        uVar16 = uVar23;
      }
      puRam000000011cdbb000[1] = uVar16;
      goto code_r0x00011cdba6ec;
    }
  }
  else {
    uVar16 = *puRam000000011cdbb000;
    if (iVar14 != 0) {
      *(int2 *)(puRam000000011cdbb000 + 7) = iVar14 + -1;
      puVar18 = puRam000000011cdbb000;
    }
joined_r0x00011cdba5e0:
    puRam000000011cdbb000 = puVar18;
    if (5 < uVar16 - 1) goto code_r0x00011cdba52c;
    if (puVar18[0xc] != uVar16) goto code_r0x00011cdba5fc;
    iVar24 = param_1[5];
    func_0x00011d3c1440(puVar18[0xd] != 0xff800000,xRam000000011cdbb008,0x308);
    puVar21 = puRam000000011cdbb000;
    if (puVar18[0xc] - 2 < 2) {
      bVar1 = (int4)puVar18[0xd] <= (int4)iVar24;
    }
    else {
      bVar1 = (int4)iVar24 <= (int4)puVar18[0xd];
    }
    iVar24 = *param_1;
    iVar26 = param_1[1];
    uVar23 = *(uint4 *)(iVar24 + 0xc);
    if (uVar23 < 2) {
      iVar14 = (int2)puRam000000011cdbb000[8];
      if (iVar14 == 0) {
        uVar16 = *puRam000000011cdbb000;
        goto code_r0x00011cdba7e0;
      }
      *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
      uVar16 = *puVar21;
      if (bVar1) goto code_r0x00011cdba63c;
      goto code_r0x00011cdbaa20;
    }
    uVar16 = *puRam000000011cdbb000;
    *(int8 *)(puRam000000011cdbb000 + 0xe) = iVar26;
    if (!bVar1) goto code_r0x00011cdba618;
code_r0x00011cdba63c:
    if (((*(char *)((int8)param_1 + 0x2e) != '\0') && ((uVar16 - 2 & 0xfffffffd) == 0)) && (uVar23 != 6)) {
      iVar20 = param_1[2];
      uVar23 = (uint4)*(uint1 *)(iVar20 + 0x44);
      if (*(uint1 *)(iVar20 + 0x44) != 0) {
        uStack_20 = 0;
        uVar27 = 0;
        do {
          iVar24 = iVar20 + (uint8)uStack_20 * 4;
          uVar22 = *(uint1 *)(iVar24 + 0x36);
          uStack_38 = (uint4)*(uint1 *)(iVar24 + 0x34);
          if (uVar22 < 0xd) {
            uStack_38 = (uStack_38 - (uVar22 >> 1)) - 6;
            uVar22 = *(uint1 *)(iVar26 + 0x7af1);
            if ((int4)uStack_38 < (int4)(uint4)uVar22) {
              uStack_38 = (uint4)uVar22;
            }
            iVar15 = (uint4)*(uint1 *)(iVar26 + 0x7af3) + (uint4)uVar22 + -1;
            if ((int4)(uStack_38 + 0xc) < iVar15) {
              iVar15 = uStack_38 + 0xc;
            }
          }
          else {
            iVar15 = uVar22 + uStack_38 + -1;
          }
          uVar22 = *(uint1 *)(iVar24 + 0x37);
          uStack_44 = (uint4)*(uint1 *)(iVar24 + 0x35);
          if (uVar22 < 7) {
            uStack_44 = (uStack_44 - (uVar22 >> 1)) - 3;
            uVar22 = *(uint1 *)(iVar26 + 0x7af2);
            if ((int4)uStack_44 < (int4)(uint4)uVar22) {
              uStack_44 = (uint4)uVar22;
            }
            iStack_34 = (uint4)*(uint1 *)(iVar26 + 0x7af4) + (uint4)uVar22 + -1;
            if ((int4)(uStack_44 + 6) < iStack_34) {
              iStack_34 = uStack_44 + 6;
            }
          }
          else {
            iStack_34 = uVar22 + uStack_44 + -1;
          }
          if ((int4)uStack_44 <= iStack_34) {
            do {
              xVar12 = xRam000000011cdbb020;
              if ((int4)uStack_38 <= iVar15) {
                uVar16 = uStack_38;
                do {
                  uVar23 = uVar16 & 0xff;
                  func_0x00011d3c1460(uVar23 < 0x2a,uVar23,xVar12,0xc3);
                  func_0x00011d3c1460((uStack_44 & 0xff) < 0x14,(xunknown1)uStack_44,xVar12,0xc4);
                  uVar16 = uVar16 + 1;
                  xStack_8 = xRam000000011cdbb028;
                  uVar27 = *(int2 *)((int8)&xStack_8 +
                                    (uint8)*(uint4 *)(iVar26 + (uint8)((uStack_44 & 0xff) * 0x29 + uVar23) * 4 +
                                                     0x8114) * 2) + uVar27;
                } while ((int4)uVar16 <= iVar15);
              }
              uStack_44 = uStack_44 + 1;
            } while ((int4)uStack_44 <= iStack_34);
            uVar23 = (uint4)*(uint1 *)(iVar20 + 0x44);
          }
          uStack_20 = uStack_20 + 1 & 0xff;
        } while (uStack_20 < uVar23);
        if ((uint2)puRam000000011cdbb000[2] < uVar27) {
          *(uint2 *)(puRam000000011cdbb000 + 2) = uVar27;
          puVar18 = puRam000000011cdbb000;
          uVar23 = *(uint4 *)(iVar7 + 0x6250);
          uVar16 = *puVar17;
          if (((int4)uVar16 < (int4)uVar23) && (uVar16 = puVar17[1], (int4)uVar23 < (int4)puVar17[1])) {
            uVar16 = uVar23;
          }
          puRam000000011cdbb000[1] = uVar16;
          uVar16 = *puVar18;
        }
        else {
          uVar16 = *puRam000000011cdbb000;
        }
      }
    }
    puVar18 = puRam000000011cdbb000;
    puVar21 = puVar17;
    if (uVar16 == 3) {
      if (*(char *)((int8)param_1 + 0x2d) != '\0') {
        *(xunknown2 *)(puRam000000011cdbb000 + 8) = 0;
        xVar12 = xRam000000011cdbb018;
        *puVar18 = 4;
        *(xunknown8 *)(puVar18 + 9) = xVar12;
        puVar18[0xe] = 0;
        puVar18[0xf] = 0;
        *param_2 = 1;
        goto code_r0x00011cdbad80;
      }
code_r0x00011cdbaeb0:
      *param_2 = 1;
code_r0x00011cdbae48:
      uVar16 = *puVar17;
      goto code_r0x00011cdba6ec;
    }
    if (3 < uVar16) {
      if (uVar16 == 5) goto code_r0x00011cdbaa8c;
      if (uVar16 < 5) {
        if (*(char *)((int8)param_1 + 0x2c) != '\0') goto code_r0x00011cdba670;
        goto code_r0x00011cdbae5c;
      }
      if (uVar16 != 6) {
        func_0x00011d3c1460(0,uVar16,xRam000000011cdbb008,0x248);
        uVar16 = *puRam000000011cdbb000;
        if (5 < uVar16 - 1) goto code_r0x00011cdba52c;
        *param_2 = 1;
        if (1 < uVar16) {
          if (uVar16 < 4) goto code_r0x00011cdbae48;
          if (uVar16 - 5 < 2) goto code_r0x00011cdba6b0;
        }
        goto code_r0x00011cdbad80;
      }
      cVar13 = func_0x00011cdba110(param_1);
      if (cVar13 != '\0') goto code_r0x00011cdba88c;
      goto code_r0x00011cdbad88;
    }
    if (uVar16 != 1) {
      if (uVar16 < 2) goto code_r0x00011cdba52c;
      if (*(char *)((int8)param_1 + 0x2d) == '\0') goto code_r0x00011cdbaeb0;
code_r0x00011cdba670:
      if ((*(char *)((int8)param_1 + 0x2e) == '\0') || (puRam000000011cdbb000[1] == 0xff800000)) {
code_r0x00011cdba88c:
        puVar18 = puRam000000011cdbb000;
        *(xunknown2 *)((int8)puRam000000011cdbb000 + 0x1e) = 0;
        puVar18[0xc] = 0;
        puVar18[0xd] = 0xff800000;
        *puVar18 = 8;
        goto code_r0x00011cdba52c;
      }
      puRam000000011cdbb000[0xc] = 0;
      puVar18[0xd] = 0xff800000;
      *puVar18 = 6;
      *param_2 = 1;
      goto code_r0x00011cdba6b0;
    }
    if (*(char *)((int8)param_1 + 0x2c) != '\0') {
      *(xunknown2 *)(puRam000000011cdbb000 + 8) = 0;
      xVar12 = xRam000000011cdbb018;
      *puVar18 = 2;
      *(xunknown8 *)(puVar18 + 9) = xVar12;
      puVar18[0xe] = 0;
      puVar18[0xf] = 0;
      *param_2 = 1;
      goto code_r0x00011cdbae48;
    }
code_r0x00011cdbae5c:
    *param_2 = 1;
  }
code_r0x00011cdbad80:
  uVar16 = puVar21[1];
code_r0x00011cdba6ec:
  *(uint4 *)(param_2 + 4) = uVar16;
  return;
}
