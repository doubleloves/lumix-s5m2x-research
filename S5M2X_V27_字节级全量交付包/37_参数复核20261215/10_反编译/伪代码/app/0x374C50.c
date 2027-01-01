
void F_374C50(int4 param_1,int4 param_2)

{
  uint1 *puVar1;
  int4 iVar2;
  uint2 *puVar3;
  uint4 uVar4;
  int4 iVar5;
  int4 iVar6;
  char cVar7;
  uint1 uVar8;
  xunknown2 xVar9;
  uint2 uVar10;
  int4 iVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  int2 iVar19;
  int8 *piVar20;
  bool bVar21;
  char cVar22;
  char cVar23;
  xunknown1 xVar24;
  uint2 uVar25;
  uint2 uVar26;
  int4 iVar27;
  uint4 uVar28;
  xunknown4 xVar29;
  int4 iVar30;
  uint4 uVar31;
  int8 iVar32;
  int8 iVar33;
  int8 *piVar34;
  uint8 uVar35;
  uint1 uVar36;
  bool bVar37;
  uint4 uVar38;
  int2 *piVar39;
  uint4 uVar40;
  uint8 uVar41;
  uint2 *puVar42;
  int2 iVar43;
  uint4 uVar44;
  uint4 uVar45;
  uint8 uVar46;
  uint2 *puVar47;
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
  
  piVar34 = piRam000000011cdac820;
  uVar25 = *(uint2 *)(piRam000000011cdac820 + 1);
  *(xunknown1 *)((int8)piRam000000011cdac820 + 0xf) = 0;
  *(xunknown1 *)((int8)piVar34 + 0xf5) = 0;
  iVar32 = iRam000000011cdac818;
  cVar7 = *(char *)((int8)piVar34 + 0x106);
  iVar27 = *(int4 *)(iRam000000011cdac828 + 0xd64);
  bVar16 = iVar27 != 0 && 1 < iVar27 - 5U;
  if (bVar16) {
    if (iVar27 == 3) {
      func_0x00011d26ecf0(8,iRam000000011cdac810);
    }
    else if (iVar27 == 2) {
      func_0x00011d26ecf0(7,iRam000000011cdac810);
    }
    else if (iVar27 == 1) {
      func_0x00011d26ecf0(6,iRam000000011cdac810);
    }
    else {
      func_0x00011d26ecf0(0,iRam000000011cdac810);
    }
    iVar32 = iRam000000011cdac810;
    *piRam000000011cdac820 = iRam000000011cdac810;
  }
  else {
    *piVar34 = iRam000000011cdac818;
  }
  func_0x00011d274e50(iVar32 + 0x20,axStack_50);
  if (((*(char *)(iRam000000011cdac830 + 0xb0) == '\b' || *(char *)(iRam000000011cdac830 + 0xb0) == '\x19') &&
      (*(char *)(iRam000000011cdac830 + 0x115) == '\0')) || (cVar22 = func_0x00011cd7bdb0(), cVar22 != '\0')) {
    if ((*(char *)(iRam000000011cdac828 + 0x2e24) == '\0') || (*(int4 *)(iRam000000011cdac828 + 0x2e28) != 2)) {
      xVar24 = *(xunknown1 *)(iRam000000011cdac828 + 0x2780);
    }
    else {
      xVar24 = 0;
    }
  }
  else {
    xVar24 = 0;
  }
  iVar33 = iRam000000011cdac838;
  *(xunknown1 *)(iRam000000011cdac838 + 0x5d8) = xVar24;
  piVar34 = piRam000000011cdac820;
  uVar26 = *(uint2 *)(piRam000000011cdac820 + 1);
  iVar27 = func_0x00011cd8d770();
  cVar22 = func_0x00011cd7bdb0();
  cVar23 = func_0x00011d370a00();
  iVar32 = iRam000000011cdac828;
  piVar20 = piRam000000011cdac820;
  if (cVar23 == '\0') {
    if (*(char *)(iRam000000011cdac830 + 0x115) == '\x01') {
      *(xunknown2 *)(piVar34 + 1) = 0;
      *(xunknown1 *)((int8)piVar34 + 10) = 4;
      iVar32 = *piVar34;
    }
    else if (cVar22 == '\0' || iVar27 != 1) {
      if (cVar22 == '\0' || iVar27 != 2) {
        uVar36 = *(uint1 *)(iRam000000011cdac830 + 0xb0);
        if (uVar36 == 0xe) {
code_r0x00011cdac1c0:
          *(xunknown2 *)(piRam000000011cdac820 + 1) = 1;
          *(xunknown1 *)((int8)piVar20 + 10) = 0x54;
          iVar32 = *piVar20;
        }
        else if (uVar36 < 0xf) {
          if (uVar36 == 9) {
            iVar32 = *piVar34;
            if ((*(uint1 *)(iRam000000011cdac828 + 0x2ecd) < 2) ||
               (*(char *)(iRam000000011cdac828 + 0x2f22) != '\x01')) goto code_r0x00011cdabc38;
            *(xunknown2 *)(piVar34 + 1) = 6;
            *(xunknown1 *)((int8)piVar34 + 10) = 4;
          }
          else {
            if (uVar36 < 10) {
              if (uVar36 == 8) goto code_r0x00011cdac20c;
            }
            else {
              if (uVar36 == 0xb) {
                iVar32 = *piVar34;
                if ((uint1)(*(char *)(iRam000000011cdac828 + 0xd68) - 5U) < 2) {
code_r0x00011cdabc38:
                  *(xunknown2 *)(piRam000000011cdac820 + 1) = 0;
                  *(xunknown1 *)((int8)piVar20 + 10) = 4;
                }
                else if (*(int4 *)(iVar32 + 4) == 2) {
                  *(uint2 *)(piRam000000011cdac820 + 1) = (*(char *)(iRam000000011cdac828 + 0xd18) != '\0') + 7;
                  *(xunknown1 *)((int8)piVar20 + 10) = 4;
                }
                else {
                  if (*(int4 *)(iVar32 + 4) != 4) goto code_r0x00011cdabc38;
                  *(xunknown2 *)(piRam000000011cdac820 + 1) = 8;
                  *(xunknown1 *)((int8)piVar20 + 10) = 4;
                }
                goto code_r0x00011cdaad78;
              }
              if (uVar36 == 0xc) goto code_r0x00011cdac1c0;
            }
code_r0x00011cdac1e8:
            *(xunknown2 *)(piRam000000011cdac820 + 1) = 0;
            *(xunknown1 *)((int8)piVar20 + 10) = 4;
            iVar32 = *piVar20;
          }
        }
        else {
          if (uVar36 != 0x19) {
            if (uVar36 < 0x1a) {
              if (0x11 < uVar36) goto code_r0x00011cdac1c0;
            }
            else if (uVar36 == 0x1a) {
              if ((((((*(char *)(iRam000000011cdac830 + 0x10a) == '\x01') &&
                     (*(char *)(iRam000000011cdac828 + 0xd19) != '\0')) &&
                    (*(char *)(iRam000000011cdac830 + 0x1e2) == '\0')) ||
                   (*(int4 *)(iRam000000011cdac828 + 0xca8) == 5)) ||
                  ((*(char *)(iRam000000011cdac830 + 0x111) == '\x02' &&
                   ((*(char *)(iRam000000011cdac830 + 0x10a) == '\x01' ||
                    (*(char *)(iRam000000011cdac830 + 0x2a4) == '\x01')))))) &&
                 (*(char *)(iRam000000011cdac828 + 0x2e24) != '\0')) {
                *(xunknown1 *)((int8)piRam000000011cdac820 + 0xf5) = 1;
                if ((*(uint4 *)(iVar32 + 0x2e28) < 2) ||
                   (cVar22 = func_0x00011cdcbcd0(*(xunknown4 *)(iVar32 + 0x2ea0)), cVar22 != '\0'))
                goto code_r0x00011cdaba10;
                *(xunknown2 *)(piVar20 + 1) = 5;
                *(xunknown1 *)((int8)piVar20 + 10) = 4;
                iVar32 = iRam000000011cdac838;
                *(uint1 *)(iRam000000011cdac838 + 0x6fa) = *(uint1 *)(iRam000000011cdac838 + 0x6fa) | 0x80;
                **(uint1 **)(iVar32 + 0x7e0) = **(uint1 **)(iVar32 + 0x7e0) | 8;
                iVar32 = *piVar20;
              }
              else {
                if ((uVar26 & 0xfff) == 1) {
                  *(xunknown2 *)(iRam000000011cdac840 + 0x66) = 0xffff;
                }
                piVar34 = piRam000000011cdac820;
                *(xunknown2 *)(piRam000000011cdac820 + 1) = 1;
                *(xunknown1 *)((int8)piVar34 + 10) = 0x54;
                iVar32 = *piVar34;
              }
              goto code_r0x00011cdaad78;
            }
            goto code_r0x00011cdac1e8;
          }
code_r0x00011cdac20c:
          if (iVar27 == 1) goto code_r0x00011cdaba10;
          if (iVar27 == 2) {
            *(xunknown2 *)(piRam000000011cdac820 + 1) = 5;
            *(xunknown1 *)((int8)piVar20 + 10) = 4;
            iVar32 = iRam000000011cdac838;
            *(uint1 *)(iRam000000011cdac838 + 0x6fa) = *(uint1 *)(iRam000000011cdac838 + 0x6fa) | 0x80;
            **(uint1 **)(iVar32 + 0x7e0) = **(uint1 **)(iVar32 + 0x7e0) | 8;
            iVar32 = *piVar20;
          }
          else {
            iVar32 = *piRam000000011cdac820;
            if (uVar36 == 0x19) goto code_r0x00011cdabc38;
            if ((uVar26 & 0xfff) == 1) {
              *(xunknown2 *)(iRam000000011cdac840 + 0x66) = 0xffff;
            }
            piVar34 = piRam000000011cdac820;
            *(xunknown2 *)(piRam000000011cdac820 + 1) = 1;
            *(xunknown1 *)((int8)piVar34 + 10) = 0x54;
          }
        }
      }
      else {
        *(xunknown2 *)(piVar34 + 1) = 5;
        *(xunknown1 *)((int8)piVar34 + 10) = 4;
        *(uint1 *)(iVar33 + 0x6fa) = *(uint1 *)(iVar33 + 0x6fa) | 0x80;
        **(uint1 **)(iVar33 + 0x7e0) = **(uint1 **)(iVar33 + 0x7e0) | 8;
        iVar32 = *piVar34;
      }
    }
    else {
code_r0x00011cdaba10:
      piVar34 = piRam000000011cdac820;
      *(xunknown2 *)(piRam000000011cdac820 + 1) = 4;
      *(xunknown1 *)((int8)piVar34 + 10) = 4;
      iVar32 = *piVar34;
    }
  }
  else {
    iVar32 = *piVar34;
    if (*(int4 *)(iVar32 + 4) == 1) {
      *(uint2 *)(piVar34 + 1) = (*(char *)(iRam000000011cdac828 + 0xd18) != '\0') + 7;
      *(xunknown1 *)((int8)piVar34 + 10) = 4;
    }
    else if (*(int4 *)(iVar32 + 4) == 4) {
      *(xunknown2 *)(piVar34 + 1) = 8;
      *(xunknown1 *)((int8)piVar34 + 10) = 4;
    }
    else {
      *(xunknown2 *)(piVar34 + 1) = 0;
      *(xunknown1 *)((int8)piVar34 + 10) = 4;
    }
  }
code_r0x00011cdaad78:
  if (*(int4 *)(iVar32 + 4) == 5) {
    xVar29 = 1;
code_r0x00011cdab504:
    *(xunknown4 *)(piRam000000011cdac820 + 0x1d) = xVar29;
    **(uint1 **)(iRam000000011cdac838 + 0x7e0) = **(uint1 **)(iRam000000011cdac838 + 0x7e0) | 0x80;
  }
  else {
    if (*(int4 *)(iVar32 + 4) == 3) {
      xVar29 = 2;
      goto code_r0x00011cdab504;
    }
    *(xunknown4 *)(piRam000000011cdac820 + 0x1d) = 0;
  }
  piVar34 = piRam000000011cdac820;
  if ((*(uint1 *)(iRam000000011cdac828 + 0xde0) >> 1 & 1) == 0) {
    if ((*(uint1 *)(iRam000000011cdac828 + 0xde1) >> 1 & 1) == 0) {
      if (param_2 == 7 || param_2 == 10) {
        *(xunknown2 *)(piRam000000011cdac820 + 1) = 0x2001;
        *(xunknown1 *)((int8)piVar34 + 10) = 0xb;
      }
      else if (*(char *)(iRam000000011cdac830 + 0x1d) == '\0') {
        if ((*(int4 *)(iRam000000011cdac828 + 0x9ec) == 0) && (*(char *)(iRam000000011cdac830 + 0x1e2) != '\0')) {
          *(xunknown2 *)(piRam000000011cdac820 + 1) = 9;
          *(xunknown1 *)((int8)piVar34 + 10) = 4;
        }
        else if ((*(uint1 *)(iRam000000011cdac838 + 0x6fd) >> 4 & 1) == 0) {
code_r0x00011cdac104:
          cVar22 = func_0x00011d272180(xRam000000011cdac850);
          if ((cVar22 == '\0') && (1 < (uint1)(*(char *)(iRam000000011cdac828 + 0xd68) - 5U))) {
            if (((*(uint1 *)(iRam000000011cdac838 + 0x6f8) >> 6 & 1) != 0) ||
               ((*(uint1 *)(iRam000000011cdac828 + 0xddc) >> 4 & 1) != 0)) {
              if (*(char *)(iRam000000011cdac830 + 0x115) == '\x01') {
                *(xunknown2 *)(piRam000000011cdac820 + 1) = 0;
              }
              piVar34 = piRam000000011cdac820;
              if ((int4)piRam000000011cdac820[0x1d] == 0) {
                uVar28 = func_0x00011d272ca0(xRam000000011cdac850);
                if (uVar28 < 0x79) {
                  *(uint2 *)(piVar34 + 1) = *(uint2 *)(piVar34 + 1) | 0x8000;
                  *(xunknown1 *)((int8)piVar34 + 10) = 0x34;
                }
                *(xunknown1 *)((int8)piRam000000011cdac820 + 0xf) = 1;
              }
            }
          }
          else {
            cVar22 = func_0x00011cd85a70();
            if (cVar22 != '\0') {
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
          piVar34 = piRam000000011cdac820;
          uVar26 = *(uint2 *)(piRam000000011cdac820 + 1) | 0x2000;
          *(uint2 *)(piRam000000011cdac820 + 1) = uVar26;
          if (uVar26 == 0x2001) {
            if ((**(char **)(iRam000000011cdac838 + 0x800) < '\0') &&
               (uVar28 = func_0x00011d272ca0(xRam000000011cdac850), uVar28 < 0x3d)) {
              *(xunknown1 *)((int8)piVar34 + 10) = 0x35;
            }
            else {
              *(xunknown1 *)((int8)piRam000000011cdac820 + 10) = 0xb;
            }
          }
          else {
            if (uVar26 != 0x2004) {
              if (uVar26 == 0x2005) {
                *(xunknown1 *)((int8)piVar34 + 10) = 0x1e;
                goto code_r0x00011cdaadb8;
              }
              if (uVar26 != 0x2006) goto code_r0x00011cdac3b0;
            }
            *(xunknown1 *)((int8)piRam000000011cdac820 + 10) = 6;
          }
        }
        else {
          if ((*pcRam000000011cdac848 != '\x02') && (*(int4 *)(iRam000000011cdac828 + 0xca8) != 5)) {
code_r0x00011cdabca0:
            cVar22 = F_374BD0();
            if (cVar22 == '\0') goto code_r0x00011cdac104;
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
        *(xunknown1 *)((int8)piVar34 + 10) = 4;
      }
    }
    else {
      *(xunknown2 *)(piRam000000011cdac820 + 1) = 10;
      *(xunknown1 *)((int8)piVar34 + 10) = 5;
    }
  }
  else {
    *(xunknown2 *)(piRam000000011cdac820 + 1) = 3;
    *(xunknown1 *)((int8)piVar34 + 10) = 4;
  }
code_r0x00011cdaadb8:
  piVar34 = piRam000000011cdac820;
  uVar36 = 0;
  if ((*(uint4 *)(*piRam000000011cdac820 + 0xc) & 0x7f) == 1) {
    uVar36 = (uint1)((*(uint1 *)(*(int8 *)(iRam000000011cdac838 + 0x7a8) + 1) ^ 0x40) >> 6) & 1;
  }
  *(uint1 *)((int8)piRam000000011cdac820 + 0xd) = uVar36;
  bVar37 = false;
  if ((((uint1)(*(char *)(iRam000000011cdac830 + 0x1d4) - 1U) < 2) &&
      (*(char *)(iRam000000011cdac830 + 0x1d7) == '\x03')) && (bVar37 = param_2 == 9 || param_2 == 0, bVar37)) {
    if (*(char *)(iRam000000011cdac828 + 0xd56) == '\0') {
      *(xunknown2 *)(piVar34 + 1) = 1;
      *(xunknown1 *)((int8)piVar34 + 10) = 0x54;
    }
    else {
      bVar37 = false;
    }
  }
  piVar34 = piRam000000011cdac820;
  *(bool *)(piRam000000011cdac820 + 0x1b) = bVar37;
  uVar28 = func_0x00011d272ca0(xRam000000011cdac850);
  uVar26 = *(uint2 *)(piVar34 + 1);
  uVar45 = (uint4)uVar26;
  if (((uVar28 < 0x3d) && ((uint2)(uVar26 + 0xdffc) < 2 || uVar26 == 0x2001)) &&
     ((*(char *)(iRam000000011cdac828 + 0x1485) == '\x01' &&
      ((*(int4 *)(iRam000000011cdac838 + 0x6f0) == 1 && (*(uint4 *)(iRam000000011cdac828 + 0x2e3c) < 4)))))) {
    *(xunknown1 *)((int8)piVar34 + 0x106) = 1;
    if (cVar7 == '\0') {
      func_0x00011cdc9d70();
      uVar45 = (uint4)*(uint2 *)(piVar34 + 1);
    }
  }
  else {
    *(xunknown1 *)((int8)piRam000000011cdac820 + 0x106) = 0;
  }
  iVar32 = iRam000000011cdac858;
  *(char *)(iRam000000011cdac858 + 0xfb2) = (char)uVar45;
  *(char *)(iVar32 + 0xfb3) = (char)(uVar45 >> 8);
  uVar36 = *(uint1 *)(iRam000000011cdac830 + 0x2c2);
  if (uVar36 == 3) {
    *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf000f;
code_r0x00011cdaaf84:
    if (uVar45 == 3) goto code_r0x00011cdaaeb8;
code_r0x00011cdaaf8c:
    iVar33 = iRam000000011cdac840;
    iVar32 = iRam000000011cdac830;
    piVar34 = piRam000000011cdac820;
    if (((int4)piRam000000011cdac820[0x1d] == 0) && (uVar45 != 4)) {
      if (uVar45 == 5) {
        *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
        *(xunknown1 *)((int8)piVar34 + 0xb) = 4;
        iVar32 = *piVar34;
      }
      else if ((uVar45 - 7 & 0xffff) < 2) {
        uVar26 = func_0x00011d370a00();
        *(uint2 *)(iRam000000011cdac840 + 4) = uVar26 & 0xff;
        piVar34 = piRam000000011cdac820;
        *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 3;
        uVar45 = (uint4)*(uint2 *)(piVar34 + 1);
        iVar32 = *piVar34;
      }
      else if ((uVar45 & 0xffffbfff) == 1) {
        cVar22 = *(char *)(iRam000000011cdac830 + 0xb0);
        bVar21 = (cVar22 - 0xeU & 0xfb) == 0;
        bVar37 = (uint1)(cVar22 - 0x15U) < 4;
        bVar17 = bVar21 || bVar37;
        if (bVar21 || bVar37) {
          *(xunknown2 *)(iRam000000011cdac840 + 4) = 0xffff;
          *(xunknown1 *)(iVar33 + 2) = 0;
          *(xunknown1 *)((int8)piVar34 + 0xb) = 0;
          *(xunknown8 *)(iVar33 + 0xd4) = 0;
          *(xunknown8 *)(iVar33 + 0xcc) = 0;
          *(xunknown8 *)(iVar33 + 0xe4) = 0;
          *(xunknown8 *)(iVar33 + 0xdc) = 0;
          *(xunknown8 *)(iVar33 + 0xf4) = 0;
          *(xunknown8 *)(iVar33 + 0xec) = 0;
          *(xunknown8 *)(iVar33 + 0x104) = 0;
          *(xunknown8 *)(iVar33 + 0xfc) = 0;
          *(xunknown2 *)(iVar33 + 0x10c) = 0;
          *(xunknown2 *)(iVar33 + 0x10e) = 0;
          *(xunknown2 *)(iVar33 + 0x110) = 0;
          bVar18 = false;
          uVar41 = 0;
          bVar21 = false;
          uVar36 = 0;
          bVar37 = false;
          uVar46 = 0;
          uVar26 = 0;
          *(xunknown8 *)(iVar33 + 8) = 0;
          *(xunknown8 *)(iVar33 + 0x118) = 0;
          puVar47 = puRam000000011cdac860;
          puVar3 = puRam000000011cdac860 + 0x13b;
          puVar42 = puRam000000011cdac860;
          do {
            uVar10 = *puVar42;
            if ((*(uint4 *)(iVar32 + (uint8)(uVar10 >> 5) * 4 + 0x184) >> (uint8)(uVar10 & 0x1f) & 1) != 0) {
              if (uVar36 < 0x31) {
                *(uint2 *)(iRam000000011cdac840 + (uint8)uVar36 * 2 + 0x6a) = uVar10;
                uVar41 = uVar41 * 2 | 1;
                uVar36 = uVar36 + 1;
                bVar21 = bVar17;
                bVar18 = bVar17;
              }
              uVar35 = (uint8)(*(uint1 *)(iRam000000011cdac808 + (int4)(uint4)uVar10) - 0x31 & 0xffff);
              uVar46 = uVar46 | 1L << (uVar35 & 0x3f);
              iVar33 = iRam000000011cdac840 + uVar35 * 2 + 0xc0;
              bVar37 = bVar17;
              if (cVar22 == '\x12') {
                *(int2 *)(iVar33 + 0xc) = *(int2 *)(iVar33 + 0xc) + 200;
                uVar26 = uVar26 + 200;
              }
              else {
                iVar43 = *(int2 *)(iRam000000011cdac868 + (int8)(int4)(uint4)uVar10 * 2);
                *(int2 *)(iVar33 + 0xc) = iVar43 + *(int2 *)(iVar33 + 0xc);
                uVar26 = iVar43 + uVar26;
              }
            }
            puVar42 = puVar42 + 1;
          } while (puVar3 != puVar42);
          if (bVar37) {
            *(uint8 *)(iRam000000011cdac840 + 0x118) = uVar46;
          }
          if (bVar21) {
            *(uint1 *)((int8)piRam000000011cdac820 + 0xb) = uVar36;
          }
          if (bVar18) {
            *(uint8 *)(iRam000000011cdac840 + 8) = uVar41;
          }
          if (uVar26 < 0x400) {
            uVar46 = *(uint8 *)(iRam000000011cdac840 + 0x118);
            uVar41 = 0;
            do {
              if ((uVar46 >> (uVar41 & 0x3f) & 1) != 0) {
                *(xunknown2 *)(iRam000000011cdac840 + uVar41 * 2 + 0xcc) = 0x400;
              }
              uVar41 = uVar41 + 1;
            } while (uVar41 != 0x23);
          }
          iVar32 = iRam000000011cdac830;
          if (*(uint1 *)((int8)piRam000000011cdac820 + 0xb) < 0x31) {
            uVar45 = (uint4)*(uint1 *)((int8)piRam000000011cdac820 + 0xb);
            uVar28 = 0x31 - uVar45 & 0xffff;
            do {
              uVar26 = *puVar47;
              if ((*(uint4 *)(iVar32 + (uint8)(uVar26 >> 5) * 4 + 0x184) >> (uint8)(uVar26 & 0x1f) & 1) == 0) {
                uVar28 = uVar28 - 1 & 0xffff;
                *(uint2 *)(iRam000000011cdac840 + (int8)(int4)(uVar45 + uVar28) * 2 + 0x6a) = uVar26;
                if (uVar28 == 0) break;
              }
              puVar47 = puVar47 + 1;
            } while (puVar47 != puVar42);
            iVar32 = iRam000000011cdac840;
            if (uVar45 == 0) {
              *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
              piVar34 = piRam000000011cdac820;
              uVar41 = 0x1dce0e1ff;
              if (9 < *(int2 *)((int8)piRam000000011cdac820 + 0x102)) {
                uVar41 = 0xffffffffffffffff;
              }
              iVar33 = piRam000000011cdac820[0x20];
              uVar45 = (uint4)*(uint2 *)(piRam000000011cdac820 + 1);
              *(xunknown8 *)(iVar32 + 8) = 0xffffffffffffffff;
              uVar46 = uVar41 & 0x1ffffff;
              if (0xf < (int2)iVar33) {
                uVar46 = uVar41;
              }
              *(uint8 *)(iVar32 + 0x118) = uVar46;
              *(xunknown1 *)((int8)piVar34 + 0xb) = *(xunknown1 *)((int8)piVar34 + 10);
            }
            else {
              uVar45 = (uint4)*(uint2 *)(piRam000000011cdac820 + 1);
            }
          }
          iVar32 = *piRam000000011cdac820;
          if (*(char *)(iRam000000011cdac840 + 3) == '\0') {
            *(xunknown1 *)(iRam000000011cdac840 + 3) =
                 *(xunknown1 *)(iRam000000011cdac808 + (int4)(uint4)*(uint2 *)(iRam000000011cdac840 + 0x6a));
          }
        }
        else if (cVar22 == '\x14') {
          *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 0;
          iVar43 = *(int2 *)(iVar32 + 0x282);
          uVar41 = (uint8)*(uint4 *)((int8)piVar34 + 0xfc);
          iVar32 = iRam000000011cdac870 + uVar41 * 0x13b;
          *(xunknown8 *)(iVar33 + 8) = 0;
          *(xunknown8 *)(iVar33 + 0x118) = 0;
          *(uint2 *)(iVar33 + 4) = iVar43 + 1U;
          iVar27 = (uint2)(iVar43 + 1U) - 1;
          *(xunknown1 *)(iVar33 + 2) = *(xunknown1 *)(iVar32 + iVar27);
          if (*(char *)(iVar33 + 3) == '\0') {
            *(xunknown1 *)(iVar33 + 3) = *(xunknown1 *)(iRam000000011cdac808 + iVar27);
          }
          if (((uVar45 == 0x4001) && (*(int4 *)(iRam000000011cdac828 + 0x9ec) != 0)) &&
             (*(int2 *)(iRam000000011cdac840 + 0x128) == iVar43)) {
            uVar36 = *(uint1 *)(iRam000000011cdac840 + 3);
            if (uVar36 < 0x31) {
              uVar36 = *(uint1 *)(iRam000000011cdac878 + uVar41 * 0x13b +
                                 (int8)(int4)((uint4)*(uint2 *)(iRam000000011cdac840 + 0x124) +
                                             (int4)*(int2 *)(iRam000000011cdac888 + (int8)(int4)(uint4)uVar36 * 2)));
              uVar41 = (uint8)uVar36;
              *(uint2 *)(iRam000000011cdac840 + 100) = (uint2)uVar36;
            }
            else {
              uVar36 = *(uint1 *)(iRam000000011cdac878 + uVar41 * 0x13b +
                                 (int8)*(int2 *)(iRam000000011cdac880 + (int8)(int4)(uVar36 - 0x31) * 2));
              uVar41 = (uint8)uVar36;
              *(uint2 *)(iRam000000011cdac840 + 100) = (uint2)uVar36;
            }
          }
          else {
            uVar36 = *(uint1 *)(iRam000000011cdac878 + uVar41 * 0x13b + (int8)iVar27);
            uVar41 = (uint8)uVar36;
            *(uint2 *)(iRam000000011cdac840 + 100) = (uint2)uVar36;
          }
          iVar27 = (int4)(uVar41 * 0x86186187 >> 0x20);
          uVar28 = iVar27 + ((uint4)((int4)uVar41 - iVar27) >> 1) >> 4;
          bVar21 = false;
          bVar37 = false;
          iVar32 = 0;
          uVar35 = 0;
          cVar22 = '\0';
          uVar46 = 0;
          do {
            uVar31 = (uint4)iVar32 & 0xffff;
            if ((*(uint4 *)(iRam000000011cdac830 + (uint8)(uVar31 >> 5) * 4 + 0x184) >> (uint8)((uint4)iVar32 & 0x1f)
                & 1) != 0) {
              uVar38 = uVar31 / 0x15 - (uVar28 & 0xffff);
              if ((((uVar38 & 0xffff) + 3 & 0xffff) < 7) &&
                 (uVar31 = uVar31 % 0x15 - ((int4)uVar41 + uVar28 * -0x15 & 0xffff),
                 ((uVar31 & 0xffff) + 3 & 0xffff) < 7)) {
                uVar35 = uVar35 | 1L << ((uint8)*(uint1 *)(iRam000000011cdac890 +
                                                          ((int2)uVar38 * 7 + 0x18 + (int4)(int2)uVar31)) & 0x3f);
                cVar22 = cVar22 + '\x01';
                bVar21 = true;
                bVar37 = true;
              }
              uVar31 = (uint4)*(uint1 *)(iVar32 + iRam000000011cdac808);
              if (uVar31 < 0x31) {
                uVar31 = 0x31;
              }
              uVar46 = uVar46 | 1L << ((uint8)(uVar31 - 0x31) & 0x3f);
              bVar17 = true;
            }
            iVar32 = iVar32 + 1;
          } while (iVar32 != 0x13b);
          if (bVar17) {
            *(uint8 *)(iRam000000011cdac840 + 0x118) = uVar46;
          }
          if (bVar37) {
            *(char *)((int8)piRam000000011cdac820 + 0xb) = cVar22;
          }
          if (bVar21) {
            *(uint8 *)(iRam000000011cdac840 + 8) = uVar35;
          }
          *(int2 *)(iRam000000011cdac840 + 0x128) = iVar43;
          iVar32 = *piRam000000011cdac820;
        }
        else {
          *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
          *(xunknown1 *)(iVar33 + 2) = 0;
          uVar41 = 0x1dce0e1ff;
          if (9 < *(int2 *)((int8)piVar34 + 0x102)) {
            uVar41 = 0xffffffffffffffff;
          }
          iVar32 = piVar34[0x20];
          *(xunknown8 *)(iVar33 + 8) = 0xffffffffffffffff;
          uVar46 = uVar41 & 0x1ffffff;
          if (0xf < (int2)iVar32) {
            uVar46 = uVar41;
          }
          *(uint8 *)(iVar33 + 0x118) = uVar46;
          *(xunknown1 *)((int8)piVar34 + 0xb) = *(xunknown1 *)((int8)piVar34 + 10);
          iVar32 = *piVar34;
        }
      }
      else {
        *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
        iVar32 = *piVar34;
        if (uVar45 >> 0xf == 0) {
          if (uVar45 == 9) goto code_r0x00011cdac0f8;
          if ((uVar45 >> 0xe & 1) == 0) {
            *(xunknown1 *)((int8)piVar34 + 0xb) = *(xunknown1 *)((int8)piVar34 + 10);
          }
          else {
            *(xunknown1 *)((int8)piVar34 + 0xb) = 8;
          }
        }
        else if (*(int4 *)(iRam000000011cdac838 + 0x5cc) == 0) {
code_r0x00011cdac0f8:
          *(xunknown1 *)((int8)piVar34 + 0xb) = 2;
        }
        else if (((((*(int4 *)(iRam000000011cdac838 + 0x5cc) == 3) &&
                   ((**(uint1 **)(iRam000000011cdac838 + 0x7a0) >> 6 & 1) == 0)) &&
                  ((-1 < (char)**(uint1 **)(iRam000000011cdac838 + 0x7a0) ||
                   ((*(uint4 *)(iVar32 + 0xc) & 0x7f00) != 0)))) &&
                 (((*(uint4 *)(iVar32 + 0xc) & 0x7f) == 3 && (*(int4 *)(iRam000000011cdac828 + 0xca8) != 5)))) &&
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
      *(xunknown1 *)((int8)piVar34 + 0xb) = 3;
      iVar32 = *piVar34;
    }
  }
  else {
    if (uVar36 < 4) {
      if (uVar36 == 1) {
        *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xd0015;
      }
      else if (uVar36 == 2) {
        *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xb0015;
      }
      else {
code_r0x00011cdaaf74:
        *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf0015;
      }
      goto code_r0x00011cdaaf84;
    }
    if (uVar36 == 5) {
      *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf0013;
      goto code_r0x00011cdaaf84;
    }
    if (uVar36 < 5) {
      *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0x90015;
      goto code_r0x00011cdaaf84;
    }
    if (uVar36 != 6) goto code_r0x00011cdaaf74;
    *(xunknown4 *)(piRam000000011cdac820 + 0x20) = 0xf000d;
    if (uVar45 != 3) goto code_r0x00011cdaaf8c;
code_r0x00011cdaaeb8:
    *(xunknown2 *)(iRam000000011cdac840 + 4) = 0;
    piVar34 = piRam000000011cdac820;
    *(xunknown1 *)((int8)piRam000000011cdac820 + 0xb) = 1;
    iVar32 = *piVar34;
  }
  if (uVar25 != uVar45) {
    *pxRam000000011cdac898 = 0;
  }
  func_0x00011d272de0(iVar32 + 0x20);
  uVar25 = func_0x00011d273660();
  piVar34 = piRam000000011cdac820;
  *(uint2 *)(piRam000000011cdac820 + 4) = uVar25;
  iVar32 = iRam000000011cdac828;
  piVar20 = piRam000000011cdac820;
  if ((*(uint1 *)(iRam000000011cdac828 + 0xde4) & 1) == 0) {
    iVar33 = *piVar34;
code_r0x00011cdab080:
    *(xunknown4 *)((int8)piRam000000011cdac820 + 0x24) = *(xunknown4 *)(iRam000000011cdac828 + 0xd74);
    xVar29 = *(xunknown4 *)(iVar32 + 0xd7c);
    *(xunknown4 *)(piVar20 + 5) = *(xunknown4 *)(iVar32 + 0xd78);
    *(xunknown4 *)((int8)piVar20 + 0x2c) = xVar29;
  }
  else {
    iVar33 = *piVar34;
    if ((*(int4 *)(iRam000000011cdac828 + 0xd38) == 0) ||
       (*(int4 *)(iVar33 + 0xc) == *(int4 *)(iRam000000011cdac828 + 0x1764))) goto code_r0x00011cdab080;
    func_0x00011d2e4f60(iVar33 + 0x20,(int8)piVar34 + 0x24);
    uVar25 = *(uint2 *)(piVar34 + 4);
    iVar33 = *piVar34;
  }
  piVar34 = piRam000000011cdac820;
  cVar22 = *(char *)((int8)piRam000000011cdac820 + 0x24);
  uVar28 = *(uint4 *)(iVar33 + 0xc) & 0x7f;
  if (uVar25 < 0x191) {
    if (uVar28 == 1) {
      if ((cVar22 == '\0') && (piRam000000011cdac820[5] == 0)) {
        *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20002;
        *(xunknown4 *)(piVar34 + 0x1f) = 1;
        goto code_r0x00011cdabab4;
      }
      *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20001;
      *(xunknown4 *)(piVar34 + 0x1f) = 0;
      goto code_r0x00011cdab0d8;
    }
    *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20001;
    *(xunknown4 *)(piVar34 + 0x1f) = 0;
    piVar34 = piRam000000011cdac820;
    *(xunknown4 *)((int8)piRam000000011cdac820 + 0x44) = 0x20002;
    if (cVar22 == '\0') goto code_r0x00011cdab458;
code_r0x00011cdab0e8:
    *(int2 *)(piVar34 + 8) = (int2)piVar34[8] << 1;
    *(int2 *)((int8)piVar34 + 0x42) = *(int2 *)((int8)piVar34 + 0x42) << 1;
    *(xunknown4 *)((int8)piVar34 + 0x44) = 0x40004;
  }
  else {
    if (((uVar28 < 2) && (cVar22 == '\0')) && (piRam000000011cdac820[5] == 0)) {
      *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x20002;
      *(xunknown4 *)(piVar34 + 0x1f) = 1;
code_r0x00011cdabab4:
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x44) = 0x20002;
    }
    else {
      *(xunknown4 *)(piRam000000011cdac820 + 8) = 0x40001;
      *(xunknown4 *)(piVar34 + 0x1f) = 2;
code_r0x00011cdab0d8:
      piVar34 = piRam000000011cdac820;
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x44) = 0x20002;
      if (cVar22 != '\0') goto code_r0x00011cdab0e8;
    }
code_r0x00011cdab458:
    piVar34 = piRam000000011cdac820;
    if ((int4)piRam000000011cdac820[5] != 0) {
      *(int2 *)(piRam000000011cdac820 + 8) = (int2)piRam000000011cdac820[8] << 1;
      *(xunknown2 *)((int8)piVar34 + 0x44) = 4;
    }
    piVar34 = piRam000000011cdac820;
    if (*(int4 *)((int8)piRam000000011cdac820 + 0x2c) != 0) {
      *(int2 *)(piRam000000011cdac820 + 8) = (int2)piRam000000011cdac820[8] << 1;
      *(int2 *)((int8)piVar34 + 0x44) = *(int2 *)((int8)piVar34 + 0x44) << 1;
    }
  }
  piVar34 = piRam000000011cdac820;
  uVar25 = func_0x00011d272ca0(*piRam000000011cdac820 + 0x20);
  uVar41 = (uint8)(uint4)uVar25;
  *(uint2 *)((int8)piVar34 + 0x1c) = uVar25;
  xVar29 = func_0x00011cd8d6d0((uint4)uVar25);
  *(xunknown4 *)(piVar34 + 0xd) = xVar29;
  xVar29 = func_0x00011cda5c00(uVar41 & 0xffffffff);
  *(xunknown2 *)((int8)piVar34 + 0x1e) = *(xunknown2 *)((int8)piVar34 + 0x1c);
  iVar32 = iRam000000011cdac828;
  *(xunknown4 *)(piVar34 + 0xe) = xVar29;
  xVar9 = *(xunknown2 *)(iVar32 + 0xd58);
  *(uint4 *)((int8)piVar34 + 0x6c) = (int4)piVar34[0xd] * (uint4)*(uint2 *)(iRam000000011cdac838 + 0x71a);
  xVar24 = func_0x00011cee0a40(iRam000000011cdac830,*(xunknown4 *)(*piVar34 + 4),xVar9);
  *(xunknown1 *)((int8)piVar34 + 100) = xVar24;
  iVar32 = *piVar34;
  if (*(int4 *)(iVar32 + 4) == *(int4 *)(iRam000000011cdac828 + 0x175c)) {
    iVar27 = func_0x00011d272ca0(iVar32 + 0x20);
    iVar30 = func_0x00011d272ca0(xRam000000011cdac850);
    iVar32 = *piVar34;
    if ((iVar27 != iVar30) || ((*(uint1 *)(iRam000000011cdac838 + 0x6fa) & 0x10) != 0 || bVar16))
    goto code_r0x00011cdab190;
  }
  else {
code_r0x00011cdab190:
    func_0x00011d38c970(iVar32 + 0x20);
    iVar32 = *piRam000000011cdac820;
  }
  func_0x00011d2e4ba0(iVar32 + 0x20,axStack_88,&xStack_a0,axStack_78);
  piVar34 = piRam000000011cdac820;
  uVar36 = *(uint1 *)(iRam000000011cdac8a0 + 0x559f);
  xStack_68 = (xunknown1 *)((uint8)xStack_68._4_4_ << 0x20);
  iStack_a8 = 0;
  iStack_a4 = 0;
  *(xunknown8 *)((int8)piRam000000011cdac820 + 0xb4) = 0;
  *(xunknown4 *)((int8)piVar34 + 0xbc) = 0;
  cVar22 = func_0x00011cf50b50(&iStack_a8,&iStack_a4,&xStack_68);
  piVar34 = piRam000000011cdac820;
  iVar43 = (int2)xStack_98;
  iVar27 = xStack_98._4_4_;
  if (cVar22 == '\0') {
    uVar31 = (uint4)(uint2)xStack_a0;
    uVar38 = (uint4)xStack_a0._4_2_;
  }
  else {
    uVar28 = (uint4)xStack_a0 & 0xffff;
    uVar45 = xStack_a0._4_4_ & 0xffff;
    uVar31 = uVar28;
    uVar38 = uVar45;
    if ((int4)xStack_68 - 1U < 999) {
      uVar12 = ((uint4)xStack_a0 + (int4)xStack_98) - 1;
      uVar13 = (xStack_a0._4_4_ + xStack_98._4_4_) - 1;
      iVar30 = 1000 - (int4)xStack_68;
      uVar44 = (uint4)((int4)xStack_98 - ((int4)xStack_98 * iVar30) / 1000) >> 1 & 0xffff;
      uVar15 = uVar12 & 0xffff;
      uVar40 = (uint4)(xStack_98._4_4_ - (xStack_98._4_4_ * iVar30) / 1000) >> 1 & 0xffff;
      uVar4 = uVar13 & 0xffff;
      uVar14 = iStack_a8 + (uVar44 + uVar28 & 0xffff);
      if (((int4)(uint4)xStack_a0 <= (int4)uVar14) && (uVar31 = uVar14 & 0xffff, (int4)uVar12 < (int4)uVar14)) {
        uVar31 = uVar15;
      }
      uVar14 = (uVar15 - uVar44 & 0xffff) + iStack_a8;
      if (((int4)(uint4)xStack_a0 <= (int4)uVar14) && (uVar28 = uVar14 & 0xffff, (int4)uVar12 < (int4)uVar14)) {
        uVar28 = uVar15;
      }
      uVar14 = (uVar40 + uVar45 & 0xffff) + iStack_a4;
      if (((int4)xStack_a0._4_4_ <= (int4)uVar14) && (uVar38 = uVar14 & 0xffff, (int4)uVar13 < (int4)uVar14)) {
        uVar38 = uVar4;
      }
      uVar14 = (uVar4 - uVar40 & 0xffff) + iStack_a4;
      if (((int4)xStack_a0._4_4_ <= (int4)uVar14) && (uVar45 = uVar14 & 0xffff, (int4)uVar13 < (int4)uVar14)) {
        uVar45 = uVar4;
      }
      iVar2 = (uVar28 - uVar31) + 1;
      iVar27 = 0;
      if (iVar2 != 0) {
        iVar27 = (iStack_a8 * 100) / iVar2;
      }
      iVar5 = -iVar27;
      if (-1 < iVar27) {
        iVar5 = iVar27;
      }
      iVar27 = (uVar45 - uVar38) + 1;
      iVar11 = 0;
      if (iVar27 != 0) {
        iVar11 = (iStack_a4 * 100) / iVar27;
      }
      iVar6 = -iVar11;
      if (-1 < iVar11) {
        iVar6 = iVar11;
      }
      iVar43 = (int2)iVar2;
      xStack_a0 = CONCAT44(uVar38,uVar31);
      *(int4 *)((int8)piRam000000011cdac820 + 0xb4) = iVar5;
      *(int4 *)(piVar34 + 0x17) = iVar6;
      *(int4 *)((int8)piVar34 + 0xbc) = iVar30;
      xStack_98 = CONCAT44(iVar27,iVar2);
    }
  }
  piVar34 = piRam000000011cdac820;
  iVar19 = (uint2)uVar36 + (int2)uVar31;
  *(int2 *)(piRam000000011cdac820 + 6) = iVar19;
  *(int2 *)((int8)piVar34 + 0x32) = iVar19 + iVar43 + -1;
  *(int2 *)((int8)piVar34 + 0x34) = (int2)uVar38;
  *(int2 *)((int8)piVar34 + 0x36) = (int2)uVar38 + -1 + (int2)iVar27;
  uVar28 = func_0x00011cee09e0(*(xunknown4 *)(iRam000000011cdac828 + 0xca8),
                               *(xunknown2 *)(iRam000000011cdac828 + 0x1488));
  *(uint4 *)((int8)piVar34 + 0x5c) = uVar28;
  *(xunknown4 *)(piVar34 + 0xc) = 0x400;
  piVar34 = piRam000000011cdac820;
  if ((*(char *)(iRam000000011cdac830 + 0x50e) != '\0') || (*(char *)(iRam000000011cdac830 + 0x50f) != '\0')) {
    uVar45 = (uint4)*(uint2 *)(iRam000000011cdac828 + 0x15dc);
    if (uVar45 < 100) {
      uVar45 = 100;
    }
    uVar31 = uVar28 * uVar45;
    uVar28 = uVar31 / 100;
    *(uint4 *)((int8)piRam000000011cdac820 + 0x5c) = uVar31 / 100;
    *(uint4 *)(piVar34 + 0xc) = (uVar45 << 10) / 100;
  }
  piVar34 = piRam000000011cdac820;
  uVar45 = *(uint4 *)((int8)piRam000000011cdac820 + 0xbc);
  if (0 < (int4)uVar45) {
    uVar31 = uVar28 * 1000;
    uVar28 = 0;
    if (uVar45 != 0) {
      uVar28 = uVar31 / uVar45;
    }
    uVar31 = 0;
    if (uVar45 != 0) {
      uVar31 = (uint4)((int4)piRam000000011cdac820[0xc] * 1000) / uVar45;
    }
    *(uint4 *)((int8)piRam000000011cdac820 + 0x5c) = uVar28;
    *(uint4 *)(piVar34 + 0xc) = uVar31;
  }
  func_0x00011d3c1460(0x3ff < uVar28,uVar28,xRam000000011cdac8a8,0x8303);
  piVar34 = piRam000000011cdac820;
  xVar29 = func_0x00011cee0b70(*(xunknown1 *)((int8)piRam000000011cdac820 + 100),
                               *(xunknown4 *)((int8)piRam000000011cdac820 + 0x5c));
  *(xunknown4 *)((int8)piVar34 + 0x7c) = xVar29;
  func_0x00011cd8cbc0();
  iVar32 = iRam000000011cdac858;
  uVar28 = *(uint4 *)((int8)piVar34 + 0x14);
  uVar45 = 0;
  if (uVar28 != 0) {
    uVar45 = ((*(int4 *)(iRam000000011cdac838 + 0x714) + *(uint2 *)(iRam000000011cdac838 + 0x71a) * uVar28 >> 1) *
             (int4)piVar34[0xd]) / uVar28;
  }
  *(uint4 *)((int8)piVar34 + 0x74) = uVar45;
  *(char *)(iVar32 + 0xfba) = (char)uVar45;
  *(char *)(iVar32 + 0xfbb) = (char)(uVar45 >> 8);
  if (param_1 == 1) {
    uVar25 = *(uint2 *)((int8)piVar34 + 0x44);
    uVar26 = *(uint2 *)(piVar34 + 8);
    if (uVar25 < uVar26) {
      uVar28 = 0;
      if (uVar25 != 0) {
        uVar28 = (uint4)*(uint2 *)((int8)piVar34 + 0x32) / (uint4)uVar25;
      }
      if (uVar28 < 0x200) goto code_r0x00011cdab584;
code_r0x00011cdab9b8:
      if (uVar28 < 0x400) {
        *(xunknown4 *)(piRam000000011cdac820 + 7) = 1;
      }
      else if (uVar28 < 0x800) {
        *(xunknown4 *)(piRam000000011cdac820 + 7) = 2;
      }
      else if (uVar28 < 0x1000) {
        *(xunknown4 *)(piRam000000011cdac820 + 7) = 3;
      }
      else {
        *(xunknown4 *)(piRam000000011cdac820 + 7) = 4;
      }
    }
    else {
      uVar28 = 0;
      if (uVar26 != 0) {
        uVar28 = (uint4)*(uint2 *)((int8)piVar34 + 0x32) / (uint4)uVar26;
      }
      if (0x1ff < uVar28) goto code_r0x00011cdab9b8;
code_r0x00011cdab584:
      *(xunknown4 *)(piRam000000011cdac820 + 7) = 0;
    }
    uVar25 = *(uint2 *)((int8)piRam000000011cdac820 + 0x46);
    uVar26 = *(uint2 *)((int8)piRam000000011cdac820 + 0x42);
    if (uVar25 < uVar26) {
      uVar28 = 0;
      if (uVar25 != 0) {
        uVar28 = (uint4)*(uint2 *)((int8)piRam000000011cdac820 + 0x36) / (uint4)uVar25;
      }
    }
    else {
      uVar28 = 0;
      if (uVar26 != 0) {
        uVar28 = (uint4)*(uint2 *)((int8)piRam000000011cdac820 + 0x36) / (uint4)uVar26;
      }
    }
    if (uVar28 < 0x400) {
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x3c) = 0;
    }
    else if (uVar28 < 0x800) {
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x3c) = 1;
    }
    else if (uVar28 < 0x1000) {
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x3c) = 2;
    }
    else if (uVar28 < 0x2000) {
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x3c) = 3;
    }
    else {
      *(xunknown4 *)((int8)piRam000000011cdac820 + 0x3c) = 4;
    }
    piVar34 = piRam000000011cdac820;
    if ((*(char *)(iRam000000011cdac8a0 + 0x541b) != '\0') && (*(char *)((int8)piRam000000011cdac820 + 10) == '\x04'))
    {
      uVar8 = *(uint1 *)(iRam000000011cdac8a0 + 0x541a);
      *(uint4 *)(piRam000000011cdac820 + 7) = uVar8 >> 4 & 7;
      *(uint4 *)((int8)piVar34 + 0x3c) = uVar8 & 7;
    }
    func_0x00011cd8d2e0();
    piVar34 = piRam000000011cdac820;
    uVar28 = *(uint4 *)(piRam000000011cdac820 + 7);
    func_0x00011cd8e9e0((int4)(uint4)*(uint2 *)(piRam000000011cdac820 + 6) >> (uVar28 & 0x1f),
                        (int4)(uint4)*(uint2 *)((int8)piRam000000011cdac820 + 0x32) >> (uVar28 & 0x1f),
                        (int4)((uint4)*(uint2 *)((int8)piRam000000011cdac820 + 0x32) - (uint4)uVar36) >>
                        (uVar28 & 0x1f),
                        (int4)(uint4)*(uint2 *)((int8)piRam000000011cdac820 + 0x34) >>
                        (*(uint4 *)((int8)piRam000000011cdac820 + 0x3c) & 0x1f),
                        (int4)(uint4)*(uint2 *)((int8)piRam000000011cdac820 + 0x36) >>
                        (*(uint4 *)((int8)piRam000000011cdac820 + 0x3c) & 0x1f),
                        *(xunknown4 *)((int8)piRam000000011cdac820 + 0x7c),
                        *(xunknown1 *)((int8)piRam000000011cdac820 + 100),param_2,0);
    func_0x00011cd8cd20();
    uVar25 = *(uint2 *)((int8)piVar34 + 0x42);
    uVar28 = 0xffffffff;
    uVar45 = *(uint4 *)(piVar34 + 3);
    uVar31 = *(uint4 *)((int8)piVar34 + 0x3c);
    iVar27 = (int4)piVar34[0xd];
    uVar38 = 0;
    if (*(uint4 *)(piVar34 + 10) != 0) {
      uVar38 = ((uint4)*(uint2 *)(*piVar34 + 2) * iVar27 * 100) / *(uint4 *)(piVar34 + 10);
    }
    *(xunknown4 *)(iRam000000011cdac838 + 0xa0) = 0xffffffff;
    uVar36 = *(uint1 *)((int8)piVar34 + 10);
    if (uVar36 != 0) {
      iVar32 = iRam000000011cdac8b8 + 0x70c;
      bVar16 = false;
      iVar33 = piVar34[0xe];
      piVar39 = piRam000000011cdac8b0;
      do {
        uVar26 = piVar39[2];
        uVar14 = ((uint2)piVar39[3] + 1) - (uint4)uVar26;
        piVar39[0xc] = (int2)uVar14;
        piVar39[0xd] = (piVar39[1] + 1) - *piVar39;
        uVar15 = 0;
        if (uVar45 != 0) {
          uVar15 = (uVar38 + ((uint4)uVar26 + ((uVar14 & 0xffff) >> 1)) *
                             (iVar27 << (uint8)(uVar31 & 0x1f)) * (uint4)uVar25) / uVar45;
        }
        *(uint4 *)(piVar39 + 0x16) = uVar15 + (int4)iVar33;
        if (uVar26 < uVar28) {
          bVar16 = true;
          uVar28 = (uint4)uVar26;
        }
        piVar39 = piVar39 + 0x1e6;
      } while ((int2 *)(iVar32 + (uint8)(uVar36 - 1 & 0xffff) * 0x3cc) != piVar39);
      if (!bVar16) {
        uVar28 = 0xffffffff;
      }
    }
    iVar32 = iRam000000011cdac8b8;
    uVar14 = 0;
    if (uVar45 != 0) {
      uVar14 = (uVar38 + (uVar28 << (uint8)(uVar31 & 0x1f)) * iVar27 * (uint4)uVar25) / uVar45;
    }
    puVar1 = (uint1 *)(iRam000000011cdac838 + 0x8e);
    *(uint4 *)(iRam000000011cdac838 + 0xa0) = uVar14 + *(int4 *)((int8)piRam000000011cdac820 + 0x74);
    iVar33 = iRam000000011cdac858;
    xVar29 = *(xunknown4 *)(iVar32 + (uint8)*puVar1 * 0x3cc + 0x36c);
    *(char *)(iRam000000011cdac858 + 0xffe) = (char)xVar29;
    *(char *)(iVar33 + 0xfff) = (char)((uint4)xVar29 >> 8);
    if (*(int2 *)(iRam000000011cdac838 + 0x71a) == 1) goto code_r0x00011cdab76c;
code_r0x00011cdab38c:
    *(uint1 *)(iRam000000011cdac838 + 0x6f8) = *(uint1 *)(iRam000000011cdac838 + 0x6f8) & 0xfb;
  }
  else {
    xStack_68 = axStack_88;
    pxStack_60 = &xStack_a0;
    uStack_58 = (uint2)*(xunknown4 *)(*piVar34 + 0xc) & 0x7f;
    uStack_56 = (uint2)((uint4)*(xunknown4 *)(*piVar34 + 0xc) >> 8) & 0x7f;
    func_0x00011cdc09a0(*(xunknown1 *)((int8)piVar34 + 100),&xStack_68);
    if (*(int2 *)(iRam000000011cdac838 + 0x71a) != 1) goto code_r0x00011cdab38c;
code_r0x00011cdab76c:
    iVar32 = iRam000000011cdac838;
    if (*(uint4 *)(iRam000000011cdac838 + 0xa0) <= *(uint4 *)(piRam000000011cdac820 + 0xd)) goto code_r0x00011cdab38c;
    *(uint1 *)(iRam000000011cdac838 + 0x6f8) = *(uint1 *)(iRam000000011cdac838 + 0x6f8) | 4;
    *(uint1 *)(*(int8 *)(iVar32 + 2000) + 1) = *(uint1 *)(*(int8 *)(iVar32 + 2000) + 1) | 1;
  }
  piVar34 = piRam000000011cdac820;
  *(xunknown4 *)((int8)piRam000000011cdac820 + 0xec) = *(xunknown4 *)(iRam000000011cdac828 + 0x2e28);
  if (*(int4 *)(iRam000000011cdac838 + 0x5cc) != 0) goto code_r0x00011cdab3e4;
  uVar25 = *(uint2 *)(piVar34 + 1);
  uVar28 = (uint4)uVar25;
  if (((uVar25 & 0xbfff) == 1) && (*(char *)(iRam000000011cdac830 + 0xb0) != '\b')) {
    cVar22 = func_0x00011cd7bdb0();
    if (cVar22 != '\0') {
      uVar28 = (uint4)*(uint2 *)(piVar34 + 1);
      goto code_r0x00011cdab3c8;
    }
  }
  else {
code_r0x00011cdab3c8:
    if (((uVar28 & 0x4000) == 0 || param_2 != 5) && (uVar28 >> 0xf == 0)) {
      *(xunknown2 *)(iRam000000011cdac838 + 0x79a) = 3;
      goto code_r0x00011cdab3e4;
    }
  }
  *(xunknown2 *)(iRam000000011cdac838 + 0x79a) = 6;
code_r0x00011cdab3e4:
  func_0x00011cd80990();
  *(bool *)xRam000000011cdac8c0 = param_1 == 1;
  func_0x00011cd5be00();
  if ((*(char *)((int8)piRam000000011cdac820 + 0x106) != '\0') &&
     (cVar22 = func_0x00011cdcb960(), cVar22 != '\0' && cVar7 != '\0')) {
    func_0x00011cdc9d70();
  }
  return;
}
