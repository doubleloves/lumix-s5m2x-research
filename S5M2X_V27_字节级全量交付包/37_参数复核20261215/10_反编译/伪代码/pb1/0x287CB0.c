
xunknown8 F_287CB0(int8 param_1,uint4 param_2,xunknown2 *param_3,xunknown2 *param_4,xunknown2 *param_5,
                  xunknown2 *param_6)

{
  int8 iVar1;
  uint1 uVar2;
  uint1 uVar3;
  xunknown1 xVar4;
  xunknown1 xVar5;
  int2 iVar6;
  uint2 uVar7;
  int4 iVar8;
  bool bVar9;
  uint4 uVar10;
  int4 iVar11;
  uint4 uVar12;
  int8 iVar13;
  uint4 uVar14;
  int8 iVar15;
  int8 iVar16;
  
  if (*(int4 *)(param_1 + 0x18) <= (int4)param_2) {
    return 0;
  }
  bVar9 = false;
  if (*(int4 *)(param_1 + 4) == 0) {
    uVar10 = *(uint4 *)(param_1 + 0x38);
    if (uVar10 != 0) goto code_r0x00011f03dd70;
code_r0x00011f03dcf8:
    iVar11 = param_2 * 3 + *(int4 *)(param_1 + 0x3c);
    iVar15 = (int8)iVar11 + 2;
    iVar16 = (int8)(iVar11 + 3) + 2;
    iVar13 = *(int8 *)(param_1 + 8);
    iVar1 = iVar13 + iVar15;
    uVar10 = (uint4)CONCAT21(CONCAT11(*(xunknown1 *)(iVar13 + iVar15),*(xunknown1 *)(iVar1 + -1)),
                             *(xunknown1 *)(iVar1 + -2));
    iVar15 = iVar13 + iVar16;
    uVar14 = 0;
    uVar12 = CONCAT21(CONCAT11(*(xunknown1 *)(iVar13 + iVar16),*(xunknown1 *)(iVar15 + -1)),
                      *(xunknown1 *)(iVar15 + -2)) - uVar10;
  }
  else {
    iVar11 = func_0x00011edd37b0(param_2,0);
    bVar9 = iVar11 == 0;
    uVar10 = *(uint4 *)(param_1 + 0x38);
    if (uVar10 == 0) goto code_r0x00011f03dcf8;
code_r0x00011f03dd70:
    if ((uVar10 & 0xfffffffd) != 0x100) {
      if (uVar10 != 0x101) {
        return 0;
      }
      iVar11 = (int4)param_2 >> 0x10;
      param_2 = param_2 & 0xffff;
      iVar6 = *(int2 *)(param_1 + 0x40);
      if (iVar11 == *(int4 *)(param_1 + 0x48)) {
        if (iVar6 != 0) {
          iVar15 = *(int8 *)(param_1 + 8);
code_r0x00011f03dfb8:
          uVar10 = (uint4)*(uint2 *)(param_1 + 0x50);
          iVar11 = *(int4 *)(param_1 + 0x58);
          goto code_r0x00011f03dfc0;
        }
        uVar7 = *(uint2 *)(param_1 + 0x5c);
        iVar11 = *(int4 *)(param_1 + 0x60);
code_r0x00011f03e0a8:
        if (uVar7 == 0) {
          return 0;
        }
        iVar15 = *(int8 *)(param_1 + 8);
        uVar10 = (uint4)uVar7;
        while( true ) {
          uVar14 = (int4)uVar10 >> 1;
          iVar8 = iVar11 + uVar14 * 6;
          iVar16 = iVar15 + iVar8;
          uVar12 = (uint4)CONCAT11(*(xunknown1 *)(iVar16 + 1),*(xunknown1 *)(iVar15 + iVar8));
          if (param_2 <= CONCAT11(*(xunknown1 *)(iVar15 + (iVar8 + 2) + 1),*(xunknown1 *)(iVar16 + 2)) &&
              uVar12 <= param_2) break;
          if (param_2 < uVar12) {
            uVar10 = uVar14;
            if (uVar14 == 0) {
              return 0;
            }
          }
          else {
            iVar11 = iVar8 + 6;
            uVar10 = uVar10 - (uVar14 + 1);
            if ((int4)uVar10 < 1) {
              return 0;
            }
          }
        }
        iVar11 = (uint4)CONCAT11(*(xunknown1 *)(iVar15 + (iVar8 + 4) + 1),*(xunknown1 *)(iVar16 + 4)) +
                 *(int4 *)(param_1 + 0x4c) + (param_2 - uVar12);
      }
      else {
        iVar15 = *(int8 *)(param_1 + 8);
        *(int4 *)(param_1 + 0x48) = iVar11;
        iVar11 = *(int4 *)(param_1 + 0x44) + iVar11 * 8;
        iVar16 = iVar15 + iVar11;
        uVar2 = *(uint1 *)(iVar16 + 3);
        uVar3 = *(uint1 *)(iVar16 + 2);
        xVar4 = *(xunknown1 *)(iVar16 + 1);
        xVar5 = *(xunknown1 *)(iVar15 + iVar11);
        iVar1 = iVar15 + (iVar11 + 4);
        *(uint4 *)(param_1 + 0x4c) =
             (uint4)*(uint1 *)(iVar1 + 2) << 0x10 | (uint4)*(uint1 *)(iVar1 + 3) << 0x18 |
             (uint4)CONCAT11(*(xunknown1 *)(iVar1 + 1),*(xunknown1 *)(iVar16 + 4));
        iVar11 = ((uint4)uVar3 << 0x10 | (uint4)uVar2 << 0x18 | (uint4)CONCAT11(xVar4,xVar5)) +
                 *(int4 *)(param_1 + 0x2c);
        if (iVar6 == 0) {
          uVar7 = CONCAT11(*(xunknown1 *)(iVar15 + iVar11 + 1),*(xunknown1 *)(iVar15 + iVar11));
          *(uint2 *)(param_1 + 0x5c) = uVar7;
          iVar11 = iVar11 + 2;
          *(int4 *)(param_1 + 0x60) = iVar11;
          goto code_r0x00011f03e0a8;
        }
        if (iVar6 != 1) goto code_r0x00011f03dfb8;
        uVar7 = CONCAT11(*(xunknown1 *)(iVar15 + iVar11 + 1),*(xunknown1 *)(iVar15 + iVar11));
        uVar10 = (uint4)uVar7;
        *(uint2 *)(param_1 + 0x50) = uVar7;
        *(uint2 *)(param_1 + 0x54) =
             CONCAT11(*(xunknown1 *)(iVar15 + (iVar11 + 2) + 1),*(xunknown1 *)(iVar15 + iVar11 + 2));
        iVar11 = iVar11 + 4;
        *(int2 *)(param_1 + 0x52) = (1 << (uint8)(uVar10 & 0x1f)) + -1;
        *(int4 *)(param_1 + 0x58) = iVar11;
code_r0x00011f03dfc0:
        iVar11 = iVar11 + ((int4)param_2 >> (uVar10 & 0x1f)) * 2;
        uVar10 = (uint4)CONCAT11(*(xunknown1 *)(iVar15 + iVar11 + 1),*(xunknown1 *)(iVar15 + iVar11));
        if (uVar10 == 0xffff) {
          return 0;
        }
        iVar11 = uVar10 + *(int4 *)(param_1 + 0x4c) + (*(uint2 *)(param_1 + 0x52) & param_2);
      }
      iVar11 = iVar11 * 3 + *(int4 *)(param_1 + 0x3c);
      iVar16 = (int8)iVar11 + 2;
      iVar1 = iVar15 + iVar16;
      uVar10 = (uint4)CONCAT21(CONCAT11(*(xunknown1 *)(iVar15 + iVar16),*(xunknown1 *)(iVar1 + -1)),
                               *(xunknown1 *)(iVar1 + -2));
      iVar16 = (int8)(iVar11 + 3) + 2;
      iVar1 = iVar15 + iVar16;
      iVar11 = CONCAT21(CONCAT11(*(xunknown1 *)(iVar15 + iVar16),*(xunknown1 *)(iVar1 + -1)),
                        *(xunknown1 *)(iVar1 + -2)) - uVar10;
      if (iVar11 == 0) {
        return 0;
      }
      *param_5 = 0;
      *param_3 = 0;
      *param_6 = 1000;
      *param_4 = 1000;
      uVar12 = iVar11 - 1;
      if (uVar12 == 0) {
        return 0;
      }
      iVar11 = uVar10 + *(int4 *)(param_1 + 0x30);
      uVar14 = (uint4)*(uint1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11);
      iVar11 = iVar11 + 1;
      goto code_r0x00011f03ddf4;
    }
    iVar11 = *(int4 *)(param_1 + 0x3c) + param_2 * 4;
    iVar16 = *(int8 *)(param_1 + 8);
    iVar15 = iVar16 + iVar11;
    uVar7 = CONCAT11(*(xunknown1 *)(iVar15 + 1),*(xunknown1 *)(iVar16 + iVar11));
    iVar16 = iVar16 + (iVar11 + 4);
    uVar14 = (int4)((uint4)*(uint1 *)(iVar15 + 2) << 0x10 | (uint4)*(uint1 *)(iVar15 + 3) << 0x18 | (uint4)uVar7) >>
             0x18;
    uVar10 = (uint4)CONCAT12(*(uint1 *)(iVar15 + 2),uVar7);
    uVar12 = CONCAT12(*(xunknown1 *)(iVar16 + 2),CONCAT11(*(xunknown1 *)(iVar16 + 1),*(xunknown1 *)(iVar15 + 4))) -
             uVar10;
  }
  if (uVar12 == 0) {
    return 0;
  }
  *param_5 = 0;
  *param_3 = 0;
  *param_6 = 1000;
  *param_4 = 1000;
  iVar11 = uVar10 + *(int4 *)(param_1 + 0x30);
code_r0x00011f03ddf4:
  if ((uVar14 & 1) != 0) {
    if (!bVar9) {
      *param_3 = CONCAT11(*(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11 + 1),
                          *(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11));
      *param_4 = CONCAT11(*(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)(iVar11 + 2) + 1),
                          *(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11 + 2));
    }
    uVar12 = uVar12 - 4;
    iVar11 = iVar11 + 4;
  }
  if ((uVar14 >> 1 & 1) != 0) {
    if (bVar9) {
      *param_5 = CONCAT11(*(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11 + 1),
                          *(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11));
      *param_6 = CONCAT11(*(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)(iVar11 + 2) + 1),
                          *(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar11 + 2));
    }
    uVar12 = uVar12 - 4;
    iVar11 = iVar11 + 4;
  }
  uVar10 = uVar12;
  if (uVar14 != 0) {
    iVar15 = *(int8 *)(param_1 + 8);
    uVar10 = (uint4)CONCAT11(*(xunknown1 *)(iVar15 + iVar11 + 1),*(xunknown1 *)(iVar15 + iVar11));
    iVar11 = iVar11 + 2;
    if (((bVar9) && (!((uVar14 & 4) == 0 || (int4)(uVar12 - uVar10) < 1))) &&
       (uVar14 = (uint4)CONCAT11(*(xunknown1 *)(iVar15 + (int4)(uVar10 + iVar11) + 1),
                                 *(xunknown1 *)(iVar15 + (int4)(uVar10 + iVar11))), uVar14 != 0)) {
      iVar11 = iVar11 + uVar10 + 2;
      uVar10 = uVar14;
    }
  }
  *(uint4 *)(param_1 + 100) = uVar10;
  *(int4 *)(param_1 + 0x68) = iVar11;
  return 1;
}
