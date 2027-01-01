
uint8 F_33AC40(uint4 param_1)

{
  uint1 *puVar1;
  int4 iVar2;
  uint2 uVar3;
  int8 iVar4;
  char *pcVar5;
  int4 *piVar6;
  int4 *piVar7;
  bool bVar8;
  char cVar9;
  uint1 uVar10;
  int2 iVar11;
  xunknown2 xVar12;
  int4 iVar13;
  int4 iVar14;
  int4 iVar15;
  uint4 uVar16;
  xunknown4 *pxVar17;
  xunknown8 xVar18;
  char *pcVar19;
  uint4 extraout_w1;
  int8 iVar20;
  int2 iVar21;
  xunknown4 xVar22;
  uint8 uVar23;
  uint4 uVar24;
  
  uVar24 = (uint4)*puRam000000011cd745d0;
  *pxRam000000011cd745d8 = 0;
  cVar9 = func_0x00011d1ccc40();
  if ((((cVar9 == '\x01') || (iVar13 = func_0x00011d1b1130(), iVar13 == 2)) ||
      ((*(int4 *)(iRam000000011cd745e0 + 0xb80) == 1 && (*(char *)(iRam000000011cd745e8 + 0xd8) == '\0')))) ||
     (*(char *)(iRam000000011cd745e0 + 0xcf2) != '\0')) {
    pcVar19 = pcRam000000011cd745f0;
    iVar20 = iRam000000011cd745e0;
    if (*(int4 *)(iRam000000011cd745e0 + 0x1428) == 0) {
      pcRam000000011cd745f0[0x6fa] = pcRam000000011cd745f0[0x6fa] & 0x9f;
      *(uint1 *)(iVar20 + 0xddc) = *(uint1 *)(iVar20 + 0xddc) | 1;
      if ((pcVar19[0x6fe] & 6U) == 0) {
        if (pcVar19[0x5c2] != '\0') {
          *(xunknown4 *)(iVar20 + 0xd64) = 0;
        }
        pcVar19 = pcRam000000011cd745f0;
        pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] & 0xf9;
        pcVar19[0x6fd] = pcVar19[0x6fd] | 0x80;
      }
      else {
        func_0x00011cd4e4c0(6,pcVar19 + 0x70c);
        func_0x00011cdaab90();
        pcVar19 = pcRam000000011cd745f0;
        pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] & 0xf9;
        pcVar19[0x6fd] = pcVar19[0x6fd] | 0x80;
      }
      return 0;
    }
  }
  iVar13 = func_0x00011d1f0f30();
  iVar20 = iRam000000011cd745e0;
  if (iVar13 != 0) {
    return 1;
  }
  if (((uint1)pcRam000000011cd745f0[0x6fa] >> 4 & 1) != 0) {
    return 1;
  }
  if (*(int4 *)(iRam000000011cd745e0 + 0xca8) == 4) {
    if ((param_1 & 0xfffffffd) != 0) {
      return 1;
    }
    if ((pcRam000000011cd745f0[0x6fe] & 6U) != 0) {
      func_0x00011cd4e4c0(6,pcRam000000011cd745f0 + 0x70c);
    }
    pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] & 0xf9;
    func_0x00011cdaab90();
    return 0;
  }
  *(uint1 *)(iRam000000011cd745e0 + 0xde2) = *(uint1 *)(iRam000000011cd745e0 + 0xde2) | 1;
  pcVar19 = pcRam000000011cd745f0;
  if ((((*(int4 *)(iVar20 + 0xd3c) == 0) && ((param_1 & 0xfffffffd) == 0)) ||
      ((*(uint1 *)(iRam000000011cd745e0 + 0xde2) >> 1 & 1) != 0)) ||
     (((uint1)pcRam000000011cd745f0[0x6fc] >> 3 & 1) != 0)) {
    func_0x00011cd5db80();
    if ((pcRam000000011cd745f0[0x6fe] & 6U) != 0) {
      func_0x00011cd4e4c0(6,pcRam000000011cd745f0 + 0x70c);
      func_0x00011cdaab90();
    }
    *(xunknown4 *)(iRam000000011cd745e0 + 0x9ec) = 0;
    pcVar19 = pcRam000000011cd745f0;
    pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] & 0xf9;
    pcVar19[0x700] = pcVar19[0x700] & 0xef;
    piVar6 = piRam000000011cd74668;
    pcVar19 = pcRam000000011cd745f0;
    iVar20 = iRam000000011cd745e0;
    if (param_1 != 2) {
code_r0x00011cd70db8:
      if (param_1 - 2 < 2) {
code_r0x00011cd71d94:
        uVar16 = (uint4)*puRam000000011cd745d0;
        goto code_r0x00011cd716b0;
      }
      goto code_r0x00011cd70dc4;
    }
    if (*puRam000000011cd745d0 != 0xd) {
code_r0x00011cd71284:
      *puRam000000011cd745d0 = 6;
      goto code_r0x00011cd70e88;
    }
    if (*(int4 *)(iRam000000011cd745e0 + 0x1428) == 1) {
      cVar9 = func_0x00011d1cccf0();
      puVar1 = puRam000000011cd74708;
      if (cVar9 != '\0') {
        cVar9 = func_0x00011d1ccc40();
        if (cVar9 == '\0') {
          pcRam000000011cd745f0[0x560] = '\x06';
        }
        uVar23 = 1;
        uVar24 = 0xd;
        *(xunknown4 *)(iRam000000011cd745e0 + 0x1438) = 1;
        goto code_r0x00011cd70f08;
      }
      pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] | 0x80;
      cVar9 = *(char *)(iVar20 + 0xb7f);
      if (cVar9 == '\x01') {
        *(xunknown1 *)((int8)piRam000000011cd74668 + 0x1d) = 6;
        *puVar1 = 5;
        xVar22 = 2;
        uVar24 = 0xd;
      }
      else {
        if (*(int4 *)(iVar20 + 0x175c) != *(int4 *)(iVar20 + 0x17ac)) {
          xVar22 = 2;
          uVar10 = 6;
          goto code_r0x00011cd72354;
        }
        *puVar1 = 0;
        piVar6 = piRam000000011cd74668;
        *(xunknown1 *)(piRam000000011cd74668 + 5) = 0;
        *(xunknown1 *)((int8)piVar6 + 0x16) = 0;
        *puRam000000011cd74710 = 0;
        piVar7 = piRam000000011cd74718;
        *(xunknown1 *)(piVar6 + 7) = 0;
        xVar22 = 2;
        uVar24 = 4;
        *piVar7 = -0x800000;
        *piRam000000011cd74720 = 0;
        *piRam000000011cd74738 = 0;
        *piRam000000011cd74728 = 0;
        *pcRam000000011cd74730 = '\0';
      }
    }
    else {
      cVar9 = *(char *)(iRam000000011cd745e0 + 0xb7f);
      uVar10 = *puRam000000011cd74708;
      if (((cVar9 == '\x01') || (*(int4 *)(iRam000000011cd745e0 + 0x17ac) != *(int4 *)(iRam000000011cd745e0 + 0x175c))
          ) && (xVar22 = 1, uVar10 != 0 && uVar10 != 5)) {
code_r0x00011cd72354:
        *(uint1 *)((int8)piRam000000011cd74668 + 0x1d) = uVar10;
        *puRam000000011cd74708 = 5;
code_r0x00011cd7236c:
        if (cVar9 == '\0') {
          uVar16 = func_0x00011d272ca0(xRam000000011cd74678);
          piVar6 = piRam000000011cd74668;
          pcVar19 = pcRam000000011cd745f0;
          cVar9 = *(char *)((int8)piRam000000011cd74668 + 0x1d);
          if (cVar9 == '\x01') {
            *(int4 *)(pcRam000000011cd745f0 + 0x57c) = piRam000000011cd74668[1];
            pcVar19[0x560] = '\x02';
            *puRam000000011cd74708 = 1;
          }
          else if ((cVar9 - 2U & 0xfd) == 0) {
            func_0x00011cd5b6f0();
            if ((uVar16 != 0) && (uVar16 != piVar6[6])) {
              xVar12 = 0;
              if (uVar16 != 0) {
                xVar12 = (xunknown2)((uint4)((int4)*(int2 *)(iRam000000011cd74688 + 4) * piVar6[6]) / uVar16);
              }
              *(xunknown2 *)(iRam000000011cd74688 + 4) = xVar12;
            }
            *puRam000000011cd74708 = 2;
          }
          else if (cVar9 == '\x03') {
            iVar13 = *piRam000000011cd74668;
            if (*(int4 *)(iRam000000011cd745e0 + 0xb94) != iVar13) {
              *pcRam000000011cd745f0 = *(char *)((int8)piRam000000011cd74668 + 0xe);
              *(int4 *)(pcVar19 + 0x57c) = iVar13;
              pcVar19[0x560] = '\x01';
            }
            *puRam000000011cd74708 = 3;
          }
          else {
            *puRam000000011cd74708 = 0;
          }
          piVar6 = piRam000000011cd74668;
          *(xunknown1 *)((int8)piRam000000011cd74668 + 0x15) = 2;
          uVar24 = 0xd;
          piVar6[6] = uVar16;
          goto code_r0x00011cd72088;
        }
      }
      else {
        if (uVar10 != 3) {
          if (3 < uVar10) {
            if (uVar10 == 5) {
              xVar22 = 1;
              goto code_r0x00011cd7236c;
            }
            if (4 < uVar10) {
              if (uVar10 != 6) goto code_r0x00011cd724dc;
              *puRam000000011cd74708 = 0;
              piVar6 = piRam000000011cd74668;
              *(xunknown1 *)(piRam000000011cd74668 + 5) = 0;
              *(xunknown1 *)((int8)piVar6 + 0x16) = 0;
              *puRam000000011cd74710 = 0;
              piVar7 = piRam000000011cd74718;
              *(xunknown1 *)(piVar6 + 7) = 0;
              xVar22 = 0;
              uVar24 = 4;
              *piVar7 = -0x800000;
              *piRam000000011cd74720 = 0;
              *piRam000000011cd74738 = 0;
              *piRam000000011cd74728 = 0;
              *pcRam000000011cd74730 = '\0';
              goto code_r0x00011cd72088;
            }
            if (((char)piRam000000011cd74668[5] == '\0') ||
               (*(int4 *)(iRam000000011cd745e0 + 0xb94) != *piRam000000011cd74718)) {
              if (*pcRam000000011cd745f0 == '\x01') {
                if (*(int4 *)(iRam000000011cd745e0 + 0xb94) < piRam000000011cd74668[1]) goto code_r0x00011cd732c8;
              }
              else if ((*pcRam000000011cd745f0 != -1) ||
                      (piRam000000011cd74668[1] < *(int4 *)(iRam000000011cd745e0 + 0xb94))) {
code_r0x00011cd732c8:
                cVar9 = func_0x00011d1ccd70();
                pcVar19 = pcRam000000011cd74730;
                if (cVar9 != '\0') {
                  *puRam000000011cd74708 = 4;
                  *piRam000000011cd74728 = *piRam000000011cd74728 + 5;
                  xVar22 = 1;
                  uVar24 = 0xd;
                  goto code_r0x00011cd72088;
                }
                iVar11 = *(int2 *)(iRam000000011cd74688 + 4);
                if ((*pcRam000000011cd74730 == '\0') && (*piRam000000011cd74728 != 0)) {
                  *piRam000000011cd74738 = (int2)(iVar11 * *piRam000000011cd74728 + 5) / 10;
                  *pcVar19 = '\x01';
                }
                iVar13 = *(int4 *)(iRam000000011cd745e0 + 0xb94);
                if (iVar13 == *piRam000000011cd74718) {
                  iVar21 = iVar11 + *piRam000000011cd74720;
                }
                else {
                  iVar21 = 0;
                }
                *piRam000000011cd74720 = iVar21;
                iVar15 = (int4)(int2)(iVar11 + *piRam000000011cd74738 + iVar21);
                iVar2 = piRam000000011cd74668[1];
                cVar9 = *pcRam000000011cd745f0;
                *piRam000000011cd74718 = iVar13;
                iVar14 = iVar13 - iVar2;
                if (cVar9 == '\x01') {
                  iVar14 = iVar2 - iVar13;
                }
                if (iVar14 < 0) {
                  iVar13 = 0;
code_r0x00011cd73854:
                  bVar8 = iVar15 != iVar13;
                  iVar15 = iVar13;
                  if (bVar8) {
                    *(xunknown1 *)(piRam000000011cd74668 + 5) = 1;
                  }
                }
                else if (iVar14 < iVar15) {
                  iVar13 = (int4)(int2)iVar14;
                  goto code_r0x00011cd73854;
                }
                *(int2 *)(iRam000000011cd74688 + 0xe) = (int2)cVar9 * (int2)iVar15;
                pcRam000000011cd745f0[0x560] = '\x03';
                *puRam000000011cd74708 = 2;
                xVar22 = 1;
                uVar24 = 0xd;
                goto code_r0x00011cd72088;
              }
            }
            *pcRam000000011cd745f0 = *(char *)((int8)piRam000000011cd74668 + 0xe);
            xVar22 = 1;
            uVar24 = 0xd;
            *(int4 *)(pcVar19 + 0x57c) = *piVar6;
            pcVar19[0x560] = '\x01';
            *puRam000000011cd74708 = 3;
            goto code_r0x00011cd72088;
          }
          if (uVar10 == 1) {
            *puRam000000011cd74710 = *puRam000000011cd74710 + 1;
            pcVar5 = pcRam000000011cd745f0;
            iVar20 = iRam000000011cd745e0;
            iVar13 = *(int4 *)(iRam000000011cd745e0 + 0xb94) +
                     (uint4)*(uint2 *)(pcRam000000011cd745f0 + 10) * 2 * (int4)*pcRam000000011cd745f0;
            cVar9 = func_0x00011d1cccf0();
            puVar1 = puRam000000011cd74710;
            piVar6 = piRam000000011cd74668;
            pcVar19 = pcRam000000011cd745f0;
            if (((cVar9 == '\0') && (((uint1)pcVar5[0x6fb] >> 1 & 1) == 0)) && (*(char *)(iVar20 + 0xb7c) == '\x01'))
            {
code_r0x00011cd72cbc:
              *pcRam000000011cd745f0 = *(char *)((int8)piRam000000011cd74668 + 0xe);
              iVar13 = *piVar6;
code_r0x00011cd72064:
              *(int4 *)(pcVar19 + 0x57c) = iVar13;
              pcVar19[0x560] = '\x01';
              *puRam000000011cd74708 = 3;
            }
            else {
              if (*pcRam000000011cd745f0 == '\x01') {
                if (piRam000000011cd74668[1] <= iVar13) goto code_r0x00011cd72cbc;
              }
              else if ((*pcRam000000011cd745f0 == -1) && (iVar13 <= piRam000000011cd74668[1]))
              goto code_r0x00011cd72cbc;
              if (4 < *puRam000000011cd74710) {
                func_0x00011cd8b880(10);
                piVar6 = piRam000000011cd74668;
                pcVar19 = pcRam000000011cd745f0;
                *puVar1 = 0;
                xVar22 = 1;
                uVar24 = 0xd;
                *(int4 *)(pcVar19 + 0x57c) = piVar6[1];
                pcVar19[0x560] = '\x02';
                goto code_r0x00011cd72088;
              }
            }
            xVar22 = 1;
            uVar24 = 0xd;
            goto code_r0x00011cd72088;
          }
          if (1 < uVar10) {
            *puRam000000011cd74708 = 4;
            xVar22 = 1;
            uVar24 = 0xd;
            goto code_r0x00011cd72088;
          }
          *puRam000000011cd74710 = 0;
          piVar7 = piRam000000011cd74718;
          piVar6 = piRam000000011cd74668;
          iVar20 = iRam000000011cd745e0;
          *piRam000000011cd74718 = -0x800000;
          *piRam000000011cd74720 = 0;
          *piRam000000011cd74728 = 0;
          *pcRam000000011cd74730 = '\0';
          *piRam000000011cd74738 = 0;
          iVar14 = *(int4 *)(iVar20 + 0xb94) - *piVar6;
          iVar13 = -iVar14;
          if (-1 < iVar14) {
            iVar13 = iVar14;
          }
          piVar6[2] = iVar13;
          func_0x00011cd8b880(10);
          iVar13 = func_0x00011d272ca0(xRam000000011cd74678);
          *(xunknown1 *)((int8)piVar6 + 0x15) = 2;
          piVar6[6] = iVar13;
          piVar6[1] = *piVar6;
          uVar24 = func_0x00011cd89bd0();
          pcVar19 = pcRam000000011cd745f0;
          uVar24 = ((uVar24 & 0x3fff) * 4 + uVar24 & 0xffff) / 10;
          if ((uint4)piVar6[2] <= uVar24) {
            *pcRam000000011cd745f0 = *(char *)((int8)piVar6 + 0xe);
            iVar13 = *piVar6;
            goto code_r0x00011cd72064;
          }
          iVar13 = piVar6[1] - (int4)*pcRam000000011cd745f0 * uVar24;
          piVar6[1] = iVar13;
          if (*(char *)((int8)piVar6 + 0x16) == '\0') {
            pcVar19[0x560] = '\x02';
            uVar10 = 1;
            *(int4 *)(pcVar19 + 0x57c) = iVar13;
          }
          else {
            xVar12 = func_0x00011cd64df0(0xd);
            *(xunknown2 *)(iRam000000011cd74688 + 4) = xVar12;
            *piVar7 = *(int4 *)(iVar20 + 0xb94);
            func_0x00011cd5b6f0();
            iVar11 = *(int2 *)(iRam000000011cd74688 + 4);
            cVar9 = *pcVar19;
            iVar13 = *(int4 *)(iVar20 + 0xb94) - piVar6[1];
            if (cVar9 == '\x01') {
              iVar13 = piVar6[1] - *(int4 *)(iVar20 + 0xb94);
            }
            if (iVar13 < 0) {
              iVar21 = 0;
code_r0x00011cd73958:
              bVar8 = iVar11 != iVar21;
              iVar11 = iVar21;
              if (bVar8) {
                *(xunknown1 *)(piRam000000011cd74668 + 5) = 1;
              }
            }
            else if (iVar13 < iVar11) {
              iVar21 = (int2)iVar13;
              goto code_r0x00011cd73958;
            }
            *(int2 *)(iRam000000011cd74688 + 0xe) = cVar9 * iVar11;
            pcRam000000011cd745f0[0x560] = '\x03';
            uVar10 = 2;
          }
          *puRam000000011cd74708 = uVar10;
          xVar22 = 1;
          uVar24 = 0xd;
          goto code_r0x00011cd72088;
        }
        cVar9 = func_0x00011d1cccf0();
        if ((cVar9 == '\0') && (*(char *)(iRam000000011cd745e0 + 0xb7c) == '\x01')) {
          *puRam000000011cd74708 = 6;
          uVar24 = 0xd;
          xVar22 = 1;
          goto code_r0x00011cd72088;
        }
code_r0x00011cd724dc:
        xVar22 = 1;
      }
      uVar24 = 0xd;
    }
code_r0x00011cd72088:
    *(xunknown4 *)(iRam000000011cd745e0 + 0x1438) = xVar22;
    uVar23 = 1;
code_r0x00011cd70f08:
    cVar9 = func_0x00011d272180(xRam000000011cd74678);
    iVar20 = iRam000000011cd745e0;
    if ((cVar9 == '\0') || (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 1)) {
      *pxRam000000011cd747d0 = 0;
    }
    else if (*(char *)(iRam000000011cd745e0 + 0xaa0) == '\b') {
      func_0x00011cd597c0();
    }
    else {
      pcRam000000011cd745f0[0x8a] = pcRam000000011cd745f0[0x8e];
      if (*(uint2 *)(iRam000000011cd74688 + 0x56) < 8) {
        if (*(uint2 *)(iRam000000011cd74688 + 0x56) == 0) {
          if (*puRam000000011cd747b8 < 0xb) {
            *puRam000000011cd747b8 = *puRam000000011cd747b8 + 1;
          }
          else {
            *(uint1 *)(iVar20 + 0xddc) = *(uint1 *)(iVar20 + 0xddc) & 0xfe;
          }
        }
        else {
          *puRam000000011cd747b8 = 0;
        }
      }
      else {
        *(uint1 *)(iVar20 + 0xddc) = *(uint1 *)(iVar20 + 0xddc) | 1;
        *puRam000000011cd747b8 = 0;
      }
      if ((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0) {
        pcRam000000011cd745f0[0x6fa] = pcRam000000011cd745f0[0x6fa] | 0x40;
      }
      iVar20 = iRam000000011cd745e0;
      xVar18 = func_0x00011d26c930(*(xunknown4 *)(iRam000000011cd745e0 + 0xcc0),0xffffffff);
      func_0x00011d26cb30(xVar18,1);
      func_0x00011cd597c0();
      pcVar19 = pcRam000000011cd745f0;
      bVar8 = true;
      if ((*(uint1 *)(iVar20 + 0xddc) & 1) == 0) {
        bVar8 = *(int2 *)(iRam000000011cd745e8 + 8) == 0x2001;
      }
      pcRam000000011cd745f0[0x6f8] =
           pcRam000000011cd745f0[0x6f8] & 0xfcU | pcRam000000011cd745f0[0x6f8] & 1U | bVar8 << 1;
      func_0x00011cda3320();
      piVar6 = piRam000000011cd747c0;
      uVar16 = *(int4 *)(pcVar19 + 0x6ec) - *piRam000000011cd747c0;
      *puRam000000011cd747c8 = uVar16;
      if (200 < uVar16) {
        func_0x00011cda88c0(0);
        *piVar6 = *(int4 *)(pcVar19 + 0x6ec);
      }
    }
    if (*puRam000000011cd745d0 != uVar24) {
code_r0x00011cd70f44:
      func_0x00011cd6a040(uVar24);
      *puRam000000011cd745d0 = (uint1)uVar24;
    }
    if (uVar24 != 4) {
      if (uVar24 < 5) {
        if (uVar24 != 1) {
          if (uVar24 == 0) {
            *pxRam000000011cd747d8 = 0;
            goto code_r0x00011cd70f88;
          }
          if ((uVar24 != 2) && (uVar24 != 3)) goto code_r0x00011cd712d0;
        }
        *pxRam000000011cd747d8 = (char)uVar24;
        goto code_r0x00011cd70f88;
      }
      if (uVar24 == 6) goto code_r0x00011cd711b0;
      if (uVar24 < 6) goto code_r0x00011cd71258;
      if (1 < uVar24 - 0x10) {
code_r0x00011cd712d0:
        *pxRam000000011cd747d8 = 0xff;
        goto code_r0x00011cd70f88;
      }
    }
  }
  else {
    if ((*(int4 *)(iVar20 + 0xd3c) == 0) ||
       (((param_1 & 0xfffffffd) == 1 && (*(int4 *)(iRam000000011cd745e0 + 0x9ec) != 1)))) {
      pcVar19[0x58e] = '\0';
      pcVar19[0x58f] = '\0';
      pcVar19[0x6fe] = pcVar19[0x6fe] & 0x59;
      pcVar19[0x5b0] = '\0';
      pcVar19[0x5b1] = '\0';
      pcVar19[0x5b2] = -0x80;
      pcVar19[0x5b3] = -1;
      pcVar19[0x6ff] = pcVar19[0x6ff] & 0x70;
      pcVar19[0x705] = pcVar19[0x705] & 0xfc;
      func_0x00011cd5b650();
      *(xunknown2 *)(iRam000000011cd74600 + 0x66) = 0xffff;
      uVar10 = *(uint1 *)(iRam000000011cd745e8 + 10);
      if (uVar10 != 0) {
        iVar20 = iRam000000011cd74610 + 0x788;
        xVar22 = *(xunknown4 *)(pcVar19 + 0x6ec);
        pxVar17 = pxRam000000011cd74608;
        do {
          *(xunknown2 *)(pxVar17 + 1) = 0;
          *(xunknown2 *)((int8)pxVar17 + 6) = 0;
          *pxVar17 = xVar22;
          pxVar17 = pxVar17 + 0xf3;
        } while ((xunknown4 *)(iVar20 + (uint8)(uVar10 - 1) * 0x3cc) != pxVar17);
      }
      iVar20 = iRam000000011cd745e0;
      *(xunknown4 *)(iRam000000011cd745e0 + 0x9ec) = 1;
      if ((*(char *)(iVar20 + 0xaa0) == '\b') && (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 1)) {
        F_33ABB0();
      }
      pcVar19 = pcRam000000011cd745f0;
      pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] | 0x80;
      pcVar19[0x700] = pcVar19[0x700] & 0xef;
      *pxRam000000011cd74618 = 0;
      if (((param_1 == 1) && (*(int4 *)(iRam000000011cd745e0 + 0xd3c) == 2)) &&
         ((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0)) {
        pcVar19[0x6fa] = pcVar19[0x6fa] | 0x60;
        pcVar19[0x8c] = pcVar19[0x8a];
      }
      if ((pcRam000000011cd745f0[0x6fe] & 1U) == 0) {
        func_0x00011cda3150();
      }
      else {
        pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] & 0xfe;
      }
      pcVar19 = pcRam000000011cd745f0;
      *(xunknown4 *)(pcRam000000011cd745f0 + 0x28) = *(xunknown4 *)(pcRam000000011cd745f0 + 0x38);
      *(xunknown4 *)(pcVar19 + 0x9c) = *(xunknown4 *)(pcVar19 + 0x580);
      pcVar5 = pcRam000000011cd745f0;
      uVar10 = *(uint1 *)(iRam000000011cd74620 + 0x249);
      if (uVar10 == 2) {
        uVar3 = *(uint2 *)(iRam000000011cd74628 + 0x5d1c);
        *(uint4 *)(pcVar19 + 0x548) = (uint4)*(uint2 *)(iRam000000011cd74628 + 0x5ce6);
        *(uint4 *)(pcVar19 + 0x5ac) = (uint4)uVar3;
      }
      else if (uVar10 < 3) {
        if (uVar10 == 1) {
          uVar3 = *(uint2 *)(iRam000000011cd74628 + 0x5d1e);
          *(uint4 *)(pcVar19 + 0x548) = (uint4)*(uint2 *)(iRam000000011cd74628 + 0x5ce8);
          *(uint4 *)(pcVar19 + 0x5ac) = (uint4)uVar3;
        }
        else {
code_r0x00011cd72098:
          uVar3 = *(uint2 *)(iRam000000011cd74628 + 0x5d1a);
          *(uint4 *)(pcRam000000011cd745f0 + 0x548) = (uint4)*(uint2 *)(iRam000000011cd74628 + 0x5ce4);
          *(uint4 *)(pcVar5 + 0x5ac) = (uint4)uVar3;
        }
      }
      else if (uVar10 == 4) {
        uVar3 = *(uint2 *)(iRam000000011cd74628 + 0x5d18);
        *(uint4 *)(pcVar19 + 0x548) = (uint4)*(uint2 *)(iRam000000011cd74628 + 0x5ce2);
        *(uint4 *)(pcVar19 + 0x5ac) = (uint4)uVar3;
      }
      else {
        if (uVar10 != 5) goto code_r0x00011cd72098;
        uVar3 = *(uint2 *)(iRam000000011cd74628 + 0x5d16);
        *(uint4 *)(pcVar19 + 0x548) = (uint4)*(uint2 *)(iRam000000011cd74628 + 0x5ce0);
        *(uint4 *)(pcVar19 + 0x5ac) = (uint4)uVar3;
      }
    }
    func_0x00011cda33f0();
    xVar18 = xRam000000011cd745f8;
    pcVar19 = pcRam000000011cd745f0;
    iVar20 = iRam000000011cd745e0;
    puVar1 = puRam000000011cd745d0;
    if (param_1 == 1) {
      if (((uint1)pcRam000000011cd745f0[0x6fe] >> 2 & 1) != 0) {
        if (*(int4 *)(iRam000000011cd745e0 + 0xd3c) == 2) {
          func_0x00011cd5db80();
        }
code_r0x00011cd70dc4:
        if ((pcRam000000011cd745f0[0x700] & 0x10U) != 0 && param_1 == 1) {
          pcRam000000011cd745f0[0x700] = pcRam000000011cd745f0[0x700] & 0xef;
          func_0x00011cda3150();
        }
        func_0x00011cd6c890();
        cVar9 = func_0x00011d1d12f0();
        puVar1 = puRam000000011cd74650;
        iVar20 = iRam000000011cd745e0;
        if (((cVar9 != '\0') && (puRam000000011cd74650[0x36] == 1)) &&
           ((*(int4 *)(iRam000000011cd745e0 + 0x9ec) != 0 &&
            (((((**(uint1 **)(pcRam000000011cd745f0 + 0x7b8) >> 3 & 1) == 0 && (*pcRam000000011cd74660 == '\0')) &&
              (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 1)) && (*(int2 *)(pcRam000000011cd745f0 + 0x708) != -1)))))
           ) {
          *pcRam000000011cd74660 = '\x01';
          puVar1[1] = 5;
code_r0x00011cd7143c:
          func_0x00011cd5da60();
          *puRam000000011cd745d0 = 0x15;
          puRam000000011cd74650[1] = 0;
          pcVar19 = pcRam000000011cd745f0;
          uVar24 = 0x15;
          uVar23 = 1;
          *(xunknown4 *)(pcRam000000011cd745f0 + 0x57c) = *(xunknown4 *)(pcRam000000011cd745f0 + 0x94);
          pcVar19[0x560] = '\t';
          goto code_r0x00011cd70f08;
        }
        iVar13 = *(int4 *)(iRam000000011cd745e0 + 0x17ac);
        if ((iVar13 == *(int4 *)(iRam000000011cd745e0 + 0x175c)) &&
           (*(int4 *)(iRam000000011cd745e0 + 0x17b4) == *(int4 *)(iRam000000011cd745e0 + 0x1764))) {
          cVar9 = func_0x00011d37fc40();
          iVar4 = iRam000000011cd745e0;
          if (cVar9 == '\0') goto code_r0x00011cd70e60;
          if (((*(int4 *)(iVar20 + 0x9ec) == 0) && (8 < *(uint4 *)(iVar20 + 0x1760))) &&
             (*puRam000000011cd745d0 == 2 || *puRam000000011cd745d0 == 0x10)) goto code_r0x00011cd70e50;
          if (*(int4 *)(iRam000000011cd745e0 + 0xca8) == 2) goto code_r0x00011cd70e60;
          if (*(int4 *)(iRam000000011cd745e0 + 0x1428) == 0) {
            cVar9 = func_0x00011d1ccab0();
            if (cVar9 == '\0') {
              cVar9 = func_0x00011cda7a80();
              iVar20 = iRam000000011cd745e0;
              if (((cVar9 == '\0') &&
                  (((*(int4 *)(iVar4 + 0x175c) - 3U & 0xfffffffd) != 0 || (*puRam000000011cd74650 == 1)))) &&
                 ((*(int4 *)(iRam000000011cd745e0 + 0xd50) == 0 ||
                  ((*(int4 *)(iVar4 + 0x175c) - 2U & 0xfffffffd) != 0)))) {
                if (puRam000000011cd74650[0x30] == 1) {
                  if ((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0) {
                    *(uint1 *)(iRam000000011cd745e0 + 0xddc) = *(uint1 *)(iRam000000011cd745e0 + 0xddc) | 1;
                    iVar13 = *(int4 *)(iVar20 + 0xd38);
joined_r0x00011cd741e4:
                    if (iVar13 == 1) {
                      func_0x00011cd5a880();
                    }
                  }
                  goto code_r0x00011cd70e60;
                }
                if ((*puRam000000011cd74650 == 7) && (cVar9 = func_0x00011cdc2700(), cVar9 != '\0'))
                goto code_r0x00011cd70e60;
                iVar20 = iRam000000011cd745e0;
                if ((puRam000000011cd74650[0x36] == 1) && (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 2)) {
                  if (((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0) &&
                     (*(uint1 *)(iRam000000011cd745e0 + 0xddc) = *(uint1 *)(iRam000000011cd745e0 + 0xddc) | 1,
                     *(int4 *)(iVar20 + 0xd38) == 1)) {
                    func_0x00011cd5a880();
                  }
                  pcVar19 = pcRam000000011cd745f0;
                  pcRam000000011cd745f0[0x6fc] = pcRam000000011cd745f0[0x6fc] & 0xbf;
                  if ((((*(char *)(iRam000000011cd745e0 + 0xaa0) != '\x05') || (1 < *(uint2 *)(pcVar19 + 0x71a))) ||
                      ((**(uint1 **)(pcVar19 + 0x7a8) >> 1 & 1) != 0)) ||
                     ((*(int4 *)(iRam000000011cd745e0 + 0x9ec) != 0 ||
                      (cVar9 = func_0x00011cd5d600(), cVar9 != '\x02')))) goto code_r0x00011cd70e60;
                }
                uVar10 = *puRam000000011cd74650;
                if ((1 < (uint1)(uVar10 - 6) && uVar10 != 3) && ((uVar10 != 4 || (*puRam000000011cd745d0 != 7)))) {
                  cVar9 = func_0x00011d272180(xRam000000011cd74678);
                  iVar20 = iRam000000011cd745e0;
                  if ((cVar9 == '\0') && (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 2)) {
                    if (((puRam000000011cd74650[0x33] == 1) || (puRam000000011cd74650[0x34] == 1)) ||
                       (puRam000000011cd74650[0x35] == 1)) {
                      cVar9 = func_0x00011cd5dce0();
                      pcVar19 = pcRam000000011cd745f0;
                      iVar20 = iRam000000011cd745e0;
                      if (((cVar9 == '\x01') && (*puRam000000011cd745d0 < 0x12)) &&
                         ((1L << ((uint8)*puRam000000011cd745d0 & 0x3f) & 0x30006U) != 0)) {
                        if (((uint1)pcRam000000011cd745f0[0x6fc] >> 6 & 1) != 0) {
                          pcRam000000011cd745f0[0x6fc] = pcRam000000011cd745f0[0x6fc] & 0xbf;
                          pcVar19[0x6fd] = pcVar19[0x6fd] | 0x80;
                        }
                        if ((**(uint1 **)(pcRam000000011cd745f0 + 0x7b0) >> 4 & 1) == 0) {
                          if ((*(char *)(iRam000000011cd745e0 + 0xd68) == '\x05') &&
                             (*(int4 *)(iRam000000011cd745e0 + 0x9ec) != 0)) goto code_r0x00011cd7363c;
                        }
                        else if (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0) {
                          if (*puRam000000011cd74650 == 2) {
                            *(uint1 *)(iRam000000011cd745e0 + 0x2ea9) = *(uint1 *)(iRam000000011cd745e0 + 0x2ea9) | 1;
                          }
                        }
                        else if (*(char *)(iRam000000011cd745e0 + 0xd68) == '\x05') goto code_r0x00011cd7363c;
                        iVar20 = iRam000000011cd74688;
                        *(xunknown2 *)(iRam000000011cd74688 + 0x1e) = 0;
                        *(xunknown2 *)(iVar20 + 0x20) = 0;
                        *(xunknown2 *)(iVar20 + 0x24) = 0;
                        *(xunknown2 *)(iVar20 + 0x40) = 0;
                        *(xunknown2 *)(iVar20 + 0x3c) = 0;
                        *pxRam000000011cd747e0 = 0;
                        *pxRam000000011cd747e8 = 0;
                        *pcRam000000011cd74680 = '\0';
                        *(xunknown2 *)(iVar20 + 8) = 0;
                      }
                      else {
                        if ((((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0) &&
                            (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0)) &&
                           (*(uint1 *)(iRam000000011cd745e0 + 0xddc) = *(uint1 *)(iRam000000011cd745e0 + 0xddc) | 1,
                           *(int4 *)(iVar20 + 0xd38) == 1)) {
                          func_0x00011cd5a880();
                        }
                        pcVar19 = pcRam000000011cd745f0;
                        pcRam000000011cd745f0[0x6fc] = pcRam000000011cd745f0[0x6fc] & 0xbf;
                        if ((**(uint1 **)(pcVar19 + 0x7b0) >> 4 & 1) == 0) {
                          if ((*(char *)(iRam000000011cd745e0 + 0xd68) != '\x05') ||
                             (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0)) {
code_r0x00011cd74410:
                            pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] & 0xbf;
                            if ((*puRam000000011cd745d0 != 3) || (*puRam000000011cd74650 != 2))
                            goto code_r0x00011cd70e60;
                          }
                        }
                        else {
                          if (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0) {
                            if (*puRam000000011cd74650 == 2) {
                              *(uint1 *)(iRam000000011cd745e0 + 0x2ea9) =
                                   *(uint1 *)(iRam000000011cd745e0 + 0x2ea9) | 1;
                              pcVar19[0x6fd] = pcVar19[0x6fd] & 0xbf;
                              if (*puRam000000011cd745d0 == 3) goto code_r0x00011cd7363c;
                            }
                            else {
                              pcVar19[0x6fd] = pcVar19[0x6fd] & 0xbf;
                            }
                            goto code_r0x00011cd70e60;
                          }
                          if (*(char *)(iRam000000011cd745e0 + 0xd68) != '\x05') goto code_r0x00011cd74410;
                        }
                      }
                    }
                    else if ((*(int4 *)(iRam000000011cd745e0 + 0x175c) == 2) &&
                            (cVar9 = func_0x00011d371860(), cVar9 == '\0')) {
                      if ((((*(uint1 *)(iVar20 + 0xddc) & 1) == 0) && (*(int4 *)(iVar20 + 0x9ec) == 0)) &&
                         (*(uint1 *)(iVar20 + 0xddc) = *(uint1 *)(iVar20 + 0xddc) | 1, *(int4 *)(iVar20 + 0xd38) == 1)
                         ) {
                        func_0x00011cd5a880();
                      }
                      pcRam000000011cd745f0[0x6fc] = pcRam000000011cd745f0[0x6fc] & 0xbf;
                      if ((*(char *)(iRam000000011cd745e0 + 0xd68) != '\x05') ||
                         (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0)) goto code_r0x00011cd70e60;
                    }
                  }
                }
code_r0x00011cd7363c:
                cVar9 = func_0x00011d1cd020();
                pcVar19 = pcRam000000011cd745f0;
                iVar20 = iRam000000011cd745e0;
                if ((cVar9 == '\x01') && (puRam000000011cd74650[0x36] == 0)) {
                  uVar10 = *puRam000000011cd745d0;
                  if (((0x11 < uVar10) || ((1L << ((uint8)uVar10 & 0x3f) & 0x30006U) == 0 && uVar10 != 7)) &&
                     (1 < (uint1)(uVar10 - 0xe) && uVar10 != 0x12)) {
                    if ((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0) {
                      *(uint1 *)(iRam000000011cd745e0 + 0xddc) = *(uint1 *)(iRam000000011cd745e0 + 0xddc) | 1;
                      iVar13 = *(int4 *)(iVar20 + 0xd38);
                      goto joined_r0x00011cd741e4;
                    }
                    goto code_r0x00011cd70e60;
                  }
                }
                if ((((*(int4 *)(iRam000000011cd745e0 + 0x17ac) - 2U & 0xfffffffd) == 0) &&
                    (((uint1)pcRam000000011cd745f0[0x6fd] >> 6 & 1) != 0)) &&
                   (*(char *)(iRam000000011cd74620 + 0x52f) == '\0')) goto code_r0x00011cd70e60;
                if (((1 < (uint1)(*puRam000000011cd74650 - 6)) && (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0)) &&
                   ((pcRam000000011cd745f0[0x564] == '\x02' &&
                    ((cVar9 = func_0x00011d1cccf0(), cVar9 == '\x01' &&
                     (uVar10 = pcVar19[0x6fd], (uVar10 >> 6 & 1) != 0)))))) {
                  pcVar19[0x6fd] = uVar10 & 0xbf;
                  goto code_r0x00011cd70e60;
                }
                if (((*(char *)(iRam000000011cd745e0 + 0xaa0) == '\x02') &&
                    ((*(int4 *)(iRam000000011cd745e0 + 0x8cc) == *(int4 *)(iRam000000011cd745e0 + 0x2fb4) ||
                     (cVar9 = func_0x00011cd4ed80(), cVar9 == '\0')))) || ((pcRam000000011cd745f0[0x706] & 1U) != 0))
                goto code_r0x00011cd70e60;
                if ((*(char *)(iRam000000011cd745e0 + 0xaa0) != '\b') || (*puRam000000011cd74650 != 0)) {
code_r0x00011cd736e8:
                  if ((*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0) ||
                     ((*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 1 || (cVar9 = func_0x00011cdaf510(), cVar9 == '\0')
                      ))) goto code_r0x00011cd71560;
                  goto code_r0x00011cd70e60;
                }
                if (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 1) {
                  if ((*(int4 *)(iRam000000011cd745e0 + 0x9ec) != 0) ||
                     (cVar9 = func_0x00011d272180(xRam000000011cd74678), cVar9 != '\0')) goto code_r0x00011cd70e60;
                  goto code_r0x00011cd736e8;
                }
                iVar13 = *(int4 *)(iRam000000011cd745e0 + 0x17ac);
                if ((iVar13 - 2U & 0xfffffffd) != 0) goto code_r0x00011cd71574;
                goto code_r0x00011cd715a0;
              }
            }
            goto code_r0x00011cd70e60;
          }
code_r0x00011cd71560:
          iVar13 = *(int4 *)(iRam000000011cd745e0 + 0x17ac);
          if ((iVar13 - 2U & 0xfffffffd) != 0) {
code_r0x00011cd71574:
            if (((*(int4 *)(iRam000000011cd745e0 + 0xca8) != 5) || (*(int4 *)(iRam000000011cd745e0 + 0x9ec) != 0)) ||
               (iVar13 != 0 || *(int4 *)(iRam000000011cd745e0 + 0x1428) != 0)) {
              if (((uint1)pcRam000000011cd745f0[0x6fd] >> 6 & 1) != 0) {
                pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] & 0xbf;
                cVar9 = func_0x00011d272180(xRam000000011cd74678);
                if ((cVar9 == '\0') &&
                   ((*puRam000000011cd74650 != 4 || (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 1)))) {
                  pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] & 0x7f;
                  goto code_r0x00011cd722a8;
                }
                pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] | 0x80;
              }
              goto code_r0x00011cd71590;
            }
code_r0x00011cd722a8:
            puRam000000011cd74650[1] = 2;
code_r0x00011cd71b58:
            func_0x00011cd5d810();
            pcRam000000011cd745f0[0x6fc] = pcRam000000011cd745f0[0x6fc] & 0x7f;
            *puRam000000011cd745d0 = 4;
            *pxRam000000011cd74618 = 0;
            puRam000000011cd74650[1] = 0;
            pcVar19 = pcRam000000011cd745f0;
            iVar20 = iRam000000011cd745e0;
            uVar24 = 4;
            if (((uint1)pcRam000000011cd745f0[0x700] >> 4 & 1) == 0) {
              cVar9 = func_0x00011d1ccd70();
              if (cVar9 == '\0') {
                cVar9 = func_0x00011cdaabd0();
                if (cVar9 == '\0') {
                  if (pcVar19[0x6fc] < '\0') goto code_r0x00011cd73254;
                  if (((*piRam000000011cd74670 != 0) && (((uint1)pcVar19[0x6fd] >> 4 & 1) != 0)) &&
                     (*puRam000000011cd74650 == 2)) goto code_r0x00011cd72d7c;
                  puVar1 = (uint1 *)(pcRam000000011cd745f0 + 0x8a);
                  pcRam000000011cd745f0[0x6fc] =
                       pcRam000000011cd745f0[0x6fc] & 0xc0U | 0x80 |
                       pcRam000000011cd745f0[0x6fc] & 0x1fU | ((uint1)(*puVar1 - 0x19) < 0x18) << 5;
                  puRam000000011cd74650[2] = *(uint1 *)(iRam000000011cd74610 + (uint8)*puVar1 * 0x3cc + 0x10);
                  if (*(int4 *)(iRam000000011cd745e0 + 0xd44) != 1) {
                    func_0x00011cda2160();
                  }
                  func_0x00011cd5bc80();
                  uVar10 = func_0x00011cd89ab0();
                  *(uint1 *)(iRam000000011cd745e0 + 0xddc) =
                       *(uint1 *)(iRam000000011cd745e0 + 0xddc) & 0xe0 |
                       *(uint1 *)(iRam000000011cd745e0 + 0xddc) & 0xf | (uVar10 & 1) << 4;
                  pcRam000000011cd745f0[0x6f8] = pcRam000000011cd745f0[0x6f8] & 0xbf;
                  func_0x00011cdac8e0(4);
                  if (*(char *)(iRam000000011cd745e8 + 0x106) != '\0') {
                    func_0x00011cdc9fd0();
                    pcVar19 = pcRam000000011cd746b0;
                    if (*pcRam000000011cd746b0 != '\0') {
                      func_0x00011cdc9d70();
                      *pcVar19 = '\0';
                    }
                  }
                  func_0x00011cd8d800();
                  func_0x00011cda1aa0(0,1);
                  func_0x00011cd8b540();
                  func_0x00011cd9c430();
                  func_0x00011cd9c630();
                  iVar20 = iRam000000011cd745e8;
                  func_0x00011cd89c10(0,*(uint1 *)(iRam000000011cd745e8 + 10) - 1);
                  func_0x00011cd8a980(0,*(uint1 *)(iVar20 + 10) - 1);
                  uVar23 = 0;
                }
                else if (pcVar19[0x6fc] < '\0') {
code_r0x00011cd73254:
                  if (param_1 == 2) goto code_r0x00011cd72d80;
                  uVar24 = func_0x00011cd6ffe8();
                  uVar24 = uVar24 & 0xff;
                  uVar23 = 0;
                }
                else {
                  if (*piRam000000011cd74670 != 0) {
code_r0x00011cd72d7c:
                    uVar24 = 0;
                    goto code_r0x00011cd72d80;
                  }
                  func_0x00011cdac8e0(4);
                  func_0x00011cd5bc80();
                  pcVar19[0x6fc] = pcVar19[0x6fc] | 0x80;
                  uVar23 = 0;
                }
              }
              else {
                uVar23 = 1;
              }
            }
            else {
              if ((((uint1)pcRam000000011cd745f0[0x6fb] >> 1 & 1) == 0) &&
                 (*(char *)(iRam000000011cd745e0 + 0xb7c) == '\x01')) {
                if (*(char *)(iRam000000011cd745e0 + 0xaa2) == '\0') {
                  cVar9 = func_0x00011d1ccd70();
                  if (cVar9 == '\0') {
code_r0x00011cd72d80:
                    uVar23 = 0;
                    goto code_r0x00011cd71b8c;
                  }
                  if (*(char *)(iVar20 + 0xaa2) == '\0') goto code_r0x00011cd71b7c;
                }
                cVar9 = func_0x00011d1cccf0();
                if (cVar9 == '\0') {
                  uVar23 = 0;
                  goto code_r0x00011cd71b8c;
                }
              }
code_r0x00011cd71b7c:
              uVar23 = (uint8)(*(int4 *)(iRam000000011cd745e0 + 0xd3c) != 2);
            }
code_r0x00011cd71b8c:
            if (*pcRam000000011cd74680 != '\0') {
              *pxRam000000011cd746b8 = 1;
            }
            *pcRam000000011cd74680 = '\0';
            pcVar19 = pcRam000000011cd745f0;
            if ((*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 1) &&
               (uVar10 = func_0x00011cdaa6a0(), (uVar24 == 0 & (uVar10 ^ 1)) != 0)) {
              func_0x00011cdc0130(1);
              cVar9 = func_0x00011d272180(xRam000000011cd74678);
              if (cVar9 == '\0') {
                uVar24 = 0;
              }
              else {
                pcVar19[0x706] = pcVar19[0x706] & 0xdd;
                uVar24 = 0;
              }
            }
            goto code_r0x00011cd70f08;
          }
code_r0x00011cd71590:
          if (*puRam000000011cd74650 != 3) {
code_r0x00011cd715a0:
            if ((*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 2) ||
               (((puRam000000011cd74650[0x36] != 1 || (*(char *)(iRam000000011cd745e0 + 0xaa0) != '\x05')) &&
                ((cVar9 = func_0x00011d1cd020(), cVar9 != '\x01' ||
                 ((0x11 < *puRam000000011cd745d0 || ((1L << ((uint8)*puRam000000011cd745d0 & 0x3f) & 0x30006U) == 0)))
                 ))))) {
              if (pcRam000000011cd745f0[0x6fd] < '\0') goto code_r0x00011cd7332c;
              uVar10 = *puRam000000011cd74650;
              uVar16 = (uint4)uVar10;
              if (2 < (uint1)(uVar10 - 6) && uVar10 != 3) {
                uVar16 = (uint4)uVar10;
                if (puRam000000011cd74650[0x32] == 3) {
                  if ((*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0 && uVar10 == 2) &&
                     (cVar9 = func_0x00011cd5b550(), cVar9 == '\x01')) {
                    uVar10 = *puRam000000011cd745d0;
                    if ((uVar10 < 0x12) && ((1L << ((uint8)uVar10 & 0x3f) & 0x30006U) != 0 || uVar10 == 3)) {
                      *pcRam000000011cd74680 = '\0';
                      iVar20 = iRam000000011cd74688;
                      *(xunknown2 *)(iRam000000011cd74688 + 0x24) = 0;
                      *(xunknown2 *)(iVar20 + 0x22) = 0;
                      *(xunknown2 *)(iVar20 + 0x26) = 0;
                      *(xunknown2 *)(iVar20 + 0x28) = 0;
                      uVar16 = extraout_w1;
                      goto code_r0x00011cd71614;
                    }
                  }
                }
                else {
code_r0x00011cd71614:
                  if ((puRam000000011cd74650[0x31] != 1) || (*(char *)(iRam000000011cd74620 + 0xb0) != '\t')) {
                    uVar10 = *puRam000000011cd745d0;
                    if (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 2) {
                      if (uVar10 != 6) goto code_r0x00011cd71658;
                    }
                    else if ((uVar10 != 6 && uVar10 != 0x15) ||
                            ((*(uint8 *)(puRam000000011cd74650 + 0x30) & 0xffffffff000000) != 0)) {
code_r0x00011cd71658:
                      if (*(int2 *)(*(int8 *)(iRam000000011cd745e0 + 0x3070) + 0xa0) ==
                          *(int2 *)(*(int8 *)(iRam000000011cd745e0 + 0x3070) + 0xa2)) {
                        if (puRam000000011cd74650[0x38] != 1) goto code_r0x00011cd72500;
                        goto code_r0x00011cd734a8;
                      }
                    }
                    goto code_r0x00011cd71670;
                  }
                }
                iVar20 = iRam000000011cd745e0;
                if (((*(uint1 *)(iRam000000011cd745e0 + 0xddc) & 1) == 0) &&
                   (*(uint1 *)(iRam000000011cd745e0 + 0xddc) = *(uint1 *)(iRam000000011cd745e0 + 0xddc) | 1,
                   *(int4 *)(iVar20 + 0xd38) == 1)) {
                  func_0x00011cd5a880();
                }
                goto code_r0x00011cd73760;
              }
              if (puRam000000011cd74650[0x38] != 1) {
                if (uVar10 != 8) goto code_r0x00011cd72500;
                if (*(int4 *)(iRam000000011cd745e0 + 0x1428) != 0) goto code_r0x00011cd734bc;
                goto code_r0x00011cd7252c;
              }
code_r0x00011cd734a8:
              if (uVar16 != 8) goto code_r0x00011cd73760;
              if (*(int4 *)(iRam000000011cd745e0 + 0x1428) == 0) goto code_r0x00011cd72500;
code_r0x00011cd734bc:
              iVar13 = *piRam000000011cd74668;
              iVar14 = func_0x00011cd8b6d0(*(xunknown4 *)(iRam000000011cd745e0 + 0x142c));
              if (iVar13 == iVar14) goto code_r0x00011cd72500;
              goto code_r0x00011cd71670;
            }
code_r0x00011cd71cd8:
            puVar1 = puRam000000011cd74650;
            if ((uint1)(*puRam000000011cd745d0 - 1) < 2) {
              if (*puRam000000011cd745d0 != 1) {
                *pxRam000000011cd74618 = 0;
                uVar16 = 2;
                goto code_r0x00011cd716a8;
              }
              if (puRam000000011cd74650[0x36] != 1) {
                *pxRam000000011cd74618 = 0;
                puVar1[1] = 0;
                *(xunknown1 *)(iRam000000011cd74688 + 0xdc) = 0;
                uVar24 = 0;
                if (*pcRam000000011cd746a8 != '\x02') {
                  uVar24 = func_0x00011cd6b5f0();
                  uVar24 = uVar24 & 0xff;
                }
                *pcRam000000011cd746a8 = '\x01';
                uVar23 = 1;
                goto code_r0x00011cd70f08;
              }
            }
            *puRam000000011cd745d0 = 0;
            *pxRam000000011cd74618 = 0;
            puRam000000011cd74650[1] = 0;
            func_0x00011cd5d810();
            uVar10 = *(uint1 *)(iRam000000011cd745e0 + 0xaa0);
            if (uVar10 == 4) {
code_r0x00011cd72920:
              uVar10 = *puRam000000011cd74650;
              if (uVar10 == 2) {
                if (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 2) goto code_r0x00011cd73434;
                if (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0) {
code_r0x00011cd73a58:
                  cVar9 = func_0x00011cd66100(0x11);
                  if (cVar9 == '\0') {
code_r0x00011cd71c8c:
                    iVar11 = func_0x00011cda9900();
                    if (iVar11 == 0) goto code_r0x00011cd7214c;
                    uVar24 = 1;
                  }
                  else {
                    uVar24 = 0x11;
                  }
                }
                else {
code_r0x00011cd7214c:
                  uVar24 = 3;
                }
              }
              else if (uVar10 == 5) {
code_r0x00011cd7316c:
                uVar24 = 8;
              }
              else if (uVar10 == 4) {
code_r0x00011cd73164:
                uVar24 = 7;
              }
              else {
                if (uVar10 != 6) {
                  if (uVar10 == 7) {
code_r0x00011cd738f4:
                    uVar24 = func_0x00011cdc26f0();
                    uVar24 = uVar24 & 0xff;
                    goto code_r0x00011cd71c84;
                  }
                  if (uVar10 == 8) goto code_r0x00011cd72154;
                  if (uVar10 == 9) {
                    if (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 2) goto code_r0x00011cd7314c;
code_r0x00011cd72970:
                    uVar24 = 0xf;
                    goto code_r0x00011cd71c9c;
                  }
                  goto code_r0x00011cd7214c;
                }
code_r0x00011cd7350c:
                uVar24 = 9;
              }
            }
            else if (uVar10 < 5) {
              uVar24 = 3;
              if (uVar10 != 2) {
                if (uVar10 == 3) {
                  uVar10 = *puRam000000011cd74650;
                  if (uVar10 == 6) goto code_r0x00011cd7350c;
                  if (uVar10 == 7) goto code_r0x00011cd738f4;
                  if (uVar10 != 8) goto code_r0x00011cd7214c;
code_r0x00011cd72154:
                  uVar24 = 0xd;
                }
                else {
code_r0x00011cd71d3c:
                  uVar24 = 0;
                }
              }
            }
            else {
              if (uVar10 == 6) goto code_r0x00011cd72920;
              if (uVar10 < 6) {
                uVar10 = *puRam000000011cd74650;
                if (uVar10 == 2) {
                  if (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 2) {
                    if (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0) {
                      cVar9 = func_0x00011cd6fe40();
                      if (cVar9 == '\0') {
                        cVar9 = func_0x00011cd66100(0x10);
                        uVar24 = 2;
                        if (cVar9 != '\0') {
                          uVar24 = 0x10;
                        }
                        goto code_r0x00011cd71c9c;
                      }
                      goto code_r0x00011cd73a58;
                    }
                    goto code_r0x00011cd7214c;
                  }
code_r0x00011cd73434:
                  if (*(int4 *)(iRam000000011cd745e0 + 0x9ec) == 0) {
                    uVar24 = 0x12;
                    *piRam000000011cd74658 = 1;
                  }
                  else {
                    uVar24 = 0x12;
                    *piRam000000011cd74658 = 4;
                  }
                }
                else {
                  if (uVar10 == 5) goto code_r0x00011cd7316c;
                  if (uVar10 == 4) goto code_r0x00011cd73164;
                  if (uVar10 == 6) goto code_r0x00011cd7350c;
                  if (uVar10 == 7) goto code_r0x00011cd738f4;
                  if (uVar10 == 8) goto code_r0x00011cd72154;
                  if (uVar10 != 9) goto code_r0x00011cd7214c;
                  if (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 2) {
                    if (((*(uint1 *)(*(int8 *)(pcRam000000011cd745f0 + 0x7b0) + 1) >> 1 & 1) == 0) &&
                       ((*(uint1 *)(iRam000000011cd745e0 + 0x8d0) & 9) == 1)) {
                      if (*(int4 *)(pcRam000000011cd745f0 + 0x5c4) == 1) {
                        uVar24 = (*(int2 *)(pcRam000000011cd745f0 + 0x718) < *(int2 *)(iRam000000011cd74628 + 0x596e))
                                 + 0xe;
                      }
                      else {
                        uVar24 = 0xe;
                      }
                      goto code_r0x00011cd71c9c;
                    }
                    goto code_r0x00011cd72970;
                  }
code_r0x00011cd7314c:
                  uVar24 = 0x12;
                  *piRam000000011cd74658 = 6;
                }
              }
              else {
                uVar24 = 0;
                if (uVar10 != 8) goto code_r0x00011cd71d3c;
                if (((uint1)(*puRam000000011cd74650 - 1) < 3 || *puRam000000011cd74650 == 9) &&
                   (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 2)) {
                  cVar9 = func_0x00011cdaabd0();
                  if (cVar9 != '\0') goto code_r0x00011cd72cd4;
                }
                else {
                  cVar9 = func_0x00011cdaabd0();
                  if (cVar9 != '\0') {
code_r0x00011cd72cd4:
                    *puRam000000011cd745d0 = 4;
                    pcRam000000011cd745f0[0x6fc] = pcRam000000011cd745f0[0x6fc] & 0x7f;
                    uVar24 = 4;
                    goto code_r0x00011cd71c9c;
                  }
code_r0x00011cd71c84:
                  if (uVar24 == 1) goto code_r0x00011cd71c8c;
                  if (uVar24 != 0x12) goto code_r0x00011cd71c9c;
                }
                uVar10 = *puRam000000011cd74650;
                if (uVar10 == 3) {
                  uVar24 = 0x12;
                  *piRam000000011cd74658 = 3;
                }
                else {
                  if (uVar10 == 9) goto code_r0x00011cd7314c;
                  if (uVar10 != 1) goto code_r0x00011cd73434;
                  uVar24 = 0x12;
                  *piRam000000011cd74658 = 2;
                }
              }
            }
code_r0x00011cd71c9c:
            pcRam000000011cd745f0[0x706] = pcRam000000011cd745f0[0x706] & 0xfe;
            uVar23 = 1;
            goto code_r0x00011cd70f08;
          }
          if (pcRam000000011cd745f0[0x6fd] < '\0') {
code_r0x00011cd7332c:
            pcRam000000011cd745f0[0x6fd] = pcRam000000011cd745f0[0x6fd] & 0x7f;
            goto code_r0x00011cd71670;
          }
          if (puRam000000011cd74650[0x38] == 1) {
code_r0x00011cd73760:
            cVar9 = func_0x00011cdaabd0();
            if ((cVar9 != '\0') && (cVar9 = func_0x00011cdaa6a0(), cVar9 == '\0')) {
code_r0x00011cd73778:
              func_0x00011cdc0130(0);
            }
code_r0x00011cd71670:
            puRam000000011cd74650[1] = 1;
code_r0x00011cd7167c:
            puVar1 = puRam000000011cd745d0;
            *puRam000000011cd745d0 = 0;
            *pxRam000000011cd74618 = 0;
            *pcRam000000011cd74660 = '\0';
            func_0x00011cd5bc80();
            uVar16 = (uint4)*puVar1;
            uVar24 = 0;
code_r0x00011cd716a8:
            puRam000000011cd74650[1] = 0;
            goto code_r0x00011cd716b0;
          }
code_r0x00011cd72500:
          if (((2 < (uint1)(*puRam000000011cd74650 - 6)) && (*piRam000000011cd74690 == 0x101)) &&
             (uVar10 = *(uint1 *)(piRam000000011cd74690 + 1), uVar16 = func_0x00011d1cf250(), uVar10 != uVar16))
          goto code_r0x00011cd71670;
code_r0x00011cd7252c:
          cVar9 = func_0x00011cdaabd0();
          if (cVar9 != '\0') {
            cVar9 = func_0x00011cdaa6a0();
            if ((cVar9 == '\0') && (*pcRam000000011cd74698 != '\0')) goto code_r0x00011cd73778;
            cVar9 = func_0x00011cdaa6a0();
            *pcRam000000011cd74698 = cVar9;
          }
          uVar16 = (uint4)*puRam000000011cd745d0;
          if (((*puRam000000011cd745d0 == 4) && (*(int4 *)(pcRam000000011cd745f0 + 0x6f0) == 2)) &&
             (*puRam000000011cd74650 == 2)) goto code_r0x00011cd71670;
          uVar10 = puRam000000011cd74650[1];
          if (uVar10 != 3) {
            if (uVar10 < 4) {
              if (uVar10 != 1) {
                if (uVar10 == 2) goto code_r0x00011cd71b58;
                goto code_r0x00011cd716a8;
              }
              goto code_r0x00011cd7167c;
            }
            if (uVar10 == 4) goto code_r0x00011cd71cd8;
            if (uVar10 == 5) goto code_r0x00011cd7143c;
            goto code_r0x00011cd716a8;
          }
        }
        else {
          if (*(int4 *)(iRam000000011cd745e0 + 0x1428) != 0) {
            *(xunknown1 *)(piRam000000011cd74668 + 7) = 1;
          }
          if ((*(char *)(iRam000000011cd74620 + 0x52f) == '\x01') && ((iVar13 - 2U & 0xfffffffd) == 0)) {
            *piRam000000011cd74670 = 1;
          }
          if (*(int4 *)(iRam000000011cd745e0 + 0x14f8) != 0x100) {
code_r0x00011cd70e50:
            pcRam000000011cd745f0[0x579] = '\x01';
          }
code_r0x00011cd70e60:
          puRam000000011cd74650[1] = 3;
        }
        func_0x00011cd5da60();
        *puRam000000011cd745d0 = 6;
        puRam000000011cd74650[1] = 0;
code_r0x00011cd70e88:
        uVar24 = 6;
        cVar9 = func_0x00011d272180(xRam000000011cd74678);
        if ((cVar9 != '\0') && ((puRam000000011cd74650[0x36] == 1 || (cVar9 = func_0x00011d1e69e0(), cVar9 != '\0'))))
        {
          pcVar19 = pcRam000000011cd745f0;
          pcVar19[0x94] = '\0';
          pcVar19[0x95] = '\0';
          pcVar19[0x96] = -0x80;
          pcVar19[0x97] = -1;
        }
        if ((((((uint1)pcRam000000011cd745f0[0x6fb] >> 1 & 1) == 0) &&
             (*(char *)(iRam000000011cd745e0 + 0xb7c) == '\x01')) &&
            ((((puRam000000011cd74650[0x36] == 0 &&
               ((cVar9 = func_0x00011d1e69e0(), cVar9 == '\0' && (cVar9 = func_0x00011d1cd030(), cVar9 == '\0')))) ||
              ((pcRam000000011cd745f0[0x564] == '\x02' && (cVar9 = func_0x00011d1cccf0(), cVar9 == '\x01')))) ||
             ((pcRam000000011cd745f0[0x706] & 9U) == 9)))) &&
           (func_0x00011cd9a150(), *(char *)(iRam000000011cd745e0 + 0xcd5) == '\0')) {
          func_0x00011cd76a00();
        }
        *pcRam000000011cd746b0 = '\x01';
        pcRam000000011cd745f0[0x706] = pcRam000000011cd745f0[0x706] & 0xf6;
        uVar23 = 1;
        goto code_r0x00011cd70f08;
      }
      iVar13 = func_0x00011cd4e4c0(4,pcRam000000011cd745f0 + 0x70c);
      if ((iVar13 == 2) &&
         (((*(char *)(iRam000000011cd745e0 + 0xcf0) != '\0' || (*(char *)(iRam000000011cd745e0 + 0xd19) != '\0')) ||
          (((((*(int4 *)(iRam000000011cd745e0 + 0xd64) != 0 ||
              (uVar16 = func_0x00011d272ca0(xRam000000011cd74638), uVar16 < 0x78)) &&
             ((*(int4 *)(iRam000000011cd745e0 + 0xd64) != 1 ||
              (uVar16 = func_0x00011d272ca0(xRam000000011cd74638), uVar16 < 0x78)))) &&
            ((*(int4 *)(iRam000000011cd745e0 + 0xd64) != 2 ||
             (uVar16 = func_0x00011d272ca0(xRam000000011cd74638), uVar16 < 0xf0)))) &&
           ((*(int4 *)(iRam000000011cd745e0 + 0xd64) != 3 ||
            (uVar16 = func_0x00011d272ca0(xRam000000011cd74638), uVar16 < 0x1e0)))))))) {
        pcVar19 = pcRam000000011cd745f0;
        iVar20 = iRam000000011cd745e0;
        if (*(char *)(iRam000000011cd745e0 + 0xb7c) != '\0') {
          pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] & 0xfdU | 4;
          func_0x00011cee4ed0(0,xRam000000011cd74648,xRam000000011cd74640);
          if (*(int4 *)(iVar20 + 0xd64) == 3) {
            iVar20 = *(int8 *)(pcVar19 + 0x7e0);
            *(uint1 *)(iVar20 + 1) = *(uint1 *)(iVar20 + 1) | 2;
          }
          else if (*(int4 *)(iVar20 + 0xd64) == 2) {
            iVar20 = *(int8 *)(pcVar19 + 0x7e0);
            *(uint1 *)(iVar20 + 1) = *(uint1 *)(iVar20 + 1) | 1;
          }
          goto code_r0x00011cd70dc4;
        }
      }
      pcRam000000011cd745f0[0x6fe] = pcRam000000011cd745f0[0x6fe] | 2;
      iVar20 = iRam000000011cd74630;
      iVar13 = *(uint2 *)(iRam000000011cd74630 + 0xfd6) + 1;
      *(char *)(iRam000000011cd74630 + 0xfd6) = (char)iVar13;
      *(char *)(iVar20 + 0xfd7) = (char)((uint4)iVar13 >> 8);
code_r0x00011cd721d4:
      uVar23 = 1;
      if (*puRam000000011cd745d0 != 6) {
        uVar24 = 6;
        goto code_r0x00011cd70f44;
      }
code_r0x00011cd711b0:
      *pxRam000000011cd747d8 = 6;
      uVar24 = 6;
      goto code_r0x00011cd70f88;
    }
    if (param_1 != 0) {
      if (param_1 == 2) {
        cVar9 = func_0x00011d370970();
        if (((cVar9 == '\0') && (*(int4 *)(iRam000000011cd745e0 + 0xd48) == 0)) &&
           (*(char *)(iRam000000011cd74620 + 0x102) != '\x03')) {
          if (*(char *)(iRam000000011cd74620 + 0x248) == '\x02') {
            func_0x00011cda88c0(0);
          }
          if ((*(int4 *)(pcRam000000011cd745f0 + 0x6f0) != 2) || (((uint1)pcRam000000011cd745f0[0x706] >> 2 & 1) == 0)
             ) goto code_r0x00011cd71284;
          goto code_r0x00011cd71d94;
        }
        *(xunknown4 *)(iRam000000011cd745e0 + 0x9ec) = 2;
        func_0x00011cd4e4c0(6,xRam000000011cd745f8);
        puVar1 = puRam000000011cd745d0;
        if (*puRam000000011cd745d0 == 4) {
          func_0x00011cdaab90();
          uVar16 = (uint4)*puVar1;
          goto code_r0x00011cd716b0;
        }
        func_0x00011cdaab90();
        uVar23 = 1;
        goto code_r0x00011cd71dec;
      }
      if (param_1 != 3) goto code_r0x00011cd70db8;
      uVar10 = *puRam000000011cd745d0;
      uVar16 = (uint4)uVar10;
      if ((uVar10 == 5 || uVar10 == 0x12) || (uVar10 = pcRam000000011cd745f0[0x700], (uVar10 >> 4 & 1) != 0)) {
code_r0x00011cd716b0:
        if (uVar16 < 0x16) {
                    /* WARNING: Could not recover jumptable at 0x00011cd716d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          uVar23 = (*(code *)((int8)*(int2 *)(iRam000000011cd746a0 + (uint8)uVar16 * 2) * 4 + 0x11cd716d8))();
          return uVar23;
        }
        uVar23 = 1;
        goto code_r0x00011cd70f08;
      }
      puRam000000011cd74650[1] = 0;
      iVar20 = iRam000000011cd745e0;
      if (*(int4 *)(pcVar19 + 0x6f0) == 2) {
        uVar24 = 0x12;
        *piRam000000011cd74658 = 5;
        *puVar1 = 0x12;
        piVar6 = piRam000000011cd74658;
        pcVar19 = pcRam000000011cd745f0;
        if (((uint1)pcRam000000011cd745f0[0x706] >> 2 & 1) == 0) {
          uVar24 = func_0x00011cdbf390(*piRam000000011cd74658);
          uVar24 = uVar24 & 0xff;
          if ((*piVar6 - 4U < 3) && (cVar9 = func_0x00011cdc0000(), cVar9 != '\0')) {
            pcVar19[0x706] = pcVar19[0x706] | 2;
            cVar9 = func_0x00011cdc0110();
            if (cVar9 != '\0') {
              pcVar19[0x706] = pcVar19[0x706] | 0x20;
            }
          }
          if ((*piRam000000011cd74658 == 5) &&
             ((cVar9 = func_0x00011cdc0310(), cVar9 != '\0' || (cVar9 = func_0x00011cdc0000(), cVar9 != '\0')))) {
            pcRam000000011cd745f0[0x700] = pcRam000000011cd745f0[0x700] | 0x30;
            uVar23 = 0;
          }
          else {
            uVar23 = ((uint8)(uint1)pcRam000000011cd745f0[0x6fa] ^ 0x20) >> 5 & 1;
          }
        }
        else {
          uVar23 = 1;
          if (*(char *)(iRam000000011cd745e0 + 0x2f32) == '\x01') {
            cVar9 = func_0x00011cdc0000();
            if (cVar9 != '\0') {
              pcVar19[0x706] = pcVar19[0x706] | 2;
              cVar9 = func_0x00011cdc0110();
              if (cVar9 != '\0') {
                pcVar19[0x706] = pcVar19[0x706] | 0x20;
              }
            }
            pcRam000000011cd745f0[0x700] = pcRam000000011cd745f0[0x700] | 0x10;
            if (*(char *)(iRam000000011cd745e0 + 0xaa0) == '\b') {
              uVar23 = 0;
              uVar24 = 4;
            }
            else {
              pcRam000000011cd745f0[0x700] = pcRam000000011cd745f0[0x700] | 0x20;
              uVar23 = 0;
              uVar24 = 4;
            }
          }
        }
        goto code_r0x00011cd70f08;
      }
      if (*(char *)(iRam000000011cd745e0 + 0xaa0) == '\b') {
        *puVar1 = 6;
        pcVar19[0x700] = uVar10 & 0xdf;
        uVar23 = 0;
        goto code_r0x00011cd711b0;
      }
      cVar9 = func_0x00011d1ea350();
      if (((cVar9 == '\0') || (*(char *)(iVar20 + 0xb7c) != '\x01')) &&
         (*(char *)(iRam000000011cd745e0 + 0xaa0) != '\x06')) goto code_r0x00011cd721d4;
      func_0x00011cd5db80();
      uVar23 = 1;
      if (*puRam000000011cd745d0 != 5) {
        uVar24 = 5;
        goto code_r0x00011cd70f44;
      }
code_r0x00011cd71258:
      *pxRam000000011cd747d8 = 5;
      uVar24 = 5;
      goto code_r0x00011cd70f88;
    }
    *(xunknown4 *)(iRam000000011cd745e0 + 0x9ec) = 0;
    func_0x00011cd4e4c0(6,xVar18);
    pcVar19 = pcRam000000011cd745f0;
    pcRam000000011cd745f0[0x700] = pcRam000000011cd745f0[0x700] & 0xbf;
    *pxRam000000011cd745d8 = 1;
    func_0x00011cdaab90();
    uVar23 = 0;
    if ((*(int4 *)(iVar20 + 0xca8) == 5) && (*(char *)(iRam000000011cd74620 + 0x1e2) != '\0')) {
      pcVar19[0x6fd] = pcVar19[0x6fd] | 0x80;
    }
code_r0x00011cd71dec:
    uVar24 = (uint4)*puRam000000011cd745d0;
    if (uVar24 != 4) {
      uVar24 = 4;
      goto code_r0x00011cd70f44;
    }
  }
  *pxRam000000011cd747d8 = 4;
code_r0x00011cd70f88:
  func_0x00011cd7beb0(uVar24);
  return uVar23;
}
