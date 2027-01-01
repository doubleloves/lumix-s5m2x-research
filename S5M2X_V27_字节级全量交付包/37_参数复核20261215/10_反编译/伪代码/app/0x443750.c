
void F_443750(int8 param_1,int2 *param_2,int8 param_3,int4 *param_4,int4 *param_5)

{
  int2 iVar1;
  int2 iVar2;
  int2 iVar3;
  int2 iVar4;
  int2 iVar5;
  uint1 uVar6;
  int2 iVar7;
  uint2 uVar8;
  uint2 uVar9;
  int2 iVar10;
  uint4 uVar11;
  uint4 uVar12;
  xunknown8 xVar13;
  char *pcVar14;
  char cVar15;
  xunknown4 xVar16;
  xunknown4 xVar17;
  uint4 uVar18;
  xunknown4 xVar19;
  int4 iVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint4 uVar23;
  int4 *piVar24;
  xunknown2 xVar25;
  uint2 uVar26;
  int4 iVar27;
  int4 iVar28;
  uint8 uVar29;
  xunknown2 xVar30;
  int4 iVar31;
  uint8 uVar32;
  int8 iVar33;
  int4 *piVar34;
  uint4 *puVar35;
  uint4 *puVar36;
  char cVar37;
  char cVar38;
  char cVar39;
  char cVar40;
  uint8 uVar41;
  int4 iVar42;
  int8 iVar43;
  int4 iVar44;
  uint8 uVar45;
  int4 iVar46;
  uint4 uStack_1b0;
  uint4 uStack_1ac;
  uint4 *puStack_1a8;
  xunknown4 *pxStack_1a0;
  uint4 uStack_198;
  xunknown4 xStack_174;
  uint1 uStack_161;
  uint4 auStack_160 [7];
  xunknown4 xStack_144;
  xunknown4 xStack_140;
  int4 aiStack_13c [6];
  xunknown4 xStack_124;
  xunknown4 xStack_120;
  uint4 uStack_11c;
  uint4 uStack_118;
  uint4 uStack_114;
  uint4 uStack_110;
  int2 iStack_10c;
  int2 iStack_10a;
  int2 iStack_108;
  int4 iStack_104;
  uint4 uStack_100;
  uint4 uStack_fc;
  uint4 uStack_f8;
  uint4 uStack_f4;
  xunknown8 xStack_f0;
  int4 aiStack_e8 [2];
  xunknown8 axStack_e0 [6];
  xunknown4 xStack_b0;
  xunknown4 xStack_ac;
  xunknown4 xStack_a8;
  xunknown4 xStack_a4;
  int4 aiStack_a0 [4];
  xunknown8 xStack_90;
  xunknown8 xStack_88;
  xunknown8 xStack_80;
  int4 iStack_78;
  xunknown4 xStack_74;
  xunknown8 xStack_70;
  int4 aiStack_68 [2];
  xunknown8 axStack_60 [6];
  xunknown4 xStack_30;
  xunknown4 xStack_2c;
  int4 iStack_28;
  xunknown4 xStack_24;
  int8 iStack_20;
  uint4 uStack_18;
  uint4 uStack_14;
  int2 iStack_10;
  int2 iStack_e;
  int4 iStack_c;
  int4 iStack_8;
  
  func_0x00011ca3625c(&xStack_120,0,0x120);
  xVar13 = xRam000000011ce7ada0;
  if ((((*(int8 *)(param_1 + 0x28) == 0) || (*(int8 *)(param_1 + 0x30) == 0)) || (*(int8 *)(param_1 + 0x38) == 0)) ||
     (*(int8 *)(param_1 + 0x40) == 0)) {
    func_0x00011d3c1440(0,xRam000000011ce7ad98,0x442);
    func_0x00011ca3625c(param_3,0,0x270);
    *param_4 = 0;
    return;
  }
  iVar20 = *(int4 *)(param_1 + 0x10);
  iVar46 = *(int4 *)(param_1 + 0x18);
  func_0x00011d3c1440(1,xRam000000011ce7ada0,0x124);
  func_0x00011d3c1440(1,xVar13,0x125);
  func_0x00011d3c1440(param_2 != (int2 *)0xfffffffffffffc38,xVar13,0x126);
  if (iVar20 == iVar46) {
    uVar41 = 0x7fffffff;
    iVar31 = 0x7fffffff;
  }
  else {
    iVar46 = iVar46 - iVar20;
    if (iVar46 < 1) {
      iVar31 = 0;
      if ((int8)-iVar46 != 0) {
        iVar31 = (int4)((-0x1900000 - (int8)(int4)((1U - iVar46 >> 1) - 1)) / (int8)-iVar46);
      }
      uVar41 = (uint8)iVar31;
    }
    else {
      uVar41 = 0;
      if ((int8)iVar46 != 0) {
        uVar41 = ((int8)(iVar46 >> 1) + 0x1900000U) / (uint8)(int8)iVar46;
      }
      iVar31 = (int4)uVar41;
    }
  }
  *(int4 *)(param_2 + 0x1e4) = iVar31;
  *(int4 *)(param_2 + 0x1e6) = 0x6b0 - (int4)((int8)iVar20 * uVar41 + 0x8000 >> 0x10);
  param_2[0x1e8] = 0;
  param_2[0x1e9] = -0x8000;
  param_2[0x1ea] = -1;
  xVar13 = xRam000000011ce7ada0;
  param_2[0x1eb] = 0x7fff;
  iVar20 = *(int4 *)(param_1 + 0x14);
  iVar46 = *(int4 *)(param_1 + 0x1c);
  func_0x00011d3c1440(1,xRam000000011ce7ada0,0x124);
  func_0x00011d3c1440(1,xVar13,0x125);
  func_0x00011d3c1440(param_2 != (int2 *)0xfffffffffffffc28,xVar13,0x126);
  if (iVar20 == iVar46) {
    uVar41 = 0x7fffffff;
    iVar31 = 0x7fffffff;
  }
  else {
    iVar46 = iVar46 - iVar20;
    if (iVar46 < 1) {
      iVar31 = 0;
      if ((int8)-iVar46 != 0) {
        iVar31 = (int4)((-0x1900000 - (int8)(int4)((1U - iVar46 >> 1) - 1)) / (int8)-iVar46);
      }
      uVar41 = (uint8)iVar31;
    }
    else {
      uVar41 = 0;
      if ((int8)iVar46 != 0) {
        uVar41 = ((int8)(iVar46 >> 1) + 0x1900000U) / (uint8)(int8)iVar46;
      }
      iVar31 = (int4)uVar41;
    }
  }
  uVar45 = 0;
  uVar23 = 0;
  iVar46 = 0;
  *(int4 *)(param_2 + 0x1ec) = iVar31;
  *(int4 *)(param_2 + 0x1ee) = 0x6b0 - (int4)((int8)iVar20 * uVar41 + 0x8000 >> 0x10);
  param_2[0x1f0] = 0;
  param_2[0x1f1] = -0x8000;
  param_2[0x1f2] = -1;
  iVar33 = iRam000000011ce7ada8;
  param_2[499] = 0x7fff;
  xVar16 = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),*(xunknown2 *)(iRam000000011ce7ada8 + 0x836));
  *(xunknown4 *)(param_2 + 500) = xVar16;
  *(uint4 *)(param_2 + 0x1f6) = (uint4)*(uint2 *)(iVar33 + 0x860);
  *(uint4 *)(param_2 + 0x1f8) = (uint4)*(uint2 *)(iVar33 + 0x862);
  *(uint4 *)(param_2 + 0x1fa) = (uint4)*(uint2 *)(iVar33 + 0x864);
  xVar16 = *(xunknown4 *)(param_1 + 8);
  iVar43 = *(int8 *)(param_1 + 0x28);
  xVar17 = func_0x00011cd50040(xVar16,*(xunknown2 *)(iVar33 + 0x834));
  uVar18 = func_0x00011cd50040(xVar16,*(xunknown2 *)(iVar33 + 0x838));
  pcVar14 = pcRam000000011ce7adb0;
  do {
    while( true ) {
      uVar21 = *(uint4 *)(iVar43 + uVar45 * 4) >> 4 & 0xffff;
      if (uVar18 <= uVar21) {
        iVar46 = iVar46 + 1;
      }
      uVar23 = uVar23 + uVar21;
      if ((*pcVar14 == '\0') || ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) == 0)) break;
      func_0x00011d130240(xRam000000011ce7adc8,xRam000000011ce7adc0,0x30d,uVar45 & 0xffffffff);
      uVar45 = uVar45 + 1;
      if (uVar45 == 0x90) goto code_r0x00011ce79a1c;
    }
    uVar45 = uVar45 + 1;
  } while (uVar45 != 0x90);
code_r0x00011ce79a1c:
  xVar19 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011ce7ada8 + 0x880),
                               *(xunknown2 *)(iRam000000011ce7ada8 + 0x882),xVar17,uVar18,iVar46);
  uVar41 = (uint8)uVar23 * 0xe38e39 + 0x40000000 >> 0x1f;
  cVar15 = *pcRam000000011ce7adb0;
  *(xunknown4 *)(param_2 + 0x1fc) = xVar19;
  xStack_174 = (xunknown4)uVar41;
  xStack_120 = xStack_174;
  if ((cVar15 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7add0,xRam000000011ce7adc0,0x317,xVar19,uVar41,xVar16,xVar17,uVar18);
  }
  xVar16 = *(xunknown4 *)(param_1 + 8);
  uStack_1b0 = func_0x00011cd50040(xVar16,*(xunknown2 *)(iRam000000011ce7ada8 + 0x83a));
  uStack_11c = uStack_1b0;
  uStack_1ac = func_0x00011cd50040(xVar16,0xffffff00);
  uStack_118 = uStack_1ac;
  uStack_198 = func_0x00011cd50040(uVar41,0xffffff00);
  uStack_114 = uStack_198;
  uStack_110 = func_0x00011cd50040(uVar41,0x100);
  cVar15 = *(char *)(param_1 + 4);
  if (cVar15 != '\0') {
    uStack_100 = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),0xb00 - (uint4)*(uint2 *)(param_1 + 2));
    uStack_fc = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),0x1200 - (uint4)*(uint2 *)(param_1 + 2));
    uStack_f8 = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),0xb00 - (uint4)*(uint2 *)(param_1 + 2));
    uStack_f4 = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),0x1200 - (uint4)*(uint2 *)(param_1 + 2));
    xVar13 = xRam000000011ce7ada0;
    aiStack_13c[0] = 0;
    aiStack_13c[2] = 0x10000;
    aiStack_13c[4] = 0x10000;
    uVar41 = (uint8)*(uint4 *)(param_1 + 8);
    iVar20 = (int4)(uVar41 * 0x4000 + 0x8000 >> 0x10);
    aiStack_13c[1] = (int4)(uVar41 * 0xb4fe + 0x8000 >> 0x10);
    aiStack_13c[5] = *(uint4 *)(param_1 + 8) << 2;
    aiStack_13c[3] = (int4)(uVar41 * 0x169fc + 0x8000 >> 0x10);
    xStack_124 = 0x20000;
    xStack_140 = iVar20;
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x140);
    func_0x00011d3c1440(1,xVar13,0x141);
    func_0x00011d3c1440(1,xVar13,0x142);
    xVar13 = xRam000000011ce7ada0;
    piVar24 = &xStack_140;
    iVar33 = 0;
code_r0x00011ce7a558:
    xStack_70 = 0;
    aiStack_68[0] = -0x80000000;
    aiStack_68[1] = iVar20;
    piVar34 = piVar24;
code_r0x00011ce7a564:
    iVar33 = iVar33 + 1;
    piVar24 = piVar34 + 2;
    if (iVar33 != 0) {
      if ((int4)iVar33 != 4) goto code_r0x00011ce7a578;
      xStack_30 = 0;
      xStack_2c = xStack_124;
      iStack_28 = aiStack_13c[5];
      xStack_24 = 0x7fffffff;
      goto code_r0x00011ce7a610;
    }
    goto code_r0x00011ce7a558;
  }
  iVar1 = 0;
  iVar2 = 0;
  iVar3 = 0;
  iVar4 = 0;
  iVar5 = 0;
  goto code_r0x00011ce79b24;
code_r0x00011ce7a578:
  iVar28 = 0;
  iVar46 = *piVar34;
  iVar31 = *piVar24;
  iVar27 = piVar34[3];
  if (piVar34[1] != iVar27) {
    if (iVar46 == iVar31) {
      iVar27 = iVar27 - (int4)((uint8)((int8)iVar46 * 0x7fffffff + 0x8000) >> 0x10);
      iVar28 = 0x7fffffff;
    }
    else {
      uVar23 = iVar27 - piVar34[1];
      iVar42 = iVar31 - iVar46;
      if (iVar42 < 1) {
        uVar41 = -(uint8)(-uVar23 >> 0x1f);
        uVar18 = -iVar42;
        if ((int8)uVar41 < 0) {
          uVar45 = -(int8)(int4)((1U - iVar42 >> 1) - 1);
        }
        else {
          uVar45 = (uint8)(uVar18 >> 1);
        }
        iVar28 = 0;
        if ((int8)(int4)uVar18 != 0) {
          iVar28 = (int4)((int8)(uVar45 + (uVar41 & 0xffff000000000000 | (uint8)-uVar23 << 0x10)) / (int8)(int4)uVar18
                         );
        }
        iVar27 = iVar27 - (int4)((uint8)((int8)iVar28 * (int8)iVar31 + 0x8000) >> 0x10);
      }
      else {
        uVar41 = -(uint8)(uVar23 >> 0x1f) & 0xffff000000000000 | (uint8)uVar23 << 0x10;
        uVar45 = (uint8)iVar42;
        if ((int8)-(uint8)(uVar23 >> 0x1f) < 0) {
          iVar28 = 0;
          if (uVar45 != 0) {
            iVar28 = (int4)((int8)(uVar41 - (int8)(int4)((iVar42 + 1U >> 1) - 1)) / (int8)uVar45);
          }
          iVar27 = iVar27 - (int4)((uint8)((int8)iVar28 * (int8)iVar31 + 0x8000) >> 0x10);
        }
        else {
          iVar28 = 0;
          if (uVar45 != 0) {
            iVar28 = (int4)((uVar41 + (int8)(iVar42 >> 1)) / uVar45);
          }
          iVar27 = iVar27 - (int4)((uint8)((int8)iVar28 * (int8)iVar31 + 0x8000) >> 0x10);
        }
      }
    }
  }
  *(uint8 *)(aiStack_68 + iVar33 * 4) = CONCAT44(iVar31,iVar46);
  *(uint8 *)(aiStack_68 + iVar33 * 4 + -2) = CONCAT44(iVar27,iVar28);
  piVar34 = piVar24;
  if ((int4)iVar33 == 4) {
code_r0x00011ce7a610:
    uVar41 = (uint8)*(uint4 *)(param_1 + 8);
    auStack_160[4] = *(uint4 *)(param_1 + 8) << 1;
    uVar23 = (uint4)(uVar41 * 0x5aa0 + 0x8000 >> 0x10);
    auStack_160[1] = 0;
    xStack_144 = 0;
    auStack_160[2] = (uint4)(uVar41 * 0x8000 + 0x8000 >> 0x10);
    auStack_160[3] = 0x10000;
    auStack_160[5] = 0x10000;
    auStack_160[6] = (uint4)(uVar41 * 0x2d3f8 + 0x8000 >> 0x10);
    auStack_160[0] = uVar23;
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x140);
    func_0x00011d3c1440(1,xVar13,0x141);
    func_0x00011d3c1440(1,xVar13,0x142);
    xVar13 = xRam000000011ce7ada0;
    puVar35 = auStack_160;
    iVar33 = 0;
    goto code_r0x00011ce7a6cc;
  }
  goto code_r0x00011ce7a564;
code_r0x00011ce7a6d8:
  while( true ) {
    iVar33 = iVar33 + 1;
    puVar35 = puVar36 + 2;
    if (iVar33 != 0) break;
code_r0x00011ce7a6cc:
    xStack_f0 = 0;
    aiStack_e8[0] = -0x80000000;
    aiStack_e8[1] = uVar23;
    puVar36 = puVar35;
  }
  if ((int4)iVar33 != 4) goto code_r0x00011ce7a6ec;
  xStack_b0 = 0;
  xStack_ac = xStack_144;
  xStack_a8 = auStack_160[6];
  xStack_a4 = 0x7fffffff;
  goto code_r0x00011ce7a784;
code_r0x00011ce7a6ec:
  iVar20 = 0;
  uVar18 = *puVar36;
  uVar21 = *puVar35;
  uVar22 = puVar36[3];
  if (puVar36[1] != uVar22) {
    if (uVar18 == uVar21) {
      uVar22 = uVar22 - (int4)((uint8)((int8)(int4)uVar18 * 0x7fffffff + 0x8000) >> 0x10);
      iVar20 = 0x7fffffff;
    }
    else {
      uVar12 = uVar22 - puVar36[1];
      iVar46 = uVar21 - uVar18;
      if (iVar46 < 1) {
        uVar41 = -(uint8)(-uVar12 >> 0x1f);
        uVar11 = -iVar46;
        if ((int8)uVar41 < 0) {
          uVar45 = -(int8)(int4)((1U - iVar46 >> 1) - 1);
        }
        else {
          uVar45 = (uint8)(uVar11 >> 1);
        }
        iVar20 = 0;
        if ((int8)(int4)uVar11 != 0) {
          iVar20 = (int4)((int8)(uVar45 + (uVar41 & 0xffff000000000000 | (uint8)-uVar12 << 0x10)) / (int8)(int4)uVar11
                         );
        }
        uVar22 = uVar22 - (int4)((uint8)((int8)iVar20 * (int8)(int4)uVar21 + 0x8000) >> 0x10);
      }
      else {
        uVar41 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
        uVar45 = (uint8)iVar46;
        if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
          iVar20 = 0;
          if (uVar45 != 0) {
            iVar20 = (int4)((int8)(uVar41 - (int8)(int4)((iVar46 + 1U >> 1) - 1)) / (int8)uVar45);
          }
          uVar22 = uVar22 - (int4)((uint8)((int8)iVar20 * (int8)(int4)uVar21 + 0x8000) >> 0x10);
        }
        else {
          iVar20 = 0;
          if (uVar45 != 0) {
            iVar20 = (int4)((uVar41 + (int8)(iVar46 >> 1)) / uVar45);
          }
          uVar22 = uVar22 - (int4)((uint8)((int8)iVar20 * (int8)(int4)uVar21 + 0x8000) >> 0x10);
        }
      }
    }
  }
  *(uint8 *)(aiStack_e8 + iVar33 * 4) = CONCAT44(uVar21,uVar18);
  *(uint8 *)(aiStack_e8 + iVar33 * 4 + -2) = CONCAT44(uVar22,iVar20);
  puVar36 = puVar35;
  if ((int4)iVar33 == 4) {
code_r0x00011ce7a784:
    uVar32 = (uint8)*(uint4 *)(param_1 + 8) * 0xb44 + 0x8000;
    uVar45 = (uint8)*(uint4 *)(param_1 + 8) * 0x2d0e + 0x8000;
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x140);
    func_0x00011d3c1440(1,xVar13,0x141);
    func_0x00011d3c1440(1,xVar13,0x142);
    iVar42 = (int4)(uVar45 >> 0x10);
    iVar44 = (int4)(uVar32 >> 0x10);
    iVar27 = iVar42 - iVar44;
    iVar20 = -iVar27;
    iVar33 = 0;
    cVar37 = '\0';
    cVar38 = '\0';
    cVar39 = '\0';
    cVar40 = '\0';
    uVar41 = xStack_88 & 0xffffffff;
    iVar31 = (int4)xStack_90;
    iVar46 = xStack_90._4_4_;
    iVar28 = xStack_88._4_4_;
    goto code_r0x00011ce7a8a8;
  }
  goto code_r0x00011ce7a6d8;
code_r0x00011ce7a8a8:
  do {
    iVar33 = iVar33 + 1;
  } while (iVar33 == 0);
  if ((int4)iVar33 == 2) {
    if (cVar15 != '\0') {
      aiStack_a0[0] = 0;
      aiStack_a0[1] = 0x20000;
      aiStack_a0[2] = 0x80000000;
      aiStack_a0[3] = iVar44;
    }
    if (cVar40 != '\0') {
      xStack_90 = CONCAT44(xStack_90._4_4_,iVar31);
    }
    if (cVar39 != '\0') {
      xStack_90 = CONCAT44(iVar46,(int4)xStack_90);
    }
    if (cVar38 != '\0') {
      xStack_88 = CONCAT44(xStack_88._4_4_,(int4)uVar41);
    }
    if (cVar37 != '\0') {
      xStack_88 = CONCAT44(iVar28,(xunknown4)xStack_88);
    }
    xStack_80 = 0;
    xStack_74 = 0x7fffffff;
    iStack_78 = iVar42;
    goto code_r0x00011ce7acd0;
  }
  if (iVar44 == iVar42) {
    iVar43 = 0x7fffffff;
    iVar31 = 0x7fffffff;
  }
  else if (iVar27 < 1) {
    iVar31 = 0;
    if ((int8)iVar20 != 0) {
      iVar31 = (int4)(((int8)(iVar20 / 2) + 0x200000000U) / (uint8)(int8)iVar20);
    }
    iVar43 = (int8)iVar31;
  }
  else {
    iVar31 = 0;
    if ((int8)iVar27 != 0) {
      iVar31 = (int4)((-0x200000000 - (int8)((iVar27 + 1) / 2 + -1)) / (int8)iVar27);
    }
    iVar43 = (int8)iVar31;
  }
  iVar46 = -(int4)((uVar45 >> 0x10) * iVar43 + 0x8000 >> 0x10);
  if ((int4)iVar33 != 2) {
    uVar41 = uVar32 >> 0x10;
    iVar28 = iVar42;
    cVar37 = cVar15;
    cVar38 = cVar15;
    cVar39 = cVar15;
    cVar40 = cVar15;
    goto code_r0x00011ce7a8a8;
  }
  if (cVar15 != '\0') {
    aiStack_a0[0] = 0;
    aiStack_a0[1] = 0x20000;
    aiStack_a0[2] = 0x80000000;
    aiStack_a0[3] = iVar44;
  }
  xStack_90 = CONCAT44(iVar46,iVar31);
  xStack_88 = CONCAT44(iVar42,iVar44);
code_r0x00011ce7acd0:
  if (*(uint1 *)(param_1 + 0xc) < 9) {
    uVar41 = 1L << ((uint8)*(uint1 *)(param_1 + 0xc) & 0x3f);
    if ((uVar41 & 0x180) == 0) {
      if ((uVar41 & 0x60) == 0) {
        if ((uVar41 & 0x18) == 0) goto code_r0x00011ce7acfc;
        iStack_20 = iRam000000011ce7add8 + 0x90;
      }
      else {
        iStack_20 = iRam000000011ce7add8 + 0x120;
      }
    }
    else {
      iStack_20 = iRam000000011ce7add8 + 0x1b0;
    }
  }
  else {
code_r0x00011ce7acfc:
    iStack_20 = iRam000000011ce7add8;
  }
  uStack_1b0 = uStack_11c;
  uStack_1ac = uStack_118;
  uStack_198 = uStack_114;
  xStack_174 = xStack_120;
  iVar1 = iStack_10c;
  iVar2 = iStack_10a;
  iVar3 = iStack_108;
  iVar4 = iStack_10;
  iVar5 = iStack_e;
code_r0x00011ce79b24:
  pxStack_1a0 = &xStack_140;
  puStack_1a8 = auStack_160;
  iVar46 = 0;
  iVar20 = 0;
  func_0x00011ca3625c(param_3 + 0x242,0,0x2c);
  uVar41 = 0;
  do {
    while( true ) {
      uVar45 = 0x7fffffff;
      uVar23 = *(uint4 *)(*(int8 *)(param_1 + 0x28) + uVar41 * 4);
      iVar33 = uVar41 * 2;
      uVar26 = *(uint2 *)(*(int8 *)(param_1 + 0x30) + iVar33);
      uVar8 = *(uint2 *)(*(int8 *)(param_1 + 0x38) + iVar33);
      uVar9 = *(uint2 *)(*(int8 *)(param_1 + 0x40) + iVar33);
      uVar18 = (uint4)uVar26;
      if (uVar26 != 0) {
        uVar21 = 0;
        if (uVar18 != 0) {
          uVar21 = CONCAT22(uVar8,uVar26 >> 1) / uVar18;
        }
        if (0x7fffffff < uVar21) {
          uVar21 = 0x7fffffff;
        }
        uVar45 = (uint8)uVar21;
      }
      uVar32 = 0x7fffffff;
      uVar21 = (uint4)uVar9;
      if (uVar21 != 0) {
        uVar22 = 0;
        if (uVar21 != 0) {
          uVar22 = CONCAT22(uVar8,uVar9 >> 1) / uVar21;
        }
        if (0x7fffffff < uVar22) {
          uVar22 = 0x7fffffff;
        }
        uVar32 = (uint8)uVar22;
      }
      iVar31 = *(int4 *)(param_2 + 0x1e6) + (int4)((int8)*(int4 *)(param_2 + 0x1e4) * uVar45 + 0x8000 >> 0x10);
      iVar27 = *(int4 *)(param_2 + 0x1ee) + (int4)((int8)*(int4 *)(param_2 + 0x1ec) * uVar32 + 0x8000 >> 0x10);
      xVar30 = 0;
      if (0 < iVar31) {
        if (0x1000 < iVar31) {
          iVar31 = 0x1000;
        }
        xVar30 = (xunknown2)iVar31;
      }
      xVar25 = 0;
      if (0 < iVar27) {
        if (0x1000 < iVar27) {
          iVar27 = 0x1000;
        }
        xVar25 = (xunknown2)iVar27;
      }
      xStack_140 = CONCAT22(xVar25,xVar30);
      func_0x00011ce6dde0(pxStack_1a0,puStack_1a8,&uStack_161);
      iVar20 = iVar20 + (xStack_140 & 0xffff);
      iVar46 = iVar46 + (xStack_140 >> 0x10);
      uVar23 = uVar23 >> 4 & 0xffff;
      if ((((*(uint4 *)(param_2 + 0x1f6) < uVar18) || (*(uint4 *)(param_2 + 0x1f8) < (uint4)uVar8)) ||
          (*(uint4 *)(param_2 + 0x1fa) < (uint4)uVar9)) ||
         ((*(uint4 *)(param_2 + 500) < uVar23 || (uVar23 < *(uint4 *)(param_2 + 0x1fc))))) {
        *(char *)((int8)param_5 + uVar41 + 0x24) = (char)auStack_160[0];
      }
      else {
        iVar33 = param_3 + (uint8)auStack_160[0] * 2;
        *(int2 *)(iVar33 + 0x242) = *(int2 *)(iVar33 + 0x242) + 1;
        *(char *)((int8)param_5 + uVar41 + 0x24) = (char)auStack_160[0] + -0x80;
      }
      if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce7ade8,xRam000000011ce7ade0,0x3fd,uVar41 & 0xffffffff,uVar26,uVar8,uVar9,
                            (xunknown2)xStack_140,xStack_140 >> 0x10,auStack_160[0],uStack_161,uVar23,
                            *(uint1 *)((int8)param_5 + uVar41 + 0x24) >> 7);
      }
      uVar45 = (uint8)uVar23;
      if (uVar23 <= uStack_1b0) {
        iVar1 = iVar1 + 1;
        iStack_10c = iVar1;
      }
      if (uVar23 <= uStack_1ac) {
        iVar2 = iVar2 + 1;
        iStack_10a = iVar2;
      }
      if ((uStack_198 <= uVar23) && (uVar23 <= uStack_110)) {
        iVar3 = iVar3 + 1;
        iStack_108 = iVar3;
      }
      if (*(char *)(param_1 + 4) != '\0') break;
      *(uint4 *)(param_3 + uVar41 * 4) = auStack_160[0];
      uVar41 = uVar41 + 1;
      if (uVar41 == 0x90) goto code_r0x00011ce79ffc;
    }
    uVar18 = 4;
    uVar32 = 0;
    do {
      while( true ) {
        uVar21 = (uint4)uVar32 + uVar18 >> 1;
        uVar29 = (uint8)uVar21;
        piVar24 = aiStack_68 + uVar29 * 4 + -2;
        if (aiStack_68[uVar29 * 4] <= (int4)uVar23) break;
        uVar18 = uVar21 - 1;
        if (uVar18 <= (uint4)uVar32) goto code_r0x00011ce79dc8;
      }
      if ((int4)uVar23 <= aiStack_68[uVar29 * 4 + 1]) goto code_r0x00011ce79dd4;
      uVar32 = (uint8)(uVar21 + 1);
    } while (uVar21 + 1 < uVar18);
code_r0x00011ce79dc8:
    piVar24 = aiStack_68 + uVar32 * 4 + -2;
code_r0x00011ce79dd4:
    iVar31 = piVar24[1] + (int4)((int8)*piVar24 * uVar45 + 0x8000 >> 0x10);
    if ((((uStack_161 & 1) != 0) && (uStack_100 < uVar23)) && (uVar23 < uStack_fc)) {
      uStack_18 = uStack_18 + iVar31;
      iVar4 = iVar4 + 1;
      iStack_10 = iVar4;
    }
    if ((((uStack_161 >> 1 & 1) != 0) && (uStack_f8 < uVar23)) && (uVar23 < uStack_f4)) {
      uStack_14 = uStack_14 + iVar31;
      iVar5 = iVar5 + 1;
      iStack_e = iVar5;
    }
    iVar27 = 0;
    if (auStack_160[0] - 1 < 2 || auStack_160[0] == 5) {
      uVar18 = 4;
      uVar32 = 0;
      do {
        while( true ) {
          uVar21 = (uint4)uVar32 + uVar18 >> 1;
          uVar29 = (uint8)uVar21;
          piVar24 = aiStack_e8 + uVar29 * 4 + -2;
          if (aiStack_e8[uVar29 * 4] <= (int4)uVar23) break;
          uVar18 = uVar21 - 1;
          if (uVar18 <= (uint4)uVar32) goto code_r0x00011ce79ed4;
        }
        if ((int4)uVar23 <= aiStack_e8[uVar29 * 4 + 1]) goto code_r0x00011ce79ee0;
        uVar32 = (uint8)(uVar21 + 1);
      } while (uVar21 + 1 < uVar18);
code_r0x00011ce79ed4:
      piVar24 = aiStack_e8 + uVar32 * 4 + -2;
code_r0x00011ce79ee0:
      iVar27 = piVar24[1] + (int4)((int8)*piVar24 * uVar45 + 0x8000 >> 0x10);
    }
    uVar18 = 2;
    uVar32 = 0;
    iVar27 = iVar27 + iStack_c;
    iStack_c = iVar27;
    do {
      while( true ) {
        uVar21 = (uint4)uVar32 + uVar18 >> 1;
        uVar29 = (uint8)uVar21;
        piVar24 = aiStack_a0 + uVar29 * 4;
        if (aiStack_a0[uVar29 * 4 + 2] <= (int4)uVar23) break;
        uVar18 = uVar21 - 1;
        if (uVar18 <= (uint4)uVar32) goto code_r0x00011ce79f54;
      }
      if ((int4)uVar23 <= aiStack_a0[uVar29 * 4 + 3]) goto code_r0x00011ce79f60;
      uVar32 = (uint8)(uVar21 + 1);
    } while (uVar21 + 1 < uVar18);
code_r0x00011ce79f54:
    piVar24 = aiStack_a0 + uVar32 * 4;
code_r0x00011ce79f60:
    iVar42 = *piVar24;
    iVar28 = piVar24[1];
    uVar6 = *(uint1 *)(iStack_20 + uVar41);
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x7a);
    iStack_8 = iStack_8 +
               (int4)((uint8)uVar6 * 0x800 * (uint8)(uint4)(iVar28 + (int4)((int8)iVar42 * uVar45 + 0x8000 >> 0x10)) +
                      0x8000 >> 0x10);
    if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7adf8,xRam000000011ce7adf0,0x1d1,(int4)uVar41,iVar31,uVar45,uStack_18,iVar4,
                          uStack_14,iVar5,iVar27,iStack_8);
    }
    *(uint4 *)(param_3 + uVar41 * 4) = auStack_160[0];
    uVar41 = uVar41 + 1;
  } while (uVar41 != 0x90);
code_r0x00011ce79ffc:
  pcVar14 = pcRam000000011ce7adb0;
  cVar15 = *pcRam000000011ce7adb0;
  *(int2 *)(param_5 + 8) = (int2)((uint8)(iVar20 + 0x48U) / 0x90);
  *(int2 *)((int8)param_5 + 0x22) = (int2)((uint8)(iVar46 + 0x48U) / 0x90);
  if ((cVar15 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7ae00,xRam000000011ce7ade0,0x40d,(iVar20 + 0x48U) / 0x90 & 0xffff,
                        (iVar46 + 0x48U) / 0x90 & 0xffff);
    cVar15 = *pcVar14;
  }
  uVar41 = 0;
  while( true ) {
    if ((cVar15 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7ae08,xRam000000011ce7ade0,0x411,uVar41 & 0xffffffff,
                          *(xunknown2 *)(param_3 + uVar41 * 2 + 0x242));
    }
    if (uVar41 == 0x15) break;
    uVar41 = uVar41 + 1;
    cVar15 = *pcRam000000011ce7adb0;
  }
  iVar10 = *param_2;
  iVar7 = *(int2 *)(param_3 + 0x268);
  if (iVar7 != 0) {
    if ((char)param_2[1] == '\0') {
      *(int2 *)(param_3 + 0x252) = iVar7 + *(int2 *)(param_3 + 0x252);
      *(xunknown2 *)(param_3 + 0x268) = 0;
    }
    else {
      *(int2 *)(param_3 + 0x24e) = iVar7 + *(int2 *)(param_3 + 0x24e);
      *(xunknown2 *)(param_3 + 0x268) = 0;
    }
  }
  if (*(int2 *)(param_3 + 0x26a) == 0) {
    cVar15 = *pcRam000000011ce7adb0;
  }
  else {
    uVar23 = func_0x00011ce6dd50((int8)iVar10);
    pcVar14 = pcRam000000011ce7adb0;
    cVar15 = *pcRam000000011ce7adb0;
    uVar26 = *(uint2 *)(param_3 + 0x26a);
    uVar41 = (uint8)uVar23 * (uint8)uVar26 + 0x8000;
    if ((cVar15 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7ae18,xRam000000011ce7ae10,0x34f,0x14,7,8,uVar23,uVar41 >> 0x10 & 0xffffffff)
      ;
      cVar15 = *pcVar14;
      uVar26 = *(uint2 *)(param_3 + 0x26a);
    }
    iVar7 = (int2)(uVar41 >> 0x10);
    *(int2 *)(param_3 + 0x252) = iVar7 + *(int2 *)(param_3 + 0x252);
    *(uint2 *)(param_3 + 0x250) = uVar26 + (*(int2 *)(param_3 + 0x250) - iVar7);
    *(xunknown2 *)(param_3 + 0x26a) = 0;
  }
  if (*(int2 *)(param_3 + 0x26c) != 0) {
    *(int2 *)(param_3 + 0x252) = *(int2 *)(param_3 + 0x26c) + *(int2 *)(param_3 + 0x252);
    *(xunknown2 *)(param_3 + 0x26c) = 0;
  }
  if (*(int2 *)(param_3 + 0x266) != 0) {
    *(int2 *)(param_3 + 0x242) = *(int2 *)(param_3 + 0x266) + *(int2 *)(param_3 + 0x242);
    *(xunknown2 *)(param_3 + 0x266) = 0;
  }
  if (*(int2 *)(param_3 + 0x264) != 0) {
    *(int2 *)(param_3 + 0x242) = *(int2 *)(param_3 + 0x264) + *(int2 *)(param_3 + 0x242);
    *(xunknown2 *)(param_3 + 0x264) = 0;
  }
  if ((cVar15 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7ae20,xRam000000011ce7ade0,0x41b,*(xunknown2 *)(param_3 + 0x250),
                        *(xunknown2 *)(param_3 + 0x24e),*(xunknown2 *)(param_3 + 0x252),
                        *(xunknown2 *)(param_3 + 0x242));
  }
  xVar16 = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),0);
  xVar17 = func_0x00011cd50040(*(xunknown4 *)(param_1 + 8),0x100);
  iVar20 = func_0x00011cf04910(10,0x28,0,0x8000,iVar1);
  uVar18 = func_0x00011cf04910(0x48,0x6c,0,0x8000,iVar2);
  uVar41 = func_0x00011cf04910(0x1e,0x48,0x8000,0,iVar3);
  uVar21 = func_0x00011cf04910(xVar16,xVar17,0x10000,0,xStack_174);
  uVar22 = (uint4)((uVar41 & 0xffffffff) * (uint8)uVar21 + 0x8000 >> 0x10);
  uVar23 = uVar22;
  if (uVar22 < uVar18) {
    uVar23 = uVar18;
  }
  iVar46 = iVar20 + uVar23;
  if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7ae30,xRam000000011ce7ae28,0x283,iVar1,iVar2,iVar3,iVar20,uVar18,uVar22,uVar21,
                        iVar46);
  }
  uVar18 = uStack_14;
  uVar23 = uStack_18;
  *param_5 = iVar46;
  cVar15 = *(char *)(param_1 + 4);
  iStack_104 = iVar46;
  if (cVar15 == '\0') {
    uVar18 = 0;
    uVar23 = 0;
    iVar27 = 0;
    iVar31 = 0;
    iVar20 = 0;
    uVar21 = 0;
  }
  else {
    uVar21 = func_0x00011cf04910(0x200000,0x400000,0x10000,0x20000,iStack_8);
    if ((((*(uint2 *)(param_3 + 0x24c) < 4) || (*(uint2 *)(param_3 + 0x246) < 4)) || (*(uint2 *)(param_3 + 0x244) < 4)
        ) || (((*(uint2 *)(param_3 + 0x248) < 4 && (*(uint2 *)(param_3 + 0x25a) < 4)) &&
              (*(uint2 *)(param_3 + 0x256) < 4)))) {
      uVar41 = 0x10000;
    }
    else {
      uVar22 = func_0x00011cf04910(0x180000,0x240000,0x10000,0x30000,iStack_c);
      uVar41 = (uint8)uVar22;
      cVar15 = uVar22 < 0x30000;
    }
    iVar20 = (int4)uVar41;
    iVar31 = (int4)(((uint8)uVar23 * (uint8)uVar21 + 0x8000 >> 0x10 & 0xffffffff) * uVar41 + 0x8000 >> 0x10);
    if (cVar15 == '\0' || 0x1ffff < uVar21) {
      uVar32 = ((uint8)uVar21 * (uint8)uVar18 + 0x8000 >> 0x10 & 0xffffffff) * uVar41 + 0x8000;
      uVar45 = uVar32 >> 0x10 & 0xffffffff;
      uVar22 = (int4)(uVar32 >> 0x10) + 0x8000U >> 0x10;
    }
    else {
      uVar22 = 0;
      uVar45 = 0;
    }
    iVar27 = (int4)uVar45;
    func_0x00011cee51b0(iVar31 + 0x8000U >> 0x10,uVar22);
    if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7ae40,xRam000000011ce7ae38,0x20d,uVar21,uVar41,iVar31,uVar45);
    }
  }
  *(int2 *)(param_5 + 3) = iVar4;
  *(int2 *)((int8)param_5 + 0xe) = iVar5;
  param_5[1] = iVar31;
  param_5[2] = iVar27;
  param_5[4] = uVar21;
  param_5[5] = iVar20;
  param_5[6] = uVar23;
  param_5[7] = uVar18;
  *param_4 = iVar46;
  func_0x00011ca370a4(param_5 + 0x2d,*(xunknown8 *)(param_1 + 0x30),0x120);
  func_0x00011ca370a4(param_5 + 0x75,*(xunknown8 *)(param_1 + 0x38),0x120);
  func_0x00011ca370a4(param_5 + 0xbd,*(xunknown8 *)(param_1 + 0x40),0x120);
  func_0x00011d3c1440(1,xRam000000011ce7ada0,0x81);
  *(int2 *)(param_3 + 0x240) = (int2)(iVar46 + 0x100U >> 9);
  *(bool *)(param_3 + 0x26e) = *(uint2 *)(iRam000000011ce7ada8 + 0x886) < *(uint2 *)(param_3 + 0x256);
  return;
}
