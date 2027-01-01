
void F_ACB90(int8 param_1,uint4 *param_2,uint4 *param_3,int4 *param_4,int4 param_5,int8 param_6,int8 param_7,
            int4 param_8)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown1 xVar3;
  int8 iVar4;
  xunknown8 xVar5;
  int4 iVar6;
  uint4 uVar7;
  int8 iVar8;
  uint4 *puVar9;
  xunknown8 *pxVar10;
  xunknown8 *pxVar11;
  int4 *piVar12;
  uint4 uVar13;
  uint4 *puVar14;
  xunknown8 *pxVar15;
  uint4 uVar16;
  xunknown8 *pxVar17;
  int4 extraout_w18;
  xunknown8 xVar18;
  int4 iVar19;
  xunknown1 *pxVar20;
  int4 iVar22;
  int8 iVar21;
  uint4 uVar23;
  
  iVar8 = param_1 + 0x2a8;
  if (*(int4 *)(param_7 + 0xc) == 1) {
    *(uint4 **)(param_1 + 0x298) = param_2;
    *(xunknown4 *)(param_1 + 0x2a0) = 0;
    *(xunknown4 *)(param_1 + 0x2a8) = 8;
    *(uint4 **)(param_1 + 0x2b0) = param_2 + 1;
    param_2[1] = param_2[1] << 3;
    *(xunknown4 *)(param_1 + 0x2a8) = 5;
    *(int4 *)(param_1 + 0x2a0) = *(int4 *)(param_1 + 0x2a0) + 3;
    iVar6 = func_0x00011cae2b00(param_1,iVar8,param_6);
    *(int4 *)(param_1 + 0x2a0) = *(int4 *)(param_1 + 0x2a0) + iVar6;
  }
  else {
    if (param_8 == 0) {
      *(uint4 **)(param_1 + 0x298) = param_2;
      *(xunknown4 *)(param_1 + 0x2a0) = 0;
      *(xunknown4 *)(param_1 + 0x2a8) = 8;
      *(uint4 **)(param_1 + 0x2b0) = param_2 + 1;
      param_2[1] = param_2[1] << 3 | 1;
      *(xunknown4 *)(param_1 + 0x2a8) = 5;
      *(int4 *)(param_1 + 0x2a0) = *(int4 *)(param_1 + 0x2a0) + 3;
    }
    iVar6 = func_0x00011cae2890(param_1,iVar8,param_6,param_6 + (int8)*(char *)(param_6 + 0x511) * 0x520,1,param_8);
    *(int4 *)(param_1 + 0x2a0) = *(int4 *)(param_1 + 0x2a0) + iVar6;
  }
  if (*(int4 *)(param_7 + 0xc) != 1 && param_8 != 1) {
    return;
  }
  iVar6 = func_0x00011cae12e0(param_1,iVar8,param_5 + 6);
  puVar14 = *(uint4 **)(param_1 + 0x2b0);
  uVar13 = *(uint4 *)(param_1 + 0x2a8);
  iVar6 = extraout_w18 - iVar6;
  uVar16 = *puVar14;
  if ((int4)uVar13 < 4) {
    *(uint4 **)(param_1 + 0x2b0) = puVar14 + 1;
    *puVar14 = 7 >> (3 - uVar13 & 0x1f) | uVar16 << (uint8)(uVar13 & 0x1f);
    *(uint4 *)(param_1 + 0x2a8) = uVar13 + 0x1d;
    puVar14[1] = 7;
    uVar13 = *(uint4 *)(param_1 + 0x2a8);
  }
  else {
    uVar13 = uVar13 - 3;
    *puVar14 = uVar16 << 3 | 7;
    *(uint4 *)(param_1 + 0x2a8) = uVar13;
  }
  uVar16 = 0;
  *(int4 *)(param_1 + 0x2a0) = *(int4 *)(param_1 + 0x2a0) + 3;
  piVar12 = *(int4 **)(param_1 + 0x2b0);
  if (uVar13 != 0x20) {
    iVar6 = iVar6 + (uVar13 & 7);
    uVar16 = uVar13 >> 3;
    iVar19 = *piVar12;
    *(int4 **)(param_1 + 0x2b0) = piVar12 + 1;
    *piVar12 = iVar19 << (uint8)(uVar13 & 0x1f);
    *(xunknown4 *)(param_1 + 0x2a8) = 0x20;
    piVar12[1] = 0;
    piVar12 = *(int4 **)(param_1 + 0x2b0);
  }
  *param_3 = ((int4)piVar12 - (int4)*(xunknown8 *)(param_1 + 0x298)) - uVar16;
  *(int4 *)(param_1 + 0x2a0) = *(int4 *)(param_1 + 0x2a0) + iVar6;
  *param_4 = (param_5 + *param_4) - iVar6;
  if (*(uint4 *)(param_1 + 0xa0) < 2) {
    uVar16 = param_2[1];
    *(xunknown4 *)(param_1 + 0x2a8) = 0x20;
    *(uint4 **)(param_1 + 0x2b0) = param_2;
    *param_2 = *param_2 << 0xc | 0xfff;
    *(xunknown4 *)(param_1 + 0x2a8) = 0x14;
    puVar14 = *(uint4 **)(param_1 + 0x2b0);
    if (*(int4 *)(param_1 + 0xa0) == 0) {
      *puVar14 = *puVar14 * 2 | 1;
      *(xunknown4 *)(param_1 + 0x2a8) = 0x13;
    }
    else {
      *puVar14 = *puVar14 * 2;
      *(xunknown4 *)(param_1 + 0x2a8) = 0x13;
    }
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) << 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 0x11;
    **(uint4 **)(param_1 + 0x2b0) = **(uint4 **)(param_1 + 0x2b0) * 2 | 1;
    *(xunknown4 *)(param_1 + 0x2a8) = 0x10;
    **(uint4 **)(param_1 + 0x2b0) = **(uint4 **)(param_1 + 0x2b0) << 2 | 1;
    *(xunknown4 *)(param_1 + 0x2a8) = 0xe;
    **(uint4 **)(param_1 + 0x2b0) = *(uint4 *)(param_7 + 0x18) | **(uint4 **)(param_1 + 0x2b0) << 4;
    *(xunknown4 *)(param_1 + 0x2a8) = 10;
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) * 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 9;
    **(uint4 **)(param_1 + 0x2b0) = *(uint4 *)(param_7 + 0xc) | **(uint4 **)(param_1 + 0x2b0) << 3;
    *(xunknown4 *)(param_1 + 0x2a8) = 6;
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) * 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 5;
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) * 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 4;
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) * 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 3;
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) * 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 2;
    puVar14 = *(uint4 **)(param_1 + 0x2b0);
    uVar13 = *param_3;
    uVar1 = *puVar14;
    *(uint4 **)(param_1 + 0x2b0) = puVar14 + 1;
    *puVar14 = (int4)uVar13 >> 0xb | uVar1 << 2;
    *(xunknown4 *)(param_1 + 0x2a8) = 0x15;
    puVar14[1] = uVar13;
    puVar14 = *(uint4 **)(param_1 + 0x2b0);
    uVar1 = *(uint4 *)(param_1 + 0x2a8);
    uVar13 = *param_4 >> (*(int4 *)(param_7 + 0x14) + 4U & 0x1f);
    if (0x7ff < (int4)uVar13) {
      uVar13 = 0x7ff;
    }
    uVar7 = *puVar14;
    if ((int4)uVar13 < 0) {
      uVar13 = 0;
    }
    if ((int4)uVar1 < 0xc) {
      *(uint4 **)(param_1 + 0x2b0) = puVar14 + 1;
      *puVar14 = (int4)uVar13 >> (0xb - uVar1 & 0x1f) | uVar7 << (uint8)(uVar1 & 0x1f);
      *(uint4 *)(param_1 + 0x2a8) = uVar1 + 0x15;
      puVar14[1] = uVar13;
    }
    else {
      *puVar14 = uVar13 | uVar7 << 0xb;
      *(uint4 *)(param_1 + 0x2a8) = uVar1 - 0xb;
    }
    iVar19 = 2;
    **(int4 **)(param_1 + 0x2b0) = **(int4 **)(param_1 + 0x2b0) * 2;
    iVar6 = *(int4 *)(param_1 + 0x2a8) + -1;
    *(int4 *)(param_1 + 0x2a8) = iVar6;
    if (iVar6 < 0) goto code_r0x00011cae3134;
    while (puVar14 = *(uint4 **)(param_1 + 0x2b0), iVar19 != 1) {
      while( true ) {
        iVar19 = 1;
        *puVar14 = *puVar14 * 2;
        iVar6 = *(int4 *)(param_1 + 0x2a8) + -1;
        *(int4 *)(param_1 + 0x2a8) = iVar6;
        if (-1 < iVar6) break;
code_r0x00011cae3134:
        *(xunknown4 *)(param_1 + 0x2a8) = 0x20;
        puVar14 = (uint4 *)(*(int8 *)(param_1 + 0x2b0) + 4);
        *(uint4 **)(param_1 + 0x2b0) = puVar14;
        if (iVar19 == 1) goto code_r0x00011cae314c;
      }
    }
code_r0x00011cae314c:
    uVar13 = 7;
    while( true ) {
      *puVar14 = (uint1)((uint1)uVar16 >> (uint8)(uVar13 & 0x1f)) & 1 | *puVar14 << 1;
      iVar6 = *(int4 *)(param_1 + 0x2a8) + -1;
      *(int4 *)(param_1 + 0x2a8) = iVar6;
      if (iVar6 < 0) {
        *(xunknown4 *)(param_1 + 0x2a8) = 0x20;
        *(int8 *)(param_1 + 0x2b0) = *(int8 *)(param_1 + 0x2b0) + 4;
      }
      uVar13 = uVar13 - 1;
      if (uVar13 == 0xffffffff) break;
      puVar14 = *(uint4 **)(param_1 + 0x2b0);
    }
    iVar6 = *(int4 *)(param_1 + 0x140) - (*param_3 * 0x8000 - *(int4 *)(param_1 + 0x13c));
    *(int4 *)(param_1 + 0x140) = iVar6;
    *param_4 = iVar6 >> 0xc;
    return;
  }
  uVar16 = *param_3;
  iVar6 = ((int4)uVar16 >> 2) + 1;
  if (*(uint4 *)(param_1 + 0xa0) != 2) {
    if (0 < iVar6) {
      iVar6 = 0;
      puVar14 = param_2;
      do {
        uVar16 = *puVar14;
        iVar6 = iVar6 + 1;
        xVar3 = *(xunknown1 *)((int8)puVar14 + 1);
        *(xunknown1 *)puVar14 = *(xunknown1 *)((int8)puVar14 + 3);
        *(xunknown1 *)((int8)puVar14 + 1) = *(xunknown1 *)((int8)puVar14 + 2);
        *(xunknown1 *)((int8)puVar14 + 2) = xVar3;
        *(char *)((int8)puVar14 + 3) = (char)uVar16;
        uVar16 = *param_3;
        puVar14 = puVar14 + 1;
      } while (iVar6 < ((int4)uVar16 >> 2) + 1);
    }
    uVar13 = uVar16 - 7;
    pxVar20 = (xunknown1 *)((int8)param_2 + 7);
    if ((int4)uVar13 < 1) goto code_r0x00011cae2de4;
    if (uVar16 - 8 < 0xf) {
      uVar16 = 0;
      puVar14 = param_2;
code_r0x00011cae2dc4:
      iVar8 = 0;
      do {
        *(xunknown1 *)((int8)puVar14 + iVar8) = pxVar20[iVar8];
        iVar8 = iVar8 + 1;
      } while ((int4)(uVar16 + (int4)iVar8) < (int4)uVar13);
    }
    else {
      uVar16 = 0;
      puVar14 = param_2;
      do {
        uVar16 = uVar16 + 1;
        *(xunknown8 *)(puVar14 + 2) = *(xunknown8 *)((int8)puVar14 + 0xf);
        *(xunknown8 *)puVar14 = *(xunknown8 *)((int8)puVar14 + 7);
        puVar14 = puVar14 + 4;
      } while (uVar16 < uVar13 >> 4);
      uVar16 = uVar13 & 0xfffffff0;
      pxVar20 = pxVar20 + uVar16;
      puVar14 = (uint4 *)((int8)param_2 + (uint8)uVar16);
      if (uVar13 != uVar16) goto code_r0x00011cae2dc4;
    }
    uVar16 = *param_3;
code_r0x00011cae2de4:
    iVar6 = *(int4 *)(param_1 + 0x140) - (uVar16 * 0x8000 - *(int4 *)(param_1 + 0x13c));
    *(int4 *)(param_1 + 0x140) = iVar6;
    *param_4 = iVar6 >> 0xc;
    *param_3 = uVar13;
    if (((int4)uVar13 >> 2) + 1 < 1) {
      return;
    }
    iVar6 = 0;
    do {
      uVar16 = *param_2;
      iVar6 = iVar6 + 1;
      xVar3 = *(xunknown1 *)((int8)param_2 + 1);
      *(xunknown1 *)param_2 = *(xunknown1 *)((int8)param_2 + 3);
      *(xunknown1 *)((int8)param_2 + 1) = *(xunknown1 *)((int8)param_2 + 2);
      *(xunknown1 *)((int8)param_2 + 2) = xVar3;
      *(char *)((int8)param_2 + 3) = (char)uVar16;
      param_2 = param_2 + 1;
    } while (iVar6 < ((int4)*param_3 >> 2) + 1);
    return;
  }
  if (0 < iVar6) {
    iVar6 = 0;
    puVar14 = param_2;
    do {
      uVar16 = *puVar14;
      iVar6 = iVar6 + 1;
      xVar3 = *(xunknown1 *)((int8)puVar14 + 1);
      *(xunknown1 *)puVar14 = *(xunknown1 *)((int8)puVar14 + 3);
      *(xunknown1 *)((int8)puVar14 + 1) = *(xunknown1 *)((int8)puVar14 + 2);
      *(xunknown1 *)((int8)puVar14 + 2) = xVar3;
      *(char *)((int8)puVar14 + 3) = (char)uVar16;
      uVar16 = *param_3;
      puVar14 = puVar14 + 1;
    } while (iVar6 < ((int4)uVar16 >> 2) + 1);
  }
  xVar5 = xRam000000011ecaabd8;
  iVar4 = iRam000000011ecaabc8;
  iVar8 = iRam000000011ecaabb8;
  xVar18 = xRam000000011ecaaba8;
  uVar13 = uVar16 - 7;
  if ((int4)uVar13 < 0xff) {
    iVar6 = 1;
    *(char *)param_2 = (char)uVar13;
    puVar14 = param_2;
    if ((int4)uVar13 < 1) goto code_r0x00011cae33a0;
  }
  else {
    uVar1 = (uVar16 - 0x106) / 0xff + 1;
    if (uVar16 - 0x106 < 0xef1) {
      iVar19 = 1;
      puVar9 = param_2;
      uVar7 = uVar13;
code_r0x00011cae3300:
      iVar6 = iVar19;
      do {
        iVar6 = iVar6 + 1;
        puVar14 = (uint4 *)((int8)puVar9 + 1);
        *(xunknown1 *)puVar9 = 0xff;
        uVar7 = uVar7 - 0xff;
        puVar9 = puVar14;
        uVar23 = uVar7;
      } while (0xfe < (int4)uVar7);
    }
    else {
      pxVar20 = (xunknown1 *)((int8)param_2 + 1);
      iVar19 = uVar16 + (int4)((uint8)xRam000000011ecaab98 >> 0x20);
      uVar7 = 0;
      puVar9 = param_2;
      iVar21 = iRam000000011ecaab88;
      do {
        uVar7 = uVar7 + 1;
        puVar9[2] = 0xffffffff;
        puVar9[3] = 0xffffffff;
        puVar9[0] = 0xffffffff;
        puVar9[1] = 0xffffffff;
        puVar14 = (uint4 *)(pxVar20 + iVar4);
        uVar23 = iVar19 + (int4)((uint8)xVar5 >> 0x20);
        iVar22 = (int4)((uint8)iVar21 >> 0x20);
        iVar6 = iVar22 + 0xd;
        pxVar20 = pxVar20 + iVar8;
        iVar21 = (uint8)(iVar22 + 0x10) << 0x20;
        iVar19 = iVar19 + (int4)((uint8)xVar18 >> 0x20);
        puVar9 = puVar9 + 4;
      } while (uVar7 < uVar1 >> 4);
      uVar2 = uVar1 & 0xfffffff0;
      iVar19 = uVar2 + 1;
      puVar9 = (uint4 *)((int8)param_2 + (uint8)uVar2);
      uVar7 = uVar2 * -0xff + uVar13;
      if (uVar2 != uVar1) goto code_r0x00011cae3300;
    }
    *(char *)puVar14 = (char)uVar23;
  }
  pxVar10 = (xunknown8 *)((int8)puVar14 + 1);
  pxVar17 = (xunknown8 *)((int8)param_2 + 7);
  if (pxVar10 < (xunknown8 *)((int8)param_2 + 0x17) && pxVar17 < (xunknown8 *)((int8)puVar14 + 0x11) || uVar13 < 0x10)
  {
    do {
      pxVar11 = (xunknown8 *)((int8)pxVar10 + 1);
      *(xunknown1 *)pxVar10 = *(xunknown1 *)pxVar17;
      pxVar10 = pxVar11;
      pxVar17 = (xunknown8 *)((int8)pxVar17 + 1);
    } while ((xunknown8 *)((int8)puVar14 + (uint8)(uVar16 - 8) + 2) != pxVar11);
  }
  else {
    uVar16 = 0;
    pxVar11 = pxVar17;
    pxVar15 = pxVar10;
    do {
      xVar18 = *pxVar11;
      uVar16 = uVar16 + 1;
      pxVar15[1] = pxVar11[1];
      *pxVar15 = xVar18;
      pxVar11 = pxVar11 + 2;
      pxVar15 = pxVar15 + 2;
    } while (uVar16 < uVar13 >> 4);
    uVar16 = uVar13 & 0xfffffff0;
    if (uVar16 != uVar13) {
      iVar8 = 0;
      do {
        *(xunknown1 *)((int8)pxVar10 + iVar8 + (uint8)uVar16) = *(xunknown1 *)((int8)pxVar17 + iVar8 + (uint8)uVar16);
        iVar8 = iVar8 + 1;
      } while ((int4)(uVar16 + (int4)iVar8) < (int4)uVar13);
    }
  }
code_r0x00011cae33a0:
  iVar19 = *(int4 *)(param_1 + 0x140) - (*param_3 * 0x8000 - *(int4 *)(param_1 + 0x13c));
  *(int4 *)(param_1 + 0x140) = iVar19;
  *param_4 = iVar19 >> 0xc;
  *param_3 = iVar6 + uVar13;
  if (0 < ((int4)(iVar6 + uVar13) >> 2) + 1) {
    iVar6 = 0;
    do {
      uVar16 = *param_2;
      iVar6 = iVar6 + 1;
      xVar3 = *(xunknown1 *)((int8)param_2 + 1);
      *(xunknown1 *)param_2 = *(xunknown1 *)((int8)param_2 + 3);
      *(xunknown1 *)((int8)param_2 + 1) = *(xunknown1 *)((int8)param_2 + 2);
      *(xunknown1 *)((int8)param_2 + 2) = xVar3;
      *(char *)((int8)param_2 + 3) = (char)uVar16;
      param_2 = param_2 + 1;
    } while (iVar6 < ((int4)*param_3 >> 2) + 1);
  }
  return;
}
