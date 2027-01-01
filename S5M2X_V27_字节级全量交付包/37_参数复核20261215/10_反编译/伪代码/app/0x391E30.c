
/* WARNING: Type propagation algorithm not settling */

uint4 F_391E30(uint4 param_1,uint4 param_2,xunknown2 param_3,xunknown2 param_4,uint2 param_5,uint2 param_6,
              uint4 param_7,uint4 param_8,uint2 param_9,uint2 param_10,uint1 param_11,uint1 param_12,char param_13)

{
  uint4 uVar1;
  uint2 uVar2;
  xunknown4 xVar3;
  uint1 uVar4;
  uint1 uVar5;
  int4 iVar6;
  xunknown4 *pxVar7;
  xunknown8 *pxVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  char cVar16;
  uint1 uVar17;
  char cVar18;
  uint4 uVar19;
  int8 iVar20;
  xunknown2 *pxVar22;
  xunknown2 *pxVar21;
  uint1 *puVar23;
  uint4 uVar24;
  xunknown8 xVar25;
  uint1 uVar26;
  uint4 uVar27;
  uint4 uVar28;
  xunknown8 xVar29;
  uint8 uVar30;
  int8 iVar31;
  int8 iVar32;
  uint1 uVar33;
  int8 iVar34;
  uint1 *puVar35;
  uint8 *puVar36;
  int4 iVar37;
  uint8 uVar38;
  int4 iVar39;
  int8 iVar40;
  uint4 uVar41;
  uint8 uVar42;
  uint8 extraout_x9;
  uint8 extraout_x9_00;
  uint1 *extraout_x10;
  uint1 *extraout_x10_00;
  int4 iVar43;
  uint4 uVar44;
  int4 iVar45;
  uint1 *extraout_x13;
  uint8 uVar46;
  uint8 extraout_x13_00;
  int8 extraout_x13_01;
  uint8 extraout_x13_02;
  uint8 extraout_x13_03;
  uint8 extraout_x13_04;
  uint8 extraout_x13_05;
  int4 extraout_w14;
  xunknown8 *pxVar47;
  xunknown8 *extraout_x14;
  int8 iVar48;
  int8 extraout_x14_00;
  uint1 *extraout_x14_01;
  int8 iVar49;
  int8 extraout_x14_02;
  int8 extraout_x14_03;
  int8 extraout_x14_04;
  char extraout_w15;
  uint1 *extraout_x15;
  uint8 extraout_x15_00;
  xunknown8 *extraout_x15_01;
  uint1 *extraout_x15_02;
  uint1 *extraout_x15_03;
  uint1 *extraout_x15_04;
  int4 iVar50;
  uint4 extraout_w18;
  int8 extraout_x18;
  uint8 extraout_x18_00;
  uint8 extraout_x18_01;
  uint8 extraout_x18_02;
  uint8 extraout_x18_03;
  uint8 extraout_x18_04;
  uint4 uVar51;
  uint4 uVar52;
  xunknown2 *pxVar53;
  int2 iVar54;
  uint4 uVar55;
  int4 *piVar56;
  xunknown2 *pxVar57;
  int4 *piVar58;
  char acStackY_24bb [283];
  uint8 uStack_2328;
  uint4 uStack_2320;
  int8 iStack_2318;
  uint8 *puStack_2308;
  uint4 uStack_2300;
  xunknown2 *pxStack_22e8;
  int4 *piStack_22e0;
  uint8 uStack_22d8;
  xunknown1 xStack_227a;
  uint1 uStack_2279;
  uint1 uStack_2278;
  uint1 uStack_2277;
  uint2 uStack_2276;
  uint2 uStack_2274;
  uint2 uStack_2272;
  uint2 uStack_2270;
  uint1 uStack_226e;
  uint1 uStack_226d;
  uint1 uStack_226c;
  uint1 auStack_226b [11];
  xunknown8 xStack_2260;
  xunknown4 xStack_2258;
  xunknown1 xStack_2254;
  xunknown8 xStack_2250;
  xunknown4 xStack_2248;
  xunknown1 xStack_2244;
  uint1 auStack_223d [65];
  uint1 auStack_21fc [65];
  char acStack_21bb [65];
  xunknown2 xStack_217a;
  xunknown2 xStack_2178;
  xunknown2 xStack_2176;
  xunknown2 xStack_2174;
  xunknown1 xStack_2172;
  uint1 auStack_2139 [65];
  xunknown8 xStack_20f8;
  xunknown8 xStack_20f0;
  xunknown8 xStack_20e8;
  xunknown8 xStack_20e0;
  xunknown8 xStack_20d8;
  xunknown8 xStack_20d0;
  xunknown8 xStack_20c8;
  xunknown8 xStack_20c0;
  xunknown1 xStack_20b8;
  xunknown1 axStack_2076 [130];
  int4 aiStack_1ff4 [65];
  uint8 auStack_1ef0 [16];
  xunknown2 xStack_1e70;
  xunknown2 axStack_16da [2925];
  
  pxVar7 = pxRam000000011cdc9cd8;
  uVar51 = param_1 & 0xffff;
  uVar52 = param_2 & 0xffff;
  uStack_2320 = (uint4)param_6;
  puStack_2308._0_4_ = param_7 & 0xffff;
  uVar44 = (uint4)param_11;
  xVar3 = *pxRam000000011cdc9cd0;
  *pxRam000000011cdc9cd0 = *pxRam000000011cdc9cd8;
  *pxVar7 = *(xunknown4 *)(iRam000000011cdc9ce0 + 0xcc4);
  if (*puRam000000011cdc9ce8 < 2) {
    *puRam000000011cdc9ce8 = *puRam000000011cdc9ce8 + 1;
    *puRam000000011cdc9cf0 = 6;
    *puRam000000011cdc9cf8 = 2;
    return 0;
  }
  iVar20 = func_0x00011d26cae0(xVar3);
  pxVar47 = pxRam000000011cdc9d00;
  xVar29 = *(xunknown8 *)(iVar20 + 0xf0);
  *pxRam000000011cdc9d00 = *(xunknown8 *)(iVar20 + 0xe0);
  pxVar47[2] = xVar29;
  xVar29 = *(xunknown8 *)(iVar20 + 0xe8);
  xVar25 = *(xunknown8 *)(iVar20 + 0xf8);
  pxVar47[1] = xVar29;
  pxVar47[3] = xVar25;
  iVar20 = func_0x00011d1fea20(xVar29,1);
  iVar39 = *(int4 *)(pxVar47 + 3) * 10;
  uVar24 = 0;
  if (uVar52 != 0) {
    uVar24 = ((uint4)param_9 * iVar39) / uVar52;
  }
  uVar19 = 0;
  if (uVar52 != 0) {
    uVar19 = ((uint4)param_10 * iVar39) / uVar52;
  }
  uVar19 = (uVar19 + 5) / 10;
  uVar27 = (uVar24 + 5) / 10;
  if (0xf0 < uVar19 - uVar27) {
    func_0x00011d3c1440(0,xRam000000011cdc9d08,0x6f3);
    return 0;
  }
  uVar55 = 3;
  uVar28 = 0;
  if (uVar51 != 0) {
    uVar28 = (*(int4 *)((int8)pxVar47 + 0x14) * 10 * (uint4)param_5) / uVar51;
  }
  func_0x00011d5e6180((uint8)(*(uint4 *)(pxVar47 + 2) * ((uVar24 + 5) / 10)) + iVar20,
                      (uint8)((uVar19 + 1) - uVar27) * (uint8)*(uint4 *)(pxVar47 + 2));
  iVar34 = iRam000000011cdc9d10;
  if ((uVar28 + 5) / 10 < 0x15) {
    uVar55 = (0xd < (uVar28 + 5) / 10) + 1;
  }
  uVar24 = 0;
  if (uVar52 != 0) {
    uVar24 = (uStack_2320 * iVar39) / uVar52;
  }
  uStack_2300 = 3;
  if ((uVar24 + 5) / 10 < 0x28) {
    uStack_2300 = (0x19 < (uVar24 + 5) / 10) + 1;
  }
  iVar39 = *(int4 *)((int8)pxRam000000011cdc9d00 + 0x14) * 10;
  uVar24 = 0;
  if (uVar51 != 0) {
    uVar24 = ((uint4)puStack_2308 * iVar39) / uVar51;
  }
  uVar19 = 0;
  if (uVar51 != 0) {
    uVar19 = ((param_8 & 0xffff) * iVar39) / uVar51;
  }
  uVar24 = (uVar24 + 5) / 10;
  uVar51 = (uVar19 + 5) / 10 - uVar24;
  if (0x1c6 < uVar51) {
code_r0x00011cdc8994:
    func_0x00011d3c1440(0,xRam000000011cdc9d08,0x7ce);
    return 0;
  }
  uVar19 = 0;
  if (uVar52 != 0) {
    uVar19 = ((uint4)param_9 * *(int4 *)(pxRam000000011cdc9d00 + 3) * 10) / uVar52;
  }
  uVar27 = 0;
  if (uVar52 != 0) {
    uVar27 = ((uint4)param_10 * *(int4 *)(pxRam000000011cdc9d00 + 3) * 10) / uVar52;
  }
  uVar52 = (uVar27 + 5) / 10;
  uVar28 = (uVar19 + 5) / 10;
  if (0xf0 < uVar52 - uVar28) goto code_r0x00011cdc8994;
  if (uVar28 < uVar52) {
    iVar39 = *(int4 *)(pxRam000000011cdc9d00 + 2);
    uVar28 = (uVar19 + 5) / 10;
    uVar52 = iVar39 * uVar28;
    uVar19 = uVar28;
    do {
      uVar38 = (uint8)uVar52;
      uVar52 = uVar52 + iVar39 * uStack_2300;
      uVar41 = 0;
      if (uStack_2300 != 0) {
        uVar41 = (uVar19 - uVar28) / uStack_2300;
      }
      func_0x00011ca370a4(iVar34 + (uint8)uVar41 * 0x1c6,iVar20 + uVar24 + uVar38,uVar51);
      uVar19 = uVar19 + uStack_2300;
    } while (uVar19 < (uVar27 + 5) / 10);
  }
  param_1 = param_1 & 0xffff;
  uVar52 = (uint4)param_12;
  param_2 = param_2 & 0xffff;
  piVar56 = aiStack_1ff4;
  uVar51 = 0;
  pxVar57 = axStack_16da;
  piStack_22e0 = aiStack_1ff4;
  pxStack_22e8 = pxVar57;
  do {
    iVar54 = 0;
    piVar58 = piStack_22e0;
    pxVar53 = pxStack_22e8;
    do {
      F_3915B0(iVar54,uVar51 & 0xff,param_3,param_4,param_5,param_6,&uStack_2276,&uStack_2274,&uStack_2272,
               &uStack_2270);
      iVar39 = *(int4 *)(pxRam000000011cdc9d00 + 3);
      iVar6 = *(int4 *)((int8)pxRam000000011cdc9d00 + 0x14) * 10;
      uVar24 = 0;
      if (param_1 != 0) {
        uVar24 = ((uStack_2274 - (uint4)puStack_2308 & 0xffff) * iVar6) / param_1;
      }
      uVar27 = (uVar24 + 5) / 10;
      uVar19 = 0;
      if (param_2 != 0) {
        uVar19 = (((uint4)uStack_2270 - (uint4)param_9 & 0xffff) * iVar39 * 10) / param_2;
      }
      bVar10 = false;
      bVar12 = true;
      if (uVar27 < 0x1c7) {
        uVar28 = (uVar19 + 5) / 10;
        bVar12 = 0xef < uVar28;
        bVar10 = uVar28 == 0xf0;
      }
      if (bVar12 && !bVar10) {
        func_0x00011d3c1440(0,xRam000000011cdc9d08,0x802);
      }
      else {
        pxVar21 = pxVar53;
        do {
          pxVar22 = pxVar21 + 1;
          *pxVar21 = 0;
          pxVar21 = pxVar22;
        } while (pxVar53 + 0x2d != pxVar22);
        uVar28 = 0;
        if (param_1 != 0) {
          uVar28 = ((uStack_2276 - (uint4)puStack_2308 & 0xffff) * iVar6) / param_1;
        }
        uVar38 = (uint8)(uVar28 + 5) / 10;
        uVar28 = 0;
        if (param_2 != 0) {
          uVar28 = (((uint4)uStack_2272 - (uint4)param_9 & 0xffff) * iVar39 * 10) / param_2;
        }
        uVar41 = 0;
        if (uStack_2300 != 0) {
          uVar41 = ((uVar28 + 5) / 10) / uStack_2300;
        }
        uVar28 = 0;
        if (uStack_2300 != 0) {
          uVar28 = ((uVar19 + 5) / 10) / uStack_2300;
        }
        uVar19 = (uint4)uVar38;
        if (uVar41 < uVar28) {
          iVar34 = iRam000000011cdc9d10 + (uint8)uVar41 * 0x1c6;
          iVar20 = iRam000000011cdc9d10 + 0x1c6;
          uVar30 = uVar38;
          uVar1 = uVar19;
          do {
            while (uVar1 < (uVar24 + 5) / 10) {
              uVar26 = *(uint1 *)(iVar34 + uVar30);
              if (uVar26 < 0x2d) {
                pxVar53[uVar26] = pxVar53[uVar26] + 1;
              }
              uVar1 = (int4)uVar30 + uVar55;
              uVar30 = (uint8)uVar1;
            }
            iVar34 = iVar34 + 0x1c6;
            uVar30 = uVar38;
            uVar1 = uVar19;
          } while (iVar20 + ((uint8)((uVar28 - 1) - uVar41) + (uint8)uVar41) * 0x1c6 != iVar34);
        }
        uVar24 = 0;
        if (uVar55 != 0) {
          uVar24 = ((uVar55 - uVar19) + (uVar27 - 1)) / uVar55;
        }
        *piVar58 = uVar24 * (uVar28 - uVar41);
      }
      iVar54 = iVar54 + 1;
      piVar58 = piVar58 + 5;
      pxVar53 = pxVar53 + 0xe1;
    } while (iVar54 != 0xd);
    uVar24 = uVar51 + 1;
    piStack_22e0 = piStack_22e0 + 1;
    uVar51 = uVar24 & 0xffff;
    pxStack_22e8 = pxStack_22e8 + 0x2d;
  } while ((uVar24 & 0xffff) != 5);
  if (*pcRam000000011cdc9d18 == '\0') {
    pxVar47 = &xStack_20f8;
    uVar4 = *puRam000000011cdc9d20;
    uVar26 = *puRam000000011cdc9d28;
    goto code_r0x00011cdc83fc;
  }
  puVar35 = auStack_2139;
  func_0x00011ca3625c(puVar35,0,0x41);
  func_0x00011ca3625c(axStack_2076,0,0x82);
  xStack_20b8 = 0;
  auStack_1ef0[0] = 0;
  auStack_1ef0[1] = 0;
  auStack_1ef0[2] = 0;
  auStack_1ef0[3] = 0;
  auStack_1ef0[4] = 0;
  auStack_1ef0[5] = 0;
  auStack_1ef0[6] = 0;
  auStack_1ef0[7] = 0;
  auStack_1ef0[8] = 0;
  auStack_1ef0[9] = 0;
  auStack_1ef0[10] = 0;
  auStack_1ef0[0xb] = 0;
  auStack_1ef0[0xc] = 0;
  auStack_1ef0[0xd] = 0;
  auStack_1ef0[0xe] = 0;
  auStack_1ef0[0xf] = 0;
  xStack_1e70 = 0;
  xStack_217a = 0;
  xStack_2178 = 0;
  xStack_2176 = 0;
  xStack_2174 = 0;
  xStack_2172 = 0;
  uVar24 = uVar44 - 2 & 0xff;
  if (uVar44 < 2) {
    uVar24 = 0;
  }
  uVar19 = uVar44 + 2 & 0xff;
  if (0xd < uVar44 + 2) {
    uVar19 = 0xd;
  }
  uVar38 = (uint8)uVar19;
  xStack_20f8 = 0;
  xStack_20f0 = 0;
  xStack_20e8 = 0;
  xStack_20e0 = 0;
  xStack_20d8 = 0;
  xStack_20d0 = 0;
  xStack_20c8 = 0;
  xStack_20c0 = 0;
  if (uVar52 == 0) {
    uVar30 = 0;
    uVar19 = 1;
code_r0x00011cdc978c:
    uVar51 = uVar19 & 0xff;
  }
  else {
    uVar30 = (uint8)(uVar52 - 1 & 0xff);
    uVar19 = uVar52 + 1;
    if (uVar19 < 6) goto code_r0x00011cdc978c;
  }
  if (uVar51 < (uint4)uVar30) {
    pxVar47 = &xStack_20f8;
  }
  else {
    pxVar47 = &xStack_20f8;
    uVar42 = 0x14;
    uVar46 = uVar30;
    do {
      if (uVar24 <= (uint4)uVar38) {
        uVar19 = uVar24;
        do {
          uVar38 = (uint8)uVar19;
          iVar20 = uVar46 + uVar38 * 5;
          func_0x00011cdc7b10(axStack_16da + uVar46 * 0x2d + uVar38 * 0xe1,0x1a,
                              *(xunknown4 *)((int8)aiStack_1ff4 + uVar46 * 4 + uVar38 * (uVar42 & 0xffffffff)),
                              puVar35 + iVar20,axStack_2076 + iVar20 * 2,(int8)pxVar47 + iVar20,
                              (int8)auStack_1ef0 + iVar20 * 2);
          uVar19 = uVar19 + 1 & 0xff;
          uVar38 = extraout_x13_02;
          puVar35 = extraout_x14_01;
          pxVar47 = extraout_x15_01;
          uVar42 = extraout_x18_01;
        } while (uVar19 <= (uint4)extraout_x13_02);
      }
      uVar19 = (int4)uVar46 + 1U & 0xff;
      uVar46 = (uint8)uVar19;
    } while (uVar19 <= uVar51);
  }
  puVar35 = (uint1 *)&xStack_217a;
  iVar20 = (int8)(int4)uVar52;
  puVar23 = puVar35;
  do {
    uVar42 = (uint8)((int4)puVar23 - (int4)puVar35 & 0xff);
    iVar34 = iVar20 + (int8)(int4)uVar44 * 5;
    uVar46 = uVar30;
    if ((uint4)uVar30 <= uVar51) {
      do {
        if (uVar24 <= (uint4)uVar38) {
          iVar49 = (int8)(int4)uVar46;
          uVar19 = uVar24;
          do {
            iVar49 = iVar49 + (int8)(int4)uVar19 * 5;
            cVar18 = func_0x00011cdc7a20(auStack_2139[iVar34],*(xunknown1 *)((int8)&xStack_20f8 + iVar34),
                                         auStack_2139[iVar49],*(xunknown1 *)((int8)&xStack_20f8 + iVar49),
                                         uVar42 & 0xffffffff);
            if (cVar18 != '\0') {
              extraout_x15_02[3] = extraout_x15_02[3] + 1;
            }
            uVar19 = uVar19 + 1 & 0xff;
            uVar38 = extraout_x13_03;
            iVar49 = extraout_x14_02;
            puVar23 = extraout_x15_02;
            uVar42 = extraout_x18_02;
          } while (uVar19 <= (uint4)extraout_x13_03);
        }
        uVar19 = (int4)uVar46 + 1U & 0xff;
        uVar46 = (uint8)uVar19;
      } while (uVar19 <= uVar51);
      if (uVar44 != 0) {
        uVar46 = uVar30;
        do {
          if (uVar24 <= (uint4)uVar38) {
            iVar49 = (int8)(int4)uVar46;
            iVar34 = iVar20 + (int8)(int4)(uVar44 - 1) * 5;
            uVar19 = uVar24;
            do {
              iVar49 = iVar49 + (int8)(int4)uVar19 * 5;
              cVar18 = func_0x00011cdc7a20(auStack_2139[iVar34],*(xunknown1 *)((int8)&xStack_20f8 + iVar34),
                                           auStack_2139[iVar49],*(xunknown1 *)((int8)&xStack_20f8 + iVar49),
                                           uVar42 & 0xffffffff);
              if (cVar18 != '\0') {
                *extraout_x15_04 = *extraout_x15_04 + 1;
              }
              uVar19 = uVar19 + 1 & 0xff;
              uVar38 = extraout_x13_05;
              iVar49 = extraout_x14_04;
              puVar23 = extraout_x15_04;
              uVar42 = extraout_x18_04;
            } while (uVar19 <= (uint4)extraout_x13_05);
          }
          uVar19 = (int4)uVar46 + 1U & 0xff;
          uVar46 = (uint8)uVar19;
        } while (uVar19 != (uVar51 + 1 & 0xff));
        if (uVar44 == 0xc) goto code_r0x00011cdc95d4;
      }
      uVar46 = uVar30;
      do {
        if (uVar24 <= (uint4)uVar38) {
          iVar49 = (int8)(int4)uVar46;
          iVar34 = iVar20 + (int8)(int4)(uVar44 + 1) * 5;
          uVar19 = uVar24;
          do {
            iVar49 = iVar49 + (int8)(int4)uVar19 * 5;
            cVar18 = func_0x00011cdc7a20(auStack_2139[iVar34],*(xunknown1 *)((int8)&xStack_20f8 + iVar34),
                                         auStack_2139[iVar49],*(xunknown1 *)((int8)&xStack_20f8 + iVar49),
                                         uVar42 & 0xffffffff);
            if (cVar18 != '\0') {
              extraout_x15_03[6] = extraout_x15_03[6] + 1;
            }
            uVar19 = uVar19 + 1 & 0xff;
            uVar38 = extraout_x13_04;
            iVar49 = extraout_x14_03;
            puVar23 = extraout_x15_03;
            uVar42 = extraout_x18_03;
          } while (uVar19 <= (uint4)extraout_x13_04);
        }
        uVar19 = (int4)uVar46 + 1U & 0xff;
        uVar46 = (uint8)uVar19;
      } while (uVar19 <= uVar51);
    }
code_r0x00011cdc95d4:
    puVar23 = puVar23 + 1;
  } while ((uint1 *)((int8)&xStack_2178 + 1) != puVar23);
  uVar2 = *(uint2 *)(iRam000000011cdc9d30 + 0xb306) & 0xff;
  do {
    if (uVar2 <= puVar35[3]) break;
    uVar26 = puVar35[6];
    if (*puVar35 < uVar2) {
      if (uVar2 <= uVar26 && uVar44 != 0xc) {
code_r0x00011cdc9694:
        iVar34 = (int8)(int4)(uVar44 + 1);
        goto code_r0x00011cdc964c;
      }
    }
    else if ((uVar26 < uVar2) || ((uint2)uVar26 <= (uint2)*puVar35)) {
      if (uVar44 != 0) {
        iVar34 = (int8)(int4)(uVar44 - 1);
        goto code_r0x00011cdc964c;
      }
    }
    else if (uVar44 != 0xc) goto code_r0x00011cdc9694;
    puVar35 = puVar35 + 1;
  } while (puVar23 != puVar35);
  iVar34 = (int8)(int4)uVar44;
code_r0x00011cdc964c:
  iVar20 = iVar20 + iVar34 * 5;
  uVar4 = auStack_2139[iVar20];
  uVar26 = *(uint1 *)((int8)&xStack_20f8 + iVar20);
code_r0x00011cdc83fc:
  iStack_2318 = (int8)(int4)uVar52;
  uStack_2328 = (uint8)uVar26;
  uVar38 = (uint8)uVar52;
  puStack_2308 = auStack_1ef0;
  puVar35 = auStack_223d;
  puVar23 = auStack_21fc;
  iVar20 = 0;
  do {
    iVar34 = 0;
    pxVar53 = pxVar57;
    do {
      func_0x00011cdc7b10(pxVar53,uVar4,piVar56[iVar34],puVar35 + iVar34,(int8)pxVar47 + iVar20,puVar23 + iVar34,
                          axStack_2076 + iVar20);
      pxVar53 = pxVar53 + 0xe1;
      iVar34 = iVar34 + 5;
      iVar20 = iVar20 + 10;
      puVar23 = extraout_x13;
      pxVar47 = extraout_x14;
      puVar35 = extraout_x15;
    } while (iVar34 != 0x41);
    pxVar57 = pxVar57 + 0x2d;
    iVar20 = extraout_x18 + 2;
    piVar56 = piVar56 + 1;
    puVar35 = extraout_x15 + 1;
    puVar23 = extraout_x13 + 1;
  } while (iVar20 != 10);
  uVar30 = (uint8)uVar44;
  uVar51 = (uint4)uVar4;
  uStack_22d8 = 0;
  iVar20 = uVar30 * 5 + -0x21bb;
  iVar39 = (int4)(char)param_12;
  iVar6 = (int4)(char)param_11;
  iVar31 = (int8)(char)param_11;
  iVar34 = iVar31 * -5 + -0x226a;
  iVar49 = iVar31 * -5 + -0x2265;
  bVar10 = false;
  do {
    uVar46 = uStack_22d8 & 0xff;
    iVar48 = 0x41;
    uVar42 = (uint8)uVar51;
    do {
      iVar48 = iVar48 + -0x41;
      do {
        cVar16 = func_0x00011cdc7d30(uVar42 & 0xffffffff,uStack_2328,auStack_223d[iVar48],auStack_21fc[iVar48],
                                     uVar46 & 0xffffffff);
        iVar45 = (int4)extraout_x13_00;
        cVar18 = extraout_w15;
        if (cVar16 == '\0') {
          cVar18 = '\0';
        }
        acStack_21bb[iVar48] = cVar18;
        iVar48 = iVar48 + 5;
        uVar46 = extraout_x13_00;
        uVar42 = extraout_x18_00;
      } while (extraout_x14_00 != iVar48);
      iVar48 = extraout_x14_00 + 1;
    } while (iVar48 != 0x46);
    bVar12 = acStack_21bb[iStack_2318 + iVar20 + 0x21bb] == '\0';
    if (bVar12) {
      acStack_21bb[iStack_2318 + iVar20 + 0x21bb] = '\x01';
    }
    iVar48 = 0;
    do {
      (&uStack_226e)[iVar48 + 4] = 0xff;
      (&uStack_226e)[iVar48 + 9] = 0xff;
      puVar35 = (uint1 *)((int8)&xStack_217a + iVar48);
      do {
        puVar23 = puVar35 + 5;
        *puVar35 = 0;
        puVar35 = puVar23;
      } while (auStack_2139 + iVar48 != puVar23);
      iVar48 = iVar48 + 1;
    } while (iVar48 != 5);
    xStack_2254 = 0xff;
    xStack_2244 = 0xff;
    bVar13 = iVar45 != 0;
    xStack_2260 = 0xffffffffffffffff;
    xStack_2258 = 0xffffffff;
    xStack_2250 = 0xffffffffffffffff;
    xStack_2248 = 0xffffffff;
    if (iVar39 < 0) {
code_r0x00011cdc8788:
      uVar42 = uVar38;
code_r0x00011cdc87b8:
      uVar17 = (uint1)uVar42;
      uVar24 = (uint4)(char)uVar17;
      if (((uVar24 == 0) || (uVar24 == uVar52)) ||
         (((&uStack_226e)[(int8)(char)uVar17 + 3] != 0xff || ((&uStack_226e)[(int8)(char)uVar17 + 8] != 0xff)))) {
        if (iVar6 < 0) goto code_r0x00011cdc889c;
        puVar35 = auStack_223d + iVar31 + -0x13;
        iVar40 = (int8)(char)uVar17;
        iVar48 = iVar40 + (int8)iVar6 * 5;
        iVar32 = 0;
        iVar37 = 0;
        do {
          if (acStack_21bb[iVar32 + iVar48] == '\0') {
            if (uVar24 == 0) {
              uVar19 = (int4)uVar42 + 1;
              cVar18 = (char)uVar19;
              uVar27 = 0;
              if (iVar6 < 0xd) goto code_r0x00011cdc88a0;
              uVar42 = (uint8)(uVar19 & 0xff);
              goto code_r0x00011cdc87b8;
            }
            uVar33 = (&uStack_226e)[iVar40 + 3];
            uVar19 = (uint4)uVar33;
            if ((uVar33 == 0xff) || (iVar43 = iVar6 - iVar37, iVar43 <= (int4)(uint4)uVar33)) break;
            if (bVar13 && uVar24 != uVar52) goto code_r0x00011cdc8880;
          }
          else {
            *(xunknown1 *)((int8)&xStack_217a + iVar32 + iVar48) = 1;
            uVar33 = param_11 - (char)iVar37;
            (&uStack_226e)[iVar40 + 4] = uVar33;
            *puVar35 = uVar17;
            iVar43 = iVar6 - iVar37;
            if ((&uStack_226e)[iVar40 + 9] == 0xff || (int4)(uint4)(&uStack_226e)[iVar40 + 9] < iVar43) {
              (&uStack_226e)[iVar40 + 9] = uVar33;
            }
            if (((uVar24 != 0 && bVar13) && uVar24 != uVar52) &&
               (uVar19 = (uint4)(&uStack_226e)[iVar40 + 3], uVar19 != 0xff)) {
code_r0x00011cdc8880:
              if (iVar43 <= (int4)uVar19 && param_13 != -1) break;
            }
          }
          iVar37 = iVar37 + 1;
          puVar35 = puVar35 + -1;
          iVar32 = iVar32 + -5;
        } while (iVar37 != uVar44 + 1);
        cVar18 = uVar17 + 1;
        if (iVar6 < 0xd) {
code_r0x00011cdc889c:
          cVar18 = uVar17 + 1;
          uVar27 = uVar24;
code_r0x00011cdc88a0:
          iVar37 = iVar6;
          do {
            uVar33 = (uint1)iVar37;
            if (acStack_21bb[(int8)(int4)uVar27 + (int8)iVar37 * 5] == '\0') {
              if (uVar24 == 0) goto code_r0x00011cdc892c;
              if (((&uStack_226e)[(int8)(char)uVar17 + 8] == 0xff) ||
                 ((int4)(uint4)(&uStack_226e)[(int8)(char)uVar17 + 8] <= iVar37)) break;
            }
            else {
              *(xunknown1 *)((int8)&xStack_217a + (int8)(int4)uVar27 + (int8)iVar37 * 5) = 1;
              (&uStack_226e)[(int8)(char)uVar17 + 9] = uVar33;
              auStack_223d[(int8)(char)uVar33 + -0x13] = uVar17;
              if ((&uStack_226e)[(int8)(char)uVar17 + 4] == 0xff ||
                  iVar37 < (int4)(uint4)(&uStack_226e)[(int8)(char)uVar17 + 4]) {
                (&uStack_226e)[(int8)(char)uVar17 + 4] = uVar33;
              }
            }
            if ((((uVar24 != 0 && bVar13) && uVar27 != uVar52) &&
                ((int4)(uint4)(&uStack_226e)[(int8)(char)uVar17 + 8] <= iVar37 && param_13 != '\x01')) ||
               (iVar37 = (int4)(char)(uVar33 + 1), 0xc < iVar37)) break;
          } while( true );
        }
        if (cVar18 == '\x05') goto code_r0x00011cdc89e4;
code_r0x00011cdc892c:
        uVar42 = (uint8)((int4)uVar42 + 1U & 0xff);
        goto code_r0x00011cdc87b8;
      }
    }
    else {
      iVar43 = 0;
      iVar48 = (int8)(char)param_12 + 1;
      iVar32 = (int8)iVar6 * 5 + (int8)(char)param_12;
      iVar37 = iVar39;
      do {
        bVar14 = iVar39 - iVar43 == uVar52;
        bVar15 = iVar37 == 5;
        if (((!bVar15 && !bVar14) && ((&uStack_226e)[iVar48 + 4] == 0xff)) && ((&uStack_226e)[iVar48 + 9] == 0xff))
        break;
        uVar17 = (uint1)iVar37;
        if (iVar6 < 0) {
code_r0x00011cdc86dc:
          puVar35 = &uStack_226e + iVar31 + 0xe;
          iVar37 = 0;
          iVar40 = iVar32;
          do {
            if (acStack_21bb[iVar40] == '\0') {
              if (((bVar15 || bVar14) || ((&uStack_226e)[iVar48 + 9] == 0xff)) ||
                 ((int4)(uint4)(&uStack_226e)[iVar48 + 9] <= iVar6 + iVar37)) break;
            }
            else {
              *(xunknown1 *)((int8)&xStack_217a + iVar40) = 1;
              uVar5 = param_11 + (char)iVar37;
              (&uStack_226e)[iVar32 + iVar49 + 0x226e] = uVar5;
              *puVar35 = uVar17;
              uVar24 = iVar6 + iVar37;
              uVar33 = (&uStack_226e)[iVar32 + iVar34 + 0x226e];
              uVar19 = (uint4)uVar33;
              bVar9 = false;
              bVar11 = false;
              if (uVar19 != 0xff) {
                bVar9 = (int4)(uVar33 - uVar24) < 0;
                bVar11 = uVar33 == uVar24;
              }
              if (!bVar11 && bVar9 == (uVar19 != 0xff && SBORROW4(uVar19,uVar24))) {
                (&uStack_226e)[iVar32 + iVar34 + 0x226e] = uVar5;
              }
              if ((!bVar14 && bVar13) &&
                 ((int4)(uint4)(&uStack_226e)[iVar48 + 9] <= (int4)uVar24 && param_13 != '\x01')) break;
            }
            iVar37 = iVar37 + 1;
            puVar35 = puVar35 + 1;
            iVar40 = iVar40 + 5;
          } while (iVar37 != (0xc - uVar44 & 0xff) + 1);
        }
        else {
          puVar35 = &uStack_226e + iVar31 + 0xe;
          iVar37 = 0;
          iVar40 = iVar32;
          do {
            if (acStack_21bb[iVar40] == '\0') {
              if (bVar15 || bVar14) break;
              uVar33 = (&uStack_226e)[iVar48 + 4];
              uVar24 = (uint4)uVar33;
              if ((uVar33 == 0xff) || (iVar50 = iVar6 - iVar37, iVar50 <= (int4)(uint4)uVar33)) break;
              if (iVar45 != 0) goto code_r0x00011cdc86c8;
            }
            else {
              *(xunknown1 *)((int8)&xStack_217a + iVar40) = 1;
              uVar33 = param_11 - (char)iVar37;
              (&uStack_226e)[iVar32 + iVar34 + 0x226e] = uVar33;
              *puVar35 = uVar17;
              iVar50 = iVar6 - iVar37;
              if ((&uStack_226e)[iVar32 + iVar49 + 0x226e] == 0xff ||
                  (int4)(uint4)(&uStack_226e)[iVar32 + iVar49 + 0x226e] < iVar50) {
                (&uStack_226e)[iVar32 + iVar49 + 0x226e] = uVar33;
              }
              if ((!bVar14 && bVar13) && (uVar24 = (uint4)(&uStack_226e)[iVar48 + 4], uVar24 != 0xff)) {
code_r0x00011cdc86c8:
                if (iVar50 <= (int4)uVar24 && param_13 != -1) break;
              }
            }
            iVar37 = iVar37 + 1;
            puVar35 = puVar35 + -1;
            iVar40 = iVar40 + -5;
          } while (uVar44 + 1 != iVar37);
          if (iVar6 < 0xd) goto code_r0x00011cdc86dc;
        }
        iVar37 = (int4)(char)(uVar17 - 1);
        iVar48 = iVar48 + -1;
        iVar32 = iVar32 + -1;
        iVar43 = iVar43 + 1;
      } while (iVar37 != -1);
      if (iVar39 < 5) goto code_r0x00011cdc8788;
    }
code_r0x00011cdc89e4:
    if (bVar12) {
      acStack_21bb[iStack_2318 + iVar20 + 0x21bb] = '\0';
      uVar17 = (&uStack_226e)[uVar38 + 4];
      uVar33 = (&uStack_226e)[uVar38 + 9];
      uVar5 = auStack_223d[uVar30 - 0x13];
      uVar24 = (uint4)(&uStack_226e)[uVar30 + 0xe];
      if (((uint4)uVar17 != (uint4)uVar33) || (uVar24 != uVar5)) {
        *(xunknown1 *)((int8)&xStack_217a + iStack_2318 + uVar30 * 5) = 0;
        bVar12 = false;
        if (uVar44 == uVar17 && (uint4)uVar17 < (uint4)uVar33) {
          (&uStack_226e)[uVar38 + 4] = uVar17 + 1;
          bVar12 = false;
        }
      }
      if ((uVar44 == uVar33) && ((&uStack_226e)[uVar38 + 4] < uVar44)) {
        (&uStack_226e)[uVar38 + 9] = param_11 - 1;
      }
      if (uVar52 == uVar24) {
        if (uVar52 < uVar5) {
          (&uStack_226e)[uVar30 + 0xe] = param_12 + 1;
        }
      }
      else if ((uVar52 == uVar5) && (uVar24 < uVar52)) {
        auStack_223d[uVar30 - 0x13] = param_12 - 1;
      }
    }
    iVar40 = iRam000000011cdc9d48;
    iVar32 = iRam000000011cdc9d40;
    iVar48 = 0;
    uVar33 = 0;
    uVar17 = 0xff;
    do {
      uVar5 = (&uStack_226e)[iVar48 + 4];
      if (uVar17 < (&uStack_226e)[iVar48 + 4]) {
        uVar5 = uVar17;
      }
      uVar17 = uVar5;
      uVar5 = (&uStack_226e)[iVar48 + 9];
      if (uVar5 != 0xff && uVar33 < uVar5) {
        uVar33 = uVar5;
      }
      iVar48 = iVar48 + 1;
    } while (iVar48 != 5);
    uVar17 = (uVar33 + 1) - uVar17;
    uVar24 = (uint4)uVar17;
    if (bVar13 && 7 < uVar24) goto code_r0x00011cdc8c7c;
    if ((uVar24 <= (((uint4)*puRam000000011cdc9d38 * (uint4)*(uint2 *)(iRam000000011cdc9d30 + 0xb2f2)) / 100 & 0xff))
       && ((bool)(iVar45 == 1 & (bVar10 ^ 1U)))) {
code_r0x00011cdc98b8:
      bVar10 = false;
code_r0x00011cdc8c7c:
      iVar20 = 0;
      uVar27 = 0;
      uVar19 = 0;
      uVar24 = 0;
      do {
        uVar17 = *(uint1 *)(iVar20 + iRam000000011cdc9d48);
        if ((uVar17 != 0xff) && (uVar33 = *(uint1 *)(iVar20 + iRam000000011cdc9d40), uVar33 != 0xff)) {
          uVar55 = (uint4)(uint1)((uVar17 + 1) - uVar33);
          uVar24 = uVar24 + uVar55 & 0xff;
          uVar19 = uVar19 + uVar55 * uVar33 & 0xffff;
          uVar27 = uVar27 + uVar55 * uVar17 & 0xffff;
        }
        iVar20 = iVar20 + 1;
      } while (iVar20 != 5);
      uVar55 = 0;
      if (uVar24 != 0) {
        uVar55 = ((uVar24 >> 1) + uVar19 * 100) / uVar24;
      }
      uVar19 = 0;
      if (uVar24 != 0) {
        uVar19 = ((uVar24 >> 1) + uVar27 * 100) / uVar24;
      }
      uVar55 = uVar55 + uVar19;
      uVar24 = uVar55 >> 1;
      if (uVar24 % 100 == 0x32) {
        if (param_13 == '\x01') {
          *puRam000000011cdc9cf0 = (uint1)((uVar24 + 99) / 100);
        }
        else if (param_13 == -1) {
          *puRam000000011cdc9cf0 = (uint1)(uVar55 / 200);
        }
        else if (uVar24 < uVar44 * 100) {
          *puRam000000011cdc9cf0 = (uint1)((uVar24 + 99) / 100);
        }
        else {
          *puRam000000011cdc9cf0 = (uint1)(uVar55 / 200);
        }
      }
      else {
        *puRam000000011cdc9cf0 = (uint1)((uint8)(uVar24 + 0x32) / 100);
      }
      iVar20 = 0;
      uVar24 = 0;
      uVar44 = 0;
      uVar38 = 0;
      do {
        uVar17 = *(uint1 *)(iVar20 + (int8)pxRam000000011cdc9d58);
        if ((uVar17 != 0xff) && (uVar33 = *(uint1 *)(iVar20 + (int8)pxRam000000011cdc9d50), uVar33 != 0xff)) {
          uVar19 = (uint4)(uint1)((uVar17 + 1) - uVar33);
          uVar38 = (uint8)(uVar19 + (int4)uVar38 & 0xff);
          uVar44 = uVar44 + uVar19 * uVar33 & 0xffff;
          uVar24 = uVar24 + uVar19 * uVar17 & 0xffff;
        }
        iVar20 = iVar20 + 1;
      } while (iVar20 != 0xd);
      iVar39 = (int4)(uVar38 >> 1);
      uVar19 = 0;
      uVar27 = (uint4)uVar38;
      if (uVar27 != 0) {
        uVar19 = (iVar39 + uVar44 * 100) / uVar27;
      }
      uVar44 = 0;
      if (uVar27 != 0) {
        uVar44 = (iVar39 + uVar24 * 100) / uVar27;
      }
      uVar24 = uVar19 + uVar44 >> 1;
      bVar12 = bVar10;
      if (uVar24 % 100 == 0x32) {
        if (uVar24 < uVar52 * 100) {
          uVar44 = (uVar24 + 99) / 100;
          uVar52 = uVar44 & 0xff;
          *puRam000000011cdc9cf8 = (uint1)uVar44;
        }
        else {
          uVar44 = (uVar19 + uVar44) / 200;
          uVar52 = uVar44 & 0xff;
          *puRam000000011cdc9cf8 = (uint1)uVar44;
        }
      }
      else {
        uVar38 = (uint8)(uVar24 + 0x32) / 100;
        uVar52 = (uint4)uVar38 & 0xff;
        *puRam000000011cdc9cf8 = (uint1)uVar38;
      }
code_r0x00011cdc8dfc:
      cVar18 = *pcRam000000011cdc9d60;
      uVar17 = *puRam000000011cdc9cf0;
      func_0x00011ca3625c(puStack_2308,0,0x816);
      puVar35 = puRam000000011cdc9d20;
      *puRam000000011cdc9d20 = 0x2d;
      puVar23 = puRam000000011cdc9d28;
      *puRam000000011cdc9d28 = 0x2d;
      if (cVar18 == '\x02') {
        iVar20 = 0x41;
        do {
          iVar34 = iVar20 + -0x41;
          do {
            iVar49 = iVar34;
            if (*(char *)((int8)&xStack_217a + iVar49) != '\0') {
              iVar34 = (uint8)auStack_21fc[iVar49] + (uint8)auStack_223d[iVar49] * 0x2e;
              *(char *)((int8)auStack_1ef0 + iVar34) = *(char *)((int8)auStack_1ef0 + iVar34) + '\x01';
            }
            iVar34 = iVar49 + 5;
          } while (iVar49 + 5 != iVar20);
          iVar20 = iVar49 + 6;
        } while (iVar20 != 0x46);
        if (*(char *)((int8)auStack_1ef0 + uStack_2328 + (int8)(int4)uVar51 * 0x2e) == '\0') {
          if (uVar51 == 0) {
            uStack_226d = 0x13;
            uStack_226e = 0;
            uStack_226c = 1;
            xStack_227a = 0x2c;
            auStack_226b[0] = 0x19;
            uStack_2279 = 0x1a;
            puVar35 = &uStack_226e;
            uVar38 = 0;
          }
          else {
            func_0x00011cdc7880(uVar51,&uStack_226d,&uStack_226e,&uStack_226c,&xStack_227a,auStack_226b,&uStack_2279);
            uVar38 = extraout_x9_00;
            puVar35 = extraout_x10_00;
          }
          if (uVar26 == 0) {
            auStack_2139[1] = 0x13;
            auStack_2139[0] = 0;
            auStack_2139[2] = 1;
            uStack_2278 = 0x2c;
            auStack_2139[3] = 0x19;
            uStack_2277 = 0x1a;
          }
          else {
            func_0x00011cdc7880(uStack_2328,auStack_2139 + 1,auStack_2139,auStack_2139 + 2,&uStack_2278,
                                auStack_2139 + 3,&uStack_2277);
            uVar38 = extraout_x9;
            puVar35 = extraout_x10;
          }
          uVar26 = 0;
          iVar20 = 0;
          bVar10 = false;
          uVar44 = (uint4)*puRam000000011cdc9d28;
          uVar30 = (uint8)*puRam000000011cdc9d20;
          do {
            uVar42 = (uint8)puVar35[iVar20];
            iVar34 = 0;
            do {
              uVar4 = *(uint1 *)((int8)auStack_1ef0 + (uint8)auStack_2139[iVar34] + uVar42 * 0x2e);
              if (uVar26 < uVar4) {
                bVar10 = true;
                uVar30 = uVar42;
                uVar44 = (uint4)auStack_2139[iVar34];
                uVar26 = uVar4;
              }
              iVar34 = iVar34 + 1;
            } while (iVar34 != 4);
            iVar34 = 0;
            do {
              uVar4 = *(uint1 *)((int8)puStack_2308 + iVar34 + uVar42 * 0x2e);
              if (uVar26 < uVar4) {
                bVar10 = true;
                uVar30 = uVar42;
                uVar44 = (uint4)iVar34 & 0xff;
                uVar26 = uVar4;
              }
              iVar34 = iVar34 + 1;
            } while (iVar34 != 0x2e);
            iVar20 = iVar20 + 1;
          } while (iVar20 != 4);
          uVar42 = (uint8)*puRam000000011cdc9d20;
          if (bVar10) {
            *puRam000000011cdc9d20 = (uint1)uVar30;
            *puRam000000011cdc9d28 = (uint1)uVar44;
            uVar42 = uVar30;
          }
          bVar10 = false;
          uVar44 = (uint4)*puRam000000011cdc9d28;
          puVar36 = puStack_2308;
          do {
            iVar20 = 0;
            do {
              if (uVar26 < *(uint1 *)((int8)puVar36 + iVar20)) {
                uVar42 = uVar38 & 0xffffffff;
                bVar10 = true;
                uVar44 = (uint4)iVar20 & 0xff;
                uVar26 = *(uint1 *)((int8)puVar36 + iVar20);
              }
              iVar20 = iVar20 + 1;
            } while (iVar20 != 0x2e);
            uVar24 = (int4)uVar38 + 1U & 0xff;
            uVar38 = (uint8)uVar24;
            puVar36 = (uint8 *)((int8)puVar36 + 0x2e);
          } while (uVar24 != 0x2d);
          if (bVar10) {
            *puRam000000011cdc9d20 = (uint1)uVar42;
            *puRam000000011cdc9d28 = (uint1)uVar44;
          }
          if (uVar26 < 2) {
            *puRam000000011cdc9d20 = auStack_223d[(int8)(int4)uVar52 + (uint8)uVar17 * 5];
            *puRam000000011cdc9d28 = auStack_21fc[(int8)(int4)uVar52 + (uint8)uVar17 * 5];
            cVar18 = *pcRam000000011cdc9d60;
          }
          else {
            cVar18 = *pcRam000000011cdc9d60;
          }
        }
        else {
          *puRam000000011cdc9d20 = uVar4;
          *puRam000000011cdc9d28 = uVar26;
        }
      }
      else {
        *puVar35 = uVar4;
        *puVar23 = uVar26;
      }
      if (uVar51 == 0) {
        uStack_2279 = 0x13;
        uStack_2277 = 1;
        uStack_226e = 0x2c;
        auStack_2139[0] = 0x19;
        auStack_1ef0[0] = CONCAT71(auStack_1ef0[0]._1_7_,0x1a);
      }
      else {
        func_0x00011cdc7880(uVar51,&uStack_2279,&uStack_2278,&uStack_2277,&uStack_226e,auStack_2139,puStack_2308);
      }
      uVar38 = (uint8)(*(uint2 *)(iRam000000011cdc9d30 + 0xb2e0) & 0xff);
      iVar20 = 0x41;
      do {
        iVar34 = iVar20 + -0x41;
        do {
          cVar16 = func_0x00011cdc7d30(uVar51,uStack_2328,auStack_223d[iVar34],auStack_21fc[iVar34],
                                       uVar38 & 0xffffffff);
          uVar52 = extraout_w18 + 1 & 0xff;
          if (cVar16 == '\0') {
            uVar52 = extraout_w18;
          }
          iVar34 = extraout_x13_01 + 5;
          uVar38 = extraout_x15_00;
        } while (iVar20 != iVar34);
        iVar20 = iVar20 + 1;
      } while (iVar20 != 0x46);
      uVar51 = 1;
      if (*(int4 *)(iRam000000011cdc9ce0 + 0x2e28) != 2) {
        uVar51 = (uint4)((uVar52 & 0xffff) <= (uint4)*(uint2 *)(iRam000000011cdc9d30 + 0xb2e2));
      }
      uVar52 = (uint4)(extraout_w14 * 0x32) / 100;
      if (bVar12 && cVar18 == '\x02') {
        uVar52 = 0;
      }
      return uVar51 * uVar52 & 0xff;
    }
    iVar48 = 0;
    do {
      *(uint1 *)(iVar48 + iVar32) = (&uStack_226e)[iVar48 + 4];
      *(uint1 *)(iVar48 + iVar40) = (&uStack_226e)[iVar48 + 9];
      pxVar8 = pxRam000000011cdc9d58;
      pxVar47 = pxRam000000011cdc9d50;
      iVar48 = iVar48 + 1;
    } while (iVar48 != 5);
    iVar48 = 8;
    *pxRam000000011cdc9d50 = xStack_2260;
    *pxVar8 = xStack_2250;
    do {
      *(uint1 *)(iVar48 + (int8)pxVar47) = (&uStack_226e)[iVar48 + 0xe];
      *(uint1 *)(iVar48 + (int8)pxVar8) = auStack_223d[iVar48 + -0x13];
      iVar48 = iVar48 + 1;
    } while (iVar48 != 0xd);
    *puRam000000011cdc9d38 = uVar17;
    *pcRam000000011cdc9d60 = (char)extraout_x13_00;
    bVar10 = bVar12;
    if ((int4)uStack_22d8 == 0) {
      if (!bVar12 && *(uint2 *)(iRam000000011cdc9d30 + 0xb2f0) <= uVar24) goto code_r0x00011cdc98b8;
      iVar48 = func_0x00011ca3625c(auStack_2139,0,0x41);
      auStack_1ef0[0] = 0;
      auStack_1ef0[1] = 0;
      auStack_1ef0[2] = 0;
      auStack_1ef0[3] = 0;
      auStack_1ef0[4] = 0;
      auStack_1ef0[5] = 0;
      auStack_1ef0[6] = 0;
      auStack_1ef0[7] = 0;
      auStack_1ef0[8] = auStack_1ef0[8] & 0xffffffffffffff00;
      uVar24 = (uint4)(*(uint2 *)(iRam000000011cdc9d68 + 0x12f8) >> 1);
      uVar27 = 6 - uVar24 & 0xffff;
      uVar24 = uVar24 + 6;
      uVar28 = (uint4)(*(uint2 *)(iRam000000011cdc9d68 + 0x12fa) >> 1);
      uVar17 = 0;
      uVar55 = 0;
      for (uVar19 = 2 - uVar28; uVar19 = uVar19 & 0xffff, uVar19 <= uVar28 + 2; uVar19 = uVar19 + 1) {
        if (uVar27 <= uVar24) {
          uVar33 = 0;
          uVar41 = uVar27;
          do {
            if (acStack_21bb[(int8)(int4)uVar19 + (uint8)uVar41 * 5] == '\0') {
              uVar33 = 0;
            }
            else {
              *(char *)(iVar48 + (int4)uVar55) = (char)uVar41;
              uVar33 = uVar33 + 1;
              if (uVar17 <= uVar33) {
                uVar17 = uVar33;
              }
              *(char *)((int8)puStack_2308 + (int8)(int4)uVar55) = (char)uVar19;
              uVar55 = uVar55 + 1 & 0xffff;
            }
            uVar41 = uVar41 + 1 & 0xffff;
          } while (uVar41 <= uVar24);
        }
      }
      if (*(uint2 *)(iRam000000011cdc9d30 + 0xb2f6) <= uVar55) {
        uVar19 = 0;
        uVar24 = 0;
        for (iVar20 = 0; ((uint4)iVar20 & 0xffff) < uVar55; iVar20 = iVar20 + 1) {
          uVar24 = uVar24 + *(uint1 *)(iVar48 + iVar20) & 0xffff;
          uVar19 = uVar19 + *(uint1 *)((int8)puStack_2308 + iVar20) & 0xffff;
        }
        if (uVar55 != 0) {
          uVar27 = 0;
          if (uVar55 != 0) {
            uVar27 = ((uVar55 >> 1) + uVar24 * 100) / uVar55;
          }
          uVar24 = uVar27 & 0xffff;
          uVar27 = 0;
          if (uVar55 != 0) {
            uVar27 = ((uVar55 >> 1) + uVar19 * 100) / uVar55;
          }
          uVar19 = uVar27 & 0xffff;
        }
        if (uVar24 % 100 == 0x32) {
          if (param_13 == '\x01') {
            *puRam000000011cdc9cf0 = (uint1)((uVar24 + 99) / 100);
          }
          else {
            uVar33 = (uint1)(uVar24 / 100);
            if (param_13 == -1) {
              *puRam000000011cdc9cf0 = uVar33;
            }
            else if (uVar24 < uVar44 * 100) {
              *puRam000000011cdc9cf0 = (uint1)((uVar24 + 99) / 100);
            }
            else {
              *puRam000000011cdc9cf0 = uVar33;
            }
          }
        }
        else {
          *puRam000000011cdc9cf0 = (uint1)((uVar24 + 0x32) / 100);
        }
        if (uVar19 % 100 == 0x32) {
          if (uVar19 < uVar52 * 100) {
            *puRam000000011cdc9cf8 = (uint1)((uVar19 + 99) / 100);
          }
          else {
            *puRam000000011cdc9cf8 = (uint1)(uVar19 / 100);
          }
        }
        else {
          *puRam000000011cdc9cf8 = (uint1)((uVar19 + 0x32) / 100);
        }
        *puRam000000011cdc9d38 = uVar17;
        uVar52 = (uint4)*puRam000000011cdc9cf8;
        goto code_r0x00011cdc8dfc;
      }
    }
    else if (iVar45 == 1) {
      if ((*(int4 *)(iRam000000011cdc9ce0 + 0x2e28) == 2) &&
         (!bVar12 && *(uint2 *)(iRam000000011cdc9d30 + 0xb2f4) <= uVar24)) goto code_r0x00011cdc98b8;
    }
    else if (iVar45 == 2) goto code_r0x00011cdc8c7c;
    uStack_22d8 = (uint8)((int4)uStack_22d8 + 1);
  } while( true );
}
