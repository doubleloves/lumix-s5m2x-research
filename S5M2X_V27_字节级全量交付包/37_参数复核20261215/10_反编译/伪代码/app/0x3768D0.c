
/* WARNING: Removing unreachable block (ram,0x00011cdab564) */
/* WARNING: Removing unreachable block (ram,0x00011cdab9ac) */
/* WARNING: Removing unreachable block (ram,0x00011cdab578) */
/* WARNING: Removing unreachable block (ram,0x00011cdab584) */
/* WARNING: Removing unreachable block (ram,0x00011cdab9b8) */
/* WARNING: Removing unreachable block (ram,0x00011cdabbc0) */
/* WARNING: Removing unreachable block (ram,0x00011cdabd2c) */
/* WARNING: Removing unreachable block (ram,0x00011cdabbc8) */
/* WARNING: Removing unreachable block (ram,0x00011cdac194) */
/* WARNING: Removing unreachable block (ram,0x00011cdabbd4) */
/* WARNING: Removing unreachable block (ram,0x00011cdab9c0) */
/* WARNING: Removing unreachable block (ram,0x00011cdab58c) */
/* WARNING: Removing unreachable block (ram,0x00011cdabb00) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5a4) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5a8) */
/* WARNING: Removing unreachable block (ram,0x00011cdabac4) */
/* WARNING: Removing unreachable block (ram,0x00011cdabb9c) */
/* WARNING: Removing unreachable block (ram,0x00011cdabd1c) */
/* WARNING: Removing unreachable block (ram,0x00011cdabba4) */
/* WARNING: Removing unreachable block (ram,0x00011cdac1a0) */
/* WARNING: Removing unreachable block (ram,0x00011cdabbb4) */
/* WARNING: Removing unreachable block (ram,0x00011cdabacc) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5b0) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5b8) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5c8) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5d8) */
/* WARNING: Removing unreachable block (ram,0x00011cdab5e8) */
/* WARNING: Removing unreachable block (ram,0x00011cdab66c) */
/* WARNING: Removing unreachable block (ram,0x00011cdab684) */
/* WARNING: Removing unreachable block (ram,0x00011cdab6b0) */
/* WARNING: Removing unreachable block (ram,0x00011cdab6e4) */
/* WARNING: Removing unreachable block (ram,0x00011cdab6f8) */
/* WARNING: Removing unreachable block (ram,0x00011cdab700) */
/* WARNING: Removing unreachable block (ram,0x00011cdab70c) */
/* WARNING: Removing unreachable block (ram,0x00011cdab710) */
/* WARNING: Removing unreachable block (ram,0x00011cdab714) */
/* WARNING: Removing unreachable block (ram,0x00011cdab724) */

void F_3768D0(int4 param_1)

{
  uint4 uVar1;
  int4 iVar2;
  uint2 *puVar3;
  uint4 uVar4;
  uint4 uVar5;
  int4 iVar6;
  int4 iVar7;
  char cVar8;
  xunknown2 xVar9;
  uint2 uVar10;
  int4 iVar11;
  uint4 uVar12;
  uint4 uVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  int2 iVar17;
  int8 *piVar18;
  bool bVar19;
  char cVar20;
  char cVar21;
  xunknown1 xVar22;
  uint2 uVar23;
  uint2 uVar24;
  int4 iVar25;
  uint4 uVar26;
  xunknown4 xVar27;
  int4 iVar28;
  uint4 uVar29;
  int8 iVar30;
  int8 iVar31;
  int8 *piVar32;
  uint8 uVar33;
  uint1 uVar34;
  bool bVar35;
  uint4 uVar36;
  uint4 uVar37;
  uint8 uVar38;
  uint2 *puVar39;
  int2 iVar40;
  uint4 uVar41;
  uint4 uVar42;
  uint8 uVar43;
  uint2 *puVar44;
  int4 iStack_a8;
  int4 iStack_a4;
  xunknown8 xStack_a0;
  xunknown8 xStack_98;
  xunknown1 axStack_88 [16];
  xunknown1 axStack_78 [16];
  xunknown8 xStack_68;
  xunknown8 *pxStack_60;
  uint2 uStack_58;
  uint2 uStack_56;
  xunknown1 axStack_50 [80];
  
  piVar32 = piRam000000011cdac820;
  uVar23 = *(uint2 *)(piRam000000011cdac820 + 1);
  *(xunknown1 *)((int8)piRam000000011cdac820 + 0xf) = 0;
  *(xunknown1 *)((int8)piVar32 + 0xf5) = 0;
  iVar30 = iRam000000011cdac818;
  cVar8 = *(char *)((int8)piVar32 + 0x106);
  iVar25 = *(int4 *)(iRam000000011cdac828 + 0xd64);
  bVar14 = iVar25 != 0 && 1 < iVar25 - 5U;
  if (bVar14) {
    if (iVar25 == 3) {
      func_0x00011d26ecf0(8,iRam000000011cdac810);
    }
    else if (iVar25 == 2) {
      func_0x00011d26ecf0(7,iRam000000011cdac810);
    }
    else if (iVar25 == 1) {
      func_0x00011d26ecf0(6,iRam000000011cdac810);
    }
    else {
      func_0x00011d26ecf0(0,iRam000000011cdac810);
    }
    iVar30 = iRam000000011cdac810;
    *piRam000000011cdac820 = iRam000000011cdac810;
  }
  else {
    *piVar32 = iRam000000011cdac818;
  }
  func_0x00011d274e50(iVar30 + 0x20,axStack_50);
  if (((*(char *)(iRam000000011cdac830 + 0xb0) == '\b' || *(char *)(iRam000000011cdac830 + 0xb0) == '\x19') &&
      (*(char *)(iRam000000011cdac830 + 0x115) == '\0')) || (cVar20 = func_0x00011cd7bdb0(), cVar20 != '\0')) {
    if ((*(char *)(iRam000000011cdac828 + 0x2e24) == '\0') || (*(int4 *)(iRam000000011cdac828 + 0x2e28) != 2)) {
      xVar22 = *(xunknown1 *)(iRam000000011cdac828 + 0x2780);
    }
    else {
      xVar22 = 0;
    }
  }
  else {
    xVar22 = 0;
  }
  iVar31 = iRam000000011cdac838;
  *(xunknown1 *)(iRam000000011cdac838 + 0x5d8) = xVar22;
  piVar32 = piRam000000011cdac820;
  uVar24 = *(uint2 *)(piRam000000011cdac820 + 1);
  iVar25 = func_0x00011cd8d770();
  cVar20 = func_0x00011cd7bdb0();
  cVar21 = func_0x00011d370a00();
  iVar30 = iRam000000011cdac828;
  piVar18 = piRam000000011cdac820;
  if (cVar21 == '\0') {
    if (*(char *)(iRam000000011cdac830 + 0x115) == '\x01') {
      *(xunknown2 *)(piVar32 + 1) = 0;
      *(xunknown1 *)((int8)piVar32 + 10) = 4;
      iVar30 = *piVar32;
    }
    else if (cVar20 == '\0' || iVar25 != 1) {
      if (cVar20 == '\0' || iVar25 != 2) {
        uVar34 = *(uint1 *)(iRam000000011cdac830 + 0xb0);
        if (uVar34 == 0xe) {
code_r0x00011cdac1c0:
          *(xunknown2 *)(piRam000000011cdac820 + 1) = 1;
          *(xunknown1 *)((int8)piVar18 + 10) = 0x54;
          iVar30 = *piVar18;
        }
        else if (uVar34 < 0xf) {
          if (uVar34 == 9) {
            iVar30 = *piVar32;
            if ((*(uint1 *)(iRam000000011cdac828 + 0x2ecd) < 2) ||
               (*(char *)(iRam000000011cdac828 + 0x2f22) != '\x01')) goto code_r0x00011cdabc38;
            *(xunknown2 *)(piVar32 + 1) = 6;
            *(xunknown1 *)((int8)piVar32 + 10) = 4;
          }
          else {
            if (uVar34 < 10) {
              if (uVar34 == 8) goto code_r0x00011cdac20c;
            }
            else {
              if (uVar34 == 0xb) {
                iVar30 = *piVar32;
                if ((uint1)(*(char *)(iRam000000011cdac828 + 0xd68) - 5U) < 2) {
code_r0x00011cdabc38:
                  *(xunknown2 *)(piRam000000011cdac820 + 1) = 0;
                  *(xunknown1 *)((int8)piVar18 + 10) = 4;
                }
                else if (*(int4 *)(iVar30 + 4) == 2) {
                  *(uint2 *)(piRam000000011cdac820 + 1) = (*(char *)(iRam000000011cdac828 + 0xd18) != '\0') + 7;
                  *(xunknown1 *)((int8)piVar18 + 10) = 4;
                }
                else {
                  if (*(int4 *)(iVar30 + 4) != 4) goto code_r0x00011cdabc38;
                  *(xunknown2 *)(piRam000000011cdac820 + 1) = 8;
                  *(xunknown1 *)((int8)piVar18 + 10) = 4;
                }
                goto code_r0x00011cdaad78;
              }
              if (uVar34 == 0xc) goto code_r0x00011cdac1c0;
            }
code_r0x00011cdac1e8:
            *(xunknown2 *)(piRam000000011cdac820 + 1) = 0;
            *(xunknown1 *)((int8)piVar18 + 10) = 4;
            iVar30 = *piVar18;
          }
        }
        else {
          if (uVar34 != 0x19) {
            if (uVar34 < 0x1a) {
              if (0x11 < uVar34) goto code_r0x00011cdac1c0;
            }
            else if (uVar34 == 0x1a) {
              if ((((((*(char *)(iRam000000011cdac830 + 0x10a) == '\x01') &&
                     (*(char *)(iRam000000011cdac828 + 0xd19) != '\0')) &&
                    (*(char *)(iRam000000011cdac830 + 0x1e2) == '\0')) ||
                   (*(int4 *)(iRam000000011cdac828 + 0xca8) == 5)) ||
                  ((*(char *)(iRam000000011cdac830 + 0x111) == '\x02' &&
                   ((*(char *)(iRam000000011cdac830 + 0x10a) == '\x01' ||
                    (*(char *)(iRam000000011cdac830 + 0x2a4) == '\x01')))))) &&
                 (*(char *)(iRam000000011cdac828 + 0x2e24) != '\0')) {
                *(xunknown1 *)((int8)piRam000000011cdac820 + 0xf5) = 1;
                if ((*(uint4 *)(iVar30 + 0x2e28) < 2) ||
                   (cVar20 = func_0x00011cdcbcd0(*(xunknown4 *)(iVar30 + 0x2ea0)), cVar20 != '\0'))
                goto code_r0x00011cdaba10;
                *(xunknown2 *)(piVar18 + 1) = 5;
                *(xunknown1 *)((int8)piVar18 + 10) = 4;
                iVar30 = iRam000000011cdac838;
                *(uint1 *)(iRam000000011cdac838 + 0x6fa) = *(uint1 *)(iRam000000011cdac838 + 0x6fa) | 0x80;
                **(uint1 **)(iVar30 + 0x7e0) = **(uint1 **)(iVar30 + 0x7e0) | 8;
                iVar30 = *piVar18;
              }
              else {
                if ((uVar24 & 0xfff) == 1) {
                  *(xunknown2 *)(iRam000000011cdac840 + 0x66) = 0xffff;
                }
                piVar32 = piRam000000011cdac820;
                *(xunknown2 *)(piRam000000011cdac820 + 1) = 1;
                *(xunknown1 *)((int8)piVar32 + 10) = 0x54;
                iVar30 = *piVar32;
              }
              goto code_r0x00011cdaad78;
            }
            goto code_r0x00011cdac1e8;
          }
code_r0x00011cdac20c:
          if (iVar25 == 1) goto code_r0x00011cdaba10;
          if (iVar25 == 2) {
            *(xunknown2 *)(piRam000000011cdac820 + 1) = 5;
            *(xunknown1 *)((int8)piVar18 + 10) = 4;
            iVar30 = iRam000000011cdac838;
            *(uint1 *)(iRam000000011cdac838 + 0x6fa) = *(uint1 *)(iRam000000011cdac838 + 0x6fa) | 0x80;
            **(uint1 **)(iVar30 + 0x7e0) = **(uint1 **)(iVar30 + 0x7e0) | 8;
            iVar30 = *piVar18;
          }
          else {
            iVar30 = *piRam000000011cdac820;
            if (uVar34 == 0x19) goto code_r0x00011cdabc38;
            if ((uVar24 & 0xfff) == 1) {
              *(xunknown2 *)(iRam000000011cdac840 + 0x66) = 0xffff;
            }
            piVar32 = piRam000000011cdac820;
            *(xunknown2 *)(piRam000000011cdac820 + 1) = 1;
            *(xunknown1 *)((int8)piVar32 + 10) = 0x54;
          }
        }
      }
      else {
        *(xunknown2 *)(piVar32 + 1) = 5;
        *(xunknown1 *)((int8)piVar32 + 10) = 4;
        *(uint1 *)(iVar31 + 0x6fa) = *(uint1 *)(iVar31 + 0x6fa) | 0x80;
        **(uint1 **)(iVar31 + 0x7e0) = **(uint1 **)(iVar31 + 0x7e0) | 8;
        iVar30 = *piVar32;
      }
    }
    else {
code_r0x00011cdaba10:
      piVar32 = piRam000000011cdac820;
      *(xunknown2 *)(piRam000000011cdac820 + 1) = 4;
      *(xunknown1 *)((int8)piVar32 + 10) = 4;
      iVar30 = *piVar32;
    }
  }
  else {
    iVar30 = *piVar32;
    if (*(int4 *)(iVar30 + 4) == 1) {
      *(uint2 *)(piVar32 + 1) = (*(char *)(iRam000000011cdac828 + 0xd18) != '\0') + 7;
      *(xunknown1 *)((int8)piVar32 + 10) = 4;
    }
    else if (*(int4 *)(iVar30 + 4) == 4) {
      *(xunknown2 *)(piVar32 + 1) = 8;
      *(xunknown1 *)((int8)piVar32 + 10) = 4;
    }
    else {
      *(xunknown2 *)(piVar32 + 1) = 0;
      *(xunknown1 *)((int8)piVar32 + 10) = 4;
    }
  }
code_r0x00011cdaad78:
  if (*(int4 *)(iVar30 + 4) == 5) {
    xVar27 = 1;
code_r0x00011cdab504:
    *(xunknown4 *)(piRam000000011cdac820 + 0x1d) = xVar27;
    **(uint1 **)(iRam000000011cdac838 + 0x7e0) = **(uint1 **)(iRam000000011cdac838 + 0x7e0) | 0x80;
  }
  else {
    if (*(int4 *)(iVar30 + 4) == 3) {
      xVar27 = 2;
      goto code_r0x00011cdab504;
    }
    *(xunknown4 *)(piRam000000011cdac820 + 0x1d) = 0;
  }
  piVar32 = piRam000000011cdac820;
  if ((*(uint1 *)(iRam000000011cdac828 + 0xde0) >> 1 & 1) == 0) {
    if ((*(uint1 *)(iRam000000011cdac828 + 0xde1) >> 1 & 1) == 0) {
      if (param_1 == 7 || param_1 == 10) {
        *(xunknown2 *)(piRam000000011cdac820 + 1) = 0x2001;
        *(xunknown1 *)((int8)piVar32 + 10) = 0xb;
      }
      else if (*(char *)(iRam000000011cdac830 + 0x1d) == '\0') {
        if ((*(int4 *)(iRam000000011cdac828 + 0x9ec) == 0) && (*(char *)(iRam000000011cdac830 + 0x1e2) != '\0')) {
          *(xunknown2 *)(piRam000000011cdac820 + 1) = 9;
          *(xunknown1 *)((int8)piVar32 + 10) = 4;
        }
        else if ((*(uint1 *)(iRam000000011cdac838 + 0x6fd) >> 4 & 1) == 0) {
code_r0x00011cdac104:
          cVar20 = func_0x00011d272180(xRam000000011cdac850);
          if ((cVar20 == '\0') && (1 < (uint1)(*(char *)(iRam000000011cdac828 + 0xd68) - 5U))) {
            if (((*(uint1 *)(iRam000000011cdac838 + 0x6f8) >> 6 & 1) != 0) ||
               ((*(uint1 *)(iRam000000011cdac828 + 0xddc) >> 4 & 1) != 0)) {
              if (*(char *)(iRam000000011cdac830 + 0x115) == '\x01') {
                *(xunknown2 *)(piRam000000011cdac820 + 1) = 0;
              }
              piVar32 = piRam000000011cdac820;
              if ((int4)piRam000000011cdac820[0x1d] == 0) {
                uVar26 = func_0x00011d272ca0(xRam000000011cdac850);
                if (uVar26 < 0x79) {
                  *(uint2 *)(piVar32 + 1) = *(uint2 *)(piVar32 + 1) | 0x8000;
                  *(xunknown1 *)((int8)piVar32 + 10) = 0x34;
                }
                *(xunknown1 *)((int8)piRam000000011cdac820 + 0xf) = 1;
              }
            }
          }
          else {
            cVar20 = func_0x00011cd85a70();
            if (cVar20 != '\0') {
              puVar3 = (uint2 *)(piRam000000011cdac820 + 1);
              if (*puVar3 != 1) {
                *(xunknown1 *)((int8)piRam000000011cdac820 + 10) = 0x21;
              }
              *(uint2 *)(piRam000000011cdac820 + 1) = *puVar3 | 0x4000;
            }
          }
        }
        else if (*(char *)(iRam000000011cdac830 + 0x10a) == '\x01') {
          if (*(char *)(iRam000000011cdac830 + 0xb0) == '\v') goto code_r0x00011cdac104;
          if (*pcRam000000011cdac848 != '\x02') {
            if ((*(int4 *)(iRam000000011cdac828 + 0xca8) != 5) &&
               ((*(char *)(iRam000000011cdac828 + 0xd19) == '\0' || (*(char *)(iRam000000011cdac830 + 0x1e2) != '\0'))
               )) goto code_r0x00011cdabca0;
            goto code_r0x00011cdabcac;
          }
code_r0x00011cdabcbc:
          piVar32 = piRam000000011cdac820;
          uVar24 = *(uint2 *)(piRam000000011cdac820 + 1) | 0x2000;
          *(uint2 *)(piRam000000011cdac820 + 1) = uVar24;
          if (uVar24 == 0x2001) {
            if ((**(char **)(iRam000000011cdac838 + 0x800) < '\0') &&
               (uVar26 = func_0x00011d272ca0(xRam000000011cdac850), uVar26 < 0x3d)) {
              *(xunknown1 *)((int8)piVar32 + 10) = 0x35;
            }
            else {
              *(xunknown1 *)((int8)piRam000000011cdac820 + 10) = 0xb;
            }
          }
          else {
            if (uVar24 != 0x2004) {
              if (uVar24 == 0x2005) {
                *(xunknown1 *)((int8)piVar32 + 10) = 0x1e;
                goto code_r0x00011cdaadb8;
              }
              if (uVar24 != 0x2006) goto code_r0x00011cdac3b0;
            }
            *(xunknown1 *)((int8)piRam000000011cdac820 + 10) = 6;
          }
        }
        else {
          if ((*pcRam000000011cdac848 != '\x02') && (*(int4 *)(iRam000000011cdac828 + 0xca8) != 5)) {
code_r0x00011cdabca0:
            cVar20 = F_374BD0();
            if (cVar20 == '\0') goto code_r0x00011cdac104;
          }
code_r0x00011cdabcac:
          if (*(char *)(iRam000000011cdac830 + 0xb0) != '\v') goto code_r0x00011cdabcbc;
          *(xunknown2 *)(piRam000000011cdac820 + 1) = 0x2000;
code_r0x00011cdac3b0:
          *(xunknown1 *)((int8)piRam000000011cdac820 + 10) = 4;
        }
      }
      else {
        *(xunknown2 *)(piRam000000011cdac820 + 1) = 2;
        *(xunknown1 *)((int8)piVar32 + 10) = 4;
      }
    }
    else {
      *(xunknown2 *)(piRam000000011cdac820 + 1) = 10;
      *(xunknown1 *)((int8)piVar32 + 10) = 5;
    }
  }
  else {
    *(xunknown2 *)(piRam000000011cdac820 + 1) = 3;
    *(xunknown1 *)((int8)piVar32 + 10) = 4;
  }
code_r0x00011cdaadb8:
  piVar32 = piRam000000011cdac820;
  uVar34 = 0;
  if ((*(uint4 *)(*piRam000000011cdac820 + 0xc) & 0x7f) == 1) {
    uVar34 = (uint1)((*(uint1 *)(*(int8 *)(iRam000000011cdac838 + 0x7a8) + 1) ^ 0x40) >> 6) & 1;
  }
  *(uint1 *)((int8)piRam000000011cdac820 + 0xd) = uVar34;
  bVar35 = false;
  if ((((uint1)(*(char *)(iRam000000011cdac830 + 0x1d4) - 1U) < 2) &&
      (*(char *)(iRam000000011cdac830 + 0x1d7) == '\x03')) && (bVar35 = param_1 == 9 || param_1 == 0, bVar35)) {
    if (*(char *)(iRam000000011cdac828 + 0xd56) == '\0') {
      *(xunknown2 *)(piVar32 + 1) = 1;
      *(xunknown1 *)((int8)piVar32 + 10) = 0x54;
    }
    else {
      bVar35 = false;
    }
  }
  piVar32 = piRam000000011cdac820;
  *(bool *)(piRam000000011cdac820 + 0x1b) = bVar35;
  uVar26 = func_0x00011d272ca0(xRam000000011cdac850);
  uVar24 = *(uint2 *)(piVar32 + 1);
  uVar42 = (uint4)uVar24;
  if (((uVar26 < 0x3d) && ((uint2)(uVar24 + 0xdffc) < 2 || uVar24 == 0x2001)) &&
     ((*(char *)(iRam000000011cdac828 + 0x1485) == '\x01' &&
      ((*(int4 *)(iRam000000011cdac838 + 0x6f0) == 1 && (*(uint4 *)(iRam000000011cdac828 + 0x2e3c) < 4)))))) {
    *(xunknown1 *)((int8)piVar32 + 0x106) = 1;
    if (cVar8 == '\0') {
      func_0x00011cdc9d70();
      uVar42 = (uint4)*(uint2 *)(piVar32 + 1);
    }
  }
  else {
    *(xunknown1 *)((int8)piRam000000011cdac820 + 0x106) = 0;
  }
  iVar30 = iRam000000011cdac858;
  *(char *)(iRam000000011cdac858 + 0xfb2) = (char)uVar42;
  *(char *)(iVar30 + 0xfb3) = (char)(uVar42 >> 8);
  uVar34 = *(uint1 *)(iRam000000011cdac830 + 0x2c2);
  if (uVar34 == 3) {
    *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf000f;
code_r0x00011cdaaf84:
    if (uVar42 == 3) goto code_r0x00011cdaaeb8;
code_r0x00011cdaaf8c:
    iVar31 = iRam000000011cdac840;
    iVar30 = iRam000000011cdac830;
    piVar32 = piRam000000011cdac820;
    if (((int4)piRam000000011cdac820[0x1d] == 0) && (uVar42 != 4)) {
      if (uVar42 == 5) {
        *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
        *(xunknown1 *)((int8)piVar32 + 0xb) = 4;
        iVar30 = *piVar32;
      }
      else if ((uVar42 - 7 & 0xffff) < 2) {
        uVar24 = func_0x00011d370a00();
        *(uint2 *)(iRam000000011cdac840 + 4) = uVar24 & 0xff;
        piVar32 = piRam000000011cdac820;
        *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 3;
        uVar42 = (uint4)*(uint2 *)(piVar32 + 1);
        iVar30 = *piVar32;
      }
      else if ((uVar42 & 0xffffbfff) == 1) {
        cVar20 = *(char *)(iRam000000011cdac830 + 0xb0);
        bVar19 = (cVar20 - 0xeU & 0xfb) == 0;
        bVar35 = (uint1)(cVar20 - 0x15U) < 4;
        bVar15 = bVar19 || bVar35;
        if (bVar19 || bVar35) {
          *(xunknown2 *)(iRam000000011cdac840 + 4) = 0xffff;
          *(xunknown1 *)(iVar31 + 2) = 0;
          *(xunknown1 *)((int8)piVar32 + 0xb) = 0;
          *(xunknown8 *)(iVar31 + 0xd4) = 0;
          *(xunknown8 *)(iVar31 + 0xcc) = 0;
          *(xunknown8 *)(iVar31 + 0xe4) = 0;
          *(xunknown8 *)(iVar31 + 0xdc) = 0;
          *(xunknown8 *)(iVar31 + 0xf4) = 0;
          *(xunknown8 *)(iVar31 + 0xec) = 0;
          *(xunknown8 *)(iVar31 + 0x104) = 0;
          *(xunknown8 *)(iVar31 + 0xfc) = 0;
          *(xunknown2 *)(iVar31 + 0x10c) = 0;
          *(xunknown2 *)(iVar31 + 0x10e) = 0;
          *(xunknown2 *)(iVar31 + 0x110) = 0;
          bVar16 = false;
          uVar38 = 0;
          bVar19 = false;
          uVar34 = 0;
          bVar35 = false;
          uVar43 = 0;
          uVar24 = 0;
          *(xunknown8 *)(iVar31 + 8) = 0;
          *(xunknown8 *)(iVar31 + 0x118) = 0;
          puVar44 = puRam000000011cdac860;
          puVar3 = puRam000000011cdac860 + 0x13b;
          puVar39 = puRam000000011cdac860;
          do {
            uVar10 = *puVar39;
            if ((*(uint4 *)(iVar30 + (uint8)(uVar10 >> 5) * 4 + 0x184) >> (uint8)(uVar10 & 0x1f) & 1) != 0) {
              if (uVar34 < 0x31) {
                *(uint2 *)(iRam000000011cdac840 + (uint8)uVar34 * 2 + 0x6a) = uVar10;
                uVar38 = uVar38 * 2 | 1;
                uVar34 = uVar34 + 1;
                bVar19 = bVar15;
                bVar16 = bVar15;
              }
              uVar33 = (uint8)(*(uint1 *)(iRam000000011cdac808 + (int4)(uint4)uVar10) - 0x31 & 0xffff);
              uVar43 = uVar43 | 1L << (uVar33 & 0x3f);
              iVar31 = iRam000000011cdac840 + uVar33 * 2 + 0xc0;
              bVar35 = bVar15;
              if (cVar20 == '\x12') {
                *(int2 *)(iVar31 + 0xc) = *(int2 *)(iVar31 + 0xc) + 200;
                uVar24 = uVar24 + 200;
              }
              else {
                iVar40 = *(int2 *)(iRam000000011cdac868 + (int8)(int4)(uint4)uVar10 * 2);
                *(int2 *)(iVar31 + 0xc) = iVar40 + *(int2 *)(iVar31 + 0xc);
                uVar24 = iVar40 + uVar24;
              }
            }
            puVar39 = puVar39 + 1;
          } while (puVar3 != puVar39);
          if (bVar35) {
            *(uint8 *)(iRam000000011cdac840 + 0x118) = uVar43;
          }
          if (bVar19) {
            *(uint1 *)((int8)piRam000000011cdac820 + 0xb) = uVar34;
          }
          if (bVar16) {
            *(uint8 *)(iRam000000011cdac840 + 8) = uVar38;
          }
          if (uVar24 < 0x400) {
            uVar43 = *(uint8 *)(iRam000000011cdac840 + 0x118);
            uVar38 = 0;
            do {
              if ((uVar43 >> (uVar38 & 0x3f) & 1) != 0) {
                *(xunknown2 *)(iRam000000011cdac840 + uVar38 * 2 + 0xcc) = 0x400;
              }
              uVar38 = uVar38 + 1;
            } while (uVar38 != 0x23);
          }
          iVar30 = iRam000000011cdac830;
          if (*(uint1 *)((int8)piRam000000011cdac820 + 0xb) < 0x31) {
            uVar42 = (uint4)*(uint1 *)((int8)piRam000000011cdac820 + 0xb);
            uVar26 = 0x31 - uVar42 & 0xffff;
            do {
              uVar24 = *puVar44;
              if ((*(uint4 *)(iVar30 + (uint8)(uVar24 >> 5) * 4 + 0x184) >> (uint8)(uVar24 & 0x1f) & 1) == 0) {
                uVar26 = uVar26 - 1 & 0xffff;
                *(uint2 *)(iRam000000011cdac840 + (int8)(int4)(uVar42 + uVar26) * 2 + 0x6a) = uVar24;
                if (uVar26 == 0) break;
              }
              puVar44 = puVar44 + 1;
            } while (puVar44 != puVar39);
            iVar30 = iRam000000011cdac840;
            if (uVar42 == 0) {
              *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
              piVar32 = piRam000000011cdac820;
              uVar38 = 0x1dce0e1ff;
              if (9 < *(int2 *)((int8)piRam000000011cdac820 + 0x102)) {
                uVar38 = 0xffffffffffffffff;
              }
              iVar31 = piRam000000011cdac820[0x20];
              uVar42 = (uint4)*(uint2 *)(piRam000000011cdac820 + 1);
              *(xunknown8 *)(iVar30 + 8) = 0xffffffffffffffff;
              uVar43 = uVar38 & 0x1ffffff;
              if (0xf < (int2)iVar31) {
                uVar43 = uVar38;
              }
              *(uint8 *)(iVar30 + 0x118) = uVar43;
              *(xunknown1 *)((int8)piVar32 + 0xb) = *(xunknown1 *)((int8)piVar32 + 10);
            }
            else {
              uVar42 = (uint4)*(uint2 *)(piRam000000011cdac820 + 1);
            }
          }
          iVar30 = *piRam000000011cdac820;
          if (*(char *)(iRam000000011cdac840 + 3) == '\0') {
            *(xunknown1 *)(iRam000000011cdac840 + 3) =
                 *(xunknown1 *)(iRam000000011cdac808 + (int4)(uint4)*(uint2 *)(iRam000000011cdac840 + 0x6a));
          }
        }
        else if (cVar20 == '\x14') {
          *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 0;
          iVar40 = *(int2 *)(iVar30 + 0x282);
          uVar38 = (uint8)*(uint4 *)((int8)piVar32 + 0xfc);
          iVar30 = iRam000000011cdac870 + uVar38 * 0x13b;
          *(xunknown8 *)(iVar31 + 8) = 0;
          *(xunknown8 *)(iVar31 + 0x118) = 0;
          *(uint2 *)(iVar31 + 4) = iVar40 + 1U;
          iVar25 = (uint2)(iVar40 + 1U) - 1;
          *(xunknown1 *)(iVar31 + 2) = *(xunknown1 *)(iVar30 + iVar25);
          if (*(char *)(iVar31 + 3) == '\0') {
            *(xunknown1 *)(iVar31 + 3) = *(xunknown1 *)(iRam000000011cdac808 + iVar25);
          }
          if (((uVar42 == 0x4001) && (*(int4 *)(iRam000000011cdac828 + 0x9ec) != 0)) &&
             (*(int2 *)(iRam000000011cdac840 + 0x128) == iVar40)) {
            uVar34 = *(uint1 *)(iRam000000011cdac840 + 3);
            if (uVar34 < 0x31) {
              uVar34 = *(uint1 *)(iRam000000011cdac878 + uVar38 * 0x13b +
                                 (int8)(int4)((uint4)*(uint2 *)(iRam000000011cdac840 + 0x124) +
                                             (int4)*(int2 *)(iRam000000011cdac888 + (int8)(int4)(uint4)uVar34 * 2)));
              uVar38 = (uint8)uVar34;
              *(uint2 *)(iRam000000011cdac840 + 100) = (uint2)uVar34;
            }
            else {
              uVar34 = *(uint1 *)(iRam000000011cdac878 + uVar38 * 0x13b +
                                 (int8)*(int2 *)(iRam000000011cdac880 + (int8)(int4)(uVar34 - 0x31) * 2));
              uVar38 = (uint8)uVar34;
              *(uint2 *)(iRam000000011cdac840 + 100) = (uint2)uVar34;
            }
          }
          else {
            uVar34 = *(uint1 *)(iRam000000011cdac878 + uVar38 * 0x13b + (int8)iVar25);
            uVar38 = (uint8)uVar34;
            *(uint2 *)(iRam000000011cdac840 + 100) = (uint2)uVar34;
          }
          iVar25 = (int4)(uVar38 * 0x86186187 >> 0x20);
          uVar26 = iVar25 + ((uint4)((int4)uVar38 - iVar25) >> 1) >> 4;
          bVar19 = false;
          bVar35 = false;
          iVar30 = 0;
          uVar33 = 0;
          cVar20 = '\0';
          uVar43 = 0;
          do {
            uVar29 = (uint4)iVar30 & 0xffff;
            if ((*(uint4 *)(iRam000000011cdac830 + (uint8)(uVar29 >> 5) * 4 + 0x184) >> (uint8)((uint4)iVar30 & 0x1f)
                & 1) != 0) {
              uVar36 = uVar29 / 0x15 - (uVar26 & 0xffff);
              if ((((uVar36 & 0xffff) + 3 & 0xffff) < 7) &&
                 (uVar29 = uVar29 % 0x15 - ((int4)uVar38 + uVar26 * -0x15 & 0xffff),
                 ((uVar29 & 0xffff) + 3 & 0xffff) < 7)) {
                uVar33 = uVar33 | 1L << ((uint8)*(uint1 *)(iRam000000011cdac890 +
                                                          ((int2)uVar36 * 7 + 0x18 + (int4)(int2)uVar29)) & 0x3f);
                cVar20 = cVar20 + '\x01';
                bVar19 = true;
                bVar35 = true;
              }
              uVar29 = (uint4)*(uint1 *)(iVar30 + iRam000000011cdac808);
              if (uVar29 < 0x31) {
                uVar29 = 0x31;
              }
              uVar43 = uVar43 | 1L << ((uint8)(uVar29 - 0x31) & 0x3f);
              bVar15 = true;
            }
            iVar30 = iVar30 + 1;
          } while (iVar30 != 0x13b);
          if (bVar15) {
            *(uint8 *)(iRam000000011cdac840 + 0x118) = uVar43;
          }
          if (bVar35) {
            *(char *)((int8)piRam000000011cdac820 + 0xb) = cVar20;
          }
          if (bVar19) {
            *(uint8 *)(iRam000000011cdac840 + 8) = uVar33;
          }
          *(int2 *)(iRam000000011cdac840 + 0x128) = iVar40;
          iVar30 = *piRam000000011cdac820;
        }
        else {
          *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
          *(xunknown1 *)(iVar31 + 2) = 0;
          uVar38 = 0x1dce0e1ff;
          if (9 < *(int2 *)((int8)piVar32 + 0x102)) {
            uVar38 = 0xffffffffffffffff;
          }
          iVar30 = piVar32[0x20];
          *(xunknown8 *)(iVar31 + 8) = 0xffffffffffffffff;
          uVar43 = uVar38 & 0x1ffffff;
          if (0xf < (int2)iVar30) {
            uVar43 = uVar38;
          }
          *(uint8 *)(iVar31 + 0x118) = uVar43;
          *(xunknown1 *)((int8)piVar32 + 0xb) = *(xunknown1 *)((int8)piVar32 + 10);
          iVar30 = *piVar32;
        }
      }
      else {
        *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
        iVar30 = *piVar32;
        if (uVar42 >> 0xf == 0) {
          if (uVar42 == 9) goto code_r0x00011cdac0f8;
          if ((uVar42 >> 0xe & 1) == 0) {
            *(xunknown1 *)((int8)piVar32 + 0xb) = *(xunknown1 *)((int8)piVar32 + 10);
          }
          else {
            *(xunknown1 *)((int8)piVar32 + 0xb) = 8;
          }
        }
        else if (*(int4 *)(iRam000000011cdac838 + 0x5cc) == 0) {
code_r0x00011cdac0f8:
          *(xunknown1 *)((int8)piVar32 + 0xb) = 2;
        }
        else if (((((*(int4 *)(iRam000000011cdac838 + 0x5cc) == 3) &&
                   ((**(uint1 **)(iRam000000011cdac838 + 0x7a0) >> 6 & 1) == 0)) &&
                  ((-1 < (char)**(uint1 **)(iRam000000011cdac838 + 0x7a0) ||
                   ((*(uint4 *)(iVar30 + 0xc) & 0x7f00) != 0)))) &&
                 (((*(uint4 *)(iVar30 + 0xc) & 0x7f) == 3 && (*(int4 *)(iRam000000011cdac828 + 0xca8) != 5)))) &&
                ((*(char *)(iRam000000011cdac830 + 0x10a) != '\x01' ||
                 ((*(char *)(iRam000000011cdac828 + 0xd19) == '\0' ||
                  (*(char *)(iRam000000011cdac830 + 0x1e2) != '\0')))))) {
          *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = *(xunknown1 *)((int8)piRam000000011cdac820 + 10);
        }
        else {
          *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 3;
        }
      }
    }
    else {
      *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
      *(xunknown1 *)((int8)piVar32 + 0xb) = 3;
      iVar30 = *piVar32;
    }
  }
  else {
    if (uVar34 < 4) {
      if (uVar34 == 1) {
        *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xd0015;
      }
      else if (uVar34 == 2) {
        *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xb0015;
      }
      else {
code_r0x00011cdaaf74:
        *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf0015;
      }
      goto code_r0x00011cdaaf84;
    }
    if (uVar34 == 5) {
      *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf0013;
      goto code_r0x00011cdaaf84;
    }
    if (uVar34 < 5) {
      *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0x90015;
      goto code_r0x00011cdaaf84;
    }
    if (uVar34 != 6) goto code_r0x00011cdaaf74;
    *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf000d;
    if (uVar42 != 3) goto code_r0x00011cdaaf8c;
code_r0x00011cdaaeb8:
    *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
    piVar32 = piRam000000011cdac820;
    *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 1;
    iVar30 = *piVar32;
  }
  if (uVar23 != uVar42) {
    *pxRam000000011cdac898 = 0;
  }
  func_0x00011d272de0(iVar30 + 0x20);
  uVar23 = func_0x00011d273660();
  piVar32 = piRam000000011cdac820;
  *(uint2 *)(piRam000000011cdac820 + 4) = uVar23;
  iVar30 = iRam000000011cdac828;
  piVar18 = piRam000000011cdac820;
  if ((*(uint1 *)(iRam000000011cdac828 + 0xde4) & 1) == 0) {
    iVar31 = *piVar32;
code_r0x00011cdab080:
    *(xunknown4 *)((int8)piRam000000011cdac820 + 0x24) = *(xunknown4 *)(iRam000000011cdac828 + 0xd74);
    xVar27 = *(xunknown4 *)(iVar30 + 0xd7c);
    *(xunknown4 *)(piVar18 + 5) = *(xunknown4 *)(iVar30 + 0xd78);
    *(xunknown4 *)((int8)piVar18 + 0x2c) = xVar27;
  }
  else {
    iVar31 = *piVar32;
    if ((*(int4 *)(iRam000000011cdac828 + 0xd38) == 0) ||
       (*(int4 *)(iVar31 + 0xc) == *(int4 *)(iRam000000011cdac828 + 0x1764))) goto code_r0x00011cdab080;
    func_0x00011d2e4f60(iVar31 + 0x20,(int8)piVar32 + 0x24);
    uVar23 = *(uint2 *)(piVar32 + 4);
    iVar31 = *piVar32;
  }
  piVar32 = piRam000000011cdac820;
  cVar20 = *(char *)((int8)piRam000000011cdac820 + 0x24);
  uVar26 = *(uint4 *)(iVar31 + 0xc) & 0x7f;
  if (uVar23 < 0x191) {
    if (uVar26 == 1) {
      if ((cVar20 == '\0') && (piRam000000011cdac820[5] == 0)) {
        *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20002;
        *(xunknown4 *)(piVar32 + 0x1f) = 1;
        goto code_r0x00011cdabab4;
      }
      *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20001;
      *(xunknown4 *)(piVar32 + 0x1f) = 0;
      goto code_r0x00011cdab0d8;
    }
    *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20001;
    *(xunknown4 *)(piVar32 + 0x1f) = 0;
    piVar32 = piRam000000011cdac820;
    *(xunknown4 *)((int8)piRam000000011cdac820 + 0x44) = 0x20002;
    if (cVar20 == '\0') goto code_r0x00011cdab458;
code_r0x00011cdab0e8:
    *(int2 *)(piVar32 + 8) = (int2)piVar32[8] << 1;
    *(int2 *)((int8)piVar32 + 0x42) = *(int2 *)((int8)piVar32 + 0x42) << 1;
    *(xunknown4 *)((int8)piVar32 + 0x44) = 0x40004;
  }
  else {
    if (((uVar26 < 2) && (cVar20 == '\0')) && (piRam000000011cdac820[5] == 0)) {
      *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20002;
      *(xunknown4 *)(piVar32 + 0x1f) = 1;
code_r0x00011cdabab4:
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x44) = 0x20002;
    }
    else {
      *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x40001;
      *(xunknown4 *)(piVar32 + 0x1f) = 2;
code_r0x00011cdab0d8:
      piVar32 = piRam000000011cdac820;
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x44) = 0x20002;
      if (cVar20 != '\0') goto code_r0x00011cdab0e8;
    }
code_r0x00011cdab458:
    piVar32 = piRam000000011cdac820;
    if ((int4)piRam000000011cdac820[5] != 0) {
      *(int2 *)(piRam000000011cdac820 + 8) = (int2)piRam000000011cdac820[8] << 1;
      *(xunknown2 *)((int8)piVar32 + 0x44) = 4;
    }
    piVar32 = piRam000000011cdac820;
    if (*(int4 *)((int8)piRam000000011cdac820 + 0x2c) != 0) {
      *(int2 *)(piRam000000011cdac820 + 8) = (int2)piRam000000011cdac820[8] << 1;
      *(int2 *)((int8)piVar32 + 0x44) = *(int2 *)((int8)piVar32 + 0x44) << 1;
    }
  }
  piVar32 = piRam000000011cdac820;
  uVar23 = func_0x00011d272ca0(*piRam000000011cdac820 + 0x20);
  uVar38 = (uint8)(uint4)uVar23;
  *(uint2 *)((int8)piVar32 + 0x1c) = uVar23;
  xVar27 = func_0x00011cd8d6d0((uint4)uVar23);
  *(xunknown4 *)(piVar32 + 0xd) = xVar27;
  xVar27 = func_0x00011cda5c00(uVar38 & 0xffffffff);
  *(xunknown2 *)((int8)piVar32 + 0x1e) = *(xunknown2 *)((int8)piVar32 + 0x1c);
  iVar30 = iRam000000011cdac828;
  *(xunknown4 *)(piVar32 + 0xe) = xVar27;
  xVar9 = *(xunknown2 *)(iVar30 + 0xd58);
  *(uint4 *)((int8)piVar32 + 0x6c) = (int4)piVar32[0xd] * (uint4)*(uint2 *)(iRam000000011cdac838 + 0x71a);
  xVar22 = func_0x00011cee0a40(iRam000000011cdac830,*(xunknown4 *)(*piVar32 + 4),xVar9);
  *(xunknown1 *)((int8)piVar32 + 100) = xVar22;
  iVar30 = *piVar32;
  if (*(int4 *)(iVar30 + 4) == *(int4 *)(iRam000000011cdac828 + 0x175c)) {
    iVar25 = func_0x00011d272ca0(iVar30 + 0x20);
    iVar28 = func_0x00011d272ca0(xRam000000011cdac850);
    iVar30 = *piVar32;
    if ((iVar25 != iVar28) || ((*(uint1 *)(iRam000000011cdac838 + 0x6fa) & 0x10) != 0 || bVar14))
    goto code_r0x00011cdab190;
  }
  else {
code_r0x00011cdab190:
    func_0x00011d38c970(iVar30 + 0x20);
    iVar30 = *piRam000000011cdac820;
  }
  func_0x00011d2e4ba0(iVar30 + 0x20,axStack_88,&xStack_a0,axStack_78);
  piVar32 = piRam000000011cdac820;
  uVar34 = *(uint1 *)(iRam000000011cdac8a0 + 0x559f);
  xStack_68 = (xunknown1 *)((uint8)xStack_68._4_4_ << 0x20);
  iStack_a8 = 0;
  iStack_a4 = 0;
  *(xunknown8 *)((int8)piRam000000011cdac820 + 0xb4) = 0;
  *(xunknown4 *)((int8)piVar32 + 0xbc) = 0;
  cVar20 = func_0x00011cf50b50(&iStack_a8,&iStack_a4,&xStack_68);
  piVar32 = piRam000000011cdac820;
  iVar40 = (int2)xStack_98;
  iVar25 = xStack_98._4_4_;
  if (cVar20 == '\0') {
    uVar29 = (uint4)(uint2)xStack_a0;
    uVar36 = (uint4)xStack_a0._4_2_;
  }
  else {
    uVar26 = (uint4)xStack_a0 & 0xffff;
    uVar42 = xStack_a0._4_4_ & 0xffff;
    uVar29 = uVar26;
    uVar36 = uVar42;
    if ((int4)xStack_68 - 1U < 999) {
      uVar12 = ((uint4)xStack_a0 + (int4)xStack_98) - 1;
      uVar13 = (xStack_a0._4_4_ + xStack_98._4_4_) - 1;
      iVar28 = 1000 - (int4)xStack_68;
      uVar41 = (uint4)((int4)xStack_98 - ((int4)xStack_98 * iVar28) / 1000) >> 1 & 0xffff;
      uVar4 = uVar12 & 0xffff;
      uVar37 = (uint4)(xStack_98._4_4_ - (xStack_98._4_4_ * iVar28) / 1000) >> 1 & 0xffff;
      uVar5 = uVar13 & 0xffff;
      uVar1 = iStack_a8 + (uVar41 + uVar26 & 0xffff);
      if (((int4)(uint4)xStack_a0 <= (int4)uVar1) && (uVar29 = uVar1 & 0xffff, (int4)uVar12 < (int4)uVar1)) {
        uVar29 = uVar4;
      }
      uVar1 = (uVar4 - uVar41 & 0xffff) + iStack_a8;
      if (((int4)(uint4)xStack_a0 <= (int4)uVar1) && (uVar26 = uVar1 & 0xffff, (int4)uVar12 < (int4)uVar1)) {
        uVar26 = uVar4;
      }
      uVar1 = (uVar37 + uVar42 & 0xffff) + iStack_a4;
      if (((int4)xStack_a0._4_4_ <= (int4)uVar1) && (uVar36 = uVar1 & 0xffff, (int4)uVar13 < (int4)uVar1)) {
        uVar36 = uVar5;
      }
      uVar1 = (uVar5 - uVar37 & 0xffff) + iStack_a4;
      if (((int4)xStack_a0._4_4_ <= (int4)uVar1) && (uVar42 = uVar1 & 0xffff, (int4)uVar13 < (int4)uVar1)) {
        uVar42 = uVar5;
      }
      iVar2 = (uVar26 - uVar29) + 1;
      iVar25 = 0;
      if (iVar2 != 0) {
        iVar25 = (iStack_a8 * 100) / iVar2;
      }
      iVar6 = -iVar25;
      if (-1 < iVar25) {
        iVar6 = iVar25;
      }
      iVar25 = (uVar42 - uVar36) + 1;
      iVar11 = 0;
      if (iVar25 != 0) {
        iVar11 = (iStack_a4 * 100) / iVar25;
      }
      iVar7 = -iVar11;
      if (-1 < iVar11) {
        iVar7 = iVar11;
      }
      iVar40 = (int2)iVar2;
      xStack_a0 = CONCAT44(uVar36,uVar29);
      *(int4 *)((int8)piRam000000011cdac820 + 0xb4) = iVar6;
      *(int4 *)(piVar32 + 0x17) = iVar7;
      *(int4 *)((int8)piVar32 + 0xbc) = iVar28;
      xStack_98 = CONCAT44(iVar25,iVar2);
    }
  }
  piVar32 = piRam000000011cdac820;
  iVar17 = (uint2)uVar34 + (int2)uVar29;
  *(int2 *)(piRam000000011cdac820 + 6) = iVar17;
  *(int2 *)((int8)piVar32 + 0x32) = iVar17 + iVar40 + -1;
  *(int2 *)((int8)piVar32 + 0x34) = (int2)uVar36;
  *(int2 *)((int8)piVar32 + 0x36) = (int2)uVar36 + -1 + (int2)iVar25;
  uVar26 = func_0x00011cee09e0(*(xunknown4 *)(iRam000000011cdac828 + 0xca8),
                               *(xunknown2 *)(iRam000000011cdac828 + 0x1488));
  *(uint4 *)((int8)piVar32 + 0x5c) = uVar26;
  *(xunknown4 *)(piVar32 + 0xc) = 0x400;
  piVar32 = piRam000000011cdac820;
  if ((*(char *)(iRam000000011cdac830 + 0x50e) != '\0') || (*(char *)(iRam000000011cdac830 + 0x50f) != '\0')) {
    uVar42 = (uint4)*(uint2 *)(iRam000000011cdac828 + 0x15dc);
    if (uVar42 < 100) {
      uVar42 = 100;
    }
    uVar29 = uVar26 * uVar42;
    uVar26 = uVar29 / 100;
    *(uint4 *)((int8)piRam000000011cdac820 + 0x5c) = uVar29 / 100;
    *(uint4 *)(piVar32 + 0xc) = (uVar42 << 10) / 100;
  }
  piVar32 = piRam000000011cdac820;
  uVar42 = *(uint4 *)((int8)piRam000000011cdac820 + 0xbc);
  if (0 < (int4)uVar42) {
    uVar29 = uVar26 * 1000;
    uVar26 = 0;
    if (uVar42 != 0) {
      uVar26 = uVar29 / uVar42;
    }
    uVar29 = 0;
    if (uVar42 != 0) {
      uVar29 = (uint4)((int4)piRam000000011cdac820[0xc] * 1000) / uVar42;
    }
    *(uint4 *)((int8)piRam000000011cdac820 + 0x5c) = uVar26;
    *(uint4 *)(piVar32 + 0xc) = uVar29;
  }
  func_0x00011d3c1460(0x3ff < uVar26,uVar26,xRam000000011cdac8a8,0x8303);
  piVar32 = piRam000000011cdac820;
  xVar27 = func_0x00011cee0b70(*(xunknown1 *)((int8)piRam000000011cdac820 + 100),
                               *(xunknown4 *)((int8)piRam000000011cdac820 + 0x5c));
  *(xunknown4 *)((int8)piVar32 + 0x7c) = xVar27;
  func_0x00011cd8cbc0();
  iVar30 = iRam000000011cdac858;
  uVar26 = *(uint4 *)((int8)piVar32 + 0x14);
  uVar42 = 0;
  if (uVar26 != 0) {
    uVar42 = ((*(int4 *)(iRam000000011cdac838 + 0x714) + *(uint2 *)(iRam000000011cdac838 + 0x71a) * uVar26 >> 1) *
             (int4)piVar32[0xd]) / uVar26;
  }
  *(uint4 *)((int8)piVar32 + 0x74) = uVar42;
  *(char *)(iVar30 + 0xfba) = (char)uVar42;
  *(char *)(iVar30 + 0xfbb) = (char)(uVar42 >> 8);
  xStack_68 = axStack_88;
  pxStack_60 = &xStack_a0;
  uStack_58 = (uint2)*(xunknown4 *)(*piVar32 + 0xc) & 0x7f;
  uStack_56 = (uint2)((uint4)*(xunknown4 *)(*piVar32 + 0xc) >> 8) & 0x7f;
  func_0x00011cdc09a0(*(xunknown1 *)((int8)piVar32 + 100),&xStack_68);
  iVar30 = iRam000000011cdac838;
  if ((*(int2 *)(iRam000000011cdac838 + 0x71a) == 1) &&
     (*(uint4 *)(piRam000000011cdac820 + 0xd) < *(uint4 *)(iRam000000011cdac838 + 0xa0))) {
    *(uint1 *)(iRam000000011cdac838 + 0x6f8) = *(uint1 *)(iRam000000011cdac838 + 0x6f8) | 4;
    *(uint1 *)(*(int8 *)(iVar30 + 2000) + 1) = *(uint1 *)(*(int8 *)(iVar30 + 2000) + 1) | 1;
  }
  else {
    *(uint1 *)(iRam000000011cdac838 + 0x6f8) = *(uint1 *)(iRam000000011cdac838 + 0x6f8) & 0xfb;
  }
  piVar32 = piRam000000011cdac820;
  *(xunknown4 *)((int8)piRam000000011cdac820 + 0xec) = *(xunknown4 *)(iRam000000011cdac828 + 0x2e28);
  if (*(int4 *)(iRam000000011cdac838 + 0x5cc) != 0) goto code_r0x00011cdab3e4;
  uVar23 = *(uint2 *)(piVar32 + 1);
  uVar26 = (uint4)uVar23;
  if (((uVar23 & 0xbfff) == 1) && (*(char *)(iRam000000011cdac830 + 0xb0) != '\b')) {
    cVar20 = func_0x00011cd7bdb0();
    if (cVar20 != '\0') {
      uVar26 = (uint4)*(uint2 *)(piVar32 + 1);
      goto code_r0x00011cdab3c8;
    }
  }
  else {
code_r0x00011cdab3c8:
    if (((uVar26 & 0x4000) == 0 || param_1 != 5) && (uVar26 >> 0xf == 0)) {
      *(xunknown2 *)(iRam000000011cdac838 + 0x79a) = 3;
      goto code_r0x00011cdab3e4;
    }
  }
  *(xunknown2 *)(iRam000000011cdac838 + 0x79a) = 6;
code_r0x00011cdab3e4:
  func_0x00011cd80990();
  *xRam000000011cdac8c0 = 0;
  func_0x00011cd5be00();
  if ((*(char *)((int8)piRam000000011cdac820 + 0x106) != '\0') &&
     (cVar20 = func_0x00011cdcb960(), cVar20 != '\0' && cVar8 != '\0')) {
    func_0x00011cdc9d70();
  }
  return;
}
