
xunknown8 F_288230(int8 param_1,int8 param_2,int4 param_3)

{
  int8 iVar1;
  uint1 uVar2;
  int2 iVar3;
  int2 iVar4;
  xunknown2 xVar5;
  char cVar6;
  char cVar7;
  uint2 uVar8;
  bool bVar9;
  xunknown1 xVar10;
  int4 iVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint1 *puVar14;
  xunknown8 xVar15;
  int8 iVar16;
  char *pcVar17;
  char *pcVar18;
  int4 iVar19;
  uint1 *puVar20;
  int4 iVar21;
  int8 iVar22;
  uint8 uVar23;
  int8 iVar24;
  int8 iVar25;
  int8 extraout_x8;
  int8 extraout_x8_00;
  int8 extraout_x8_01;
  int8 iVar26;
  int8 extraout_x8_02;
  int8 extraout_x8_03;
  int8 extraout_x8_04;
  int4 extraout_w9;
  int4 extraout_w9_00;
  int4 extraout_w10;
  int4 extraout_w10_00;
  int4 extraout_w10_01;
  uint4 extraout_w11;
  uint4 extraout_w11_00;
  uint8 uVar27;
  uint8 extraout_x11;
  uint8 uVar28;
  uint8 extraout_x12;
  uint8 extraout_x12_00;
  uint8 extraout_x12_01;
  uint4 uVar29;
  xunknown2 xStack_16;
  uint1 uStack_14;
  uint2 uStack_12;
  uint2 uStack_10;
  uint2 uStack_e;
  uint2 uStack_c;
  uint2 uStack_a;
  uint2 uStack_8;
  uint2 uStack_6;
  uint2 uStack_4;
  xunknown2 xStack_2;
  
  *(int4 *)(param_1 + 0x78) = param_3;
  if (param_3 == 0) {
    *(xunknown4 *)(param_1 + 0x878) = 0;
  }
  uVar29 = 0;
  iVar1 = param_1 + 0xaa;
code_r0x00011f03e264:
  iVar25 = 1;
code_r0x00011f03e26c:
  while( true ) {
    if (param_3 == 0) {
      iVar11 = *(int4 *)(param_1 + 100);
    }
    else {
      iVar11 = *(int4 *)(param_1 + 0x7c);
    }
    if (iVar11 < 1) {
      *(xunknown4 *)(param_1 + 0x78) = 0;
      return 0;
    }
    uVar23 = 0;
    iVar11 = F_2881A0(param_1,1);
    if (iVar11 == 0xfa) {
      *(xunknown4 *)(param_1 + 0xa4) = 0;
      uVar13 = F_2881A0(param_1,1);
      uVar12 = -(uVar13 & 1);
      if (-1 < (int4)uVar13) {
        uVar12 = uVar13 & 1;
      }
      if (uVar12 == 1) {
        uVar13 = uVar13 + 1;
      }
      *(uint4 *)(param_1 + 0xb8) = uVar13;
      if (0 < (int4)uVar13) {
        iVar25 = 1;
        do {
          xVar10 = F_2881A0(param_1,1);
          *(xunknown1 *)(param_1 + iVar25 + 0xbb) = xVar10;
          iVar11 = (int4)iVar25;
          iVar25 = iVar25 + 1;
        } while (iVar11 < *(int4 *)(param_1 + 0xb8));
      }
      iVar11 = F_2881A0(param_1,2);
      *(int4 *)(param_1 + 0xc4) = iVar11;
      if (param_3 != 0) {
        iVar19 = *(int4 *)(param_1 + 0x80);
        *(int4 *)(param_1 + 0x7c) = *(int4 *)(param_1 + 0x7c) - iVar11;
        *(int4 *)(param_1 + 0x80) = iVar11 + iVar19;
        *(int4 *)(param_1 + 200) = iVar19;
        if (param_2 != 0) {
          iVar19 = ((int4)*(int2 *)(param_2 + 4) - (int4)*(int2 *)(param_2 + 0xc)) * *(int4 *)(param_1 + 0xd4);
          iVar11 = iVar19 + 0xff;
          if (-1 < iVar19) {
            iVar11 = iVar19;
          }
          *(int4 *)(param_1 + 0xf0) = iVar11 >> 8;
          iVar19 = ((int4)*(int2 *)(param_2 + 6) - (int4)*(int2 *)(param_2 + 0xe)) * *(int4 *)(param_1 + 0xd8);
          iVar11 = iVar19 + 0xff;
          if (-1 < iVar19) {
            iVar11 = iVar19;
          }
          *(int4 *)(param_1 + 0xf4) = iVar11 >> 8;
          xVar15 = func_0x00011f041cc0(param_1 + 0x88);
          iVar11 = *(int4 *)(param_1 + 0x878);
          *(xunknown8 *)(param_1 + 0xf0) = 0;
          goto code_r0x00011f03e55c;
        }
        goto code_r0x00011f03e554;
      }
      iVar19 = *(int4 *)(param_1 + 0x68);
      *(int4 *)(param_1 + 100) = *(int4 *)(param_1 + 100) - iVar11;
      *(int4 *)(param_1 + 0x68) = iVar11 + iVar19;
      *(int4 *)(param_1 + 200) = iVar19;
      xVar15 = func_0x00011f041cc0(param_1 + 0x88);
      iVar11 = *(int4 *)(param_1 + 0x878);
      goto code_r0x00011f03e55c;
    }
    if (iVar11 == 0xfc) break;
    if (iVar11 == 0xfd) goto code_r0x00011f03e690;
    iVar26 = extraout_x8;
    if (iVar11 == 0xff) {
      iVar11 = F_2881A0(param_1,2);
      iVar26 = extraout_x8_04;
    }
    if (iVar11 < *(int4 *)(param_1 + 0x10)) {
      bVar9 = *(int4 *)(param_1 + 0x38) == 0x102;
      iVar24 = iVar25;
      if (bVar9) {
        iVar24 = 2;
      }
      iVar19 = 2;
      if (bVar9) {
        iVar19 = 3;
      }
      iVar11 = *(int4 *)(param_1 + 0x1c) + iVar11 * iVar19;
      iVar16 = *(int8 *)(param_1 + 8);
      iVar22 = iVar16 + iVar24 + iVar11;
      uVar8 = CONCAT11(*(xunknown1 *)(iVar16 + iVar24 + iVar11),*(xunknown1 *)(iVar22 + -1));
      uVar13 = (uint4)uVar8;
      if (iVar19 == 3) {
        uVar13 = (uint4)CONCAT21(uVar8,*(xunknown1 *)(iVar22 + -2));
        iVar24 = iVar24 + (iVar11 + 3);
        iVar22 = iVar16 + iVar24;
        uVar12 = (uint4)CONCAT21(CONCAT11(*(xunknown1 *)(iVar16 + iVar24),*(xunknown1 *)(iVar22 + -1)),
                                 *(xunknown1 *)(iVar22 + -2));
      }
      else {
        iVar24 = iVar24 + (iVar11 + 2);
        uVar12 = (uint4)CONCAT11(*(xunknown1 *)(iVar16 + iVar24),*(xunknown1 *)(iVar16 + iVar24 + -1));
      }
      if ((int4)(uVar12 - uVar13) < 1) goto code_r0x00011f03e5ac;
      iVar11 = uVar13 + *(int4 *)(param_1 + 0x20);
      uVar2 = *(uint1 *)(iVar16 + iVar11);
      iVar19 = (int4)(uint4)uVar2 >> 4;
      *(int4 *)(param_1 + 0xa4) = iVar19;
      *(uint4 *)(param_1 + 0xb8) = uVar2 & 0xf;
      uVar29 = (uint4)*(uint1 *)(iVar16 + iVar11 + 1);
      *(uint4 *)(param_1 + 0xc4) = (uVar12 - uVar13) + -2;
      *(int4 *)(param_1 + 200) = iVar11 + 2;
      if (iVar19 != 0) goto code_r0x00011f03e5b8;
    }
    else {
code_r0x00011f03e5ac:
      if (0 < *(int4 *)(param_1 + 0xa4)) {
code_r0x00011f03e5b8:
        uVar28 = (uint8)(uVar29 != 0);
        iVar11 = 1;
        uVar27 = 1;
        do {
          uVar13 = (uint4)uVar27;
          iVar19 = (int4)uVar23;
          if ((int4)uVar28 == 0 || 3 < iVar19 - 1U) {
            xVar10 = F_2881A0(param_1,1);
            *(xunknown1 *)(param_1 + extraout_w9 + 0xa8) = xVar10;
            xVar10 = F_2881A0(param_1,1);
            *(xunknown1 *)(param_1 + extraout_w10 + 0xa8) = xVar10;
            iVar26 = extraout_x8_01;
            uVar27 = extraout_x11;
            uVar28 = extraout_x12;
            iVar11 = extraout_w10;
          }
          else {
            if ((uVar13 & uVar29) == 0) {
              xVar10 = F_2881A0(param_1,1);
              *(xunknown1 *)(param_1 + extraout_w9_00 + 0xa8) = xVar10;
              iVar26 = extraout_x8_03;
              uVar28 = extraout_x12_01;
              uVar13 = extraout_w11_00;
              iVar11 = extraout_w10_01;
            }
            else {
              *(xunknown1 *)(param_1 + iVar19 * 2 + 0xa8) = *(xunknown1 *)(param_1 + (iVar11 + -3) + 0xa8);
            }
            if ((uVar29 & uVar13 << 1) == 0) {
              xVar10 = F_2881A0(param_1,1);
              *(xunknown1 *)(param_1 + extraout_w10_00 + 0xa8) = xVar10;
              uVar27 = (uint8)((extraout_w11 & 0x3fff) << 2);
              iVar26 = extraout_x8_02;
              uVar28 = extraout_x12_00;
              iVar11 = extraout_w10_00;
            }
            else {
              *(xunknown1 *)(param_1 + iVar11 + 0xa8) = *(xunknown1 *)(param_1 + (iVar11 + -2) + 0xa8);
              uVar27 = (uint8)((uVar13 & 0x3fff) << 2);
            }
          }
          uVar23 = (uint8)(iVar19 + 1U);
          iVar11 = iVar11 + 2;
        } while ((int4)(iVar19 + 1U) < *(int4 *)(param_1 + 0xa4));
      }
    }
    iVar11 = *(int4 *)(param_1 + 0xb8);
    if (0 < iVar11) {
      iVar24 = 1;
      do {
        xVar10 = F_2881A0(param_1,1);
        *(xunknown1 *)(param_1 + iVar24 + 0xbb) = xVar10;
        iVar19 = (int4)iVar24;
        iVar24 = iVar24 + 1;
        iVar11 = *(int4 *)(param_1 + 0xb8);
        iVar26 = extraout_x8_00;
      } while (iVar19 < iVar11);
    }
    if (param_2 != 0) {
      if ((*(int2 *)(param_2 + 0x14) != 0x80) && (0 < iVar11)) {
        iVar21 = (uint4)*(uint1 *)(param_1 + 0xbc) * (int4)*(int2 *)(param_2 + 0x14);
        iVar19 = iVar21 + 0x40;
        iVar21 = iVar21 + 0xbf;
        if (-1 < iVar19) {
          iVar21 = iVar19;
        }
        *(char *)(param_1 + 0xbc) = (char)(iVar21 >> 7);
        if (iVar11 != 1) {
          puVar14 = (uint1 *)(param_1 + 0xbd);
          do {
            iVar21 = (uint4)*puVar14 * (int4)*(int2 *)(param_2 + 0x14);
            iVar19 = iVar21 + 0x40;
            iVar21 = iVar21 + 0xbf;
            if (-1 < iVar19) {
              iVar21 = iVar19;
            }
            puVar20 = puVar14 + 1;
            *puVar14 = (uint1)(iVar21 >> 7);
            puVar14 = puVar20;
          } while ((uint1 *)((uint8)(iVar11 - 2) + iVar26) != puVar20);
        }
      }
      iVar3 = *(int2 *)(param_2 + 0x10);
      iVar4 = *(int2 *)(param_2 + 0x12);
      iVar11 = *(int4 *)(param_1 + 0xa4);
      if (0 < iVar11) {
        puVar14 = (uint1 *)(param_1 + 0xa8);
        iVar19 = (int4)iVar3;
        iVar21 = (int4)iVar4;
        while( true ) {
          cVar6 = '\0';
          if (iVar19 != 0) {
            cVar6 = (char)((int4)((int4)iVar3 +
                                 ((uint4)puVar14[1] - (int4)*(int2 *)(param_2 + 0xc)) * (int4)*(int2 *)(param_2 + 8))
                          / iVar19);
          }
          xVar5 = *(xunknown2 *)(param_2 + 4);
          cVar7 = '\0';
          if (iVar21 != 0) {
            cVar7 = (char)((int4)((int4)iVar4 +
                                 ((uint4)*puVar14 - (int4)*(int2 *)(param_2 + 0xe)) * (int4)*(int2 *)(param_2 + 10)) /
                          iVar21);
          }
          *puVar14 = (char)*(xunknown2 *)(param_2 + 6) + cVar7;
          puVar14[1] = (char)xVar5 + cVar6;
          puVar14 = puVar14 + 2;
          if ((uint1 *)(iVar1 + (uint8)(iVar11 - 1) * 2) == puVar14) break;
          iVar19 = (int4)*(int2 *)(param_2 + 0x10);
          iVar21 = (int4)*(int2 *)(param_2 + 0x12);
        }
      }
    }
    uVar13 = *(uint4 *)(param_1 + 0x844);
    puVar14 = *(uint1 **)(param_1 + 0x868);
    if ((*(int4 *)(param_1 + 0x860) < 1) || (uVar2 = *puVar14, (int4)uVar13 < (int4)(uint4)uVar2))
    goto code_r0x00011f03e554;
    puVar20 = puVar14;
    while ((uVar13 != uVar2 || (uVar2 = puVar20[1], (uint4)uVar2 != *(uint4 *)(param_1 + 0x878)))) {
      if ((puVar14 + (uint8)(*(int4 *)(param_1 + 0x860) - 1) * 3 == puVar20) ||
         (uVar2 = puVar20[3], puVar20 = puVar20 + 3, (int4)uVar13 < (int4)(uint4)uVar2)) goto code_r0x00011f03e554;
    }
    uVar12 = (int4)(uint4)puVar20[2] >> 4;
    uVar13 = puVar20[2] & 0xf;
    *(uint4 *)(param_1 + 0x870) = uVar12;
    *(uint4 *)(param_1 + 0x874) = uVar13;
    cVar6 = (char)uVar13;
    if (uVar12 == 2) {
      iVar11 = *(int4 *)(param_1 + 0xa4);
      if (0 < iVar11) {
        pcVar18 = (char *)(param_1 + 0xa8);
        do {
          pcVar17 = pcVar18 + 2;
          *pcVar18 = cVar6 + *pcVar18;
          pcVar18 = pcVar17;
        } while ((char *)(iVar1 + (uint8)(iVar11 - 1) * 2) != pcVar17);
      }
      goto code_r0x00011f03e554;
    }
    if (2 < uVar12) {
      if (uVar12 == 3) {
        iVar11 = *(int4 *)(param_1 + 0xa4);
        if (0 < iVar11) {
          pcVar18 = (char *)(param_1 + 0xa9);
          do {
            pcVar17 = pcVar18 + 2;
            *pcVar18 = *pcVar18 - cVar6;
            pcVar18 = pcVar17;
          } while ((char *)(param_1 + 0xab + (uint8)(iVar11 - 1) * 2) != pcVar17);
        }
      }
      else if ((uVar12 == 4) && (iVar11 = *(int4 *)(param_1 + 0xa4), 0 < iVar11)) {
        pcVar18 = (char *)(param_1 + 0xa9);
        do {
          pcVar17 = pcVar18 + 2;
          *pcVar18 = cVar6 + *pcVar18;
          pcVar18 = pcVar17;
        } while ((char *)(param_1 + 0xab + (uint8)(iVar11 - 1) * 2) != pcVar17);
      }
      goto code_r0x00011f03e554;
    }
    if (uVar12 != 0) goto code_r0x00011f03e514;
    *(uint4 *)(param_1 + 0x878) = uVar2 + 1;
  }
  iVar11 = F_2881A0(param_1,2);
  if (iVar11 < *(int4 *)(param_1 + 0x14)) {
    iVar19 = iVar11 * 3 + *(int4 *)(param_1 + 0x24);
    iVar25 = (int8)iVar19 + 2;
    iVar26 = (int8)(iVar19 + 3) + 2;
    iVar22 = *(int8 *)(param_1 + 8);
    iVar24 = iVar22 + iVar25;
    uVar13 = (uint4)CONCAT21(CONCAT11(*(xunknown1 *)(iVar22 + iVar25),*(xunknown1 *)(iVar24 + -1)),
                             *(xunknown1 *)(iVar24 + -2));
    iVar25 = iVar22 + iVar26;
    iVar19 = CONCAT21(CONCAT11(*(xunknown1 *)(iVar22 + iVar26),*(xunknown1 *)(iVar25 + -1)),
                      *(xunknown1 *)(iVar25 + -2)) - uVar13;
    if (0 < iVar19) {
      iVar21 = uVar13 + *(int4 *)(param_1 + 0x28);
      iVar25 = iVar22 + iVar21;
      uStack_e = (uint2)*(uint1 *)(iVar25 + 2);
      uStack_10 = (uint2)*(uint1 *)(iVar25 + 1);
      xStack_16 = (xunknown2)iVar11;
      uStack_12 = (uint2)*(uint1 *)(iVar22 + iVar21);
      uStack_c = (uint2)*(uint1 *)(iVar25 + 3);
      xStack_2 = 0x80;
      *(int4 *)(param_1 + 0x7c) = iVar19 + -4;
      *(int4 *)(param_1 + 0x80) = iVar21 + 4;
      uStack_a = uStack_12;
      uStack_8 = uStack_10;
      uStack_6 = uStack_e;
      uStack_4 = uStack_c;
    }
  }
  uVar12 = F_2881A0(param_1,1);
  uVar13 = uVar12 & 0xff;
  uStack_14 = (uint1)uVar12;
  if (uVar13 == 0) {
    xVar15 = F_288230(param_1,0,1);
  }
  else {
    if ((uVar12 & 1) == 0) {
      if ((uVar13 >> 1 & 1) != 0) goto code_r0x00011f03e974;
code_r0x00011f03e7d0:
      if ((uVar13 >> 2 & 1) != 0) goto code_r0x00011f03e99c;
    }
    else {
      uStack_12 = F_2881A0(param_1,1);
      uStack_e = F_2881A0(param_1,1);
      uVar13 = (uint4)uStack_14;
      if ((uStack_14 >> 1 & 1) == 0) goto code_r0x00011f03e7d0;
code_r0x00011f03e974:
      uStack_10 = F_2881A0(param_1,1);
      uStack_c = F_2881A0(param_1,1);
      if ((uStack_14 >> 2 & 1) != 0) {
code_r0x00011f03e99c:
        xStack_2 = F_2881A0(param_1,1);
      }
    }
    xVar15 = F_288230(param_1,&xStack_16,1);
  }
  iVar11 = *(int4 *)(param_1 + 0x878) + -1;
  goto code_r0x00011f03e55c;
code_r0x00011f03e690:
  iVar11 = F_2881A0(param_1,2);
  *(int4 *)(param_1 + 100) = *(int4 *)(param_1 + 100) - iVar11;
  *(int4 *)(param_1 + 0x68) = *(int4 *)(param_1 + 0x68) + iVar11;
  *(int4 *)(param_1 + 0x878) = *(int4 *)(param_1 + 0x878) + 1;
  goto code_r0x00011f03e26c;
code_r0x00011f03e514:
  if ((uVar12 == 1) && (iVar11 = *(int4 *)(param_1 + 0xa4), 0 < iVar11)) {
    pcVar18 = (char *)(param_1 + 0xa8);
    do {
      pcVar17 = pcVar18 + 2;
      *pcVar18 = *pcVar18 - cVar6;
      pcVar18 = pcVar17;
    } while ((char *)(iVar1 + (uint8)(iVar11 - 1) * 2) != pcVar17);
  }
code_r0x00011f03e554:
  xVar15 = func_0x00011f041cc0(param_1 + 0x88);
  iVar11 = *(int4 *)(param_1 + 0x878);
code_r0x00011f03e55c:
  *(int4 *)(param_1 + 0x878) = iVar11 + 1;
  if ((int4)xVar15 != 0) {
    *(xunknown4 *)(param_1 + 0x78) = 0;
    return xVar15;
  }
  goto code_r0x00011f03e264;
}
