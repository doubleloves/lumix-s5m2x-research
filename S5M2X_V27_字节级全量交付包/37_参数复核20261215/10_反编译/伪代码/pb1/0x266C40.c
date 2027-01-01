
void F_266C40(void)

{
  uint2 uVar1;
  int2 iVar2;
  xunknown1 xVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  char cVar7;
  char cVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  xunknown4 xVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint4 uVar18;
  int8 iVar19;
  int8 iVar20;
  uint2 *puVar21;
  xunknown8 xVar22;
  uint2 *puVar23;
  uint2 uVar24;
  uint4 uVar25;
  int4 iVar26;
  uint8 uVar27;
  uint4 uVar28;
  int4 iVar29;
  uint4 uVar30;
  uint2 *puVar31;
  uint2 uVar32;
  uint4 uStack_dc;
  xunknown2 xStack_d0;
  int8 iStack_c8;
  int2 iStack_b4;
  xunknown8 xStack_b0;
  xunknown2 xStack_92;
  xunknown2 xStack_90;
  xunknown2 xStack_8e;
  uint2 uStack_8c;
  xunknown2 xStack_8a;
  xunknown2 xStack_88;
  xunknown2 xStack_86;
  xunknown2 xStack_84;
  xunknown2 xStack_82;
  xunknown2 xStack_80;
  xunknown2 xStack_7e;
  xunknown2 xStack_7c;
  xunknown2 xStack_7a;
  uint2 uStack_78;
  xunknown1 xStack_76;
  uint2 uStack_58;
  int4 iStack_8;
  int2 iStack_4;
  xunknown1 xStack_2;
  
  uVar27 = 0;
  uVar9 = func_0x00011eef9de0();
  uVar9 = uVar9 & 0xffff;
  uVar10 = func_0x00011eef9e20();
  iStack_b4 = func_0x00011eef6a90(0);
  iVar19 = func_0x00011eea3360();
  uVar1 = *(uint2 *)(iVar19 + 0x4bec);
  xStack_92 = 0;
  xStack_90 = 0;
  xStack_8e = 0;
  uStack_8c = 0;
  xStack_8a = 0;
  xStack_88 = 0;
  xStack_86 = 0;
  xStack_84 = 0;
  while( true ) {
    iVar20 = func_0x00011eea3360();
    iVar19 = uVar27 * 0x10;
    bVar4 = *(int2 *)(*(int8 *)(iVar20 + 0x4bf8) + iVar19) != -1;
    iVar26 = (int4)uVar27;
    bVar6 = iVar26 != 0xff && bVar4;
    if (iVar26 == 0xff || !bVar4) {
      return;
    }
    iVar20 = func_0x00011eea3360();
    if (*(int2 *)(*(int8 *)(iVar20 + 0x4bf8) + iVar19) == 1) break;
    uVar27 = (uint8)(iVar26 + 1U & 0xff);
  }
  iVar20 = func_0x00011eea3360();
  puVar31 = *(uint2 **)(*(int8 *)(iVar20 + 0x4bf8) + iVar19 + 8);
  if (puVar31 == (uint2 *)0x0) {
    return;
  }
  uVar32 = *puVar31;
  if (uVar32 == 0xffff) {
    uVar28 = 0;
    uStack_dc = 6;
  }
  else {
    uVar28 = 0;
    uVar27 = 0;
    puVar23 = puVar31;
    uVar25 = 0;
    do {
      uVar11 = uVar25;
      if ((char)puVar23[1] != '\x01') {
        uVar11 = uVar28;
        if (uVar32 != uVar1) {
          uVar11 = uVar25;
        }
        uVar28 = uVar28 + 1 & 0xff;
      }
      uVar16 = (int4)uVar27 + 1U & 0xff;
      uVar27 = (uint8)uVar16;
      puVar23 = puVar31 + uVar27 * 8;
      uVar32 = puVar31[uVar27 * 8];
      uVar25 = uVar11;
    } while (uVar16 != 0xff && uVar32 != 0xffff);
    uVar28 = (uVar11 / 6) * 6 & 0xff;
    uStack_dc = (uVar11 / 6) * 6 + 6 & 0xff;
  }
  iVar19 = func_0x00011eea3360();
  bVar4 = false;
  if (*(int2 *)(iVar19 + 8) == 0x1004) {
    iVar19 = func_0x00011eea3360();
    cVar8 = func_0x00011ef083b0(*(xunknown8 *)(iVar19 + 0x4d90),0x1601);
    bVar4 = bVar6;
    if (cVar8 == -1) {
      iVar19 = func_0x00011eea3360();
      cVar8 = func_0x00011ef083b0(*(xunknown8 *)(iVar19 + 0x4d90),0x1600);
      bVar4 = cVar8 != -1;
    }
  }
  uVar25 = uVar9 - 0xb2 & 0xffff;
  iVar19 = func_0x00011eea3360();
  uVar11 = func_0x00011ef083b0(*(xunknown8 *)(iVar19 + 0x4d90),0x161a);
  xStack_d0 = (xunknown2)(uVar9 - 0xb2);
  if (((uVar11 & 0xff) == 0xff) ||
     (iVar19 = func_0x00011eea3360(),
     *(char *)(*(int8 *)(iVar19 + 0x4d90) + (uint8)(uVar11 & 0xff) * 0x10 + 2) != '\x04')) {
    iVar19 = func_0x00011eea3360();
    uVar11 = func_0x00011ef083b0(*(xunknown8 *)(iVar19 + 0x4d90),0x161b);
    if ((uVar11 & 0xff) == 0xff) {
      bVar5 = false;
    }
    else {
      iVar19 = func_0x00011eea3360();
      bVar5 = *(char *)(*(int8 *)(iVar19 + 0x4d90) + (uint8)(uVar11 & 0xff) * 0x10 + 2) == '\x04';
    }
    uVar11 = 0;
    if (bVar4) {
      uVar16 = func_0x00011eefce50(0x29b0,1);
      uVar11 = func_0x00011eef9e20();
      uVar11 = (uVar11 & 0xffff) + 0x44 & 0xffff;
      func_0x00011ef4a0c0((uVar25 * 2 + 0xac) - (uVar16 & 0xffff) >> 1 & 0xffff,uVar11,0x29b0,1,xRam000000011f01de28,0
                         );
    }
  }
  else {
    iVar19 = func_0x00011eea3360();
    uVar11 = func_0x00011ef083b0(*(xunknown8 *)(iVar19 + 0x4d90),0x161b);
    if ((uVar11 & 0xff) == 0xff) {
      bVar5 = false;
    }
    else {
      iVar19 = func_0x00011eea3360();
      bVar5 = *(char *)(*(int8 *)(iVar19 + 0x4d90) + (uint8)(uVar11 & 0xff) * 0x10 + 2) == '\x04';
    }
    uVar11 = func_0x00011eef9e20();
    uVar11 = (uVar11 & 0xffff) + 0x44 & 0xffff;
    func_0x00011ef3f410(&xStack_92,0x6f,xStack_d0,uVar11,0xac,0x14,0,0);
    iVar19 = func_0x00011eea3360();
    func_0x00011ef3efe0(0x6f,0,*(xunknown2 *)(iVar19 + 0x4d88),0x161a,0,xStack_92,xStack_90,xStack_8e,uStack_8c,0);
    xStack_86 = func_0x00011eefce50(0x29b0,2);
    xStack_84 = func_0x00011eefc3d0(0x29b0);
    func_0x00011ef3d0d0(&xStack_8a,&xStack_92);
    func_0x00011ef3f9c0(xStack_8a,xStack_88,0x29b0,2,0x6f,0,0);
  }
  uVar10 = (uVar10 & 0xffff) + 0x5c & 0xffff;
  if (uVar28 == 0) {
    uVar16 = 0;
    uVar27 = 0;
code_r0x00011f01cec8:
    if ((bVar6 && uVar16 < uStack_dc) && (uVar32 = puVar31[uVar27 * 8], uVar32 != 0xffff)) {
      iStack_b4 = iStack_b4 + -0x36;
      uVar28 = uVar9 - 0x5e & 0xffff;
      uVar30 = uVar9 - 0x76 & 0xffff;
      do {
        puVar23 = puVar31 + uVar27 * 8;
        if ((char)puVar23[1] != '\x01') {
          uVar16 = uVar16 + 1 & 0xff;
          if (uVar32 == 0) {
            uVar24 = 0x1604;
            cVar8 = '\x01';
            uVar12 = 0x3a73;
          }
          else {
            uVar24 = 0xffff;
            puVar21 = puRam000000011f01de30;
            iVar26 = 1;
            do {
              iVar29 = iVar26;
              puVar21 = puVar21 + 4;
              if (*puVar21 == 0xffff) {
                cVar8 = '\0';
                uVar12 = 0xffff;
                goto code_r0x00011f01cf70;
              }
              iVar26 = iVar29 + 1;
            } while (*puVar21 != uVar32);
            uVar12 = (uint4)puRam000000011f01de30[(int8)iVar29 * 4 + 1];
            cVar8 = (char)puRam000000011f01de30[(int8)iVar29 * 4 + 2];
            uVar24 = puRam000000011f01de30[(int8)iVar29 * 4 + 3];
          }
code_r0x00011f01cf70:
          if ((uint1)((char)puVar23[1] - 2U) < 2) {
            if ((uint2)(uVar32 - 0x1a) < 3) break;
            iVar26 = 3;
            if (cVar8 == '\0') {
              if (uVar32 == 2) {
                cVar8 = '\x01';
                uVar12 = 0x3a78;
                iVar26 = 3;
              }
              else {
                iVar26 = 1;
                puVar21 = puRam000000011f01de38;
                do {
                  iVar29 = iVar26;
                  puVar21 = puVar21 + 3;
                  if (*puVar21 == 0xffff) {
                    iVar26 = 3;
                    goto code_r0x00011f01cf98;
                  }
                  iVar26 = iVar29 + 1;
                } while (*puVar21 != uVar32);
                uVar12 = (uint4)puRam000000011f01de38[(int8)iVar29 * 3 + 1];
                cVar8 = (char)puRam000000011f01de38[(int8)iVar29 * 3 + 2];
                iVar26 = 3;
              }
            }
          }
          else {
            iVar19 = func_0x00011eea3360();
            iVar26 = 0;
            if (((*(int2 *)(iVar19 + 8) == 0x1004) && (*puVar23 == uVar1)) && (iVar26 = 2, cVar8 != '\0')) {
              cVar8 = '\x02';
              iVar26 = 2;
            }
          }
code_r0x00011f01cf98:
          func_0x00011ef3f410(&xStack_92,0x6f,xStack_d0,uVar10,0xac,0x2c,0,0);
          iVar19 = func_0x00011eea3360();
          uVar32 = uStack_8c;
          func_0x00011ef3efe0(0x6f,iVar26,*(xunknown2 *)(iVar19 + 0x4d88),uVar24,0,xStack_92,xStack_90,xStack_8e,
                              uStack_8c,0);
          if ((*puVar23 == uVar1) && (iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0x11c5) == '\x01')) {
            uVar17 = func_0x00011eefc3d0(0x11);
            iVar19 = func_0x00011eea3360();
            if ((((*(char *)(iVar19 + 0xe27) == '\x03') ||
                 ((iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0xe27) == '\x04' ||
                  (iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0xe27) == '\r')))) ||
                (iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0xe27) == '\x11')) ||
               (((iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0xe27) == '\x1e' ||
                 (iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0xe27) == '\x19')) ||
                (iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0xe27) == '\x1a')))) {
              bVar6 = true;
            }
            else {
              iVar19 = func_0x00011eea3360();
              bVar6 = *(char *)(iVar19 + 0xe27) == '\x1b';
            }
            uVar15 = func_0x00011efbe240(uVar1,xRam000000011f01de40,bVar6);
            if ((uVar15 & 0xffff) != 0xffff) {
              uVar18 = func_0x00011eef9de0();
              uVar13 = func_0x00011eefce50(uVar15,4);
              func_0x00011ef4a0e0(((uVar18 & 0xffff) - 0xb2) - (uVar13 & 0xffff) >> 1 & 0xffff,
                                  (uVar10 * 2 + 0x2c) - (uVar17 & 0xffff) >> 1 & 0xffff,uVar15,4,0xec,1,0);
            }
          }
          if (uVar12 != 0xffff) {
            uVar11 = func_0x00011eefc3d0(uVar12);
            uVar11 = (uVar10 * 2 + 0x2c) - (uVar11 & 0xffff) >> 1 & 0xffff;
            func_0x00011ef3f9c0(uVar9 - 0xae,uVar11,uVar12,cVar8,0x6f,iVar26,0);
          }
          uVar24 = *puVar23;
          if (iVar26 == 3) {
            if (uVar24 == 10) {
              cVar8 = '\x01';
code_r0x00011f01d60c:
              iVar19 = func_0x00011eea3360();
              xVar22 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + 0xe27),xRam000000011f01de60);
              uVar12 = (uint4)xVar22 & 0xffff;
              uVar17 = 0;
              uVar15 = func_0x00011eefce50(xVar22,1);
              uVar15 = (uVar25 * 2 + 0xac) - (uVar15 & 0xffff) >> 1 & 0xffff;
              iStack_c8 = 0;
              goto code_r0x00011f01d37c;
            }
          }
          else {
            cVar8 = (iVar26 == 2) + '\x01';
            if (uVar24 == 4) {
              iVar19 = func_0x00011eea3360();
              uVar17 = 0;
              uVar15 = uVar9 - 0x74 & 0xffff;
              if (*(char *)(iVar19 + 0xe21) != '\0') {
                uVar15 = uVar30;
              }
              iVar19 = func_0x00011eea3360();
              uVar12 = func_0x00011efbe240(*(xunknown1 *)(iVar19 + 0xe21),xRam000000011f01de48,0);
              uVar12 = uVar12 & 0xffff;
              iStack_c8 = 0;
code_r0x00011f01d37c:
              if (uVar12 != 0xffff) goto code_r0x00011f01d388;
code_r0x00011f01d568:
              iVar19 = func_0x00011eea3360();
              if (*(char *)(iVar19 + 0x5aab) == '\x02') {
                if ((*puVar23 - 0xe & 0xfffd) == 0) goto code_r0x00011f01d5b0;
              }
              else {
                uVar32 = *puVar23;
                if (uVar32 == 0x11) {
                  uVar12 = 0xffff;
                  goto code_r0x00011f01d440;
                }
code_r0x00011f01d588:
                if ((uVar32 & 0xfffd) == 0xd) {
                  uVar18 = uVar15 + uVar17;
                  goto code_r0x00011f01d3e8;
                }
              }
            }
            else {
              if (uVar24 == 6) {
                iVar19 = func_0x00011eea3360();
                uVar17 = 0;
                uVar15 = uVar9 - 0x74 & 0xffff;
                if (*(char *)(iVar19 + 0xe23) != '\0') {
                  uVar15 = uVar30;
                }
                iVar19 = func_0x00011eea3360();
                uVar12 = func_0x00011efbe240(*(xunknown1 *)(iVar19 + 0xe23),xRam000000011f01de50,0);
                uVar12 = uVar12 & 0xffff;
                iStack_c8 = 0;
                goto code_r0x00011f01d37c;
              }
              if (uVar24 == 7) {
                iVar19 = func_0x00011eea3360();
                uVar17 = 0;
                uVar15 = uVar9 - 0x74 & 0xffff;
                if (*(char *)(iVar19 + 0xe24) != '\0') {
                  uVar15 = uVar30;
                }
                iVar19 = func_0x00011eea3360();
                uVar12 = func_0x00011efbe240(*(xunknown1 *)(iVar19 + 0xe24),xRam000000011f01de58,0);
                uVar12 = uVar12 & 0xffff;
                iStack_c8 = 0;
                goto code_r0x00011f01d37c;
              }
              if (uVar24 == 10) goto code_r0x00011f01d60c;
              if ((uVar24 == 0xd) || (uVar24 == 0xe)) {
                func_0x00011f00ec10(&uStack_78);
                uVar12 = (uint4)uStack_58;
                uVar17 = 0;
                uVar15 = uVar9 - 0x62 & 0xffff;
                iStack_c8 = 0;
                goto code_r0x00011f01d37c;
              }
              if (uVar24 != 0xf) {
                if (uVar24 == 0x10) {
                  xStack_82 = 0;
                  xStack_80 = 0;
                  xStack_7e = 0;
                  xStack_7c = 0;
                  xStack_7a = 0;
                  func_0x00011f00ec10(&uStack_78);
                  xVar3 = xStack_2;
                  iVar29 = (int4)iStack_4;
                  iVar19 = func_0x00011eea3360();
                  if (*(int2 *)(iVar19 + 0x632a) != -0x8000) {
                    if (iVar26 == 2) {
                      xStack_b0 = xRam000000011f01de68;
                    }
                    else {
                      xStack_b0 = xRam000000011f01de70;
                    }
                    uVar11 = uVar10 * 2 + 0xe >> 1;
                    uVar12 = func_0x00011eefce50(0x404c,1);
                    iStack_c8._0_4_ = (uVar9 - 0xad) + (uVar12 & 0xffff);
                    xVar14 = func_0x00011efb6630(iVar29,xVar3,&xStack_82);
                    goto code_r0x00011f01d4fc;
                  }
                  goto code_r0x00011f01da68;
                }
                uVar15 = uVar28;
                if (uVar24 == 0x11) {
                  func_0x00011f0082c0(&uStack_78);
                  uVar12 = (uint4)uStack_78;
                  if (uVar12 == 0) {
                    uVar12 = 0x12be;
                  }
                  cVar7 = func_0x00011eec4cd0();
                  uVar17 = 0;
                  if (cVar7 == '\0') {
                    iStack_c8 = 0;
                  }
                  else {
                    uVar17 = func_0x00011eefce50(0x1579,1);
                    iStack_c8._0_4_ = (uVar9 - 0xad) + (uVar17 & 0xffff) & 0xffff;
                    uVar17 = func_0x00011eefce50(uVar12,xStack_76);
                    uVar17 = uVar17 & 0xffff;
                    uVar15 = (uVar25 + 0xac + (uint4)iStack_c8) - (uVar17 + 0xe) >> 1 & 0xffff;
                    iStack_c8 = 0;
                  }
                }
                else if (uVar24 == 0x14) {
                  iVar19 = func_0x00011eea3360();
                  uVar17 = 0;
                  uVar15 = uVar9 - 0x74 & 0xffff;
                  if (*(char *)(iVar19 + 0x1bd6) != '\0') {
                    uVar15 = uVar30;
                  }
                  iVar19 = func_0x00011eea3360();
                  uVar12 = func_0x00011efbe240(*(xunknown1 *)(iVar19 + 0x1bd6),xRam000000011f01de78,0);
                  uVar12 = uVar12 & 0xffff;
                  iStack_c8 = 0;
                }
                else if (uVar24 == 0x15) {
                  iVar19 = func_0x00011eea3360();
                  uVar17 = 0;
                  uVar15 = uVar9 - 0x74 & 0xffff;
                  if (*(char *)(iVar19 + 0x1bd7) != '\0') {
                    uVar15 = uVar30;
                  }
                  iVar19 = func_0x00011eea3360();
                  uVar12 = func_0x00011efbe240(*(xunknown1 *)(iVar19 + 0x1bd7),xRam000000011f01de78,0);
                  uVar12 = uVar12 & 0xffff;
                  iStack_c8 = 0;
                }
                else if (uVar24 == 0x12) {
                  iVar19 = func_0x00011eea3360();
                  uVar17 = 0;
                  uVar15 = uVar9 - 0x74 & 0xffff;
                  if (*(char *)(iVar19 + 0x1c60) != '\0') {
                    uVar15 = uVar30;
                  }
                  iVar19 = func_0x00011eea3360();
                  uVar12 = func_0x00011efbe240(*(xunknown1 *)(iVar19 + 0x1c60),xRam000000011f01de80,0);
                  uVar12 = uVar12 & 0xffff;
                  iStack_c8 = 0;
                }
                else {
                  iStack_c8 = *(int8 *)(puVar23 + 4);
                  if (uVar24 == 0x13) {
                    uVar17 = 0;
                    if (iStack_c8 != 0) {
                      uVar18 = func_0x00011ef08290(iStack_c8,0);
                      if (((uVar18 & 0xff) != 0xff) && (*(int2 *)(iStack_c8 + (uint8)(uVar18 & 0xff) * 0x10) == 10)) {
                        iVar19 = func_0x00011eea3360();
                        uVar12 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + 0x1c99),xRam000000011f01de88);
                        uVar12 = uVar12 & 0xffff;
                      }
                    }
                  }
                  else if (uVar24 == 0x16) {
                    uVar17 = 0;
                    if (iStack_c8 != 0) {
                      uVar18 = func_0x00011ef08290(iStack_c8,0);
                      if (((uVar18 & 0xff) != 0xff) && (*(int2 *)(iStack_c8 + (uint8)(uVar18 & 0xff) * 0x10) == 10)) {
                        iVar19 = func_0x00011eea3360();
                        uVar12 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + 0x1c9a),xRam000000011f01de88);
                        uVar12 = uVar12 & 0xffff;
                      }
                    }
                  }
                  else if (uVar24 == 0x17) {
                    uVar17 = 0;
                    if (iStack_c8 != 0) {
                      uVar18 = func_0x00011ef08290(iStack_c8,0);
                      if (((uVar18 & 0xff) != 0xff) && (*(int2 *)(iStack_c8 + (uint8)(uVar18 & 0xff) * 0x10) == 10)) {
                        iVar19 = func_0x00011eea3360();
                        uVar12 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + 0x1c9b),xRam000000011f01de88);
                        uVar12 = uVar12 & 0xffff;
                      }
                    }
                  }
                  else {
                    if (iStack_c8 == 0) {
code_r0x00011f01d120:
                      xVar22 = xRam000000011f01de18;
                    }
                    else {
                      uVar12 = func_0x00011ef08290(iStack_c8,0);
                      uVar24 = *puVar23;
                      if (((uVar12 & 0xff) == 0xff) || (*(int2 *)(iStack_c8 + (uint8)(uVar12 & 0xff) * 0x10) != 10))
                      goto code_r0x00011f01d120;
                      xVar22 = xRam000000011f01de20;
                    }
                    if (uVar24 == 0xb) {
                      iVar19 = func_0x00011eea3360();
                      uVar12 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + 0x12e8),xVar22);
                      uVar12 = uVar12 & 0xffff;
                      uVar17 = 0;
                    }
                    else if (uVar24 == 0xc) {
                      iVar19 = func_0x00011eea3360();
                      uVar12 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + 0x12e9),xVar22);
                      uVar12 = uVar12 & 0xffff;
                      uVar17 = 0;
                    }
                    else {
                      iVar19 = func_0x00011eea3360();
                      uVar12 = func_0x00011efb6970(*(xunknown1 *)(iVar19 + (uint8)*puVar23 + 0xe1d),xVar22);
                      uVar12 = uVar12 & 0xffff;
                      uVar17 = 0;
                    }
                  }
                }
                goto code_r0x00011f01d37c;
              }
              xStack_82 = 0;
              xStack_80 = 0;
              xStack_7e = 0;
              xStack_7c = 0;
              xStack_7a = 0;
              func_0x00011f00ec10(&uStack_78);
              xVar3 = xStack_2;
              iVar29 = iStack_8;
              iVar19 = func_0x00011eea3360();
              if ((*(char *)(iVar19 + 0x4efe) != '\0') && (iVar29 != 0)) {
                if (iVar26 == 2) {
                  xStack_b0 = xRam000000011f01de68;
                }
                else {
                  xStack_b0 = xRam000000011f01de70;
                }
                uVar11 = uVar10 * 2 + 0xe >> 1 & 0xffff;
                uVar12 = func_0x00011eefce50(0x3a7d,1);
                iStack_c8._0_4_ = (uVar9 - 0xad) + (uVar12 & 0xffff);
                xVar14 = func_0x00011efb6500(iVar29,xVar3,&xStack_82);
code_r0x00011f01d4fc:
                iStack_c8._0_4_ = (uint4)iStack_c8 & 0xffff;
                uVar11 = uVar11 & 0xffff;
                uVar17 = func_0x00011eedad20(1,1,xVar14,&xStack_82);
                uVar17 = uVar17 & 0xffff;
                uVar15 = (uVar25 + 0xac + (uint4)iStack_c8) - (uVar17 + 0xe) >> 1 & 0xffff;
                func_0x00011eedae20(uVar11,1,1,xStack_b0,xVar14,uVar15,0,&xStack_82,uVar32 & 0xff00);
                iStack_c8 = 0;
                goto code_r0x00011f01d568;
              }
code_r0x00011f01da68:
              uVar17 = 0;
              uVar12 = 0x28ec;
              uVar15 = uVar9 - 0x62 & 0xffff;
              iStack_c8 = 0;
code_r0x00011f01d388:
              uVar11 = func_0x00011eefc3d0(uVar12);
              uVar11 = (uVar10 * 2 + 0x2c) - (uVar11 & 0xffff) >> 1 & 0xffff;
              func_0x00011ef3f9c0(uVar15,uVar11,uVar12,cVar8,0x6f,iVar26,0);
              iVar19 = func_0x00011eea3360();
              if (*(char *)(iVar19 + 0x5aab) == '\x02') {
code_r0x00011f01d5b0:
                uVar18 = uVar15 + uVar17;
code_r0x00011f01d3e8:
                iVar19 = func_0x00011eea3360();
                if (*(char *)(iVar19 + (uint8)*puVar23 + 0x1598) == '\0') goto code_r0x00011f01d424;
                if (uVar17 != 0) {
                  uVar12 = func_0x00011eefce50(0x3a61,cVar8);
                  uVar15 = (uVar18 & 0xffff) + (0xe - (uVar12 & 0xffff)) & 0xffff;
                }
              }
              else {
                uVar18 = uVar15 + uVar17;
                if (*puVar23 != 0x11) goto code_r0x00011f01d3e8;
code_r0x00011f01d440:
                uVar18 = uVar17 + uVar15;
                cVar7 = func_0x00011eec4cd0();
                if (cVar7 == '\0') {
                  if (uVar12 == 0xffff) {
                    uVar32 = *puVar23;
                    goto code_r0x00011f01d588;
                  }
                  goto code_r0x00011f01d3e8;
                }
                iVar19 = func_0x00011eea3360();
                if (*(char *)(iVar19 + (uint8)*puVar23 + 0x1598) == '\0') goto code_r0x00011f01d424;
                if (uVar17 != 0) {
                  uVar12 = func_0x00011eefce50(0x3a61,cVar8);
                  uVar15 = (uVar18 & 0xffff) + (0xe - (uVar12 & 0xffff)) & 0xffff;
                }
              }
              func_0x00011ef3f9c0(uVar15,uVar11,0x3a61,cVar8,0x6f,iVar26,0);
            }
code_r0x00011f01d424:
            if (iVar26 == 2) {
              func_0x00011f01bf30(iStack_b4,iStack_c8);
            }
          }
          uVar10 = uVar10 + 0x2e & 0xffff;
        }
        uVar12 = (int4)uVar27 + 1U & 0xff;
        uVar27 = (uint8)uVar12;
        if ((uVar12 == 0xff || uStack_dc <= uVar16) || (uVar32 = puVar31[uVar27 * 8], uVar32 == 0xffff)) break;
      } while( true );
    }
  }
  else if (*puVar31 != 0xffff) {
    uVar27 = 0;
    puVar23 = puVar31;
    uVar30 = 0;
    do {
      uVar16 = uVar30 + 1 & 0xff;
      if ((char)puVar23[1] == '\x01') {
        uVar16 = uVar30;
      }
      uVar30 = (int4)uVar27 + 1U & 0xff;
      uVar27 = (uint8)uVar30;
      if (uVar28 <= uVar16) {
        bVar6 = uVar30 != 0xff;
        goto code_r0x00011f01cec8;
      }
      puVar23 = puVar31 + uVar27 * 8;
      uVar30 = uVar16;
    } while (puVar31[uVar27 * 8] != 0xffff);
  }
  if (bVar5) {
    func_0x00011ef3f410(&xStack_92,0x6f,xStack_d0,uVar10,0xac,0x14,0,0);
    iVar19 = func_0x00011eea3360();
    func_0x00011ef3efe0(0x6f,0,*(xunknown2 *)(iVar19 + 0x4d88),0x161b,0,xStack_92,xStack_90,xStack_8e,uStack_8c,0);
    xStack_86 = func_0x00011eefce50(0x29ad,2);
    xStack_84 = func_0x00011eefc3d0(0x29ad);
    func_0x00011ef3d0d0(&xStack_8a,&xStack_92);
    func_0x00011ef3f9c0(xStack_8a,xStack_88,0x29ad,2,0x6f,0,0);
    iVar19 = func_0x00011eea3360();
    iVar2 = *(int2 *)(iVar19 + 8);
  }
  else {
    if (bVar4) {
      uVar9 = func_0x00011eefce50(0x29ad,1);
      func_0x00011ef4a0c0((uVar25 * 2 + 0xac) - (uVar9 & 0xffff) >> 1 & 0xffff,uVar10 + 10,0x29ad,1,
                          xRam000000011f01de28,0);
    }
    iVar19 = func_0x00011eea3360();
    iVar2 = *(int2 *)(iVar19 + 8);
  }
  if ((iVar2 == 0x1004) && (iVar19 = func_0x00011eea3360(), *(char *)(iVar19 + 0x11c5) == '\0')) {
    func_0x00011efb6f20();
    return;
  }
  return;
}
