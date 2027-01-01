
int4 F_32A470(void)

{
  int2 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  int4 iVar5;
  int4 iVar6;
  xunknown8 xVar7;
  char cVar8;
  xunknown1 xVar9;
  uint1 uVar10;
  xunknown2 xVar11;
  int4 iVar12;
  xunknown4 xVar13;
  uint4 uVar14;
  uint4 uVar15;
  char *pcVar16;
  int8 iVar17;
  char *pcVar18;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 iVar19;
  int8 unaff_x21;
  int8 unaff_x23;
  int8 iVar20;
  int4 iStack000000000000006c;
  uint4 uStack0000000000000074;
  uint4 uStack000000000000007c;
  
  cVar8 = func_0x00011d1ced10();
  if (cVar8 != '\0') {
    if ((*(uint1 *)(unaff_x20 + 0x6fe) >> 5 & 1) == 0) {
      func_0x00011cd8d800();
      func_0x00011cda1aa0(0,1);
      iVar19 = iRam000000011cd61f80;
      func_0x00011cd89c10(0,*(uint1 *)(iRam000000011cd61f80 + 10) - 1);
      func_0x00011cd8a980(0,*(uint1 *)(iVar19 + 10) - 1);
      *(uint1 *)(unaff_x20 + 0x6fe) = *(uint1 *)(unaff_x20 + 0x6fe) | 0x20;
    }
    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xf68) + 5) = 3;
  }
  iVar20 = iRam000000011cd61fe8;
  pcVar16 = pcRam000000011cd61f78;
  iVar19 = iRam000000011cd61f70;
  cVar8 = **(char **)(unaff_x21 + 0xf58);
  if (cVar8 == '\x01') {
    iVar19 = *(int8 *)(unaff_x19 + 0xf68);
    uVar10 = *(uint1 *)(iVar19 + 0x8a);
    *(uint1 *)(iRam000000011cd61fe8 + 0xfe2) = uVar10;
    *(xunknown1 *)(iVar20 + 0xfe3) = 0;
    *(xunknown1 *)(iVar20 + 0xfe4) = *(xunknown1 *)(iRam000000011cd61fa8 + (uint8)uVar10 * 0x3cc + 0x10);
    *(xunknown1 *)(iVar20 + 0xfe5) = 0;
    xVar13 = *(xunknown4 *)(iVar19 + 0x90);
    *(char *)(iVar20 + 0xfe0) = (char)xVar13;
    *(char *)(iVar20 + 0xfe1) = (char)((uint4)xVar13 >> 8);
    xVar11 = func_0x00011d1e6760();
    *(xunknown2 *)(iVar19 + 0x708) = xVar11;
    *(uint1 *)(iRam000000011cd61f70 + 0xddc) = *(uint1 *)(iRam000000011cd61f70 + 0xddc) & 0xfe;
    uVar2 = *(uint2 *)(iRam000000011cd61f80 + 8);
    xVar13 = *(xunknown4 *)(iVar19 + 0x90);
    *(xunknown4 *)(iVar19 + 0x94) = xVar13;
    if ((uVar2 & 0xbfff) == 1) {
      func_0x00011cda1720();
      xVar13 = *(xunknown4 *)(iVar19 + 0x94);
    }
    xVar13 = func_0x00011cd9c7c0(xVar13);
    iVar19 = iRam000000011cd61f70;
    iVar20 = *(int8 *)(unaff_x19 + 0xf68);
    *(xunknown4 *)(iVar20 + 0x94) = xVar13;
    **(uint1 **)(iVar20 + 0x7c8) = **(uint1 **)(iVar20 + 0x7c8) | 8;
    if (*(int4 *)(iVar19 + 0x9ec) == 0) {
      cVar8 = func_0x00011cd5dce0();
      iVar12 = 4;
      if (cVar8 == '\x01') {
        *pxRam000000011cd61ff8 = 1;
        iStack000000000000006c = func_0x00011cda77d0();
        uVar14 = func_0x00011cd89bd0();
        iVar17 = iRam000000011cd61fb8;
        uStack0000000000000074 = (uint4)*(uint2 *)(iRam000000011cd61fb8 + 0x6296);
        uVar2 = *(uint2 *)(iRam000000011cd61fb8 + 0x6294);
        uStack000000000000007c = func_0x00011cd89bd0();
        uStack000000000000007c = uStack000000000000007c & 0xffff;
        uVar3 = *(uint2 *)(iVar17 + 0x6294);
        iVar5 = *(int4 *)(iVar20 + 0x94) - *(int4 *)(iVar20 + 0x38);
        iVar12 = -iVar5;
        if (-1 < iVar5) {
          iVar12 = iVar5;
        }
        uVar4 = *(uint2 *)(iVar20 + 10);
        uVar15 = func_0x00011cd89bd0();
        if ((int4)((uVar15 & 0xffff) * (uint4)uVar3) < (int4)(iVar12 + (uint4)uVar4)) {
          iVar5 = *(int4 *)(iVar20 + 0x94);
          uVar14 = uVar2 * uStack000000000000007c +
                   ((int4)((uVar14 & 0xffff) * iStack000000000000006c) / 10) * uStack0000000000000074;
          iVar6 = iVar5 - *(int4 *)(iVar20 + 0x38);
          iVar12 = -iVar6;
          if (-1 < iVar6) {
            iVar12 = iVar6;
          }
          if (0xffff < uVar14) {
            uVar14 = 0xffff;
          }
          if (((((int4)(iVar12 + (uint4)*(uint2 *)(iVar20 + 10)) <= (int4)uVar14) ||
               ((*(uint1 *)(iVar19 + 0xddc) >> 4 & 1) != 0)) ||
              (*(int4 *)(iRam000000011cd61fa8 + (uint8)*(uint1 *)(iVar20 + 0x8e) * 0x3cc + 8) != -0x800000)) ||
             (*(int2 *)(iVar17 + 0x6298) != 1)) {
            iVar19 = *(int8 *)(unaff_x19 + 0xf68);
            *(xunknown1 *)(iVar19 + 0x560) = 1;
            *(int4 *)(iVar19 + 0x57c) = iVar5;
            iVar12 = 0;
            goto code_r0x00011cd6095c;
          }
        }
        *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x560) = 6;
        iVar12 = 0;
      }
code_r0x00011cd6095c:
      if ((uint2)(*(int2 *)(iRam000000011cd61f80 + 8) + 0xdffcU) < 3 || *(int2 *)(iRam000000011cd61f80 + 8) == 0x2001)
      {
        *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x8e) = *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x8a);
      }
    }
    else {
      xVar11 = func_0x00011d1e6630();
      iVar17 = iRam000000011cd61fe8;
      *(char *)(iRam000000011cd61fe8 + 0xff0) = (char)xVar11;
      *(char *)(iVar17 + 0xff1) = (char)((uint2)xVar11 >> 8);
      cVar8 = func_0x00011cd58f80(*(xunknown4 *)(iVar19 + 0x9ec),*(xunknown1 *)(iVar19 + 0xd68));
      if (cVar8 == '\0') {
        *(uint1 *)(iVar20 + 0x6fd) = *(uint1 *)(iVar20 + 0x6fd) & 0xfd;
      }
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x9c) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x90);
      if (*(int4 *)(iRam000000011cd61f70 + 0xd38) == 1) {
        func_0x00011cda88c0(0);
      }
      pcVar16 = *(char **)(unaff_x19 + 0xf68);
      pcVar16[0x6fa] = pcVar16[0x6fa] | 0x60;
      cVar8 = *pcVar16;
      pcVar16[0x57b] = cVar8;
      pcVar16[0x8c] = pcVar16[0x8a];
      *(xunknown4 *)(pcVar16 + 0xa4) = *(xunknown4 *)(pcVar16 + 0x580);
      xVar13 = *(xunknown4 *)(pcVar16 + 0x94);
      *(xunknown4 *)(pcVar16 + 0x580) = xVar13;
      iVar19 = iRam000000011cd61fa8;
      uVar10 = *(uint1 *)(iRam000000011cd61f80 + 10);
      if (uVar10 != 0) {
        iVar12 = 0;
        iVar20 = 0;
        do {
          iVar20 = iVar19 + iVar20 * 0x3cc;
          iVar12 = (int4)(int2)((int2)iVar12 + 1);
          *(xunknown4 *)(iVar20 + 0xc) = *(xunknown4 *)(iVar20 + 8);
          iVar20 = (int8)iVar12;
        } while (iVar12 < (int4)(uint4)uVar10);
      }
      iVar20 = *(int8 *)(unaff_x19 + 0xf68);
      func_0x00011cd5be90(xVar13,*(xunknown4 *)(iVar20 + 0x598),(int8)cVar8,0);
      func_0x00011cda7010();
      iVar19 = iRam000000011cd61ff0;
      xVar9 = func_0x00011cd5d180(*(xunknown1 *)(iRam000000011cd61ff0 + 3),1);
      *(xunknown1 *)(iVar19 + 3) = xVar9;
      uVar14 = func_0x00011cda7060(0,*(xunknown1 *)(iVar20 + 0x8a),1,xRam000000011cd61fd0);
      iVar19 = iRam000000011cd61f70;
      *(uint1 *)(iRam000000011cd61f70 + 0x2ea8) =
           *(uint1 *)(iRam000000011cd61f70 + 0x2ea8) & 0x80 |
           *(uint1 *)(iRam000000011cd61f70 + 0x2ea8) & 0x3f | (uint1)((uVar14 & 1) << 6);
      uVar10 = *(uint1 *)(*(int8 *)(iVar20 + 0x7e8) + 1);
      *(uint1 *)(*(int8 *)(iVar20 + 0x7e8) + 1) = uVar10 & 0xc0 | uVar10 & 0x1f | (uint1)((uVar14 & 1) << 5);
      *(uint1 *)(iVar20 + 0x6fa) = *(uint1 *)(iVar20 + 0x6fa) & 0xfc;
      *(uint1 *)(iVar20 + 0x6fb) = *(uint1 *)(iVar20 + 0x6fb) & 0x7f;
      pcVar16 = pcRam000000011cd61f78;
      if ((*(uint1 *)(iVar20 + 0x6fd) >> 1 & 1) == 0) {
        uVar10 = *(uint1 *)(iVar20 + 8);
        if (uVar10 < *(uint1 *)(iRam000000011cd61fb8 + 0x584b)) {
code_r0x00011cd60ee8:
          *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8) = uVar10 + 1;
        }
code_r0x00011cd60ef4:
        *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x6fd) = *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x6fd) | 2;
      }
      else {
        if (*pcRam000000011cd61f78 == '\x05') {
          *(xunknown1 *)(iVar20 + 0x560) = 1;
          *(xunknown4 *)(iVar20 + 0x57c) = *(xunknown4 *)(iVar20 + 0x94);
          iVar12 = 8;
          if (**(char **)(unaff_x21 + 0xf58) != '\0') {
            pcVar16[3] = '\0';
            pcVar16[4] = '\0';
          }
          goto code_r0x00011cd6086c;
        }
        if (*(char *)(iVar19 + 0xd68) == '\x06') {
          uVar2 = *(uint2 *)(iRam000000011cd61f80 + 8) & 0xfff;
          if (uVar2 == 6) {
            if (((*(int2 *)(iVar19 + 0x2f00) == *(int2 *)(iRam000000011cd61f80 + 0x86)) &&
                (*(int2 *)(iRam000000011cd61f80 + 0x88) == *(int2 *)(iVar19 + 0x2f02))) &&
               (*(int4 *)(iVar19 + 0x2efc) == (int4)((uint8)*(xunknown8 *)(iRam000000011cd61f80 + 0x80) >> 0x10)))
            goto code_r0x00011cd615dc;
            goto code_r0x00011cd60b74;
          }
          if (((uVar2 == 4) && (*(char *)(iVar19 + 0x2780) != '\0')) &&
             ((*(int4 *)(iVar19 + 0x2690) != (int4)((uint8)*(xunknown8 *)(iRam000000011cd61f80 + 0x80) >> 0x10) ||
              (*(int2 *)(iRam000000011cd61f80 + 0x86) != *(int2 *)(iVar19 + 0x2694))))) goto code_r0x00011cd60b74;
code_r0x00011cd615dc:
          if (pcRam000000011cd61f78[0x33] != '\x01') {
            if (pcRam000000011cd61f78[0x34] != '\x01') {
              if (pcRam000000011cd61f78[0x35] != '\x01') {
                pcRam000000011cd61f78[5] = '\0';
                pcVar16[0xd] = '\0';
                pcVar16[0x20] = '\0';
                pcVar16[0x21] = '\0';
                pcVar16[0x22] = '\0';
                pcVar16[0x23] = '\0';
                pcVar16[0x24] = '\0';
                pcVar16[0x25] = '\0';
                pcVar16[0x26] = '\0';
                pcVar16[0x27] = '\0';
                pcVar16[0x28] = '\0';
                pcVar16[0x29] = '\0';
                pcVar16[0x2a] = '\0';
                pcVar16[0x2b] = '\0';
                pcVar16[0x2c] = '\0';
                pcVar16[0x2d] = '\0';
                pcVar16[0x2e] = '\0';
                pcVar16[0x2f] = '\0';
                pcVar16[0x10] = '\0';
                pcVar16[0x11] = '\0';
                pcVar16[0x12] = '\0';
                pcVar16[0x13] = '\0';
                pcVar16[0x14] = '\0';
                pcVar16[0x15] = '\0';
                pcVar16[0x16] = '\0';
                pcVar16[0x17] = '\0';
                pcVar16[0x18] = '\0';
                pcVar16[0x19] = '\0';
                pcVar16[0x1a] = '\0';
                pcVar16[0x1b] = '\0';
                *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x57a) = 1;
                iVar19 = iRam000000011cd61fe8;
                *(xunknown1 *)(iRam000000011cd61fe8 + 0xf3e) = 0;
                *(xunknown1 *)(iVar19 + 0xf3f) = 0;
                *(xunknown1 *)(iVar19 + 0xf3c) = 0;
                *(xunknown1 *)(iVar19 + 0xf3d) = 0;
                iVar12 = 4;
                goto code_r0x00011cd6098c;
              }
              goto code_r0x00011cd60b90;
            }
            goto code_r0x00011cd61238;
          }
          if (*(uint1 *)(iRam000000011cd61fb8 + 0x584b) <= *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8))
          goto code_r0x00011cd60ef4;
code_r0x00011cd60bec:
          cVar8 = func_0x00011cd5b370();
          if ((cVar8 != '\0') &&
             (*(uint2 *)(iRam000000011cd61fb8 + 0x5aae) <= *(uint2 *)(iRam000000011cd61f70 + 0xba0))) {
            uVar10 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8);
            goto code_r0x00011cd60ee8;
          }
          goto code_r0x00011cd60ef4;
        }
code_r0x00011cd60b74:
        if ((pcRam000000011cd61f78[0x33] == '\x01') || (pcRam000000011cd61f78[0x34] == '\x01')) {
code_r0x00011cd61238:
          if (*(uint1 *)(iRam000000011cd61fb8 + 0x584b) <= *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8))
          goto code_r0x00011cd60ef4;
          goto code_r0x00011cd60bec;
        }
code_r0x00011cd60b90:
        if (pcRam000000011cd61f78[0x35] == '\x01') goto code_r0x00011cd61238;
        cVar8 = func_0x00011cd5b370();
        if ((cVar8 != '\0') && (*(uint2 *)(iRam000000011cd61fb8 + 0x5aae) <= *(uint2 *)(iRam000000011cd61f70 + 0xba0))
           ) {
          uVar10 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8);
          if (uVar10 < *(uint1 *)(iRam000000011cd61fb8 + 0x584b)) {
            if ((*(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x6fd) >> 1 & 1) != 0) goto code_r0x00011cd60bec;
            goto code_r0x00011cd60ee8;
          }
          goto code_r0x00011cd60ef4;
        }
        uVar10 = *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8);
        if ((uVar10 != 0) &&
           ((1 < uVar10 || (*(uint2 *)(iRam000000011cd61f70 + 0xba0) < *(uint2 *)(iRam000000011cd61fb8 + 0x5ab0))))) {
          *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 8) = uVar10 - 1;
        }
      }
      iVar19 = *(int8 *)(unaff_x19 + 0xf68);
      *(xunknown1 *)(iVar19 + 0xa8) = 0;
      func_0x00011cd9cb70();
      uVar10 = func_0x00011cd89ab0();
      *(uint1 *)(iRam000000011cd61f70 + 0xddc) =
           *(uint1 *)(iRam000000011cd61f70 + 0xddc) & 0xe0 |
           *(uint1 *)(iRam000000011cd61f70 + 0xddc) & 0xf | (uVar10 & 1) << 4;
      *(uint1 *)(iVar19 + 0x6f8) = *(uint1 *)(iVar19 + 0x6f8) & 0xbf;
      if (((pcRam000000011cd61f78[0x33] == '\x01') || (pcRam000000011cd61f78[0x34] == '\x01')) ||
         (pcRam000000011cd61f78[0x35] == '\x01')) {
        func_0x00011cda6e90(4);
      }
      else {
        func_0x00011cda6e90(6);
      }
      iVar19 = *(int8 *)(unaff_x19 + 0xf68);
      *(uint1 *)(iVar19 + 0x6fe) = *(uint1 *)(iVar19 + 0x6fe) & 0xdf;
      *(xunknown4 *)(iVar19 + 0x57c) = *(xunknown4 *)(iVar19 + 0x2c);
      cVar8 = *(char *)(iRam000000011cd61f70 + 0xaa0);
      if (cVar8 != '\x02') {
        cVar8 = '\x01';
      }
      *(char *)(iVar19 + 0x560) = cVar8;
      cVar8 = func_0x00011cdaf430();
      if ((cVar8 == '\0') || (cVar8 = func_0x00011cdc0020(4), cVar8 == '\0')) {
        iVar12 = 3;
      }
      else {
        func_0x00011cdc0130(0);
        *(uint1 *)(iVar19 + 0x706) = *(uint1 *)(iVar19 + 0x706) & 0xdd;
        iVar12 = 3;
      }
    }
code_r0x00011cd6098c:
    iVar19 = *(int8 *)(unaff_x19 + 0xf68);
    if ((((**(uint1 **)(iVar19 + 0x738) >> 6 & 1) != 0) && (*pcRam000000011cd61f78 == '\x02')) &&
       ((*(uint1 *)(iVar19 + 0x6fd) >> 4 & 1) != 0)) {
      *(uint1 *)(iVar19 + 0x6fd) = *(uint1 *)(iVar19 + 0x6fd) & 0xbf | 0x80;
    }
    pcVar16 = pcRam000000011cd61f78;
    if (**(char **)(unaff_x21 + 0xf58) != '\0') {
      pcRam000000011cd61f78[3] = '\0';
      pcVar16[4] = '\0';
    }
    if (iVar12 != 3) goto code_r0x00011cd6086c;
    goto code_r0x00011cd604b4;
  }
  if (cVar8 == '\0') {
    if ((((*(int2 *)(*(int8 *)(unaff_x19 + 0xf68) + 6) == 0) || (pcRam000000011cd61f78[0x48] != '\0')) ||
        (*(int2 *)(iRam000000011cd61f80 + 8) != 0x2001)) || (*(int4 *)(iRam000000011cd61f70 + 0x9ec) != 0))
    goto code_r0x00011cd604b4;
    iVar12 = func_0x00011cd8d770(*(xunknown1 *)(iRam000000011cd61f70 + 0x2780));
    cVar8 = func_0x00011cd7bdb0();
    if (((cVar8 != '\0') && (iVar12 - 1U < 2)) &&
       (cVar8 = func_0x00011cdcbce0(*(xunknown4 *)(iVar19 + 0x2ea0)), cVar8 != '\0')) {
      pcVar16[0x48] = '\x01';
      pcVar16[0x4a] = -1;
      pcVar16[0x4b] = -1;
      pcVar16[0x49] = '\0';
      xVar7 = xRam000000011cd61fe0;
      *(int4 *)(pcVar16 + 0x44) = iVar12;
      func_0x00011cd9cb00(xVar7);
      iVar19 = iRam000000011cd61fa8;
      func_0x00011cd9cb00(iRam000000011cd61fa8 + (uint8)(uint1)pcVar16[0x49] * 0x3cc + 0xe8);
      func_0x00011cd9cb00(iVar19 + (uint8)(uint1)pcVar16[0x49] * 0x3cc + 0x1b0);
      func_0x00011cd8e0d0(4);
      func_0x00011cd8d800();
      func_0x00011cda1aa0(0,1);
      func_0x00011cd89c10(pcVar16[0x49],pcVar16[0x49]);
      func_0x00011cd8a980(pcVar16[0x49],pcVar16[0x49]);
      *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x6fe) = *(uint1 *)(*(int8 *)(unaff_x19 + 0xf68) + 0x6fe) | 0x20;
    }
  }
  else {
    if (cVar8 == '\x02') {
      iVar19 = *(int8 *)(unaff_x19 + 0xf68);
      **(uint1 **)(iVar19 + 0x7c8) = **(uint1 **)(iVar19 + 0x7c8) | 4;
      *(xunknown4 *)(iVar19 + 0x94) = *(xunknown4 *)(iVar19 + 0x554);
      iVar19 = iRam000000011cd61f70;
      *(uint1 *)(iRam000000011cd61f70 + 0xddc) = *(uint1 *)(iRam000000011cd61f70 + 0xddc) | 1;
      if (*(int4 *)(iVar19 + 0xd38) == 1) {
        func_0x00011cd5a880();
      }
      pcVar16 = pcRam000000011cd61f78;
      pcRam000000011cd61f78[5] = '\0';
      pcVar16[0xd] = '\0';
      pcVar16[0x20] = '\0';
      pcVar16[0x21] = '\0';
      pcVar16[0x22] = '\0';
      pcVar16[0x23] = '\0';
      pcVar16[0x24] = '\0';
      pcVar16[0x25] = '\0';
      pcVar16[0x26] = '\0';
      pcVar16[0x27] = '\0';
      pcVar16[0x28] = '\0';
      pcVar16[0x29] = '\0';
      pcVar16[0x2a] = '\0';
      pcVar16[0x2b] = '\0';
      pcVar16[0x2c] = '\0';
      pcVar16[0x2d] = '\0';
      pcVar16[0x2e] = '\0';
      pcVar16[0x2f] = '\0';
      iVar17 = *(int8 *)(unaff_x19 + 0xf68);
      *(xunknown1 *)(iVar17 + 0x57a) = 1;
      iVar20 = iRam000000011cd61fe8;
      iVar19 = iRam000000011cd61f80;
      pcVar18 = *(char **)(unaff_x21 + 0xf58);
      pcVar16[0x10] = '\0';
      pcVar16[0x11] = '\0';
      pcVar16[0x12] = '\0';
      pcVar16[0x13] = '\0';
      pcVar16[0x14] = '\0';
      pcVar16[0x15] = '\0';
      pcVar16[0x16] = '\0';
      pcVar16[0x17] = '\0';
      pcVar16[0x18] = '\0';
      pcVar16[0x19] = '\0';
      pcVar16[0x1a] = '\0';
      pcVar16[0x1b] = '\0';
      *(xunknown1 *)(iVar20 + 0xf3e) = 0;
      *(xunknown1 *)(iVar20 + 0xf3f) = 0;
      *(xunknown1 *)(iVar20 + 0xf3c) = 0;
      *(xunknown1 *)(iVar20 + 0xf3d) = 0;
      iVar1 = *(int2 *)(iVar19 + 8);
      cVar8 = *pcVar18;
      if (iVar1 == 0x2001) {
        *(char *)(iVar17 + 0x8e) = (*(char *)(iVar19 + 10) == '5') + '\b';
        pcVar16 = pcRam000000011cd61f78;
joined_r0x00011cd60a0c:
        pcRam000000011cd61f78 = pcVar16;
        if (cVar8 != '\0') {
code_r0x00011cd60860:
          pcVar16[3] = '\0';
          pcVar16[4] = '\0';
        }
      }
      else {
        if (iVar1 != 0x2004) {
          if (iVar1 == 0x2006) {
            *(xunknown1 *)(iVar17 + 0x8e) = 0;
            pcVar16 = pcRam000000011cd61f78;
          }
          else {
            pcVar16 = pcRam000000011cd61f78;
            if (iVar1 == 0x2005) {
              *(xunknown1 *)(iVar17 + 0x8e) = 0;
              pcVar16 = pcRam000000011cd61f78;
            }
          }
          goto joined_r0x00011cd60a0c;
        }
        *(xunknown1 *)(iVar17 + 0x8e) = 0;
        if (cVar8 != '\0') goto code_r0x00011cd60860;
      }
      iVar12 = 4;
code_r0x00011cd6086c:
      *pxRam000000011cd62000 = 0;
      **(xunknown1 **)(unaff_x23 + 0xf60) = 0;
      return iVar12;
    }
    if (cVar8 != '\x03') {
      pcRam000000011cd61f78[3] = '\0';
      pcVar16[4] = '\0';
      goto code_r0x00011cd604b4;
    }
    iVar19 = *(int8 *)(unaff_x19 + 0xf68);
    **(uint1 **)(iVar19 + 0x7c8) = **(uint1 **)(iVar19 + 0x7c8) | 2;
    func_0x00011cd9cb70();
    func_0x00011cda6e90(4);
    *(uint1 *)(iVar19 + 0x6fe) = *(uint1 *)(iVar19 + 0x6fe) & 0xdf;
    if (*(char *)(iRam000000011cd61f70 + 0xaa0) == '\x02') {
      *(xunknown1 *)(iVar19 + 0x560) = 2;
      *(xunknown4 *)(iVar19 + 0x57c) = *(xunknown4 *)(iVar19 + 0x2c);
    }
    else if ((((**(uint1 **)(iVar19 + 0x7a8) >> 5 & 1) == 0) || (-1 < *(int2 *)(iVar19 + 0x7e))) ||
            ((*pcRam000000011cd61f78 != '\x02' || ((*(uint8 *)(iVar19 + 0x6f8) & 0x100000020000) != 0x100000000000))))
    {
      iVar19 = *(int8 *)(unaff_x19 + 0xf68);
      *(uint1 *)(iVar19 + 0x6fb) = *(uint1 *)(iVar19 + 0x6fb) & 0x7f;
      *(xunknown4 *)(iVar19 + 0x57c) = *(xunknown4 *)(iVar19 + 0x2c);
      *(xunknown1 *)(iVar19 + 0x560) = 1;
    }
    else {
      *(uint1 *)(iVar19 + 0x6fb) = *(uint1 *)(iVar19 + 0x6fb) | 0x80;
      *(xunknown1 *)(iVar19 + 0x560) = 2;
      *(xunknown4 *)(iVar19 + 0x57c) = *(xunknown4 *)(iVar19 + 0x30);
    }
  }
  pcVar16 = pcRam000000011cd61f78;
  if (**(char **)(unaff_x21 + 0xf58) != '\0') {
    pcRam000000011cd61f78[3] = '\0';
    pcVar16[4] = '\0';
  }
code_r0x00011cd604b4:
  **(xunknown1 **)(unaff_x23 + 0xf60) = 0;
  return 3;
}
