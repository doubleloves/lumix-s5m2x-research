
void F_8267C0(uint8 param_1,int4 param_2,xunknown8 param_3,xunknown8 param_4,int8 param_5)

{
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar1;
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
  int4 iVar14;
  uint8 uVar15;
  uint8 uVar16;
  char cVar17;
  int2 iVar18;
  xunknown2 xVar19;
  uint4 uVar20;
  uint4 uVar21;
  int8 iVar22;
  xunknown2 *pxVar23;
  int8 iVar24;
  uint8 uVar25;
  xunknown8 xVar26;
  xunknown2 *pxVar27;
  xunknown1 xVar28;
  xunknown2 xVar29;
  int2 *piVar30;
  int8 iVar31;
  xunknown2 xVar32;
  int4 iVar33;
  uint8 uVar34;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  uint8 uVar35;
  uint2 *puVar36;
  int8 unaff_x23;
  uint8 uVar37;
  uint2 *puVar38;
  int8 unaff_x24;
  uint8 uVar39;
  int8 unaff_x25;
  uint8 uVar40;
  uint2 *puVar41;
  uint2 *puVar42;
  int8 unaff_x28;
  int8 in_stack_00000068;
  uint4 uStack0000000000000070;
  uint8 in_stack_00000080;
  xunknown8 xStack0000000000000088;
  uint2 *in_stack_00000090;
  uint2 *in_stack_00000098;
  
  do {
    uVar25 = 0;
    if (param_5 != 0) {
      uVar25 = (int8)(param_1 - (int8)(int4)((1U - param_2 >> 1) - 1)) / param_5;
    }
code_r0x00011d25a588:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    iVar33 = (int4)uVar25;
    if (iVar33 == 0x7fffffff) goto code_r0x00011d25ab14;
    func_0x00011d3c1460(iVar33 < 0x7fc01);
    iVar22 = 0xfffffe00;
    if (-0x80000 < iVar33) {
      if (0x7fc00 < iVar33) {
        iVar33 = 0x7fc00;
      }
      iVar22 = (int8)((uint8)(iVar33 + 0x200) << 0x26) >> 0x30;
    }
code_r0x00011d25a600:
    *(int2 *)(unaff_x25 + unaff_x28 + 0x90e) = (int2)iVar22;
    unaff_x28 = unaff_x28 + 2;
    if (unaff_x28 == 8) {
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
      xVar19 = 0;
      if (*(char *)(unaff_x19 + 0x2c) == '\x01' || *(char *)(unaff_x19 + 0x2c) == '\x12') {
        xVar19 = *(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17d10);
      }
      *(xunknown2 *)(unaff_x25 + 0x93c) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x93e) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x940) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x942) = xVar19;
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
      pxVar27 = (xunknown2 *)(unaff_x25 + 0x13f2);
      do {
        pxVar23 = pxVar27 + 1;
        *pxVar27 = 0;
        pxVar27 = pxVar23;
      } while (pxVar23 != (xunknown2 *)(unaff_x25 + 0x1434));
      *(xunknown4 *)(unaff_x25 + 0x1434) = 0;
      *(xunknown4 *)(unaff_x25 + 0x1438) = 0;
      *(xunknown2 *)(unaff_x25 + 0x143c) = 0;
      pxVar27 = (xunknown2 *)(unaff_x25 + 0x143e);
      do {
        pxVar23 = pxVar27 + 1;
        *pxVar27 = 0;
        pxVar27 = pxVar23;
      } while ((xunknown2 *)(unaff_x25 + 0x1480) != pxVar23);
      *(xunknown4 *)(unaff_x25 + 0x1480) = 0;
      *(xunknown4 *)(unaff_x25 + 0x1484) = 0;
      *(xunknown2 *)(unaff_x25 + 0x1488) = 0;
      pxVar27 = (xunknown2 *)(unaff_x25 + 0x148a);
      do {
        pxVar23 = pxVar27 + 1;
        *pxVar27 = 0;
        pxVar27 = pxVar23;
      } while ((xunknown2 *)(unaff_x25 + 0x14cc) != pxVar23);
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
      iVar18 = 0;
      piVar30 = (int2 *)(unaff_x25 + 0x14de);
      do {
        *piVar30 = iVar18;
        iVar18 = iVar18 + 0x20;
        piVar30 = piVar30 + 1;
      } while (iVar18 != 800);
      iVar18 = 0;
      piVar30 = (int2 *)(unaff_x25 + 0x1514);
      do {
        *piVar30 = iVar18;
        iVar18 = iVar18 + 0x20;
        piVar30 = piVar30 + 1;
      } while (iVar18 != 800);
      iVar18 = 0;
      piVar30 = (int2 *)(unaff_x25 + 0x154a);
      do {
        *piVar30 = iVar18;
        iVar18 = iVar18 + 0x20;
        piVar30 = piVar30 + 1;
      } while (iVar18 != 800);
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
        xVar19 = 0x3fff;
      }
      else {
        if (*(int4 *)(unaff_x19 + 0xa74) == 7) goto code_r0x00011d25abb4;
code_r0x00011d25a8e0:
        if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) >> 2 & 1) == 0) {
          xVar28 = *(xunknown1 *)
                    (iRam000000011d25daf8 + (int8)(int4)(uint4)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424 + 0x3fe);
          iVar24 = (uint8)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424;
          iVar22 = iVar24 + 0x400 + iRam000000011d25daf8;
          iVar24 = iVar24 + 0x412 + iRam000000011d25daf8;
        }
        else {
          xVar28 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc542);
          iVar24 = iRam000000011d25da38;
          iVar22 = iRam000000011d25da40;
        }
        *(xunknown1 *)(unaff_x25 + 0x1590) = xVar28;
        iVar31 = 0;
        do {
          iVar1 = iVar31 + 6;
          pxVar27 = (xunknown2 *)(unaff_x25 + 0x1592 + iVar31);
          do {
            *pxVar27 = (int2)((int8)((int8)*(int2 *)(iVar24 + iVar31) * (in_stack_00000080 >> 0x20) +
                                     (int8)*(int2 *)(iVar22 + iVar31) * (in_stack_00000080 & 0xffffffff) + 0x40000000)
                             >> 0x1f);
            iVar31 = iVar31 + 2;
            pxVar27 = pxVar27 + 1;
          } while (iVar31 != iVar1);
        } while (iVar31 != 0x12);
        xVar19 = 0x3ff;
      }
      *(xunknown2 *)(unaff_x25 + 0x15a4) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x15a6) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x15a8) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x15aa) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x15ac) = xVar19;
      *(xunknown2 *)(unaff_x25 + 0x15ae) = xVar19;
      cVar17 = func_0x00011d3c8080(*(xunknown1 *)(unaff_x19 + 8));
      if (cVar17 == '\0') {
        if (*(char *)(unaff_x19 + 0xa73) == '\0') {
          pxVar27 = pxRam000000011d25da48;
        }
        else {
          cVar17 = *(char *)(unaff_x19 + 0x1e);
          if (*(char *)(unaff_x19 + 10) == '\0') {
            if (cVar17 == '\0') {
              pxVar27 = pxRam000000011d25da60;
            }
            else if (cVar17 == '\x01') {
              pxVar27 = pxRam000000011d25da68;
            }
            else {
              func_0x00011d3c1460(cVar17 == '\x02',cVar17,xRam000000011d25dd08,0xd8b);
              pxVar27 = pxRam000000011d25da70;
            }
          }
          else if (cVar17 == '\x01') {
            pxVar27 = pxRam000000011d25da50;
          }
          else {
            func_0x00011d3c1460(cVar17 == '\0',cVar17,xRam000000011d25dd08,0xd7c);
            pxVar27 = pxRam000000011d25da58;
          }
        }
        *(xunknown2 *)(unaff_x25 + 0x15b0) = *pxVar27;
        *(xunknown2 *)(unaff_x25 + 0x15b2) = pxVar27[1];
        *(xunknown2 *)(unaff_x25 + 0x15b4) = pxVar27[2];
        iVar18 = pxVar27[4];
        iVar6 = pxVar27[5];
        iVar7 = pxVar27[6];
        iVar8 = pxVar27[7];
        iVar9 = pxVar27[8];
        if (*(uint1 *)(unaff_x19 + 0x12) < 0x15) {
          UNRECOVERED_JUMPTABLE =
               (code *)((int8)*(int2 *)(iRam000000011d25dd10 + (uint8)*(uint1 *)(unaff_x19 + 0x12) * 2) * 4 +
                       0x11d25bee8);
                    /* WARNING: Could not recover jumptable at 0x00011d25bee4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE,0x11d25bee8,*(int8 *)(unaff_x21 + 0xae8) + 0x16000);
          return;
        }
        iVar33 = 0x80;
        if (*(uint1 *)(unaff_x19 + 0xe) < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d25be0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((int8)*(int2 *)(iRam000000011d25dd18 + (uint8)*(uint1 *)(unaff_x19 + 0xe) * 2) * 4 + 0x11d25be10)
          )();
          return;
        }
        cVar17 = *(char *)(unaff_x19 + 0x2c);
        if (cVar17 == '\x01') {
          iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0c);
        }
        else if (cVar17 == '\0') {
          cVar17 = *(char *)(unaff_x19 + 0x13);
          if (cVar17 == '\x01') {
            iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b00);
          }
          else if (cVar17 == '\0') {
            iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17afe);
          }
          else if (cVar17 == '\x03') {
            iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b04);
          }
          else if (cVar17 == '\x04') {
            iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b06);
          }
          else {
            iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b02);
          }
        }
        else if (cVar17 == '\x02') {
          iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b08);
        }
        else if (cVar17 == '\x11') {
          iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0a);
        }
        if ((*(char *)(unaff_x19 + 0x2a) == '4' || *(char *)(unaff_x19 + 0x2a) == 'I') &&
           (*(char *)(unaff_x19 + 0xa72) == '\b')) {
          iVar33 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0e);
        }
        *(int2 *)(unaff_x25 + 0x15b6) = (int2)(iVar33 * (int2)pxVar27[3] >> 7);
        *(int2 *)(unaff_x25 + 0x15b8) = (int2)(iVar33 * iVar18 >> 7);
        *(int2 *)(unaff_x25 + 0x15ba) = (int2)(iVar33 * iVar6 >> 7);
        *(int2 *)(unaff_x25 + 0x15bc) = (int2)(iVar33 * iVar7 >> 7);
        *(int2 *)(unaff_x25 + 0x15be) = (int2)(iVar33 * iVar8 >> 7);
        *(int2 *)(unaff_x25 + 0x15c0) = (int2)(iVar33 * iVar9 >> 7);
      }
      else {
        uVar20 = *(uint1 *)(unaff_x19 + 0x11) - 1 & 0xff;
        if (uVar20 < 4) {
          pxVar27 = *(xunknown2 **)(iRam000000011d25dd00 + (uint8)uVar20 * 8);
        }
        else {
          pxVar27 = pxRam000000011d25da48;
        }
        *(xunknown2 *)(unaff_x25 + 0x15b0) = *pxVar27;
        *(xunknown2 *)(unaff_x25 + 0x15b2) = pxVar27[1];
        *(xunknown2 *)(unaff_x25 + 0x15b4) = pxVar27[2];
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
          xVar19 = 0x3ff;
          xVar29 = 0x100;
          xVar32 = 0;
          goto code_r0x00011d25b7a8;
        }
        if (*(char *)(unaff_x19 + 0x1e) == '\x01') {
code_r0x00011d25b79c:
          xVar19 = 0x3ac;
          xVar29 = 0xdc;
          xVar32 = 0x40;
          goto code_r0x00011d25b7a8;
        }
        if (*(char *)(unaff_x19 + 0x1e) != '\x02') goto code_r0x00011d25bb0c;
        *(xunknown2 *)(unaff_x25 + 0x15c6) = 0x40;
        *(xunknown2 *)(unaff_x25 + 0x15c8) = 0xf0;
        *(xunknown2 *)(unaff_x25 + 0x15ca) = 0x3ff;
        if (*(char *)(unaff_x19 + 0xa73) != '\0') goto code_r0x00011d25ad7c;
code_r0x00011d25b7bc:
        *(xunknown2 *)(unaff_x25 + 0x15cc) = 0;
        cVar17 = *(char *)(unaff_x20 + 0xc);
      }
      else {
        *(xunknown1 *)(unaff_x25 + 0x15c4) = 1;
        if (*(char *)(unaff_x19 + 9) == '\0') {
          if (*(char *)(unaff_x19 + 10) == '\0') goto code_r0x00011d25ad40;
          cVar17 = *(char *)(unaff_x19 + 0x1e);
          if (cVar17 != '\0') {
            if (cVar17 != '\x01') {
              func_0x00011d3c1460(0,cVar17,xRam000000011d25dd08,0xec5);
            }
            goto code_r0x00011d25b79c;
          }
          goto code_r0x00011d25bb0c;
        }
        if ((*(char *)(unaff_x19 + 0xa73) == '\0') || (*(char *)(unaff_x19 + 0x1e) != '\x01')) {
          iVar18 = *(int2 *)(unaff_x19 + 0x1da);
          if (iVar18 < 0x100) {
            if (iVar18 < 0xab) {
              xVar19 = 899;
              if (0x54 < iVar18) {
                xVar19 = 0x36a;
              }
              xVar29 = 0x100;
              xVar32 = 0;
            }
            else {
              xVar19 = 0x352;
              xVar29 = 0x100;
              xVar32 = 0;
            }
          }
          else {
            xVar19 = 0x339;
            xVar29 = 0x100;
            xVar32 = 0;
          }
        }
        else {
          iVar18 = *(int2 *)(unaff_x19 + 0x1da);
          if (iVar18 < 0x100) {
            if (iVar18 < 0xab) {
              xVar19 = 0x342;
              if (0x54 < iVar18) {
                xVar19 = 0x32c;
              }
              xVar29 = 0xdc;
              xVar32 = 0x40;
            }
            else {
              xVar19 = 0x318;
              xVar29 = 0xdc;
              xVar32 = 0x40;
            }
          }
          else {
            xVar19 = 0x302;
            xVar29 = 0xdc;
            xVar32 = 0x40;
          }
        }
code_r0x00011d25b7a8:
        *(xunknown2 *)(unaff_x25 + 0x15c6) = xVar32;
        *(xunknown2 *)(unaff_x25 + 0x15c8) = xVar29;
        *(xunknown2 *)(unaff_x25 + 0x15ca) = xVar19;
        if (*(char *)(unaff_x19 + 0xa73) == '\0') goto code_r0x00011d25b7bc;
code_r0x00011d25ad7c:
        iVar18 = func_0x00011d3cac40(*(xunknown1 *)(unaff_x19 + 0x16));
        if (iVar18 == 0) goto code_r0x00011d25b7bc;
        uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x15ca) - (uint4)*(uint2 *)(unaff_x25 + 0x15c6) & 0xffff;
        xVar19 = 0;
        if (uVar20 != 0) {
          xVar19 = (xunknown2)
                   ((int4)((uVar20 - 1) + (uint4)*(uint2 *)(unaff_x25 + 0x15c8) * (uVar20 - (int4)iVar18)) /
                   (int4)uVar20);
        }
        *(xunknown2 *)(unaff_x25 + 0x15c8) = xVar19;
        *(uint2 *)(unaff_x25 + 0x15c6) = *(uint2 *)(unaff_x25 + 0x15c6) + iVar18;
        *(xunknown2 *)(unaff_x25 + 0x15cc) = 0;
        cVar17 = *(char *)(unaff_x20 + 0xc);
      }
      if (cVar17 != '\0') {
        uVar20 = *(uint4 *)(unaff_x19 + 0xa74);
        goto joined_r0x00011d25b6e4;
      }
      if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
        if (*(char *)(unaff_x19 + 0xa71) == '\0') {
          xVar28 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17400);
        }
        else {
          xVar28 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17428);
        }
        *(xunknown1 *)(unaff_x25 + 0x15d0) = xVar28;
        *(char *)(unaff_x25 + 0x15d1) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17402);
        iVar22 = iRam000000011d25daa0;
        puVar36 = puRam000000011d25da98;
        puVar38 = puRam000000011d25da90;
      }
      else {
        iVar22 = *(int8 *)(unaff_x21 + 0xae8);
        if (*(uint4 *)(unaff_x19 + 0xa74) - 1 < 5) {
          *(char *)(unaff_x25 + 0x15d0) = (char)*(xunknown2 *)(iVar22 + 0x139e8);
          xVar28 = (xunknown1)*(xunknown2 *)(iVar22 + 0x139ea);
        }
        else {
          *(char *)(unaff_x25 + 0x15d0) = (char)*(xunknown2 *)(iVar22 + 0x139c0);
          xVar28 = (xunknown1)*(xunknown2 *)(iVar22 + 0x139c2);
        }
        *(xunknown1 *)(unaff_x25 + 0x15d1) = xVar28;
        iVar22 = iRam000000011d25da88;
        puVar36 = puRam000000011d25da80;
        puVar38 = puRam000000011d25da78;
      }
      iVar24 = 0;
      do {
        *(xunknown2 *)(unaff_x25 + iVar24 + 0x15d2) = *(xunknown2 *)(iVar22 + iVar24);
        iVar24 = iVar24 + 2;
      } while (iVar24 != 0x12);
      *(char *)(unaff_x25 + 0x15e4) = (char)*puVar36;
      *(char *)(unaff_x25 + 0x15e5) = (char)puVar36[1];
      *(char *)(unaff_x25 + 0x15e6) = (char)puVar36[2];
      *(char *)(unaff_x25 + 0x15e7) = (char)puVar36[3];
      *(uint2 *)(unaff_x25 + 0x15f0) = *puVar38;
      *(uint2 *)(unaff_x25 + 0x15f2) = puVar38[1];
      *(uint2 *)(unaff_x25 + 0x15f4) = puVar38[2];
      if ((uint4)*puVar36 == (uint4)puVar36[1]) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        xVar19 = 0;
      }
      else {
        uVar2 = *puVar38;
        uVar25 = (uint8)uVar2;
        if (uVar2 == 0) {
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
        }
        else {
          uVar20 = (uint4)puVar36[1] - (uint4)*puVar36;
          uVar34 = -(uint8)(uVar20 >> 0x1f);
          uVar39 = uVar34 & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          if ((int8)uVar34 < 0) {
            iVar33 = 0;
            if (uVar25 != 0) {
              iVar33 = (int4)((int8)(uVar39 - (int8)(((int4)(uVar2 + 1) >> 1) + -1)) / (int8)uVar25);
            }
          }
          else {
            iVar33 = 0;
            if (uVar25 != 0) {
              iVar33 = (int4)(((uVar2 >> 1) + uVar39) / uVar25);
            }
          }
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
          if (iVar33 != 0x7fffffff) {
            func_0x00011d3c1460(iVar33 < 0x7fc01);
            xVar19 = 0xfe00;
            if (-0x80000 < iVar33) {
              if (0x7fc00 < iVar33) {
                iVar33 = 0x7fc00;
              }
              xVar19 = (xunknown2)(((uint8)(iVar33 + 0x200) << 0x26) >> 0x30);
            }
            goto code_r0x00011d25af1c;
          }
        }
        func_0x00011d3c1460(1);
        xVar19 = 0x1ff;
      }
code_r0x00011d25af1c:
      *(xunknown2 *)(unaff_x25 + 0x15e8) = xVar19;
      uVar25 = 0;
      if ((uint4)puVar36[1] != (uint4)puVar36[2]) {
        if ((uint4)*puVar38 == (uint4)puVar38[1]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)puVar36[2] - (uint4)puVar36[1];
          iVar33 = (uint4)puVar38[1] - (uint4)*puVar38;
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,3,6);
      *(xunknown2 *)(unaff_x25 + 0x15ea) = xVar19;
      uVar25 = 0;
      if ((uint4)puVar36[2] != (uint4)puVar36[3]) {
        if ((uint4)puVar38[1] == (uint4)puVar38[2]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)puVar36[3] - (uint4)puVar36[2];
          iVar33 = (uint4)puVar38[2] - (uint4)puVar38[1];
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,3,6);
      *(xunknown2 *)(unaff_x25 + 0x15ec) = xVar19;
      uVar25 = 0;
      if ((uint4)puVar36[3] != (uint4)puVar36[4]) {
        if ((uint4)puVar38[2] == (uint4)puVar38[3]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)puVar36[4] - (uint4)puVar36[3];
          iVar33 = (uint4)puVar38[3] - (uint4)puVar38[2];
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,3,6);
      *(xunknown2 *)(unaff_x25 + 0x15ee) = xVar19;
      iVar18 = *(int2 *)(unaff_x19 + 0x1fa);
      if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
        if (*(char *)(unaff_x19 + 0xa71) == '\0') {
          xVar28 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17506);
        }
        else {
          xVar28 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17508);
        }
        *(xunknown1 *)(unaff_x25 + 0x15f6) = xVar28;
        func_0x00011d2629b0(xRam000000011d25dd28,9,(int8)iVar18,&xStack0000000000000088);
      }
      else {
        *(char *)(unaff_x25 + 0x15f6) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x13a9a);
        func_0x00011d2629b0(xRam000000011d25dd20,7,(int8)iVar18,&xStack0000000000000088);
      }
      uVar21 = xStack0000000000000088._4_4_;
      uVar20 = (uint4)xStack0000000000000088;
      if ((*(char *)(unaff_x19 + 0xa71) == '\0') || ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) != 0)) {
        xVar26 = 0;
        *(char *)(unaff_x25 + 0x15f7) =
             (char)((uint8)*in_stack_00000098 * (uint8)xStack0000000000000088._4_4_ +
                    (uint8)(uint4)xStack0000000000000088 * (uint8)*in_stack_00000090 + 0x40000000 >> 0x1f);
        uVar25 = (uint8)in_stack_00000098[1] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[1] + 0x40000000 >> 0x1f;
        *(int2 *)(unaff_x25 + 0x15f8) = (int2)uVar25;
        uVar34 = (uint8)in_stack_00000098[2] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[2] + 0x40000000 >> 0x1f;
        *(int2 *)(unaff_x25 + 0x15fa) = (int2)uVar34;
        *(int2 *)(unaff_x25 + 0x15fc) =
             (int2)((uint8)in_stack_00000098[3] * (uint8)xStack0000000000000088._4_4_ +
                    (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[3] + 0x40000000 >> 0x1f);
        *(int2 *)(unaff_x25 + 0x15fe) =
             (int2)((uint8)in_stack_00000098[4] * (uint8)xStack0000000000000088._4_4_ +
                    (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[4] + 0x40000000 >> 0x1f);
        uStack0000000000000070 =
             (uint4)((uint8)in_stack_00000098[5] * (uint8)xStack0000000000000088._4_4_ +
                     (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[5] + 0x40000000 >> 0x1f) & 0xffff
        ;
        uVar39 = (uint8)in_stack_00000098[6] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[6] + 0x40000000 >> 0x1f;
        uVar40 = uVar39 & 0xffff;
        uVar15 = (uint8)in_stack_00000098[7] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[7] + 0x40000000 >> 0x1f;
        uVar37 = uVar15 & 0xffff;
        uVar16 = (uint8)in_stack_00000098[8] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[8] + 0x40000000 >> 0x1f;
        uVar35 = uVar16 & 0xffff;
        uVar2 = in_stack_00000098[9];
        uVar3 = in_stack_00000090[9];
        *(int2 *)(unaff_x25 + 0x1608) = (int2)uVar39;
        *(int2 *)(unaff_x25 + 0x160a) = (int2)uVar15;
        *(int2 *)(unaff_x25 + 0x160c) = (int2)uVar16;
        if (((uint4)uVar25 & 0xffff) != ((uint4)uVar34 & 0xffff)) {
          xVar26 = func_0x00011d253650(0,uVar40);
        }
        xVar19 = func_0x00011d252ac0(xVar26,0,10);
        *(xunknown2 *)(unaff_x25 + 0x1600) = xVar19;
        xVar26 = 0;
        if (*(int2 *)(unaff_x25 + 0x15fa) != *(int2 *)(unaff_x25 + 0x15fc)) {
          xVar26 = func_0x00011d253650(uVar40,uVar37);
        }
        xVar19 = func_0x00011d252ac0(xVar26,0,10);
        *(xunknown2 *)(unaff_x25 + 0x1602) = xVar19;
        xVar26 = 0;
        if (*(int2 *)(unaff_x25 + 0x15fc) != *(int2 *)(unaff_x25 + 0x15fe)) {
          xVar26 = func_0x00011d253650(uVar37,uVar35);
        }
        xVar19 = func_0x00011d252ac0(xVar26,0,10);
        *(xunknown2 *)(unaff_x25 + 0x1604) = xVar19;
        xVar26 = 0;
        if (*(uint2 *)(unaff_x25 + 0x15fe) != uStack0000000000000070) {
          xVar26 = func_0x00011d253650(uVar35,(uint8)uVar2 * (uint8)uVar21 + (uint8)uVar20 * (uint8)uVar3 + 0x40000000
                                              >> 0x1f & 0xffff);
        }
        xVar19 = func_0x00011d252ac0(xVar26,0,10);
        *(xunknown2 *)(unaff_x25 + 0x1606) = xVar19;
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
          xVar28 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17640);
        }
        else {
          xVar28 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x1767e);
        }
        *(xunknown1 *)(unaff_x25 + 0x1618) = xVar28;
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
        puVar36 = puRam000000011d25dac8;
        puVar38 = puRam000000011d25dad8;
        puVar41 = puRam000000011d25dad0;
        puVar42 = puRam000000011d25dae0;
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
        puVar36 = puRam000000011d25daa8;
        puVar38 = puRam000000011d25dab8;
        puVar41 = puRam000000011d25dab0;
        puVar42 = puRam000000011d25dac0;
      }
      *(uint2 *)(unaff_x25 + 0x1624) = puVar42[1];
      *(uint2 *)(unaff_x25 + 0x1634) = *puVar38;
      *(uint2 *)(unaff_x25 + 0x1636) = puVar38[2];
      *(uint2 *)(unaff_x25 + 0x163e) = puVar41[1];
      *(uint2 *)(unaff_x25 + 0x164e) = *puVar36;
      *(uint2 *)(unaff_x25 + 0x1650) = puVar36[2];
      uVar25 = 0;
      if ((uint4)uVar3 != (uint4)uVar2) {
        if ((uint4)*puVar42 == (uint4)puVar42[1]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)uVar2 - (uint4)uVar3;
          iVar33 = (uint4)puVar42[1] - (uint4)*puVar42;
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,6);
      *(xunknown2 *)(unaff_x25 + 0x1620) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x161e) != (uint4)*(uint2 *)(unaff_x25 + 0x1628)) {
        if ((uint4)puVar42[1] == (uint4)puVar42[2]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1628) - (uint4)*(uint2 *)(unaff_x25 + 0x161e);
          iVar33 = (uint4)puVar42[2] - (uint4)puVar42[1];
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,6);
      *(xunknown2 *)(unaff_x25 + 0x1622) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x1640) != (uint4)*(uint2 *)(unaff_x25 + 0x1638)) {
        if ((uint4)*puVar41 == (uint4)puVar41[1]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1638) - (uint4)*(uint2 *)(unaff_x25 + 0x1640);
          iVar33 = (uint4)puVar41[1] - (uint4)*puVar41;
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,6);
      *(xunknown2 *)(unaff_x25 + 0x163a) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x1638) != (uint4)*(uint2 *)(unaff_x25 + 0x1642)) {
        if ((uint4)puVar41[1] == (uint4)puVar41[2]) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1642) - (uint4)*(uint2 *)(unaff_x25 + 0x1638);
          iVar33 = (uint4)puVar41[2] - (uint4)puVar41[1];
          if (iVar33 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)-iVar33;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar39 = (uint8)iVar33;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar39;
              }
            }
            else {
              uVar25 = 0;
              if (uVar39 != 0) {
                uVar25 = (uVar34 + (int8)(iVar33 >> 1)) / uVar39;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,6);
      *(xunknown2 *)(unaff_x25 + 0x163c) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x162a) != (uint4)*(uint2 *)(unaff_x25 + 0x162c)) {
        if ((uint4)*puVar38 * 0x400 == (uint4)puVar38[1] * 0x400) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x162c) - (uint4)*(uint2 *)(unaff_x25 + 0x162a);
          uVar21 = (uint4)puVar38[1] * 0x400 + (uint4)*puVar38 * -0x400;
          if ((int4)uVar21 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)(int4)-uVar21;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)((-uVar21 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar34 = (uint8)(int4)uVar21;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (int8)(uVar39 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar34;
              }
            }
            else {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (uVar39 + (int8)((int4)uVar21 >> 1)) / uVar34;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,1,7);
      *(xunknown2 *)(unaff_x25 + 0x1630) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x162c) != (uint4)*(uint2 *)(unaff_x25 + 0x162e)) {
        if ((uint4)puVar38[2] * 0x400 == (uint4)puVar38[3] * 0x400) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x162e) - (uint4)*(uint2 *)(unaff_x25 + 0x162c);
          uVar21 = (uint4)puVar38[3] * 0x400 + (uint4)puVar38[2] * -0x400;
          if ((int4)uVar21 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)(int4)-uVar21;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)((-uVar21 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar34 = (uint8)(int4)uVar21;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (int8)(uVar39 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar34;
              }
            }
            else {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (uVar39 + (int8)((int4)uVar21 >> 1)) / uVar34;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,1,7);
      *(xunknown2 *)(unaff_x25 + 0x1632) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x1644) != (uint4)*(uint2 *)(unaff_x25 + 0x1646)) {
        if ((uint4)*puVar36 * 0x400 == (uint4)puVar36[1] * 0x400) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1646) - (uint4)*(uint2 *)(unaff_x25 + 0x1644);
          uVar21 = (uint4)puVar36[1] * 0x400 + (uint4)*puVar36 * -0x400;
          if ((int4)uVar21 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)(int4)-uVar21;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)((-uVar21 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar34 = (uint8)(int4)uVar21;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (int8)(uVar39 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar34;
              }
            }
            else {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (uVar39 + (int8)((int4)uVar21 >> 1)) / uVar34;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,1,7);
      *(xunknown2 *)(unaff_x25 + 0x164a) = xVar19;
      uVar25 = 0;
      if ((uint4)*(uint2 *)(unaff_x25 + 0x1646) != (uint4)*(uint2 *)(unaff_x25 + 0x1648)) {
        if ((uint4)puVar36[2] * 0x400 == (uint4)puVar36[3] * 0x400) {
          uVar25 = 0x7fffffff;
        }
        else {
          uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1648) - (uint4)*(uint2 *)(unaff_x25 + 0x1646);
          uVar21 = (uint4)puVar36[3] * 0x400 + (uint4)puVar36[2] * -0x400;
          if ((int4)uVar21 < 1) {
            uVar25 = -(uint8)(-uVar20 >> 0x1f);
            uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar22 = (int8)(int4)-uVar21;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)(uVar34 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar22;
              }
            }
            else {
              uVar25 = 0;
              if (iVar22 != 0) {
                uVar25 = (int8)((-uVar21 >> 1) + uVar34) / iVar22;
              }
            }
          }
          else {
            uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar34 = (uint8)(int4)uVar21;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (int8)(uVar39 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar34;
              }
            }
            else {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (uVar39 + (int8)((int4)uVar21 >> 1)) / uVar34;
              }
            }
          }
        }
      }
      xVar19 = func_0x00011d252ac0(uVar25,1,7);
      *(xunknown2 *)(unaff_x25 + 0x164c) = xVar19;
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
      uVar20 = *(uint4 *)(unaff_x19 + 0xa74);
joined_r0x00011d25b6e4:
      if (uVar20 == 7) {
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
      if ((uVar20 & 0xfffffff7) == 0) {
        func_0x00011d2629b0(xRam000000011d25dd30,9,iVar22,&xStack0000000000000088);
        if (*(char *)(unaff_x19 + 0xa71) == '\0') {
          xVar28 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x144a6);
        }
        else {
          xVar28 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x144ae);
        }
        *(xunknown1 *)(unaff_x25 + 0x2518) = xVar28;
        iVar22 = *(int8 *)(unaff_x21 + 0xae8);
        *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar22 + 0x144a8);
        cVar17 = *(char *)(iVar22 + 0x144aa);
        *(char *)(unaff_x25 + 0x251a) = cVar17;
      }
      else if (*(char *)(unaff_x19 + 10) == '\0') {
        if (*(char *)(unaff_x19 + 9) == '\0') {
          iVar24 = *(int8 *)(unaff_x21 + 0xae8);
          *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar24 + 0x12d82);
          *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar24 + 0x12d84);
          *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar24 + 0x12d86);
          func_0x00011d2629b0(xRam000000011d25dd48,7,iVar22,&xStack0000000000000088);
          cVar17 = *(char *)(unaff_x25 + 0x251a);
        }
        else {
          iVar24 = *(int8 *)(unaff_x21 + 0xae8);
          *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar24 + 0x12d8e);
          *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar24 + 0x12d84);
          *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar24 + 0x12d86);
          func_0x00011d2629b0(xRam000000011d25dd40,7,iVar22,&xStack0000000000000088);
          cVar17 = *(char *)(unaff_x25 + 0x251a);
        }
      }
      else {
        iVar24 = *(int8 *)(unaff_x21 + 0xae8);
        *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar24 + 0x12d88);
        *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar24 + 0x12d8a);
        *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar24 + 0x12d8c);
        func_0x00011d2629b0(xRam000000011d25dd38,7,iVar22,&xStack0000000000000088);
        cVar17 = *(char *)(unaff_x25 + 0x251a);
      }
      uVar2 = *in_stack_00000090;
      uVar3 = *in_stack_00000098;
      uVar4 = in_stack_00000090[1];
      uVar5 = in_stack_00000098[1];
      iVar7 = (int2)((uint8)in_stack_00000098[2] * (uint8)xStack0000000000000088._4_4_ +
                     (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[2] + 0x40000000 >> 0x1f);
      iVar33 = (int4)iVar7;
      iVar8 = (int2)((uint8)in_stack_00000098[3] * (uint8)xStack0000000000000088._4_4_ +
                     (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[3] + 0x40000000 >> 0x1f);
      iVar10 = (int4)iVar8;
      iVar9 = (int2)((uint8)in_stack_00000098[4] * (uint8)xStack0000000000000088._4_4_ +
                     (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[4] + 0x40000000 >> 0x1f);
      iVar11 = (int4)iVar9;
      iVar12 = (int4)(int2)((uint8)in_stack_00000098[5] * (uint8)xStack0000000000000088._4_4_ +
                            (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[5] + 0x40000000 >> 0x1f);
      uVar34 = (uint8)in_stack_00000098[6] * (uint8)xStack0000000000000088._4_4_ +
               (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[6] + 0x40000000 >> 0x1f;
      uVar20 = (uint4)uVar34 & 0xffff;
      *(int2 *)(unaff_x25 + 0x2530) = (int2)uVar34;
      *(int2 *)(unaff_x25 + 0x2532) =
           (int2)((uint8)in_stack_00000098[7] * (uint8)xStack0000000000000088._4_4_ +
                  (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[7] + 0x40000000 >> 0x1f);
      *(int2 *)(unaff_x25 + 0x2534) =
           (int2)((uint8)in_stack_00000098[8] * (uint8)xStack0000000000000088._4_4_ +
                  (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[8] + 0x40000000 >> 0x1f);
      *(int2 *)(unaff_x25 + 0x2536) =
           (int2)((uint8)in_stack_00000098[9] * (uint8)xStack0000000000000088._4_4_ +
                  (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[9] + 0x40000000 >> 0x1f);
      iVar18 = (int2)((uint8)uVar3 * (uint8)xStack0000000000000088._4_4_ +
                      (uint8)(uint4)xStack0000000000000088 * (uint8)uVar2 + 0x40000000 >> 0x1f);
      *(int2 *)(unaff_x25 + 0x251c) = iVar18;
      iVar6 = (int2)((uint8)uVar5 * (uint8)xStack0000000000000088._4_4_ +
                     (uint8)(uint4)xStack0000000000000088 * (uint8)uVar4 + 0x40000000 >> 0x1f);
      *(int2 *)(unaff_x25 + 0x251e) = iVar6;
      *(int2 *)(unaff_x25 + 0x2520) = iVar7;
      *(int2 *)(unaff_x25 + 0x2522) = iVar8;
      *(int2 *)(unaff_x25 + 0x2524) = iVar9;
      iVar13 = (int4)iVar18;
      iVar14 = (int4)iVar6;
      uVar25 = 0;
      if (cVar17 == '\0') {
        if (iVar13 != iVar14) {
          uVar25 = func_0x00011d253650();
        }
        xVar19 = func_0x00011d252ac0(uVar25,7,3);
        *(xunknown2 *)(unaff_x25 + 0x2526) = xVar19;
        xVar26 = 0;
        if (iVar33 != iVar14) {
          xVar26 = func_0x00011d253650(*(xunknown2 *)(unaff_x25 + 0x2530),*(xunknown2 *)(unaff_x25 + 0x2532),iVar14,
                                       iVar33);
        }
        xVar19 = func_0x00011d252ac0(xVar26,7,3);
        *(xunknown2 *)(unaff_x25 + 0x2528) = xVar19;
        uVar25 = 0;
        if (iVar33 != iVar10) {
          if ((uint4)*(uint2 *)(unaff_x25 + 0x2532) == (uint4)*(uint2 *)(unaff_x25 + 0x2534)) {
            uVar25 = 0x7fffffff;
          }
          else {
            uVar20 = iVar10 - iVar33;
            iVar33 = (uint4)*(uint2 *)(unaff_x25 + 0x2534) - (uint4)*(uint2 *)(unaff_x25 + 0x2532);
            if (iVar33 < 1) {
              uVar25 = -(uint8)(-uVar20 >> 0x1f);
              uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
              iVar22 = (int8)-iVar33;
              if ((int8)uVar25 < 0) {
                uVar25 = 0;
                if (iVar22 != 0) {
                  uVar25 = (int8)(uVar34 - (int8)(int4)((1U - iVar33 >> 1) - 1)) / iVar22;
                }
              }
              else {
                uVar25 = 0;
                if (iVar22 != 0) {
                  uVar25 = (int8)(((uint4)-iVar33 >> 1) + uVar34) / iVar22;
                }
              }
            }
            else {
              uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
              uVar34 = (uint8)iVar33;
              if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (int8)(uVar39 - (int8)(int4)((iVar33 + 1U >> 1) - 1)) / (int8)uVar34;
                }
              }
              else {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (uVar39 + (int8)(iVar33 >> 1)) / uVar34;
                }
              }
            }
          }
        }
        xVar19 = func_0x00011d252ac0(uVar25,7,3);
        *(xunknown2 *)(unaff_x25 + 0x252a) = xVar19;
        xVar26 = 0;
        if (iVar10 != iVar11) {
          xVar26 = func_0x00011d253650(*(xunknown2 *)(unaff_x25 + 0x2534),*(xunknown2 *)(unaff_x25 + 0x2536),iVar10,
                                       iVar11);
        }
        xVar19 = func_0x00011d252ac0(xVar26,7,3);
        *(xunknown2 *)(unaff_x25 + 0x252c) = xVar19;
        uVar2 = *(uint2 *)(unaff_x25 + 0x2536);
        uVar25 = 0;
        if (iVar11 != iVar12) {
          if (uVar2 == 0x3ff) {
            uVar25 = 0x7fffffff;
          }
          else {
            uVar20 = iVar12 - iVar11;
            iVar33 = 0x3ff - (uint4)uVar2;
            if (iVar33 == 0) {
              uVar21 = 0x7fffffff;
              if ((int4)uVar20 < 0) {
                uVar21 = 0x80000000;
              }
              uVar25 = (uint8)uVar21;
            }
            else if (iVar33 < 1) {
              uVar25 = -(uint8)(-uVar20 >> 0x1f);
              uVar39 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
              uVar34 = (uint8)-iVar33;
              if ((int8)uVar25 < 0) {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (int8)(uVar39 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar34;
                }
              }
              else {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (uVar39 + (int8)(-iVar33 >> 1)) / uVar34;
                }
              }
            }
            else {
              uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
              uVar34 = (uint8)iVar33;
              if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (int8)(uVar39 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar34;
                }
              }
              else {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (uVar39 + (int8)(iVar33 >> 1)) / uVar34;
                }
              }
            }
          }
        }
        xVar19 = func_0x00011d252ac0(uVar25,7,3);
        *(xunknown2 *)(unaff_x25 + 0x252e) = xVar19;
        *(xunknown2 *)(unaff_x25 + 0x2538) = 0x3ff;
        *(xunknown2 *)(unaff_x25 + 0x253a) = 0;
        *(xunknown2 *)(unaff_x20 + 0x80) = 0;
        cVar17 = *(char *)(unaff_x19 + 0x2c);
      }
      else {
        if (iVar13 != iVar14) {
          if ((uVar34 & 0xffff) == 0) {
            uVar25 = 0x7fffffff;
          }
          else {
            uVar25 = -(uint8)((uint4)(iVar14 - iVar13) >> 0x1f);
            uVar39 = uVar25 & 0xffff000000000000 | (uint8)(uint4)(iVar14 - iVar13) << 0x10;
            uVar34 = uVar34 & 0xffff;
            if ((int8)uVar25 < 0) {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = (int8)(uVar39 - (int8)(((int4)(uVar20 + 1) >> 1) + -1)) / (int8)uVar34;
              }
            }
            else {
              uVar25 = 0;
              if (uVar34 != 0) {
                uVar25 = ((uVar20 >> 1) + uVar39) / uVar34;
              }
            }
          }
        }
        xVar19 = func_0x00011d252ac0(uVar25,7,3);
        *(xunknown2 *)(unaff_x25 + 0x2526) = xVar19;
        uVar2 = *(uint2 *)(unaff_x25 + 0x2530);
        uVar25 = 0;
        if (iVar12 != iVar14) {
          if (uVar2 == 0x3ff) {
            uVar25 = 0x7fffffff;
          }
          else {
            uVar20 = iVar12 - iVar14;
            iVar12 = 0x3ff - (uint4)uVar2;
            if (iVar12 == 0) {
              uVar21 = 0x7fffffff;
              if ((int4)uVar20 < 0) {
                uVar21 = 0x80000000;
              }
              uVar25 = (uint8)uVar21;
            }
            else if (iVar12 < 1) {
              uVar25 = -(uint8)(-uVar20 >> 0x1f);
              uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
              uVar39 = (uint8)-iVar12;
              if ((int8)uVar25 < 0) {
                uVar25 = 0;
                if (uVar39 != 0) {
                  uVar25 = (int8)(uVar34 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar39;
                }
              }
              else {
                uVar25 = 0;
                if (uVar39 != 0) {
                  uVar25 = (uVar34 + (int8)(-iVar12 >> 1)) / uVar39;
                }
              }
            }
            else {
              uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
              uVar34 = (uint8)iVar12;
              if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (int8)(uVar39 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar34;
                }
              }
              else {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (uVar39 + (int8)(iVar12 >> 1)) / uVar34;
                }
              }
            }
          }
        }
        xVar19 = func_0x00011d252ac0(uVar25,7,3);
        *(xunknown2 *)(unaff_x25 + 0x2528) = xVar19;
        xVar26 = 0;
        if (iVar33 != iVar10) {
          xVar26 = func_0x00011d253650(0,*(xunknown2 *)(unaff_x25 + 0x2534),iVar33,iVar10);
        }
        xVar19 = func_0x00011d252ac0(xVar26,7,3);
        *(xunknown2 *)(unaff_x25 + 0x252a) = xVar19;
        uVar2 = *(uint2 *)(unaff_x25 + 0x2534);
        uVar25 = 0;
        if (iVar10 != iVar11) {
          if (uVar2 == 0x3ff) {
            uVar25 = 0x7fffffff;
          }
          else {
            uVar20 = iVar11 - iVar10;
            iVar33 = 0x3ff - (uint4)uVar2;
            if (iVar33 == 0) {
              uVar21 = 0x7fffffff;
              if ((int4)uVar20 < 0) {
                uVar21 = 0x80000000;
              }
              uVar25 = (uint8)uVar21;
            }
            else if (iVar33 < 1) {
              uVar25 = -(uint8)(-uVar20 >> 0x1f);
              uVar34 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
              uVar39 = (uint8)-iVar33;
              if ((int8)uVar25 < 0) {
                uVar25 = 0;
                if (uVar39 != 0) {
                  uVar25 = (int8)(uVar34 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar39;
                }
              }
              else {
                uVar25 = 0;
                if (uVar39 != 0) {
                  uVar25 = (uVar34 + (int8)(-iVar33 >> 1)) / uVar39;
                }
              }
            }
            else {
              uVar39 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
              uVar34 = (uint8)iVar33;
              if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (int8)(uVar39 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar34;
                }
              }
              else {
                uVar25 = 0;
                if (uVar34 != 0) {
                  uVar25 = (uVar39 + (int8)(iVar33 >> 1)) / uVar34;
                }
              }
            }
          }
        }
        xVar19 = func_0x00011d252ac0(uVar25,7,3);
        *(xunknown2 *)(unaff_x25 + 0x252c) = xVar19;
        *(xunknown2 *)(unaff_x25 + 0x252e) = xVar19;
        *(xunknown2 *)(unaff_x25 + 0x2538) = 0x3ff;
        *(xunknown2 *)(unaff_x25 + 0x253a) = 0;
        *(xunknown2 *)(unaff_x20 + 0x80) = 0;
        cVar17 = *(char *)(unaff_x19 + 0x2c);
      }
      if (cVar17 == '\x04') {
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
          (*(code *)((int8)*(int2 *)(iRam000000011d25dd50 + (uint8)*(uint1 *)(unaff_x19 + 0xf) * 2) * 4 + 0x11d25c534)
          )();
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
    uVar20 = (uint4)*(uint2 *)(unaff_x23 + unaff_x28 + 2);
    if (*(uint2 *)(unaff_x23 + unaff_x28) == uVar20) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      iVar22 = 0;
      goto code_r0x00011d25a600;
    }
    uVar21 = (uint4)*(uint2 *)(unaff_x24 + unaff_x28 + -2);
    if (uVar21 == *(uint2 *)(unaff_x24 + unaff_x28)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d25ab14:
      func_0x00011d3c1460(1);
      iVar22 = 0x1ff;
      goto code_r0x00011d25a600;
    }
    uVar20 = uVar20 - *(uint2 *)(unaff_x23 + unaff_x28);
    param_2 = *(uint2 *)(unaff_x24 + unaff_x28) - uVar21;
    if (0 < param_2) {
      uVar34 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
      uVar39 = (uint8)param_2;
      if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
        uVar25 = 0;
        if (uVar39 != 0) {
          uVar25 = (int8)(uVar34 - (int8)(int4)((param_2 + 1U >> 1) - 1)) / (int8)uVar39;
        }
      }
      else {
        uVar25 = 0;
        if (uVar39 != 0) {
          uVar25 = (uVar34 + (int8)(param_2 >> 1)) / uVar39;
        }
      }
      goto code_r0x00011d25a588;
    }
    uVar25 = -(uint8)(-uVar20 >> 0x1f);
    param_1 = uVar25 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
    param_5 = (int8)-param_2;
    if (-1 < (int8)uVar25) {
      uVar25 = 0;
      if (param_5 != 0) {
        uVar25 = (int8)(((uint4)-param_2 >> 1) + param_1) / param_5;
      }
      goto code_r0x00011d25a588;
    }
  } while( true );
}
