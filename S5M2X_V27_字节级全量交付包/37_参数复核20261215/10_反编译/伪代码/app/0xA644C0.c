
/* WARNING: Type propagation algorithm not settling */

uint8 F_A644C0(int2 param_1,xunknown1 *param_2)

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
  code *pcVar10;
  int8 iVar11;
  char *pcVar12;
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
  iVar8 = iRam000000011d49bba0 + uVar17 * 0x2d0;
  iVar2 = *(int4 *)(iVar8 + 8);
  if (iVar2 == 0) {
    xVar15 = 0x3b;
    *param_2 = 1;
    iVar8 = iRam000000011d49bba0 + uVar17 * 0x2d0;
    iVar3 = *(int2 *)(iVar8 + 0x52);
    iVar1 = iRam000000011d49bba0;
  }
  else {
    xVar15 = 0x3c;
    if ((*(char *)(iVar8 + 0x124) == '\x02' && iVar2 == 1) && (*(int2 *)(iVar8 + 0x138) == 0x303)) {
      *param_2 = 0;
      goto code_r0x00011d49a5bc;
    }
    *param_2 = 1;
    iVar8 = iRam000000011d49bba0 + uVar17 * 0x2d0;
    iVar3 = *(int2 *)(iVar8 + 0x52);
    iVar1 = iRam000000011d49bba0;
  }
  iRam000000011d49bba0 = iVar1;
  if (iVar3 == -1) {
code_r0x00011d49a548:
    piVar14 = (int2 *)((int8)(int4)param_1 * 0x2d0 + 0x5c + iRam000000011d49bba0);
    iVar7 = 0;
    iVar8 = uVar17 * 0x2d0;
    uStack_f8 = 0;
    uStack_f0 = 0;
    do {
      iVar1 = iRam000000011d49bba0;
      uVar5 = iVar7 + 1;
      iVar3 = *piVar14;
      if (((iVar3 != -1) &&
          (iVar9 = (int8)(int4)iVar3 * 0x2d0, iVar11 = iRam000000011d49bba0 + iVar9,
          *(int4 *)(iRam000000011d49bba0 + iVar9) == 1)) && (*(char *)(iVar11 + 0xc) != '\x01')) {
        iVar11 = *(int8 *)(iVar11 + 0x28);
        if (*(int8 *)(iVar11 + 8) == 0) {
          if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d49bc50,0x128e,xRam000000011d49bbc8,xRam000000011d49bbc0,0x128e,
                       xRam000000011d49bbb8,
                       (int8)*(int2 *)(iVar1 + (int8)*(int2 *)(iVar1 + ((uint8)uVar5 + uVar17 * 0x168) * 2 + 0x5a) *
                                               0x2d0 + 4));
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc58,0);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x128f;
          goto code_r0x00011d49b310;
        }
        if ((iVar7 != 0) && (*(int8 *)(iVar11 + 0x10) == 0)) {
          if (((*puRam000000011d49bba8 & 1) != 0) &&
             (((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0 &&
              (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
            (*pcVar10)(xRam000000011d49bc60,0x1293,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1293,
                       xRam000000011d49bbb8,
                       (int8)*(int2 *)(iVar1 + (int8)*(int2 *)(iVar1 + uVar17 * 0x2d0 + 0x5e) * 0x2d0 + 4));
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc58,0);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x1294;
          goto code_r0x00011d49b310;
        }
        iVar9 = iRam000000011d49bba0 + iVar8;
        uVar4 = func_0x00011d496dc0(1,(int8)iVar3,0,*(xunknown1 *)(iVar9 + 0x139),&iStack_80);
        if (uVar4 != 0) {
          return (uint8)uVar4;
        }
        uVar4 = func_0x00011d496dc0(1,*piVar14,0,0,&iStack_50);
        if (uVar4 != 0) {
          return (uint8)uVar4;
        }
        puVar16 = *(uint2 **)(iVar1 + (int8)*piVar14 * 0x2d0 + 0x28);
        if (*(int4 *)(puVar16 + 0x14) == 5) {
          iStack_2c = 5;
code_r0x00011d49acc4:
          if (iVar7 != 0) {
            iVar6 = func_0x00011ca36adc(xVar15,0,iStack_50,&iStack_c8,1,0,&xStack_38);
            if (iVar6 != 0) goto code_r0x00011d49b5bc;
            goto code_r0x00011d49ab58;
          }
          iVar6 = func_0x00011ca36adc(xVar15,0,iStack_80,&iStack_c8,1,0,&xStack_38);
          if (iVar6 != 0) {
code_r0x00011d49b5bc:
            if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
               (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
              (*pcVar10)(xRam000000011d49bc78,0x1305,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1305,iVar6);
            }
            pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
            if (pcVar12 == (char *)0x0) {
              return 1;
            }
            if (*pcVar12 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc80,iVar6);
            iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
            if (iVar8 == 0) {
              return 1;
            }
            xVar15 = 0x1306;
            goto code_r0x00011d49b310;
          }
          iStack_c0 = iStack_c8;
          uVar13 = iStack_80 - iStack_50;
code_r0x00011d49b67c:
          uStack_f8 = uVar13 >> 1 & 0xffffffff;
          if (*(int8 *)(iVar11 + 0x10) != 0) goto code_r0x00011d49ab70;
code_r0x00011d49b688:
          iVar7 = func_0x00011dad4d00(iVar2,&iStack_c0);
        }
        else {
          xStack_34 = 0;
          xStack_38 = 0;
          xStack_18 = 0;
          uVar4 = *(uint4 *)(iVar9 + 300) & 0xff000;
          if (uVar4 == 0x1000) {
            xStack_30 = 3;
          }
          else if (uVar4 == 0x51000) {
            xStack_30 = 1;
          }
          else {
            if (uVar4 != 0) {
              if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
                 (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
                (*pcVar10)(xRam000000011d49bc68,0x12c2,xRam000000011d49bbc8,xRam000000011d49bbc0,0x12c2,
                           xRam000000011d49bbb8,*(xunknown4 *)(iVar9 + 300),(int8)*(int2 *)(iVar9 + 4));
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
              if ((pcVar12 != (char *)0x0) && (*pcVar12 == '\0')) {
                func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc70);
                iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
                if (iVar8 != 0) {
                  func_0x00011db383d0(iVar8,0x20,xRam000000011d49bbe8,xRam000000011d49bbe0,0x12c3);
                }
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,2);
              if (pcVar12 == (char *)0x0) {
                return 2;
              }
              if (*pcVar12 == '\0') {
                func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bbf0,
                                    *(xunknown4 *)(iRam000000011d49bba0 + uVar17 * 0x2d0 + 300));
                return 2;
              }
              return 2;
            }
            xStack_30 = 0;
          }
          xStack_8 = 0;
          xStack_c = 0;
          xStack_12 = 0;
          iVar1 = *(int8 *)(iRam000000011d49bba0 + (int8)*(int2 *)(iRam000000011d49bba0 + iVar8 + 0x5c) * 0x2d0 + 0x28
                           ) + (uint8)*(uint1 *)(iRam000000011d49bba0 + iVar8 + 0x139) * 0x10;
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
          uStack_28 = *(uint2 *)(iVar11 + 4) + 0x3f & 0x1ffc0;
          uStack_24 = (uint4)*puVar16;
          xStack_10 = 0;
          xStack_4 = 0;
          iStack_2c = *(int4 *)(puVar16 + 0x14);
          if (iStack_2c == 5) goto code_r0x00011d49acc4;
          iVar6 = func_0x00011ca36adc(xVar15,0,iStack_50,&iStack_c8,1,0,&xStack_38);
          if (iVar6 != 0) {
            if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
               (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
              (*pcVar10)(xRam000000011d49bc78,0x12e9,xRam000000011d49bbc8,xRam000000011d49bbc0,0x12e9,iVar6);
            }
            pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
            if (pcVar12 == (char *)0x0) {
              return 1;
            }
            if (*pcVar12 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc80,iVar6);
            iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
            if (iVar8 == 0) {
              return 1;
            }
            xVar15 = 0x12ea;
            goto code_r0x00011d49b310;
          }
          if (iVar7 == 0) {
            uVar13 = iStack_80 - iStack_50;
            iStack_c0 = iStack_c8 + uVar13;
            goto code_r0x00011d49b67c;
          }
code_r0x00011d49ab58:
          iStack_c0 = iStack_c8 + uStack_f8;
          if (*(int8 *)(iVar11 + 0x10) != 0) {
code_r0x00011d49ab70:
            if (*(int4 *)(puVar16 + 0x14) == 5) {
              if (iVar7 == 0) {
                iVar7 = func_0x00011ca36adc(xVar15,1,iStack_78,&iStack_c8,1,0,&xStack_38);
                if (iVar7 == 0) {
                  iStack_b8 = iStack_c8;
                  uStack_f0 = (uint8)(iStack_78 - iStack_48) >> 1 & 0xffffffff;
                  goto code_r0x00011d49b688;
                }
              }
              else {
                iVar7 = func_0x00011ca36adc(xVar15,1,iStack_48,&iStack_c8,1,0,&xStack_38);
                if (iVar7 == 0) goto code_r0x00011d49abd4;
              }
              if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
                 (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
                (*pcVar10)(xRam000000011d49bc88,0x133b,xRam000000011d49bbc8,xRam000000011d49bbc0,0x133b,iVar7);
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
              if (pcVar12 == (char *)0x0) {
                return 1;
              }
              if (*pcVar12 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc90,iVar7);
              iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
              if (iVar8 == 0) {
                return 1;
              }
              xVar15 = 0x133c;
code_r0x00011d49b310:
              func_0x00011db383d0(iVar8,0x20,xRam000000011d49bbe8,xRam000000011d49bbe0,xVar15);
              return 1;
            }
            if ((*(uint4 *)(iRam000000011d49bba0 + iVar8 + 300) & 0xf0) == 0x10) {
              uStack_1a = uStack_1a >> 1;
            }
            iVar6 = func_0x00011ca36adc(xVar15,1,iStack_48,&iStack_c8,1,0,&xStack_38);
            if (iVar6 != 0) {
              if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
                 (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
                (*pcVar10)(xRam000000011d49bc88,0x1320,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1320,iVar6);
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
              if (pcVar12 == (char *)0x0) {
                return 1;
              }
              if (*pcVar12 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc90,iVar6);
              iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
              if (iVar8 == 0) {
                return 1;
              }
              xVar15 = 0x1321;
              goto code_r0x00011d49b310;
            }
            if (iVar7 == 0) {
              iStack_b8 = (iStack_78 - iStack_48) + iStack_c8;
              uStack_f0 = (uint8)(iStack_78 - iStack_48) >> 1 & 0xffffffff;
              goto code_r0x00011d49b688;
            }
code_r0x00011d49abd4:
            iStack_b8 = iStack_c8 + uStack_f0;
          }
          iVar7 = func_0x00011dae71f0(iVar2,&iStack_c0);
        }
        if (iVar7 != 0) {
          if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d49bc28,0x1353,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1353,
                       xRam000000011d49bbb8,iVar7);
          }
          return 2;
        }
      }
      piVar14 = piVar14 + 1;
      iVar7 = 1;
    } while (uVar5 != 2);
code_r0x00011d49a5bc:
    if ((((*puRam000000011d49bba8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 3 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      iVar8 = iRam000000011d49bba0 + uVar17 * 0x2d0;
      (*pcVar10)(xRam000000011d49bc98,xRam000000011d49bbc0,0x135a,xRam000000011d49bbb8,(int8)*(int2 *)(iVar8 + 4),
                 *(xunknown1 *)(iVar8 + 0x139),*(xunknown1 *)(iVar8 + 0x138));
    }
    return 0;
  }
  iVar7 = *(int4 *)(iVar1 + (int8)(int4)iVar3 * 0x2d0);
  iVar6 = (int4)param_1;
  if (iVar7 == 1) {
    uVar13 = func_0x00011d496dc0(0,(int8)iVar3,0,*(xunknown1 *)(iVar8 + 0x139),&iStack_98);
    if ((int4)uVar13 != 0) {
      return uVar13 & 0xffffffff;
    }
    uVar5 = func_0x00011d496dc0(uVar13,*(xunknown2 *)(iVar8 + 0x52),0,0,&iStack_68);
    if (uVar5 != 0) {
      return (uint8)uVar5;
    }
    puVar16 = *(uint2 **)(iVar1 + (int8)*(int2 *)(iVar8 + 0x52) * 0x2d0 + 0x28);
    if (*(int4 *)(puVar16 + 0x14) == 5) {
      iStack_2c = 5;
code_r0x00011d49ae6c:
      iVar7 = func_0x00011ca36adc(xVar15,0,iStack_98,&iStack_c8,0,0,&xStack_38);
      if (iVar7 == 0) {
        iStack_b0 = iStack_c8;
        iVar7 = func_0x00011ca36adc(xVar15,1,iStack_90,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d49bc08,0x1259,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1259,iVar7);
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc10,iVar7);
          iVar8 = func_0x00011d418e50(iVar6,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x125a;
          goto code_r0x00011d49aa58;
        }
        iStack_a8 = iStack_c8;
        iVar7 = func_0x00011ca36adc(xVar15,2,iStack_88,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d49bc18,0x1260,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1260,iVar7);
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc20,iVar7);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x1261;
          goto code_r0x00011d49aa58;
        }
        iStack_a0 = iStack_c8;
code_r0x00011d49b4ec:
        iVar7 = func_0x00011dad45c0(iVar2,&iStack_b0);
        if (iVar7 != 0) {
          if ((*puRam000000011d49bba8 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar10 = (code *)func_0x00011ca368dc();
          if (pcVar10 == (code *)0x0) {
            return 2;
          }
          xVar15 = 0x1267;
          goto code_r0x00011d49ae44;
        }
        iVar3 = *(int2 *)(iRam000000011d49bba0 + uVar17 * 0x2d0 + 0x52);
        if (iVar3 == -1) goto code_r0x00011d49a548;
        iVar7 = *(int4 *)(iRam000000011d49bba0 + (int8)iVar3 * 0x2d0);
        goto code_r0x00011d49a638;
      }
      if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
         (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d49bbf8,0x1252,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1252,iVar7);
      }
      pcVar12 = (char *)func_0x00011d418e50(iVar6,1);
      if (pcVar12 == (char *)0x0) {
        return 1;
      }
      if (*pcVar12 != '\0') {
        return 1;
      }
      func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc00,iVar7);
      iVar8 = func_0x00011d418e50(iVar6,0);
      xVar15 = 0x1253;
    }
    else {
      xStack_34 = 0;
      xStack_38 = 0;
      xStack_18 = 0;
      uVar5 = *(uint4 *)(iVar8 + 0x128) & 0xff0fffff;
      if (uVar5 == 0x3214) {
code_r0x00011d49b118:
        xStack_30 = 3;
      }
      else {
        if (uVar5 < 0x3215) {
          if (uVar5 != 0x1224) {
            if (uVar5 < 0x1225) {
              if (uVar5 != 0x302) {
                if (uVar5 < 0x303) {
                  if ((uVar5 != 0x214) && (uVar5 != 0x224)) goto code_r0x00011d49af58;
                }
                else if (uVar5 != 0x334) {
                  if (uVar5 != 0x1214) goto code_r0x00011d49af58;
                  goto code_r0x00011d49b118;
                }
              }
              xStack_30 = 0;
              goto code_r0x00011d49a958;
            }
            if (uVar5 != 0x2214) {
              if (uVar5 < 0x2215) {
                if ((uVar5 != 0x1302) && (uVar5 != 0x1334)) goto code_r0x00011d49af58;
              }
              else if ((uVar5 != 0x2224) && (uVar5 != 0x2302)) goto code_r0x00011d49af58;
            }
          }
          goto code_r0x00011d49b118;
        }
        if (uVar5 == 0x12302) {
code_r0x00011d49b0f4:
          xStack_30 = 2;
        }
        else {
          if (uVar5 < 0x12303) {
            if (uVar5 != 0x3334) {
              if (0x3334 < uVar5) {
                if ((uVar5 != 0x12214) && (uVar5 != 0x12224)) goto code_r0x00011d49af58;
                goto code_r0x00011d49b0f4;
              }
              if ((uVar5 != 0x3224) && (uVar5 != 0x3302)) {
code_r0x00011d49af58:
                if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
                   (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
                  iVar8 = iRam000000011d49bba0 + uVar17 * 0x2d0;
                  (*pcVar10)(xRam000000011d49bbd0,0x1224,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1224,
                             xRam000000011d49bbb8,*(xunknown4 *)(iVar8 + 0x128),(int8)*(int2 *)(iVar8 + 4));
                }
                pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
                if ((pcVar12 != (char *)0x0) && (*pcVar12 == '\0')) {
                  func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bbd8);
                  iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
                  if (iVar8 != 0) {
                    func_0x00011db383d0(iVar8,0x20,xRam000000011d49bbe8,xRam000000011d49bbe0,0x1225);
                  }
                }
                pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,2);
                if (pcVar12 == (char *)0x0) {
                  return 2;
                }
                if (*pcVar12 == '\0') {
                  func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bbf0,
                                      *(xunknown4 *)(iRam000000011d49bba0 + uVar17 * 0x2d0 + 0x128));
                  return 2;
                }
                return 2;
              }
            }
            goto code_r0x00011d49b118;
          }
          if (uVar5 != 0x51224) {
            if (uVar5 < 0x51225) {
              if (uVar5 == 0x12334) goto code_r0x00011d49b0f4;
              if (uVar5 != 0x51214) goto code_r0x00011d49af58;
            }
            else if ((uVar5 != 0x51302) && (uVar5 != 0x51334)) goto code_r0x00011d49af58;
          }
          xStack_30 = 1;
        }
      }
code_r0x00011d49a958:
      xStack_8 = 0;
      xStack_c = 0;
      iVar8 = iRam000000011d49bba0 +
              ((uint8)*(uint1 *)(iRam000000011d49bba0 + uVar17 * 0x2d0 + 0x139) + uVar17 * 0x2d + 10) * 0x10;
      uStack_14 = *(uint2 *)(iVar8 + 0xc);
      xStack_12 = 0;
      uStack_1c = *(uint2 *)(iVar8 + 8);
      uStack_1a = *(uint2 *)(iVar8 + 10);
      uStack_28 = puVar16[2] + 0xf & 0x1fff0;
      uStack_24 = (uint4)*puVar16;
      xStack_10 = 0;
      xStack_4 = 0;
      iStack_2c = *(int4 *)(puVar16 + 0x14);
      if (iStack_2c == 5) goto code_r0x00011d49ae6c;
      iVar7 = func_0x00011ca36adc(xVar15,0,iStack_68,&iStack_c8,0,0,&xStack_38);
      if (iVar7 != 0) {
        if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d49bbf8,0x123b,xRam000000011d49bbc8,xRam000000011d49bbc0,0x123b,iVar7);
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
        if (pcVar12 == (char *)0x0) {
          return 1;
        }
        if (*pcVar12 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc00,iVar7);
        iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
        if (iVar8 == 0) {
          return 1;
        }
        xVar15 = 0x123c;
        goto code_r0x00011d49aa58;
      }
      iStack_b0 = (iStack_98 + iStack_c8) - iStack_68;
      iVar7 = func_0x00011ca36adc(xVar15,1,iStack_60,&iStack_c8,0,0,&xStack_38);
      if (iVar7 == 0) {
        iStack_a8 = (iStack_90 + iStack_c8) - iStack_60;
        iVar7 = func_0x00011ca36adc(xVar15,2,iStack_58,&iStack_c8,0,0,&xStack_38);
        if (iVar7 != 0) {
          if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d49bc18,0x1249,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1249,iVar7);
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc20,iVar7);
          iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
          if (iVar8 == 0) {
            return 1;
          }
          xVar15 = 0x124a;
          goto code_r0x00011d49aa58;
        }
        iStack_a0 = (iStack_88 + iStack_c8) - iStack_58;
        goto code_r0x00011d49b4ec;
      }
      if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
         (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d49bc08,0x1242,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1242,iVar7);
      }
      pcVar12 = (char *)func_0x00011d418e50(uVar17 & 0xffffffff,1);
      if (pcVar12 == (char *)0x0) {
        return 1;
      }
      if (*pcVar12 != '\0') {
        return 1;
      }
      func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc10,iVar7);
      iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
      xVar15 = 0x1243;
    }
  }
  else {
code_r0x00011d49a638:
    if (iVar7 != 0xb) goto code_r0x00011d49a548;
    iStack_98 = 0xfe00000;
    iStack_90 = 0xfef0000;
    iStack_2c = 5;
    iVar7 = func_0x00011ca36adc(xVar15,0,0xfe00000,&iStack_c8,0,0,&xStack_38);
    if (iVar7 == 0) {
      iStack_b0 = iStack_c8;
      iVar7 = func_0x00011ca36adc(xVar15,1,iStack_90,&iStack_c8,0,0,&xStack_38);
      if (iVar7 == 0) {
        iStack_a8 = iStack_c8;
        iStack_a0 = 0;
        iVar7 = func_0x00011dad45c0(iVar2,&iStack_b0);
        if (iVar7 != 0) {
          if ((*puRam000000011d49bba8 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar10 = (code *)func_0x00011ca368dc();
          if (pcVar10 == (code *)0x0) {
            return 2;
          }
          xVar15 = 0x1285;
code_r0x00011d49ae44:
          (*pcVar10)(xRam000000011d49bc28,xVar15,xRam000000011d49bbc8,xRam000000011d49bbc0,xVar15,xRam000000011d49bbb8
                     ,iVar7);
          return 2;
        }
        goto code_r0x00011d49a548;
      }
      if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
         (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d49bc40,0x127d,xRam000000011d49bbc8,xRam000000011d49bbc0,0x127d,iVar7);
      }
      pcVar12 = (char *)func_0x00011d418e50(iVar6,1);
      if (pcVar12 == (char *)0x0) {
        return 1;
      }
      if (*pcVar12 != '\0') {
        return 1;
      }
      func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc48,iVar7);
      iVar8 = func_0x00011d418e50(iVar6,0);
      xVar15 = 0x127e;
    }
    else {
      if ((((*puRam000000011d49bba8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49bbb0 >> 2 & 1) != 0)) &&
         (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d49bc30,0x1275,xRam000000011d49bbc8,xRam000000011d49bbc0,0x1275,iVar7);
      }
      pcVar12 = (char *)func_0x00011d418e50(iVar6,1);
      if (pcVar12 == (char *)0x0) {
        return 1;
      }
      if (*pcVar12 != '\0') {
        return 1;
      }
      func_0x00011db383d0(pcVar12,0x20,xRam000000011d49bc38,iVar7);
      iVar8 = func_0x00011d418e50(uVar17 & 0xffffffff,0);
      xVar15 = 0x1276;
    }
  }
  if (iVar8 == 0) {
    return 1;
  }
code_r0x00011d49aa58:
  func_0x00011db383d0(iVar8,0x20,xRam000000011d49bbe8,xRam000000011d49bbe0,xVar15);
  return 1;
}
