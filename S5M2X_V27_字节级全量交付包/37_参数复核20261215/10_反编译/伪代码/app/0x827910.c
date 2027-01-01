
void F_827910(void)

{
  code *UNRECOVERED_JUMPTABLE;
  xunknown2 *pxVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  int2 iVar6;
  int2 iVar7;
  int2 iVar8;
  int2 iVar9;
  int4 iVar10;
  int4 iVar11;
  int4 iVar12;
  int4 iVar13;
  uint8 uVar14;
  uint8 uVar15;
  char cVar16;
  int2 iVar17;
  xunknown2 xVar18;
  uint4 uVar19;
  uint4 uVar20;
  xunknown4 xVar21;
  int8 iVar22;
  int8 iVar23;
  int8 iVar24;
  int8 iVar25;
  int8 iVar26;
  uint8 uVar27;
  xunknown2 *pxVar28;
  int8 iVar29;
  xunknown8 xVar30;
  xunknown2 *pxVar31;
  int8 *piVar32;
  xunknown1 xVar33;
  xunknown2 xVar34;
  uint8 uVar35;
  int2 *piVar36;
  int8 iVar37;
  xunknown2 xVar38;
  int4 iVar39;
  xunknown8 *pxVar40;
  int4 iVar41;
  uint8 uVar42;
  int8 iVar43;
  int8 iVar44;
  int8 iVar45;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  uint8 uVar46;
  uint2 *puVar47;
  uint2 *puVar48;
  int8 *unaff_x23;
  uint8 uVar49;
  int8 unaff_x25;
  uint8 uVar50;
  uint2 *puVar51;
  int8 *piVar52;
  uint2 *puVar53;
  int8 in_stack_00000068;
  uint4 uStack0000000000000070;
  uint8 in_stack_00000080;
  xunknown8 xStack0000000000000088;
  uint2 *in_stack_00000090;
  uint2 *in_stack_00000098;
  
  *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc60;
  *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc68;
  *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc70;
  *(xunknown4 *)(unaff_x25 + 0x30) = 0x10006;
  iVar22 = *(int8 *)(unaff_x21 + 0xae8);
  if ((*(uint1 *)(unaff_x19 + 0x1ce) & 0xf7) == 7) {
    *(xunknown2 *)(unaff_x25 + 0x2a) = *(xunknown2 *)(iVar22 + 0x17b2a);
    *(char *)(unaff_x25 + 0x2c) = (char)*(xunknown2 *)(iVar22 + 0x17b2c);
    *(xunknown2 *)(unaff_x25 + 0x2e) = *(xunknown2 *)(iVar22 + 0x17b2e);
  }
  else {
    *(xunknown2 *)(unaff_x25 + 0x2a) = *(xunknown2 *)(iVar22 + 0x17b22);
    *(char *)(unaff_x25 + 0x2c) = (char)*(xunknown2 *)(iVar22 + 0x17b24);
    *(xunknown2 *)(unaff_x25 + 0x2e) = *(xunknown2 *)(iVar22 + 0x17b26);
  }
  if (((unaff_x23 != (int8 *)0x0) && (unaff_x23 != (int8 *)*unaff_x23)) && (*(int4 *)((int8)unaff_x23 + 0x1c) != 0)) {
    xVar21 = func_0x00011ca37a4c(0xb);
    piVar52 = piRam000000011d25dcf0;
    *(int4 *)((int8)unaff_x23 + 0x1c) = *(int4 *)((int8)unaff_x23 + 0x1c) + 1;
    piVar32 = (int8 *)*piVar52;
    if (piVar32 != piVar52 && unaff_x23 != piVar32) {
      piVar52 = (int8 *)*piVar32;
      while( true ) {
        pxVar40 = (xunknown8 *)piVar32[1];
        piVar52[1] = (int8)pxVar40;
        *pxVar40 = piVar52;
        *piVar32 = (int8)piVar32;
        piVar32[1] = (int8)piVar32;
        if ((*(int4 *)((int8)piVar32 + 0x1c) != 0) &&
           (iVar39 = *(int4 *)((int8)piVar32 + 0x1c) + -1, *(int4 *)((int8)piVar32 + 0x1c) = iVar39, iVar39 == 0)) {
          func_0x00011d2533a0();
        }
        piVar32 = piRam000000011d25dcf0;
        *(int4 *)(piRam000000011d25dcf0 + 2) = (int4)piRam000000011d25dcf0[2] + -1;
        if (unaff_x23 == piVar52 || piVar52 == piVar32) break;
        piVar32 = piVar52;
        piVar52 = (int8 *)*piVar52;
      }
    }
    func_0x00011ca36c9c(0xb,xVar21);
  }
  *(int8 **)(unaff_x25 + 0x38) = unaff_x23;
  if (*(int4 *)(unaff_x19 + 0xa74) == 6) {
    if (*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc7e0) == 0) goto code_r0x00011d25a278;
code_r0x00011d25abf8:
    *(xunknown2 *)(unaff_x25 + 0x40) = 0x4d;
    *(xunknown2 *)(unaff_x25 + 0x42) = 0x96;
    *(xunknown2 *)(unaff_x25 + 0x44) = 0x1d;
    *(xunknown2 *)(unaff_x25 + 0x46) = 0x1d5;
    *(xunknown2 *)(unaff_x25 + 0x48) = 0x1ab;
    *(xunknown2 *)(unaff_x25 + 0x4a) = 0x80;
    *(xunknown2 *)(unaff_x25 + 0x4c) = 0x80;
    *(xunknown2 *)(unaff_x25 + 0x4e) = 0x195;
    *(xunknown2 *)(unaff_x25 + 0x50) = 0x1eb;
    func_0x00011ca3625c(unaff_x25 + 0x52,0,0x20);
    func_0x00011ca3625c(unaff_x25 + 0x72,0,0x14);
    pxVar31 = (xunknown2 *)(unaff_x25 + 0x4be);
    do {
      pxVar28 = pxVar31 + -0x21c;
      do {
        pxVar1 = pxVar28 + 0x2d;
        do {
          *pxVar28 = 0x400;
          pxVar28[1] = 0;
          pxVar28[2] = 0;
          pxVar28[3] = 0;
          pxVar28[4] = 0x400;
          pxVar28[5] = 0;
          pxVar28[6] = 0;
          pxVar28[7] = 0;
          pxVar28[8] = 0x400;
          pxVar28 = pxVar28 + 9;
        } while (pxVar1 != pxVar28);
      } while (pxVar31 != pxVar1);
      pxVar31 = pxVar31 + 0x21c;
    } while ((xunknown2 *)(unaff_x25 + 0xd2e) != pxVar31);
    pxVar31 = (xunknown2 *)(unaff_x25 + 0x8f6);
    do {
      *pxVar31 = 0xfff;
      pxVar31[4] = 0x3fff;
      pxVar31[8] = 0;
      pxVar31[0xc] = 0;
      pxVar31 = pxVar31 + 1;
    } while ((xunknown2 *)(unaff_x25 + 0x8fe) != pxVar31);
    *(xunknown2 *)(unaff_x25 + 0x916) = 0;
    *(xunknown2 *)(unaff_x25 + 0x918) = 0;
    *(xunknown2 *)(unaff_x25 + 0x91a) = 0;
  }
  else {
    if (*(int4 *)(unaff_x19 + 0xa74) == 7) goto code_r0x00011d25abf8;
code_r0x00011d25a278:
    if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) >> 1 & 1) == 0) {
      iVar23 = (uint8)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424;
      puVar47 = (uint2 *)(iVar23 + 0x3ec + iRam000000011d25daf8);
      puVar48 = (uint2 *)(iVar23 + 0x3f6 + iRam000000011d25daf8);
      iVar22 = iVar23 + 0x32 + iRam000000011d25daf8;
      iVar37 = iVar23 + 100 + iRam000000011d25daf8;
      iVar29 = iVar23 + 0x44 + iRam000000011d25daf8;
      iVar43 = iVar23 + 0x314 + iRam000000011d25daf8;
      iVar44 = iVar23 + 0x8c + iRam000000011d25daf8;
      iVar45 = iVar23 + 0x164 + iRam000000011d25daf8;
      iVar23 = iVar23 + 0x23c + iRam000000011d25daf8;
    }
    else {
      puVar48 = (uint2 *)(iRam000000011d25da00 + 0xe2);
      puVar47 = (uint2 *)(iRam000000011d25da00 + 0xd8);
      iVar22 = iRam000000011d25da30;
      iVar37 = iRam000000011d25da20;
      iVar29 = iRam000000011d25da28;
      iVar43 = iRam000000011d25da00;
      iVar44 = iRam000000011d25da18;
      iVar45 = iRam000000011d25da10;
      iVar23 = iRam000000011d25da08;
    }
    iVar26 = iVar22 + 0x12;
    iVar25 = unaff_x25;
    do {
      iVar24 = 0;
      do {
        *(xunknown2 *)(iVar25 + iVar24 + 0x40) = *(xunknown2 *)(iVar22 + iVar24);
        iVar24 = iVar24 + 2;
      } while (iVar24 != 6);
      iVar22 = iVar22 + 6;
      iVar25 = iVar25 + 6;
    } while (iVar26 != iVar22);
    iVar22 = iVar29 + 0x20;
    iVar26 = unaff_x25;
    do {
      iVar25 = 0;
      do {
        *(xunknown2 *)(iVar26 + iVar25 + 0x52) = *(xunknown2 *)(iVar29 + iVar25);
        iVar25 = iVar25 + 2;
      } while (iVar25 != 8);
      iVar29 = iVar29 + 8;
      iVar26 = iVar26 + 8;
    } while (iVar22 != iVar29);
    iVar22 = iVar37 + 0x28;
    iVar29 = unaff_x25;
    do {
      iVar26 = 0;
      do {
        *(char *)(iVar29 + iVar26 + 0x72) = (char)*(xunknown2 *)(iVar37 + iVar26 * 2);
        iVar26 = iVar26 + 1;
      } while (iVar26 != 5);
      iVar37 = iVar37 + 10;
      iVar29 = iVar29 + 5;
    } while (iVar22 != iVar37);
    pxVar31 = (xunknown2 *)(unaff_x25 + 0x98);
    iVar22 = 0;
    do {
      pxVar28 = pxVar31 + -9;
      iVar29 = iVar22;
      do {
        pxVar1 = pxVar28 + 3;
        iVar37 = iVar29;
        do {
          xVar18 = (xunknown2)
                   ((int8)((int8)*(int2 *)(iVar45 + iVar37) * (uint8)in_stack_00000080._4_4_ +
                           (int8)*(int2 *)(iVar44 + iVar37) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >> 0x1f);
          *pxVar28 = xVar18;
          xVar34 = (xunknown2)
                   ((int8)((int8)*(int2 *)(iVar43 + iVar37) * (uint8)in_stack_00000080._4_4_ +
                           (int8)*(int2 *)(iVar23 + iVar37) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >> 0x1f);
          pxVar28[0x21c] = xVar34;
          pxVar28[9] = xVar18;
          pxVar28[0x12] = xVar18;
          pxVar28[0x1b] = xVar18;
          pxVar28[0x24] = xVar18;
          pxVar28[0x225] = xVar34;
          pxVar28[0x22e] = xVar34;
          pxVar28[0x237] = xVar34;
          pxVar28[0x240] = xVar34;
          pxVar28 = pxVar28 + 1;
          iVar37 = iVar37 + 2;
        } while (pxVar1 != pxVar28);
        iVar29 = iVar29 + 6;
      } while (pxVar31 != pxVar1);
      pxVar31 = pxVar31 + 0x2d;
      iVar22 = iVar22 + 0x12;
    } while ((xunknown2 *)(unaff_x25 + 0x4d0) != pxVar31);
    pxVar31 = (xunknown2 *)(unaff_x25 + 0x8f6);
    iVar22 = 0;
    do {
      *pxVar31 = 0xfff;
      pxVar31[4] = 0x3fff;
      pxVar31[8] = *(xunknown2 *)((int8)puVar47 + iVar22);
      pxVar31 = pxVar31 + 1;
      iVar22 = iVar22 + 2;
    } while (iVar22 != 8);
    *(uint2 *)(unaff_x25 + 0x916) = *puVar48;
    *(uint2 *)(unaff_x25 + 0x918) = puVar48[1];
    *(uint2 *)(unaff_x25 + 0x91a) = puVar48[2];
    if ((uint4)*puVar47 == (uint4)puVar47[1]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      xVar18 = 0;
    }
    else {
      uVar2 = *puVar48;
      uVar35 = (uint8)uVar2;
      if (uVar2 == 0) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar19 = (uint4)puVar47[1] - (uint4)*puVar47;
        uVar42 = -(uint8)(uVar19 >> 0x1f);
        uVar27 = uVar42 & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        if ((int8)uVar42 < 0) {
          iVar39 = 0;
          if (uVar35 != 0) {
            iVar39 = (int4)((int8)(uVar27 - (int8)(((int4)(uVar2 + 1) >> 1) + -1)) / (int8)uVar35);
          }
        }
        else {
          iVar39 = 0;
          if (uVar35 != 0) {
            iVar39 = (int4)(((uVar2 >> 1) + uVar27) / uVar35);
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar39 != 0x7fffffff) {
          func_0x00011d3c1460(iVar39 < 0x7fc01);
          xVar18 = 0xfe00;
          if (-0x80000 < iVar39) {
            if (0x7fc00 < iVar39) {
              iVar39 = 0x7fc00;
            }
            xVar18 = (xunknown2)(((uint8)(iVar39 + 0x200) << 0x26) >> 0x30);
          }
          goto code_r0x00011d25a530;
        }
      }
      func_0x00011d3c1460(1);
      xVar18 = 0x1ff;
    }
code_r0x00011d25a530:
    *(xunknown2 *)(unaff_x25 + 0x90e) = xVar18;
    iVar22 = 2;
    do {
      uVar19 = (uint4)*(uint2 *)((int8)puVar47 + iVar22 + 2);
      if (*(uint2 *)((int8)puVar47 + iVar22) == uVar19) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        xVar18 = 0;
      }
      else {
        uVar20 = (uint4)*(uint2 *)((int8)puVar48 + iVar22 + -2);
        if (uVar20 == *(uint2 *)((int8)puVar48 + iVar22)) {
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
        }
        else {
          uVar19 = uVar19 - *(uint2 *)((int8)puVar47 + iVar22);
          iVar39 = *(uint2 *)((int8)puVar48 + iVar22) - uVar20;
          if (iVar39 < 1) {
            uVar35 = -(uint8)(-uVar19 >> 0x1f);
            uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
            iVar29 = (int8)-iVar39;
            if ((int8)uVar35 < 0) {
              iVar41 = 0;
              if (iVar29 != 0) {
                iVar41 = (int4)((int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar29);
              }
            }
            else {
              iVar41 = 0;
              if (iVar29 != 0) {
                iVar41 = (int4)((int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar29);
              }
            }
          }
          else {
            uVar35 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
            uVar42 = (uint8)iVar39;
            if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
              iVar41 = 0;
              if (uVar42 != 0) {
                iVar41 = (int4)((int8)(uVar35 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar42);
              }
            }
            else {
              iVar41 = 0;
              if (uVar42 != 0) {
                iVar41 = (int4)((uVar35 + (int8)(iVar39 >> 1)) / uVar42);
              }
            }
          }
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
          if (iVar41 != 0x7fffffff) {
            func_0x00011d3c1460(iVar41 < 0x7fc01);
            xVar18 = 0xfe00;
            if (-0x80000 < iVar41) {
              if (0x7fc00 < iVar41) {
                iVar41 = 0x7fc00;
              }
              xVar18 = (xunknown2)(((uint8)(iVar41 + 0x200) << 0x26) >> 0x30);
            }
            goto code_r0x00011d25a600;
          }
        }
        func_0x00011d3c1460(1);
        xVar18 = 0x1ff;
      }
code_r0x00011d25a600:
      *(xunknown2 *)(unaff_x25 + iVar22 + 0x90e) = xVar18;
      iVar22 = iVar22 + 2;
    } while (iVar22 != 8);
  }
  *(xunknown2 *)(unaff_x25 + 0x91c) = 0;
  *(xunknown2 *)(unaff_x25 + 0x91e) = 0;
  *(xunknown2 *)(unaff_x25 + 0x920) = 0;
  *(xunknown2 *)(unaff_x25 + 0x922) = 0;
  *(xunknown2 *)(unaff_x25 + 0x924) = 0;
  *(xunknown2 *)(unaff_x25 + 0x926) = 0;
  *(xunknown2 *)(unaff_x25 + 0x928) = 0;
  *(xunknown2 *)(unaff_x25 + 0x92a) = 0;
  *(xunknown2 *)(unaff_x25 + 0x92c) = 0x202;
  *(xunknown1 *)(unaff_x25 + 0x92e) = 0;
  *(xunknown2 *)(unaff_x25 + 0x930) = 0;
  *(xunknown2 *)(unaff_x25 + 0x932) = 0;
  *(xunknown2 *)(unaff_x25 + 0x934) = 0;
  *(xunknown2 *)(unaff_x25 + 0x936) = 0;
  *(xunknown2 *)(unaff_x25 + 0x938) = 0;
  *(xunknown1 *)(unaff_x25 + 0x93a) = 0;
  xVar18 = 0;
  if (*(char *)(unaff_x19 + 0x2c) == '\x01' || *(char *)(unaff_x19 + 0x2c) == '\x12') {
    xVar18 = *(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17d10);
  }
  *(xunknown2 *)(unaff_x25 + 0x93c) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x93e) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x940) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x942) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x94a) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x950) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x94c) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x952) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x94e) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x954) = 0x3fff;
  *(xunknown4 *)(unaff_x25 + 0x944) = 0x964d0101;
  *(xunknown1 *)(unaff_x25 + 0x948) = 0x1d;
  func_0x00011ca370a4(unaff_x25 + 0x956,unaff_x19 + 0x26c,0x800);
  *(xunknown4 *)(unaff_x25 + 0x1158) = *(xunknown4 *)(unaff_x19 + 0xa6c);
  *(int8 *)(unaff_x20 + 0x48) = unaff_x25 + 0x956;
  *(xunknown1 *)(unaff_x25 + 0x115c) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1160) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1162) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1164) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1168) = 0;
  *(xunknown2 *)(unaff_x25 + 0x116a) = 0;
  *(xunknown2 *)(unaff_x25 + 0x116c) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1170) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x1172) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x1174) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x1176) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x1178) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x117a) = 0x3fff;
  *(xunknown2 *)(unaff_x25 + 0x115e) = 0x200;
  *(xunknown2 *)(unaff_x25 + 0x1166) = 0x200;
  *(xunknown2 *)(unaff_x25 + 0x116e) = 0x200;
  func_0x00011d2536f0();
  if (*(char *)(unaff_x19 + 0x18) == '\0') {
    if ((*(uint1 *)(unaff_x19 + 0x1ce) & 0xf7) == 7) {
      *(xunknown4 *)(unaff_x25 + 0x13e0) = 2;
      *(xunknown4 *)(unaff_x25 + 0x14cc) = 0;
      *(xunknown2 *)(unaff_x25 + 0x14dc) = 0x3ff;
      *(xunknown2 *)(unaff_x25 + 0x1548) = 0x3ff;
      *(xunknown2 *)(unaff_x25 + 0x1512) = 0x3ff;
      *(xunknown1 *)(unaff_x25 + 0x1510) = 0x80;
      *(xunknown1 *)(unaff_x25 + 0x157c) = 0x80;
      *(xunknown1 *)(unaff_x25 + 0x1546) = 0x80;
      *(xunknown4 *)(unaff_x25 + 0x13e4) = 0x80;
    }
    else {
      *(xunknown4 *)(unaff_x25 + 0x13e0) = 0;
      *(xunknown4 *)(unaff_x25 + 0x14cc) = 0;
      *(xunknown2 *)(unaff_x25 + 0x14dc) = 0x3ff;
      *(xunknown2 *)(unaff_x25 + 0x1548) = 0x3ff;
      *(xunknown2 *)(unaff_x25 + 0x1512) = 0x3ff;
      *(xunknown1 *)(unaff_x25 + 0x1510) = 0x80;
      *(xunknown1 *)(unaff_x25 + 0x157c) = 0x80;
      *(xunknown1 *)(unaff_x25 + 0x1546) = 0x80;
      *(xunknown4 *)(unaff_x25 + 0x13e4) = 0;
    }
  }
  else {
    *(xunknown4 *)(unaff_x25 + 0x13e0) = 2;
    *(xunknown4 *)(unaff_x25 + 0x14cc) = 2;
    func_0x00011ceecb40(*(xunknown2 *)(unaff_x19 + 0x1a),*(xunknown2 *)(unaff_x19 + 0x1c),unaff_x25 + 0x14cc);
    *(xunknown4 *)(unaff_x25 + 0x13e4) = 0;
  }
  *(xunknown2 *)(unaff_x25 + 0x13f0) = 0;
  *(xunknown4 *)(unaff_x25 + 0x13e8) = 0;
  *(xunknown4 *)(unaff_x25 + 0x13ec) = 0;
  pxVar31 = (xunknown2 *)(unaff_x25 + 0x13f2);
  do {
    pxVar28 = pxVar31 + 1;
    *pxVar31 = 0;
    pxVar31 = pxVar28;
  } while (pxVar28 != (xunknown2 *)(unaff_x25 + 0x1434));
  *(xunknown4 *)(unaff_x25 + 0x1434) = 0;
  *(xunknown4 *)(unaff_x25 + 0x1438) = 0;
  *(xunknown2 *)(unaff_x25 + 0x143c) = 0;
  pxVar31 = (xunknown2 *)(unaff_x25 + 0x143e);
  do {
    pxVar28 = pxVar31 + 1;
    *pxVar31 = 0;
    pxVar31 = pxVar28;
  } while ((xunknown2 *)(unaff_x25 + 0x1480) != pxVar28);
  *(xunknown4 *)(unaff_x25 + 0x1480) = 0;
  *(xunknown4 *)(unaff_x25 + 0x1484) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1488) = 0;
  pxVar31 = (xunknown2 *)(unaff_x25 + 0x148a);
  do {
    pxVar28 = pxVar31 + 1;
    *pxVar31 = 0;
    pxVar31 = pxVar28;
  } while ((xunknown2 *)(unaff_x25 + 0x14cc) != pxVar28);
  iVar22 = *(int8 *)(unaff_x21 + 0xae8);
  *(uint4 *)(unaff_x25 + 0x14d0) = (uint4)*(uint2 *)(iVar22 + 0x17c20);
  *(xunknown4 *)(unaff_x25 + 0x14d4) = 1;
  *(uint4 *)(unaff_x25 + 0x14d8) = (uint4)*(uint2 *)(iVar22 + 0x17c22);
  *(char *)(unaff_x25 + 0x1580) = (char)*(xunknown2 *)(iVar22 + 0x17c24);
  *(char *)(unaff_x25 + 0x1581) = (char)*(xunknown2 *)(iVar22 + 0x17c26);
  *(char *)(unaff_x25 + 0x1582) = (char)*(xunknown2 *)(iVar22 + 0x17c28);
  *(char *)(unaff_x25 + 0x1583) = (char)*(xunknown2 *)(iVar22 + 0x17c2a);
  *(uint4 *)(unaff_x25 + 0x1584) = (uint4)*(uint2 *)(iVar22 + 0x17c2c);
  *(xunknown4 *)(unaff_x25 + 0x1588) = 0x3ff03ff;
  *(xunknown2 *)(unaff_x25 + 0x158c) = 0x3ff;
  iVar17 = 0;
  piVar36 = (int2 *)(unaff_x25 + 0x14de);
  do {
    *piVar36 = iVar17;
    iVar17 = iVar17 + 0x20;
    piVar36 = piVar36 + 1;
  } while (iVar17 != 800);
  iVar17 = 0;
  piVar36 = (int2 *)(unaff_x25 + 0x1514);
  do {
    *piVar36 = iVar17;
    iVar17 = iVar17 + 0x20;
    piVar36 = piVar36 + 1;
  } while (iVar17 != 800);
  iVar17 = 0;
  piVar36 = (int2 *)(unaff_x25 + 0x154a);
  do {
    *piVar36 = iVar17;
    iVar17 = iVar17 + 0x20;
    piVar36 = piVar36 + 1;
  } while (iVar17 != 800);
  if (*(int4 *)(unaff_x19 + 0xa74) == 6) {
    if (*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc7e0) == 0) goto code_r0x00011d25a8e0;
code_r0x00011d25abb4:
    *(xunknown1 *)(unaff_x25 + 0x1590) = 0;
    *(xunknown2 *)(unaff_x25 + 0x1592) = 0x200;
    *(xunknown2 *)(unaff_x25 + 0x1594) = 0;
    *(xunknown2 *)(unaff_x25 + 0x1596) = 0;
    *(xunknown2 *)(unaff_x25 + 0x1598) = 0;
    *(xunknown2 *)(unaff_x25 + 0x159a) = 0x200;
    *(xunknown2 *)(unaff_x25 + 0x159c) = 0;
    *(xunknown2 *)(unaff_x25 + 0x159e) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15a0) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15a2) = 0x200;
    xVar18 = 0x3fff;
  }
  else {
    if (*(int4 *)(unaff_x19 + 0xa74) == 7) goto code_r0x00011d25abb4;
code_r0x00011d25a8e0:
    if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) >> 2 & 1) == 0) {
      xVar33 = *(xunknown1 *)(iRam000000011d25daf8 + (int8)(int4)(uint4)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424 + 0x3fe)
      ;
      iVar29 = (uint8)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424;
      iVar22 = iVar29 + 0x400 + iRam000000011d25daf8;
      iVar29 = iVar29 + 0x412 + iRam000000011d25daf8;
    }
    else {
      xVar33 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc542);
      iVar29 = iRam000000011d25da38;
      iVar22 = iRam000000011d25da40;
    }
    *(xunknown1 *)(unaff_x25 + 0x1590) = xVar33;
    iVar37 = 0;
    do {
      iVar43 = iVar37 + 6;
      pxVar31 = (xunknown2 *)(unaff_x25 + 0x1592 + iVar37);
      do {
        *pxVar31 = (int2)((int8)((int8)*(int2 *)(iVar29 + iVar37) * (uint8)in_stack_00000080._4_4_ +
                                 (int8)*(int2 *)(iVar22 + iVar37) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >>
                         0x1f);
        iVar37 = iVar37 + 2;
        pxVar31 = pxVar31 + 1;
      } while (iVar37 != iVar43);
    } while (iVar37 != 0x12);
    xVar18 = 0x3ff;
  }
  *(xunknown2 *)(unaff_x25 + 0x15a4) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x15a6) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x15a8) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x15aa) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x15ac) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x15ae) = xVar18;
  cVar16 = func_0x00011d3c8080(*(xunknown1 *)(unaff_x19 + 8));
  if (cVar16 == '\0') {
    if (*(char *)(unaff_x19 + 0xa73) == '\0') {
      pxVar31 = pxRam000000011d25da48;
    }
    else {
      cVar16 = *(char *)(unaff_x19 + 0x1e);
      if (*(char *)(unaff_x19 + 10) == '\0') {
        if (cVar16 == '\0') {
          pxVar31 = pxRam000000011d25da60;
        }
        else if (cVar16 == '\x01') {
          pxVar31 = pxRam000000011d25da68;
        }
        else {
          func_0x00011d3c1460(cVar16 == '\x02',cVar16,xRam000000011d25dd08,0xd8b);
          pxVar31 = pxRam000000011d25da70;
        }
      }
      else if (cVar16 == '\x01') {
        pxVar31 = pxRam000000011d25da50;
      }
      else {
        func_0x00011d3c1460(cVar16 == '\0',cVar16,xRam000000011d25dd08,0xd7c);
        pxVar31 = pxRam000000011d25da58;
      }
    }
    *(xunknown2 *)(unaff_x25 + 0x15b0) = *pxVar31;
    *(xunknown2 *)(unaff_x25 + 0x15b2) = pxVar31[1];
    *(xunknown2 *)(unaff_x25 + 0x15b4) = pxVar31[2];
    iVar17 = pxVar31[4];
    iVar6 = pxVar31[5];
    iVar7 = pxVar31[6];
    iVar8 = pxVar31[7];
    iVar9 = pxVar31[8];
    if (*(uint1 *)(unaff_x19 + 0x12) < 0x15) {
      UNRECOVERED_JUMPTABLE =
           (code *)((int8)*(int2 *)(iRam000000011d25dd10 + (uint8)*(uint1 *)(unaff_x19 + 0x12) * 2) * 4 + 0x11d25bee8)
      ;
                    /* WARNING: Could not recover jumptable at 0x00011d25bee4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE,0x11d25bee8,*(int8 *)(unaff_x21 + 0xae8) + 0x16000);
      return;
    }
    iVar39 = 0x80;
    if (*(uint1 *)(unaff_x19 + 0xe) < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d25be0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d25dd18 + (uint8)*(uint1 *)(unaff_x19 + 0xe) * 2) * 4 + 0x11d25be10))();
      return;
    }
    cVar16 = *(char *)(unaff_x19 + 0x2c);
    if (cVar16 == '\x01') {
      iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0c);
    }
    else if (cVar16 == '\0') {
      cVar16 = *(char *)(unaff_x19 + 0x13);
      if (cVar16 == '\x01') {
        iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b00);
      }
      else if (cVar16 == '\0') {
        iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17afe);
      }
      else if (cVar16 == '\x03') {
        iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b04);
      }
      else if (cVar16 == '\x04') {
        iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b06);
      }
      else {
        iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b02);
      }
    }
    else if (cVar16 == '\x02') {
      iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b08);
    }
    else if (cVar16 == '\x11') {
      iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0a);
    }
    if ((*(char *)(unaff_x19 + 0x2a) == '4' || *(char *)(unaff_x19 + 0x2a) == 'I') &&
       (*(char *)(unaff_x19 + 0xa72) == '\b')) {
      iVar39 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0e);
    }
    *(int2 *)(unaff_x25 + 0x15b6) = (int2)(iVar39 * (int2)pxVar31[3] >> 7);
    *(int2 *)(unaff_x25 + 0x15b8) = (int2)(iVar39 * iVar17 >> 7);
    *(int2 *)(unaff_x25 + 0x15ba) = (int2)(iVar39 * iVar6 >> 7);
    *(int2 *)(unaff_x25 + 0x15bc) = (int2)(iVar39 * iVar7 >> 7);
    *(int2 *)(unaff_x25 + 0x15be) = (int2)(iVar39 * iVar8 >> 7);
    *(int2 *)(unaff_x25 + 0x15c0) = (int2)(iVar39 * iVar9 >> 7);
  }
  else {
    uVar19 = *(uint1 *)(unaff_x19 + 0x11) - 1 & 0xff;
    if (uVar19 < 4) {
      pxVar31 = *(xunknown2 **)(iRam000000011d25dd00 + (uint8)uVar19 * 8);
    }
    else {
      pxVar31 = pxRam000000011d25da48;
    }
    *(xunknown2 *)(unaff_x25 + 0x15b0) = *pxVar31;
    *(xunknown2 *)(unaff_x25 + 0x15b2) = pxVar31[1];
    *(xunknown2 *)(unaff_x25 + 0x15b4) = pxVar31[2];
    *(xunknown2 *)(unaff_x25 + 0x15b6) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15b8) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15ba) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15bc) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15be) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15c0) = 0;
  }
  *(xunknown1 *)(unaff_x25 + 0x15c2) = 0;
  iVar22 = *(int8 *)(unaff_x21 + 0xae8);
  *(char *)(unaff_x25 + 0x15c3) = (char)*(xunknown2 *)(iVar22 + 0x144ac);
  if (((*(uint2 *)(iVar22 + 0xc140) & 8) == 0 && *(int8 *)(unaff_x19 + 0xad8) != 0) &&
     (*(int8 *)(*(int8 *)(unaff_x19 + 0xad8) + 0x20) != 0)) {
    *(xunknown1 *)(unaff_x25 + 0x15c4) = 1;
code_r0x00011d25ad40:
    if (*(char *)(unaff_x19 + 0xa73) == '\0') {
code_r0x00011d25bb0c:
      xVar18 = 0x3ff;
      xVar34 = 0x100;
      xVar38 = 0;
      goto code_r0x00011d25b7a8;
    }
    if (*(char *)(unaff_x19 + 0x1e) == '\x01') {
code_r0x00011d25b79c:
      xVar18 = 0x3ac;
      xVar34 = 0xdc;
      xVar38 = 0x40;
      goto code_r0x00011d25b7a8;
    }
    if (*(char *)(unaff_x19 + 0x1e) != '\x02') goto code_r0x00011d25bb0c;
    *(xunknown2 *)(unaff_x25 + 0x15c6) = 0x40;
    *(xunknown2 *)(unaff_x25 + 0x15c8) = 0xf0;
    *(xunknown2 *)(unaff_x25 + 0x15ca) = 0x3ff;
    if (*(char *)(unaff_x19 + 0xa73) != '\0') goto code_r0x00011d25ad7c;
code_r0x00011d25b7bc:
    *(xunknown2 *)(unaff_x25 + 0x15cc) = 0;
    cVar16 = *(char *)(unaff_x20 + 0xc);
  }
  else {
    *(xunknown1 *)(unaff_x25 + 0x15c4) = 1;
    if (*(char *)(unaff_x19 + 9) == '\0') {
      if (*(char *)(unaff_x19 + 10) == '\0') goto code_r0x00011d25ad40;
      cVar16 = *(char *)(unaff_x19 + 0x1e);
      if (cVar16 != '\0') {
        if (cVar16 != '\x01') {
          func_0x00011d3c1460(0,cVar16,xRam000000011d25dd08,0xec5);
        }
        goto code_r0x00011d25b79c;
      }
      goto code_r0x00011d25bb0c;
    }
    if ((*(char *)(unaff_x19 + 0xa73) == '\0') || (*(char *)(unaff_x19 + 0x1e) != '\x01')) {
      iVar17 = *(int2 *)(unaff_x19 + 0x1da);
      if (iVar17 < 0x100) {
        if (iVar17 < 0xab) {
          xVar18 = 899;
          if (0x54 < iVar17) {
            xVar18 = 0x36a;
          }
          xVar34 = 0x100;
          xVar38 = 0;
        }
        else {
          xVar18 = 0x352;
          xVar34 = 0x100;
          xVar38 = 0;
        }
      }
      else {
        xVar18 = 0x339;
        xVar34 = 0x100;
        xVar38 = 0;
      }
    }
    else {
      iVar17 = *(int2 *)(unaff_x19 + 0x1da);
      if (iVar17 < 0x100) {
        if (iVar17 < 0xab) {
          xVar18 = 0x342;
          if (0x54 < iVar17) {
            xVar18 = 0x32c;
          }
          xVar34 = 0xdc;
          xVar38 = 0x40;
        }
        else {
          xVar18 = 0x318;
          xVar34 = 0xdc;
          xVar38 = 0x40;
        }
      }
      else {
        xVar18 = 0x302;
        xVar34 = 0xdc;
        xVar38 = 0x40;
      }
    }
code_r0x00011d25b7a8:
    *(xunknown2 *)(unaff_x25 + 0x15c6) = xVar38;
    *(xunknown2 *)(unaff_x25 + 0x15c8) = xVar34;
    *(xunknown2 *)(unaff_x25 + 0x15ca) = xVar18;
    if (*(char *)(unaff_x19 + 0xa73) == '\0') goto code_r0x00011d25b7bc;
code_r0x00011d25ad7c:
    iVar17 = func_0x00011d3cac40(*(xunknown1 *)(unaff_x19 + 0x16));
    if (iVar17 == 0) goto code_r0x00011d25b7bc;
    uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x15ca) - (uint4)*(uint2 *)(unaff_x25 + 0x15c6) & 0xffff;
    xVar18 = 0;
    if (uVar19 != 0) {
      xVar18 = (xunknown2)
               ((int4)((uVar19 - 1) + (uint4)*(uint2 *)(unaff_x25 + 0x15c8) * (uVar19 - (int4)iVar17)) / (int4)uVar19)
      ;
    }
    *(xunknown2 *)(unaff_x25 + 0x15c8) = xVar18;
    *(uint2 *)(unaff_x25 + 0x15c6) = *(uint2 *)(unaff_x25 + 0x15c6) + iVar17;
    *(xunknown2 *)(unaff_x25 + 0x15cc) = 0;
    cVar16 = *(char *)(unaff_x20 + 0xc);
  }
  if (cVar16 != '\0') {
    uVar19 = *(uint4 *)(unaff_x19 + 0xa74);
    goto joined_r0x00011d25b6e4;
  }
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar33 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17400);
    }
    else {
      xVar33 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17428);
    }
    *(xunknown1 *)(unaff_x25 + 0x15d0) = xVar33;
    *(char *)(unaff_x25 + 0x15d1) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17402);
    iVar22 = iRam000000011d25daa0;
    puVar48 = puRam000000011d25da98;
    puVar47 = puRam000000011d25da90;
  }
  else {
    iVar22 = *(int8 *)(unaff_x21 + 0xae8);
    if (*(uint4 *)(unaff_x19 + 0xa74) - 1 < 5) {
      *(char *)(unaff_x25 + 0x15d0) = (char)*(xunknown2 *)(iVar22 + 0x139e8);
      xVar33 = (xunknown1)*(xunknown2 *)(iVar22 + 0x139ea);
    }
    else {
      *(char *)(unaff_x25 + 0x15d0) = (char)*(xunknown2 *)(iVar22 + 0x139c0);
      xVar33 = (xunknown1)*(xunknown2 *)(iVar22 + 0x139c2);
    }
    *(xunknown1 *)(unaff_x25 + 0x15d1) = xVar33;
    iVar22 = iRam000000011d25da88;
    puVar48 = puRam000000011d25da80;
    puVar47 = puRam000000011d25da78;
  }
  iVar29 = 0;
  do {
    *(xunknown2 *)(unaff_x25 + iVar29 + 0x15d2) = *(xunknown2 *)(iVar22 + iVar29);
    iVar29 = iVar29 + 2;
  } while (iVar29 != 0x12);
  *(char *)(unaff_x25 + 0x15e4) = (char)*puVar48;
  *(char *)(unaff_x25 + 0x15e5) = (char)puVar48[1];
  *(char *)(unaff_x25 + 0x15e6) = (char)puVar48[2];
  *(char *)(unaff_x25 + 0x15e7) = (char)puVar48[3];
  *(uint2 *)(unaff_x25 + 0x15f0) = *puVar47;
  *(uint2 *)(unaff_x25 + 0x15f2) = puVar47[1];
  *(uint2 *)(unaff_x25 + 0x15f4) = puVar47[2];
  if ((uint4)*puVar48 == (uint4)puVar48[1]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar18 = 0;
  }
  else {
    uVar2 = *puVar47;
    uVar35 = (uint8)uVar2;
    if (uVar2 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar19 = (uint4)puVar48[1] - (uint4)*puVar48;
      uVar42 = -(uint8)(uVar19 >> 0x1f);
      uVar27 = uVar42 & 0xffff000000000000 | (uint8)uVar19 << 0x10;
      if ((int8)uVar42 < 0) {
        iVar39 = 0;
        if (uVar35 != 0) {
          iVar39 = (int4)((int8)(uVar27 - (int8)(((int4)(uVar2 + 1) >> 1) + -1)) / (int8)uVar35);
        }
      }
      else {
        iVar39 = 0;
        if (uVar35 != 0) {
          iVar39 = (int4)(((uVar2 >> 1) + uVar27) / uVar35);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar39 != 0x7fffffff) {
        func_0x00011d3c1460(iVar39 < 0x7fc01);
        xVar18 = 0xfe00;
        if (-0x80000 < iVar39) {
          if (0x7fc00 < iVar39) {
            iVar39 = 0x7fc00;
          }
          xVar18 = (xunknown2)(((uint8)(iVar39 + 0x200) << 0x26) >> 0x30);
        }
        goto code_r0x00011d25af1c;
      }
    }
    func_0x00011d3c1460(1);
    xVar18 = 0x1ff;
  }
code_r0x00011d25af1c:
  *(xunknown2 *)(unaff_x25 + 0x15e8) = xVar18;
  uVar35 = 0;
  if ((uint4)puVar48[1] != (uint4)puVar48[2]) {
    if ((uint4)*puVar47 == (uint4)puVar47[1]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)puVar48[2] - (uint4)puVar48[1];
      iVar39 = (uint4)puVar47[1] - (uint4)*puVar47;
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,3,6);
  *(xunknown2 *)(unaff_x25 + 0x15ea) = xVar18;
  uVar35 = 0;
  if ((uint4)puVar48[2] != (uint4)puVar48[3]) {
    if ((uint4)puVar47[1] == (uint4)puVar47[2]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)puVar48[3] - (uint4)puVar48[2];
      iVar39 = (uint4)puVar47[2] - (uint4)puVar47[1];
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,3,6);
  *(xunknown2 *)(unaff_x25 + 0x15ec) = xVar18;
  uVar35 = 0;
  if ((uint4)puVar48[3] != (uint4)puVar48[4]) {
    if ((uint4)puVar47[2] == (uint4)puVar47[3]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)puVar48[4] - (uint4)puVar48[3];
      iVar39 = (uint4)puVar47[3] - (uint4)puVar47[2];
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,3,6);
  *(xunknown2 *)(unaff_x25 + 0x15ee) = xVar18;
  iVar17 = *(int2 *)(unaff_x19 + 0x1fa);
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar33 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17506);
    }
    else {
      xVar33 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17508);
    }
    *(xunknown1 *)(unaff_x25 + 0x15f6) = xVar33;
    func_0x00011d2629b0(xRam000000011d25dd28,9,(int8)iVar17,&xStack0000000000000088);
  }
  else {
    *(char *)(unaff_x25 + 0x15f6) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x13a9a);
    func_0x00011d2629b0(xRam000000011d25dd20,7,(int8)iVar17,&xStack0000000000000088);
  }
  uVar20 = xStack0000000000000088._4_4_;
  uVar19 = (uint4)xStack0000000000000088;
  if ((*(char *)(unaff_x19 + 0xa71) == '\0') || ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) != 0)) {
    xVar30 = 0;
    *(char *)(unaff_x25 + 0x15f7) =
         (char)((uint8)*in_stack_00000098 * (uint8)xStack0000000000000088._4_4_ +
                (uint8)(uint4)xStack0000000000000088 * (uint8)*in_stack_00000090 + 0x40000000 >> 0x1f);
    uVar35 = (uint8)in_stack_00000098[1] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[1] + 0x40000000 >> 0x1f;
    *(int2 *)(unaff_x25 + 0x15f8) = (int2)uVar35;
    uVar42 = (uint8)in_stack_00000098[2] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[2] + 0x40000000 >> 0x1f;
    *(int2 *)(unaff_x25 + 0x15fa) = (int2)uVar42;
    *(int2 *)(unaff_x25 + 0x15fc) =
         (int2)((uint8)in_stack_00000098[3] * (uint8)xStack0000000000000088._4_4_ +
                (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[3] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x25 + 0x15fe) =
         (int2)((uint8)in_stack_00000098[4] * (uint8)xStack0000000000000088._4_4_ +
                (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[4] + 0x40000000 >> 0x1f);
    uStack0000000000000070 =
         (uint4)((uint8)in_stack_00000098[5] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[5] + 0x40000000 >> 0x1f) & 0xffff;
    uVar27 = (uint8)in_stack_00000098[6] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[6] + 0x40000000 >> 0x1f;
    uVar50 = uVar27 & 0xffff;
    uVar14 = (uint8)in_stack_00000098[7] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[7] + 0x40000000 >> 0x1f;
    uVar49 = uVar14 & 0xffff;
    uVar15 = (uint8)in_stack_00000098[8] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[8] + 0x40000000 >> 0x1f;
    uVar46 = uVar15 & 0xffff;
    uVar2 = in_stack_00000098[9];
    uVar3 = in_stack_00000090[9];
    *(int2 *)(unaff_x25 + 0x1608) = (int2)uVar27;
    *(int2 *)(unaff_x25 + 0x160a) = (int2)uVar14;
    *(int2 *)(unaff_x25 + 0x160c) = (int2)uVar15;
    if (((uint4)uVar35 & 0xffff) != ((uint4)uVar42 & 0xffff)) {
      xVar30 = func_0x00011d253650(0,uVar50);
    }
    xVar18 = func_0x00011d252ac0(xVar30,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1600) = xVar18;
    xVar30 = 0;
    if (*(int2 *)(unaff_x25 + 0x15fa) != *(int2 *)(unaff_x25 + 0x15fc)) {
      xVar30 = func_0x00011d253650(uVar50,uVar49);
    }
    xVar18 = func_0x00011d252ac0(xVar30,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1602) = xVar18;
    xVar30 = 0;
    if (*(int2 *)(unaff_x25 + 0x15fc) != *(int2 *)(unaff_x25 + 0x15fe)) {
      xVar30 = func_0x00011d253650(uVar49,uVar46);
    }
    xVar18 = func_0x00011d252ac0(xVar30,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1604) = xVar18;
    xVar30 = 0;
    if (*(uint2 *)(unaff_x25 + 0x15fe) != uStack0000000000000070) {
      xVar30 = func_0x00011d253650(uVar46,(uint8)uVar2 * (uint8)uVar20 + (uint8)uVar19 * (uint8)uVar3 + 0x40000000 >>
                                          0x1f & 0xffff);
    }
    xVar18 = func_0x00011d252ac0(xVar30,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1606) = xVar18;
  }
  else {
    iVar22 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x15f7) = (char)*(xunknown2 *)(iVar22 + 0x1750a);
    *(xunknown2 *)(unaff_x25 + 0x15f8) = *(xunknown2 *)(iVar22 + 0x1750c);
    *(xunknown2 *)(unaff_x25 + 0x15fa) = *(xunknown2 *)(iVar22 + 0x1750e);
    *(xunknown2 *)(unaff_x25 + 0x15fc) = *(xunknown2 *)(iVar22 + 0x17510);
    *(xunknown2 *)(unaff_x25 + 0x15fe) = *(xunknown2 *)(iVar22 + 0x17512);
  }
  *(xunknown1 *)(unaff_x25 + 0x160e) = 0;
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar33 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17640);
    }
    else {
      xVar33 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x1767e);
    }
    *(xunknown1 *)(unaff_x25 + 0x1618) = xVar33;
    iVar22 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x1619) = (char)*(xunknown2 *)(iVar22 + 0x17642);
    *(char *)(unaff_x25 + 0x161a) = (char)*(xunknown2 *)(iVar22 + 0x17644);
    *(char *)(unaff_x25 + 0x161b) = (char)*(xunknown2 *)(iVar22 + 0x17646);
    *(char *)(unaff_x25 + 0x161d) = (char)*(xunknown2 *)(iVar22 + 0x17648);
    uVar2 = *(uint2 *)(iVar22 + 0x1764a);
    *(uint2 *)(unaff_x25 + 0x161e) = uVar2;
    uVar3 = *(uint2 *)(iVar22 + 0x17652);
    *(uint2 *)(unaff_x25 + 0x1626) = uVar3;
    *(xunknown2 *)(unaff_x25 + 0x1628) = *(xunknown2 *)(iVar22 + 0x17654);
    *(xunknown2 *)(unaff_x25 + 0x162a) = *(xunknown2 *)(iVar22 + 0x17656);
    *(xunknown2 *)(unaff_x25 + 0x162c) = *(xunknown2 *)(iVar22 + 0x17658);
    *(xunknown2 *)(unaff_x25 + 0x162e) = *(xunknown2 *)(iVar22 + 0x1765a);
    *(xunknown2 *)(unaff_x25 + 0x1638) = *(xunknown2 *)(iVar22 + 0x17664);
    *(xunknown2 *)(unaff_x25 + 0x1640) = *(xunknown2 *)(iVar22 + 0x1766c);
    *(xunknown2 *)(unaff_x25 + 0x1642) = *(xunknown2 *)(iVar22 + 0x1766e);
    *(xunknown2 *)(unaff_x25 + 0x1644) = *(xunknown2 *)(iVar22 + 0x17670);
    *(xunknown2 *)(unaff_x25 + 0x1646) = *(xunknown2 *)(iVar22 + 0x17672);
    *(xunknown2 *)(unaff_x25 + 0x1648) = *(xunknown2 *)(iVar22 + 0x17674);
    puVar48 = puRam000000011d25dac8;
    puVar47 = puRam000000011d25dad8;
    puVar51 = puRam000000011d25dad0;
    puVar53 = puRam000000011d25dae0;
  }
  else {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      if (*(char *)(unaff_x19 + 10) == '\0' && *(uint4 *)(unaff_x19 + 0xa74) - 1 < 5) {
        *(char *)(unaff_x25 + 0x1618) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x13be0);
      }
      else {
        *(char *)(unaff_x25 + 0x1618) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x13ba0);
      }
    }
    else {
      *(char *)(unaff_x25 + 0x1618) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x13bde);
    }
    iVar22 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x1619) = (char)*(xunknown2 *)(iVar22 + 0x13ba2);
    *(char *)(unaff_x25 + 0x161a) = (char)*(xunknown2 *)(iVar22 + 0x13ba4);
    *(char *)(unaff_x25 + 0x161b) = (char)*(xunknown2 *)(iVar22 + 0x13ba6);
    *(char *)(unaff_x25 + 0x161d) = (char)*(xunknown2 *)(iVar22 + 0x13ba8);
    uVar2 = *(uint2 *)(iVar22 + 0x13baa);
    *(uint2 *)(unaff_x25 + 0x161e) = uVar2;
    uVar3 = *(uint2 *)(iVar22 + 0x13bb2);
    *(uint2 *)(unaff_x25 + 0x1626) = uVar3;
    *(xunknown2 *)(unaff_x25 + 0x1628) = *(xunknown2 *)(iVar22 + 0x13bb4);
    *(xunknown2 *)(unaff_x25 + 0x162a) = *(xunknown2 *)(iVar22 + 0x13bb6);
    *(xunknown2 *)(unaff_x25 + 0x162c) = *(xunknown2 *)(iVar22 + 0x13bb8);
    *(xunknown2 *)(unaff_x25 + 0x162e) = *(xunknown2 *)(iVar22 + 0x13bba);
    *(xunknown2 *)(unaff_x25 + 0x1638) = *(xunknown2 *)(iVar22 + 0x13bc4);
    *(xunknown2 *)(unaff_x25 + 0x1640) = *(xunknown2 *)(iVar22 + 0x13bcc);
    *(xunknown2 *)(unaff_x25 + 0x1642) = *(xunknown2 *)(iVar22 + 0x13bce);
    *(xunknown2 *)(unaff_x25 + 0x1644) = *(xunknown2 *)(iVar22 + 0x13bd0);
    *(xunknown2 *)(unaff_x25 + 0x1646) = *(xunknown2 *)(iVar22 + 0x13bd2);
    *(xunknown2 *)(unaff_x25 + 0x1648) = *(xunknown2 *)(iVar22 + 0x13bd4);
    puVar48 = puRam000000011d25daa8;
    puVar47 = puRam000000011d25dab8;
    puVar51 = puRam000000011d25dab0;
    puVar53 = puRam000000011d25dac0;
  }
  *(uint2 *)(unaff_x25 + 0x1624) = puVar53[1];
  *(uint2 *)(unaff_x25 + 0x1634) = *puVar47;
  *(uint2 *)(unaff_x25 + 0x1636) = puVar47[2];
  *(uint2 *)(unaff_x25 + 0x163e) = puVar51[1];
  *(uint2 *)(unaff_x25 + 0x164e) = *puVar48;
  *(uint2 *)(unaff_x25 + 0x1650) = puVar48[2];
  uVar35 = 0;
  if ((uint4)uVar3 != (uint4)uVar2) {
    if ((uint4)*puVar53 == (uint4)puVar53[1]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)uVar2 - (uint4)uVar3;
      iVar39 = (uint4)puVar53[1] - (uint4)*puVar53;
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,6);
  *(xunknown2 *)(unaff_x25 + 0x1620) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x161e) != (uint4)*(uint2 *)(unaff_x25 + 0x1628)) {
    if ((uint4)puVar53[1] == (uint4)puVar53[2]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x1628) - (uint4)*(uint2 *)(unaff_x25 + 0x161e);
      iVar39 = (uint4)puVar53[2] - (uint4)puVar53[1];
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,6);
  *(xunknown2 *)(unaff_x25 + 0x1622) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1640) != (uint4)*(uint2 *)(unaff_x25 + 0x1638)) {
    if ((uint4)*puVar51 == (uint4)puVar51[1]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x1638) - (uint4)*(uint2 *)(unaff_x25 + 0x1640);
      iVar39 = (uint4)puVar51[1] - (uint4)*puVar51;
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,6);
  *(xunknown2 *)(unaff_x25 + 0x163a) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1638) != (uint4)*(uint2 *)(unaff_x25 + 0x1642)) {
    if ((uint4)puVar51[1] == (uint4)puVar51[2]) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x1642) - (uint4)*(uint2 *)(unaff_x25 + 0x1638);
      iVar39 = (uint4)puVar51[2] - (uint4)puVar51[1];
      if (iVar39 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)-iVar39;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar42 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar27 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar27;
          }
        }
        else {
          uVar35 = 0;
          if (uVar27 != 0) {
            uVar35 = (uVar42 + (int8)(iVar39 >> 1)) / uVar27;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,6);
  *(xunknown2 *)(unaff_x25 + 0x163c) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x162a) != (uint4)*(uint2 *)(unaff_x25 + 0x162c)) {
    if ((uint4)*puVar47 * 0x400 == (uint4)puVar47[1] * 0x400) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x162c) - (uint4)*(uint2 *)(unaff_x25 + 0x162a);
      uVar20 = (uint4)puVar47[1] * 0x400 + (uint4)*puVar47 * -0x400;
      if ((int4)uVar20 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)(int4)-uVar20;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1 - uVar20 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)((-uVar20 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar42 = (uint8)(int4)uVar20;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (int8)(uVar27 - (int8)(int4)((uVar20 >> 1) - 1)) / (int8)uVar42;
          }
        }
        else {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (uVar27 + (int8)((int4)uVar20 >> 1)) / uVar42;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,1,7);
  *(xunknown2 *)(unaff_x25 + 0x1630) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x162c) != (uint4)*(uint2 *)(unaff_x25 + 0x162e)) {
    if ((uint4)puVar47[2] * 0x400 == (uint4)puVar47[3] * 0x400) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x162e) - (uint4)*(uint2 *)(unaff_x25 + 0x162c);
      uVar20 = (uint4)puVar47[3] * 0x400 + (uint4)puVar47[2] * -0x400;
      if ((int4)uVar20 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)(int4)-uVar20;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1 - uVar20 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)((-uVar20 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar42 = (uint8)(int4)uVar20;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (int8)(uVar27 - (int8)(int4)((uVar20 >> 1) - 1)) / (int8)uVar42;
          }
        }
        else {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (uVar27 + (int8)((int4)uVar20 >> 1)) / uVar42;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,1,7);
  *(xunknown2 *)(unaff_x25 + 0x1632) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1644) != (uint4)*(uint2 *)(unaff_x25 + 0x1646)) {
    if ((uint4)*puVar48 * 0x400 == (uint4)puVar48[1] * 0x400) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x1646) - (uint4)*(uint2 *)(unaff_x25 + 0x1644);
      uVar20 = (uint4)puVar48[1] * 0x400 + (uint4)*puVar48 * -0x400;
      if ((int4)uVar20 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)(int4)-uVar20;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1 - uVar20 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)((-uVar20 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar42 = (uint8)(int4)uVar20;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (int8)(uVar27 - (int8)(int4)((uVar20 >> 1) - 1)) / (int8)uVar42;
          }
        }
        else {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (uVar27 + (int8)((int4)uVar20 >> 1)) / uVar42;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,1,7);
  *(xunknown2 *)(unaff_x25 + 0x164a) = xVar18;
  uVar35 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1646) != (uint4)*(uint2 *)(unaff_x25 + 0x1648)) {
    if ((uint4)puVar48[2] * 0x400 == (uint4)puVar48[3] * 0x400) {
      uVar35 = 0x7fffffff;
    }
    else {
      uVar19 = (uint4)*(uint2 *)(unaff_x25 + 0x1648) - (uint4)*(uint2 *)(unaff_x25 + 0x1646);
      uVar20 = (uint4)puVar48[3] * 0x400 + (uint4)puVar48[2] * -0x400;
      if ((int4)uVar20 < 1) {
        uVar35 = -(uint8)(-uVar19 >> 0x1f);
        uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
        iVar22 = (int8)(int4)-uVar20;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)(uVar42 - (int8)(int4)((1 - uVar20 >> 1) - 1)) / iVar22;
          }
        }
        else {
          uVar35 = 0;
          if (iVar22 != 0) {
            uVar35 = (int8)((-uVar20 >> 1) + uVar42) / iVar22;
          }
        }
      }
      else {
        uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
        uVar42 = (uint8)(int4)uVar20;
        if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (int8)(uVar27 - (int8)(int4)((uVar20 >> 1) - 1)) / (int8)uVar42;
          }
        }
        else {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (uVar27 + (int8)((int4)uVar20 >> 1)) / uVar42;
          }
        }
      }
    }
  }
  xVar18 = func_0x00011d252ac0(uVar35,1,7);
  *(xunknown2 *)(unaff_x25 + 0x164c) = xVar18;
  *(xunknown2 *)(unaff_x25 + 0x1610) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1612) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1614) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1616) = 0;
  *(xunknown1 *)(unaff_x25 + 0x161c) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1652) = 0x200;
  *(xunknown2 *)(unaff_x25 + 0x1654) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1656) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1658) = 0;
  *(xunknown2 *)(unaff_x25 + 0x165a) = 0;
  *(xunknown2 *)(unaff_x25 + 0x165c) = 0x3ff;
  *(xunknown2 *)(unaff_x25 + 0x165e) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1660) = 0x400;
  *(xunknown2 *)(unaff_x25 + 0x1662) = 0x400;
  *(xunknown2 *)(unaff_x25 + 0x1664) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1666) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1668) = 0;
  *(xunknown2 *)(unaff_x25 + 0x166a) = 0;
  func_0x00011d256930();
  uVar19 = *(uint4 *)(unaff_x19 + 0xa74);
joined_r0x00011d25b6e4:
  if (uVar19 == 7) {
    *(xunknown2 *)(in_stack_00000068 + 0x518) = 0x800;
    *(xunknown1 *)(in_stack_00000068 + 0x51a) = 0;
    func_0x00011ca3625c(unaff_x25 + 0x251c,0,10);
    func_0x00011ca3625c(unaff_x25 + 0x2526,0,10);
    func_0x00011ca3625c(unaff_x25 + 0x2530,0,8);
    *(xunknown2 *)(unaff_x25 + 0x2538) = 0x3ff;
    *(xunknown2 *)(unaff_x25 + 0x253a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x80) = 0;
    *(xunknown1 *)(unaff_x20 + 0x82) = 0;
    *(xunknown2 *)(unaff_x20 + 0x84) = 0;
    *(xunknown2 *)(unaff_x20 + 0x86) = 0;
    *(xunknown2 *)(unaff_x20 + 0x88) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8c) = 0;
    return;
  }
  iVar22 = (int8)*(int2 *)(unaff_x19 + 0x1fa);
  if ((uVar19 & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d25dd30,9,iVar22,&xStack0000000000000088);
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar33 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x144a6);
    }
    else {
      xVar33 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x144ae);
    }
    *(xunknown1 *)(unaff_x25 + 0x2518) = xVar33;
    iVar22 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar22 + 0x144a8);
    cVar16 = *(char *)(iVar22 + 0x144aa);
    *(char *)(unaff_x25 + 0x251a) = cVar16;
  }
  else if (*(char *)(unaff_x19 + 10) == '\0') {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      iVar29 = *(int8 *)(unaff_x21 + 0xae8);
      *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar29 + 0x12d82);
      *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar29 + 0x12d84);
      *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar29 + 0x12d86);
      func_0x00011d2629b0(xRam000000011d25dd48,7,iVar22,&xStack0000000000000088);
      cVar16 = *(char *)(unaff_x25 + 0x251a);
    }
    else {
      iVar29 = *(int8 *)(unaff_x21 + 0xae8);
      *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar29 + 0x12d8e);
      *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar29 + 0x12d84);
      *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar29 + 0x12d86);
      func_0x00011d2629b0(xRam000000011d25dd40,7,iVar22,&xStack0000000000000088);
      cVar16 = *(char *)(unaff_x25 + 0x251a);
    }
  }
  else {
    iVar29 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar29 + 0x12d88);
    *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar29 + 0x12d8a);
    *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar29 + 0x12d8c);
    func_0x00011d2629b0(xRam000000011d25dd38,7,iVar22,&xStack0000000000000088);
    cVar16 = *(char *)(unaff_x25 + 0x251a);
  }
  uVar2 = *in_stack_00000090;
  uVar3 = *in_stack_00000098;
  uVar4 = in_stack_00000090[1];
  uVar5 = in_stack_00000098[1];
  iVar7 = (int2)((uint8)in_stack_00000098[2] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[2] + 0x40000000 >> 0x1f);
  iVar39 = (int4)iVar7;
  iVar8 = (int2)((uint8)in_stack_00000098[3] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[3] + 0x40000000 >> 0x1f);
  iVar41 = (int4)iVar8;
  iVar9 = (int2)((uint8)in_stack_00000098[4] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[4] + 0x40000000 >> 0x1f);
  iVar10 = (int4)iVar9;
  iVar11 = (int4)(int2)((uint8)in_stack_00000098[5] * (uint8)xStack0000000000000088._4_4_ +
                        (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[5] + 0x40000000 >> 0x1f);
  uVar42 = (uint8)in_stack_00000098[6] * (uint8)xStack0000000000000088._4_4_ +
           (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[6] + 0x40000000 >> 0x1f;
  uVar19 = (uint4)uVar42 & 0xffff;
  *(int2 *)(unaff_x25 + 0x2530) = (int2)uVar42;
  *(int2 *)(unaff_x25 + 0x2532) =
       (int2)((uint8)in_stack_00000098[7] * (uint8)xStack0000000000000088._4_4_ +
              (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[7] + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x25 + 0x2534) =
       (int2)((uint8)in_stack_00000098[8] * (uint8)xStack0000000000000088._4_4_ +
              (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[8] + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x25 + 0x2536) =
       (int2)((uint8)in_stack_00000098[9] * (uint8)xStack0000000000000088._4_4_ +
              (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[9] + 0x40000000 >> 0x1f);
  iVar17 = (int2)((uint8)uVar3 * (uint8)xStack0000000000000088._4_4_ +
                  (uint8)(uint4)xStack0000000000000088 * (uint8)uVar2 + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x25 + 0x251c) = iVar17;
  iVar6 = (int2)((uint8)uVar5 * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)uVar4 + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x25 + 0x251e) = iVar6;
  *(int2 *)(unaff_x25 + 0x2520) = iVar7;
  *(int2 *)(unaff_x25 + 0x2522) = iVar8;
  *(int2 *)(unaff_x25 + 0x2524) = iVar9;
  iVar12 = (int4)iVar17;
  iVar13 = (int4)iVar6;
  uVar35 = 0;
  if (cVar16 == '\0') {
    if (iVar12 != iVar13) {
      uVar35 = func_0x00011d253650();
    }
    xVar18 = func_0x00011d252ac0(uVar35,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2526) = xVar18;
    xVar30 = 0;
    if (iVar39 != iVar13) {
      xVar30 = func_0x00011d253650(*(xunknown2 *)(unaff_x25 + 0x2530),*(xunknown2 *)(unaff_x25 + 0x2532),iVar13,iVar39
                                  );
    }
    xVar18 = func_0x00011d252ac0(xVar30,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2528) = xVar18;
    uVar35 = 0;
    if (iVar39 != iVar41) {
      if ((uint4)*(uint2 *)(unaff_x25 + 0x2532) == (uint4)*(uint2 *)(unaff_x25 + 0x2534)) {
        uVar35 = 0x7fffffff;
      }
      else {
        uVar19 = iVar41 - iVar39;
        iVar39 = (uint4)*(uint2 *)(unaff_x25 + 0x2534) - (uint4)*(uint2 *)(unaff_x25 + 0x2532);
        if (iVar39 < 1) {
          uVar35 = -(uint8)(-uVar19 >> 0x1f);
          uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
          iVar22 = (int8)-iVar39;
          if ((int8)uVar35 < 0) {
            uVar35 = 0;
            if (iVar22 != 0) {
              uVar35 = (int8)(uVar42 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar22;
            }
          }
          else {
            uVar35 = 0;
            if (iVar22 != 0) {
              uVar35 = (int8)(((uint4)-iVar39 >> 1) + uVar42) / iVar22;
            }
          }
        }
        else {
          uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
          uVar42 = (uint8)iVar39;
          if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (int8)(uVar27 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar42;
            }
          }
          else {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (uVar27 + (int8)(iVar39 >> 1)) / uVar42;
            }
          }
        }
      }
    }
    xVar18 = func_0x00011d252ac0(uVar35,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252a) = xVar18;
    xVar30 = 0;
    if (iVar41 != iVar10) {
      xVar30 = func_0x00011d253650(*(xunknown2 *)(unaff_x25 + 0x2534),*(xunknown2 *)(unaff_x25 + 0x2536),iVar41,iVar10
                                  );
    }
    xVar18 = func_0x00011d252ac0(xVar30,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252c) = xVar18;
    uVar2 = *(uint2 *)(unaff_x25 + 0x2536);
    uVar35 = 0;
    if (iVar10 != iVar11) {
      if (uVar2 == 0x3ff) {
        uVar35 = 0x7fffffff;
      }
      else {
        uVar19 = iVar11 - iVar10;
        iVar39 = 0x3ff - (uint4)uVar2;
        if (iVar39 == 0) {
          uVar20 = 0x7fffffff;
          if ((int4)uVar19 < 0) {
            uVar20 = 0x80000000;
          }
          uVar35 = (uint8)uVar20;
        }
        else if (iVar39 < 1) {
          uVar35 = -(uint8)(-uVar19 >> 0x1f);
          uVar27 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
          uVar42 = (uint8)-iVar39;
          if ((int8)uVar35 < 0) {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (int8)(uVar27 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar42;
            }
          }
          else {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (uVar27 + (int8)(-iVar39 >> 1)) / uVar42;
            }
          }
        }
        else {
          uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
          uVar42 = (uint8)iVar39;
          if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (int8)(uVar27 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar42;
            }
          }
          else {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (uVar27 + (int8)(iVar39 >> 1)) / uVar42;
            }
          }
        }
      }
    }
    xVar18 = func_0x00011d252ac0(uVar35,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252e) = xVar18;
    *(xunknown2 *)(unaff_x25 + 0x2538) = 0x3ff;
    *(xunknown2 *)(unaff_x25 + 0x253a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x80) = 0;
    cVar16 = *(char *)(unaff_x19 + 0x2c);
  }
  else {
    if (iVar12 != iVar13) {
      if ((uVar42 & 0xffff) == 0) {
        uVar35 = 0x7fffffff;
      }
      else {
        uVar35 = -(uint8)((uint4)(iVar13 - iVar12) >> 0x1f);
        uVar27 = uVar35 & 0xffff000000000000 | (uint8)(uint4)(iVar13 - iVar12) << 0x10;
        uVar42 = uVar42 & 0xffff;
        if ((int8)uVar35 < 0) {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = (int8)(uVar27 - (int8)(((int4)(uVar19 + 1) >> 1) + -1)) / (int8)uVar42;
          }
        }
        else {
          uVar35 = 0;
          if (uVar42 != 0) {
            uVar35 = ((uVar19 >> 1) + uVar27) / uVar42;
          }
        }
      }
    }
    xVar18 = func_0x00011d252ac0(uVar35,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2526) = xVar18;
    uVar2 = *(uint2 *)(unaff_x25 + 0x2530);
    uVar35 = 0;
    if (iVar11 != iVar13) {
      if (uVar2 == 0x3ff) {
        uVar35 = 0x7fffffff;
      }
      else {
        uVar19 = iVar11 - iVar13;
        iVar11 = 0x3ff - (uint4)uVar2;
        if (iVar11 == 0) {
          uVar20 = 0x7fffffff;
          if ((int4)uVar19 < 0) {
            uVar20 = 0x80000000;
          }
          uVar35 = (uint8)uVar20;
        }
        else if (iVar11 < 1) {
          uVar35 = -(uint8)(-uVar19 >> 0x1f);
          uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
          uVar27 = (uint8)-iVar11;
          if ((int8)uVar35 < 0) {
            uVar35 = 0;
            if (uVar27 != 0) {
              uVar35 = (int8)(uVar42 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar27;
            }
          }
          else {
            uVar35 = 0;
            if (uVar27 != 0) {
              uVar35 = (uVar42 + (int8)(-iVar11 >> 1)) / uVar27;
            }
          }
        }
        else {
          uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
          uVar42 = (uint8)iVar11;
          if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (int8)(uVar27 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar42;
            }
          }
          else {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (uVar27 + (int8)(iVar11 >> 1)) / uVar42;
            }
          }
        }
      }
    }
    xVar18 = func_0x00011d252ac0(uVar35,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2528) = xVar18;
    xVar30 = 0;
    if (iVar39 != iVar41) {
      xVar30 = func_0x00011d253650(0,*(xunknown2 *)(unaff_x25 + 0x2534),iVar39,iVar41);
    }
    xVar18 = func_0x00011d252ac0(xVar30,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252a) = xVar18;
    uVar2 = *(uint2 *)(unaff_x25 + 0x2534);
    uVar35 = 0;
    if (iVar41 != iVar10) {
      if (uVar2 == 0x3ff) {
        uVar35 = 0x7fffffff;
      }
      else {
        uVar19 = iVar10 - iVar41;
        iVar39 = 0x3ff - (uint4)uVar2;
        if (iVar39 == 0) {
          uVar20 = 0x7fffffff;
          if ((int4)uVar19 < 0) {
            uVar20 = 0x80000000;
          }
          uVar35 = (uint8)uVar20;
        }
        else if (iVar39 < 1) {
          uVar35 = -(uint8)(-uVar19 >> 0x1f);
          uVar42 = uVar35 & 0xffff000000000000 | (uint8)-uVar19 << 0x10;
          uVar27 = (uint8)-iVar39;
          if ((int8)uVar35 < 0) {
            uVar35 = 0;
            if (uVar27 != 0) {
              uVar35 = (int8)(uVar42 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar27;
            }
          }
          else {
            uVar35 = 0;
            if (uVar27 != 0) {
              uVar35 = (uVar42 + (int8)(-iVar39 >> 1)) / uVar27;
            }
          }
        }
        else {
          uVar27 = -(uint8)(uVar19 >> 0x1f) & 0xffff000000000000 | (uint8)uVar19 << 0x10;
          uVar42 = (uint8)iVar39;
          if ((int8)-(uint8)(uVar19 >> 0x1f) < 0) {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (int8)(uVar27 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar42;
            }
          }
          else {
            uVar35 = 0;
            if (uVar42 != 0) {
              uVar35 = (uVar27 + (int8)(iVar39 >> 1)) / uVar42;
            }
          }
        }
      }
    }
    xVar18 = func_0x00011d252ac0(uVar35,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252c) = xVar18;
    *(xunknown2 *)(unaff_x25 + 0x252e) = xVar18;
    *(xunknown2 *)(unaff_x25 + 0x2538) = 0x3ff;
    *(xunknown2 *)(unaff_x25 + 0x253a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x80) = 0;
    cVar16 = *(char *)(unaff_x19 + 0x2c);
  }
  if (cVar16 == '\x04') {
    *(xunknown1 *)(unaff_x20 + 0x82) = 1;
    *(xunknown2 *)(unaff_x20 + 0x84) = 0xffc0;
    *(xunknown2 *)(unaff_x20 + 0x86) = 0x24;
    *(xunknown2 *)(unaff_x20 + 0x88) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8c) = 0;
  }
  else if (*(char *)(unaff_x19 + 0xf) == '\n') {
    *(xunknown1 *)(unaff_x20 + 0x82) = 0;
    *(xunknown2 *)(unaff_x20 + 0x84) = 0;
    *(xunknown2 *)(unaff_x20 + 0x86) = 0;
    *(xunknown2 *)(unaff_x20 + 0x88) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8c) = 0;
  }
  else {
    *(xunknown1 *)(unaff_x20 + 0x82) = 1;
    if (*(uint1 *)(unaff_x19 + 0xf) < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d25c530. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d25dd50 + (uint8)*(uint1 *)(unaff_x19 + 0xf) * 2) * 4 + 0x11d25c534))();
      return;
    }
    *(xunknown1 *)(unaff_x20 + 0x82) = 0;
    *(xunknown2 *)(unaff_x20 + 0x84) = 0;
    *(xunknown2 *)(unaff_x20 + 0x86) = 0;
    *(xunknown2 *)(unaff_x20 + 0x88) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x8c) = 0;
  }
  return;
}
