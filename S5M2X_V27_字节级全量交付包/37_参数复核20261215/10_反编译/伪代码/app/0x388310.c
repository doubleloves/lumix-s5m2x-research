
void F_388310(int8 param_1)

{
  uint1 uVar1;
  uint2 uVar2;
  int2 iVar3;
  int2 iVar4;
  int4 iVar5;
  int2 iVar6;
  int2 iVar7;
  bool bVar8;
  bool bVar9;
  xunknown8 xVar10;
  int8 iVar11;
  xunknown8 xVar12;
  xunknown8 xVar13;
  xunknown8 xVar14;
  int8 iVar15;
  uint1 *puVar16;
  char cVar17;
  uint1 uVar18;
  char cVar19;
  xunknown2 xVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint4 uVar23;
  int4 iVar24;
  int4 iVar25;
  int4 iVar26;
  uint4 uVar27;
  uint1 *puVar28;
  uint8 uVar29;
  int4 *piVar30;
  int4 iVar31;
  int4 iStack_d0;
  int8 iStack_c0;
  int4 *piStack_b8;
  int4 *piStack_b0;
  int4 *piStack_a8;
  xunknown8 xStack_a0;
  int8 iStack_98;
  xunknown2 xStack_90;
  int4 iStack_8c;
  xunknown1 axStack_88 [8];
  int4 aiStack_80 [30];
  uint4 uStack_8;
  char cStack_4;
  uint1 uStack_3;
  uint1 uStack_2;
  
  piVar30 = piRam000000011cdbeec0;
  uVar27 = piRam000000011cdbeec0[0x29];
  func_0x00011ca3625c(axStack_88,0,0x88);
  *(xunknown1 *)(piVar30 + 0x1b) = 0;
  *(xunknown1 *)((int8)piVar30 + 0x6d) = 0;
  *(xunknown1 *)((int8)piVar30 + 0x6e) = 0;
  *(xunknown1 *)(piVar30 + 0x1f) = 0;
  piVar30[0x1c] = 0x30b1329;
  piVar30[0x1d] = -0x800000;
  piVar30[0x20] = 0;
  piVar30[0x1e] = 6;
  xVar10 = xRam000000011cdbeec8;
  cVar17 = F_388100(xRam000000011cdbeec8,param_1,piVar30);
  *(char *)((int8)piVar30 + 0x6d) = cVar17;
  iVar11 = iRam000000011cdbeed0;
  if (cVar17 != '\0') {
    piVar30[0x1e] = 5;
    return;
  }
  piStack_b0 = piVar30;
  xStack_a0 = xVar10;
  iStack_c0 = iRam000000011cdbeed0 + (uint8)uVar27 * 0x14;
  piStack_b8 = piVar30 + 0x21;
  piStack_a8 = piVar30 + 0x2a;
  xStack_90 = (xunknown2)piVar30[0x2f];
  iStack_8c = piVar30[0x34];
  iStack_98 = param_1;
  func_0x00011cdb7d90(*(xunknown8 *)(piVar30 + 0x30),&iStack_c0,axStack_88);
  if (uStack_8 < 2) {
    uVar29 = (uint8)uStack_3;
    iVar31 = aiStack_80[(uint8)uStack_2 * 7 + uVar29 * 0xe];
    iVar24 = aiStack_80[(uint8)uStack_2 * 7 + uVar29 * 0xe + 1];
    *(uint1 *)(piVar30 + 0x1f) = uStack_2;
    piVar30[0x1c] = iVar31;
    piVar30[0x1d] = iVar24;
    piVar30[0x20] = *(int4 *)(iVar11 + ((uint8)uVar27 * 5 + uVar29) * 4 + 0xc);
    if ((piVar30[0x2e] == 5) && ((*(uint1 *)(iRam000000011cdbeed8 + 0x706) >> 2 & 1) != 0)) {
      uVar27 = (uint4)*(uint2 *)(param_1 + 0x8a);
      uVar21 = uVar27;
    }
    else {
      iVar31 = *(int4 *)(param_1 + (uint8)*(uint1 *)((int8)piRam000000011cdbeec0 + 0x71) * 4 + 0xc);
      func_0x00011d3c1440(param_1 != 0,xRam000000011cdbeee0,0xb21);
      if (iVar31 < 0x10000) {
        uVar2 = *(uint2 *)(param_1 + 0x8a);
        uVar27 = (uint4)*(uint2 *)(param_1 + 0x8c) +
                 (int4)((uint8)((int8)(int4)((uint4)uVar2 - (uint4)*(uint2 *)(param_1 + 0x8c)) * (int8)iVar31 + 0x8000
                               ) >> 0x10);
      }
      else {
        uVar2 = *(uint2 *)(param_1 + 0x8a);
        uVar27 = (uint4)uVar2 +
                 (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(param_1 + 0x88) - (uint4)uVar2) *
                                (int8)(iVar31 + -0x10000) + 0x8000) >> 0x10);
      }
      uVar27 = uVar27 & 0xffff;
      uVar21 = (uint4)uVar2;
    }
    piVar30 = piRam000000011cdbeec0;
    if ((((*piRam000000011cdbeec0 == 0) || (cStack_4 != '\0')) ||
        ((param_1 != 0 && ((*(uint2 *)(param_1 + 0x88) != uVar21 || (*(uint2 *)(param_1 + 0x8c) != uVar21)))))) ||
       (*(uint2 *)(piRam000000011cdbeec0 + 2) != uVar27)) {
code_r0x00011cdbe90c:
      piVar30 = piRam000000011cdbeec0;
      *(xunknown1 *)(piRam000000011cdbeec0 + 4) = 0;
      *piVar30 = 1;
      *(xunknown2 *)(iRam000000011cdbeed8 + 0x58e) = 0;
      func_0x00011cd5cd00();
      bVar9 = false;
    }
    else {
      cVar17 = func_0x00011cdba1f0();
      xVar12 = xRam000000011cdbeef0;
      xVar10 = xRam000000011cdbeee8;
      if ((cVar17 != '\0') || (*(char *)((int8)piVar30 + 0x16) != '\0')) goto code_r0x00011cdbe90c;
      func_0x00011cd8d610(xRam000000011cdbeef0,xRam000000011cdbeee8);
      xVar13 = xRam000000011cdbeef8;
      func_0x00011cd8d610(xRam000000011cdbeef8,xVar10);
      xVar14 = xRam000000011cdbef00;
      func_0x00011cd8d610(xRam000000011cdbef00,xVar10);
      func_0x00011ca370a4(xVar14,xVar13,0x2d);
      func_0x00011ca370a4(xVar13,xVar12,0x2d);
      func_0x00011ca370a4(xVar12,xVar10,0x2d);
      iVar7 = (int2)piVar30[0x19];
      iVar3 = *(int2 *)((int8)piVar30 + 0x66);
      uVar21 = func_0x00011cd89bd0();
      uVar21 = uVar21 & 0xffff;
      uVar22 = *(int4 *)(iRam000000011cdbeed8 + 0x6ec) - *(int4 *)(iRam000000011cdbeed8 + 0x598);
      uVar23 = (uint4)*(uint2 *)(iRam000000011cdbef08 + 0x5c3a);
      if (*(uint2 *)(iRam000000011cdbef08 + 0x5c3a) < uVar22) {
        uVar23 = uVar22;
      }
      iVar25 = piVar30[1];
      iVar31 = iVar24 - iVar25;
      if (param_1 != 0) {
        iVar26 = (uint4)*(uint2 *)(param_1 + 0x6a) * (uint4)*(uint1 *)(iRam000000011cdbef08 + 0x5c38);
        uVar22 = (uint4)(iVar26 + *(int4 *)(param_1 + (uint8)(uint4)piVar30[0x20] * 0x186c + 0xb0) * iVar26) / 10;
        if (uVar22 != 0) {
          if (iVar25 < iVar24) {
            iVar25 = iVar31 - uVar22;
            if (iVar25 < 1) {
              iVar31 = 0;
            }
            else {
              if (iVar25 < iVar31) {
                iVar31 = iVar25;
              }
            }
          }
          else if (iVar24 < iVar25) {
            iVar25 = iVar31 + uVar22;
            if (iVar31 < iVar25) {
              if (0 < iVar25) {
                iVar25 = 0;
              }
              iVar31 = iVar25;
            }
          }
        }
      }
      uVar22 = func_0x00011cd8cac0(*(xunknown2 *)(iRam000000011cdbef10 + 0x144a));
      iVar11 = iRam000000011cdbef18;
      iVar25 = (uVar22 & 0xffff) * iVar31;
      iVar31 = iVar31 * 10;
      if (uVar21 == 0) {
        iVar26 = iVar25;
        if ((uVar23 != 0) && (iVar26 = 0, uVar23 != 0)) {
          iVar26 = iVar25 / (int4)uVar23;
        }
        iVar6 = (int2)iVar26;
        *(char *)(iRam000000011cdbef18 + 0x1072) = (char)iVar26;
        *(char *)(iVar11 + 0x1073) = (char)((uint4)iVar26 >> 8);
        *(char *)(iVar11 + 0x1074) = (char)iVar31;
        *(char *)(iVar11 + 0x1075) = (char)((uint4)iVar31 >> 8);
        iVar4 = *(int2 *)(iRam000000011cdbeed8 + 0x58e);
        iVar31 = *(int4 *)(iRam000000011cdbef20 + 0x14);
        uVar23 = func_0x00011cd8cac0(*(xunknown2 *)(iRam000000011cdbef10 + 0x144a));
        iVar31 = (uVar23 & 0xffff) * iVar31;
      }
      else {
        iVar26 = 0;
        if (uVar21 != 0) {
          iVar26 = iVar25 / (int4)uVar21;
        }
        iVar25 = iVar26;
        if ((uVar23 != 0) && (iVar25 = 0, uVar23 != 0)) {
          iVar25 = iVar26 / (int4)uVar23;
        }
        iVar6 = (int2)iVar25;
        xVar20 = 0;
        if (uVar21 != 0) {
          xVar20 = (xunknown2)(iVar31 / (int4)uVar21);
        }
        *(char *)(iRam000000011cdbef18 + 0x1072) = (char)iVar25;
        *(char *)(iVar11 + 0x1073) = (char)((uint4)iVar25 >> 8);
        *(char *)(iVar11 + 0x1074) = (char)xVar20;
        *(char *)(iVar11 + 0x1075) = (char)((uint2)xVar20 >> 8);
        iVar4 = *(int2 *)(iRam000000011cdbeed8 + 0x58e);
        iVar25 = *(int4 *)(iRam000000011cdbef20 + 0x14);
        uVar23 = func_0x00011cd8cac0(*(xunknown2 *)(iRam000000011cdbef10 + 0x144a));
        iVar31 = 0;
        if (uVar21 != 0) {
          iVar31 = (int4)((uVar23 & 0xffff) * iVar25) / (int4)uVar21;
        }
      }
      iVar25 = (int4)iVar6;
      iStack_d0 = (int4)iVar4;
      iVar31 = iVar31 / 1000;
      piRam000000011cdbeec0[6] = iVar31;
      iVar11 = iRam000000011cdbeed8;
      if (iVar31 < 1) {
        iVar26 = (int4)(int2)((int2)iVar31 + iVar3);
        if (iVar31 == 0) {
          iVar26 = (int4)iVar3;
        }
      }
      else {
        iVar7 = (int2)iVar31 + iVar7;
        iVar26 = (int4)iVar3;
      }
      *(int2 *)(iRam000000011cdbeed8 + 0x58e) = iVar6;
      iVar15 = iRam000000011cdbef18;
      *(char *)(iRam000000011cdbef18 + 0x107c) = (char)iVar31;
      *(char *)(iVar15 + 0x107d) = (char)((uint4)iVar31 >> 8);
      puVar28 = *(uint1 **)(iVar11 + 0x7e8);
      *puVar28 = *puVar28 & 0x7f;
      if ((char)piRam000000011cdbeec0[4] == '\0') {
        cVar19 = func_0x00011d1cccf0();
        cVar17 = '\0';
        if (cVar19 == '\x01') {
          iVar5 = piRam000000011cdbeec0[0x34] - piRam000000011cdbeec0[1];
          iVar31 = -iVar5;
          if (-1 < iVar5) {
            iVar31 = iVar5;
          }
          if (iVar31 <= (int4)(*(uint1 *)(iRam000000011cdbef08 + 0x5c3c) * uVar21)) goto code_r0x00011cdbeccc;
        }
        else {
code_r0x00011cdbeccc:
          if (((iVar7 < iVar25) && (-(int4)iVar7 < iStack_d0)) || ((iVar25 < iVar26 && (iStack_d0 < -iVar26)))) {
            uVar21 = func_0x00011d1cc6d0();
            if (uVar21 != 0 && *(char *)(iRam000000011cdbef10 + 0xaa0) != '\b') {
              uVar23 = 0;
              if (uVar21 != 0) {
                uVar23 = ((uint4)*(uint2 *)(iRam000000011cdbef10 + 0xba0) * 100) / uVar21;
              }
              iVar31 = uVar23 * uVar23;
              if (iVar31 < 1) {
                iVar31 = 1;
              }
              iVar26 = 0;
              if (iVar31 != 0) {
                iVar26 = (iVar25 * 10000) / iVar31;
              }
              iVar26 = iVar26 / 10;
              iVar31 = -iVar26;
              if (-1 < iVar26) {
                iVar31 = iVar26;
              }
              if (iVar31 < (int4)(uint4)*(uint2 *)(iRam000000011cdbef08 + 0x5c32)) goto code_r0x00011cdbe84c;
            }
            goto code_r0x00011cdbed6c;
          }
        }
        func_0x00011d1cc6d0();
      }
      else {
        if (piRam000000011cdbeec0[1] != -0x800000) {
          iVar25 = iVar24 - piRam000000011cdbeec0[1];
          iVar31 = -iVar25;
          if (-1 < iVar25) {
            iVar31 = iVar25;
          }
          if (iVar31 < (int4)((uVar21 * 0x14) / 10)) {
            cVar17 = '\0';
            puVar28 = *(uint1 **)(iVar11 + 0x7e8);
            *puVar28 = *puVar28 | 0x80;
            goto code_r0x00011cdbe84c;
          }
        }
code_r0x00011cdbed6c:
        cVar17 = '\x01';
      }
code_r0x00011cdbe84c:
      iVar31 = piRam000000011cdbeec0[0x2e];
      piVar30 = piRam000000011cdbeec0;
      cVar19 = func_0x00011cdbdc00(iVar31);
      if (cVar19 == '\0') {
        cVar19 = cVar17;
      }
      cVar17 = '\0';
      if ((char)piVar30[0x22] != '\0') {
        cVar17 = cVar19;
      }
      if (param_1 != 0) {
        if (*(int2 *)(param_1 + 0x88) == *(int2 *)(param_1 + 0x8a)) {
          if (*(int2 *)(param_1 + 0x8c) != *(int2 *)(param_1 + 0x88)) {
            cVar17 = '\0';
          }
        }
        else {
          cVar17 = '\0';
        }
      }
      cVar19 = '\0';
      if (piRam000000011cdbeec0[0x18] != 0 || iVar31 != 5) {
        cVar19 = cVar17;
      }
      uVar21 = *(uint4 *)(iRam000000011cdbef10 + 0x2ea0);
      if ((char)piRam000000011cdbeec0[4] == '\0') {
        uVar23 = *puRam000000011cdbef28;
        if (uVar23 == 9) {
          if ((uVar21 & 0xfffffffd) == 8) goto code_r0x00011cdbee00;
          goto code_r0x00011cdbe8ec;
        }
        if (9 < uVar23) {
          if (uVar23 == 0xe) {
            if (uVar21 == 0xf) goto code_r0x00011cdbee00;
          }
          else if (uVar23 < 0xf) {
            if (uVar23 == 10) {
              if (uVar21 == 8) goto code_r0x00011cdbee00;
            }
            else if ((uVar23 == 0xb) && (uVar21 - 0xc < 2)) goto code_r0x00011cdbee00;
          }
          else if (uVar23 == 0x10) {
            if (uVar21 == 0x11) goto code_r0x00011cdbee00;
          }
          else if ((uVar23 == 0x12) && (uVar21 == 0x13)) goto code_r0x00011cdbee00;
          goto code_r0x00011cdbe8ec;
        }
        if (uVar23 != 4) {
          if (uVar23 < 5) {
            if (uVar23 == 2) goto code_r0x00011cdbee7c;
            if ((uVar23 == 3) && (uVar21 - 1 < 2 || uVar21 == 4)) goto code_r0x00011cdbee00;
          }
          else {
            if (uVar23 == 6) {
              uVar22 = uVar21 & 0xfffffffd;
            }
            else {
              uVar22 = uVar21;
              if (uVar23 != 7) goto code_r0x00011cdbe8ec;
            }
            if (uVar22 == 5) goto code_r0x00011cdbee00;
          }
          goto code_r0x00011cdbe8ec;
        }
code_r0x00011cdbee7c:
        if (uVar21 != 1) goto code_r0x00011cdbe8ec;
code_r0x00011cdbee00:
        *puRam000000011cdbef28 = uVar21;
        cVar19 = '\0';
      }
      else {
code_r0x00011cdbe8ec:
        *puRam000000011cdbef28 = uVar21;
      }
      *(char *)(piRam000000011cdbeec0 + 4) = cVar19;
      bVar9 = true;
    }
    piVar30 = piRam000000011cdbeec0;
    *(xunknown1 *)((int8)piRam000000011cdbeec0 + 0x16) = 0;
    iVar11 = iRam000000011cdbeed8;
    if ((char)piVar30[4] == '\0') {
      *(int2 *)((int8)piVar30 + 0x12) = (int2)piVar30[0x1c];
      *(xunknown2 *)(piVar30 + 5) = *(xunknown2 *)((int8)piVar30 + 0x72);
      bVar8 = false;
      if ((char)piVar30[0x22] != '\0') {
        bVar8 = bVar9;
      }
      uVar21 = *puRam000000011cdbef30;
      uVar23 = *(uint4 *)(iVar11 + 0x6ec);
      iVar31 = *(int4 *)(param_1 + (uint8)(uint4)piVar30[0x20] * 0x186c + 0xb0);
      piVar30[1] = iVar24;
      piVar30 = piRam000000011cdbeec0;
      if ((((iVar31 != 0) && ((*(uint1 *)(iVar11 + 0x706) >> 2 & 1) == 0)) ||
          ((uVar21 <= uVar23 && (uVar23 - uVar21 < (uint4)*(uint1 *)(iRam000000011cdbef08 + 0x5c36))))) || (!bVar8)) {
        *(uint4 *)(iRam000000011cdbef20 + 8) = uVar23;
      }
      else {
        uVar21 = (uint4)*(uint2 *)(param_1 + 0x6a) * (uint4)*(uint1 *)(iRam000000011cdbef08 + 0x5c37);
        uVar22 = uVar21 / 10;
        if (uVar22 != 0) {
          iVar31 = *piRam000000011cdbef38;
          if (iVar31 < iVar24) {
            iVar25 = iVar24 - uVar21 / 10;
            if (iVar31 < iVar25) {
              if (iVar25 < iVar24) {
                iVar24 = iVar25;
              }
            }
            else {
              iVar24 = iVar31;
            }
          }
          else if (((iVar24 < iVar31) && (iVar25 = iVar24 + uVar22, iVar24 < iVar25)) &&
                  (iVar24 = iVar31, iVar25 < iVar31)) {
            iVar24 = iVar25;
          }
        }
        func_0x00011cd5be90(iVar24,uVar23,(char)piRam000000011cdbeec0[0x12],0);
        *puRam000000011cdbef30 = *(uint4 *)(iRam000000011cdbeed8 + 0x6ec);
        *piRam000000011cdbef38 = iVar24;
        iVar24 = piVar30[1];
      }
      *(int2 *)(piRam000000011cdbeec0 + 2) = (int2)uVar27;
    }
    else {
      *(xunknown2 *)(iRam000000011cdbeed8 + 0x58e) = 0;
      func_0x00011cd5cd00();
      iVar24 = piVar30[1];
    }
    iVar11 = iRam000000011cdbeed8;
    piVar30 = piRam000000011cdbeec0;
    *(char *)(iRam000000011cdbeed8 + 0x8a) = (char)piRam000000011cdbeec0[0x1f];
    cVar17 = (char)piVar30[0x24];
    *(int4 *)(iVar11 + 0x90) = iVar24;
    *(int4 *)(iVar11 + 0x94) = iVar24;
    if (cVar17 == '\0') {
      *(int4 *)(iVar11 + 0x580) = iVar24;
    }
    else {
      if (piVar30[0x2e] == 6) {
        uVar27 = (uint4)*(uint1 *)(iRam000000011cdbef08 + 0x5c45);
      }
      else {
        func_0x00011d272ca0(xRam000000011cdbef40);
        iVar24 = func_0x00011cd8d6d0();
        uVar27 = iVar24 / 1000;
        cVar17 = '\0';
        iVar24 = *(int4 *)(iVar11 + 0x94);
      }
      iVar11 = iRam000000011cdbeed8;
      iVar24 = func_0x00011cd5cd70(iVar24,*(xunknown4 *)(iRam000000011cdbeed8 + 0x6ec),uVar27,cVar17,0);
      *(int4 *)(iVar11 + 0x580) = iVar24;
    }
    piRam000000011cdbeec0[0x2c] = iVar24;
    *(xunknown4 *)(iRam000000011cdbeed8 + 0x598) = *(xunknown4 *)(iRam000000011cdbeed8 + 0x6ec);
    if ((param_1 == 0) ||
       ((*(int2 *)(param_1 + 0x88) == *(int2 *)(param_1 + 0x8a) &&
        (*(int2 *)(param_1 + 0x8c) == *(int2 *)(param_1 + 0x88))))) {
      **(uint1 **)(iRam000000011cdbeed8 + 0x7e8) = **(uint1 **)(iRam000000011cdbeed8 + 0x7e8) & 0xef;
    }
    else {
      **(uint1 **)(iRam000000011cdbeed8 + 0x7e8) = **(uint1 **)(iRam000000011cdbeed8 + 0x7e8) | 0x10;
    }
    if ((piRam000000011cdbeec0[0x22] & 0xff0000ffU) == 0x1000001) {
      *(xunknown1 *)((int8)piRam000000011cdbeec0 + 0xbe) = 1;
    }
  }
  else if (uStack_8 == 6) {
    func_0x00011d3c1460(0,6,xRam000000011cdbeee0,0x800);
  }
  else {
    if ((piVar30[0x22] & 0xff0000ffU) == 0x1000001) {
      *(xunknown1 *)((int8)piVar30 + 0xbe) = 1;
    }
    *(xunknown1 *)((int8)piRam000000011cdbeec0 + 0x16) = 0;
    *(xunknown2 *)(iRam000000011cdbeed8 + 0x58e) = 0;
    func_0x00011cd5cd00();
  }
  xVar20 = func_0x00011cdaf550();
  *(xunknown2 *)(iRam000000011cdbeed8 + 0x590) = xVar20;
  piVar30 = piRam000000011cdbeec0;
  *(char *)((int8)piRam000000011cdbeec0 + 0x6e) = cStack_4;
  piVar30[0x1e] = uStack_8;
  puVar16 = puRam000000011cdbef50;
  puVar28 = puRam000000011cdbef48;
  uVar18 = *puRam000000011cdbef48;
  if (uVar18 == 0) {
    if (1 < uStack_8) {
      uVar1 = *puRam000000011cdbef50;
      *puRam000000011cdbef50 = uVar1 + 1;
      if (5 < (uint1)(uVar1 + 1)) {
        *puVar28 = 1;
        *puVar16 = 0;
        uVar18 = 1;
      }
      goto code_r0x00011cdbe494;
    }
  }
  else if (uStack_8 < 2) {
    uVar1 = *puRam000000011cdbef50;
    *puRam000000011cdbef50 = uVar1 + 1;
    if (2 < (uint1)(uVar1 + 1)) {
      *puVar28 = 0;
      *puVar16 = 0;
      uVar18 = 0;
    }
    goto code_r0x00011cdbe494;
  }
  *puRam000000011cdbef50 = 0;
code_r0x00011cdbe494:
  *(uint1 *)(iRam000000011cdbef10 + 0xddc) = *(uint1 *)(iRam000000011cdbef10 + 0xddc) & 0xfe | uVar18 & 1;
  return;
}
