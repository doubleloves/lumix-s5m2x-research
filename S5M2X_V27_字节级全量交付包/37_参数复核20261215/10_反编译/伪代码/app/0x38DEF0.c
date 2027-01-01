
xunknown4 F_38DEF0(uint4 param_1)

{
  int4 *piVar1;
  char cVar2;
  char cVar3;
  uint1 uVar4;
  int4 iVar5;
  xunknown1 xVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  uint4 *puVar10;
  int8 iVar11;
  int8 *piVar12;
  xunknown1 xVar13;
  char cVar14;
  uint1 uVar15;
  xunknown2 xVar16;
  int2 iVar17;
  int2 iVar18;
  uint2 uVar19;
  int4 iVar20;
  uint4 uVar21;
  int4 iVar22;
  uint4 uVar23;
  uint4 uVar24;
  int4 iVar25;
  xunknown4 xVar26;
  uint4 uVar27;
  int2 *piVar28;
  uint1 *puVar29;
  uint8 uVar30;
  uint1 uVar31;
  bool bVar32;
  uint2 uVar33;
  uint2 uVar34;
  uint4 uStack_80;
  char cStack_52;
  xunknown1 xStack_51;
  xunknown1 axStack_50 [4];
  xunknown4 xStack_4c;
  xunknown4 xStack_48;
  xunknown4 xStack_44;
  uint4 uStack_40;
  int4 iStack_3c;
  int4 iStack_38;
  xunknown2 xStack_34;
  xunknown2 xStack_32;
  xunknown2 xStack_30;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  xunknown2 xStack_24;
  xunknown2 xStack_22;
  xunknown2 xStack_20;
  xunknown2 xStack_1e;
  uint4 uStack_1c;
  xunknown1 axStack_18 [24];
  
  func_0x00011cda33f0();
  func_0x00011cda3460();
  if ((param_1 != 0) && (*(uint2 *)(pcRam000000011cdc7468 + 0x534) <= *(uint2 *)(pcRam000000011cdc7468 + 0xaa))) {
    cVar14 = func_0x00011d1ccc40();
    if (((cVar14 == '\x01') || (iVar20 = func_0x00011d1b1130(), iVar20 == 2)) ||
       ((*(char *)(iRam000000011cdc7480 + 0xcf2) != '\0' && (cVar14 = func_0x00011d370a00(), cVar14 == '\0')))) {
      *puRam000000011cdc7470 = 0;
      *piRam000000011cdc7478 = 0;
      if ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a0) >> 4 & 1) == 0) {
        func_0x00011cdc3d40();
      }
      if (pcRam000000011cdc7468[0x5c2] != '\0') {
        func_0x00011cd4e4c0(5,pcRam000000011cdc7468 + 0x70c);
      }
      func_0x00011cdaab90();
      return 0;
    }
    cVar14 = func_0x00011d1cd020();
    if ((cVar14 == '\x01') && (*(int4 *)(pcRam000000011cdc7468 + 0x6f0) != 2)) {
      *puRam000000011cdc7470 = 0;
      *piRam000000011cdc7478 = 0;
      return 1;
    }
  }
  iVar20 = func_0x00011d1f0f30();
  iVar11 = iRam000000011cdc7480;
  if ((iVar20 != 0) || (((uint1)pcRam000000011cdc7468[0x6fa] >> 4 & 1) != 0)) {
    return 1;
  }
  if (*(int4 *)(iRam000000011cdc7480 + 0xca8) == 4) {
    *(uint1 *)(iRam000000011cdc7480 + 0xddc) = *(uint1 *)(iRam000000011cdc7480 + 0xddc) & 0xbf;
    cVar14 = *(char *)(iVar11 + 0xaa0);
    if (cVar14 == '\x02') {
      uVar15 = *(uint1 *)(iVar11 + 0xaa1) & 1;
    }
    else {
      if (cVar14 != '\a') {
        return 1;
      }
      uVar15 = func_0x00011d1ccc70();
    }
    if (uVar15 == 0) {
      return 1;
    }
    *(xunknown1 *)(iRam000000011cdc7480 + 0x16ac) = 0;
    func_0x00011d1f1d10(0x1b);
    return 1;
  }
  uVar21 = *puRam000000011cdc7470;
  if ((2 < uVar21 - 4) && ((uVar21 != 0 || (*piRam000000011cdc7478 == 2)))) {
    if (param_1 != 0) {
      if ((pcRam000000011cdc7468[0x5c2] != '\0') &&
         ((*piRam000000011cdc7490 == 3 || ((uVar21 == 2 && (*piRam000000011cdc7490 != 2)))))) {
        iVar20 = func_0x00011cd4e4c0(0,xRam000000011cdc7488);
        *piRam000000011cdc7490 = iVar20;
      }
      goto code_r0x00011cdc3f70;
    }
    bVar32 = false;
    if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) - 5U < 3) goto code_r0x00011cdc3f84;
code_r0x00011cdc4348:
    if (uVar21 != 7) goto code_r0x00011cdc4350;
    if ((param_1 == 2) && (1 < *(uint2 *)(pcRam000000011cdc7468 + 0x534))) {
code_r0x00011cdc4788:
      if (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01') {
code_r0x00011cdc48bc:
        pcVar7 = pcRam000000011cdc7468;
        if (((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0) {
          if (*(int4 *)(pcRam000000011cdc7468 + 0x6f0) == 2) {
code_r0x00011cdc4e18:
            func_0x00011cd9a150();
code_r0x00011cdc4e1c:
            uVar15 = func_0x00011cda7a80();
            *(uint1 *)(iRam000000011cdc7480 + 0xddc) =
                 *(uint1 *)(iRam000000011cdc7480 + 0xddc) & 0xfe | (uVar15 ^ 1) & 1;
            **(uint1 **)(pcRam000000011cdc7468 + 0x7c8) = **(uint1 **)(pcRam000000011cdc7468 + 0x7c8) | 1;
            if (param_1 == 0) goto code_r0x00011cdc4970;
          }
          else {
            cVar14 = func_0x00011cdaf5b0();
            *(xunknown4 *)(pcVar7 + 0x94) = *(xunknown4 *)(pcVar7 + 0x38);
            pcVar9 = pcRam000000011cdc7468;
            if ((*(int4 *)(pcVar7 + 0x5c8) == 2) && (*(char *)(iRam000000011cdc7480 + 0x470) == '\0')) {
              *pcVar7 = '\x01';
              pcVar7[0x560] = '\x01';
              *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x28);
              goto code_r0x00011cdc4e1c;
            }
            if ((cVar14 != '\x02' || param_1 != 2) || (299999 < *(uint4 *)(pcRam000000011cdc7468 + 0x538)))
            goto code_r0x00011cdc4e18;
            *pcRam000000011cdc7468 = '\x01';
            pcVar9[0x560] = '\x01';
            *(xunknown4 *)(pcVar9 + 0x57c) = *(xunknown4 *)(pcVar9 + 0x28);
            pcVar9[0x6fb] = pcVar9[0x6fb] | 0x20;
            uVar15 = func_0x00011cda7a80();
            *(uint1 *)(iRam000000011cdc7480 + 0xddc) =
                 *(uint1 *)(iRam000000011cdc7480 + 0xddc) & 0xfe | (uVar15 ^ 1) & 1;
            **(uint1 **)(pcVar9 + 0x7c8) = **(uint1 **)(pcVar9 + 0x7c8) | 1;
          }
          pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] | 8;
code_r0x00011cdc4970:
          if ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a0) >> 4 & 1) == 0) {
            func_0x00011cdc3d40();
          }
          *puRam000000011cdc7470 = 4;
          return 1;
        }
      }
code_r0x00011cdc4798:
      uVar21 = *puRam000000011cdc7470;
      goto code_r0x00011cdc3fe4;
    }
    cVar14 = func_0x00011cda7a80();
    if ((cVar14 == '\0') && (iVar20 = func_0x00011d1b1130(), iVar20 != 2)) {
      if (*(char *)(iRam000000011cdc7480 + 0xcf2) != '\0') {
        cVar14 = func_0x00011d370a00();
        uVar21 = *puRam000000011cdc7470;
        if (cVar14 != '\0') goto code_r0x00011cdc3fe4;
        goto code_r0x00011cdc4350;
      }
      goto code_r0x00011cdc4798;
    }
    uVar21 = *puRam000000011cdc7470;
code_r0x00011cdc4350:
    if (uVar21 != 0) goto code_r0x00011cdc4788;
    if ((*piRam000000011cdc7478 == 2) && (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01'))
    goto code_r0x00011cdc48bc;
code_r0x00011cdc4368:
    pcVar7 = pcRam000000011cdc7468;
    xVar16 = *(xunknown2 *)(iRam000000011cdc7498 + 0x5474);
    *(xunknown2 *)(pcRam000000011cdc7468 + 0xaa) = xVar16;
    *(xunknown2 *)(pcVar7 + 0xac) = xVar16;
    if ((*piRam000000011cdc7478 != 2) || ((pcVar7[0x706] & 1U) != 0)) {
      if (*(int4 *)(pcRam000000011cdc7468 + 0x6f0) == 2) {
        func_0x00011cdc0200(0);
      }
      else {
        func_0x00011cd9cc80();
        func_0x00011cd9cb70();
      }
      pcVar7 = pcRam000000011cdc7468;
      if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 0) {
        func_0x00011cd50fb0();
        func_0x00011cda3150();
        pcVar7[0x5d0] = '\0';
        pcVar7[0x5d1] = '\0';
        pcVar7[0x5d2] = '\0';
        pcVar7[0x5d3] = '\0';
      }
      else {
        *(int4 *)(pcRam000000011cdc7468 + 0x5d0) = *(int4 *)(pcRam000000011cdc7468 + 0x5cc);
      }
      func_0x00011cda3480();
      func_0x00011cd8b720();
      pcVar7 = pcRam000000011cdc7468;
      *(xunknown4 *)(pcRam000000011cdc7468 + 0x28) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x38);
      pcVar7[0x6fb] = pcVar7[0x6fb] & 0xdf;
      *pcRam000000011cdc74a0 = '\0';
      *pcRam000000011cdc74a8 = '\0';
      pcVar7[0x706] = pcVar7[0x706] & 0xfe;
    }
    iVar20 = func_0x00011cdc2e70();
    *piRam000000011cdc7478 = iVar20;
    pcVar7 = pcRam000000011cdc7468;
    if (iVar20 == 2) {
code_r0x00011cdc4e54:
      func_0x00011cd9a150();
      xVar26 = 1;
    }
    else if (iVar20 == 0) {
      if (*(int4 *)(pcRam000000011cdc7468 + 0x6f0) == 2) {
        iVar20 = func_0x00011d3709c0();
        if ((iVar20 != 3) && (iVar20 = func_0x00011d3709c0(), iVar20 != 4)) goto code_r0x00011cdc41d8;
        func_0x00011cd9c160();
        if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\b') {
          *(int2 *)(iRam000000011cdc74b0 + 0xe) =
               (int2)*(xunknown4 *)(pcRam000000011cdc7468 + 0x2c) - (int2)*(xunknown4 *)(pcRam000000011cdc7468 + 0x38)
          ;
          cVar14 = '\x03';
        }
        else {
          *(xunknown4 *)(pcRam000000011cdc7468 + 0x57c) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x2c);
          cVar14 = '\x01';
        }
        pcRam000000011cdc7468[0x560] = cVar14;
        xVar26 = 1;
        *piRam000000011cdc74b8 = -1;
        *puRam000000011cdc74c0 = 0;
        *puRam000000011cdc7470 = 9;
      }
      else {
        if (bVar32) goto code_r0x00011cdc4e54;
        cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
        if (cVar14 == '\b') {
          pcRam000000011cdc7468[0x560] = '\x03';
          *(uint4 *)(pcVar7 + 0x75c) = *(int4 *)(pcVar7 + 0x2c) - (int4)*pcVar7 * (uint4)*(uint2 *)(pcVar7 + 0x758);
          xVar26 = func_0x00011cd8b6d0();
          *(xunknown4 *)(pcVar7 + 0x75c) = xVar26;
          *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)xVar26 - (int2)*(xunknown4 *)(pcVar7 + 0x38);
          if (*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) < 0x3d) {
code_r0x00011cdc59f0:
            *puRam000000011cdc7470 = 2;
          }
          else {
            *puRam000000011cdc7470 = 0xb;
            *piRam000000011cdc74d0 = 0;
          }
        }
        else if (cVar14 == '\x01') {
          if (((pcRam000000011cdc7468[0xa9] != '\0') || (iVar20 = func_0x00011d3709c0(), iVar20 == 3)) ||
             (iVar20 = func_0x00011d3709c0(), iVar20 == 4)) goto code_r0x00011cdc59d8;
          pcVar7[0x560] = '\a';
          *(int2 *)(pcVar7 + 0x84) =
               -((int2)*pcVar7 * *(int2 *)(iRam000000011cdc7498 + 0x54ec) * *(int2 *)(pcVar7 + 0x14));
          *puRam000000011cdc7470 = 2;
        }
        else {
          piVar1 = (int4 *)(pcRam000000011cdc7468 + 0x2c);
          if (!(cVar14 == '\x02' || cVar14 == '\a')) {
            if (((*(int4 *)(pcRam000000011cdc7468 + 0x38) == *piVar1) ||
                (((uint1)pcRam000000011cdc7468[0x704] >> 6 & 1) != 0)) &&
               (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0')) {
              cVar14 = func_0x00011d1ad610();
              pcVar7 = pcRam000000011cdc7468;
              if (cVar14 == '\0') {
                pcRam000000011cdc7468[0x560] = '\x02';
                *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x30);
                *puRam000000011cdc7470 = 3;
                goto code_r0x00011cdc4474;
              }
            }
code_r0x00011cdc59d8:
            pcVar7 = pcRam000000011cdc7468;
            pcRam000000011cdc7468[0x560] = '\x01';
            *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x2c);
            goto code_r0x00011cdc59f0;
          }
          pcRam000000011cdc7468[0x560] = '\x02';
          puVar10 = puRam000000011cdc7470;
          *(int4 *)(pcVar7 + 0x57c) = *piVar1;
          *puVar10 = 3;
        }
code_r0x00011cdc4474:
        iVar11 = iRam000000011cdc74d8;
        pcVar7 = pcRam000000011cdc7468;
        *(xunknown4 *)(pcRam000000011cdc7468 + 0x540) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x538);
        xVar16 = *(xunknown2 *)(pcVar7 + 10);
        *(char *)(iVar11 + 0xfb6) = (char)xVar16;
        *(char *)(iVar11 + 0xfb7) = (char)((uint2)xVar16 >> 8);
        iVar17 = func_0x00011cd89bd0();
        if (iVar17 == 0) goto code_r0x00011cdc41e8;
        uVar21 = *(uint4 *)(pcVar7 + 0xc);
        uVar24 = func_0x00011cd89bd0();
        xVar16 = 0;
        if ((uVar24 & 0xffff) != 0) {
          xVar16 = (xunknown2)(uVar21 / (uVar24 & 0xffff));
        }
        *(char *)(iVar11 + 0xf98) = (char)xVar16;
        *(char *)(iVar11 + 0xf99) = (char)((uint2)xVar16 >> 8);
        xVar26 = 1;
      }
    }
    else {
      cVar14 = func_0x00011cdaf5b0();
      *(uint1 *)(iRam000000011cdc7480 + 0xddc) =
           *(uint1 *)(iRam000000011cdc7480 + 0xddc) & 0xfe | cVar14 == '\x02' & *(uint1 *)(iRam000000011cdc7480 + 1);
      pcVar7 = pcRam000000011cdc7468;
      pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] | 8;
      pcVar7[0x6f8] = pcVar7[0x6f8] | 8;
      if ((**(uint1 **)(pcVar7 + 0x7a0) >> 4 & 1) == 0) {
        func_0x00011cdc3d40();
      }
      func_0x00011cd9a150();
      pcVar7 = pcRam000000011cdc7468;
      if ((*(char *)(iRam000000011cdc7480 + 0xaa0) == '\x02' || *(char *)(iRam000000011cdc7480 + 0xaa0) == '\a') ||
         ((*(uint1 *)(iRam000000011cdc7480 + 0xde0) >> 1 & 1) == 0)) {
code_r0x00011cdc4c48:
        xVar26 = 1;
        *puRam000000011cdc7470 = 4;
      }
      else {
        pcRam000000011cdc7468[0x560] = '\x01';
        xVar26 = 1;
        *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x20);
        *puRam000000011cdc7470 = 6;
      }
    }
    goto code_r0x00011cdc41ec;
  }
code_r0x00011cdc3f70:
  if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) - 5U < 3) {
code_r0x00011cdc3f84:
    if ((*(int4 *)(iRam000000011cdc7480 + 0xd38) != 0) || (*puRam000000011cdc7470 != 0)) goto code_r0x00011cdc3fc0;
    if (*piRam000000011cdc7478 != 2) {
      if (*(int4 *)(iRam000000011cdc7480 + 0xd64) == 0) {
        return 0;
      }
      goto code_r0x00011cdc3fc0;
    }
    bVar32 = true;
  }
  else {
code_r0x00011cdc3fc0:
    bVar32 = false;
  }
  if (param_1 == 2) {
    if (*(uint2 *)(pcRam000000011cdc7468 + 0x534) < 2) goto code_r0x00011cdc410c;
code_r0x00011cdc3fd0:
    uVar21 = *puRam000000011cdc7470;
code_r0x00011cdc3fdc:
    if (2 < uVar21 - 4) goto code_r0x00011cdc4348;
  }
  else {
    if (param_1 == 0) goto code_r0x00011cdc3fd0;
code_r0x00011cdc410c:
    cVar14 = func_0x00011cda7a80();
    if (((cVar14 != '\0') || (iVar20 = func_0x00011d1b1130(), iVar20 == 2)) ||
       ((*(char *)(iRam000000011cdc7480 + 0xcf2) != '\0' && (cVar14 = func_0x00011d370a00(), cVar14 == '\0'))))
    goto code_r0x00011cdc3fd0;
    uVar21 = *puRam000000011cdc7470;
    if ((*(uint2 *)(pcRam000000011cdc7468 + 0xaa) < *(uint2 *)(pcRam000000011cdc7468 + 0x534)) ||
       (*(uint2 *)(pcRam000000011cdc7468 + 0xac) < *(uint2 *)(pcRam000000011cdc7468 + 0x53c)))
    goto code_r0x00011cdc3fdc;
  }
code_r0x00011cdc3fe4:
  puVar10 = puRam000000011cdc7470;
  pcVar7 = pcRam000000011cdc7468;
  if (uVar21 == 10) {
    if ((*(int4 *)(pcRam000000011cdc7468 + 0x6f0) == 1) && ((pcRam000000011cdc7468[0x706] & 1U) != 0)) {
      *piRam000000011cdc7478 = 0;
      *puVar10 = 0;
      func_0x00011cd9a150();
      pcVar7[0x706] = pcVar7[0x706] & 0xfe;
      uVar21 = *puVar10;
      goto code_r0x00011cdc3fec;
    }
code_r0x00011cdc41d8:
    uVar21 = F_38DD80();
    *puRam000000011cdc7470 = uVar21;
code_r0x00011cdc41e8:
    xVar26 = 1;
  }
  else {
code_r0x00011cdc3fec:
    pcVar9 = pcRam000000011cdc74a0;
    piVar1 = piRam000000011cdc7490;
    iVar11 = iRam000000011cdc7480;
    pcVar7 = pcRam000000011cdc7468;
    if (uVar21 == 5) {
      if (((*(uint1 *)(iRam000000011cdc7480 + 0xdde) & 2) == 0 || param_1 == 0) &&
         ((cVar14 = *pcRam000000011cdc74a8, cVar14 == '\0' || (*pcRam000000011cdc74a8 = cVar14 + -1, cVar14 == '\x01')
          ))) {
        if (pcRam000000011cdc7468[0x5c2] == '\0') {
          *piRam000000011cdc7490 = 2;
        }
        else {
          iVar20 = func_0x00011cd4e4c0(5,pcRam000000011cdc7468 + 0x70c);
          *piRam000000011cdc7490 = iVar20;
        }
        if (*(char *)(iRam000000011cdc7480 + 0xd68) == '\x05') {
          cVar14 = func_0x00011cdc0000();
          pcVar7 = pcRam000000011cdc7468;
          if (cVar14 != '\0') {
            pcRam000000011cdc7468[0x706] = pcRam000000011cdc7468[0x706] | 2;
            cVar14 = func_0x00011cdc0110();
            if (cVar14 != '\0') {
              pcVar7[0x706] = pcVar7[0x706] | 0x20;
            }
          }
        }
        func_0x00011cdaab90();
        if (*piRam000000011cdc7490 == 2) {
code_r0x00011cdc4cc0:
          if (param_1 != 0) {
            *(uint1 *)(iRam000000011cdc7480 + 0xdde) = *(uint1 *)(iRam000000011cdc7480 + 0xdde) | 4;
          }
          xVar26 = 0;
          *puRam000000011cdc7470 = 0;
          *piRam000000011cdc7478 = 0;
          goto code_r0x00011cdc41ec;
        }
      }
      goto code_r0x00011cdc41e8;
    }
    if (uVar21 < 6) {
      if (uVar21 == 2) {
        if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\x01') {
          if ((pcRam000000011cdc7468[0xa8] == '\0') && (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 0)) {
            *(int4 *)(pcRam000000011cdc7468 + 0x540) =
                 *(int4 *)(pcRam000000011cdc7468 + 0x538) - *(int4 *)(pcRam000000011cdc7468 + 0x540);
          }
          pcVar7 = pcRam000000011cdc7468;
          pcRam000000011cdc7468[0x560] = '\a';
          *(int2 *)(pcVar7 + 0x84) = (int2)*pcVar7 * *(int2 *)(pcVar7 + 0x14);
          xVar26 = 1;
          *(xunknown4 *)(pcVar7 + 0x2c) = *(xunknown4 *)(pcVar7 + 0x38);
          *puRam000000011cdc7470 = 3;
          goto code_r0x00011cdc41ec;
        }
        if (((((((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0) &&
              (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01')) && (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0')
             ) && ((cVar14 = func_0x00011d1ad610(), cVar14 == '\0' && (*piRam000000011cdc7490 == 2)))) &&
           (cVar14 = func_0x00011cda9a30(), cVar14 != '\0')) {
          if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 3) {
            if (*(char *)(iRam000000011cdc7480 + 0x2f32) != '\x01') goto code_r0x00011cdc41e8;
          }
          else if (pcRam000000011cdc7468[0xa8] == '\0' && *(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 0) {
            *(int4 *)(pcRam000000011cdc7468 + 0x540) =
                 *(int4 *)(pcRam000000011cdc7468 + 0x538) - *(int4 *)(pcRam000000011cdc7468 + 0x540);
          }
          if (((uint1)pcRam000000011cdc7468[0x6fb] >> 3 & 1) != 0) {
            pcVar7 = pcRam000000011cdc7468;
            pcVar7[0x53c] = '\0';
            pcVar7[0x53d] = '\0';
            *(uint1 *)(iRam000000011cdc7480 + 0xddc) = *(uint1 *)(iRam000000011cdc7480 + 0xddc) | 0x40;
          }
          pcVar7 = pcRam000000011cdc7468;
          if ((*(char *)(iRam000000011cdc7480 + 0xaa0) != '\b') || (pcRam000000011cdc7468[0x784] != '\0')) {
            pcRam000000011cdc7468[0x560] = '\x02';
            *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x30);
          }
          xVar26 = 1;
          *puRam000000011cdc7470 = 3;
          goto code_r0x00011cdc41ec;
        }
      }
      else if (uVar21 < 3) {
        if (uVar21 == 0) goto code_r0x00011cdc4368;
        if (((uVar21 == 1) && (((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0)) &&
           (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01')) {
          cVar14 = func_0x00011d1ccd70();
          pcVar7 = pcRam000000011cdc7468;
          if (cVar14 == '\0') {
            if (*(char *)(iVar11 + 0xaa0) == '\b') {
              pcRam000000011cdc7468[0x560] = '\x03';
              cVar14 = func_0x00011d1cec70();
              if ((((cVar14 == '\x01') && (pcVar7[0x564] == '\x03')) && (*(int2 *)(pcVar7 + 0x572) < 0)) ||
                 (((cVar14 = func_0x00011d1cecc0(), cVar14 == '\x01' && (pcRam000000011cdc7468[0x564] == '\x03')) &&
                  (0 < *(int2 *)(pcRam000000011cdc7468 + 0x572))))) {
                iVar17 = (int2)((uint4)*(uint2 *)(pcRam000000011cdc7468 + 0x758) * (int4)*pcRam000000011cdc7468);
                *(uint4 *)(pcRam000000011cdc7468 + 0x2c) =
                     *(int4 *)(pcRam000000011cdc7468 + 0x38) +
                     (uint4)*(uint2 *)(pcRam000000011cdc7468 + 0x758) * (int4)*pcRam000000011cdc7468;
              }
              else {
                iVar17 = (int2)*(xunknown4 *)(pcRam000000011cdc7468 + 0x2c) -
                         (int2)*(xunknown4 *)(pcRam000000011cdc7468 + 0x38);
              }
              *(int2 *)(iRam000000011cdc74b0 + 0xe) = iVar17;
              xVar26 = 1;
              *puRam000000011cdc7470 = 2;
            }
            else {
              pcRam000000011cdc7468[0x560] = '\x01';
              xVar26 = 1;
              *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x2c);
            }
            goto code_r0x00011cdc41ec;
          }
        }
      }
      else if (uVar21 == 3) {
        cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
        if ((cVar14 == '\x01') && (pcRam000000011cdc7468[0x86] != '\0')) {
          pcRam000000011cdc7468[0x86] = pcRam000000011cdc7468[0x86] + -1;
          xVar26 = 1;
          goto code_r0x00011cdc41ec;
        }
        uVar15 = pcRam000000011cdc7468[5];
        if (uVar15 == 3) {
          if (*(char *)(iRam000000011cdc7480 + 0x2f32) != '\x01') goto code_r0x00011cdc4d80;
          if (cVar14 != '\x01' || pcRam000000011cdc7468[0x86] == '\0') {
            *(int2 *)(pcRam000000011cdc7468 + 6) = *(int2 *)(pcRam000000011cdc7468 + 6) + 1;
            cVar14 = func_0x00011cd899a0();
            if ((cVar14 != '\0') && ((pcVar7[0x6f8] & 1U) == 0)) {
              func_0x00011cda1aa0(1,0);
            }
            if (((**(uint1 **)(pcRam000000011cdc7468 + 0x730) >> 2 & 1) == 0) ||
               (*(uint2 *)(pcRam000000011cdc7468 + 6) < 2)) {
code_r0x00011cdc5ff0:
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
              if (cVar14 != '\x01') goto code_r0x00011cdc51f8;
              if (*(int2 *)(pcRam000000011cdc7468 + 6) == 1) {
                *puRam000000011cdc74e0 = 0;
                *puRam000000011cdc74e8 = 0;
              }
code_r0x00011cdc6028:
              if (*(int4 *)(pcRam000000011cdc7468 + 0x40) != -0x800000) {
                iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x3c) - *(int4 *)(pcRam000000011cdc7468 + 0x40);
                iVar20 = -iVar25;
                if (-1 < iVar25) {
                  iVar20 = iVar25;
                }
                if ((int4)(uint4)*(uint2 *)(pcRam000000011cdc7468 + 10) < iVar20) {
                  *(int2 *)(pcRam000000011cdc7468 + 10) = (int2)iVar20;
                }
              }
              pcVar7 = pcRam000000011cdc7468;
              cVar14 = (char)*(xunknown2 *)(iRam000000011cdc7498 + 0x54ee);
              pcRam000000011cdc7468[0x86] = cVar14;
              uVar34 = *(uint2 *)(pcVar7 + 0x71a);
              if (1 < uVar34) {
                pcVar7[0x86] = cVar14 + (char)uVar34 + -1;
              }
code_r0x00011cdc6088:
              cVar14 = func_0x00011cda5ba0();
              if (cVar14 == '\0') {
                uVar15 = *(uint1 *)(iRam000000011cdc7498 + 0x54b8);
              }
              else {
code_r0x00011cdc6170:
                uVar15 = *(uint1 *)(iRam000000011cdc7498 + 0x54b9);
              }
              uVar21 = (uint4)uVar15;
              func_0x00011d272ca0(*piRam000000011cdc74c8 + 0x20);
              cVar14 = func_0x00011cda37c0();
              if (cVar14 == '\0') {
                uVar21 = uVar21 + 1;
                if (1 < *(uint2 *)(pcRam000000011cdc7468 + 0x71a)) goto code_r0x00011cdc60d8;
              }
              else if ((1 < *(uint2 *)(pcRam000000011cdc7468 + 0x71a)) && (uVar21 != 0)) {
code_r0x00011cdc60d8:
                uVar21 = uVar21 - 1 & 0xffff;
              }
              if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 6) {
code_r0x00011cdc62e0:
                uVar24 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b7);
              }
              else {
                if ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a8) >> 3 & 1) == 0) {
                  if (((uint1)pcRam000000011cdc7468[0x6fb] >> 4 & 1) != 0) goto code_r0x00011cdc62e0;
                  if (((uint1)pcRam000000011cdc7468[0x6fa] >> 1 & 1) == 0) goto code_r0x00011cdc6110;
                }
                else {
                  if (((uint1)pcRam000000011cdc7468[0x6fa] >> 1 & 1) == 0) {
                    if ((uint1)pcRam000000011cdc7468[0xaf] < 2) {
                      uVar24 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b5);
                    }
                    else {
code_r0x00011cdc6110:
                      uVar24 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b4);
                    }
                    goto code_r0x00011cdc611c;
                  }
                  if (((uint1)pcRam000000011cdc7468[0x6fb] >> 4 & 1) != 0) goto code_r0x00011cdc62e0;
                }
                uVar24 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54bb);
              }
code_r0x00011cdc611c:
              uStack_80 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b6);
              uVar34 = *(uint2 *)(iRam000000011cdc7498 + 0x54b0);
              uVar33 = *(uint2 *)(iRam000000011cdc7498 + 0x54b2);
              if (*(char *)((int8)piRam000000011cdc74c8 + 0xc) == '\x02') {
                if (uVar34 != 0) {
                  uVar34 = uVar34 - 1;
                }
                if (uVar33 != 0) {
                  uVar33 = uVar33 - 1;
                }
              }
            }
            else {
              if ((*pcRam000000011cdc74f0 == '\0') &&
                 ((*pcRam000000011cdc7508 == '\0' && ((*(uint1 *)(iRam000000011cdc7480 + 0x8d0) & 1) != 0)))) {
                cVar14 = func_0x00011cdaf680();
                pcVar7 = pcRam000000011cdc7468;
                if (((cVar14 == '\0') &&
                    (((char)piRam000000011cdc74c8[0x1b] == '\0' &&
                     ((*(char *)(iRam000000011cdc7510 + 0x10b) != '\x02' ||
                      (*(uint2 *)(iRam000000011cdc7510 + 0x1b4) < 0xb4)))))) &&
                   ((*(char *)(iRam000000011cdc7510 + 0x10a) != '\x01' ||
                    (*(int4 *)(iRam000000011cdc7480 + 0x175c) != 1)))) {
                  iVar20 = *(int4 *)(pcRam000000011cdc7468 + 0x38);
                  iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x3c);
                  uVar24 = iVar20 - iVar25;
                  uVar21 = -uVar24;
                  if (-1 < (int4)uVar24) {
                    uVar21 = uVar24;
                  }
                  iVar22 = *(int4 *)((int8)piRam000000011cdc74c8 + 0x6c);
                  iVar5 = 0;
                  if (iVar22 != 0) {
                    iVar5 = (int4)(((*(int4 *)(piRam000000011cdc7518 +
                                              (uint8)(uint1)pcRam000000011cdc7468[0x8e] * 0x1e6 + 0x1b6) +
                                    *(int4 *)((int8)piRam000000011cdc74c8 + 0x74)) - iVar22) * uVar21) / iVar22;
                  }
                  if (*(uint2 *)(pcRam000000011cdc7468 + 10) >> 1 < uVar21) {
                    if ((**(uint1 **)(pcRam000000011cdc7468 + 0x740) & 1) == 0) {
code_r0x00011cdc5f0c:
                      *(int4 *)(pcRam000000011cdc7468 + 0x72c) = iVar20;
                      xStack_4c = 2;
                      xStack_48 = func_0x00011cd76ac0(*piRam000000011cdc74c8);
                      xStack_44 = 8;
                      if (*pcVar7 == '\x01') {
                        iStack_3c = iVar25 + iVar5;
                        iStack_38 = *(int4 *)(pcVar7 + 0x38) + iVar5;
                      }
                      else {
                        iStack_38 = iVar25 - iVar5;
                        iStack_3c = *(int4 *)(pcVar7 + 0x38) - iVar5;
                      }
                      uStack_40 = (uint4)(*pcVar7 == '\x01');
                      xStack_34 = func_0x00011cda53c0(iStack_38 - iStack_3c);
                      piVar12 = piRam000000011cdc74c8;
                      iVar11 = iRam000000011cdc7480;
                      pcVar7 = pcRam000000011cdc7468;
                      xStack_32 = 0;
                      xStack_30 = 0;
                      if (*(uint2 *)(pcRam000000011cdc7468 + 0x71a) != 0) {
                        xStack_30 = (xunknown2)
                                    (((uint4)*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) << 5) /
                                    (uint4)*(uint2 *)(pcRam000000011cdc7468 + 0x71a));
                      }
                      xStack_2c = func_0x00011cd76a70(*(xunknown4 *)(iRam000000011cdc7480 + 0xcc4),2);
                      xStack_28 = func_0x00011cd76a70(*(xunknown4 *)(iVar11 + 0xcc4),1);
                      xStack_24 = 0;
                      xStack_22 = *(xunknown2 *)(iVar11 + 0x144a);
                      xStack_20 = *(xunknown2 *)(pcVar7 + 0x70e);
                      xStack_1e = *(xunknown2 *)(pcVar7 + 0x70c);
                      uStack_1c = (uint1)pcVar7[0x705] >> 2 & 1;
                      func_0x00011cda5510(piVar12,axStack_18);
                      *pcRam000000011cdc74f0 = '\x01';
                      func_0x00011cd768b0(axStack_50);
                    }
                    else if (*pcRam000000011cdc7468 == '\x01') {
                      if (*(int4 *)(pcRam000000011cdc7468 + 0x28) < iVar20 + iVar5) goto code_r0x00011cdc5f0c;
                    }
                    else if ((*pcRam000000011cdc7468 == -1) &&
                            (iVar20 - iVar5 < *(int4 *)(pcRam000000011cdc7468 + 0x28))) goto code_r0x00011cdc5f0c;
                  }
                }
                goto code_r0x00011cdc5ff0;
              }
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
              if (cVar14 == '\x01') goto code_r0x00011cdc6028;
code_r0x00011cdc51f8:
              if (cVar14 != '\b') {
                if (cVar14 != '\x06') goto code_r0x00011cdc6088;
                goto code_r0x00011cdc6170;
              }
              uVar21 = (*(uint2 *)(pcRam000000011cdc7468 + 0x71a) < 2) + 3;
              if ((*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 6) ||
                 (((uint1)pcRam000000011cdc7468[0x6fb] >> 4 & 1) != 0)) {
                uVar24 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b7);
              }
              else {
                uVar24 = 0xb;
              }
              uStack_80 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b6);
              cVar14 = func_0x00011cda9b50();
              if ((cVar14 == '\0') && (pcRam000000011cdc7468[0x784] != '\0')) {
                uVar34 = 4;
              }
              else {
                uVar34 = *(uint2 *)(iRam000000011cdc7498 + 0x54b0);
                if ((*(char *)((int8)piRam000000011cdc74c8 + 0xc) == '\x02') && (uVar34 != 0)) {
                  uVar34 = uVar34 - 1;
                }
              }
              uVar33 = *(uint2 *)(iRam000000011cdc7498 + 0x54b2);
            }
            func_0x00011cda3180();
            func_0x00011cd9d2b0();
            if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\x01') {
              *(xunknown2 *)(pcRam000000011cdc7468 + 0x1c) = *(xunknown2 *)(pcRam000000011cdc7468 + 0x88);
            }
            else {
              xVar16 = func_0x00011cd89bd0();
              *(xunknown2 *)(pcRam000000011cdc7468 + 0x1c) = xVar16;
            }
            pcVar7 = pcRam000000011cdc7468;
            iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x3c) - *(int4 *)(pcRam000000011cdc7468 + 0x40);
            iVar20 = -iVar25;
            if (-1 < iVar25) {
              iVar20 = iVar25;
            }
            xVar16 = 0;
            if (iVar20 != 0) {
              xVar16 = (xunknown2)((int4)((*(uint2 *)(pcRam000000011cdc7468 + 0x1c) & 0xff) << 8) / iVar20);
            }
            *(xunknown2 *)(pcRam000000011cdc7468 + 0x1c) = xVar16;
            func_0x00011cd9e110(0);
            func_0x00011cd9f940(0);
            uVar23 = func_0x00011cda02f0(0);
            if (*(int4 *)(iRam000000011cdc7528 + (int8)(int4)(uint4)*puRam000000011cdc7520 * 0x30c8) == 2) {
              func_0x00011cda3870(2,iRam000000011cdc7528 + (uint8)*puRam000000011cdc7520 * 0x30c8);
              cVar14 = func_0x00011cda5360(iRam000000011cdc7528 + (uint8)*puRam000000011cdc7520 * 0x30c8);
              *puRam000000011cdc74f8 = 1;
              if ((**(uint1 **)(pcVar7 + 0x740) & 1) == 0) {
                *pcRam000000011cdc74f0 = '\0';
              }
            }
            else {
              cVar14 = '\0';
            }
            cVar2 = (char)uVar33;
            if (uVar23 == 0) {
              if (((uint1)pcRam000000011cdc7468[0xa8] < 2) &&
                 ((pcRam000000011cdc7468[0xaf] == '\0' ||
                  ((((*(uint2 *)(piRam000000011cdc74c8 + 1) & 0xbfff) != 1 && (*pcRam000000011cdc7468 == -1)) &&
                   (iVar20 = func_0x00011d3709c0(), iVar20 != 4)))))) {
                pcVar9 = pcRam000000011cdc7500;
                iVar11 = iRam000000011cdc7480;
                pcVar7 = pcRam000000011cdc7468;
                if ((1 < (uint1)pcRam000000011cdc7468[4]) || (*(char *)(iRam000000011cdc7480 + 0x144e) != '\0'))
                goto code_r0x00011cdc5310;
                uVar15 = 0;
                if (*puRam000000011cdc74f8 == 0) goto code_r0x00011cdc7050;
                if ((*pcRam000000011cdc7500 != '\0') ||
                   ((int4)*(char *)(iRam000000011cdc7530 + 0x14) + (int4)*pcRam000000011cdc7468 != 0))
                goto code_r0x00011cdc5508;
                **(uint1 **)(pcRam000000011cdc7468 + 0x7d8) = **(uint1 **)(pcRam000000011cdc7468 + 0x7d8) | 0x80;
                *pcVar9 = '\x01';
                if (*pcVar7 == '\x01') {
                  if ((uint1)pcVar7[4] < 2) {
                    uVar23 = 3;
                    goto code_r0x00011cdc6444;
                  }
                  if (*(int4 *)(iVar11 + 0xd64) != 3) goto code_r0x00011cdc6a14;
                  uVar23 = 3;
                  goto code_r0x00011cdc551c;
                }
                if ((*(int4 *)(iVar11 + 0xd64) == 3) && (*(int4 *)(pcVar7 + 0x5cc) == 0)) {
                  uVar15 = 0;
                  uVar23 = 3;
                  goto code_r0x00011cdc5340;
                }
code_r0x00011cdc6a14:
                cVar14 = *(char *)(iVar11 + 0xaa0);
code_r0x00011cdc5374:
                pcVar7 = pcRam000000011cdc7468;
                pcRam000000011cdc7468[0x6fa] = pcRam000000011cdc7468[0x6fa] & 0xfe;
                if (uVar33 < (uint1)pcVar7[8]) {
                  pcVar7[8] = cVar2;
                }
                pcVar7 = pcRam000000011cdc7468;
                cVar2 = pcRam000000011cdc7468[0xa8];
                pcRam000000011cdc7468[0xa8] = cVar2 + 1U;
                if ((*(uint1 *)(*(int8 *)(pcVar7 + 0x7b8) + 1) >> 6 & 1) == 0) {
                  uVar23 = ((uint2)(uint1)(cVar2 + 1U) <= *(uint2 *)(iRam000000011cdc7498 + 0x5494)) + 2;
                }
                else {
                  uVar23 = 3;
                }
                if (*pcRam000000011cdc7468 == '\x01') {
                  if (((uint1)pcRam000000011cdc7468[0x6fa] >> 2 & 1) != 0) {
                    pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] | 0x40;
                  }
                }
                else if ((*pcRam000000011cdc7468 == -1) && (((uint1)pcRam000000011cdc7468[0x6fa] >> 3 & 1) != 0)) {
                  pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] | 0x80;
                }
code_r0x00011cdc53f8:
                if (uVar23 == 1) goto code_r0x00011cdc5600;
                if ((int4)uVar23 < 2) {
                  if (uVar23 == 0) goto code_r0x00011cdc4d80;
                }
                else {
                  if (uVar23 == 2) goto code_r0x00011cdc5530;
                  if (uVar23 == 3) goto code_r0x00011cdc5414;
                }
                goto code_r0x00011cdc41e8;
              }
code_r0x00011cdc5310:
              uVar15 = 0;
code_r0x00011cdc5314:
              if (*puRam000000011cdc74f8 != 0) {
                if ((*(int4 *)(iRam000000011cdc7480 + 0xd64) != 3) ||
                   (uVar23 = 0, *(int4 *)(pcRam000000011cdc7468 + 0x5cc) != 0)) {
code_r0x00011cdc7050:
                  cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
                  goto code_r0x00011cdc6670;
                }
code_r0x00011cdc5340:
                if ((((*(uint1 *)(*(int8 *)(pcRam000000011cdc7468 + 0x7b8) + 1) >> 1 & 1) != 0) &&
                    (func_0x00011cea99b0(&cStack_52,&xStack_51), cVar14 != '\0')) &&
                   ((cStack_52 == '\0' ||
                    (*(int2 *)(pcRam000000011cdc7468 + 0x718) < *(int2 *)(iRam000000011cdc7498 + 0x5486))))) {
                  pcRam000000011cdc7468[0x705] = pcRam000000011cdc7468[0x705] | 8;
                  uVar23 = 2;
                }
                goto code_r0x00011cdc5350;
              }
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
code_r0x00011cdc6670:
              if ((*(uint2 *)(iRam000000011cdc7480 + 0xde0) & 0x202) != 0 || cVar14 == '\a')
              goto code_r0x00011cdc6688;
              if ((((cVar14 != '\b') || (cVar14 = func_0x00011cda9b50(), cVar14 != '\0')) ||
                  (pcRam000000011cdc7468[0x784] == '\0')) && (*(char *)(iRam000000011cdc7480 + 0xaa0) != '\x02')) {
                if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\b') {
                  cVar14 = func_0x00011cda9b20();
                  if ((cVar14 == '\0') ||
                     (((*pcRam000000011cdc7468 != -1 || (uVar19 = func_0x00011d1cc620(), 1 < uVar19)) &&
                      ((*pcRam000000011cdc7468 != '\x01' || (uVar19 = func_0x00011d1cc620(), uVar19 < 0x1d)))))) {
                    uVar23 = uVar21 + uStack_80;
                  }
                  else {
                    uVar23 = uVar21 + uStack_80;
                    if (1 < uVar21) {
                      uVar23 = uVar21 - 1;
                    }
                  }
                  uVar23 = uVar23 & 0xffff;
                  uVar4 = pcRam000000011cdc7468[4];
                  if (1 < uVar4) {
                    if (uVar4 == 3) goto code_r0x00011cdc68b0;
                    goto code_r0x00011cdc6688;
                  }
code_r0x00011cdc6aa0:
                  if (((pcRam000000011cdc7468[0x6fa] & (uVar4 ^ 0xff) & 1) == 0) ||
                     ((uint1)pcRam000000011cdc7468[8] != uVar33)) {
code_r0x00011cdc6ab0:
                    cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
                    if ((uVar21 <= uVar23) || (cVar14 == '\x01')) goto code_r0x00011cdc70e8;
code_r0x00011cdc6ac8:
                    if (*(char *)(iRam000000011cdc7480 + 0xb7e) == '\0') {
                      if (pcRam000000011cdc7468[4] == '\x01') {
                        if (cVar14 == '\b') {
                          *piRam000000011cdc7548 =
                               *(int4 *)(pcRam000000011cdc7468 + 0x80) + *(int4 *)(pcRam000000011cdc7468 + 0x38);
                        }
                        else {
                          *piRam000000011cdc7548 =
                               *(int4 *)(pcRam000000011cdc7468 + 0x38) +
                               (int4)*pcRam000000011cdc7468 * (uint4)*(uint2 *)(pcRam000000011cdc7468 + 10);
                        }
                      }
code_r0x00011cdc6b08:
                      pcVar7 = pcRam000000011cdc7468;
                      pcRam000000011cdc7468[4] = '\x02';
                      puVar29 = *(uint1 **)(pcVar7 + 2000);
                      *puVar29 = *puVar29 | 0x20;
                      func_0x00011cd8b880(3);
                      func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                      pcVar7[0x560] = '\x02';
                    }
                    goto code_r0x00011cdc6688;
                  }
                  if (*(char *)(iRam000000011cdc7480 + 0xaa0) != '\b') {
                    uVar19 = *(uint2 *)(pcRam000000011cdc7468 + 10);
                    iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x3c) - *(int4 *)(pcRam000000011cdc7468 + 0x38);
                    iVar20 = -iVar25;
                    if (-1 < iVar25) {
                      iVar20 = iVar25;
                    }
                    uVar27 = func_0x00011cd89bd0();
                    if ((int4)(((uint4)*(uint2 *)(iRam000000011cdc7498 + 0x54d0) * (uVar27 & 0xffff)) / 10 +
                              (uint4)uVar19) < iVar20) {
                      *piRam000000011cdc7548 = *(int4 *)(pcRam000000011cdc7468 + 0x38);
                    }
                    goto code_r0x00011cdc6ab0;
                  }
                  if ((uint4)*(uint2 *)(pcRam000000011cdc7468 + 6) <= *puRam000000011cdc74e8 + 2) {
                    *piRam000000011cdc7548 = *(int4 *)(pcRam000000011cdc7468 + 0x38);
                  }
                  cVar14 = '\b';
                  if (uVar23 < uVar21) goto code_r0x00011cdc6ac8;
code_r0x00011cdc70e8:
                  pcVar7 = pcRam000000011cdc7468;
                  if ((pcRam000000011cdc7468[4] == '\x01') &&
                     ((uVar15 != 0 || 2 < (uint1)pcRam000000011cdc7468[0xaf] || (uVar23 < uVar21 + 1)))) {
                    cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
                    if (*(char *)(iRam000000011cdc7480 + 0xb7e) == '\0') {
                      *puRam000000011cdc74e8 = *(uint2 *)(pcRam000000011cdc7468 + 6);
                      pcVar9 = pcRam000000011cdc7468;
                      if (cVar14 == '\b') {
                        iVar20 = *(int4 *)(pcVar7 + 0x80);
                      }
                      else {
                        iVar20 = (int4)*pcVar7 * (uint4)*(uint2 *)(pcVar7 + 10);
                      }
                      *piRam000000011cdc7548 = *(int4 *)(pcVar7 + 0x38) + iVar20;
                      **(uint1 **)(pcVar9 + 2000) = **(uint1 **)(pcVar9 + 2000) | 0x80;
                      pcVar9[4] = '\0';
                      pcVar9[8] = cVar2;
                      func_0x00011cd8b880(0);
                      func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                      pcVar9[0x560] = '\x02';
                    }
                    goto code_r0x00011cdc6688;
                  }
                  cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
                  if (((int4)(((uint4)*(uint2 *)(pcRam000000011cdc7468 + 6) - (uint4)*puRam000000011cdc74e0) -
                             (uint4)*puRam000000011cdc74e8) < (int4)uVar24 || uVar23 <= uStack_80) ||
                     (*(uint4 *)(pcRam000000011cdc7468 + 0x10) <= *(uint4 *)(pcRam000000011cdc7468 + 0xc)))
                  goto code_r0x00011cdc6688;
                  if (cVar14 != '\b') {
                    if (uVar15 != 0) goto code_r0x00011cdc6698;
code_r0x00011cdc7150:
                    if ((char)piRam000000011cdc74c8[0x1b] == '\0') {
                      if (((uint1)pcRam000000011cdc7468[0x6fa] >> 1 & 1) == 0) {
code_r0x00011cdc71b4:
                        if (*(char *)(iRam000000011cdc7480 + 0xb7e) == '\0') {
                          *puRam000000011cdc74e8 = *(uint2 *)(pcRam000000011cdc7468 + 6);
                          *puRam000000011cdc74e0 = 0;
                          uVar15 = pcRam000000011cdc7468[8];
                          uVar19 = (uint2)uVar15;
                          if (((uint1)pcRam000000011cdc7468[0xaf] < 3) && ((int2)piRam000000011cdc74c8[1] != 9)) {
                            if ((cVar14 == '\b') && (uVar33 <= uVar19)) {
code_r0x00011cdc7298:
                              pcRam000000011cdc7468[8] = uVar15 + 1;
                            }
                            else {
                              if (((**(uint1 **)(pcRam000000011cdc7468 + 0x7a8) >> 4 & 1) == 0) ||
                                 (((uint2)(uVar19 + 1) == uVar33 && (cVar14 = func_0x00011cda7750(0), cVar14 == '\0'))
                                 )) {
                                uVar15 = pcRam000000011cdc7468[8];
                                goto code_r0x00011cdc7298;
                              }
                              pcRam000000011cdc7468[8] = pcRam000000011cdc7468[8] + '\x02';
                            }
                            if (uVar34 < (uint1)pcRam000000011cdc7468[8]) {
                              pcRam000000011cdc7468[8] = (char)uVar34;
                            }
                          }
                          else if (uVar19 < uVar33) {
                            pcRam000000011cdc7468[8] = uVar15 + 1;
                          }
                          pcVar7 = pcRam000000011cdc7468;
                          if (uVar33 < (uint1)pcRam000000011cdc7468[8]) {
                            pcRam000000011cdc7468[0x6fa] = pcRam000000011cdc7468[0x6fa] | 1;
                            pcVar7[4] = '\x01';
                            puVar29 = *(uint1 **)(pcVar7 + 2000);
                            *puVar29 = *puVar29 | 0x10;
                          }
                          func_0x00011cd8b880(0);
                          goto code_r0x00011cdc6950;
                        }
                      }
                      else {
                        cVar2 = *pcRam000000011cdc7468;
                        iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x2c) +
                                 (uint4)*(uint2 *)(pcRam000000011cdc7468 + 10) * (int4)cVar2 * uVar24;
                        iVar20 = *(int4 *)(pcRam000000011cdc7468 + 0x20);
                        if (*(int4 *)(pcRam000000011cdc7468 + 0x20) < iVar25) {
                          iVar20 = iVar25;
                        }
                        iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x24);
                        if (iVar20 < *(int4 *)(pcRam000000011cdc7468 + 0x24)) {
                          iVar25 = iVar20;
                        }
                        if (cVar2 == 1) {
                          if (iVar25 <= *(int4 *)(pcRam000000011cdc7468 + 0x38)) goto code_r0x00011cdc71b4;
                        }
                        else if ((cVar2 == -1) && (*(int4 *)(pcRam000000011cdc7468 + 0x38) <= iVar25))
                        goto code_r0x00011cdc71b4;
                      }
                    }
                    goto code_r0x00011cdc6688;
                  }
                  if (((uint1)pcRam000000011cdc7468[8] < uVar34) && (uVar15 == 0)) goto code_r0x00011cdc7150;
                }
                else {
                  iVar25 = *(int4 *)(pcRam000000011cdc7468 + 0x30) - *(int4 *)(pcRam000000011cdc7468 + 0x3c);
                  iVar20 = -iVar25;
                  if (-1 < iVar25) {
                    iVar20 = iVar25;
                  }
                  uVar23 = 0;
                  if (*(uint2 *)(pcRam000000011cdc7468 + 10) != 0) {
                    uVar23 = iVar20 / (int4)(uint4)*(uint2 *)(pcRam000000011cdc7468 + 10);
                  }
                  uVar23 = uVar23 & 0xffff;
                  uVar4 = pcRam000000011cdc7468[4];
                  if (uVar4 < 2) goto code_r0x00011cdc6aa0;
                  if (uVar4 != 3) goto code_r0x00011cdc6698;
code_r0x00011cdc68b0:
                  uVar34 = *puRam000000011cdc74e0;
                  *puRam000000011cdc74e0 = uVar34 + 1;
                  pcVar7 = pcRam000000011cdc7468;
                  if (*(char *)(iRam000000011cdc7480 + 0xb7e) != '\0') goto code_r0x00011cdc6688;
                  if (uVar23 < uVar21) goto code_r0x00011cdc6b08;
                  if (uVar23 <= *(uint1 *)(iRam000000011cdc7498 + 0x54ba) || (uint2)(uVar34 + 1) < 2)
                  goto code_r0x00011cdc6688;
                  **(uint1 **)(pcRam000000011cdc7468 + 2000) = **(uint1 **)(pcRam000000011cdc7468 + 2000) | 0x40;
                  pcVar7[4] = '\0';
                  if (uVar33 < (uint1)pcVar7[8]) {
                    pcVar7[8] = cVar2;
                  }
                  if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\b') {
                    *puRam000000011cdc74e8 = *(uint2 *)(pcRam000000011cdc7468 + 6);
                  }
                  func_0x00011cd8b880(0);
code_r0x00011cdc6950:
                  func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                  pcRam000000011cdc7468[0x560] = '\x02';
code_r0x00011cdc6688:
                  if (*(char *)(iRam000000011cdc7480 + 0xaa0) != '\b') goto code_r0x00011cdc6698;
                }
                pcVar7 = pcRam000000011cdc7468;
                if (pcRam000000011cdc7468[0x784] == '\0') {
                  pcRam000000011cdc7468[0x560] = '\x03';
                  *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)*pcVar7 * *(int2 *)(pcVar7 + 10);
                  pcVar7[5] = '\x05';
                }
              }
code_r0x00011cdc6698:
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
              goto code_r0x00011cdc4d80;
            }
            if ((((uVar23 & 0xfffffffd) == 1) && (*pcRam000000011cdc7468 == '\x01')) &&
               ((uint1)pcRam000000011cdc7468[4] < 2)) {
code_r0x00011cdc6444:
              if (*(char *)(iRam000000011cdc7480 + 0x144e) != '\0') goto code_r0x00011cdc6278;
              uVar4 = *puRam000000011cdc74f8;
              uVar15 = 0;
              if (uVar4 != 0) {
                if ((*(uint1 *)(iRam000000011cdc7480 + 0x8d0) >> 3 & 1) == 0) {
                  iVar20 = func_0x00011d3709c0();
                  if (iVar20 == 4) goto code_r0x00011cdc6278;
                  uVar19 = *(uint2 *)(piRam000000011cdc74c8 + 1);
                  cVar3 = *(char *)(iRam000000011cdc7510 + 0xb0);
                  piVar28 = piRam000000011cdc7540;
                  for (uVar27 = 0; uVar27 < *(uint1 *)((int8)piRam000000011cdc74c8 + 10); uVar27 = uVar27 + 1) {
                    if ((*piVar28 != -1) && (*(int4 *)(pcRam000000011cdc7468 + 0x3c) < *(int4 *)(piVar28 + 2))) {
                      if (uVar19 == 6) {
code_r0x00011cdc6ea4:
                        if (uVar27 < 3) {
                          uVar15 = uVar4;
                        }
                      }
                      else if (uVar19 < 7) {
                        if (uVar19 == 0) goto code_r0x00011cdc6ea4;
                        if ((uVar19 == 1) && (*(int2 *)(iRam000000011cdc7538 + 4) != -1)) {
                          if (*(int2 *)(iRam000000011cdc7538 + 4) == 0) {
                            uVar31 = (*(uint1 *)(iRam000000011cdc7538 + 0x122) ^ 1) & uVar27 < 9;
                            if (uVar31 != 0) {
                              uVar15 = uVar31;
                            }
                          }
                          else {
                            bVar32 = 1 < *(uint1 *)((int8)piRam000000011cdc74c8 + 0xb);
                            if (cVar3 != '\x13') {
                              bVar32 = cVar3 != '\x14' || 5 < *(uint1 *)((int8)piRam000000011cdc74c8 + 0xb);
                            }
                            if (*(uint1 *)(iRam000000011cdc7538 + 0x122) == 0) {
                              uVar31 = 0;
                              uVar30 = 0;
                              do {
                                if (((uVar27 == (uint4)uVar30) &&
                                    ((*(uint8 *)(iRam000000011cdc7538 + 8) >> (uVar30 & 0x3f) & 1) != 0)) &&
                                   (*(uint1 *)(iRam000000011cdc7460 +
                                               (uint8)*(uint1 *)(iRam000000011cdc7538 + 2) * 0x31 + uVar30) <= bVar32)
                                   ) {
                                  uVar31 = uVar4;
                                }
                                uVar30 = uVar30 + 1;
                              } while (uVar30 != 0x31);
                              if (uVar31 != 0) {
                                uVar15 = uVar31;
                              }
                            }
                          }
                        }
                      }
                      else if ((uVar19 == 0x4000) || (uVar19 == 0x4006)) {
                        if (cVar3 == '\x06' && uVar27 < 8) {
                          uVar15 = 1;
                        }
                        else if (uVar27 < 2) {
                          uVar15 = uVar4;
                        }
                      }
                    }
                    piVar28 = piVar28 + 0x1e6;
                  }
                  if (uVar15 == 0) goto code_r0x00011cdc6278;
                  goto code_r0x00011cdc5314;
                }
                goto code_r0x00011cdc5508;
              }
            }
            else {
code_r0x00011cdc6278:
              uVar15 = 0;
              if (*puRam000000011cdc74f8 != 0) {
code_r0x00011cdc5508:
                uVar15 = 0;
                if (*(int4 *)(iRam000000011cdc7480 + 0xd64) == 3) {
code_r0x00011cdc551c:
                  uVar15 = 0;
                  if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 0) goto code_r0x00011cdc5340;
                }
              }
            }
code_r0x00011cdc5350:
            pcVar7 = pcRam000000011cdc7468;
            cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
            if (uVar23 == 2 && cVar14 == '\b') {
              if (((uint2)(uint1)pcRam000000011cdc7468[0xa8] < *(uint2 *)(iRam000000011cdc7498 + 0x5494)) &&
                 (*(int4 *)(pcRam000000011cdc7468 + 0x780) - 1U < 2)) {
                pcRam000000011cdc7468[0xa8] = (char)*(uint2 *)(iRam000000011cdc7498 + 0x5494) + -1;
                cVar14 = '\b';
                goto code_r0x00011cdc5374;
              }
code_r0x00011cdc5530:
              iVar11 = iRam000000011cdc7480;
              pcVar7 = pcRam000000011cdc7468;
              if ((((*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 0) && (*pcRam000000011cdc7508 == '\0')) &&
                  (-1 < *(char *)(iRam000000011cdc7480 + 0xde1))) &&
                 ((cVar14 = func_0x00011cda7750(0), cVar14 == '\0' && (1 < *(int4 *)(iVar11 + 0xd64) - 5U)))) {
                cVar14 = func_0x00011d272110(xRam000000011cdc7558);
                pcVar9 = pcRam000000011cdc7468;
                if (cVar14 == '\0') {
                  if ((((*(uint1 *)(iVar11 + 0xddc) >> 4 & 1) == 0) &&
                      (((**(uint1 **)(pcVar7 + 0x7b0) >> 5 & 1) != 0 || (((uint1)pcVar7[0x6f9] >> 4 & 1) == 0)))) ||
                     ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a0) >> 5 & 1) != 0)) {
                    if (((uint1)pcRam000000011cdc7468[0x705] >> 3 & 1) == 0) {
                      if (1 < *(uint4 *)(iRam000000011cdc7480 + 0xd64)) goto code_r0x00011cdc6c7c;
                      goto code_r0x00011cdc6c88;
                    }
code_r0x00011cdc6210:
                    pcVar7 = pcRam000000011cdc7468;
                    pcVar7[0x5cc] = '\a';
                    pcVar7[0x5cd] = '\0';
                    pcVar7[0x5ce] = '\0';
                    pcVar7[0x5cf] = '\0';
                    if ((**(uint1 **)(pcVar9 + 0x7a0) >> 4 & 1) == 0) goto code_r0x00011cdc6ca0;
code_r0x00011cdc6228:
                    xVar26 = 1;
                    *puRam000000011cdc7470 = 0;
                    *piRam000000011cdc7478 = 0;
                    func_0x00011cd4e4c0(3,xRam000000011cdc7488);
                  }
                  else {
                    if (*(uint4 *)(iRam000000011cdc7480 + 0xd64) < 2) {
                      if (((uint1)pcRam000000011cdc7468[0x6f8] >> 4 & 1) == 0) {
                        func_0x00011cd8d800();
                        func_0x00011cda1aa0(1,0);
                        if (((uint1)pcVar9[0x6f8] >> 4 & 1) != 0) {
                          *(uint1 *)(*(int8 *)(pcVar9 + 2000) + 1) = *(uint1 *)(*(int8 *)(pcVar9 + 2000) + 1) | 2;
                          goto code_r0x00011cdc6cfc;
                        }
                      }
                      else {
code_r0x00011cdc6cfc:
                        if ((*(uint1 *)(iRam000000011cdc7480 + 0xddc) >> 4 & 1) != 0) {
                          pcVar7 = pcRam000000011cdc7468;
                          pcVar7[0x5cc] = '\x02';
                          pcVar7[0x5cd] = '\0';
                          pcVar7[0x5ce] = '\0';
                          pcVar7[0x5cf] = '\0';
                          goto code_r0x00011cdc6d14;
                        }
                      }
                      if (1 < (*(uint2 *)(piRam000000011cdc74c8 + 1) & 0xffff0fff) - 7) {
                        pcVar7 = pcRam000000011cdc7468;
                        pcVar7[0x5cc] = '\x03';
                        pcVar7[0x5cd] = '\0';
                        pcVar7[0x5ce] = '\0';
                        pcVar7[0x5cf] = '\0';
                        func_0x00011cda88c0();
                      }
code_r0x00011cdc6c88:
                      if (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) == 0) goto code_r0x00011cdc5558;
                      if ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a0) >> 4 & 1) == 0) goto code_r0x00011cdc6ca0;
code_r0x00011cdc6ca4:
                      iVar20 = *(int4 *)(pcRam000000011cdc7468 + 0x5cc);
                      if (iVar20 == 7) goto code_r0x00011cdc6228;
                    }
                    else {
                      if (((uint1)pcRam000000011cdc7468[0x705] >> 3 & 1) != 0) goto code_r0x00011cdc6210;
code_r0x00011cdc6c7c:
                      cVar14 = func_0x00011d370a00();
                      pcVar7 = pcRam000000011cdc7468;
                      if (cVar14 != '\0') goto code_r0x00011cdc6c88;
                      iVar20 = -0x800000;
                      iVar17 = 0;
                      uVar24 = 0;
                      uVar21 = 0;
                      for (piVar28 = piRam000000011cdc7560;
                          piRam000000011cdc7560 + (uint8)*(uint1 *)((int8)piRam000000011cdc74c8 + 10) * 0x1e6 !=
                          piVar28; piVar28 = piVar28 + 0x1e6) {
                        if (*piVar28 == 1) {
                          uVar21 = uVar21 + 1 & 0xffff;
                        }
                        if (piVar28[100] == 1) {
                          uVar24 = uVar24 + 1 & 0xffff;
                        }
                        if (piVar28[200] == 1) {
                          iVar17 = iVar17 + 1;
                          if (iVar20 < *(int4 *)(piVar28 + 0xe8)) {
                            iVar20 = *(int4 *)(piVar28 + 0xe8);
                          }
                        }
                      }
                      if (uVar21 + uVar24 == 0 && iVar17 != 0) {
                        pcVar7[0x5cc] = '\x06';
                        pcVar7[0x5cd] = '\0';
                        pcVar7[0x5ce] = '\0';
                        pcVar7[0x5cf] = '\0';
                        *(int4 *)(pcVar7 + 0x5d4) = iVar20;
                      }
                      else {
                        pcVar7[0x5cc] = '\x05';
                        pcVar7[0x5cd] = '\0';
                        pcVar7[0x5ce] = '\0';
                        pcVar7[0x5cf] = '\0';
                      }
code_r0x00011cdc6d14:
                      if ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a0) >> 4 & 1) == 0) {
code_r0x00011cdc6ca0:
                        func_0x00011cdc3d40();
                        goto code_r0x00011cdc6ca4;
                      }
                      iVar20 = *(int4 *)(pcRam000000011cdc7468 + 0x5cc);
                    }
                    if (iVar20 - 5U < 2) {
                      xVar26 = 1;
                      *puRam000000011cdc7470 = 7;
                      pcRam000000011cdc7468[0x560] = '\x06';
                      iVar20 = func_0x00011cd4e4c0(2,xRam000000011cdc7488);
                      *piRam000000011cdc7490 = iVar20;
                    }
                    else {
                      xVar26 = 1;
                      *puRam000000011cdc7470 = 0;
                      *piRam000000011cdc7478 = 0;
                      func_0x00011cd4e4c0(1,xRam000000011cdc7488);
                    }
                  }
                  goto code_r0x00011cdc41ec;
                }
              }
code_r0x00011cdc5558:
              pcVar7 = pcRam000000011cdc7468;
              **(uint1 **)(pcRam000000011cdc7468 + 0x7c8) = **(uint1 **)(pcRam000000011cdc7468 + 0x7c8) | 4;
              iVar11 = iRam000000011cdc7480;
              *(xunknown4 *)(pcVar7 + 0x544) = *(xunknown4 *)(pcVar7 + 0x538);
              *(xunknown4 *)(pcVar7 + 0x94) = *(xunknown4 *)(pcVar7 + 0x554);
              *(uint1 *)(iVar11 + 0xddc) = *(uint1 *)(iVar11 + 0xddc) | 1;
              pcVar7[0x6f9] = pcVar7[0x6f9] | 8;
              if ((**(uint1 **)(pcVar7 + 0x7a0) >> 4 & 1) == 0) {
                func_0x00011cdc3d40();
              }
              pcVar7 = pcRam000000011cdc7468;
              if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\b') {
                pcRam000000011cdc7468[0x560] = '\x06';
              }
              else if (*(int4 *)(pcRam000000011cdc7468 + 0x554) == -0x800000) {
                pcRam000000011cdc7468[0x560] = '\x05';
                *(xunknown4 *)(pcVar7 + 0x594) = *(xunknown4 *)(pcVar7 + 0x550);
              }
              else {
                pcRam000000011cdc7468[0x560] = '\x01';
                *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x94);
              }
              *(xunknown1 *)(iRam000000011cdc7480 + 0xa78) = 1;
code_r0x00011cdc55e4:
              xVar26 = 1;
              *puRam000000011cdc7470 = 4;
            }
            else {
              if (uVar23 != 1) {
                if (uVar23 == 3) goto code_r0x00011cdc5374;
                if (uVar23 == 0) goto code_r0x00011cdc6670;
                goto code_r0x00011cdc53f8;
              }
              if ((pcRam000000011cdc7468[0x6fa] & 1U) == 0) goto code_r0x00011cdc660c;
              pcRam000000011cdc7468[0x6fa] = pcRam000000011cdc7468[0x6fa] & 0xfe;
              pcVar9 = pcRam000000011cdc7468;
              if (cVar14 == '\x01') goto code_r0x00011cdc5600;
              if (pcVar7[4] == '\x01') {
code_r0x00011cdc6a34:
                pcRam000000011cdc7468[0x6fa] = pcRam000000011cdc7468[0x6fa] | 2;
                uVar15 = pcVar9[0x8a];
                if ((char)piRam000000011cdc7518[(uint8)uVar15 * 0x1e6 + 8] == '\x04') {
                  pcVar9[0x6fb] = pcVar9[0x6fb] | 0x10;
                }
                pcVar7 = pcRam000000011cdc7468;
                pcRam000000011cdc7468[8] = cVar2;
                pcVar7[0x8b] = uVar15;
                pcVar7[0xa8] = pcVar7[0xa8] + '\x01';
code_r0x00011cdc5414:
                pcVar7 = pcRam000000011cdc7468;
                **(uint1 **)(pcRam000000011cdc7468 + 0x7c8) = **(uint1 **)(pcRam000000011cdc7468 + 0x7c8) | 2;
                func_0x00011cd9cb70();
                func_0x00011cda6e90(0);
                piVar12 = piRam000000011cdc74c8;
                func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                func_0x00011cd8a980(0,*(uint1 *)((int8)piVar12 + 10) - 1);
                cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
                *(int4 *)(pcVar7 + 0x57c) = *(int4 *)(pcVar7 + 0x2c);
                pcVar9 = pcRam000000011cdc7550;
                if (cVar14 == '\b') {
                  if (*(int4 *)(pcVar7 + 0x780) - 1U < 2) {
                    pcVar7[0x560] = '\x03';
                    *(uint4 *)(pcVar7 + 0x75c) =
                         *(int4 *)(pcVar7 + 0x2c) - (int4)*pcVar7 * (uint4)*(uint2 *)(pcVar7 + 0x758);
                    xVar26 = func_0x00011cd8b6d0();
                    *(xunknown4 *)(pcVar7 + 0x75c) = xVar26;
                    *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)xVar26 - (int2)*(xunknown4 *)(pcVar7 + 0x38);
code_r0x00011cdc5d48:
                    xVar26 = 1;
                    *puRam000000011cdc7470 = 2;
                  }
                  else if (*pcRam000000011cdc7550 == '\0') {
                    pcVar7[0x560] = '\x06';
                    xVar26 = 1;
                    *puRam000000011cdc7470 = 1;
                  }
                  else {
                    pcVar7[0x560] = '\x06';
                    puVar10 = puRam000000011cdc7470;
                    xVar26 = 1;
                    *pcVar9 = '\0';
                    *puVar10 = 1;
                  }
                }
                else if (cVar14 == '\x01') {
                  pcVar7[0x560] = '\a';
                  *(int2 *)(pcVar7 + 0x84) = -((int2)*pcVar7 * *(int2 *)(pcVar7 + 0x14));
                  *puRam000000011cdc7470 = 2;
                  xVar26 = 1;
                }
                else {
                  if (cVar14 != '\x02' && cVar14 != '\a') {
                    if (((((uint1)pcVar7[0x6f8] >> 6 & 1) != 0) && (*(int4 *)(pcVar7 + 0x5cc) == 3)) &&
                       (pcVar7[0x6fb] = pcVar7[0x6fb] | 8, (**(uint1 **)(pcVar7 + 0x7a0) >> 4 & 1) == 0)) {
                      func_0x00011cdc3d40();
                    }
                    pcRam000000011cdc7468[0x560] = '\x01';
                    goto code_r0x00011cdc5d48;
                  }
                  pcVar7[0x560] = '\x02';
                  xVar26 = 1;
                  *puRam000000011cdc7470 = 3;
                }
              }
              else {
                if (*pcVar7 == '\x01') {
                  if (*(int4 *)(pcVar7 + 0x90) <= *piRam000000011cdc7548) goto code_r0x00011cdc6a34;
                }
                else if ((*pcVar7 == -1) && (*piRam000000011cdc7548 <= *(int4 *)(pcVar7 + 0x90)))
                goto code_r0x00011cdc6a34;
code_r0x00011cdc660c:
                pcVar7 = pcRam000000011cdc7468;
                if ((cVar14 == '\b') && (pcRam000000011cdc7468[0x784] != '\0')) {
                  cVar14 = func_0x00011cda9b80();
                  pcVar7[0x784] = cVar14;
                  if (cVar14 == '\0') {
                    *pcRam000000011cdc7550 = '\x01';
                    pcVar7[0x6fa] = pcVar7[0x6fa] & 0xfe;
                    pcVar7[0xa8] = pcVar7[0xa8] + '\x01';
                    pcVar7[8] = cVar2;
                    goto code_r0x00011cdc5414;
                  }
                }
code_r0x00011cdc5600:
                iVar11 = iRam000000011cdc74d8;
                pcVar7 = pcRam000000011cdc7468;
                uVar15 = pcRam000000011cdc7468[0x8a];
                *(uint1 *)(iRam000000011cdc74d8 + 0xfe2) = uVar15;
                *(xunknown1 *)(iVar11 + 0xfe3) = 0;
                *(char *)(iVar11 + 0xfe4) = (char)piRam000000011cdc7518[(uint8)uVar15 * 0x1e6 + 8];
                *(xunknown1 *)(iVar11 + 0xfe5) = 0;
                xVar16 = *(xunknown2 *)(pcVar7 + 0x90);
                xVar13 = (xunknown1)xVar16;
                *(xunknown1 *)(iVar11 + 0xfe0) = xVar13;
                xVar6 = (xunknown1)((uint2)xVar16 >> 8);
                *(xunknown1 *)(iVar11 + 0xfe1) = xVar6;
                *(xunknown1 *)(iVar11 + 0x1088) = xVar13;
                *(xunknown1 *)(iVar11 + 0x1089) = xVar6;
                *(xunknown4 *)(pcVar7 + 0x544) = *(xunknown4 *)(pcVar7 + 0x538);
                if (*(int4 *)(pcVar7 + 0x6f0) == 1) {
                  xVar16 = func_0x00011d1e6760();
                  *(xunknown2 *)(pcVar7 + 0x708) = xVar16;
                }
                piVar28 = piRam000000011cdc7518;
                iVar11 = iRam000000011cdc74d8;
                if ((*(uint1 *)(iRam000000011cdc7480 + 0xde1) >> 1 & 1) != 0) {
                  xVar26 = *(xunknown4 *)(piRam000000011cdc7518 + 0x42);
                  *(char *)(iRam000000011cdc74d8 + 0x10f6) = (char)xVar26;
                  *(char *)(iVar11 + 0x10f7) = (char)((uint4)xVar26 >> 8);
                  xVar26 = *(xunknown4 *)(piVar28 + 0x228);
                  *(char *)(iVar11 + 0x10f8) = (char)xVar26;
                  *(char *)(iVar11 + 0x10f9) = (char)((uint4)xVar26 >> 8);
                  xVar26 = *(xunknown4 *)(piVar28 + 0x40e);
                  *(char *)(iVar11 + 0x10fa) = (char)xVar26;
                  *(char *)(iVar11 + 0x10fb) = (char)((uint4)xVar26 >> 8);
                  xVar26 = *(xunknown4 *)(piVar28 + 0x5f4);
                  *(char *)(iVar11 + 0x10fc) = (char)xVar26;
                  *(char *)(iVar11 + 0x10fd) = (char)((uint4)xVar26 >> 8);
                  xVar26 = *(xunknown4 *)(piVar28 + 0x7da);
                  *(char *)(iVar11 + 0x10fe) = (char)xVar26;
                  *(char *)(iVar11 + 0x10ff) = (char)((uint4)xVar26 >> 8);
                }
                piVar12 = piRam000000011cdc74c8;
                if ((char)piRam000000011cdc74c8[0x1b] == '\0') {
                  *(xunknown2 *)(iRam000000011cdc7480 + 0x8ca) = 0;
                  *(xunknown4 *)(pcRam000000011cdc7468 + 0x94) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x90);
                  uVar34 = *(uint2 *)(piVar12 + 1);
                  if (((uVar34 & 0xbfff) == 1 || (uVar34 == 7 || uVar34 == 8)) || ((int2)uVar34 < 0)) {
                    func_0x00011cda1720();
                  }
                  pcVar7 = pcRam000000011cdc7468;
                  xVar26 = func_0x00011cd9c7c0(*(xunknown4 *)(pcRam000000011cdc7468 + 0x94));
                  *(xunknown4 *)(pcVar7 + 0x94) = xVar26;
                }
                else {
                  func_0x00011cdc2260();
                  uVar21 = func_0x00011cd89bd0();
                  iVar11 = iRam000000011cdc7480;
                  uVar24 = func_0x00011cd8cac0(*(xunknown2 *)(*(int8 *)(iRam000000011cdc7480 + 0x3070) + 0x16));
                  uVar23 = func_0x00011cd8cac0(*(xunknown2 *)(iVar11 + 0x144a));
                  xVar16 = 0;
                  if ((uVar23 & 0xffff) != 0) {
                    xVar16 = (xunknown2)(((uVar21 & 0xffff) * (uVar24 & 0xffff)) / (uVar23 & 0xffff));
                  }
                  *(xunknown2 *)(iVar11 + 0x8ca) = xVar16;
                  *(xunknown4 *)(pcRam000000011cdc7468 + 0x94) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x90);
                }
                if ((**(uint1 **)(pcRam000000011cdc7468 + 0x7a0) >> 4 & 1) == 0) {
                  func_0x00011cdc3d40();
                }
                iVar11 = iRam000000011cdc7480;
                *(uint1 *)(iRam000000011cdc7480 + 0xddc) = *(uint1 *)(iRam000000011cdc7480 + 0xddc) & 0xfe;
                pcVar7 = pcRam000000011cdc7468;
                pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] | 8;
                **(uint1 **)(pcVar7 + 0x7c8) = **(uint1 **)(pcVar7 + 0x7c8) | 8;
                cVar14 = *(char *)(iVar11 + 0xaa0);
                if (cVar14 != '\b') {
                  if (cVar14 == '\x01') {
                    pcVar7[0x560] = '\x01';
                    pcVar9 = pcRam000000011cdc7468;
                    if (*(uint2 *)(pcVar7 + 10) == 0) {
                      iVar20 = (int4)*(int2 *)(pcVar7 + 0x88);
                    }
                    else {
                      iVar20 = (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x54f0) * (uint4)*(uint2 *)(pcVar7 + 10);
                    }
                    iVar25 = *(int4 *)(pcVar7 + 0x94) - iVar20 * *pcVar7;
                    iVar20 = *(int4 *)(pcRam000000011cdc7468 + 0x20);
                    *(int4 *)(pcRam000000011cdc7468 + 0x57c) = iVar25;
                    if ((iVar25 < iVar20) || (iVar20 = *(int4 *)(pcVar9 + 0x24), iVar20 < iVar25)) {
                      *(int4 *)(pcVar9 + 0x57c) = iVar20;
                    }
code_r0x00011cdc5c34:
                    xVar26 = 1;
                    *puRam000000011cdc7470 = 6;
                    goto code_r0x00011cdc41ec;
                  }
                  if (cVar14 != '\a' && cVar14 != '\x02') {
                    if ((*(uint1 *)(iVar11 + 0xde0) >> 1 & 1) == 0) {
                      pcVar7[0x560] = '\x01';
                      *(xunknown1 *)(iVar11 + 0xa78) = 1;
                      xVar26 = *(xunknown4 *)(pcVar7 + 0x94);
                      *puRam000000011cdc7470 = 4;
                      *(xunknown4 *)(pcVar7 + 0x57c) = xVar26;
                      if (((((pcVar7[0x6fa] & 0xcU) == 0) && (*(int4 *)(pcVar7 + 0x5cc) == 0)) &&
                          (iVar20 = func_0x00011d3709c0(), iVar20 != 4)) && (*pcVar7 == '\x01')) {
                        uVar34 = *(uint2 *)(piRam000000011cdc74c8 + 1);
                        uVar21 = (uint4)uVar34;
                        if ((uVar34 & 0xbfff) == 0) {
                          uVar15 = 1;
                          if (*piRam000000011cdc7518 != 0) {
                            uVar21 = (uint4)uVar34;
                            uVar15 = func_0x00011cdc3e48();
                            if (uVar15 == 0) goto code_r0x00011cdc6b84;
                          }
                        }
                        else {
code_r0x00011cdc6b84:
                          if ((1 < (uVar21 - 7 & 0xffff)) && (uVar21 != 1)) goto code_r0x00011cdc6374;
                          uVar15 = 1;
                          if (*piRam000000011cdc7518 != 2) {
                            uVar15 = func_0x00011cdc3e48();
                          }
                        }
                      }
                      else {
code_r0x00011cdc6374:
                        uVar15 = 0;
                      }
                      pcVar7 = pcRam000000011cdc7468;
                      pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] & 0xfeU | uVar15 & 1;
                      if ((uVar15 & 1) != 0) {
                        **(uint1 **)(pcVar7 + 0x7c8) = **(uint1 **)(pcVar7 + 0x7c8) | 0x20;
                      }
                      iVar11 = iRam000000011cdc7480;
                      if ((*(char *)(iRam000000011cdc7480 + 0xaa0) == '\x06') ||
                         (cVar14 = func_0x00011cda5ba0(), cVar14 != '\0')) {
                        *pcRam000000011cdc74a0 = '\x01';
                        xVar26 = 1;
                      }
                      else {
                        func_0x00011d272ca0(*piRam000000011cdc74c8 + 0x20);
                        cVar14 = func_0x00011cda37c0();
                        if (cVar14 == '\0') {
                          if (*(char *)(iVar11 + 0xb7c) == '\x01') {
                            *pcRam000000011cdc74a0 = '\x03';
                            xVar26 = 1;
                          }
                          else {
                            if (*(char *)(iVar11 + 0xb7e) == '\0') goto code_r0x00011cdc6bec;
                            *pcRam000000011cdc74a0 = '\x04';
                            xVar26 = 1;
                          }
                        }
                        else {
code_r0x00011cdc6bec:
                          *pcRam000000011cdc74a0 = '\x02';
                          xVar26 = 1;
                        }
                      }
                      goto code_r0x00011cdc41ec;
                    }
                    pcVar7[0x560] = '\x01';
                    *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x20);
                    goto code_r0x00011cdc5c34;
                  }
                  pcVar7[0x560] = '\x01';
                  *(xunknown4 *)(pcVar7 + 0x57c) = *(xunknown4 *)(pcVar7 + 0x94);
                  goto code_r0x00011cdc55e4;
                }
                *(uint4 *)(pcVar7 + 0x760) =
                     *(int4 *)(pcVar7 + 0x94) - (int4)*pcVar7 * (uint4)*(uint2 *)(pcVar7 + 0x758);
                xVar26 = func_0x00011cd8b6d0();
                *(xunknown4 *)(pcVar7 + 0x760) = xVar26;
                pcVar7[0x560] = '\x06';
                xVar26 = 1;
                *puRam000000011cdc7470 = 8;
              }
            }
            goto code_r0x00011cdc41ec;
          }
        }
        else {
          if (uVar15 < 4) {
            if (uVar15 == 0) {
              if (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01') {
                if ((((uint1)pcRam000000011cdc7468[0x6f8] >> 2 & 1) == 0) ||
                   (cVar14 = func_0x00011d1ced10(), cVar14 != '\x01')) {
                  pcRam000000011cdc7468[5] = '\x01';
                  cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
                }
                else {
                  pcVar7[5] = '\x03';
                  cVar14 = *(char *)(iVar11 + 0xaa0);
                }
              }
              *puRam000000011cdc74e0 = 0;
              *puRam000000011cdc74e8 = 0;
              *pcRam000000011cdc74f0 = '\0';
              *puRam000000011cdc74f8 = 0;
              *pcRam000000011cdc7500 = '\0';
              pcRam000000011cdc7468[0x6f8] = pcRam000000011cdc7468[0x6f8] & 0xfe;
            }
            else if (uVar15 == 1) {
              cVar14 = func_0x00011d1ced10();
              if (cVar14 == '\0') goto code_r0x00011cdc580c;
              if (*(int4 *)(pcVar7 + 0x5cc) - 2U < 2 || *(int4 *)(pcVar7 + 0x5cc) - 5U < 3) {
                func_0x00011cd8d800();
                func_0x00011cda1aa0(0,0);
                piVar12 = piRam000000011cdc74c8;
                func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                func_0x00011cd8a980(0,*(uint1 *)((int8)piVar12 + 10) - 1);
              }
              pcRam000000011cdc7468[5] = '\x03';
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
            }
          }
          else if (uVar15 == 5) {
            cVar14 = func_0x00011d1cccf0();
            if (cVar14 == '\0') {
              pcVar7[5] = '\x06';
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
            }
            else {
code_r0x00011cdc580c:
              cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
            }
          }
          else if ((uVar15 == 6) && (*(char *)(iRam000000011cdc7480 + 0x2f32) == '\x01')) {
            pcRam000000011cdc7468[5] = '\x03';
          }
code_r0x00011cdc4d80:
          if (cVar14 != '\x01') goto code_r0x00011cdc41e8;
        }
        pcVar7 = pcRam000000011cdc7468;
        if (pcRam000000011cdc7468[0x86] != '\0') {
          pcRam000000011cdc7468[0x560] = '\a';
          *(int2 *)(pcVar7 + 0x84) = (int2)*pcVar7 * *(int2 *)(pcVar7 + 0x14);
          xVar26 = 1;
          goto code_r0x00011cdc41ec;
        }
      }
      else if (uVar21 == 4) {
        cVar14 = *pcRam000000011cdc74a0;
        pcVar7[0x5cc] = '\0';
        pcVar7[0x5cd] = '\0';
        pcVar7[0x5ce] = '\0';
        pcVar7[0x5cf] = '\0';
        if (cVar14 == '\0') {
code_r0x00011cdc4500:
          pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] & 0xfe;
        }
        else {
          *pcVar9 = cVar14 + -1;
          if (*(char *)(iRam000000011cdc7480 + 0x2f32) == '\x01') {
            *(int2 *)(pcVar7 + 6) = *(int2 *)(pcVar7 + 6) + 1;
            func_0x00011cda3180();
            func_0x00011cd9d2b0();
            func_0x00011cd9e110(0);
            func_0x00011cd9f940(0);
            iVar20 = func_0x00011cda02f0(0);
            pcVar7[0x8a] = *(char *)(iRam000000011cdc74d8 + 0xfe2);
            pcVar8 = pcRam000000011cdc7468;
            if ((pcVar7[0x6f9] & 1U) == 0) {
              cVar14 = *pcVar9;
            }
            else {
              if ((iVar20 == 0) || (iVar20 == 3)) {
                if (*(int4 *)(pcRam000000011cdc7468 + 0x18) == 0) {
                  *puRam000000011cdc7470 = 0;
                  *piRam000000011cdc7478 = 0;
                  pcVar8[0x6f9] = pcVar8[0x6f9] & 0xf7;
                  pcVar8[0x6fb] = pcVar8[0x6fb] & 0xfb;
                  pcVar8[0x5cc] = '\x01';
                  pcVar8[0x5cd] = '\0';
                  pcVar8[0x5ce] = '\0';
                  pcVar8[0x5cf] = '\0';
                }
                *pcRam000000011cdc74a0 = '\0';
                goto code_r0x00011cdc4500;
              }
              cVar14 = *pcRam000000011cdc74a0;
            }
            if (cVar14 == '\0') goto code_r0x00011cdc4500;
          }
          else if (cVar14 == '\x01') goto code_r0x00011cdc4500;
        }
        if ((((param_1 & 0xff) == 0) ||
            (*(uint2 *)(pcRam000000011cdc7468 + 0xaa) < *(uint2 *)(pcRam000000011cdc7468 + 0x534))) ||
           (*(uint2 *)(pcRam000000011cdc7468 + 0xac) < *(uint2 *)(pcRam000000011cdc7468 + 0x53c))) {
code_r0x00011cdc4540:
          if ((*(uint1 *)(*(int8 *)(pcRam000000011cdc7468 + 0x7b8) + 1) & 0x40) != 0 && param_1 != 0)
          goto code_r0x00011cdc4db8;
          if (((*(uint1 *)(iRam000000011cdc7480 + 0xde0) >> 3 & 1) != 0) && (*piRam000000011cdc7568 == 1)) {
            *pxRam000000011cdc7570 = *(xunknown4 *)(pcRam000000011cdc7468 + 0x94);
          }
          pcVar7 = pcRam000000011cdc7468;
          *(int4 *)(pcRam000000011cdc7468 + 0x544) =
               *(int4 *)(pcRam000000011cdc7468 + 0x538) - *(int4 *)(pcRam000000011cdc7468 + 0x544);
          func_0x00011cda2160();
          xVar16 = func_0x00011d1e6630();
          iVar11 = iRam000000011cdc74d8;
          *(char *)(iRam000000011cdc74d8 + 0xff0) = (char)xVar16;
          *(char *)(iVar11 + 0xff1) = (char)((uint2)xVar16 >> 8);
          func_0x00011cd77090();
          uVar21 = func_0x00011cda7060(0,pcVar7[0x8a],0,iRam000000011cdc7530);
          iVar11 = iRam000000011cdc7480;
          *(uint1 *)(iRam000000011cdc7480 + 0x2ea8) =
               *(uint1 *)(iRam000000011cdc7480 + 0x2ea8) & 0x80 |
               *(uint1 *)(iRam000000011cdc7480 + 0x2ea8) & 0x3f | (uint1)((uVar21 & 1) << 6);
          uVar15 = *(uint1 *)(*(int8 *)(pcVar7 + 0x7e8) + 1);
          *(uint1 *)(*(int8 *)(pcVar7 + 0x7e8) + 1) = uVar15 & 0x80 | uVar15 & 0x3f | (uint1)((uVar21 & 1) << 6);
          if ((param_1 == 0) || (pcVar7[0x5c0] == '\x01')) {
            pcRam000000011cdc7468[0x6fd] = pcRam000000011cdc7468[0x6fd] | 0x80;
          }
          else {
            if (((*(char *)(iVar11 + 0xd68) != '\x05') && ((int2)piRam000000011cdc74c8[1] != 9)) &&
               ((char)piRam000000011cdc74c8[0x1b] == '\0')) {
              pcVar7[0x6fd] = pcVar7[0x6fd] | 0x40;
            }
            pcVar7 = pcRam000000011cdc7468;
            pcRam000000011cdc7468[0x57b] = *pcRam000000011cdc7468;
            *(xunknown4 *)(pcVar7 + 0xa4) = *(xunknown4 *)(pcVar7 + 0x94);
            *(xunknown4 *)(pcVar7 + 0x580) = *(xunknown4 *)(pcVar7 + 0x94);
            *(xunknown4 *)(pcVar7 + 0x59c) = *(xunknown4 *)(pcVar7 + 0x598);
            func_0x00011cd5be90();
            func_0x00011cd5bc80();
            iVar11 = iRam000000011cdc7538;
            xVar13 = func_0x00011cd5d180(*(xunknown1 *)(iRam000000011cdc7538 + 3),0);
            *(xunknown1 *)(iVar11 + 3) = xVar13;
          }
          if (*(char *)(iRam000000011cdc7510 + 0x115) == '\x01') {
            pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] | 0x20;
          }
          if ((*(uint1 *)(iRam000000011cdc7480 + 0xddc) & 1) == 0) {
            *(uint1 *)(*(int8 *)(pcRam000000011cdc7468 + 0x7c8) + 1) =
                 *(uint1 *)(*(int8 *)(pcRam000000011cdc7468 + 0x7c8) + 1) | 0x80;
          }
          iVar11 = iRam000000011cdc7480;
          pcVar7 = pcRam000000011cdc7468;
          if ((*(char *)(iRam000000011cdc7480 + 0xaa0) != '\x02') ||
             (!((*(char *)(iRam000000011cdc7480 + 0x1810) == '4' || *(char *)(iRam000000011cdc7480 + 0x1810) == 'I')
               && param_1 != 0))) {
            if ((((**(uint1 **)(pcRam000000011cdc7468 + 0x7b8) >> 5 & 1) == 0) &&
                ((*(uint1 *)(iRam000000011cdc7480 + 0x2ea8) >> 6 & 1) != 0)) &&
               (((uint1)(*(char *)(iRam000000011cdc7480 + 0xd68) - 5U) < 2 &&
                (((*(char *)(iRam000000011cdc7480 + 0xd54) == '\0' && (*(int4 *)(pcRam000000011cdc7468 + 0x6f0) != 2))
                 && (iVar20 = func_0x00011d3709c0(), iVar20 != 1)))))) {
              *pcRam000000011cdc74a8 = '\x02';
              pcVar7[0x6fb] = pcVar7[0x6fb] | 1;
              *(uint1 *)(iVar11 + 0xdde) = *(uint1 *)(iVar11 + 0xdde) & 0xfd;
            }
            else {
              *pcRam000000011cdc74a8 = '\0';
              if (pcRam000000011cdc7468[0x5c2] == '\0') {
                *piRam000000011cdc7490 = 2;
              }
              else {
                iVar20 = func_0x00011cd4e4c0(5,pcRam000000011cdc7468 + 0x70c);
                *piRam000000011cdc7490 = iVar20;
              }
              if (*(char *)(iRam000000011cdc7480 + 0xd68) == '\x05') {
                cVar14 = func_0x00011cdc0000();
                pcVar7 = pcRam000000011cdc7468;
                if (cVar14 != '\0') {
                  pcRam000000011cdc7468[0x706] = pcRam000000011cdc7468[0x706] | 2;
                  cVar14 = func_0x00011cdc0110();
                  if (cVar14 != '\0') {
                    pcVar7[0x706] = pcVar7[0x706] | 0x20;
                  }
                }
              }
              func_0x00011cdaab90();
              if (*piRam000000011cdc7490 == 2) goto code_r0x00011cdc4cc0;
              *(uint1 *)(iRam000000011cdc7480 + 0xdde) = *(uint1 *)(iRam000000011cdc7480 + 0xdde) & 0xfd;
            }
          }
          else {
            *(uint1 *)(iRam000000011cdc7480 + 0xdde) = *(uint1 *)(iRam000000011cdc7480 + 0xdde) | 2;
          }
          xVar26 = 1;
          *puRam000000011cdc7470 = 5;
          goto code_r0x00011cdc41ec;
        }
        if (((*(char *)(iRam000000011cdc7480 + 0x9f5) == '\0') || (cVar14 = func_0x00011d35fee0(), cVar14 == '\0')) ||
           (cVar14 = func_0x00011d35ff90(), cVar14 == '\0')) {
          cVar14 = *(char *)(iRam000000011cdc7480 + 0xaa0);
          if (cVar14 == '\x01') goto code_r0x00011cdc4540;
          if (cVar14 == '\x02' || cVar14 == '\a') {
            cVar14 = func_0x00011d1cccf0();
            if ((cVar14 == '\0') || (*piRam000000011cdc7478 == 1)) goto code_r0x00011cdc4540;
          }
          else if ((((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0) &&
                  ((*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01' &&
                   (*(int4 *)(pcRam000000011cdc7468 + 0x5cc) != 1)))) {
            if ((*(int4 *)(pcRam000000011cdc7468 + 0x6f0) == 1) && (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0'))
            goto code_r0x00011cdc4540;
            if (*(int4 *)(pcRam000000011cdc7468 + 0x6f0) == 2) {
              iVar17 = func_0x00011cdc04c0();
              iVar18 = func_0x00011d1e6760();
              if ((iVar17 != iVar18) || (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0')) goto code_r0x00011cdc4540;
            }
          }
        }
      }
      goto code_r0x00011cdc41e8;
    }
    if (uVar21 == 8) {
      if ((((*(char *)(iRam000000011cdc7480 + 0xaa0) == '\b') && (((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0)
           ) && (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01')) &&
         (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0')) {
        pcVar7[0x560] = '\x03';
        *(int2 *)(iRam000000011cdc74b0 + 0xe) =
             (int2)*(xunknown4 *)(pcVar7 + 0x760) - (int2)*(xunknown4 *)(pcVar7 + 0x38);
        *puRam000000011cdc7470 = 6;
        xVar26 = 1;
        goto code_r0x00011cdc41ec;
      }
      goto code_r0x00011cdc41e8;
    }
    if (uVar21 < 9) {
      if (uVar21 == 6) {
        if (*(char *)(iRam000000011cdc7480 + 0xaa0) == '\b') {
          if (((((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0) &&
              (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01')) && (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0')
             ) {
            pcVar7[0x560] = '\x03';
            *(int2 *)(iRam000000011cdc74b0 + 0xe) =
                 (int2)*(xunknown4 *)(pcVar7 + 0x94) - (int2)*(xunknown4 *)(pcVar7 + 0x38);
            *puRam000000011cdc7470 = 4;
            xVar26 = 1;
            goto code_r0x00011cdc41ec;
          }
        }
        else if ((*(char *)(iRam000000011cdc7480 + 0xaa0) == '\x01') ||
                (((((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0 &&
                  (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01')) &&
                 (cVar14 = func_0x00011d1ccd70(), cVar14 == '\0')))) {
          if (((*(uint1 *)(iRam000000011cdc7480 + 0xddc) & 1) == 0) ||
             (*(int4 *)(pcRam000000011cdc7468 + 0x554) != -0x800000)) {
            *(xunknown4 *)(pcRam000000011cdc7468 + 0x57c) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x94);
            cVar14 = '\x01';
          }
          else {
            *(xunknown4 *)(pcRam000000011cdc7468 + 0x594) = *(xunknown4 *)(pcRam000000011cdc7468 + 0x550);
            cVar14 = '\x05';
          }
          pcRam000000011cdc7468[0x560] = cVar14;
          *(xunknown1 *)(iRam000000011cdc7480 + 0xa78) = 1;
          goto code_r0x00011cdc4c48;
        }
      }
      else if (uVar21 == 7) {
        if (*piRam000000011cdc7490 != 2) {
          iVar20 = func_0x00011cd4e4c0(2,xRam000000011cdc7488);
          xVar26 = 1;
          *piVar1 = iVar20;
          goto code_r0x00011cdc41ec;
        }
code_r0x00011cdc4db8:
        xVar26 = 1;
        *puRam000000011cdc7470 = 0;
        *piRam000000011cdc7478 = 0;
        goto code_r0x00011cdc41ec;
      }
      goto code_r0x00011cdc41e8;
    }
    if (uVar21 == 10) goto code_r0x00011cdc41d8;
    if (9 < uVar21) {
      if (uVar21 != 0xb) goto code_r0x00011cdc41e8;
      iVar17 = *piRam000000011cdc74d0;
      if (iVar17 != 0) {
        *puRam000000011cdc7470 = 2;
      }
      *piRam000000011cdc74d0 = iVar17 + 1;
      xVar26 = 1;
      goto code_r0x00011cdc41ec;
    }
    if (((((uint1)pcRam000000011cdc7468[0x6fb] >> 1 & 1) == 0) && (*(char *)(iRam000000011cdc7480 + 0xb7c) == '\x01'))
       && (cVar14 = func_0x00011d1cccf0(), cVar14 == '\0')) {
      iVar20 = *piRam000000011cdc74b8;
      if (iVar20 == -1) {
        iVar20 = func_0x00011d26c930(*(xunknown4 *)(iRam000000011cdc7480 + 0xcc0),0xffffffff);
        *piRam000000011cdc74b8 = iVar20;
        goto code_r0x00011cdc4af0;
      }
    }
    else {
code_r0x00011cdc4af0:
      iVar20 = *piRam000000011cdc74b8;
      if (iVar20 == -1) goto code_r0x00011cdc41e8;
    }
    if ((*(int4 *)(*piRam000000011cdc7578 + 0x6c) == iVar20) || (3 < *puRam000000011cdc74c0)) {
      xVar26 = 1;
      *piRam000000011cdc74b8 = -1;
      *puRam000000011cdc74c0 = 0;
      *puRam000000011cdc7470 = 10;
    }
    else {
      *puRam000000011cdc74c0 = *puRam000000011cdc74c0 + 1;
      xVar26 = 1;
    }
  }
code_r0x00011cdc41ec:
  pcVar7 = pcRam000000011cdc7468;
  if (((uint1)pcRam000000011cdc7468[0x6f9] >> 3 & 1) == 0) {
    return xVar26;
  }
  if ((((*(uint1 *)(iRam000000011cdc7480 + 0xddc) & 1) == 0) && ((pcRam000000011cdc7468[0x6f9] & 1U) == 0)) &&
     (*(char *)(iRam000000011cdc7480 + 0xaa0) != '\x01')) {
    iVar22 = func_0x00011d1cb3f0();
    iVar25 = *(int4 *)(pcVar7 + 0x57c) - *(int4 *)(pcVar7 + 0x38);
    iVar20 = -iVar25;
    if (-1 < iVar25) {
      iVar20 = iVar25;
    }
    iVar25 = 0;
    if (*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) != 0) {
      iVar25 = iVar22 / (int4)(uint4)*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c);
    }
    if (iVar20 < (int4)(iVar25 * (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x547e))) goto code_r0x00011cdc428c;
  }
  pcRam000000011cdc7468[0x6fb] = pcRam000000011cdc7468[0x6fb] | 4;
  if (*puRam000000011cdc7470 != 0) {
    return xVar26;
  }
code_r0x00011cdc428c:
  func_0x00011cda88c0(0);
  pcVar7 = pcRam000000011cdc7468;
  pcRam000000011cdc7468[0x6f9] = pcRam000000011cdc7468[0x6f9] & 0xf7;
  if (((uint1)pcVar7[0x6fb] >> 2 & 1) == 0) {
    return xVar26;
  }
  func_0x00011cda3320();
  pcVar7[0x6fb] = pcVar7[0x6fb] & 0xfb;
  return xVar26;
}
