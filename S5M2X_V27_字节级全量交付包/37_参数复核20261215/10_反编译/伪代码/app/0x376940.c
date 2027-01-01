
void F_376940(void)

{
  int4 *piVar1;
  int4 iVar2;
  xunknown4 xVar3;
  int4 iVar4;
  char cVar5;
  uint1 uVar6;
  uint1 uVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  xunknown2 *pxVar11;
  uint2 *puVar12;
  bool bVar13;
  char cVar14;
  char cVar15;
  xunknown1 xVar16;
  uint1 uVar17;
  xunknown2 xVar18;
  int2 iVar19;
  uint2 uVar20;
  uint4 uVar21;
  int4 iVar22;
  xunknown4 xVar23;
  uint4 uVar24;
  xunknown8 xVar25;
  int8 iVar26;
  int8 iVar27;
  xunknown1 *pxVar28;
  uint1 *puVar29;
  xunknown4 *pxVar30;
  int4 iVar31;
  uint8 uVar32;
  uint4 uVar33;
  xunknown8 xVar34;
  
  *pxRam000000011cdaf240 = 0;
  *pxRam000000011cdaf248 = 0;
  *pxRam000000011cdaf250 = 0xffff;
  pcRam000000011cdaf258[0x560] = '\0';
  if (*piRam000000011cdaf260 != -1) {
    *piRam000000011cdaf260 = *piRam000000011cdaf260 + 1;
  }
  xVar25 = xRam000000011cdaf270;
  pcVar8 = pcRam000000011cdaf268;
  if (pcRam000000011cdaf268[0xb92] != '\x01') {
    pcRam000000011cdaf268[0xddc] = pcRam000000011cdaf268[0xddc] | 2;
    pcVar9 = pcRam000000011cdaf258;
    pcRam000000011cdaf258[0x5c1] = '\0';
    pcVar8[0xd40] = '\0';
    pcVar8[0xd41] = '\0';
    pcVar8[0xd42] = '\0';
    pcVar8[0xd43] = '\0';
    func_0x00011cdc7580();
    puVar29 = puRam000000011cdaf380;
    *puRam000000011cdaf388 = puRam000000011cdaf380[0xcc];
    *puRam000000011cdaf390 = puVar29[0x1d4];
    *puRam000000011cdaf398 = puVar29[0x1d7];
    *puRam000000011cdaf3a0 = puVar29[0x10a];
    *pcRam000000011cdaf2e8 = '\0';
    pcVar9[0x6fd] = pcVar9[0x6fd] & 0xeeU | 0x80;
    if (-1 < pcVar8[0x2f4c]) {
      pcVar8[0xddc] = pcVar8[0xddc] & 0xbf;
    }
    pcVar8 = pcRam000000011cdaf258;
    func_0x00011cd4e4c0(7,pcRam000000011cdaf258 + 0x70c);
    pcRam000000011cdaf268[0xd68] = '\x03';
    *pxRam000000011cdaf3e0 = 0xff;
    *piRam000000011cdaf278 = 0;
    pcVar8[0x706] = pcVar8[0x706] & 0xfe;
    pcVar8[0x6f0] = '\x01';
    pcVar8[0x6f1] = '\0';
    pcVar8[0x6f2] = '\0';
    pcVar8[0x6f3] = '\0';
    pcVar8[0x6f4] = '\x01';
    pcVar8[0x6f5] = '\0';
    pcVar8[0x6f6] = '\0';
    pcVar8[0x6f7] = '\0';
    func_0x00011cdc0130(0);
    goto code_r0x00011cdacaac;
  }
  cVar14 = func_0x00011d271e50(xRam000000011cdaf270);
  if ((((cVar14 != '\0') && (uVar21 = func_0x00011d272ca0(xVar25), 0x78 < uVar21)) && (*(int4 *)(pcVar8 + 0xd40) == 0)
      ) && (*(int4 *)(pcVar8 + 0xd3c) == 0)) {
    func_0x00011cd897e0();
    *pxRam000000011cdaf240 = 1;
    goto code_r0x00011cdacaac;
  }
  pcVar9 = pcRam000000011cdaf268;
  pcVar8 = pcRam000000011cdaf258;
  iVar22 = *piRam000000011cdaf278;
  uVar21 = *(uint4 *)(pcRam000000011cdaf268 + 0xd38);
  if (uVar21 == 0) {
    if ((*(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 0 || *(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 3) &&
       (pcRam000000011cdaf258[0x706] = pcRam000000011cdaf258[0x706] & 0xcd, *(int4 *)(pcVar8 + 0x6f0) == 1)) {
      cVar14 = func_0x00011cdc0000();
      if ((cVar14 == '\0') || (*pcRam000000011cdaf280 == '\0')) {
        uVar21 = *(uint4 *)(pcRam000000011cdaf268 + 0xd38);
      }
      else {
        func_0x00011cdc0130(0);
        uVar21 = *(uint4 *)(pcVar9 + 0xd38);
      }
      goto code_r0x00011cdacc0c;
    }
code_r0x00011cdacea4:
    pcRam000000011cdaf258[0x706] = pcRam000000011cdaf258[0x706] & 0xfb;
  }
  else {
code_r0x00011cdacc0c:
    if (uVar21 < 2) goto code_r0x00011cdacea4;
  }
  if (((*(int4 *)(pcRam000000011cdaf268 + 0x14f8) == 0x101) &&
      ((uint2)(*(int2 *)(pcRam000000011cdaf268 + 0xba4) + 0xbff8U) < 3)) &&
     (*(uint2 *)(pcRam000000011cdaf268 + 0x15a0) < 0x10b)) {
code_r0x00011cdacca4:
    bVar13 = false;
  }
  else {
    if (pcRam000000011cdaf268[0xaa0] == '\b') {
      iVar19 = *(int2 *)(pcRam000000011cdaf268 + 0x1488);
    }
    else {
      iVar19 = func_0x00011d1e6760();
    }
    piVar1 = piRam000000011cdaf290;
    iVar31 = *(int4 *)(pcRam000000011cdaf258 + 0x6ec);
    if (*piRam000000011cdaf288 == iVar19) {
      uVar21 = iVar31 - *piRam000000011cdaf290;
      *puRam000000011cdaf298 = uVar21;
      if (199 < uVar21) goto code_r0x00011cdacca4;
    }
    else {
      *piRam000000011cdaf288 = iVar19;
      *piVar1 = iVar31;
    }
    cVar14 = func_0x00011d1d12f0();
    if ((((cVar14 != '\0') || (pcRam000000011cdaf268[0xaa0] != '\x05')) ||
        (cVar14 = func_0x00011cd6fe40(), cVar14 != '\0')) ||
       ((cVar14 = func_0x00011cd5d600(), cVar14 != '\x02' && (cVar14 = func_0x00011cd5d600(), cVar14 != '\t'))))
    goto code_r0x00011cdacca4;
    bVar13 = *(int4 *)(pcRam000000011cdaf268 + 0x9ec) == 0;
  }
  if ((pcRam000000011cdaf258[0x706] & 1U) == 0) {
    pcRam000000011cdaf258[0x706] = pcRam000000011cdaf258[0x706] & 0xf7;
  }
  cVar14 = F_3746C0();
  if (((cVar14 != '\0') || (cVar14 = func_0x00011cdac8f0(), pcVar8 = pcRam000000011cdaf258, cVar14 != '\0')) ||
     (((bVar13 || (((uint1)pcRam000000011cdaf258[0x706] >> 1 & 1) != 0)) ||
      ((((cVar14 = F_34D870(), cVar14 == '\0' && (1 < *(int4 *)(pcRam000000011cdaf268 + 0xd64) - 5U)) &&
        (((uint1)pcVar8[0x706] >> 2 & 1) == 0)) ||
       ((cVar14 = func_0x00011cdc0000(), cVar14 != '\0' && (((uint1)pcRam000000011cdaf258[0x706] >> 2 & 1) == 0)))))))
     ) {
    pcVar8 = pcRam000000011cdaf258;
    pcVar8[0x6f0] = '\x01';
    pcVar8[0x6f1] = '\0';
    pcVar8[0x6f2] = '\0';
    pcVar8[0x6f3] = '\0';
  }
  else {
    pcVar8 = pcRam000000011cdaf258;
    pcVar8[0x6f0] = '\x02';
    pcVar8[0x6f1] = '\0';
    pcVar8[0x6f2] = '\0';
    pcVar8[0x6f3] = '\0';
  }
  if ((**(uint1 **)(pcRam000000011cdaf258 + 0x818) & 1) != 0) {
    pcVar8 = pcRam000000011cdaf258;
    pcVar8[0x6f0] = '\x01';
    pcVar8[0x6f1] = '\0';
    pcVar8[0x6f2] = '\0';
    pcVar8[0x6f3] = '\0';
  }
  pcVar8 = pcRam000000011cdaf258;
  if (iVar22 != 0) {
    iVar31 = *(int4 *)(pcRam000000011cdaf258 + 0x6f0);
    if (!bVar13 && iVar22 != iVar31) {
      uVar17 = pcRam000000011cdaf258[0x706];
      pcRam000000011cdaf258[0x706] = uVar17 | 1;
      if (*pcRam000000011cdaf2a0 != '\0') {
        pcVar8[0x706] = uVar17 | 9;
      }
    }
    if (iVar22 != iVar31) {
      *pxRam000000011cdaf2a8 = 0;
      *pxRam000000011cdaf2b0 = 0;
      *pxRam000000011cdaf2b8 = 0;
      *pxRam000000011cdaf2c0 = 0;
      *(xunknown1 *)(iRam000000011cdaf2c8 + 3) = 0;
      cVar14 = F_374BD0();
      if (cVar14 != '\0') {
        func_0x00011cd757f0();
      }
      if (pcRam000000011cdaf268[0x2f22] == '\x02') {
        pcRam000000011cdaf268[0x2ea9] = pcRam000000011cdaf268[0x2ea9] | 1;
      }
      if (*(int4 *)(pcRam000000011cdaf258 + 0x6f0) == 2) {
        pcRam000000011cdaf258[0x707] = pcRam000000011cdaf258[0x707] & 0x7f;
      }
      pcVar8 = pcRam000000011cdaf258;
      pcVar8[0x708] = -1;
      pcVar8[0x709] = -1;
    }
  }
  if ((bVar13) || (cVar14 = func_0x00011cdc0000(), cVar14 != '\0')) {
    uVar17 = 1;
  }
  else {
    uVar17 = (uint1)pcRam000000011cdaf258[0x706] >> 1 & 1;
  }
  pcVar8 = pcRam000000011cdaf258;
  if (*puRam000000011cdaf2d0 != uVar17) {
    pcVar8[0x798] = '\0';
    pcVar8[0x799] = '\0';
    *(xunknown8 *)(pcVar8 + 0x790) = *(xunknown8 *)(pcRam000000011cdaf268 + 0x2f70);
    func_0x00011cd50f20();
    func_0x00011cd5b650();
  }
  *pcRam000000011cdaf2a0 = bVar13;
  xVar25 = xRam000000011cdaf270;
  cVar14 = func_0x00011d272180(xRam000000011cdaf270);
  *pcRam000000011cdaf280 = cVar14;
  *puRam000000011cdaf2d0 = uVar17;
  pcVar8 = pcRam000000011cdaf258;
  if (pcRam000000011cdaf268[0xaa0] == '\b') {
    iVar22 = *(int4 *)(pcRam000000011cdaf258 + 0x6f0);
    if ((*piRam000000011cdaf278 != 1) && (iVar22 == 1)) {
      if ((*(int4 *)(pcRam000000011cdaf268 + 0x9ec) == 1) || (cVar14 = func_0x00011d272180(xVar25), cVar14 != '\0')) {
        F_33ABB0();
        goto code_r0x00011cdace10;
      }
      iVar22 = *(int4 *)(pcVar8 + 0x6f0);
    }
  }
  else {
code_r0x00011cdace10:
    iVar22 = *(int4 *)(pcRam000000011cdaf258 + 0x6f0);
  }
  *piRam000000011cdaf278 = iVar22;
  pcVar8 = pcRam000000011cdaf258;
  if ((*(int4 *)(pcRam000000011cdaf268 + 0xd38) == 0) &&
     (*(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 0 || *(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 3)) {
    pcVar8[0x708] = -1;
    pcVar8[0x709] = -1;
    pcVar8[0x70a] = '\0';
  }
  iVar26 = iRam000000011cdaf2e0;
  if (*(char *)(iRam000000011cdaf2d8 + 0x104) != '\0') {
    func_0x00011cd897e0();
    goto code_r0x00011cdacaac;
  }
  iVar22 = func_0x00011d272ca0(iRam000000011cdaf2e0);
  if ((iVar22 != 0x1e0) && (iVar22 = func_0x00011d272ca0(iVar26 + 0x50), iVar22 == 0x1e0)) {
    func_0x00011cd897e0();
    *pxRam000000011cdaf248 = 1;
    goto code_r0x00011cdacaac;
  }
  if (((*(char *)(iRam000000011cdaf2d8 + 0x106) != '\0') && (*pcRam000000011cdaf2e8 == '\x02')) &&
     (uVar21 = func_0x00011d272ca0(xRam000000011cdaf270), uVar21 < 0x3d)) {
    func_0x00011cdc9fd0();
    iVar26 = iRam000000011cdaf2f0;
    xVar16 = func_0x00011cdcb020(iRam000000011cdaf2f0,iRam000000011cdaf2f0 + 2);
    *(xunknown1 *)(iVar26 + 4) = xVar16;
  }
  pcVar8 = pcRam000000011cdaf258;
  pcRam000000011cdaf258[0x6fc] = pcRam000000011cdaf258[0x6fc] & 0xf7;
  pcVar8[0x6fd] = pcVar8[0x6fd] & 0xdf;
  pcVar9 = pcRam000000011cdaf268;
  pcRam000000011cdaf268[0xde2] = pcRam000000011cdaf268[0xde2] & 0xfc;
  iVar22 = *(int4 *)(pcVar9 + 0xb94) - *(int4 *)(pcVar8 + 0x38);
  if (pcVar9[0xaa0] == '\b') {
    iVar31 = *(int4 *)(pcVar9 + 0xc78);
    *(int4 *)(pcVar8 + 0x80) = iVar22;
    *(xunknown4 *)(pcVar8 + 0x774) = *(xunknown4 *)(pcVar8 + 0x770);
    *(xunknown4 *)(pcVar8 + 0x77c) = *(xunknown4 *)(pcVar8 + 0x778);
    *(int4 *)(pcVar8 + 0x770) = *(int4 *)(pcVar9 + 0xc74) + iVar31;
    xVar23 = func_0x00011cd838b0(0);
    *(xunknown4 *)(pcVar8 + 0x38) = xVar23;
    if (pcVar9[0xaa0] != '\b') goto code_r0x00011cdacf68;
    xVar18 = *(xunknown2 *)(pcVar9 + 0x1488);
  }
  else {
    *(int4 *)(pcVar8 + 0x38) = *(int4 *)(pcVar9 + 0xb94);
    *(int4 *)(pcVar8 + 0x80) = iVar22;
code_r0x00011cdacf68:
    xVar18 = func_0x00011d1e6760();
  }
  pcVar8 = pcRam000000011cdaf258;
  *(xunknown2 *)(pcRam000000011cdaf258 + 0x48) = xVar18;
  xVar18 = func_0x00011d1e6760();
  *(xunknown2 *)(pcVar8 + 0x4a) = xVar18;
  pcVar9 = pcRam000000011cdaf268;
  if (pcRam000000011cdaf268[0x2f32] == '\x01') {
    cVar14 = pcRam000000011cdaf268[0xaa0];
    if (cVar14 == '\b') {
      if ((pcVar8[0x784] == '\0') && (pcVar8[5] != '\x03')) {
        cVar14 = F_374BD0();
        if (cVar14 == '\0') goto code_r0x00011cdacfc0;
        cVar14 = pcVar9[0xaa0];
        goto code_r0x00011cdad700;
      }
    }
    else {
code_r0x00011cdad700:
      if ((cVar14 == '\x01') && (pcRam000000011cdaf258[0x86] != '\0')) goto code_r0x00011cdacfc0;
    }
    iVar26 = iRam000000011cdaf300;
    pxVar30 = (xunknown4 *)*pxRam000000011cdaf2f8;
    uVar32 = (uint8)(uint1)pcRam000000011cdaf258[0x8e];
    xVar23 = pxVar30[uVar32 * 5];
    *(char *)(iRam000000011cdaf300 + 0xfc0) = (char)xVar23;
    *(char *)(iVar26 + 0xfc1) = (char)((uint4)xVar23 >> 8);
    xVar23 = pxVar30[uVar32 * 5 + 1];
    *(char *)(iVar26 + 0xfc2) = (char)xVar23;
    *(char *)(iVar26 + 0xfc3) = (char)((uint4)xVar23 >> 8);
    xVar23 = pxVar30[uVar32 * 5 + 2];
    *(char *)(iVar26 + 0xfc4) = (char)xVar23;
    *(char *)(iVar26 + 0xfc5) = (char)((uint4)xVar23 >> 8);
    cVar14 = *(char *)(iRam000000011cdaf2d8 + 0x105);
    if (cVar14 != '\0') {
      iVar26 = iRam000000011cdaf310 + 0x3ea;
      pxVar28 = pxRam000000011cdaf308;
      do {
        *(xunknown4 *)(pxVar28 + 6) = *pxVar30;
        *(xunknown4 *)(pxVar28 + 0xce) = pxVar30[1];
        *(xunknown4 *)(pxVar28 + 0x196) = pxVar30[2];
        if (pxVar30[4] == 1) {
          *pxVar28 = 0;
        }
        else {
          *pxVar28 = 1;
          *(xunknown2 *)(pxVar28 + 0x372) = *(xunknown2 *)(pxVar30 + 3);
        }
        pxVar30 = pxVar30 + 5;
        pxVar28 = pxVar28 + 0x3cc;
      } while ((xunknown1 *)(iVar26 + (uint8)(uint1)(cVar14 - 1) * 0x3cc) != pxVar28);
    }
    pcVar8 = pcRam000000011cdaf258;
    pcRam000000011cdaf258[0x7d] = pcRam000000011cdaf258[0x7c];
    *(xunknown2 *)(pcVar8 + 0x50) = *(xunknown2 *)(pcVar8 + 0x4e);
    *(xunknown2 *)(pcVar8 + 0x4e) = *(xunknown2 *)(pcVar8 + 0x4c);
    pcVar9 = pcRam000000011cdaf268;
    cVar14 = pcRam000000011cdaf268[0xaa0];
    *(int2 *)(pcVar8 + 0x4c) = (int2)*puRam000000011cdaf318;
    *(xunknown8 *)(pcVar8 + 0x40) = *(xunknown8 *)(pcVar8 + 0x3c);
    if (cVar14 == '\b') {
      xVar23 = func_0x00011cd838b0(1);
      cVar14 = pcVar9[0xaa0];
      *(xunknown4 *)(pcVar8 + 0x3c) = xVar23;
    }
    else {
      *(xunknown4 *)(pcVar8 + 0x3c) = *pxRam000000011cdaf320;
    }
    pcVar8 = pcRam000000011cdaf258;
    pcRam000000011cdaf258[0x7c] = *pcRam000000011cdaf328;
    *(xunknown2 *)(pcVar8 + 0x78) = *(xunknown2 *)(pcVar8 + 0x7a);
    pcVar9 = pcRam000000011cdaf268;
    xVar25 = *(xunknown8 *)(pcRam000000011cdaf268 + 0xaa4);
    *(xunknown8 *)(pcVar8 + 0x54) = *(xunknown8 *)(pcVar8 + 100);
    *(xunknown8 *)(pcVar8 + 100) = xVar25;
    xVar25 = NEON_smin(CONCAT44(*(xunknown4 *)(pcVar9 + 0xaa4),*(xunknown4 *)(pcVar9 + 0xaa4)),xVar25,4);
    *(xunknown8 *)(pcVar8 + 0x5c) = *(xunknown8 *)(pcVar8 + 0x6c);
    xVar34 = *(xunknown8 *)(pcVar9 + 0xaac);
    xVar25 = NEON_smin(xVar25,xVar34,4);
    xVar25 = NEON_sminp(xVar25,xVar25,4);
    *(int4 *)(pcVar8 + 0x74) = (int4)xVar25;
    cVar5 = *pcRam000000011cdaf330;
    *(xunknown8 *)(pcVar8 + 0x6c) = xVar34;
    if (cVar14 == '\b') {
      if (cVar5 == '\0') {
        cVar14 = func_0x00011d1cd560();
        if (cVar14 != '\0') {
          if (*pcRam000000011cdaf338 == '\0') {
            if (*pcRam000000011cdaf340 == '\0') goto code_r0x00011cdad9d8;
            goto code_r0x00011cdae35c;
          }
          goto code_r0x00011cdae8a0;
        }
        if ((pcVar9[0xaa0] == '\b') && (cVar14 = func_0x00011cd89720(), cVar14 == '\0')) {
          if ((*pcRam000000011cdaf338 != '\0') || (*pcRam000000011cdaf340 != '\0')) {
code_r0x00011cdaecb8:
            if (3 < *piRam000000011cdaf348 - 1U) {
              cVar14 = *pcRam000000011cdaf350;
              if (cVar14 == '\x02') {
                if (*pcRam000000011cdaf358 == '\x01') {
code_r0x00011cdae35c:
                  pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xf7U | 4;
                }
                else {
code_r0x00011cdae8a0:
                  pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xfbU | 8;
                }
              }
              else if (cVar14 == '\x03' || cVar14 == '\n') {
                if (0 < *piRam000000011cdaf360) goto code_r0x00011cdae35c;
                if (*piRam000000011cdaf360 != 0) goto code_r0x00011cdae8a0;
              }
              goto code_r0x00011cdacfc0;
            }
          }
        }
        else if ((*pcRam000000011cdaf338 != '\0') || (*pcRam000000011cdaf340 != '\0')) {
          uVar20 = func_0x00011d1cc620();
          if (uVar20 < 2) goto code_r0x00011cdae8a0;
          uVar20 = func_0x00011d1cc620();
          if (0x1c < uVar20) goto code_r0x00011cdae35c;
          goto code_r0x00011cdaecb8;
        }
code_r0x00011cdad9d8:
        pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xf3;
      }
    }
    else {
      if (cVar5 != '\0') goto code_r0x00011cdad9d8;
      cVar5 = *pcRam000000011cdaf340;
      if (*pcRam000000011cdaf338 == '\0') {
        if (*piRam000000011cdaf368 == 0x101) {
          if (((*pcVar8 == -1) && ((char)piRam000000011cdaf368[1] == '\x02')) &&
             (*(int4 *)(pcVar8 + 0x3c) <= *(int4 *)(piRam000000011cdaf368 + 4))) {
            pcVar8[0x6fa] = pcVar8[0x6fa] | 8;
            if (cVar5 == '\0') goto code_r0x00011cdae190;
code_r0x00011cdae7d4:
            if ((cVar14 == '\x01') &&
               (*(int4 *)(pcRam000000011cdaf258 + 0x3c) != *(int4 *)(pcRam000000011cdaf258 + 0x40)))
            goto code_r0x00011cdae190;
            goto code_r0x00011cdae034;
          }
          pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xf7;
          if (cVar5 != '\0') goto code_r0x00011cdae7d4;
          goto code_r0x00011cdae5b4;
        }
        iVar22 = *(int4 *)(pcVar9 + 0xd44);
        if ((iVar22 == 1) && (*(int4 *)(pcVar8 + 0x3c) <= *(int4 *)(pcVar8 + 0x20))) {
          pcVar8[0x6fa] = pcVar8[0x6fa] | 8;
          if (cVar5 != '\0') goto code_r0x00011cdae7d4;
        }
        else {
          pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xf7;
          if (cVar5 != '\0') goto code_r0x00011cdae7d4;
code_r0x00011cdae188:
          if (iVar22 != 1) goto code_r0x00011cdae190;
        }
        if (*(int4 *)(pcRam000000011cdaf258 + 0x3c) < *(int4 *)(pcRam000000011cdaf258 + 0x24))
        goto code_r0x00011cdae190;
code_r0x00011cdae034:
        pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] | 4;
      }
      else {
        if (cVar14 == '\x01') {
          uVar17 = pcVar8[0x6fa];
          if (*(int4 *)(pcVar8 + 0x3c) == *(int4 *)(pcVar8 + 0x40)) goto code_r0x00011cdae028;
          pcVar8[0x6fa] = uVar17 & 0xf7;
          if (cVar5 == '\0') goto code_r0x00011cdae5a0;
        }
        else {
          uVar17 = pcVar8[0x6fa];
code_r0x00011cdae028:
          pcVar8[0x6fa] = uVar17 | 8;
          if (cVar5 != '\0') goto code_r0x00011cdae034;
code_r0x00011cdae5a0:
          if (*piRam000000011cdaf368 != 0x101) {
            iVar22 = *(int4 *)(pcRam000000011cdaf268 + 0xd44);
            goto code_r0x00011cdae188;
          }
code_r0x00011cdae5b4:
          if (((*pcRam000000011cdaf258 == '\x01') && ((char)piRam000000011cdaf368[1] == '\x01')) &&
             (*(int4 *)(piRam000000011cdaf368 + 4) <= *(int4 *)(pcRam000000011cdaf258 + 0x3c)))
          goto code_r0x00011cdae034;
        }
code_r0x00011cdae190:
        pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xfb;
      }
    }
  }
code_r0x00011cdacfc0:
  xVar23 = func_0x00011ca37a4c(0xb);
  *piRam000000011cdaf370 = piRam000000011cdaf370[1];
  func_0x00011ca36c9c(0xb,xVar23);
  func_0x00011cdb35c0();
  iVar26 = *piRam000000011cdaf370;
  if ((iVar26 != 0) && (*(int8 *)(iVar26 + 0xa0) == 0)) {
    func_0x00011cdb3cd0(iVar26,*(xunknown4 *)(pcRam000000011cdaf258 + 0x38));
  }
  func_0x00011cd897e0();
  pcVar8 = pcRam000000011cdaf268;
  *pxRam000000011cdaf320 = *(xunknown4 *)(pcRam000000011cdaf268 + 0xb94);
  if (pcVar8[0xaa0] == '\b') {
    uVar21 = (uint4)*(uint2 *)(pcVar8 + 0x1488);
  }
  else {
    uVar21 = func_0x00011d1e6760();
    uVar21 = uVar21 & 0xffff;
  }
  pcVar9 = pcRam000000011cdaf268;
  *puRam000000011cdaf318 = uVar21;
  *pcRam000000011cdaf328 = pcVar9[0xaa3];
  pxVar11 = pxRam000000011cdaf378;
  pcVar8 = pcRam000000011cdaf258;
  *(xunknown2 *)(pcRam000000011cdaf258 + 0x7a) = *pxRam000000011cdaf378;
  xVar18 = func_0x00011d1cc770();
  *pxVar11 = xVar18;
  cVar14 = func_0x00011d1cccf0();
  *pcRam000000011cdaf330 = cVar14;
  cVar14 = func_0x00011d1cec70();
  *pcRam000000011cdaf338 = cVar14;
  cVar14 = func_0x00011d1cecc0();
  *pcRam000000011cdaf340 = cVar14;
  *pcRam000000011cdaf350 = pcVar8[0x564];
  *pcRam000000011cdaf358 = pcVar8[0x570];
  *piRam000000011cdaf360 = *(int2 *)(pcVar8 + 0x572);
  xVar23 = func_0x00011cd839d0();
  *(xunknown4 *)(pcVar8 + 0x6ec) = xVar23;
  puVar29 = puRam000000011cdaf388;
  if ((*(int4 *)(pcVar9 + 0xd3c) == 0) ||
     (((*(int4 *)(pcVar9 + 0x175c) - 3U & 0xfffffffd) == 0 && ((*(int4 *)(pcVar9 + 0x17ac) - 3U & 0xfffffffd) != 0))))
  {
    uVar17 = puRam000000011cdaf380[0xcc];
    *puRam000000011cdaf388 = uVar17;
    if (*(char *)(*(int8 *)(pcRam000000011cdaf258 + 0x7b0) + 1) < '\0' && uVar17 == 5) {
      *puVar29 = 6;
    }
    puVar29 = puRam000000011cdaf380;
    *puRam000000011cdaf390 = puRam000000011cdaf380[0x1d4];
    *puRam000000011cdaf398 = puVar29[0x1d7];
    *puRam000000011cdaf3a0 = puVar29[0x10a];
  }
  pxVar11 = pxRam000000011cdaf3a8;
  pcVar8 = pcRam000000011cdaf268;
  cVar14 = pcRam000000011cdaf268[0x2f32];
  if (cVar14 == '\0') {
    pxRam000000011cdaf3a8[1] = *pxRam000000011cdaf3a8;
    *pxVar11 = (int2)*(xunknown4 *)(pcVar8 + 0xcc4);
    uVar20 = 0;
code_r0x00011cdad100:
    *puRam000000011cdaf3b0 = uVar20 + 1;
  }
  else {
    uVar20 = *puRam000000011cdaf3b0;
    if ((cVar14 == '\x01' && uVar20 != 0) && (cVar14 != '\x01' || uVar20 != 1)) {
      if ((*(int4 *)(pcRam000000011cdaf268 + 0x9ec) != 0) || (pcRam000000011cdaf268[0xcd5] != '\0')) {
        iVar26 = func_0x00011d26cae0(pxRam000000011cdaf3a8[1]);
        iVar22 = *(int4 *)(iVar26 + 0xf0);
        iVar31 = *(int4 *)(iVar26 + 0xf4);
        iVar4 = *(int4 *)(iVar26 + 0xf8);
        iVar26 = *(int8 *)(iVar26 + 0xe8);
        uVar20 = *(uint2 *)(pcRam000000011cdaf268 + 0xd58) & 0xf00;
        if (uVar20 == 0x300) {
          uVar21 = ((uint4)*(uint2 *)(pcRam000000011cdaf268 + 0x9a2) * iVar31) / 0x140;
          uVar24 = ((*(uint2 *)(pcRam000000011cdaf268 + 0x9a4) - 0x1e) * iVar4) / 0xb4;
        }
        else if (uVar20 == 0x400) {
          uVar21 = ((*(uint2 *)(pcRam000000011cdaf268 + 0x9a2) - 0x28) * iVar31) / 0xf0;
          uVar24 = ((uint4)*(uint2 *)(pcRam000000011cdaf268 + 0x9a4) * iVar4) / 0xf0;
        }
        else if (uVar20 == 0x200) {
          uVar21 = ((uint4)*(uint2 *)(pcRam000000011cdaf268 + 0x9a2) * iVar31) / 0x140;
          uVar24 = ((*(uint2 *)(pcRam000000011cdaf268 + 0x9a4) - 0xe) * iVar4) / 0xd5;
        }
        else {
          uVar21 = ((uint4)*(uint2 *)(pcRam000000011cdaf268 + 0x9a2) * iVar31) / 0x140;
          uVar24 = ((uint4)*(uint2 *)(pcRam000000011cdaf268 + 0x9a4) * iVar4) / 0xf0;
        }
        if (uVar21 < 7) {
          uVar21 = 0xc;
          uVar33 = 0;
        }
        else {
          uVar33 = uVar21 - 6;
          uVar21 = uVar21 + 6;
        }
        if (iVar31 - 1U < uVar21) {
          uVar33 = iVar31 - 0xd;
          uVar21 = iVar31 - 1U;
        }
        if (uVar24 < 7) {
          uVar24 = 0xc;
          iVar31 = 0;
        }
        else {
          iVar31 = uVar24 - 6;
          uVar24 = uVar24 + 6;
        }
        iVar2 = iVar4 + -0xd;
        if (uVar24 <= iVar4 - 1U) {
          iVar2 = iVar31;
        }
        func_0x00011ca3625c(iRam000000011cdaf3b8,0,0x2d);
        iVar26 = func_0x00011d1fea20((uint8)(uint4)(iVar22 * iVar2) + iVar26,1);
        func_0x00011d5e6180(iVar26,iVar22 * 0xc);
        uVar32 = 0;
        iVar31 = 0xc;
        do {
          if (uVar33 < uVar21) {
            puVar29 = (uint1 *)(iVar26 + (uint8)uVar33 + uVar32);
            do {
              uVar17 = *puVar29;
              if (uVar17 < 0x2d) {
                *(char *)(iRam000000011cdaf3b8 + (int4)(uint4)uVar17) =
                     *(char *)(iRam000000011cdaf3b8 + (int4)(uint4)uVar17) + '\x01';
              }
              puVar29 = puVar29 + 1;
            } while (puVar29 != (uint1 *)((uint8)((uVar21 - 1) - uVar33) + iVar26 + (uint8)uVar33 + 1 + uVar32));
          }
          uVar32 = (uint8)(uint4)((int4)uVar32 + iVar22);
          iVar31 = iVar31 + -1;
        } while (iVar31 != 0);
        *piRam000000011cdaf3c0 = *piRam000000011cdaf3c0 + 1;
        uVar20 = *puRam000000011cdaf3b0;
        goto code_r0x00011cdad6a4;
      }
      pxRam000000011cdaf3a8[1] = *pxRam000000011cdaf3a8;
      *pxVar11 = (int2)*(xunknown4 *)(pcVar8 + 0xcc4);
    }
    else {
code_r0x00011cdad6a4:
      pxVar11 = pxRam000000011cdaf3a8;
      pxRam000000011cdaf3a8[1] = *pxRam000000011cdaf3a8;
      *pxVar11 = (int2)*(xunknown4 *)(pcRam000000011cdaf268 + 0xcc4);
      if (uVar20 < 2) goto code_r0x00011cdad100;
    }
  }
  if (((uint1)pcRam000000011cdaf268[0xde1] >> 2 & 1) != 0) {
    func_0x00011cdc3ef0(1);
    goto code_r0x00011cdad30c;
  }
  if (((*(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 0) &&
      ((*(uint4 *)(pcRam000000011cdaf268 + 0xd38) & 0xfffffffd) == 0)) ||
     (cVar14 = func_0x00011cd83780(*puRam000000011cdaf388), pcVar8 = pcRam000000011cdaf268, cVar14 != '\0')) {
    if ((*(int8 *)(pcRam000000011cdaf268 + 0xd38) == 0) && (*piRam000000011cdaf3c8 == 2)) {
      pcVar8 = pcRam000000011cdaf268;
      pcVar8[0xd64] = '\0';
      pcVar8[0xd65] = '\0';
      pcVar8[0xd66] = '\0';
      pcVar8[0xd67] = '\0';
    }
    pcVar8 = pcRam000000011cdaf258;
    pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] & 0xdf;
    cVar14 = func_0x00011cd83780(*puRam000000011cdaf388);
    if (cVar14 == '\0') {
      pcVar8[0x6fa] = pcVar8[0x6fa] & 0xbf;
    }
    pcVar8 = pcRam000000011cdaf258;
    pcRam000000011cdaf258[0x6f9] = pcRam000000011cdaf258[0x6f9] & 0xfe;
    pcVar8[0x701] = pcVar8[0x701] & 0xb7;
    pcVar8 = pcRam000000011cdaf268;
    pcRam000000011cdaf268[0xd68] = *puRam000000011cdaf388;
    pcVar8[0xdde] = pcVar8[0xdde] & 0xfb;
    if ((((*pcRam000000011cdaf3d0 == '\0') || (pcVar8[0x470] == '\0')) &&
        ((pcRam000000011cdaf268[0xd56] == '\0' &&
         (((iVar22 = func_0x00011d3709c0(), iVar22 != 1 && (cVar14 = func_0x00011cd85650(), cVar14 == '\0')) ||
          (*(int4 *)(pcRam000000011cdaf268 + 0xd38) != 0)))))) || (2 < *(int4 *)(pcRam000000011cdaf258 + 0x5cc) - 5U))
    {
      pcVar8 = pcRam000000011cdaf258;
      pcVar8[0x5cc] = '\0';
      pcVar8[0x5cd] = '\0';
      pcVar8[0x5ce] = '\0';
      pcVar8[0x5cf] = '\0';
    }
    if (puRam000000011cdaf380[0x23e] == 2) {
      func_0x00011cd83a20(*(xunknown4 *)(pcRam000000011cdaf268 + 0xd38));
    }
    if ((uint1)(puRam000000011cdaf380[0xe7] - 7) < 2) {
code_r0x00011cdad268:
      pcVar9 = pcRam000000011cdaf268;
      pcRam000000011cdaf268[0x2ea9] = pcRam000000011cdaf268[0x2ea9] | 1;
      pcVar8 = pcRam000000011cdaf258;
      if ((((uint1)pcRam000000011cdaf258[0x6fd] >> 4 & 1) == 0) && (*(int4 *)(pcVar9 + 0x9ec) == 0)) {
        if (pcVar9[0xaa0] == '\x02') {
          uVar17 = pcVar9[0xaa1] & 1;
        }
        else {
          if (pcVar9[0xaa0] != '\a') goto code_r0x00011cdad2a8;
          uVar17 = func_0x00011d1ccc70();
        }
        if (uVar17 != 0) {
          pcRam000000011cdaf268[0x16ac] = '\0';
          func_0x00011d1f1d10(0x1b);
        }
      }
      else {
        pcRam000000011cdaf258[0x6fd] = pcRam000000011cdaf258[0x6fd] & 0xef;
        *pxRam000000011cdaf3e0 = 0xff;
        cVar14 = *pcRam000000011cdaf2e8;
        if (cVar14 == '\x06') {
          *(xunknown4 *)(pcVar8 + 0x57c) = *pxRam000000011cdaf3e8;
          pcVar8[0x560] = '\x01';
          func_0x00011cd5b6c0(0);
        }
        else if (cVar14 == '\a') {
          *(xunknown4 *)(pcVar8 + 0x57c) =
               *(xunknown4 *)(iRam000000011cdaf3f0 + ((uint8)*(uint1 *)(iRam000000011cdaf3f0 + 0x70) + 0x54) * 4);
          pcVar8[0x560] = '\x01';
        }
        else if (cVar14 == '\b') {
          *pxRam000000011cdaf3f8 = 0xff800000;
          func_0x00011cd9a150();
        }
        else {
          func_0x00011cd9a150();
        }
      }
code_r0x00011cdad2a8:
      *pcRam000000011cdaf2e8 = '\0';
      func_0x00011cd6c890();
      pcVar9 = pcRam000000011cdaf258;
      uVar17 = pcRam000000011cdaf258[0x6fd];
      pcRam000000011cdaf258[0x6fe] = pcRam000000011cdaf258[0x6fe] & 0xf9;
      pcVar9[0x700] = pcVar9[0x700] & 0xef;
      pcVar9[0x6fd] = uVar17 & 0x3e | 0x80;
      pcVar8 = pcRam000000011cdaf268;
      pcVar8[0x9ec] = '\0';
      pcVar8[0x9ed] = '\0';
      pcVar8[0x9ee] = '\0';
      pcVar8[0x9ef] = '\0';
      F_340A00();
      pcVar9[0x706] = pcVar9[0x706] & 0xfe;
      if (*(int4 *)(pcVar9 + 0x6f0) == 1) {
        func_0x00011cdc0130(0);
      }
    }
    else {
      if (*(int4 *)(pcRam000000011cdaf268 + 0x1428) == 0) {
        uVar17 = *puRam000000011cdaf388;
        if (uVar17 != 3) {
          if (((uint1)(puRam000000011cdaf380[0x1d4] - 1) < 2) && (puRam000000011cdaf380[0x1d7] == 3)) {
            if (pcRam000000011cdaf268[0xce3] != '\0') goto code_r0x00011cdadb08;
            if (*(int4 *)(pcRam000000011cdaf268 + 0xca8) == 5) goto code_r0x00011cdad268;
          }
          cVar14 = func_0x00011cda7a80();
          if (cVar14 == '\0') {
            cVar14 = func_0x00011d272180(xRam000000011cdaf270);
            pcVar8 = pcRam000000011cdaf268;
            if (cVar14 == '\0') {
              iVar22 = *(int4 *)(pcRam000000011cdaf268 + 0xca8);
              if (iVar22 != 4) {
                uVar17 = puRam000000011cdaf380[0x10a];
                if ((((uVar17 == 1) && (pcRam000000011cdaf268[0xd19] != '\0')) && (puRam000000011cdaf380[0x1e2] == 0))
                   || ((iVar22 == 5 ||
                       (((uint1)(puRam000000011cdaf380[0x1d4] - 1) < 2 &&
                        ((puRam000000011cdaf380[0x1d7] == 0 || (puRam000000011cdaf380[0x1d8] == 1)))))))) {
                  if ((pcRam000000011cdaf268[0xaa0] != '\x02') &&
                     (((((puRam000000011cdaf380[0x111] != 0 || (puRam000000011cdaf380[0x52f] == 1)) ||
                        (puRam000000011cdaf380[0x1e2] != 0)) || ((uint1)(puRam000000011cdaf380[0x1d4] - 1) < 2)) ||
                      (((puRam000000011cdaf380[0xb0] == 9 && (pcRam000000011cdaf268[0x2ecd] == '\x04')) &&
                       (pcRam000000011cdaf268[0x2f22] == '\x01')))))) goto code_r0x00011cdae640;
                }
                else if (puRam000000011cdaf380[0x1e2] == 0) {
code_r0x00011cdae640:
                  cVar14 = pcRam000000011cdaf268[0xaa0];
                  if (((cVar14 != '\x01' && cVar14 != '\a') && (*(int4 *)(pcRam000000011cdaf268 + 0xd48) == 0)) &&
                     (((pcRam000000011cdaf268[0x470] == '\0' || (puRam000000011cdaf380[0x114] != 1)) &&
                      (2 < *(int4 *)(pcRam000000011cdaf258 + 0x5cc) - 5U)))) {
                    if ((((puRam000000011cdaf380[0xcf] != 0) ||
                         (((uVar17 == 1 && (pcRam000000011cdaf268[0xd19] != '\0')) &&
                          (puRam000000011cdaf380[0x1e2] == 0)))) ||
                        ((iVar22 == 5 ||
                         ((puRam000000011cdaf380[0x111] == 2 && ((uVar17 == 1 || (puRam000000011cdaf380[0x2a4] == 1)))
                          ))))) || (puRam000000011cdaf380[0x52f] == 1)) goto code_r0x00011cdadb08;
                    if (((((pcRam000000011cdaf268[0x8d0] & 1U) == 0) ||
                         (((uint1)pcRam000000011cdaf268[0x8d0] >> 3 & 1) != 0)) ||
                        ((*(int4 *)(pcRam000000011cdaf268 + 0x175c) - 1U < 2 && (pcRam000000011cdaf268[0xd18] == '\0')
                         ))) || ((((((puRam000000011cdaf380[0x23a] != 0 || (1 < (uint1)(cVar14 - 4U))) ||
                                    (*(int4 *)(pcRam000000011cdaf268 + 0x17ac) != 0)) ||
                                   (puRam000000011cdaf380[0x1e2] != 0)) ||
                                  (((uint1)(puRam000000011cdaf380[0x1d4] - 1) < 2 &&
                                   (puRam000000011cdaf380[0x1d7] == 3)))) ||
                                 ((puRam000000011cdaf380[0x23e] == 2 ||
                                  (*(int4 *)(pcRam000000011cdaf268 + 0x1428) != 0)))))) goto code_r0x00011cdae700;
                    if (puRam000000011cdaf380[0x109] == 1) {
                      if (puRam000000011cdaf380[0x2b5] < 2) {
                        if ((*puRam000000011cdaf380 & 0xfd) != 0x10) goto code_r0x00011cdadabc;
                      }
                      else if ((puRam000000011cdaf380[0x2b5] != 2) || (*puRam000000011cdaf380 != 0x12))
                      goto code_r0x00011cdadabc;
                    }
                    else {
code_r0x00011cdadabc:
                      if ((((**(uint1 **)(pcRam000000011cdaf258 + 0x730) & 1) != 0) &&
                          (*pcRam000000011cdaf3d8 != '\x01')) &&
                         (((puRam000000011cdaf380[0x111] != 2 ||
                           ((uVar17 != 1 && (puRam000000011cdaf380[0x2a4] != 1)))) &&
                          (((*(int4 *)(pcRam000000011cdaf268 + 0x14f8) != 2 ||
                            (*(int2 *)(pcRam000000011cdaf268 + 0xba4) != 0x1005)) &&
                           (puRam000000011cdaf380[0x114] != 1)))))) goto code_r0x00011cdadb08;
                    }
code_r0x00011cdae700:
                    if (((puRam000000011cdaf380[0xb0] == 9) && (pcRam000000011cdaf268[0x2ecd] == '\x04')) &&
                       (pcRam000000011cdaf268[0x2f22] == '\x01')) goto code_r0x00011cdadb38;
                  }
                }
              }
            }
            else if ((uint1)(uVar17 - 5) < 2) {
              if (((pcRam000000011cdaf268[0x470] == '\0') || (puRam000000011cdaf380[0x114] != 1)) ||
                 (cVar14 = func_0x00011cd85650(), cVar14 != '\0')) {
                if (((*(int4 *)(pcRam000000011cdaf258 + 0x6f0) != 1) ||
                    (*(int4 *)(pcRam000000011cdaf268 + 0x14f8) != 2)) ||
                   (*(int2 *)(pcRam000000011cdaf268 + 0xba4) != 0x1005)) goto code_r0x00011cdadb08;
              }
              else if ((*(int4 *)(pcVar8 + 0xd38) == 1) && (*(int4 *)(pcVar8 + 0xd3c) != 2)) {
                func_0x00011cd9a1f0();
              }
            }
          }
        }
        goto code_r0x00011cdad268;
      }
code_r0x00011cdadb08:
      if ((puRam000000011cdaf380[0xb0] == 9) ||
         ((cVar14 = func_0x00011cd5d600(), cVar14 != '\x02' && (cVar14 = func_0x00011cd5d600(), cVar14 != '\t')))) {
code_r0x00011cdadb38:
        pcRam000000011cdaf268[0x2ea9] = pcRam000000011cdaf268[0x2ea9] | 1;
      }
      pcRam000000011cdaf258[0x6fd] = pcRam000000011cdaf258[0x6fd] & 0xfeU | 0x10;
      F_33AC40(*(xunknown4 *)(pcRam000000011cdaf268 + 0xd38));
    }
code_r0x00011cdad304:
    pcVar8 = pcRam000000011cdaf268;
    pcVar8[0xd40] = '\0';
    pcVar8[0xd41] = '\0';
    pcVar8[0xd42] = '\0';
    pcVar8[0xd43] = '\0';
  }
  else {
    if (*(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 0) {
      pcRam000000011cdaf2e8[0x30] =
           (int4)*(int2 *)(*(int8 *)(pcRam000000011cdaf268 + 0x3070) + 0xc) -
           (int4)*(int2 *)(pcRam000000011cdaf268 + 0x144a) <= (int4)*(int2 *)(iRam000000011cdaf400 + 0x58aa);
      pcRam000000011cdaf258[0x6fd] = pcRam000000011cdaf258[0x6fd] & 0xef;
      *pxRam000000011cdaf3e0 = 0xff;
      if ((pcVar8[0x470] == '\0') || (pcVar8[0xd55] != '\0')) {
code_r0x00011cdae0b8:
        if ((*pcRam000000011cdaf268 != '\0') && (puRam000000011cdaf380[0x114] == 1)) goto code_r0x00011cdad4d0;
code_r0x00011cdad47c:
        cVar14 = func_0x00011cda7a80();
        if (((cVar14 != '\0') ||
            ((pcRam000000011cdaf268[0x2f31] == '\x01' &&
             (((*(int4 *)(pcRam000000011cdaf268 + 0xca8) != 5 &&
               (((puRam000000011cdaf380[0x10a] != 1 || (pcRam000000011cdaf268[0xd19] == '\0')) ||
                (puRam000000011cdaf380[0x1e2] != 0)))) ||
              (((puRam000000011cdaf380[0x111] != 0 || (pcRam000000011cdaf268[0x470] != '\0')) ||
               (pcRam000000011cdaf268[0xaa0] == '\b')))))))) ||
           ((pcRam000000011cdaf268[0xd56] != '\0' &&
            (((pcRam000000011cdaf2e8[0x30] == '\x01' || (pcRam000000011cdaf268[0xaa0] == '\b')) ||
             ((cVar14 = func_0x00011d1e69e0(), cVar14 != '\0' || (cVar14 = func_0x00011d1cd020(), cVar14 != '\0'))))))
           )) goto code_r0x00011cdad4d0;
        if ((pcRam000000011cdaf268[0xcf0] != '\0') ||
           (((uVar17 = 0, puRam000000011cdaf380[0x10a] == 1 && (pcRam000000011cdaf268[0xd19] != '\0')) &&
            (puRam000000011cdaf380[0x1e2] == 0)))) {
          uVar17 = func_0x00011d370970();
        }
      }
      else {
        if (puRam000000011cdaf380[0x114] != 1) goto code_r0x00011cdad47c;
        iVar22 = func_0x00011d3709c0();
        if ((iVar22 != 0) || (((uint1)(*puRam000000011cdaf390 - 1) < 2 && (*puRam000000011cdaf398 == 1))))
        goto code_r0x00011cdae0b8;
code_r0x00011cdad4d0:
        uVar17 = 1;
      }
      pcRam000000011cdaf268[0xddc] =
           pcRam000000011cdaf268[0xddc] & 0xf8U | pcRam000000011cdaf268[0xddc] & 3U | (uVar17 & 1) << 2;
    }
    else {
      pcRam000000011cdaf258[0x6fd] = pcRam000000011cdaf258[0x6fd] & 0xef;
      *pxRam000000011cdaf3e0 = 0xff;
    }
    pcVar8 = pcRam000000011cdaf268;
    if (((uint1)pcRam000000011cdaf268[0xddc] >> 2 & 1) == 0) {
      uVar17 = *puRam000000011cdaf388;
      if (uVar17 == 3) {
        cVar14 = func_0x00011d370a00();
        pcVar9 = pcRam000000011cdaf268;
        if ((cVar14 == '\0') || (*(int4 *)(pcVar8 + 0xd3c) != 0)) {
          if ((pcRam000000011cdaf268[0xd68] == '\x04') &&
             ((*(uint4 *)(pcRam000000011cdaf268 + 0xd3c) & 0xfffffffd) != 0)) {
            if (pcRam000000011cdaf258[0x5a2] == '\0') goto code_r0x00011cdae3f0;
            goto code_r0x00011cdae428;
          }
          if ((*(int4 *)(pcRam000000011cdaf268 + 0xd38) == 3) && (puRam000000011cdaf380[0x23e] == 2)) {
            pcRam000000011cdaf268[0xd68] = '\x03';
            xVar23 = func_0x00011cd83a20();
            *(xunknown4 *)(pcVar9 + 0xd40) = xVar23;
            goto code_r0x00011cdad30c;
          }
          pcRam000000011cdaf268[0xd68] = '\x03';
          pcVar9[0xddc] = pcVar9[0xddc] & 0xbf;
          if (*(int4 *)(pcVar9 + 0xd3c) != 2) {
            pcVar9[0xdde] = pcVar9[0xdde] | 4;
          }
code_r0x00011cdae840:
          pcVar8 = pcRam000000011cdaf268;
          pcVar8[0xd40] = '\0';
          pcVar8[0xd41] = '\0';
          pcVar8[0xd42] = '\0';
          pcVar8[0xd43] = '\0';
          pcVar8[0xd64] = '\0';
          pcVar8[0xd65] = '\0';
          pcVar8[0xd66] = '\0';
          pcVar8[0xd67] = '\0';
        }
        else {
          pcVar8[0xd68] = '\x04';
          *pcRam000000011cdaf408 = '\0';
          pcVar8[0xd40] = '\x01';
          pcVar8[0xd41] = '\0';
          pcVar8[0xd42] = '\0';
          pcVar8[0xd43] = '\0';
          if (pcRam000000011cdaf258[0x5a2] == '\0') {
code_r0x00011cdae3f0:
            cVar14 = func_0x00011d1ccc40();
            pcVar9 = pcRam000000011cdaf408;
            pcVar8 = pcRam000000011cdaf268;
            if (cVar14 == '\x01') {
              *pcRam000000011cdaf408 = '\x01';
              pcVar10 = pcRam000000011cdaf258;
              pcRam000000011cdaf258[0x5a2] = '\x01';
              xVar25 = xRam000000011cdaf410;
              pcVar8 = pcRam000000011cdaf268;
              pcVar8[0xa7c] = '\x01';
              pcVar8[0xa7d] = '\0';
              pcVar8[0xa7e] = '\0';
              pcVar8[0xa7f] = '\0';
              iVar22 = func_0x00011d1f19e0(0xc,xVar25);
              if (iVar22 != 1) goto code_r0x00011cdae428;
              *pcVar9 = '\0';
              pcVar10[0x5a2] = '\0';
              pcVar8[0xa7c] = '\0';
              pcVar8[0xa7d] = '\0';
              pcVar8[0xa7e] = '\0';
              pcVar8[0xa7f] = '\0';
              pcVar8[0xd40] = '\0';
              pcVar8[0xd41] = '\0';
              pcVar8[0xd42] = '\0';
              pcVar8[0xd43] = '\0';
code_r0x00011cdae438:
              pcVar8 = pcRam000000011cdaf268;
              pcRam000000011cdaf268[0xd68] = '\x03';
              pcVar9 = pcRam000000011cdaf258;
              if (*pcRam000000011cdaf408 != '\0') {
                pcRam000000011cdaf258[0x5a2] = '\x01';
                pcVar8[0xa7c] = '\x02';
                pcVar8[0xa7d] = '\0';
                pcVar8[0xa7e] = '\0';
                pcVar8[0xa7f] = '\0';
                iVar22 = func_0x00011d1f19e0(0xc,xRam000000011cdaf410);
                if (iVar22 == 1) {
                  pcVar9[0x5a2] = '\0';
                  pcVar8[0xa7c] = '\0';
                  pcVar8[0xa7d] = '\0';
                  pcVar8[0xa7e] = '\0';
                  pcVar8[0xa7f] = '\0';
                }
                *pcRam000000011cdaf408 = '\0';
              }
            }
            else {
              iVar22 = func_0x00011cdc3ef0(*(xunknown4 *)(pcRam000000011cdaf268 + 0xd38));
              *(int4 *)(pcVar8 + 0xd40) = iVar22;
              if (iVar22 == 0) {
                **(uint1 **)(pcRam000000011cdaf258 + 0x7d8) = **(uint1 **)(pcRam000000011cdaf258 + 0x7d8) | 1;
code_r0x00011cdae428:
                if (*(int4 *)(pcRam000000011cdaf268 + 0xd40) == 0) goto code_r0x00011cdae438;
              }
            }
          }
        }
      }
      else {
        uVar6 = *puRam000000011cdaf390;
        if (1 < (uint1)(uVar6 - 1)) {
          if (*puRam000000011cdaf3a0 == 1) {
            pcRam000000011cdaf268[0xd68] = '\x04';
            if (*(int4 *)(pcVar8 + 0xd3c) != 2) goto code_r0x00011cdae4a0;
            goto code_r0x00011cdad30c;
          }
          if (((uVar17 == 4) || (pcRam000000011cdaf2e8[0x30] == '\x01')) ||
             (((pcRam000000011cdaf268[0xcf0] != '\0' ||
               (((puRam000000011cdaf380[0x10a] == 1 && (pcRam000000011cdaf268[0xd19] != '\0')) &&
                (puRam000000011cdaf380[0x1e2] == 0)))) && (*(int4 *)(pcRam000000011cdaf268 + 0x9ec) == 0)))) {
            pcRam000000011cdaf268[0xd68] = '\x04';
            iVar22 = *(int4 *)(pcVar8 + 0xd38);
            if (iVar22 == 3) {
              if (puRam000000011cdaf380[0x23e] == 2) goto code_r0x00011cdae998;
code_r0x00011cdaea5c:
              xVar23 = 3;
              if ((pcVar8[0xde4] & 1U) == 0) goto code_r0x00011cdad304;
code_r0x00011cdaea64:
              xVar23 = F_33AC40(xVar23);
              *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
            }
            else if (iVar22 == 0) {
              if (*(int4 *)(pcVar8 + 0x9ec) != 0) {
                xVar23 = 0;
                goto code_r0x00011cdaea64;
              }
              if (*(int4 *)(pcVar8 + 0xd3c) == 2) goto code_r0x00011cdae840;
              xVar23 = func_0x00011cdc3ef0(0);
              *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
            }
            else {
              if (*(int4 *)(pcVar8 + 0xd3c) == 2) {
                if ((pcVar8[0xde4] & 1U) == 0) {
code_r0x00011cdaed5c:
                  if (((puRam000000011cdaf380[0x23e] == 2) && (1 < *(int4 *)(pcRam000000011cdaf268 + 0xca8) - 2U)) &&
                     (pcRam000000011cdaf268[0xcd5] == '\0')) {
code_r0x00011cdaeefc:
                    if (1 < *puRam000000011cdaf418) {
                      func_0x00011cd83a20(*(xunknown4 *)(pcRam000000011cdaf268 + 0xd38));
                    }
                  }
code_r0x00011cdaed70:
                  if (*(int4 *)(pcRam000000011cdaf268 + 0xd38) == 1) {
code_r0x00011cdaed80:
                    if ((((*puRam000000011cdaf388 != 4) && (pcRam000000011cdaf2e8[0x30] == '\x01')) &&
                        (((pcRam000000011cdaf268[0xcf0] == '\0' &&
                          (((puRam000000011cdaf380[0x10a] != 1 || (pcRam000000011cdaf268[0xd19] == '\0')) ||
                           (puRam000000011cdaf380[0x1e2] != 0)))) || (*(int4 *)(pcRam000000011cdaf268 + 0x9ec) != 0)))
                        ) && (cVar14 = func_0x00011d370970(), cVar14 == '\0')) {
                      cVar14 = func_0x00011cd5bac0();
                      pcVar9 = pcRam000000011cdaf2e8;
                      pcRam000000011cdaf2e8[0x30] = cVar14;
                      pcVar8 = pcRam000000011cdaf268;
                      if (cVar14 != '\x01') {
                        pcVar9[0x30] = (int4)*(int2 *)(*(int8 *)(pcRam000000011cdaf268 + 0x3070) + 0xc) -
                                       (int4)*(int2 *)(pcRam000000011cdaf268 + 0x144a) <=
                                       (int4)*(int2 *)(iRam000000011cdaf400 + 0x58aa);
                        pcRam000000011cdaf258[0x6fd] = pcRam000000011cdaf258[0x6fd] & 0xbfU | 0x80;
                        F_33AC40(*(xunknown4 *)(pcVar8 + 0xd38));
                      }
                    }
                  }
                }
                else {
                  pcRam000000011cdaf258[0x6fa] = pcRam000000011cdaf258[0x6fa] | 0x20;
                  if (pcVar8[0xcd5] != '\0') {
                    xVar23 = F_33AC40();
                    *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
                    goto code_r0x00011cdaed5c;
                  }
                  uVar17 = puRam000000011cdaf380[0x23e];
                  if (iVar22 == 1) {
                    pcVar8[0xd64] = '\0';
                    pcVar8[0xd65] = '\0';
                    pcVar8[0xd66] = '\0';
                    pcVar8[0xd67] = '\0';
                    if (uVar17 == 2) goto code_r0x00011cdaf170;
                    goto code_r0x00011cdaed80;
                  }
                  if (uVar17 == 2) {
code_r0x00011cdaf170:
                    if (1 < *(int4 *)(pcRam000000011cdaf268 + 0xca8) - 2U) goto code_r0x00011cdaeefc;
                    goto code_r0x00011cdaed70;
                  }
                }
                iVar22 = func_0x00011d1b1130();
                if ((iVar22 == 2) || (pcRam000000011cdaf268[0xcf2] != '\0')) {
                  pcVar8 = pcRam000000011cdaf268;
                  pcVar8[0xd64] = '\0';
                  pcVar8[0xd65] = '\0';
                  pcVar8[0xd66] = '\0';
                  pcVar8[0xd67] = '\0';
                }
                goto code_r0x00011cdad304;
              }
              xVar23 = func_0x00011cdc3ef0();
              *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
            }
            goto code_r0x00011cdad30c;
          }
          if (1 < (uint1)(uVar17 - 5)) {
            func_0x00011d3c1440(0,xRam000000011cdaf420,0x4bc);
            goto code_r0x00011cdad30c;
          }
          pcRam000000011cdaf268[0xd68] = uVar17;
          pcVar9 = pcRam000000011cdaf258;
          if (*(int4 *)(pcVar8 + 0xd38) == 3) {
            if (puRam000000011cdaf380[0x23e] != 2) goto code_r0x00011cdaea5c;
code_r0x00011cdae998:
            xVar23 = func_0x00011cd83a20();
            *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
            goto code_r0x00011cdad30c;
          }
          if (*(int4 *)(pcVar8 + 0xd38) == 0) {
            if ((*(int4 *)(pcVar8 + 0x9ec) == 0) && (**(char **)(pcRam000000011cdaf258 + 0x7a8) < '\0')) {
              if ((*(int4 *)(pcVar8 + 0xd3c) == 2) || (((uint1)pcRam000000011cdaf258[0x701] >> 3 & 1) != 0)) {
                cVar14 = func_0x00011d1ccc40();
                if ((cVar14 == '\x01') ||
                   ((iVar22 = func_0x00011d1b1130(), pcVar8 = pcRam000000011cdaf268, pcVar9 = pcRam000000011cdaf258,
                    iVar22 == 2 || (pcRam000000011cdaf268[0xcf2] != '\0')))) {
code_r0x00011cdaf020:
                  pcRam000000011cdaf258[0x701] = pcRam000000011cdaf258[0x701] & 0xf7;
                  goto code_r0x00011cdae840;
                }
                if (*(int4 *)(pcRam000000011cdaf268 + 0xd3c) == 3) {
                  cVar14 = func_0x00011d1ccd70();
                  if (((cVar14 == '\0') && (pcVar8[0xb7c] == '\x01')) &&
                     (((uint1)pcRam000000011cdaf258[0x6fb] >> 1 & 1) == 0)) goto code_r0x00011cdaf020;
                  pcVar8 = pcRam000000011cdaf268;
                  pcVar8[0xd40] = '\x01';
                  pcVar8[0xd41] = '\0';
                  pcVar8[0xd42] = '\0';
                  pcVar8[0xd43] = '\0';
                }
                else {
                  if (((pcRam000000011cdaf268[0xddc] & 1U) != 0) ||
                     (((uint1)pcRam000000011cdaf258[0x701] >> 3 & 1) == 0)) goto code_r0x00011cdaf020;
                  pcRam000000011cdaf258[0x6f8] = pcRam000000011cdaf258[0x6f8] & 0xfd;
                  pcVar9[0x560] = '\x01';
                  *(xunknown4 *)(pcVar9 + 0x57c) = *(xunknown4 *)(pcVar9 + 0x94);
                  pcVar8[0xd40] = '\x01';
                  pcVar8[0xd41] = '\0';
                  pcVar8[0xd42] = '\0';
                  pcVar8[0xd43] = '\0';
                }
              }
              else {
                pcRam000000011cdaf258[0x6fe] = pcRam000000011cdaf258[0x6fe] | 0x10;
                xVar23 = func_0x00011cdc3ef0(0);
                *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
                pcVar9[0x6fe] = pcVar9[0x6fe] & 0xef;
              }
            }
            else {
              xVar23 = F_33AC40(0);
              *(xunknown4 *)(pcRam000000011cdaf268 + 0xd40) = xVar23;
            }
            goto code_r0x00011cdad30c;
          }
          if ((*(int4 *)(pcVar8 + 0xd3c) != 2) && (**(char **)(pcRam000000011cdaf258 + 0x7a8) < '\0')) {
            pcRam000000011cdaf258[0x6fe] = pcRam000000011cdaf258[0x6fe] | 0x10;
            xVar23 = func_0x00011cdc3ef0();
            *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
            pcVar9[0x6fe] = pcVar9[0x6fe] & 0xef;
            goto code_r0x00011cdad30c;
          }
          pcRam000000011cdaf258[0x6fe] = pcRam000000011cdaf258[0x6fe] | 1;
          xVar23 = F_33AC40();
          pcVar8 = pcRam000000011cdaf268;
          *(xunknown4 *)(pcRam000000011cdaf268 + 0xd40) = xVar23;
          if (*(int4 *)(pcVar8 + 0xd3c) == 2) {
            pcVar8[0xd40] = '\0';
            pcVar8[0xd41] = '\0';
            pcVar8[0xd42] = '\0';
            pcVar8[0xd43] = '\0';
          }
          if ((((puRam000000011cdaf380[0x23e] == 2) && (1 < *(int4 *)(pcRam000000011cdaf268 + 0xca8) - 2U)) &&
              (pcRam000000011cdaf268[0xcd5] == '\0')) &&
             ((*(int4 *)(pcRam000000011cdaf268 + 0x9ec) == 2 && (1 < *puRam000000011cdaf418)))) {
            func_0x00011cd83a20(*(xunknown4 *)(pcRam000000011cdaf268 + 0xd38));
          }
          pcVar8 = pcRam000000011cdaf268;
          if ((*(int4 *)(pcRam000000011cdaf268 + 0xd64) == 0) ||
             ((cVar14 = func_0x00011d26ebc0(), cVar14 == '\0' &&
              ((*(int4 *)(pcVar8 + 0xd64) == 0 || *(int4 *)(pcVar8 + 0xd64) - 5U < 2 ||
               (cVar14 = func_0x00011d211cb0(), cVar14 == '\0')))))) goto code_r0x00011cdad30c;
          goto code_r0x00011cdad528;
        }
        uVar7 = *puRam000000011cdaf398;
        piVar1 = (int4 *)(pcRam000000011cdaf268 + 0xd3c);
        if (uVar7 < 3) {
          pcRam000000011cdaf268[0xd68] = uVar17;
          if (*piVar1 == 2) {
            if (uVar7 == 1) {
              if (uVar17 == 4) goto code_r0x00011cdae9f4;
            }
            else if (uVar17 == 4) goto code_r0x00011cdad30c;
code_r0x00011cdae778:
            pcVar8 = pcRam000000011cdaf268;
            pcRam000000011cdaf268[0xde2] = pcRam000000011cdaf268[0xde2] | 2;
            pcRam000000011cdaf258[0x6fd] = pcRam000000011cdaf258[0x6fd] | 0x10;
            F_33AC40(*(xunknown4 *)(pcVar8 + 0xd38));
            pcVar8[0xd40] = '\0';
            pcVar8[0xd41] = '\0';
            pcVar8[0xd42] = '\0';
            pcVar8[0xd43] = '\0';
          }
          else {
code_r0x00011cdae4a0:
            pcVar8 = pcRam000000011cdaf268;
            if ((((pcRam000000011cdaf268[0x470] == '\0') || (puRam000000011cdaf380[0x114] != 1)) ||
                (((uint1)(uVar6 - 1) < 2 & (pcRam000000011cdaf268[0xd55] ^ 1U)) == 0)) ||
               (*puRam000000011cdaf398 != 1)) {
              xVar23 = func_0x00011cdc3ef0(*(xunknown4 *)(pcRam000000011cdaf268 + 0xd38));
              *(xunknown4 *)(pcVar8 + 0xd40) = xVar23;
            }
            else {
              func_0x00011cd9a1f0();
              pcVar8[0xd40] = '\0';
              pcVar8[0xd41] = '\0';
              pcVar8[0xd42] = '\0';
              pcVar8[0xd43] = '\0';
            }
          }
        }
        else {
          pcRam000000011cdaf268[0xd68] = '\x04';
          if (*piVar1 != 2) goto code_r0x00011cdae4a0;
          if (uVar7 == 1) {
code_r0x00011cdae9f4:
            if ((((pcRam000000011cdaf268[0x470] == '\0') || (pcRam000000011cdaf268[0xd54] != '\0')) ||
                (puRam000000011cdaf380[0x1d8] != 1)) && (*(int4 *)(pcRam000000011cdaf268 + 0xca8) == 5))
            goto code_r0x00011cdae778;
          }
        }
      }
    }
    else {
      pcRam000000011cdaf268[0xd68] = '\x04';
      iVar22 = *(int4 *)(pcVar8 + 0xd38);
      if (iVar22 == 3) {
        if (puRam000000011cdaf380[0x23e] == 2) goto code_r0x00011cdae998;
        if (*(int4 *)(pcVar8 + 0xd3c) == 2) {
          pcVar8[0xd40] = '\0';
          pcVar8[0xd41] = '\0';
          pcVar8[0xd42] = '\0';
          pcVar8[0xd43] = '\0';
          goto code_r0x00011cdad30c;
        }
code_r0x00011cdad510:
        func_0x00011cd9a1f0();
        iVar22 = *(int4 *)(pcRam000000011cdaf268 + 0xd38);
      }
      else if (*(int4 *)(pcVar8 + 0xd3c) != 2) goto code_r0x00011cdad510;
      pcVar8 = pcRam000000011cdaf268;
      pcVar8[0xd40] = '\0';
      pcVar8[0xd41] = '\0';
      pcVar8[0xd42] = '\0';
      pcVar8[0xd43] = '\0';
      if (iVar22 == 0) {
code_r0x00011cdad528:
        pcVar8 = pcRam000000011cdaf268;
        pcVar8[0xd64] = '\0';
        pcVar8[0xd65] = '\0';
        pcVar8[0xd66] = '\0';
        pcVar8[0xd67] = '\0';
      }
    }
  }
code_r0x00011cdad30c:
  pcVar8 = pcRam000000011cdaf268;
  if (*(int4 *)(pcRam000000011cdaf268 + 0xcc0) != -1) {
    func_0x00011d26c930(*(int4 *)(pcRam000000011cdaf268 + 0xcc0),0xfffffffd);
    func_0x00011d26c930(*(xunknown4 *)(pcVar8 + 0xcc0),0xfffffffe);
    xVar23 = func_0x00011d26c930(*(xunknown4 *)(pcVar8 + 0xcc0),0xffffffff);
    iVar26 = func_0x00011d26c890(*(xunknown4 *)(pcVar8 + 0xcc0));
    iVar27 = func_0x00011d26c890(xVar23);
    if ((pcVar8[0xde4] & 1U) == 0) {
      if ((pcRam000000011cdaf258[0x6fb] & 1U) != 0) {
        pcRam000000011cdaf258[0x6fb] = pcRam000000011cdaf258[0x6fb] & 0xfe;
        *puRam000000011cdaf428 = 0;
      }
      cVar14 = func_0x00011d2722c0(xRam000000011cdaf270);
      puVar12 = puRam000000011cdaf428;
      if ((cVar14 == '\0') || (pcRam000000011cdaf268[0xcdc] == '\0')) {
        cVar14 = func_0x00011d2722a0(xRam000000011cdaf270);
        puVar12 = puRam000000011cdaf428;
        if ((cVar14 == '\0') || (pcRam000000011cdaf268[0xcdc] == '\0')) {
          cVar14 = func_0x00011d272280(xRam000000011cdaf270);
          puVar12 = puRam000000011cdaf428;
          if (((cVar14 != '\0') && (pcRam000000011cdaf268[0xcdc] != '\0')) &&
             (uVar20 = *puRam000000011cdaf428, uVar20 != 0)) {
            if (*(int4 *)(pcRam000000011cdaf268 + 0xcc0) != 0) {
              func_0x00011d26cbb0(*(int4 *)(pcRam000000011cdaf268 + 0xcc0),0);
              uVar20 = *puVar12;
            }
            *puRam000000011cdaf428 = uVar20 + 1;
            if ((uint2)(uVar20 + 1) == 0) goto code_r0x00011cdad3c0;
          }
        }
        else {
          uVar20 = *puRam000000011cdaf428;
          if (uVar20 == 0) goto code_r0x00011cdae100;
          if (*(int4 *)(pcRam000000011cdaf268 + 0xcc0) != 0) {
            func_0x00011d26cbb0(*(int4 *)(pcRam000000011cdaf268 + 0xcc0),0);
            uVar20 = *puVar12;
          }
          *puRam000000011cdaf428 = uVar20 + 1;
          if ((uint2)(uVar20 + 1) < 2) goto code_r0x00011cdad3c0;
        }
      }
      else {
        uVar20 = *puRam000000011cdaf428;
        if (uVar20 == 0) {
code_r0x00011cdae100:
          *puRam000000011cdaf428 = 1;
          goto code_r0x00011cdad3c0;
        }
        if (*(int4 *)(pcRam000000011cdaf268 + 0xcc0) != 0) {
          func_0x00011d26cbb0(*(int4 *)(pcRam000000011cdaf268 + 0xcc0),0);
          uVar20 = *puVar12;
        }
        *puRam000000011cdaf428 = uVar20 + 1;
        if ((uint2)(uVar20 + 1) < 4) goto code_r0x00011cdad3c0;
      }
      *puRam000000011cdaf428 = 0;
    }
    else {
      cVar14 = *(char *)(iVar27 + 0x5b9);
      cVar5 = *(char *)(iVar27 + 0xbd8);
      if (((*(char *)(iVar26 + 0x5b9) == '\0') || (*(char *)(iVar26 + 0xbd8) == '\0')) ||
         (((uint1)pcRam000000011cdaf258[0x701] >> 6 & 1) != 0)) {
        *puRam000000011cdaf428 = 0;
        if (*(int4 *)(pcVar8 + 0xcc0) != 0) {
          func_0x00011d26cbb0(*(int4 *)(pcVar8 + 0xcc0),0);
        }
      }
      else {
        cVar15 = func_0x00011d2722c0(xRam000000011cdaf270);
        if ((cVar15 == '\0') || (pcVar8[0xcdc] == '\0')) {
          cVar15 = func_0x00011d2722a0(xRam000000011cdaf270);
          if ((cVar15 == '\0') || (pcRam000000011cdaf268[0xcdc] == '\0')) {
            cVar15 = func_0x00011d272280(xRam000000011cdaf270);
            if (((cVar15 != '\0') && (pcRam000000011cdaf268[0xcdc] != '\0')) && (*puRam000000011cdaf428 != 0)) {
              if (*(int4 *)(pcRam000000011cdaf268 + 0xcc0) != 0) {
                func_0x00011d26cbb0(*(int4 *)(pcRam000000011cdaf268 + 0xcc0),0);
              }
              uVar20 = *puRam000000011cdaf428;
              *puRam000000011cdaf428 = uVar20 + 1;
              if ((uint2)(uVar20 + 1) == 0) goto code_r0x00011cdad39c;
            }
          }
          else {
            if (*puRam000000011cdaf428 == 0) goto code_r0x00011cdaeb8c;
            if (*(int4 *)(pcRam000000011cdaf268 + 0xcc0) != 0) {
              func_0x00011d26cbb0(*(int4 *)(pcRam000000011cdaf268 + 0xcc0),0);
            }
            uVar20 = *puRam000000011cdaf428;
            *puRam000000011cdaf428 = uVar20 + 1;
            if ((uint2)(uVar20 + 1) < 2) goto code_r0x00011cdad39c;
          }
code_r0x00011cdae528:
          *puRam000000011cdaf428 = 0;
        }
        else if (*puRam000000011cdaf428 == 0) {
code_r0x00011cdaeb8c:
          *puRam000000011cdaf428 = 1;
        }
        else {
          if (*(int4 *)(pcVar8 + 0xcc0) != 0) {
            func_0x00011d26cbb0(*(int4 *)(pcVar8 + 0xcc0),0);
          }
          uVar20 = *puRam000000011cdaf428;
          *puRam000000011cdaf428 = uVar20 + 1;
          if (3 < (uint2)(uVar20 + 1)) goto code_r0x00011cdae528;
        }
      }
code_r0x00011cdad39c:
      xVar25 = xRam000000011cdaf270;
      cVar15 = func_0x00011d2722c0(xRam000000011cdaf270);
      if ((((cVar15 != '\0') || (cVar15 = func_0x00011d2722a0(xVar25), cVar15 != '\0')) ||
          (cVar15 = func_0x00011d272280(xVar25), cVar15 != '\0')) &&
         ((pcVar8 = pcRam000000011cdaf268, pcRam000000011cdaf258[0x701] < '\0' && (cVar14 != '\0' && cVar5 != '\0'))))
      {
        uVar21 = *(uint4 *)(pcRam000000011cdaf268 + 0xcc0);
        if (1 < uVar21) {
          func_0x00011d26cbb0(xVar23,1);
          uVar21 = *(uint4 *)(pcVar8 + 0xcc0);
        }
        if (uVar21 != 0) {
          func_0x00011d26cbb0(uVar21,0);
        }
        pcRam000000011cdaf258[0x701] = pcRam000000011cdaf258[0x701] & 0x7f;
      }
    }
  }
code_r0x00011cdad3c0:
  if (pcRam000000011cdaf268[0xcf0] != '\0') {
    func_0x00011cd7bef0();
  }
  func_0x00011cd9a350(*puRam000000011cdaf388);
code_r0x00011cdacaac:
  xVar25 = xRam000000011cdaf270;
  cVar14 = func_0x00011d272180(xRam000000011cdaf270);
  if (cVar14 == '\0') {
    pcVar8 = pcRam000000011cdaf258;
    pcVar8[0x788] = '\0';
    pcVar8[0x789] = '\0';
    pcVar8[0x78a] = '\0';
    pcVar8[0x78b] = '\0';
  }
  else {
    if (((puRam000000011cdaf380[2] == 7 || puRam000000011cdaf380[2] == 10) && (puRam000000011cdaf380[0xcc] == 5)) &&
       (uVar21 = func_0x00011d272ca0(xVar25), 0x1e < uVar21)) {
      cVar14 = *(int4 *)(pcRam000000011cdaf258 + 0x788) == 0;
      uVar21 = *(int4 *)(pcRam000000011cdaf258 + 0x788) + 1;
      if (2 < uVar21) {
        uVar21 = 0;
      }
      *(uint4 *)(pcRam000000011cdaf258 + 0x788) = uVar21;
    }
    else {
      pcVar8 = pcRam000000011cdaf258;
      pcVar8[0x788] = '\0';
      pcVar8[0x789] = '\0';
      pcVar8[0x78a] = '\0';
      pcVar8[0x78b] = '\0';
    }
    xVar25 = func_0x00011d26c930(*(xunknown4 *)(pcRam000000011cdaf268 + 0xcc0),0xffffffff);
    func_0x00011d26cb30(xVar25,cVar14);
  }
  pcVar8 = pcRam000000011cdaf268;
  *pcRam000000011cdaf3d0 = pcRam000000011cdaf268[0x470];
  xVar23 = *(xunknown4 *)(pcVar8 + 0xb94);
  *piRam000000011cdaf3c8 = *(int4 *)(pcVar8 + 0xd38);
  pcVar8 = pcRam000000011cdaf258;
  *(xunknown4 *)(pcRam000000011cdaf258 + 0x76c) = *(xunknown4 *)(pcRam000000011cdaf258 + 0x768);
  xVar3 = *(xunknown4 *)(pcVar8 + 0x764);
  *(xunknown4 *)(pcVar8 + 0x764) = xVar23;
  *(xunknown4 *)(pcVar8 + 0x768) = xVar3;
  return;
}
