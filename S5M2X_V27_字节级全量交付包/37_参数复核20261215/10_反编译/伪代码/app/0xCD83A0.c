
xunknown8 F_CD83A0(int8 param_1,xunknown4 *param_2)

{
  int4 *piVar1;
  uint4 *puVar2;
  int4 iVar3;
  int4 iVar4;
  int4 iVar5;
  int4 iVar6;
  uint1 uVar7;
  uint1 uVar8;
  uint1 uVar9;
  char cVar10;
  uint1 uVar11;
  uint1 uVar12;
  uint1 uVar13;
  uint1 uVar14;
  uint1 uVar15;
  uint1 uVar16;
  uint1 uVar17;
  uint1 uVar18;
  uint1 uVar19;
  uint1 uVar20;
  uint1 uVar21;
  uint1 uVar22;
  uint1 uVar23;
  uint1 uVar24;
  uint1 uVar25;
  uint1 uVar26;
  uint1 uVar27;
  char cVar28;
  char cVar29;
  char cVar30;
  char cVar31;
  xunknown8 *pxVar32;
  int8 iVar33;
  int8 iVar34;
  int8 iVar35;
  xunknown4 xVar36;
  uint4 uVar37;
  int4 iVar38;
  xunknown4 *pxVar39;
  code *pcVar40;
  char cVar41;
  int4 iVar42;
  xunknown4 xVar43;
  int8 iVar44;
  xunknown1 xVar45;
  char cVar46;
  int8 iVar47;
  uint4 uVar48;
  int4 iStack_1c;
  int4 iStack_18;
  xunknown2 axStack_10 [2];
  xunknown2 axStack_c [2];
  xunknown4 axStack_8 [2];
  
  if (param_2 == (xunknown4 *)0x0 || param_1 == 0) {
    return 0xd;
  }
  iVar44 = *(int8 *)(param_1 + 0x318);
  uVar7 = *(uint1 *)(iVar44 + 0xb60);
  uVar8 = *(uint1 *)(iVar44 + 0xb61);
  uVar9 = *(uint1 *)(iVar44 + 0xb62);
  cVar10 = *(char *)(iVar44 + 0xb63);
  uVar11 = *(uint1 *)(iVar44 + 0xb64);
  uVar12 = *(uint1 *)(iVar44 + 0xb65);
  uVar13 = *(uint1 *)(iVar44 + 0xb66);
  uVar14 = *(uint1 *)(iVar44 + 0xb67);
  uVar15 = *(uint1 *)(iVar44 + 0xb68);
  uVar16 = *(uint1 *)(iVar44 + 0xb69);
  uVar17 = *(uint1 *)(iVar44 + 0xb6a);
  uVar18 = *(uint1 *)(iVar44 + 0xb6b);
  uVar19 = *(uint1 *)(iVar44 + 0xb6c);
  uVar20 = *(uint1 *)(iVar44 + 0xb6d);
  uVar21 = *(uint1 *)(iVar44 + 0xb6e);
  uVar22 = *(uint1 *)(iVar44 + 0xb6f);
  uVar23 = *(uint1 *)(iVar44 + 0xb70);
  uVar24 = *(uint1 *)(iVar44 + 0xb71);
  uVar25 = *(uint1 *)(iVar44 + 0xb72);
  uVar26 = *(uint1 *)(iVar44 + 0xb73);
  uVar27 = *(uint1 *)(iVar44 + 0xb74);
  cVar28 = *(char *)(iVar44 + 0xb79);
  cVar29 = *(char *)(iVar44 + 0xb81);
  cVar30 = *(char *)(iVar44 + 0xbdc);
  cVar31 = *(char *)(iVar44 + 0xc00);
  iVar38 = *(int4 *)(iVar44 + 0xcec);
  iVar3 = *(int4 *)(iVar44 + 0xcf0);
  iVar42 = *(int4 *)(iVar44 + 0xcf8);
  iVar47 = *(int8 *)(param_1 + 800);
  iVar4 = *(int4 *)(iVar44 + 0xcfc);
  iVar5 = *(int4 *)(iVar44 + 0xbe4);
  iVar6 = *(int4 *)(iVar44 + 0xc08);
  if (iVar47 == 0) {
    cVar46 = '\0';
    iStack_1c = 0;
    iStack_18 = 0;
    cVar41 = '\0';
  }
  else {
    iStack_1c = *(int4 *)(iVar47 + 0x10);
    iStack_18 = *(int4 *)(iVar47 + 0x188);
    cVar41 = *(char *)(iVar47 + 0x14);
    cVar46 = *(char *)(iVar47 + 0x18c);
  }
  *param_2 = 0;
  *(xunknown8 *)(param_2 + 1) = 1;
  *(xunknown8 *)(param_2 + 3) = 0;
  *(xunknown8 *)(param_2 + 5) = 0;
  *(xunknown8 *)(param_2 + 7) = 0;
  *(xunknown8 *)(param_2 + 9) = 0;
  param_2[0xb] = 0;
  if (*(int4 *)(param_1 + 0x994) == 1) {
    *(xunknown2 *)(param_2 + 10) = 200;
  }
  if ((uVar16 != 0) && (iVar38 == 1)) {
    *(int2 *)(param_2 + 10) = *(int2 *)(param_2 + 10) + 4;
  }
  if ((uVar24 != 0) && (iVar3 == 1)) {
    *(int2 *)(param_2 + 10) = *(int2 *)(param_2 + 10) + 2;
  }
  if (cVar28 != '\0') {
    if (iVar42 == 2) {
      *(int2 *)(param_2 + 10) = *(int2 *)(param_2 + 10) + 0x10;
    }
    else if (iVar42 == 3) {
      *(int2 *)(param_2 + 10) = *(int2 *)(param_2 + 10) + 0x40;
    }
    else if (iVar42 == 1) {
      *(int2 *)(param_2 + 10) = *(int2 *)(param_2 + 10) + 8;
    }
  }
  if ((cVar29 != '\0') && (iVar4 == 1)) {
    *(int2 *)(param_2 + 10) = *(int2 *)(param_2 + 10) + 8;
  }
  pxVar39 = param_2 + 0xe;
  do {
    *pxVar39 = 0x111;
    pxVar39[1] = 0;
    pxVar39 = pxVar39 + 2;
  } while (pxVar39 != param_2 + 0x22);
  *(xunknown8 *)(param_2 + 0x22) = 0x111;
  *(xunknown8 *)(param_2 + 0x24) = 0x111;
  param_2[0x28] = 1;
  param_2[0x29] = uVar7 ^ 1;
  param_2[0x2a] = uVar8 ^ 1;
  param_2[0x2b] = uVar9 ^ 1;
  param_2[0x30] = uVar12 ^ 1;
  param_2[0x31] = uVar13 ^ 1;
  param_2[0x32] = uVar16 ^ 1;
  param_2[0x33] = uVar17 ^ 1;
  param_2[0x34] = uVar18 ^ 1;
  param_2[0x35] = uVar19 ^ 1;
  param_2[0x36] = uVar14 ^ 1;
  param_2[0x37] = uVar20 ^ 1;
  param_2[0x3d] = uVar24 ^ 1;
  uVar48 = uVar11 ^ 1;
  if (cVar10 != '\0') {
    uVar48 = 0;
  }
  param_2[0x2c] = uVar48;
  param_2[0x38] = uVar22 ^ 1;
  param_2[0x3e] = uVar25 ^ 1;
  param_2[0x2e] = uVar26 ^ 1;
  param_2[0x39] = uVar23 ^ 1;
  param_2[0x2d] = uVar27 ^ 1;
  param_2[0x3a] = uVar21 ^ 1;
  param_2[0x3b] = uVar15 ^ 1;
  if ((cVar30 == '\0' || iVar5 != 2) && (cVar31 == '\0' || iVar6 != 2)) {
    param_2[0x3c] = 0;
  }
  else {
    param_2[0x3c] = 1;
  }
  param_2[0x3f] = (uint4)(uVar26 != 0 || uVar27 != 0);
  iVar44 = *(int8 *)(param_1 + 0x318);
  piVar1 = (int4 *)(iVar44 + 0x34);
  if (*(int4 *)(iVar44 + 0x10) == 1) {
    piVar1 = (int4 *)(iVar44 + 0x24);
  }
  uVar48 = *piVar1 - 1;
  if (uVar48 < 3) {
    xVar36 = *(xunknown4 *)(iRam000000011d70ebe8 + (uint8)uVar48 * 4);
    xVar43 = *(xunknown4 *)(iRam000000011d70ebf0 + (uint8)uVar48 * 4);
  }
  else {
    xVar43 = 3;
    xVar36 = 0;
  }
  param_2[0x40] = xVar36;
  param_2[0x41] = xVar43;
  iVar42 = *piRam000000011d70ebf8;
  param_2[0x42] = (uint4)(iVar42 == 0);
  pxVar39 = param_2 + 0x95;
  do {
    *pxVar39 = 0;
    if ((cVar30 == '\0') || (1 < iVar5 - 2U)) {
      if ((cVar31 == '\0') || (1 < iVar6 - 2U)) {
        *(xunknown1 *)((int8)pxVar39 + 0xe) = 0;
        pxVar39[2] = 0;
      }
      else {
        if (iStack_18 == 0) goto code_r0x00011d70e8d4;
        if (iStack_18 == 4 || cVar46 != '\x01') {
          pxVar39[2] = 3;
          if (iVar42 == 0) {
            if (iStack_18 == 1) {
              *(xunknown1 *)((int8)pxVar39 + 0xe) = 6;
            }
            else {
code_r0x00011d70eb4c:
              if (iStack_18 == 2) goto code_r0x00011d70eb9c;
              xVar45 = 2;
              if (iStack_18 != 3) {
                xVar45 = 0;
              }
              *(xunknown1 *)((int8)pxVar39 + 0xe) = xVar45;
            }
            goto code_r0x00011d70e6c0;
          }
          if (iStack_18 == 1) goto code_r0x00011d70eb9c;
        }
        else {
          if (iStack_18 == 1) goto code_r0x00011d70eb94;
          pxVar39[2] = 2;
          if (iVar42 == 0) goto code_r0x00011d70eb4c;
        }
        iVar4 = iStack_18;
        if (iStack_18 != 2) {
          iVar4 = 0;
        }
        *(char *)((int8)pxVar39 + 0xe) = (char)iVar4;
      }
    }
    else if (iStack_1c == 0) {
code_r0x00011d70e8d4:
      xVar45 = 6;
      if (iVar42 == 0) {
        xVar45 = 8;
      }
      *(xunknown1 *)((int8)pxVar39 + 0xe) = xVar45;
      pxVar39[2] = 0;
    }
    else {
      if (iStack_1c == 4 || cVar41 != '\x01') {
        pxVar39[2] = 3;
        if (iVar42 == 0) {
          if (iStack_1c == 1) {
code_r0x00011d70eb78:
            *(xunknown1 *)((int8)pxVar39 + 0xe) = 6;
            goto code_r0x00011d70e6c0;
          }
code_r0x00011d70eb18:
          if (iStack_1c != 2) {
            xVar45 = 2;
            if (iStack_1c != 3) {
              xVar45 = 0;
            }
            *(xunknown1 *)((int8)pxVar39 + 0xe) = xVar45;
            goto code_r0x00011d70e6c0;
          }
        }
        else if (iStack_1c != 1) {
code_r0x00011d70e8b8:
          iVar4 = iStack_1c;
          if (iStack_1c != 2) {
            iVar4 = 0;
          }
          *(char *)((int8)pxVar39 + 0xe) = (char)iVar4;
          goto code_r0x00011d70e6c0;
        }
      }
      else {
        if (iStack_1c != 1) {
          pxVar39[2] = 2;
          if (iVar42 != 0) goto code_r0x00011d70e8b8;
          goto code_r0x00011d70eb18;
        }
code_r0x00011d70eb94:
        pxVar39[2] = 4;
        if (iVar42 == 0) goto code_r0x00011d70eb78;
      }
code_r0x00011d70eb9c:
      *(xunknown1 *)((int8)pxVar39 + 0xe) = 4;
    }
code_r0x00011d70e6c0:
    *(xunknown1 *)(pxVar39 + 5) = 0xe;
    *(xunknown1 *)((int8)pxVar39 + 0x15) = 0xc;
    pxVar39[6] = 0;
    pxVar39[7] = 0;
    pxVar39 = pxVar39 + 8;
  } while (param_2 + 0xa5 != pxVar39);
  param_2[0xa5] = 1;
  func_0x00011d7312a0(param_1,axStack_10,axStack_c);
  *(xunknown2 *)(param_2 + 0xa7) = 0;
  *(xunknown2 *)(param_2 + 0xa6) = axStack_c[0];
  *(xunknown2 *)((int8)param_2 + 0x29a) = axStack_10[0];
  pxVar39 = param_2 + 0xa8;
  do {
    *(xunknown1 *)pxVar39 = 3;
    *(xunknown1 *)((int8)pxVar39 + 1) = 2;
    *(xunknown1 *)((int8)pxVar39 + 2) = 0;
    pxVar39 = (xunknown4 *)((int8)pxVar39 + 3);
  } while ((xunknown4 *)((int8)param_2 + 0x2be) != pxVar39);
  *(xunknown4 *)((int8)param_2 + 0x2be) = 0x3000203;
  *(xunknown2 *)((int8)param_2 + 0x2c2) = 2;
  uVar48 = (uint4)uVar11;
  if (cVar10 == '\0') {
    param_2[0xf6] = (uint4)(uVar11 != 0);
    uVar37 = uVar48;
  }
  else {
    uVar37 = 0;
    param_2[0xf6] = 0;
  }
  param_2[0x11e] = uVar37;
  param_2[0x146] = uVar48;
  param_2[0x1ba] = uVar48;
  param_2[0x22f] = 0;
  pxVar32 = pxRam000000011d70ec00;
  if (uVar26 == 0) {
    if (uVar27 == 0) goto code_r0x00011d70e81c;
    iVar44 = *(int8 *)(param_1 + 0x318);
    iVar47 = *(int8 *)(param_1 + 800);
    if (iVar47 == 0) goto code_r0x00011d70ea84;
  }
  else {
    iVar44 = *(int8 *)(param_1 + 800);
    if (iVar44 == 0) {
code_r0x00011d70ea84:
      if ((*(uint2 *)*pxRam000000011d70ec00 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d70ec08 >> 1 & 1) != 0) &&
             (iVar38 = func_0x00011da31800(axStack_8), iVar38 == 0)) && ((*(uint2 *)*pxVar32 >> 1 & 1) != 0)) &&
           (pcVar40 = (code *)func_0x00011ca368dc(), pcVar40 != (code *)0x0)) {
          (*pcVar40)(xRam000000011d70ec18,axStack_8[0],xRam000000011d70ec10,0x241);
        }
        *(int2 *)*pxRam000000011d70ec20 = *(int2 *)*pxRam000000011d70ec20 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d70ec30,0x241,xRam000000011d70ec28);
      return 4;
    }
    puVar2 = (uint4 *)(iVar44 + 0x2e4);
    if (cVar30 != '\0') {
      puVar2 = (uint4 *)(iVar44 + 0x16c);
    }
    iVar44 = *(int8 *)(param_1 + 0x318);
    uVar48 = *(int4 *)(iVar44 + 0x184) - ((uint4)*(uint2 *)(iVar44 + 400) + (uint4)*(uint2 *)(iVar44 + 0x192));
    if (*puVar2 == uVar48) {
      iVar42 = 9;
      *(xunknown8 *)(param_2 + 0x276) = xRam000000011d70ec38;
    }
    else {
      uVar37 = 0;
      if (uVar48 != 0) {
        uVar37 = (*puVar2 * 9) / uVar48;
      }
      if (uVar37 < 6) {
        iVar42 = 5;
        *(xunknown8 *)(param_2 + 0x276) = xRam000000011d70ec40;
      }
      else {
        iVar42 = 7;
        *(xunknown8 *)(param_2 + 0x276) = xRam000000011d70ec48;
      }
    }
    *(xunknown1 *)((int8)param_2 + 0x9d2) = 9;
    *(int2 *)(param_2 + 0x274) =
         (int2)((((uint4)*(uint2 *)(iVar44 + 400) + (uint4)*(uint2 *)(iVar44 + 0x192) + uVar48 >> 1) * iVar42) / 9) *
         2;
    if (uVar27 == 0) goto code_r0x00011d70e81c;
    iVar47 = *(int8 *)(param_1 + 800);
  }
  iVar35 = iRam000000011d70ec60;
  iVar34 = iRam000000011d70ec58;
  iVar33 = iRam000000011d70ec50;
  puVar2 = (uint4 *)(iVar47 + 0x2e8);
  if (cVar30 != '\0') {
    puVar2 = (uint4 *)(iVar47 + 0x170);
  }
  uVar48 = *(int4 *)(iVar44 + 0x188) - ((uint4)*(uint2 *)(iVar44 + 0x194) + (uint4)*(uint2 *)(iVar44 + 0x196));
  if (*puVar2 == uVar48) {
    iVar42 = 9;
    *(int8 *)(param_2 + 0x270) = iRam000000011d70ec50;
    *(int8 *)(param_2 + 0x272) = iVar33 + 0x36;
  }
  else {
    uVar37 = 0;
    if (uVar48 != 0) {
      uVar37 = (*puVar2 * 9) / uVar48;
    }
    if (uVar37 < 6) {
      iVar42 = 5;
      *(int8 *)(param_2 + 0x270) = iRam000000011d70ec60;
      *(int8 *)(param_2 + 0x272) = iVar35 + 0x36;
    }
    else {
      iVar42 = 7;
      *(int8 *)(param_2 + 0x270) = iRam000000011d70ec58;
      *(int8 *)(param_2 + 0x272) = iVar34 + 0x36;
    }
  }
  *(xunknown1 *)((int8)param_2 + 0x9ba) = 9;
  *(int2 *)(param_2 + 0x26e) =
       (int2)((((uint4)*(uint2 *)(iVar44 + 0x194) + (uint4)*(uint2 *)(iVar44 + 0x196) + uVar48 >> 1) * iVar42) / 9) *
       2;
code_r0x00011d70e81c:
  xVar36 = 0;
  if (iVar38 == 1) {
    xVar36 = 4;
  }
  param_2[0x278] = xVar36;
  param_2[0x279] = 0;
  xVar36 = 0;
  if (iVar3 == 1) {
    xVar36 = 2;
  }
  param_2[0x27a] = xVar36;
  param_2[0x27b] = *(xunknown4 *)(*(int8 *)(param_1 + 0x318) + 0xcf4);
  return 0;
}
