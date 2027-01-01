
xunknown8 F_CD6C60(int8 param_1,xunknown4 *param_2,uint1 *param_3,char *param_4,xunknown2 param_5,xunknown2 param_6,
                  xunknown4 *param_7)

{
  uint4 uVar1;
  int4 iVar2;
  int4 iVar3;
  int4 iVar4;
  uint1 uVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint1 uVar8;
  uint1 uVar9;
  uint1 uVar10;
  uint1 uVar11;
  uint1 uVar12;
  char cVar13;
  uint8 uVar14;
  bool bVar15;
  int2 iVar16;
  xunknown4 xVar17;
  int4 iVar18;
  int4 iVar19;
  int4 *piVar20;
  xunknown4 *pxVar21;
  xunknown4 *pxVar22;
  code *pcVar23;
  int4 iVar24;
  uint4 uVar25;
  char cVar26;
  int8 iVar27;
  uint4 uVar28;
  uint4 uVar29;
  xunknown1 xVar30;
  uint4 uVar31;
  uint1 uVar32;
  int4 iVar33;
  uint4 *puVar34;
  int8 iVar35;
  char cVar36;
  uint8 uVar37;
  int4 iStack_50;
  int4 iStack_4c;
  xunknown4 axStack_8 [2];
  
  if (param_1 == 0 || param_2 == (xunknown4 *)0x0) {
    return 0xd;
  }
  if (param_7 == (xunknown4 *)0x0 || (param_3 == (uint1 *)0x0 || param_4 == (char *)0x0)) {
    return 0xd;
  }
  iVar35 = *(int8 *)(param_1 + 0x18);
  iVar27 = *(int8 *)(param_1 + 0x318);
  uVar5 = *(uint1 *)(iVar27 + 0xb3e);
  uVar6 = *(uint1 *)(iVar27 + 0xb3f);
  uVar7 = *(uint1 *)(iVar27 + 0xb40);
  uVar8 = *(uint1 *)(iVar27 + 0xb41);
  uVar9 = *(uint1 *)(iVar27 + 0xb42);
  uVar10 = *(uint1 *)(iVar27 + 0xb43);
  uVar11 = *(uint1 *)(iVar27 + 0xbdc);
  iVar2 = *(int4 *)(iVar27 + 0xbe4);
  iVar3 = *(int4 *)(iVar27 + 0xce4);
  iVar4 = *(int4 *)(iVar27 + 0xce8);
  iVar27 = *(int8 *)(param_1 + 800);
  if (iVar27 == 0) {
    cVar36 = '\0';
    iVar33 = 0;
  }
  else {
    cVar36 = *(char *)(iVar27 + 0x14);
    iVar33 = *(int4 *)(iVar27 + 0x10);
  }
  iVar27 = *(int8 *)(param_1 + 0x398);
  if (iVar27 == 0) {
    iVar19 = 0;
    uVar37 = 0;
    iStack_50 = 0;
  }
  else {
    uVar37 = (uint8)*(uint4 *)(iVar27 + 8);
    iStack_50 = *(int4 *)(iVar27 + 0x3c);
    iVar19 = *(int4 *)(iVar27 + 0x44);
  }
  iVar27 = *(int8 *)(param_1 + 0x368);
  if (iVar27 == 0) {
    puVar34 = (uint4 *)0x0;
    iStack_4c = 0;
code_r0x00011d70ce80:
    uVar25 = (uint4)*(uint1 *)(param_1 + 0x9dd);
    bVar15 = false;
    uVar32 = *(uint1 *)(param_1 + 0x9dd) ^ 1;
  }
  else {
    puVar34 = (uint4 *)(iVar27 + 0x10);
    uVar25 = 1;
    bVar15 = true;
    iStack_4c = *(int4 *)(iVar27 + 0x80);
    uVar32 = 0;
    if (*(int4 *)(iVar27 + 0xc) != 1) goto code_r0x00011d70ce80;
  }
  *param_7 = 0;
  param_7[1] = 1;
  param_7[5] = 0;
  param_7[7] = 0;
  param_7[9] = 0;
  param_7[0xb] = 0;
  param_7[0xd] = 0;
  param_7[0xf] = 0;
  param_7[0x11] = 0;
  param_7[0x13] = 0;
  param_7[0x15] = 0;
  param_7[0x17] = 0;
  param_7[0x19] = 0;
  param_7[0x1b] = 0;
  param_7[0x1d] = 0;
  param_7[0x1f] = 0;
  param_7[3] = 0x10;
  pxVar22 = param_7 + 0x21;
  do {
    *(xunknown2 *)pxVar22 = 0;
    *(xunknown2 *)((int8)pxVar22 + 2) = 0;
    *(xunknown2 *)(pxVar22 + 1) = 0;
    *(xunknown2 *)((int8)pxVar22 + 6) = 0;
    *(xunknown2 *)(pxVar22 + 2) = 0;
    *(xunknown2 *)((int8)pxVar22 + 10) = 0;
    pxVar22 = pxVar22 + 3;
  } while (param_7 + 0x2d != pxVar22);
  *(xunknown2 *)(param_7 + 0x22) = param_6;
  *(xunknown2 *)((int8)param_7 + 0x8e) = param_5;
  param_7[0x2d] = 0;
  param_7[0x2f] = 0;
  param_7[0x31] = 0;
  param_7[0x33] = 0;
  if (*(int8 *)(param_1 + 0x398) == 0) {
    uVar29 = 0;
    uVar31 = 0;
  }
  else {
    uVar12 = *(uint1 *)(param_1 + 0xb);
    if (uVar12 == 0) {
      uVar29 = 0;
      uVar28 = 0;
code_r0x00011d70ce98:
      uVar31 = uVar28 | 0xc0;
      if ((uVar25 & (uint4)uVar37 & 1) == 0) {
        uVar31 = uVar28;
      }
      uVar28 = uVar31;
    }
    else {
      uVar28 = 3;
      if ((uVar37 & 1) == 0) {
        uVar28 = 0;
      }
      uVar14 = uVar37 >> 1;
      uVar29 = 3;
      if ((uVar14 & 1) == 0) {
        uVar29 = 0;
      }
      if (uVar12 < 2) goto code_r0x00011d70ce98;
      uVar31 = uVar28 | 0xc;
      if ((uVar37 & 1) == 0) {
        uVar31 = uVar28;
      }
      uVar1 = uVar29 | 0x30;
      if ((uVar14 & 1) == 0) {
        uVar1 = uVar29;
      }
      uVar28 = uVar31;
      uVar29 = uVar1;
      if (uVar12 == 2) goto code_r0x00011d70ce98;
      uVar28 = uVar31 | 0x30;
      if ((uVar37 & 1) == 0) {
        uVar28 = uVar31;
      }
      uVar29 = uVar1 | 0x300;
      if ((uVar14 & 1) == 0) {
        uVar29 = uVar1;
      }
      if (uVar12 == 3) goto code_r0x00011d70ce98;
      if ((uVar37 & 1) != 0) {
        uVar28 = uVar28 | 0xc0;
        if ((uVar14 & 1) != 0) {
          uVar29 = uVar29 | 0x3000;
        }
        goto code_r0x00011d70ce98;
      }
      if ((uVar14 & 1) != 0) {
        uVar29 = uVar29 | 0x3000;
        goto code_r0x00011d70ce98;
      }
    }
    if (((*(char *)(param_2 + 1) == '\0') || ((uVar37 & 0x1c) == 0)) || (uVar29 = uVar29 | 0x30000, (uVar37 & 1) == 0)
       ) {
      uVar31 = uVar28;
      if (*(char *)((int8)param_2 + 5) == '\0') {
        cVar26 = *(char *)((int8)param_2 + 7);
        if (*(char *)((int8)param_2 + 6) == '\0') goto code_r0x00011d70d3a8;
        if ((uVar37 & 1) == 0) goto code_r0x00011d70ced8;
        goto code_r0x00011d70d958;
      }
      if ((uVar37 & 1) != 0) goto code_r0x00011d70d9fc;
      cVar26 = *(char *)((int8)param_2 + 7);
      if (*(char *)((int8)param_2 + 6) == '\0') goto code_r0x00011d70d3a8;
    }
    else {
      uVar28 = uVar28 | 0x300;
      if (*(char *)((int8)param_2 + 5) == '\0') {
        cVar26 = *(char *)((int8)param_2 + 7);
        cVar13 = *(char *)((int8)param_2 + 6);
      }
      else {
code_r0x00011d70d9fc:
        uVar28 = uVar28 | 0xc00;
        cVar26 = *(char *)((int8)param_2 + 7);
        cVar13 = *(char *)((int8)param_2 + 6);
      }
      if (cVar13 == '\0') {
code_r0x00011d70d3a8:
        uVar31 = uVar28;
        if ((cVar26 != '\0') && ((uVar37 & 1) != 0)) {
          uVar31 = uVar28 | 0xc000;
        }
      }
      else {
code_r0x00011d70d958:
        uVar31 = uVar28 | 0x3000;
        if (cVar26 != '\0') {
          uVar31 = uVar28 | 0xf000;
        }
      }
    }
code_r0x00011d70ced8:
    *(uint4 *)(param_1 + 0x808) = uVar31;
    *(uint4 *)(param_1 + 0x810) = uVar29;
  }
  pxVar22 = param_7 + 0x35;
  pxVar21 = param_7 + 0x65;
  uVar28 = 1;
  do {
    while ((uVar29 & uVar28) == 0) {
      *pxVar22 = 0;
      pxVar22[1] = 1;
      uVar28 = uVar28 * 2;
      pxVar22 = pxVar22 + 2;
      if (pxVar21 == pxVar22) goto code_r0x00011d70cf24;
    }
    *pxVar22 = 1;
    pxVar22[1] = 0;
    uVar28 = uVar28 * 2;
    pxVar22 = pxVar22 + 2;
  } while (pxVar21 != pxVar22);
code_r0x00011d70cf24:
  uVar29 = 1;
  do {
    while ((uVar31 & uVar29) == 0) {
      *pxVar21 = 0;
      pxVar21[1] = 0x10;
      uVar29 = uVar29 * 2;
      pxVar21 = pxVar21 + 2;
      if (pxVar21 == param_7 + 0x85) goto code_r0x00011d70cf64;
    }
    *pxVar21 = 0x10;
    pxVar21[1] = 0;
    uVar29 = uVar29 * 2;
    pxVar21 = pxVar21 + 2;
  } while (pxVar21 != param_7 + 0x85);
code_r0x00011d70cf64:
  param_7[0xad] = uVar5 ^ 1;
  param_7[0xae] = uVar6 ^ 1;
  param_7[0xaf] = uVar7 ^ 1;
  param_7[0xb0] = uVar8 ^ 1;
  param_7[0xb1] = uVar9 ^ 1;
  param_7[0xb2] = uVar10 ^ 1;
  param_7[0xb3] = *param_3 ^ 1;
  param_7[0xb4] = 1;
  param_7[0xb5] = (uint4)(1 < *(uint1 *)(param_1 + 0xb));
  param_7[0xb6] = (uint4)(2 < *(uint1 *)(param_1 + 0xb));
  param_7[0xb7] = (uint4)(uVar32 == 0 || 3 < *(uint1 *)(param_1 + 0xb));
  param_7[0xb8] = (uint4)*(uint1 *)(param_2 + 1);
  param_7[0xb9] = (uint4)*(uint1 *)((int8)param_2 + 5);
  param_7[0xba] = (uint4)*(uint1 *)((int8)param_2 + 6);
  param_7[0xbb] = (uint4)*(uint1 *)((int8)param_2 + 7);
  if ((*(char *)(*(int8 *)(param_1 + 0x318) + 0xc98) == '\0') &&
     (*(char *)(*(int8 *)(param_1 + 0x318) + 0xca4) == '\0')) {
    param_7[0xbc] = 0;
    param_7[0xbd] = 0;
code_r0x00011d70d014:
    param_7[0xbe] = 0;
    param_7[0xbf] = 0;
  }
  else {
    param_7[0xbc] = 1;
    if (bVar15) {
      param_7[0xbd] = 1;
      if ((*(char *)(*(int8 *)(param_1 + 0x318) + 0xcb0) == '\0') &&
         (*(char *)(*(int8 *)(param_1 + 0x318) + 0xcbc) == '\0')) goto code_r0x00011d70d014;
code_r0x00011d70d3dc:
      param_7[0xbe] = 1;
      param_7[0xbf] = 1;
    }
    else {
      param_7[0xbd] = (uint4)(1 < *(uint1 *)(param_1 + 0xb));
      if ((*(char *)(*(int8 *)(param_1 + 0x318) + 0xcb0) == '\0') &&
         (*(char *)(*(int8 *)(param_1 + 0x318) + 0xcbc) == '\0')) {
        if (2 < *(uint1 *)(param_1 + 0xb)) goto code_r0x00011d70d3dc;
        goto code_r0x00011d70d014;
      }
      param_7[0xbe] = 1;
      param_7[0xbf] = (uint4)(1 < *(uint1 *)(param_1 + 0xb));
    }
  }
  pxVar22 = pxRam000000011d70dc78;
  param_7[0xc0] = *pxRam000000011d70dc78;
  param_7[0xc4] = 0;
  param_7[0xc5] = 0;
  param_7[0xc1] = pxVar22[1];
  xVar17 = pxVar22[3];
  param_7[0xc2] = pxVar22[2];
  param_7[0xc3] = xVar17;
  pxVar22 = pxRam000000011d70dc80;
  iVar18 = pxRam000000011d70dc80[1];
  param_7[0xc6] = *pxRam000000011d70dc80;
  param_7[199] = iVar18;
  xVar17 = pxVar22[3];
  param_7[200] = pxVar22[2];
  param_7[0xc9] = xVar17;
  if (iVar18 == 1) {
    xVar17 = 1;
    if ((*(uint2 *)*pxRam000000011d70dc88 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d70dc90 >> 1 & 1) != 0) &&
           (iVar18 = func_0x00011da31800(axStack_8), iVar18 == 0)) &&
          ((*(uint2 *)*pxRam000000011d70dc88 >> 1 & 1) != 0)) &&
         (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
        (*pcVar23)(xRam000000011d70dca0,axStack_8[0],xRam000000011d70dc98,0x2a5,param_7[199]);
      }
      *(int2 *)*pxRam000000011d70dca8 = *(int2 *)*pxRam000000011d70dca8 + 1;
      xVar17 = param_7[199];
    }
    func_0x00011ca37134(0,xRam000000011d70dcb8,0x2a5,xRam000000011d70dcb0,xVar17);
  }
  param_7[0xca] = 0;
  param_7[0xcb] = 1;
  param_7[0xcc] = 2;
  if (uVar32 == 0) {
    param_7[0xcd] = 8;
    param_7[0xce] = 4;
    param_7[0xcf] = 5;
    param_7[0xd0] = 6;
    param_7[0xd1] = 7;
    param_7[0xd6] = 0x11;
    param_7[0xd7] = 0x11;
    param_7[0xd8] = 0x11;
    param_7[0xd9] = 0x11;
  }
  else {
    param_7[0xcd] = 3;
    param_7[0xce] = 4;
    param_7[0xcf] = 5;
    param_7[0xd6] = 1;
    param_7[0xd7] = 3;
    param_7[0xd0] = 6;
    param_7[0xd1] = 7;
    if ((*(char *)(*(int8 *)(param_1 + 0x318) + 0xcb0) == '\0') &&
       (*(char *)(*(int8 *)(param_1 + 0x318) + 0xcbc) == '\0')) {
      param_7[0xd8] = 5;
      param_7[0xd9] = 7;
    }
    else {
      param_7[0xd8] = 1;
      param_7[0xd9] = 3;
    }
  }
  param_7[0xda] = 0xb;
  param_7[0xdb] = 0xd;
  param_7[0xdc] = 0xf;
  param_7[0xdd] = 1;
  param_7[0xdf] = (uint4)((*(uint4 *)(param_1 + 4) & 0xfffffffd) != 0x1c);
  uVar29 = *(int4 *)(*(int8 *)(param_1 + 0x318) + 0x24) - 1;
  if (uVar29 < 3) {
    iVar24 = *(int4 *)(iRam000000011d70dcc0 + (uint8)uVar29 * 4);
    iVar18 = *(int4 *)(iRam000000011d70dcc8 + (uint8)uVar29 * 4);
  }
  else {
    iVar18 = 3;
    iVar24 = 0;
  }
  piVar20 = param_7 + 0xe0;
  do {
    *piVar20 = iVar24;
    piVar20[1] = iVar18;
    piVar20 = piVar20 + 2;
  } while (piVar20 != param_7 + 0xf0);
  param_7[0xf4] = (uint4)(*piRam000000011d70dcd0 == 0);
  param_7[0xf7] = 0;
  param_7[0xf8] = 0;
  param_7[0xf5] = 1;
  param_7[0xf6] = (uint4)(uVar32 == 0);
  if ((iVar19 == 0) || ((uVar37 & 0x18) == 0)) {
    uVar29 = *(int4 *)(iVar35 + 0x30) + *(int4 *)(iVar35 + 0x38);
    if (0xffff < uVar29) {
      return 0xd;
    }
  }
  else {
    uVar29 = iVar19 + iStack_50;
    if (0xffff < (int4)uVar29) {
      return 0xd;
    }
  }
  xVar30 = (xunknown1)((uVar29 & 0xffff) + 0x3ff >> 10);
  if ((uVar29 & 0xffff) == 0) {
    xVar30 = 0;
  }
  *(xunknown1 *)(param_7 + 0xf9) = xVar30;
  uVar25 = uVar25 & puVar34 != (uint4 *)0x0;
  if (uVar25 == 0) {
    *(xunknown1 *)((int8)param_7 + 0x3e5) = 0;
  }
  else {
    xVar30 = (xunknown1)(*puVar34 + puVar34[2] + 0x3ff >> 10);
    if (*puVar34 + puVar34[2] == 0) {
      xVar30 = 0;
    }
    *(xunknown1 *)((int8)param_7 + 0x3e5) = xVar30;
  }
  *(xunknown2 *)((int8)param_7 + 0x3e6) = 0;
  if ((*param_3 == 0) && (*(char *)(*(int8 *)(param_1 + 0x318) + 0xb45) == '\0')) {
    param_7[0xde] = 0;
    if (*param_4 != '\0') goto code_r0x00011d70d208;
code_r0x00011d70d3fc:
    param_7[0xd2] = 1;
    param_7[0xfa] = 0;
    param_7[0xfb] = 0;
    param_7[0xd3] = 3;
    param_7[0xd4] = 5;
    param_7[0xd5] = 7;
    param_7[0xfc] = 0;
    param_7[0xfd] = 0;
    param_7[0xfe] = *param_2;
    param_7[0xff] = 0;
    if (*(char *)((int8)param_2 + 7) == '\0') goto code_r0x00011d70d440;
code_r0x00011d70d258:
    param_7[0x100] = 7;
  }
  else {
    param_7[0xde] = 1;
    if (*param_4 == '\0') goto code_r0x00011d70d3fc;
code_r0x00011d70d208:
    if (param_4[1] == '\0') {
      param_7[0xd2] = 0x18;
      param_7[0xd3] = 0x19;
    }
    else {
      param_7[0xd2] = 1;
      param_7[0xd3] = 3;
    }
    param_7[0xd4] = 5;
    param_7[0xd5] = 7;
    param_7[0xfa] = 1;
    param_7[0xfb] = 1;
    param_7[0xfc] = 0;
    param_7[0xfd] = 0;
    param_7[0xfe] = *param_2;
    param_7[0xff] = 0;
    if (*(char *)((int8)param_2 + 7) != '\0') goto code_r0x00011d70d258;
code_r0x00011d70d440:
    if (*(char *)((int8)param_2 + 6) == '\0') {
      if (*(char *)((int8)param_2 + 5) == '\0') {
        if (*(char *)(param_2 + 1) != '\0') {
          param_7[0x100] = 4;
        }
      }
      else {
        param_7[0x100] = 5;
      }
    }
    else {
      param_7[0x100] = 6;
    }
  }
  if (0xffff < *(uint4 *)(iVar35 + 0x34)) {
    return 0xd;
  }
  *(int2 *)(param_7 + 0x101) = (int2)*(uint4 *)(iVar35 + 0x34);
  *(int2 *)((int8)param_7 + 0x406) = (int2)uVar29;
  if (*(char *)(param_2 + 1) != '\0') {
    if (*(int2 *)((int8)param_2 + 0xe) == 0) {
      *(xunknown2 *)((int8)param_7 + 0x412) = *(xunknown2 *)(param_2 + 4);
    }
    else {
      *(xunknown2 *)((int8)param_7 + 0x412) = *(xunknown2 *)(param_2 + 3);
    }
  }
  if (*(char *)((int8)param_2 + 5) != '\0') {
    *(xunknown2 *)(param_7 + 0x105) = *(xunknown2 *)(param_2 + 2);
  }
  if (*(char *)((int8)param_2 + 6) != '\0') {
    *(xunknown2 *)((int8)param_7 + 0x416) = *(xunknown2 *)(param_2 + 2);
  }
  if (*(char *)((int8)param_2 + 7) != '\0') {
    *(xunknown2 *)(param_7 + 0x106) = *(xunknown2 *)(param_2 + 2);
  }
  if (*(char *)(param_2 + 1) == '\0') {
    iVar16 = 2;
code_r0x00011d70d2d0:
    *(int2 *)((int8)param_7 + 0x422) = iVar16;
  }
  else {
    iVar16 = *(int2 *)((int8)param_2 + 0xe);
    if (iVar16 != 0) goto code_r0x00011d70d2d0;
    *(xunknown2 *)((int8)param_7 + 0x422) = *(xunknown2 *)((int8)param_2 + 0x12);
  }
  if (*(char *)((int8)param_2 + 5) == '\0') {
    *(xunknown2 *)(param_7 + 0x109) = 2;
  }
  else {
    *(xunknown2 *)(param_7 + 0x109) = *(xunknown2 *)((int8)param_2 + 10);
  }
  if (*(char *)((int8)param_2 + 6) == '\0') {
    *(xunknown2 *)((int8)param_7 + 0x426) = 2;
  }
  else {
    *(xunknown2 *)((int8)param_7 + 0x426) = *(xunknown2 *)((int8)param_2 + 10);
  }
  if (*(char *)((int8)param_2 + 7) == '\0') {
    *(xunknown2 *)(param_7 + 0x10a) = 2;
  }
  else {
    *(xunknown2 *)(param_7 + 0x10a) = *(xunknown2 *)((int8)param_2 + 10);
  }
  if ((*(int2 *)((int8)param_2 + 0xe) != 0) && (*(int2 *)((int8)param_2 + 0x12) != 0)) {
    *(xunknown2 *)((int8)param_7 + 0x42a) = *(xunknown2 *)(param_2 + 4);
    *(xunknown2 *)(param_7 + 0x10b) = *(xunknown2 *)((int8)param_2 + 0x12);
  }
  if (*(char *)(*(int8 *)(param_1 + 0x318) + 0xb47) != '\0') {
    *(xunknown2 *)((int8)param_7 + 0x42a) = *(xunknown2 *)((int8)param_7 + 0x412);
    *(xunknown2 *)(param_7 + 0x10b) = *(xunknown2 *)((int8)param_7 + 0x422);
  }
  if (*param_4 == '\0') {
    if (*(char *)(param_1 + 0x9dd) == '\0') {
      param_7[0x10c] = 0;
      param_7[0x10d] = 0;
      param_7[0x10e] = 0;
      param_7[0x10f] = 0;
    }
    else {
      param_7[0x10c] = 6;
      param_7[0x10d] = 6;
      param_7[0x10e] = 6;
      param_7[0x10f] = 6;
    }
  }
  else {
    param_7[0x10c] = 3;
    param_7[0x10d] = 4;
    param_7[0x10e] = 3;
    param_7[0x10f] = 4;
  }
  if (((*(char *)(param_2 + 1) == '\0') || (*(int2 *)((int8)param_2 + 0xe) == 0)) ||
     (*(int2 *)((int8)param_2 + 0x12) == 0)) {
    param_7[0x110] = 0;
  }
  else {
    param_7[0x110] = 7;
  }
  if (*(char *)(*(int8 *)(param_1 + 0x318) + 0xb47) != '\0') {
    param_7[0x110] = 7;
  }
  if (*(char *)((int8)param_2 + 5) != '\0') {
    if (2 < *(uint1 *)(param_1 + 0xb)) {
      param_7[0x111] = 6;
      goto code_r0x00011d70d59c;
    }
    if (*(uint1 *)(param_1 + 0xb) == 2) {
      param_7[0x111] = 2;
      goto code_r0x00011d70d59c;
    }
  }
  param_7[0x111] = 0;
code_r0x00011d70d59c:
  if ((*(char *)((int8)param_2 + 6) == '\0') || (*(uint1 *)(param_1 + 0xb) < 2)) {
    param_7[0x112] = 0;
  }
  else {
    param_7[0x112] = 6;
  }
  if ((*(char *)((int8)param_2 + 7) == '\0') || (*(uint1 *)(param_1 + 0xb) < 2)) {
    param_7[0x113] = 0;
  }
  else {
    xVar17 = 9;
    if ((param_2[5] & 0xfffffffd) != 0) {
      xVar17 = 8;
    }
    param_7[0x113] = xVar17;
  }
  param_7[0x118] = 0;
  param_7[0x119] = 0;
  param_7[0x11a] = 0;
  param_7[0x11b] = 0;
  if (uVar25 != 0) {
    param_7[0x11c] = *param_2;
    param_7[0x11d] = 0;
    param_7[0x11e] = 0;
    if ((puVar34[6] & 1) == 0) {
      if ((puVar34[4] & 1) == 0) {
        param_7[0x12a] = 3;
        uVar25 = ~*puVar34 & 1;
      }
      else {
        param_7[0x12a] = 4;
        uVar25 = *puVar34 & 1;
      }
    }
    else {
      param_7[0x12a] = 0;
    }
    if (bVar15) {
      *(int2 *)(param_7 + 0x11f) = (int2)puVar34[1] + -2;
      *(int2 *)((int8)param_7 + 0x47e) = (int2)*puVar34 + (int2)puVar34[2];
      *(int2 *)(param_7 + 0x120) = (int2)puVar34[3] + 2;
      *(int2 *)((int8)param_7 + 0x482) = (int2)*puVar34;
      *(int2 *)((int8)param_7 + 0x492) = (int2)puVar34[2];
      if (iStack_4c == 2) {
        iVar19 = 3;
        if (uVar25 != 0) {
          iVar19 = 1;
        }
      }
      else if (iStack_4c == 3) {
        iVar19 = 3;
        if (uVar25 == 0) {
          iVar19 = 1;
        }
      }
      else {
        if (iStack_4c != 1) {
          uVar25 = uVar25 ^ 1;
        }
        iVar19 = uVar25 << 1;
      }
      param_7[0xe6] = iVar19;
      param_7[0xe7] = iVar19;
    }
    else {
      *(xunknown2 *)(param_7 + 0x11f) = *(xunknown2 *)(param_7 + 0x101);
      *(xunknown2 *)((int8)param_7 + 0x47e) = *(xunknown2 *)((int8)param_7 + 0x406);
      if (param_7[0x12a] == 4) {
        uVar25 = iVar24 - 1;
        iVar24 = 2;
        if (uVar25 < 3) {
          iVar24 = *(int4 *)(iRam000000011d70dcd8 + (uint8)uVar25 * 4);
        }
        if (iVar18 == 2) {
          iVar18 = 0;
        }
        else if (iVar18 == 3) {
          iVar18 = 1;
        }
        else {
          iVar18 = (iVar18 == 1) + 2;
        }
      }
      param_7[0xe6] = iVar24;
      param_7[0xe7] = iVar18;
    }
    *(xunknown8 *)(param_7 + 0x125) = 0x2000200020002;
    param_7[0x127] = 0x20002;
    param_7[0x132] = 0;
    *(xunknown2 *)(param_7 + 0x128) = 2;
  }
  uVar25 = *(uint4 *)(*(int8 *)(param_1 + 0x318) + 0x20);
  xVar17 = 0;
  if (uVar25 < 4) {
    xVar17 = *(xunknown4 *)(iRam000000011d70dce0 + (uint8)uVar25 * 4);
  }
  param_7[0x181] = xVar17;
  param_7[0x182] = xVar17;
  param_7[0x183] = xVar17;
  param_7[0x184] = xVar17;
  param_7[0x185] = xVar17;
  param_7[0x186] = xVar17;
  param_7[0x187] = xVar17;
  param_7[0x188] = xVar17;
  iVar27 = *(int8 *)(param_1 + 0x318);
  if ((((*(char *)(iVar27 + 0xc97) == '\0') && (*(char *)(iVar27 + 0xc84) == '\0')) &&
      (*(char *)(iVar27 + 0xc95) == '\0')) &&
     (((*(char *)(iVar27 + 0xc94) == '\0' && (*(char *)(iVar27 + 0xc96) == '\0')) &&
      (*(char *)(iVar27 + 0xce1) == '\0')))) {
    *(xunknown8 *)(param_7 + 0x189) = 0;
    *(xunknown8 *)(param_7 + 0x18b) = 0;
    param_7[0x18d] = 0;
    param_7[0x18e] = 0;
    param_7[399] = 0;
    param_7[400] = 0;
    param_7[0x191] = 0;
  }
  else {
    *(xunknown8 *)(param_7 + 0x189) = 0x800000008000;
    *(xunknown8 *)(param_7 + 0x18b) = 0x800000008000;
    param_7[0x18d] = 1;
    param_7[0x18e] = (uint4)(1 < *(uint1 *)(param_1 + 0xb));
    param_7[399] = (uint4)(2 < *(uint1 *)(param_1 + 0xb));
    uVar5 = *(uint1 *)(param_1 + 0xb);
    *(xunknown1 *)(param_7 + 0x191) = 0;
    param_7[400] = (uint4)(3 < uVar5);
    *(bool *)((int8)param_7 + 0x645) = *(char *)(param_1 + 0xb) == '\x02';
    *(xunknown2 *)((int8)param_7 + 0x646) = 0x101;
  }
  pxVar22 = param_7 + 0x1d2;
  iVar19 = *piRam000000011d70dcd0;
  pxVar21 = param_7 + 0x192;
  do {
    while (*pxVar21 = 0, (uVar11 & iVar2 == 0) == 0) {
      *(xunknown1 *)((int8)pxVar21 + 0xe) = 0;
      pxVar21[2] = 0;
      *(xunknown1 *)(pxVar21 + 5) = 0xe;
      *(xunknown1 *)((int8)pxVar21 + 0x15) = 0xc;
      pxVar21[6] = 0;
      pxVar21[7] = 0;
      pxVar21 = pxVar21 + 8;
      if (pxVar22 == pxVar21) goto code_r0x00011d70d7fc;
    }
    if (iVar33 == 0) {
      xVar30 = 6;
      if (iVar19 == 0) {
        xVar30 = 8;
      }
      *(xunknown1 *)((int8)pxVar21 + 0xe) = xVar30;
      pxVar21[2] = 0;
    }
    else if (iVar33 == 4 || cVar36 != '\x01') {
      pxVar21[2] = 3;
      if (iVar19 == 0) {
        if (iVar33 == 1) goto code_r0x00011d70da48;
code_r0x00011d70d8f0:
        if (iVar33 != 2) {
          xVar30 = 2;
          if (iVar33 != 3) {
            xVar30 = 0;
          }
          *(xunknown1 *)((int8)pxVar21 + 0xe) = xVar30;
          goto code_r0x00011d70d7bc;
        }
      }
      else if (iVar33 != 1) goto code_r0x00011d70d918;
code_r0x00011d70d940:
      *(xunknown1 *)((int8)pxVar21 + 0xe) = 4;
    }
    else if (iVar33 == 1) {
      pxVar21[2] = 4;
      if (iVar19 != 0) goto code_r0x00011d70d940;
code_r0x00011d70da48:
      *(xunknown1 *)((int8)pxVar21 + 0xe) = 6;
    }
    else {
      pxVar21[2] = 2;
      if (iVar19 == 0) goto code_r0x00011d70d8f0;
code_r0x00011d70d918:
      iVar18 = iVar33;
      if (iVar33 != 2) {
        iVar18 = 0;
      }
      *(char *)((int8)pxVar21 + 0xe) = (char)iVar18;
    }
code_r0x00011d70d7bc:
    *(xunknown1 *)(pxVar21 + 5) = 0xe;
    *(xunknown1 *)((int8)pxVar21 + 0x15) = 0xc;
    pxVar21[6] = 0;
    pxVar21[7] = 0;
    pxVar21 = pxVar21 + 8;
  } while (pxVar22 != pxVar21);
code_r0x00011d70d7fc:
  do {
    *(xunknown1 *)pxVar22 = 3;
    *(xunknown1 *)((int8)pxVar22 + 1) = 2;
    *(xunknown1 *)((int8)pxVar22 + 2) = 0;
    pxVar22 = (xunknown4 *)((int8)pxVar22 + 3);
  } while (param_7 + 0x1d8 != pxVar22);
  pxVar22 = param_7 + 0x1f6;
  do {
    *(xunknown1 *)pxVar22 = 3;
    *(xunknown1 *)((int8)pxVar22 + 1) = 2;
    *(xunknown1 *)((int8)pxVar22 + 2) = 0;
    pxVar22 = (xunknown4 *)((int8)pxVar22 + 3);
  } while ((xunknown4 *)((int8)param_7 + 0x7f3) != pxVar22);
  xVar17 = 0;
  if (iVar3 == 1) {
    xVar17 = 8;
  }
  param_7[0x458] = xVar17;
  if ((iVar4 == 1) || (iVar4 == 3)) {
    param_7[0x459] = 4;
  }
  else {
    param_7[0x459] = 0;
  }
  xVar17 = 0;
  if ((*(char *)(*(int8 *)(param_1 + 0x318) + 0xc98) != '\0') && (xVar17 = 0x134, *(uint1 *)(param_1 + 0xb) < 3)) {
    xVar17 = 0x54;
  }
  param_7[0x45a] = xVar17;
  if (*(char *)(*(int8 *)(param_1 + 0x318) + 0xb47) == '\0') {
    *(xunknown1 *)(param_7 + 0x45b) = 0;
  }
  else {
    *(xunknown1 *)(param_7 + 0x45b) = 1;
  }
  return 0;
}
