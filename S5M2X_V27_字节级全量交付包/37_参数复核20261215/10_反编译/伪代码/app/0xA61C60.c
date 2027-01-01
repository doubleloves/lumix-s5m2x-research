
/* WARNING: Type propagation algorithm not settling */

uint8 F_A61C60(int2 param_1,xunknown1 *param_2)

{
  int8 iVar1;
  int4 iVar2;
  int2 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  int4 iVar6;
  int4 iVar7;
  int8 iVar8;
  int8 iVar9;
  int8 iVar10;
  char *pcVar11;
  code *pcVar12;
  uint8 uVar13;
  int2 *piVar14;
  xunknown8 xVar15;
  uint2 *puVar16;
  uint8 uVar17;
  uint8 uStack_f8;
  uint8 uStack_f0;
  int8 iStack_c8;
  int8 iStack_c0;
  int8 iStack_b8;
  int8 iStack_b0;
  int8 iStack_a8;
  int8 iStack_a0;
  int8 iStack_98;
  int8 iStack_90;
  int8 iStack_88;
  int8 iStack_80;
  int8 iStack_78;
  xunknown8 xStack_70;
  int8 iStack_68;
  int8 iStack_60;
  int8 iStack_58;
  int8 iStack_50;
  int8 iStack_48;
  xunknown8 xStack_40;
  xunknown4 xStack_38;
  xunknown1 xStack_34;
  xunknown4 xStack_30;
  int4 iStack_2c;
  uint4 uStack_28;
  uint4 uStack_24;
  uint2 uStack_1c;
  uint2 uStack_1a;
  xunknown4 xStack_18;
  uint2 uStack_14;
  xunknown2 xStack_12;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown1 xStack_8;
  xunknown4 xStack_4;
  
  uVar17 = (uint8)param_1;
  iStack_98 = 0;
  iStack_90 = 0;
  iStack_88 = 0;
  iStack_80 = 0;
  iStack_78 = 0;
  xStack_70 = 0;
  iStack_68 = 0;
  iStack_60 = 0;
  iStack_58 = 0;
  iStack_50 = 0;
  iStack_48 = 0;
  xStack_40 = 0;
  iStack_2c = 5;
  iVar8 = iRam000000011d4993b8 + uVar17 * 0x2d0;
  iVar2 = *(int4 *)(iVar8 + 8);
  if (iVar2 == 0) {
    xVar15 = 0x3b;
    *param_2 = 1;
    iVar8 = iRam000000011d4993b8 + uVar17 * 0x2d0;
    iVar3 = *(int2 *)(iVar8 + 0x52);
    iVar1 = iRam000000011d4993b8;
  }
  else {
    xVar15 = 0x3c;
    if ((*(char *)(iVar8 + 0x124) == '\x02' && iVar2 == 1) && (*(int2 *)(iVar8 + 0x138) == 0x303)) {
      *param_2 = 0;
      goto code_r0x00011d497d5c;
    }
    *param_2 = 1;
    iVar8 = iRam000000011d4993b8 + uVar17 * 0x2d0;
    iVar3 = *(int2 *)(iVar8 + 0x52);
    iVar1 = iRam000000011d4993b8;
  }
  iRam000000011d4993b8 = iVar1;
  if (iVar3 != -1) {
    iVar7 = *(int4 *)(iVar1 + (int8)(int4)iVar3 * 0x2d0);
    iVar6 = (int4)param_1;
    if (iVar7 == 1) {
      if (*(char *)(iVar1 + (int8)(int4)iVar3 * 0x2d0 + 0xc) == '\x01') goto code_r0x00011d497ce8;
      uVar13 = func_0x00011d496dc0(0,(int8)iVar3,0,*(xunknown1 *)(iVar8 + 0x139),&iStack_98);
      if ((int4)uVar13 != 0) {
        return uVar13 & 0xffffffff;
      }
      uVar4 = func_0x00011d496dc0(uVar13,*(xunknown2 *)(iVar8 + 0x52),0,0,&iStack_68);
      if (uVar4 != 0) {
        return (uint8)uVar4;
      }
      puVar16 = *(uint2 **)(iVar1 + (int8)*(int2 *)(iVar8 + 0x52) * 0x2d0 + 0x28);
      if (*(int4 *)(puVar16 + 0x14) == 5) {
        iStack_2c = 5;
code_r0x00011d4986bc:
        iVar7 = func_0x00011ca36adc(xVar15,0,iStack_98,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499410,0x107b,xRam000000011d4993e0,xRam000000011d4993d8,0x107b,iVar7);
          }
          pcVar11 = (char *)func_0x00011d418e50(iVar6,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499418,iVar7);
          iVar8 = func_0x00011d418e50(iVar6,0);
          xVar15 = 0x107c;
          if (iVar8 == 0) {
            return 1;
          }
          goto code_r0x00011d498080;
        }
        iStack_b0 = iStack_c8;
        iVar7 = func_0x00011ca36adc(xVar15,1,iStack_90,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499420,0x1082,xRam000000011d4993e0,xRam000000011d4993d8,0x1082,iVar7);
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499428,iVar7);
          iVar8 = func_0x00011d418e50(iVar6,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x1083;
          goto code_r0x00011d498080;
        }
        iStack_a8 = iStack_c8;
        iVar7 = func_0x00011ca36adc(xVar15,2,iStack_88,&iStack_c8,0,0,0);
        if (iVar7 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499430,0x108d,xRam000000011d4993e0,xRam000000011d4993d8,0x108d,iVar7);
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499438,iVar7);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x108e;
          goto code_r0x00011d498080;
        }
        iStack_a0 = iStack_c8;
      }
      else {
        xStack_34 = 0;
        xStack_38 = 0;
        xStack_18 = 0;
        uVar4 = *(uint4 *)(iVar8 + 0x128) & 0xff0fffff;
        if (uVar4 == 0x3214) {
code_r0x00011d4989f8:
          xStack_30 = 3;
        }
        else {
          if (uVar4 < 0x3215) {
            if (uVar4 != 0x1224) {
              if (uVar4 < 0x1225) {
                if (uVar4 != 0x302) {
                  if (uVar4 < 0x303) {
                    if ((uVar4 != 0x214) && (uVar4 != 0x224)) goto code_r0x00011d4987ac;
                  }
                  else if (uVar4 != 0x334) {
                    if (uVar4 != 0x1214) goto code_r0x00011d4987ac;
                    goto code_r0x00011d4989f8;
                  }
                }
                xStack_30 = 0;
                goto code_r0x00011d497f80;
              }
              if (uVar4 != 0x2214) {
                if (uVar4 < 0x2215) {
                  if ((uVar4 != 0x1302) && (uVar4 != 0x1334)) goto code_r0x00011d4987ac;
                }
                else if ((uVar4 != 0x2224) && (uVar4 != 0x2302)) goto code_r0x00011d4987ac;
              }
            }
            goto code_r0x00011d4989f8;
          }
          if (uVar4 == 0x12302) {
code_r0x00011d4989d4:
            xStack_30 = 2;
          }
          else {
            if (uVar4 < 0x12303) {
              if (uVar4 != 0x3334) {
                if (0x3334 < uVar4) {
                  if ((uVar4 != 0x12214) && (uVar4 != 0x12224)) goto code_r0x00011d4987ac;
                  goto code_r0x00011d4989d4;
                }
                if ((uVar4 != 0x3224) && (uVar4 != 0x3302)) {
code_r0x00011d4987ac:
                  if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
                     (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
                    iVar8 = iRam000000011d4993b8 + uVar17 * 0x2d0;
                    (*pcVar12)(xRam000000011d4993e8,0x104d,xRam000000011d4993e0,xRam000000011d4993d8,0x104d,
                               xRam000000011d4993d0,*(xunknown4 *)(iVar8 + 0x128),(int8)*(int2 *)(iVar8 + 4));
                  }
                  pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
                  if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
                    func_0x00011db383d0(pcVar11,0x20,xRam000000011d4993f0);
                    iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
                    if (iVar8 != 0) {
                      func_0x00011db383d0(iVar8,0x20,xRam000000011d499400,xRam000000011d4993f8,0x104e);
                    }
                  }
                  pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,2);
                  if (pcVar11 == (char *)0x0) {
                    return 2;
                  }
                  if (*pcVar11 == '\0') {
                    func_0x00011db383d0(pcVar11,0x20,xRam000000011d499408,
                                        *(xunknown4 *)(iRam000000011d4993b8 + uVar17 * 0x2d0 + 0x128));
                    return 2;
                  }
                  return 2;
                }
              }
              goto code_r0x00011d4989f8;
            }
            if (uVar4 != 0x51224) {
              if (uVar4 < 0x51225) {
                if (uVar4 == 0x12334) goto code_r0x00011d4989d4;
                if (uVar4 != 0x51214) goto code_r0x00011d4987ac;
              }
              else if ((uVar4 != 0x51302) && (uVar4 != 0x51334)) goto code_r0x00011d4987ac;
            }
            xStack_30 = 1;
          }
        }
code_r0x00011d497f80:
        xStack_8 = 0;
        xStack_c = 0;
        iVar8 = iRam000000011d4993b8 +
                ((uint8)*(uint1 *)(iRam000000011d4993b8 + uVar17 * 0x2d0 + 0x139) + uVar17 * 0x2d + 10) * 0x10;
        uStack_14 = *(uint2 *)(iVar8 + 0xc);
        xStack_12 = 0;
        uStack_1c = *(uint2 *)(iVar8 + 8);
        uStack_1a = *(uint2 *)(iVar8 + 10);
        uStack_28 = puVar16[2] + 0xf & 0x1fff0;
        uStack_24 = (uint4)*puVar16;
        xStack_10 = 0;
        xStack_4 = 0;
        iStack_2c = *(int4 *)(puVar16 + 0x14);
        if (iStack_2c == 5) goto code_r0x00011d4986bc;
        iVar7 = func_0x00011ca36adc(xVar15,0,iStack_68,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499410,0x1064,xRam000000011d4993e0,xRam000000011d4993d8,0x1064,iVar7);
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499418,iVar7);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x1065;
          goto code_r0x00011d498080;
        }
        iStack_b0 = (iStack_98 + iStack_c8) - iStack_68;
        iVar7 = func_0x00011ca36adc(xVar15,1,iStack_60,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499420,0x106b,xRam000000011d4993e0,xRam000000011d4993d8,0x106b,iVar7);
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499428,iVar7);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x106c;
          goto code_r0x00011d498080;
        }
        iStack_a8 = (iStack_90 + iStack_c8) - iStack_60;
        iVar7 = func_0x00011ca36adc(xVar15,2,iStack_58,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499430,0x1072,xRam000000011d4993e0,xRam000000011d4993d8,0x1072,iVar7);
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499438,iVar7);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x1073;
          goto code_r0x00011d498080;
        }
        iStack_a0 = (iStack_88 + iStack_c8) - iStack_58;
      }
      iVar7 = func_0x00011dad45c0(iVar2,&iStack_b0);
      if (iVar7 != 0) {
        if ((*puRam000000011d4993c0 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar12 = (code *)func_0x00011ca368dc();
        if (pcVar12 == (code *)0x0) {
          return 2;
        }
        xVar15 = 0x1094;
        goto code_r0x00011d498690;
      }
      iVar3 = *(int2 *)(iRam000000011d4993b8 + uVar17 * 0x2d0 + 0x52);
      if (iVar3 == -1) goto code_r0x00011d497ce8;
      iVar7 = *(int4 *)(iRam000000011d4993b8 + (int8)iVar3 * 0x2d0);
    }
    if (iVar7 == 0xb) {
      iStack_98 = 0xfe00000;
      iStack_90 = 0xfef0000;
      iStack_2c = 5;
      iVar7 = func_0x00011ca36adc(xVar15,0,0xfe00000,&iStack_c8,0,0,&xStack_38);
      if (iVar7 != 0) {
        if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
           (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
          (*pcVar12)(xRam000000011d499448,0x10a2,xRam000000011d4993e0,xRam000000011d4993d8,0x10a2,iVar7);
        }
        pcVar11 = (char *)func_0x00011d418e50(iVar6,1);
        if ((pcVar11 == (char *)0x0) || (*pcVar11 != '\0')) {
          return 1;
        }
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d499450,iVar7);
        iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
        xVar15 = 0x10a3;
        if (iVar8 == 0) {
          return 1;
        }
code_r0x00011d498080:
        func_0x00011db383d0(iVar8,0x20,xRam000000011d499400,xRam000000011d4993f8,xVar15);
        return 1;
      }
      iStack_b0 = iStack_c8;
      iVar7 = func_0x00011ca36adc(xVar15,1,iStack_90,&iStack_c8,0,0,&xStack_38);
      if (iVar7 != 0) {
        if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
           (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
          (*pcVar12)(xRam000000011d499458,0x10aa,xRam000000011d4993e0,xRam000000011d4993d8,0x10aa,iVar7);
        }
        pcVar11 = (char *)func_0x00011d418e50(iVar6,1);
        if (pcVar11 == (char *)0x0) {
          return 1;
        }
        if (*pcVar11 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d499460,iVar7);
        iVar8 = func_0x00011d418e50(iVar6,0);
        xVar15 = 0x10ab;
        if (iVar8 == 0) {
          return 1;
        }
        goto code_r0x00011d498080;
      }
      iStack_a8 = iStack_c8;
      iStack_a0 = 0;
      iVar7 = func_0x00011dad45c0(iVar2,&iStack_b0);
      if (iVar7 != 0) {
        if ((*puRam000000011d4993c0 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar12 = (code *)func_0x00011ca368dc();
        if (pcVar12 == (code *)0x0) {
          return 2;
        }
        xVar15 = 0x10b2;
code_r0x00011d498690:
        (*pcVar12)(xRam000000011d499440,xVar15,xRam000000011d4993e0,xRam000000011d4993d8,xVar15,xRam000000011d4993d0,
                   iVar7);
        return 2;
      }
    }
  }
code_r0x00011d497ce8:
  piVar14 = (int2 *)((int8)(int4)param_1 * 0x2d0 + 0x5c + iRam000000011d4993b8);
  iVar7 = 0;
  iVar8 = uVar17 * 0x2d0;
  uStack_f8 = 0;
  uStack_f0 = 0;
  do {
    iVar1 = iRam000000011d4993b8;
    uVar4 = iVar7 + 1;
    iVar3 = *piVar14;
    if (((iVar3 != -1) &&
        (iVar9 = (int8)(int4)iVar3 * 0x2d0, iVar10 = iRam000000011d4993b8 + iVar9,
        *(int4 *)(iRam000000011d4993b8 + iVar9) == 1)) && (*(char *)(iVar10 + 0xc) != '\x01')) {
      iVar10 = *(int8 *)(iVar10 + 0x28);
      if (*(int8 *)(iVar10 + 8) == 0) {
        if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
           (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
          (*pcVar12)(xRam000000011d499468,0x10bb,xRam000000011d4993e0,xRam000000011d4993d8,0x10bb,xRam000000011d4993d0
                     ,(int8)*(int2 *)(iVar1 + (int8)*(int2 *)(iVar1 + ((uint8)uVar4 + uVar17 * 0x168) * 2 + 0x5a) *
                                              0x2d0 + 4));
        }
        pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
        if (pcVar11 == (char *)0x0) {
          return 1;
        }
        if (*pcVar11 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d499470,0);
        iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
        if (iVar8 == 0) {
          return 1;
        }
        xVar15 = 0x10bc;
        goto code_r0x00011d498528;
      }
      if ((iVar7 != 0) && (*(int8 *)(iVar10 + 0x10) == 0)) {
        if (((*puRam000000011d4993c0 & 1) != 0) &&
           (((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0 &&
            (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
          (*pcVar12)(xRam000000011d499478,0x10c0,xRam000000011d4993e0,xRam000000011d4993d8,0x10c0,xRam000000011d4993d0
                     ,(int8)*(int2 *)(iVar1 + (int8)*(int2 *)(iVar1 + uVar17 * 0x2d0 + 0x5e) * 0x2d0 + 4));
        }
        pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
        if (pcVar11 == (char *)0x0) {
          return 1;
        }
        if (*pcVar11 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d499470,0);
        iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
        if (iVar8 == 0) {
          return 1;
        }
        xVar15 = 0x10c1;
        goto code_r0x00011d498528;
      }
      iVar9 = iRam000000011d4993b8 + iVar8;
      uVar5 = func_0x00011d496dc0(1,(int8)iVar3,0,*(xunknown1 *)(iVar9 + 0x139),&iStack_80);
      if ((uVar5 != 0) || (uVar5 = func_0x00011d496dc0(1,*piVar14,0,0,&iStack_50), uVar5 != 0)) {
        return (uint8)uVar5;
      }
      puVar16 = *(uint2 **)(iVar1 + (int8)*piVar14 * 0x2d0 + 0x28);
      if (*(int4 *)(puVar16 + 0x14) == 5) {
        iStack_2c = 5;
code_r0x00011d498474:
        if (iVar7 == 0) {
          iVar6 = func_0x00011ca36adc(xVar15,0,iStack_80,&iStack_c8,1,0,&xStack_38);
          if (iVar6 == 0) {
            iStack_c0 = iStack_c8;
            uVar13 = iStack_80 - iStack_50;
            goto code_r0x00011d498c68;
          }
        }
        else {
          iVar6 = func_0x00011ca36adc(xVar15,0,iStack_50,&iStack_c8,1,0,&xStack_38);
          if (iVar6 == 0) goto code_r0x00011d4982f4;
        }
        if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
           (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
          (*pcVar12)(xRam000000011d499490,0x113d,xRam000000011d4993e0,xRam000000011d4993d8,0x113d,iVar6);
        }
        pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
        if (pcVar11 == (char *)0x0) {
          return 1;
        }
        if (*pcVar11 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d499498,iVar6);
        iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
        if (iVar8 == 0) {
          return 1;
        }
        xVar15 = 0x113e;
        goto code_r0x00011d498528;
      }
      xStack_34 = 0;
      xStack_38 = 0;
      xStack_18 = 0;
      uVar5 = *(uint4 *)(iVar9 + 300) & 0xff000;
      if (uVar5 == 0x1000) {
        xStack_30 = 3;
      }
      else if (uVar5 == 0x51000) {
        xStack_30 = 1;
      }
      else {
        if (uVar5 != 0) {
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499480,0x10ef,xRam000000011d4993e0,xRam000000011d4993d8,0x10ef,
                       xRam000000011d4993d0,*(xunknown4 *)(iVar9 + 300),(int8)*(int2 *)(iVar9 + 4));
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d499488);
            iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
            if (iVar8 != 0) {
              func_0x00011db383d0(iVar8,0x20,xRam000000011d499400,xRam000000011d4993f8,0x10f0);
            }
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,2);
          if (pcVar11 == (char *)0x0) {
            return 2;
          }
          if (*pcVar11 == '\0') {
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d499408,
                                *(xunknown4 *)(iRam000000011d4993b8 + uVar17 * 0x2d0 + 300));
            return 2;
          }
          return 2;
        }
        xStack_30 = 0;
      }
      xStack_8 = 0;
      xStack_c = 0;
      xStack_12 = 0;
      iVar1 = *(int8 *)(iRam000000011d4993b8 + (int8)*(int2 *)(iRam000000011d4993b8 + iVar8 + 0x5c) * 0x2d0 + 0x28) +
              (uint8)*(uint1 *)(iRam000000011d4993b8 + iVar8 + 0x139) * 0x10;
      uStack_14 = *(uint2 *)(iVar1 + 0xf4);
      uStack_1c = (uint2)((int4)(*(uint2 *)(iVar1 + 0xf0) + 1) >> 1);
      uStack_1a = (uint2)((int4)(*(uint2 *)(iVar1 + 0xf2) + 1) >> 1);
      if (iVar7 == 0) {
        uStack_1c = uStack_1c * 2;
        uStack_1a = uStack_1a * 2;
      }
      else {
        uStack_14 = (uStack_14 >> 2) * 2;
        uStack_1c = uStack_1c & 0xfffe;
        uStack_1a = uStack_1a & 0xfffe;
      }
      uStack_28 = *(uint2 *)(iVar10 + 4) + 0x3f & 0x1ffc0;
      uStack_24 = (uint4)*puVar16;
      xStack_10 = 0;
      xStack_4 = 0;
      iStack_2c = *(int4 *)(puVar16 + 0x14);
      if (iStack_2c == 5) goto code_r0x00011d498474;
      if (iVar7 == 0) {
        xStack_34 = 0;
        iVar6 = func_0x00011ca36adc(xVar15,0,iStack_50,&iStack_c8,1,0,&xStack_38);
        if (iVar6 != 0) goto code_r0x00011d498b98;
        uVar13 = iStack_80 - iStack_50;
        iStack_c0 = iStack_c8 + uVar13;
code_r0x00011d498c68:
        uStack_f8 = uVar13 >> 1 & 0xffffffff;
        if (*(int8 *)(iVar10 + 0x10) != 0) goto code_r0x00011d498310;
code_r0x00011d498c74:
        iVar7 = func_0x00011dad4d00(iVar2,&iStack_c0);
      }
      else {
        xStack_34 = 1;
        iVar6 = func_0x00011ca36adc(xVar15,1,iStack_50,&iStack_c8,1,0,&xStack_38);
        if (iVar6 != 0) {
code_r0x00011d498b98:
          if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d499490,0x1121,xRam000000011d4993e0,xRam000000011d4993d8,0x1121,iVar6);
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d499498,iVar6);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x1122;
          goto code_r0x00011d498528;
        }
code_r0x00011d4982f4:
        iStack_c0 = iStack_c8 + uStack_f8;
        if (*(int8 *)(iVar10 + 0x10) != 0) {
code_r0x00011d498310:
          if (*(int4 *)(puVar16 + 0x14) == 5) {
            if (iVar7 == 0) {
              iVar7 = func_0x00011ca36adc(xVar15,1,iStack_78,&iStack_c8,1,0,&xStack_38);
              if (iVar7 == 0) {
                iStack_b8 = iStack_c8;
                uStack_f0 = (uint8)(iStack_78 - iStack_48) >> 1 & 0xffffffff;
                goto code_r0x00011d498c74;
              }
            }
            else {
              iVar7 = func_0x00011ca36adc(xVar15,1,iStack_48,&iStack_c8,1,0,&xStack_38);
              if (iVar7 == 0) goto code_r0x00011d498380;
            }
            if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
               (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
              (*pcVar12)(xRam000000011d4994a0,0x117c,xRam000000011d4993e0,xRam000000011d4993d8,0x117c,iVar7);
            }
            pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
            if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
              func_0x00011db383d0(pcVar11,0x20,xRam000000011d4994a8,iVar7);
              iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
              if (iVar8 != 0) {
                xVar15 = 0x117d;
code_r0x00011d498528:
                func_0x00011db383d0(iVar8,0x20,xRam000000011d499400,xRam000000011d4993f8,xVar15);
                return 1;
              }
            }
            return 1;
          }
          if (iVar7 == 0) {
            xStack_34 = 0;
          }
          else {
            xStack_34 = 2;
          }
          if ((*(uint4 *)(iRam000000011d4993b8 + iVar8 + 300) & 0xf0) == 0x10) {
            uStack_1a = uStack_1a >> 1;
          }
          iVar6 = func_0x00011ca36adc(xVar15,1,iStack_48,&iStack_c8,1,0,&xStack_38);
          if (iVar6 != 0) {
            if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
               (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
              (*pcVar12)(xRam000000011d4994a0,0x1161,xRam000000011d4993e0,xRam000000011d4993d8,0x1161,iVar6);
            }
            pcVar11 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
            if (pcVar11 == (char *)0x0) {
              return 1;
            }
            if (*pcVar11 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d4994a8,iVar6);
            iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
            if (iVar8 == 0) {
              return 1;
            }
            xVar15 = 0x1162;
            goto code_r0x00011d498528;
          }
          if (iVar7 == 0) {
            iStack_b8 = (iStack_78 - iStack_48) + iStack_c8;
            uStack_f0 = (uint8)(iStack_78 - iStack_48) >> 1 & 0xffffffff;
            goto code_r0x00011d498c74;
          }
code_r0x00011d498380:
          iStack_b8 = iStack_c8 + uStack_f0;
        }
        iVar7 = func_0x00011dae71f0(iVar2,&iStack_c0);
      }
      if (iVar7 != 0) {
        if ((((*puRam000000011d4993c0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 2 & 1) != 0)) &&
           (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
          (*pcVar12)(xRam000000011d499440,0x1194,xRam000000011d4993e0,xRam000000011d4993d8,0x1194,xRam000000011d4993d0
                     ,iVar7);
        }
        return 2;
      }
    }
    piVar14 = piVar14 + 1;
    iVar7 = 1;
  } while (uVar4 != 2);
code_r0x00011d497d5c:
  if ((((*puRam000000011d4993c0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4993c8 >> 3 & 1) != 0)) &&
     (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
    iVar8 = iRam000000011d4993b8 + uVar17 * 0x2d0;
    (*pcVar12)(xRam000000011d4994b0,xRam000000011d4993d8,0x119b,xRam000000011d4993d0,(int8)*(int2 *)(iVar8 + 4),
               *(xunknown1 *)(iVar8 + 0x139),*(xunknown1 *)(iVar8 + 0x138));
  }
  return 0;
}
