
int4 F_DCF340(void)

{
  int2 iVar1;
  xunknown8 xVar2;
  char *pcVar3;
  char cVar4;
  int4 iVar5;
  int4 iVar6;
  int4 iVar7;
  code *pcVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  xunknown8 xVar13;
  int8 iVar14;
  int8 unaff_x19;
  xunknown4 *unaff_x20;
  xunknown8 *pxVar15;
  int8 iVar16;
  int8 unaff_x22;
  xunknown4 unaff_w23;
  int4 unaff_w24;
  int8 unaff_x25;
  int8 unaff_x26;
  int8 iVar17;
  xunknown4 unaff_w28;
  xunknown8 in_stack_00000070;
  xunknown8 in_stack_00000080;
  int4 iStack0000000000000088;
  xunknown4 xStack000000000000008c;
  uint4 in_stack_00000090;
  xunknown8 xStack00000000000000c8;
  xunknown8 in_stack_000000d0;
  xunknown8 xStack00000000000000e0;
  xunknown8 xStack00000000000000f8;
  xunknown8 in_stack_00000100;
  xunknown4 in_stack_00000108;
  xunknown8 xStack0000000000000130;
  
  pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
  if (((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
      (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) {
    if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011d81cfc8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x42c);
    }
    iVar1 = *(int2 *)*pxRam000000011d81cd68;
    if (iVar1 != -1) {
      *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
    }
  }
  iVar7 = func_0x00011d728350();
  if (iVar7 == 0) {
    iVar7 = func_0x00011d715030();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4a0) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d805620:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
            (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar15 & 2) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
          iVar7 = *(int4 *)(iVar17 + 0x4a0);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81ceb0,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x436,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4a0);
        if (iVar7 != 0) goto code_r0x00011d805620;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x436,xRam000000011d81ceb8,xVar13);
    }
    iVar7 = func_0x00011d716cd0();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4a4) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d80586c:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if (((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
             (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) && ((*(uint2 *)*pxVar15 & 2) != 0))
           && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          iVar7 = *(int4 *)(iVar17 + 0x4a4);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cec0,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x43c,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4a4);
        if (iVar7 != 0) goto code_r0x00011d80586c;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x43c,xRam000000011d81cec8,xVar13);
    }
    iVar7 = func_0x00011d719050();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4a8) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d805ab8:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
            (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar15 & 2) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
          iVar7 = *(int4 *)(iVar17 + 0x4a8);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81ced0,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x442,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4a8);
        if (iVar7 != 0) goto code_r0x00011d805ab8;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x442,xRam000000011d81ced8,xVar13);
    }
    iVar7 = func_0x00011d71e910();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4ac) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d805cf8:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
            (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar15 & 2) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
          iVar7 = *(int4 *)(iVar17 + 0x4ac);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cee0,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x448,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4ac);
        if (iVar7 != 0) goto code_r0x00011d805cf8;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x448,xRam000000011d81cee8,xVar13);
    }
    iVar7 = func_0x00011d7188b0();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4b0) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d805f38:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if (((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
             (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) && ((*(uint2 *)*pxVar15 & 2) != 0))
           && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          iVar7 = *(int4 *)(iVar17 + 0x4b0);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cef0,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x44e,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4b0);
        if (iVar7 != 0) goto code_r0x00011d805f38;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x44e,xRam000000011d81cef8,xVar13);
    }
    iVar7 = func_0x00011d724e80();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4b4) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d806174:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
        {
          iVar7 = *(int4 *)(iVar17 + 0x4b4);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cf00,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x454,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4b4);
        if (iVar7 != 0) goto code_r0x00011d806174;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x454,xRam000000011d81cf08,xVar13);
    }
    iVar7 = func_0x00011d72e290();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4b8) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d8063b0:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
        {
          iVar7 = *(int4 *)(iVar17 + 0x4b8);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cf10,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x45a,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4b8);
        if (iVar7 != 0) goto code_r0x00011d8063b0;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x45a,xRam000000011d81cf18,xVar13);
    }
    iVar7 = func_0x00011d719530();
    iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
    *(int4 *)(iVar17 + 0x4bc) = iVar7;
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
code_r0x00011d8065ec:
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
            ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
        {
          iVar7 = *(int4 *)(iVar17 + 0x4bc);
          if (iVar7 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cf20,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x460,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar7 = *(int4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x4bc);
        if (iVar7 != 0) goto code_r0x00011d8065ec;
        xVar13 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x460,xRam000000011d81cf28,xVar13);
    }
    uVar9 = *puRam000000011d81cf30;
    *puRam000000011d81cf30 = uVar9 + 1;
    if (1 < uVar9 + 1) {
      func_0x00011d7fde70();
    }
    iVar7 = func_0x00011da32e30(unaff_w28,0x800000,0x20,in_stack_00000080,0);
    if (iVar7 != 0xc) {
      if (*(char *)(unaff_x19 + 0x1c) != '\0') {
        pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
        if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
              (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
             (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))
             ) {
            (*pcVar8)(xRam000000011d81cda8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x46a,
                      xRam000000011d81cc00);
          }
          *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
          if (((*piRam000000011d81cdb8 == 8) &&
              (pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50), (*(uint2 *)*pxVar15 >> 0xc & 1) != 0)) &&
             (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
              (((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0 &&
                ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))))) {
            xVar13 = 0x46a;
            goto code_r0x00011d801904;
          }
        }
        goto code_r0x00011d8018ec;
      }
      *(xunknown1 *)(iRam000000011d81cdf0 + 0x10) = 1;
      func_0x00011d7fdf38();
      iVar7 = 0x33;
      goto code_r0x00011d8005e0;
    }
    pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
    if ((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
       ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0))))
    {
      if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d81cfd0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x474);
      }
      iVar1 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar1 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
      }
    }
    iVar7 = func_0x00011d405420(*(xunknown2 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 8));
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
            ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
        {
          if (iVar7 == 1) {
            xVar13 = xRam000000011d81cb30;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb28;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cb38;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cb40;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cb48;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cb50;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cb58;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cb60;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cb68;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cb70;
          }
          else if (iVar7 == 0x101) {
            xVar13 = xRam000000011d81cb78;
          }
          else if (iVar7 == 0x102) {
            xVar13 = xRam000000011d81cb80;
          }
          else if (iVar7 == 0x103) {
            xVar13 = xRam000000011d81cb88;
          }
          else {
            xVar13 = xRam000000011d81cb90;
            if (iVar7 != 0x104) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cfd8,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x480,xVar13,xRam000000011d81cbf8);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar7 == 1) {
        xVar13 = xRam000000011d81cb30;
      }
      else if (iVar7 == 2) {
        xVar13 = xRam000000011d81cb28;
      }
      else if (iVar7 == 3) {
        xVar13 = xRam000000011d81cb38;
      }
      else if (iVar7 == 4) {
        xVar13 = xRam000000011d81cb40;
      }
      else if (iVar7 == 5) {
        xVar13 = xRam000000011d81cb48;
      }
      else if (iVar7 == 6) {
        xVar13 = xRam000000011d81cb50;
      }
      else if (iVar7 == 7) {
        xVar13 = xRam000000011d81cb58;
      }
      else if (iVar7 == 8) {
        xVar13 = xRam000000011d81cb60;
      }
      else if (iVar7 == 9) {
        xVar13 = xRam000000011d81cb68;
      }
      else if (iVar7 == 10) {
        xVar13 = xRam000000011d81cb70;
      }
      else if (iVar7 == 0x101) {
        xVar13 = xRam000000011d81cb78;
      }
      else if (iVar7 == 0x102) {
        xVar13 = xRam000000011d81cb80;
      }
      else if (iVar7 == 0x103) {
        xVar13 = xRam000000011d81cb88;
      }
      else {
        xVar13 = xRam000000011d81cb90;
        if (iVar7 != 0x104) {
          xVar13 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x480,xRam000000011d81cfe0,xVar13,xRam000000011d81cbf8);
      iVar7 = 0xd;
      goto code_r0x00011d8005e0;
    }
    func_0x00011d7b5610(*(xunknown2 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 8));
    pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
    if ((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
       ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0))))
    {
      if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d81cfe8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x48a);
      }
      iVar1 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar1 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
      }
    }
    iVar7 = func_0x00011da32e30(unaff_w28,2,0,in_stack_00000080,0);
    pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
    if (*(char *)(unaff_x19 + 0x1c) != '\0') {
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
             (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
            ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
        {
          (*pcVar8)(xRam000000011d81cda8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x48e,
                    xRam000000011d81cc00);
        }
        *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
        if ((((*piRam000000011d81cdb8 == 8) &&
             (pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50), (*(uint2 *)*pxVar15 >> 0xc & 1) != 0)) &&
            (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
             ((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0 &&
              ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)))))) &&
           (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          xVar13 = 0x48e;
code_r0x00011d801904:
          (*pcVar8)(xRam000000011d81cdc0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,xVar13);
          iVar7 = 0xe;
          goto code_r0x00011d8005e0;
        }
      }
code_r0x00011d8018ec:
      iVar7 = 0xe;
      goto code_r0x00011d8005e0;
    }
    if (((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
        (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0))
    {
      if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d81cff0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x490);
      }
      iVar1 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar1 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
      }
    }
    if (iVar7 == 0xc) {
      if (*(char *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x7fc) == '\0') {
        iVar7 = func_0x00011da32e30(unaff_w28,1,0,in_stack_00000080,0);
        if (*(char *)(unaff_x19 + 0x1c) != '\0') {
          pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
          if ((*(uint2 *)*pxVar15 & 0x1000) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
               (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
                ))) {
              (*pcVar8)(xRam000000011d81cda8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x498,
                        xRam000000011d81cc00);
            }
            *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
            if (((((*piRam000000011d81cdb8 == 8) &&
                  (pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50), (*(uint2 *)*pxVar15 & 0x1000) != 0)) &&
                 ((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0)) &&
                ((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0 && ((*(uint2 *)*pxVar15 & 2) != 0))
                )) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              xVar13 = 0x498;
              goto code_r0x00011d801904;
            }
          }
          goto code_r0x00011d8018ec;
        }
        if ((iVar7 != 0xc) && (iVar7 = func_0x00011da46f40(), iVar7 != 0)) {
          *(xunknown1 *)(iRam000000011d81cdf0 + 0x10) = 1;
          func_0x00011d846360(0,1);
          pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
          if ((*(uint2 *)*pxRam000000011d81cff8 & 1) == 0) {
            if (((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) &&
                (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
               (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
                ))) {
              (*pcVar8)(xRam000000011d81d000,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x4a6);
            }
          }
          else {
            if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
              if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                  (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
                 (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 &&
                  (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
                (*pcVar8)(xRam000000011d81d000,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x4a4);
              }
              *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
            }
            func_0x00011ca37134(0,xRam000000011d81cd98,0x4a4,xRam000000011d81d008);
          }
          *(xunknown4 *)(unaff_x19 + 0x10) = 8;
          iVar7 = func_0x00011d82a090(0);
          if (iVar7 == 0) {
            iVar7 = 0x33;
          }
          else {
            pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
            if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
              if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                   (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
                  ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) &&
                 (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
                if (iVar7 == 1) {
                  xVar13 = xRam000000011d81cba0;
                }
                else if (iVar7 == 2) {
                  xVar13 = xRam000000011d81cb98;
                }
                else if (iVar7 == 3) {
                  xVar13 = xRam000000011d81cba8;
                }
                else if (iVar7 == 4) {
                  xVar13 = xRam000000011d81cbb0;
                }
                else if (iVar7 == 5) {
                  xVar13 = xRam000000011d81cbb8;
                }
                else if (iVar7 == 6) {
                  xVar13 = xRam000000011d81cbc0;
                }
                else if (iVar7 == 7) {
                  xVar13 = xRam000000011d81cbc8;
                }
                else if (iVar7 == 8) {
                  xVar13 = xRam000000011d81cbd0;
                }
                else if (iVar7 == 9) {
                  xVar13 = xRam000000011d81cbd8;
                }
                else if (iVar7 == 10) {
                  xVar13 = xRam000000011d81cbe0;
                }
                else if (iVar7 == 0xb) {
                  xVar13 = xRam000000011d81cbe8;
                }
                else if (iVar7 == 0xc) {
                  xVar13 = xRam000000011d81cbf0;
                }
                else if (iVar7 == 0xd) {
                  xVar13 = xRam000000011d81cbf8;
                }
                else if (iVar7 == 0xe) {
                  xVar13 = xRam000000011d81cc00;
                }
                else if (iVar7 == 0xf) {
                  xVar13 = xRam000000011d81cc08;
                }
                else if (iVar7 == 0x10) {
                  xVar13 = xRam000000011d81cc10;
                }
                else if (iVar7 == 0x11) {
                  xVar13 = xRam000000011d81cc18;
                }
                else if (iVar7 == 0x12) {
                  xVar13 = xRam000000011d81cc20;
                }
                else if (iVar7 == 0x13) {
                  xVar13 = xRam000000011d81cc28;
                }
                else if (iVar7 == 0x14) {
                  xVar13 = xRam000000011d81cc30;
                }
                else if (iVar7 == 0x15) {
                  xVar13 = xRam000000011d81cc38;
                }
                else if (iVar7 == 0x16) {
                  xVar13 = xRam000000011d81cc40;
                }
                else if (iVar7 == 0x17) {
                  xVar13 = xRam000000011d81cc48;
                }
                else if (iVar7 == 0x18) {
                  xVar13 = xRam000000011d81cc50;
                }
                else if (iVar7 == 0x19) {
                  xVar13 = xRam000000011d81cc58;
                }
                else if (iVar7 == 0x1a) {
                  xVar13 = xRam000000011d81cc60;
                }
                else if (iVar7 == 0x1b) {
                  xVar13 = xRam000000011d81cc68;
                }
                else if (iVar7 == 0x1c) {
                  xVar13 = xRam000000011d81cc70;
                }
                else if (iVar7 == 0x1d) {
                  xVar13 = xRam000000011d81cc78;
                }
                else if (iVar7 == 0x1e) {
                  xVar13 = xRam000000011d81cc80;
                }
                else if (iVar7 == 0x1f) {
                  xVar13 = xRam000000011d81cc88;
                }
                else if (iVar7 == 0x20) {
                  xVar13 = xRam000000011d81cc90;
                }
                else if (iVar7 == 0x21) {
                  xVar13 = xRam000000011d81cc98;
                }
                else if (iVar7 == 0x22) {
                  xVar13 = xRam000000011d81cca0;
                }
                else if (iVar7 == 0x23) {
                  xVar13 = xRam000000011d81cca8;
                }
                else if (iVar7 == 0x24) {
                  xVar13 = xRam000000011d81ccb0;
                }
                else if (iVar7 == 0x25) {
                  xVar13 = xRam000000011d81ccb8;
                }
                else if (iVar7 == 0x26) {
                  xVar13 = xRam000000011d81ccc0;
                }
                else if (iVar7 == 0x27) {
                  xVar13 = xRam000000011d81ccc8;
                }
                else if (iVar7 == 0x28) {
                  xVar13 = xRam000000011d81ccd0;
                }
                else if (iVar7 == 0x29) {
                  xVar13 = xRam000000011d81ccd8;
                }
                else if (iVar7 == 0x2a) {
                  xVar13 = xRam000000011d81cce0;
                }
                else if (iVar7 == 0x2b) {
                  xVar13 = xRam000000011d81cce8;
                }
                else if (iVar7 == 0x2c) {
                  xVar13 = xRam000000011d81ccf0;
                }
                else if (iVar7 == 0x2d) {
                  xVar13 = xRam000000011d81ccf8;
                }
                else if (iVar7 == 0x2e) {
                  xVar13 = xRam000000011d81cd00;
                }
                else if (iVar7 == 0x2f) {
                  xVar13 = xRam000000011d81cd08;
                }
                else if (iVar7 == 0x30) {
                  xVar13 = xRam000000011d81cd10;
                }
                else if (iVar7 == 0x31) {
                  xVar13 = xRam000000011d81cd18;
                }
                else if (iVar7 == 0x32) {
                  xVar13 = xRam000000011d81cd20;
                }
                else if (iVar7 == 0x33) {
                  xVar13 = xRam000000011d81cd28;
                }
                else {
                  xVar13 = xRam000000011d81cd30;
                  if (iVar7 != 0x34) {
                    xVar13 = xRam000000011d81caf8;
                  }
                }
                (*pcVar8)(xRam000000011d81d010,
                          CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                          xRam000000011d81cd70,0x4b0,xVar13);
              }
              *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
            }
            if (iVar7 == 1) {
              xVar13 = xRam000000011d81cba0;
            }
            else if (iVar7 == 2) {
              xVar13 = xRam000000011d81cb98;
            }
            else if (iVar7 == 3) {
              xVar13 = xRam000000011d81cba8;
            }
            else if (iVar7 == 4) {
              xVar13 = xRam000000011d81cbb0;
            }
            else if (iVar7 == 5) {
              xVar13 = xRam000000011d81cbb8;
            }
            else if (iVar7 == 6) {
              xVar13 = xRam000000011d81cbc0;
            }
            else if (iVar7 == 7) {
              xVar13 = xRam000000011d81cbc8;
            }
            else if (iVar7 == 8) {
              xVar13 = xRam000000011d81cbd0;
            }
            else if (iVar7 == 9) {
              xVar13 = xRam000000011d81cbd8;
            }
            else if (iVar7 == 10) {
              xVar13 = xRam000000011d81cbe0;
            }
            else if (iVar7 == 0xb) {
              xVar13 = xRam000000011d81cbe8;
            }
            else if (iVar7 == 0xc) {
              xVar13 = xRam000000011d81cbf0;
            }
            else if (iVar7 == 0xd) {
              xVar13 = xRam000000011d81cbf8;
            }
            else if (iVar7 == 0xe) {
              xVar13 = xRam000000011d81cc00;
            }
            else if (iVar7 == 0xf) {
              xVar13 = xRam000000011d81cc08;
            }
            else if (iVar7 == 0x10) {
              xVar13 = xRam000000011d81cc10;
            }
            else if (iVar7 == 0x11) {
              xVar13 = xRam000000011d81cc18;
            }
            else if (iVar7 == 0x12) {
              xVar13 = xRam000000011d81cc20;
            }
            else if (iVar7 == 0x13) {
              xVar13 = xRam000000011d81cc28;
            }
            else if (iVar7 == 0x14) {
              xVar13 = xRam000000011d81cc30;
            }
            else if (iVar7 == 0x15) {
              xVar13 = xRam000000011d81cc38;
            }
            else if (iVar7 == 0x16) {
              xVar13 = xRam000000011d81cc40;
            }
            else if (iVar7 == 0x17) {
              xVar13 = xRam000000011d81cc48;
            }
            else if (iVar7 == 0x18) {
              xVar13 = xRam000000011d81cc50;
            }
            else if (iVar7 == 0x19) {
              xVar13 = xRam000000011d81cc58;
            }
            else if (iVar7 == 0x1a) {
              xVar13 = xRam000000011d81cc60;
            }
            else if (iVar7 == 0x1b) {
              xVar13 = xRam000000011d81cc68;
            }
            else if (iVar7 == 0x1c) {
              xVar13 = xRam000000011d81cc70;
            }
            else if (iVar7 == 0x1d) {
              xVar13 = xRam000000011d81cc78;
            }
            else if (iVar7 == 0x1e) {
              xVar13 = xRam000000011d81cc80;
            }
            else if (iVar7 == 0x1f) {
              xVar13 = xRam000000011d81cc88;
            }
            else if (iVar7 == 0x20) {
              xVar13 = xRam000000011d81cc90;
            }
            else if (iVar7 == 0x21) {
              xVar13 = xRam000000011d81cc98;
            }
            else if (iVar7 == 0x22) {
              xVar13 = xRam000000011d81cca0;
            }
            else if (iVar7 == 0x23) {
              xVar13 = xRam000000011d81cca8;
            }
            else if (iVar7 == 0x24) {
              xVar13 = xRam000000011d81ccb0;
            }
            else if (iVar7 == 0x25) {
              xVar13 = xRam000000011d81ccb8;
            }
            else if (iVar7 == 0x26) {
              xVar13 = xRam000000011d81ccc0;
            }
            else if (iVar7 == 0x27) {
              xVar13 = xRam000000011d81ccc8;
            }
            else if (iVar7 == 0x28) {
              xVar13 = xRam000000011d81ccd0;
            }
            else if (iVar7 == 0x29) {
              xVar13 = xRam000000011d81ccd8;
            }
            else if (iVar7 == 0x2a) {
              xVar13 = xRam000000011d81cce0;
            }
            else if (iVar7 == 0x2b) {
              xVar13 = xRam000000011d81cce8;
            }
            else if (iVar7 == 0x2c) {
              xVar13 = xRam000000011d81ccf0;
            }
            else if (iVar7 == 0x2d) {
              xVar13 = xRam000000011d81ccf8;
            }
            else if (iVar7 == 0x2e) {
              xVar13 = xRam000000011d81cd00;
            }
            else if (iVar7 == 0x2f) {
              xVar13 = xRam000000011d81cd08;
            }
            else if (iVar7 == 0x30) {
              xVar13 = xRam000000011d81cd10;
            }
            else if (iVar7 == 0x31) {
              xVar13 = xRam000000011d81cd18;
            }
            else if (iVar7 == 0x32) {
              xVar13 = xRam000000011d81cd20;
            }
            else if (iVar7 == 0x33) {
              xVar13 = xRam000000011d81cd28;
            }
            else {
              xVar13 = xRam000000011d81cd30;
              if (iVar7 != 0x34) {
                xVar13 = xRam000000011d81caf8;
              }
            }
            func_0x00011ca37134(0,xRam000000011d81cd98,0x4b0,xRam000000011d81d018,xVar13);
            iVar7 = 0x33;
          }
          goto code_r0x00011d8005e0;
        }
      }
    }
    else {
      iVar7 = func_0x00011da32e30(unaff_w28,1,0,in_stack_00000080,0);
      if (*(char *)(unaff_x19 + 0x1c) != '\0') {
        pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
        if ((*(uint2 *)*pxVar15 & 0x1000) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
              (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
             (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))
             ) {
            (*pcVar8)(xRam000000011d81cda8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x4bc,
                      xRam000000011d81cc00);
          }
          *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
          if (((*piRam000000011d81cdb8 == 8) &&
              (pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50), (*(uint2 *)*pxVar15 & 0x1000) != 0)) &&
             (((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0 &&
              (((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0 && ((*(uint2 *)*pxVar15 & 2) != 0))
               && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))))) {
            xVar13 = 0x4bc;
            goto code_r0x00011d801904;
          }
        }
        goto code_r0x00011d8018ec;
      }
      if (iVar7 == 0xc) {
        func_0x00011da32910(unaff_w28,0xfffffffd);
        xStack00000000000000c8._2_1_ = 1;
        xStack00000000000000c8._3_1_ = 1;
        func_0x00011d7fdc50(unaff_w28,(int8)&xStack00000000000000c8 + 2);
      }
      else {
        if (iVar7 != 0) {
          pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
          if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
               (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
                ))) {
              if (iVar7 == 1) {
                xVar13 = xRam000000011d81cba0;
              }
              else if (iVar7 == 2) {
                xVar13 = xRam000000011d81cb98;
              }
              else if (iVar7 == 3) {
                xVar13 = xRam000000011d81cba8;
              }
              else if (iVar7 == 4) {
                xVar13 = xRam000000011d81cbb0;
              }
              else if (iVar7 == 5) {
                xVar13 = xRam000000011d81cbb8;
              }
              else if (iVar7 == 6) {
                xVar13 = xRam000000011d81cbc0;
              }
              else if (iVar7 == 7) {
                xVar13 = xRam000000011d81cbc8;
              }
              else if (iVar7 == 8) {
                xVar13 = xRam000000011d81cbd0;
              }
              else if (iVar7 == 9) {
                xVar13 = xRam000000011d81cbd8;
              }
              else if (iVar7 == 10) {
                xVar13 = xRam000000011d81cbe0;
              }
              else if (iVar7 == 0xb) {
                xVar13 = xRam000000011d81cbe8;
              }
              else if (iVar7 == 0xd) {
                xVar13 = xRam000000011d81cbf8;
              }
              else if (iVar7 == 0xe) {
                xVar13 = xRam000000011d81cc00;
              }
              else if (iVar7 == 0xf) {
                xVar13 = xRam000000011d81cc08;
              }
              else if (iVar7 == 0x10) {
                xVar13 = xRam000000011d81cc10;
              }
              else if (iVar7 == 0x11) {
                xVar13 = xRam000000011d81cc18;
              }
              else if (iVar7 == 0x12) {
                xVar13 = xRam000000011d81cc20;
              }
              else if (iVar7 == 0x13) {
                xVar13 = xRam000000011d81cc28;
              }
              else if (iVar7 == 0x14) {
                xVar13 = xRam000000011d81cc30;
              }
              else if (iVar7 == 0x15) {
                xVar13 = xRam000000011d81cc38;
              }
              else if (iVar7 == 0x16) {
                xVar13 = xRam000000011d81cc40;
              }
              else if (iVar7 == 0x17) {
                xVar13 = xRam000000011d81cc48;
              }
              else if (iVar7 == 0x18) {
                xVar13 = xRam000000011d81cc50;
              }
              else if (iVar7 == 0x19) {
                xVar13 = xRam000000011d81cc58;
              }
              else if (iVar7 == 0x1a) {
                xVar13 = xRam000000011d81cc60;
              }
              else if (iVar7 == 0x1b) {
                xVar13 = xRam000000011d81cc68;
              }
              else if (iVar7 == 0x1c) {
                xVar13 = xRam000000011d81cc70;
              }
              else if (iVar7 == 0x1d) {
                xVar13 = xRam000000011d81cc78;
              }
              else if (iVar7 == 0x1e) {
                xVar13 = xRam000000011d81cc80;
              }
              else if (iVar7 == 0x1f) {
                xVar13 = xRam000000011d81cc88;
              }
              else if (iVar7 == 0x20) {
                xVar13 = xRam000000011d81cc90;
              }
              else if (iVar7 == 0x21) {
                xVar13 = xRam000000011d81cc98;
              }
              else if (iVar7 == 0x22) {
                xVar13 = xRam000000011d81cca0;
              }
              else if (iVar7 == 0x23) {
                xVar13 = xRam000000011d81cca8;
              }
              else if (iVar7 == 0x24) {
                xVar13 = xRam000000011d81ccb0;
              }
              else if (iVar7 == 0x25) {
                xVar13 = xRam000000011d81ccb8;
              }
              else if (iVar7 == 0x26) {
                xVar13 = xRam000000011d81ccc0;
              }
              else if (iVar7 == 0x27) {
                xVar13 = xRam000000011d81ccc8;
              }
              else if (iVar7 == 0x28) {
                xVar13 = xRam000000011d81ccd0;
              }
              else if (iVar7 == 0x29) {
                xVar13 = xRam000000011d81ccd8;
              }
              else if (iVar7 == 0x2a) {
                xVar13 = xRam000000011d81cce0;
              }
              else if (iVar7 == 0x2b) {
                xVar13 = xRam000000011d81cce8;
              }
              else if (iVar7 == 0x2c) {
                xVar13 = xRam000000011d81ccf0;
              }
              else if (iVar7 == 0x2d) {
                xVar13 = xRam000000011d81ccf8;
              }
              else if (iVar7 == 0x2e) {
                xVar13 = xRam000000011d81cd00;
              }
              else if (iVar7 == 0x2f) {
                xVar13 = xRam000000011d81cd08;
              }
              else if (iVar7 == 0x30) {
                xVar13 = xRam000000011d81cd10;
              }
              else if (iVar7 == 0x31) {
                xVar13 = xRam000000011d81cd18;
              }
              else if (iVar7 == 0x32) {
                xVar13 = xRam000000011d81cd20;
              }
              else if (iVar7 == 0x33) {
                xVar13 = xRam000000011d81cd28;
              }
              else {
                xVar13 = xRam000000011d81cd30;
                if (iVar7 != 0x34) {
                  xVar13 = xRam000000011d81caf8;
                }
              }
              (*pcVar8)(xRam000000011d81cd80,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                        xRam000000011d81cd70,0x4c8,xVar13);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x4c8,xRam000000011d81cd90,xVar13);
          goto code_r0x00011d8005e0;
        }
        pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
        if ((*(uint2 *)*pxRam000000011d81cff8 & 1) == 0) {
          if ((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) &&
             ((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0 &&
              (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
              )))) {
            xVar13 = xRam000000011d81cd48;
            if (in_stack_00000070._4_4_ != 3) {
              xVar13 = xRam000000011d81cd40;
            }
            (*pcVar8)(xRam000000011d81d020,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x4d5,xVar13);
          }
        }
        else {
          if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                 (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
                ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              xVar13 = xRam000000011d81cd48;
              if (in_stack_00000070._4_4_ != 3) {
                xVar13 = xRam000000011d81cd40;
              }
              (*pcVar8)(xRam000000011d81d020,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x4d3,xVar13);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          xVar13 = xRam000000011d81cd48;
          if (in_stack_00000070._4_4_ != 3) {
            xVar13 = xRam000000011d81cd40;
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x4d3,xRam000000011d81d028,xVar13);
        }
      }
    }
    *(char *)(iRam000000011d81cdf0 + 5) = *(char *)(iRam000000011d81cdf0 + 5) + '\x01';
    func_0x00011d829ba0(in_stack_00000070._4_4_,2);
    func_0x00011da349f0(7);
    if ((*(int8 *)(unaff_x19 + 0x48) != 0) && (*(int8 *)(unaff_x19 + 200) != 0)) {
      func_0x00011d72fe90(*(xunknown4 *)(*(int8 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x318) + 0xbd8),
                          *(int8 *)(unaff_x19 + 0x40) + 0xaf8,*(int8 *)(unaff_x19 + 0x40) + 0xba4,
                          &xStack00000000000000e0);
      **(xunknown4 **)(unaff_x19 + 200) = **(xunknown4 **)(unaff_x19 + 0x48);
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 200) + 4) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x48) + 4);
      func_0x00011ca370a4(*(int8 *)(unaff_x19 + 200) + 8,*(int8 *)(unaff_x19 + 0x48) + 0x10,0x178);
      uVar9 = (uint4)xStack00000000000000e0._2_2_;
      uVar11 = (uint4)(uint2)xStack00000000000000e0;
      *(uint4 *)(*(int8 *)(unaff_x19 + 200) + 0x164) = *(int4 *)(*(int8 *)(unaff_x19 + 200) + 0x164) + uVar11 + uVar9;
      uVar10 = (uint4)xStack00000000000000e0._6_2_;
      uVar12 = (uint4)xStack00000000000000e0._4_2_;
      *(uint4 *)(*(int8 *)(unaff_x19 + 200) + 0x168) = *(int4 *)(*(int8 *)(unaff_x19 + 200) + 0x168) + uVar12 + uVar10
      ;
      *(uint8 *)(*(int8 *)(unaff_x19 + 200) + 0x170) =
           CONCAT26(xStack00000000000000e0._6_2_,
                    CONCAT24(xStack00000000000000e0._4_2_,
                             CONCAT22(xStack00000000000000e0._2_2_,(uint2)xStack00000000000000e0)));
      func_0x00011ca370a4(*(int8 *)(unaff_x19 + 200) + 0x180,*(int8 *)(unaff_x19 + 0x48) + 0x188,0x178);
      *(uint4 *)(*(int8 *)(unaff_x19 + 200) + 0x2dc) = *(int4 *)(*(int8 *)(unaff_x19 + 200) + 0x2dc) + uVar11 + uVar9;
      *(uint4 *)(*(int8 *)(unaff_x19 + 200) + 0x2e0) = *(int4 *)(*(int8 *)(unaff_x19 + 200) + 0x2e0) + uVar12 + uVar10
      ;
      *(uint8 *)(*(int8 *)(unaff_x19 + 200) + 0x2e8) =
           CONCAT26(xStack00000000000000e0._6_2_,
                    CONCAT24(xStack00000000000000e0._4_2_,
                             CONCAT22(xStack00000000000000e0._2_2_,(uint2)xStack00000000000000e0)));
      iVar17 = *(int8 *)(unaff_x19 + 200);
      xVar13 = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x40) + 0xb00);
      *(xunknown8 *)(iVar17 + 0x2f8) = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x40) + 0xaf8);
      *(xunknown8 *)(iVar17 + 0x300) = xVar13;
      iVar17 = *(int8 *)(unaff_x19 + 200);
      xVar13 = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x40) + 0xb00);
      *(xunknown8 *)(iVar17 + 0x308) = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x40) + 0xaf8);
      *(xunknown8 *)(iVar17 + 0x310) = xVar13;
    }
    if ((*(int8 *)(unaff_x19 + 0x50) != 0) && (*(int8 *)(unaff_x19 + 0xd0) != 0)) {
      func_0x00011d72feb0(*(xunknown4 *)(*(int8 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x318) + 0xbd8),
                          &xStack00000000000000e0);
      **(xunknown4 **)(unaff_x19 + 0xd0) = **(xunknown4 **)(unaff_x19 + 0x50);
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xd0) + 4) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x50) + 4);
      iVar17 = *(int8 *)(unaff_x19 + 0x50);
      iVar14 = *(int8 *)(unaff_x19 + 0xd0);
      xVar13 = *(xunknown8 *)(iVar17 + 0x18);
      *(xunknown8 *)(iVar14 + 8) = *(xunknown8 *)(iVar17 + 0x10);
      *(xunknown8 *)(iVar14 + 0x10) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x28);
      *(xunknown8 *)(iVar14 + 0x18) = *(xunknown8 *)(iVar17 + 0x20);
      *(xunknown8 *)(iVar14 + 0x20) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x38);
      *(xunknown8 *)(iVar14 + 0x28) = *(xunknown8 *)(iVar17 + 0x30);
      *(xunknown8 *)(iVar14 + 0x30) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x48);
      *(xunknown8 *)(iVar14 + 0x38) = *(xunknown8 *)(iVar17 + 0x40);
      *(xunknown8 *)(iVar14 + 0x40) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x58);
      *(xunknown8 *)(iVar14 + 0x48) = *(xunknown8 *)(iVar17 + 0x50);
      *(xunknown8 *)(iVar14 + 0x50) = xVar13;
      *(xunknown8 *)(iVar14 + 0x58) = *(xunknown8 *)(iVar17 + 0x60);
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0x48) =
           *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0x48) +
           (uint4)(uint2)xStack00000000000000e0 + (uint4)xStack00000000000000e0._2_2_;
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0x4c) =
           *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0x4c) +
           (uint4)xStack00000000000000e0._4_2_ + (uint4)xStack00000000000000e0._6_2_;
      xVar2 = CONCAT26(xStack00000000000000e0._6_2_,
                       CONCAT24(xStack00000000000000e0._4_2_,
                                CONCAT22(xStack00000000000000e0._2_2_,(uint2)xStack00000000000000e0)));
      *(xunknown8 *)(*(int8 *)(unaff_x19 + 0xd0) + 0x50) = xVar2;
      iVar17 = *(int8 *)(unaff_x19 + 0x50);
      iVar14 = *(int8 *)(unaff_x19 + 0xd0);
      xVar13 = *(xunknown8 *)(iVar17 + 0x70);
      *(xunknown8 *)(iVar14 + 0x60) = *(xunknown8 *)(iVar17 + 0x68);
      *(xunknown8 *)(iVar14 + 0x68) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x80);
      *(xunknown8 *)(iVar14 + 0x70) = *(xunknown8 *)(iVar17 + 0x78);
      *(xunknown8 *)(iVar14 + 0x78) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x90);
      *(xunknown8 *)(iVar14 + 0x80) = *(xunknown8 *)(iVar17 + 0x88);
      *(xunknown8 *)(iVar14 + 0x88) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0xa0);
      *(xunknown8 *)(iVar14 + 0x90) = *(xunknown8 *)(iVar17 + 0x98);
      *(xunknown8 *)(iVar14 + 0x98) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0xb0);
      *(xunknown8 *)(iVar14 + 0xa0) = *(xunknown8 *)(iVar17 + 0xa8);
      *(xunknown8 *)(iVar14 + 0xa8) = xVar13;
      *(xunknown8 *)(iVar14 + 0xb0) = *(xunknown8 *)(iVar17 + 0xb8);
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0xa0) =
           *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0xa0) +
           (uint4)(uint2)xStack00000000000000e0 + (uint4)xStack00000000000000e0._2_2_;
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0xa4) =
           *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + 0xa4) +
           (uint4)xStack00000000000000e0._4_2_ + (uint4)xStack00000000000000e0._6_2_;
      *(xunknown8 *)(*(int8 *)(unaff_x19 + 0xd0) + 0xa8) = xVar2;
      iVar17 = *(int8 *)(unaff_x19 + 0xd0);
      xVar13 = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x40) + 0xb00);
      *(xunknown8 *)(iVar17 + 0xb8) = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x40) + 0xaf8);
      *(xunknown8 *)(iVar17 + 0xc0) = xVar13;
    }
    if ((*(int8 *)(unaff_x19 + 0x58) != 0) && (*(int8 *)(unaff_x19 + 0xd8) != 0)) {
      iVar16 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
      iVar17 = *(int8 *)(iVar16 + 0x318);
      func_0x00011d72fe90(*(xunknown4 *)(iVar17 + 0xbd8),iVar17 + 0xaf8,iVar17 + 0xba4,&xStack00000000000000e0);
      **(xunknown4 **)(unaff_x19 + 0xd8) = **(xunknown4 **)(unaff_x19 + 0x58);
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xd8) + 4) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x58) + 4);
      iVar17 = *(int8 *)(unaff_x19 + 0x58);
      iVar14 = *(int8 *)(unaff_x19 + 0xd8);
      xVar13 = *(xunknown8 *)(iVar17 + 0x18);
      *(xunknown8 *)(iVar14 + 8) = *(xunknown8 *)(iVar17 + 0x10);
      *(xunknown8 *)(iVar14 + 0x10) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x28);
      *(xunknown8 *)(iVar14 + 0x18) = *(xunknown8 *)(iVar17 + 0x20);
      *(xunknown8 *)(iVar14 + 0x20) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x38);
      *(xunknown8 *)(iVar14 + 0x28) = *(xunknown8 *)(iVar17 + 0x30);
      *(xunknown8 *)(iVar14 + 0x30) = xVar13;
      xVar13 = *(xunknown8 *)(iVar17 + 0x48);
      *(xunknown8 *)(iVar14 + 0x38) = *(xunknown8 *)(iVar17 + 0x40);
      *(xunknown8 *)(iVar14 + 0x40) = xVar13;
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd8) + 0x30) =
           *(int4 *)(*(int8 *)(iVar16 + 0x318) + 0xaf8) - (uint4)(uint2)xStack00000000000000e0;
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd8) + 0x34) =
           *(int4 *)(*(int8 *)(iVar16 + 0x318) + 0xafc) - (uint4)xStack00000000000000e0._4_2_;
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd8) + 0x38) =
           *(int4 *)(*(int8 *)(iVar16 + 0x318) + 0xb00) +
           (uint4)xStack00000000000000e0._2_2_ + (uint4)(uint2)xStack00000000000000e0;
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xd8) + 0x3c) =
           *(int4 *)(*(int8 *)(iVar16 + 0x318) + 0xb04) +
           (uint4)xStack00000000000000e0._6_2_ + (uint4)xStack00000000000000e0._4_2_;
    }
    if ((*(int8 *)(unaff_x19 + 0x60) != 0) && (*(int8 *)(unaff_x19 + 0xe0) != 0)) {
      func_0x00011d72feb0(*(xunknown4 *)(*(int8 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0x318) + 0xbd8),
                          &xStack00000000000000e0);
      **(xunknown4 **)(unaff_x19 + 0xe0) = **(xunknown4 **)(unaff_x19 + 0x60);
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xe0) + 4) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x60) + 4);
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xe0) + 8) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x60) + 0x10);
      *(xunknown8 *)(*(int8 *)(unaff_x19 + 0xe0) + 0x10) = *(xunknown8 *)(*(int8 *)(unaff_x19 + 0x60) + 0x18);
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xe0) + 0x18) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x60) + 0x20);
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xe0) + 0x1c) =
           (uint4)(xStack00000000000000e0._2_2_ >> 1) + (uint4)((uint2)xStack00000000000000e0 >> 1) +
           *(int4 *)(*(int8 *)(unaff_x19 + 0x60) + 0x24);
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xe0) + 0x20) =
           (uint4)(xStack00000000000000e0._6_2_ >> 1) + (uint4)(xStack00000000000000e0._4_2_ >> 1) +
           *(int4 *)(*(int8 *)(unaff_x19 + 0x60) + 0x28);
    }
    if ((*(int8 *)(unaff_x19 + 0x90) != 0) && (*(int8 *)(unaff_x19 + 0x110) != 0)) {
      iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
      func_0x00011d728140(*(xunknown8 *)(iVar17 + 0x368),*(xunknown8 *)(iVar17 + 1000));
    }
    iVar7 = func_0x00011d82a090(0);
    if (iVar7 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
            ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
        {
          if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81cd80,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x52b,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar7 == 1) {
        xVar13 = xRam000000011d81cba0;
      }
      else if (iVar7 == 2) {
        xVar13 = xRam000000011d81cb98;
      }
      else if (iVar7 == 3) {
        xVar13 = xRam000000011d81cba8;
      }
      else if (iVar7 == 4) {
        xVar13 = xRam000000011d81cbb0;
      }
      else if (iVar7 == 5) {
        xVar13 = xRam000000011d81cbb8;
      }
      else if (iVar7 == 6) {
        xVar13 = xRam000000011d81cbc0;
      }
      else if (iVar7 == 7) {
        xVar13 = xRam000000011d81cbc8;
      }
      else if (iVar7 == 8) {
        xVar13 = xRam000000011d81cbd0;
      }
      else if (iVar7 == 9) {
        xVar13 = xRam000000011d81cbd8;
      }
      else if (iVar7 == 10) {
        xVar13 = xRam000000011d81cbe0;
      }
      else if (iVar7 == 0xb) {
        xVar13 = xRam000000011d81cbe8;
      }
      else if (iVar7 == 0xc) {
        xVar13 = xRam000000011d81cbf0;
      }
      else if (iVar7 == 0xd) {
        xVar13 = xRam000000011d81cbf8;
      }
      else if (iVar7 == 0xe) {
        xVar13 = xRam000000011d81cc00;
      }
      else if (iVar7 == 0xf) {
        xVar13 = xRam000000011d81cc08;
      }
      else if (iVar7 == 0x10) {
        xVar13 = xRam000000011d81cc10;
      }
      else if (iVar7 == 0x11) {
        xVar13 = xRam000000011d81cc18;
      }
      else if (iVar7 == 0x12) {
        xVar13 = xRam000000011d81cc20;
      }
      else if (iVar7 == 0x13) {
        xVar13 = xRam000000011d81cc28;
      }
      else if (iVar7 == 0x14) {
        xVar13 = xRam000000011d81cc30;
      }
      else if (iVar7 == 0x15) {
        xVar13 = xRam000000011d81cc38;
      }
      else if (iVar7 == 0x16) {
        xVar13 = xRam000000011d81cc40;
      }
      else if (iVar7 == 0x17) {
        xVar13 = xRam000000011d81cc48;
      }
      else if (iVar7 == 0x18) {
        xVar13 = xRam000000011d81cc50;
      }
      else if (iVar7 == 0x19) {
        xVar13 = xRam000000011d81cc58;
      }
      else if (iVar7 == 0x1a) {
        xVar13 = xRam000000011d81cc60;
      }
      else if (iVar7 == 0x1b) {
        xVar13 = xRam000000011d81cc68;
      }
      else if (iVar7 == 0x1c) {
        xVar13 = xRam000000011d81cc70;
      }
      else if (iVar7 == 0x1d) {
        xVar13 = xRam000000011d81cc78;
      }
      else if (iVar7 == 0x1e) {
        xVar13 = xRam000000011d81cc80;
      }
      else if (iVar7 == 0x1f) {
        xVar13 = xRam000000011d81cc88;
      }
      else if (iVar7 == 0x20) {
        xVar13 = xRam000000011d81cc90;
      }
      else if (iVar7 == 0x21) {
        xVar13 = xRam000000011d81cc98;
      }
      else if (iVar7 == 0x22) {
        xVar13 = xRam000000011d81cca0;
      }
      else if (iVar7 == 0x23) {
        xVar13 = xRam000000011d81cca8;
      }
      else if (iVar7 == 0x24) {
        xVar13 = xRam000000011d81ccb0;
      }
      else if (iVar7 == 0x25) {
        xVar13 = xRam000000011d81ccb8;
      }
      else if (iVar7 == 0x26) {
        xVar13 = xRam000000011d81ccc0;
      }
      else if (iVar7 == 0x27) {
        xVar13 = xRam000000011d81ccc8;
      }
      else if (iVar7 == 0x28) {
        xVar13 = xRam000000011d81ccd0;
      }
      else if (iVar7 == 0x29) {
        xVar13 = xRam000000011d81ccd8;
      }
      else if (iVar7 == 0x2a) {
        xVar13 = xRam000000011d81cce0;
      }
      else if (iVar7 == 0x2b) {
        xVar13 = xRam000000011d81cce8;
      }
      else if (iVar7 == 0x2c) {
        xVar13 = xRam000000011d81ccf0;
      }
      else if (iVar7 == 0x2d) {
        xVar13 = xRam000000011d81ccf8;
      }
      else if (iVar7 == 0x2e) {
        xVar13 = xRam000000011d81cd00;
      }
      else if (iVar7 == 0x2f) {
        xVar13 = xRam000000011d81cd08;
      }
      else if (iVar7 == 0x30) {
        xVar13 = xRam000000011d81cd10;
      }
      else if (iVar7 == 0x31) {
        xVar13 = xRam000000011d81cd18;
      }
      else if (iVar7 == 0x32) {
        xVar13 = xRam000000011d81cd20;
      }
      else if (iVar7 == 0x33) {
        xVar13 = xRam000000011d81cd28;
      }
      else {
        xVar13 = xRam000000011d81cd30;
        if (iVar7 != 0x34) {
          xVar13 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x52b,xRam000000011d81cd90,xVar13);
      goto code_r0x00011d800050;
    }
    pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
    if ((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
       ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0))))
    {
      if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d81d030,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x531);
      }
      iVar1 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar1 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
      }
    }
    iVar7 = func_0x00011da32e30(unaff_w28,0x800001,0x21,in_stack_00000080,1000);
    pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
    if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) {
      if (iVar7 != 0) goto code_r0x00011d807658;
      if ((xStack00000000000000c8._4_4_ >> 0x17 & 1) != 0) goto code_r0x00011d807838;
code_r0x00011d807940:
      iVar7 = func_0x00011da32e30(unaff_w28,2,0x20,in_stack_00000080,1000);
      if (iVar7 == 0) {
        pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
        if ((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
           ((*(int2 *)*pxRam000000011d81cd68 != 0 &&
            (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)))) {
          if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
          {
            (*pcVar8)(xRam000000011d81cff0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x54f);
          }
          iVar1 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar1 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
          }
        }
        if ((iStack0000000000000088 == 0) &&
           (func_0x00011d829f50(xStack000000000000008c,&xStack0000000000000130), 1 < xStack0000000000000130._4_4_ - 1U
           )) {
          func_0x00011d7fdcc0(0);
        }
        xStack00000000000000c8._2_1_ = 1;
        xStack00000000000000c8._3_1_ = 1;
        func_0x00011d7fdc50(unaff_w28,(int8)&xStack00000000000000c8 + 2);
        iVar7 = func_0x00011da32e30(unaff_w28,0x2000001,1,in_stack_00000080,1000);
        if (iVar7 == 0) {
          if ((xStack00000000000000c8._4_4_ >> 0x19 & 1) == 0) goto code_r0x00011d807bfc;
          func_0x00011d829ba0(in_stack_00000070._4_4_,3);
          func_0x00011da31390(unaff_w23,unaff_w24 + 2);
          iVar17 = *(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18;
          *(char *)(iVar17 + 0x14) = *(char *)(iVar17 + 0x14) + -1;
          uVar9 = 0;
code_r0x00011d807edc:
          iVar7 = func_0x00011da32e30(unaff_w28,in_stack_00000090 | 2,0x21,in_stack_00000080,1000);
          if (iVar7 == 0) {
            uVar9 = uVar9 | xStack00000000000000c8._4_4_;
            if (*(char *)(unaff_x19 + 0x1c) == '\0') {
              do {
                iVar7 = func_0x00011d78f2c0();
                if (iVar7 != 0) {
                  pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
                  if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
                        ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) &&
                       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
                      if (iVar7 == 1) {
                        xVar13 = xRam000000011d81cba0;
                      }
                      else if (iVar7 == 2) {
                        xVar13 = xRam000000011d81cb98;
                      }
                      else if (iVar7 == 3) {
                        xVar13 = xRam000000011d81cba8;
                      }
                      else if (iVar7 == 4) {
                        xVar13 = xRam000000011d81cbb0;
                      }
                      else if (iVar7 == 5) {
                        xVar13 = xRam000000011d81cbb8;
                      }
                      else if (iVar7 == 6) {
                        xVar13 = xRam000000011d81cbc0;
                      }
                      else if (iVar7 == 7) {
                        xVar13 = xRam000000011d81cbc8;
                      }
                      else if (iVar7 == 8) {
                        xVar13 = xRam000000011d81cbd0;
                      }
                      else if (iVar7 == 9) {
                        xVar13 = xRam000000011d81cbd8;
                      }
                      else if (iVar7 == 10) {
                        xVar13 = xRam000000011d81cbe0;
                      }
                      else if (iVar7 == 0xb) {
                        xVar13 = xRam000000011d81cbe8;
                      }
                      else if (iVar7 == 0xc) {
                        xVar13 = xRam000000011d81cbf0;
                      }
                      else if (iVar7 == 0xd) {
                        xVar13 = xRam000000011d81cbf8;
                      }
                      else if (iVar7 == 0xe) {
                        xVar13 = xRam000000011d81cc00;
                      }
                      else if (iVar7 == 0xf) {
                        xVar13 = xRam000000011d81cc08;
                      }
                      else if (iVar7 == 0x10) {
                        xVar13 = xRam000000011d81cc10;
                      }
                      else if (iVar7 == 0x11) {
                        xVar13 = xRam000000011d81cc18;
                      }
                      else if (iVar7 == 0x12) {
                        xVar13 = xRam000000011d81cc20;
                      }
                      else if (iVar7 == 0x13) {
                        xVar13 = xRam000000011d81cc28;
                      }
                      else if (iVar7 == 0x14) {
                        xVar13 = xRam000000011d81cc30;
                      }
                      else if (iVar7 == 0x15) {
                        xVar13 = xRam000000011d81cc38;
                      }
                      else if (iVar7 == 0x16) {
                        xVar13 = xRam000000011d81cc40;
                      }
                      else if (iVar7 == 0x17) {
                        xVar13 = xRam000000011d81cc48;
                      }
                      else if (iVar7 == 0x18) {
                        xVar13 = xRam000000011d81cc50;
                      }
                      else if (iVar7 == 0x19) {
                        xVar13 = xRam000000011d81cc58;
                      }
                      else if (iVar7 == 0x1a) {
                        xVar13 = xRam000000011d81cc60;
                      }
                      else if (iVar7 == 0x1b) {
                        xVar13 = xRam000000011d81cc68;
                      }
                      else if (iVar7 == 0x1c) {
                        xVar13 = xRam000000011d81cc70;
                      }
                      else if (iVar7 == 0x1d) {
                        xVar13 = xRam000000011d81cc78;
                      }
                      else if (iVar7 == 0x1e) {
                        xVar13 = xRam000000011d81cc80;
                      }
                      else if (iVar7 == 0x1f) {
                        xVar13 = xRam000000011d81cc88;
                      }
                      else if (iVar7 == 0x20) {
                        xVar13 = xRam000000011d81cc90;
                      }
                      else if (iVar7 == 0x21) {
                        xVar13 = xRam000000011d81cc98;
                      }
                      else if (iVar7 == 0x22) {
                        xVar13 = xRam000000011d81cca0;
                      }
                      else if (iVar7 == 0x23) {
                        xVar13 = xRam000000011d81cca8;
                      }
                      else if (iVar7 == 0x24) {
                        xVar13 = xRam000000011d81ccb0;
                      }
                      else if (iVar7 == 0x25) {
                        xVar13 = xRam000000011d81ccb8;
                      }
                      else if (iVar7 == 0x26) {
                        xVar13 = xRam000000011d81ccc0;
                      }
                      else if (iVar7 == 0x27) {
                        xVar13 = xRam000000011d81ccc8;
                      }
                      else if (iVar7 == 0x28) {
                        xVar13 = xRam000000011d81ccd0;
                      }
                      else if (iVar7 == 0x29) {
                        xVar13 = xRam000000011d81ccd8;
                      }
                      else if (iVar7 == 0x2a) {
                        xVar13 = xRam000000011d81cce0;
                      }
                      else if (iVar7 == 0x2b) {
                        xVar13 = xRam000000011d81cce8;
                      }
                      else if (iVar7 == 0x2c) {
                        xVar13 = xRam000000011d81ccf0;
                      }
                      else if (iVar7 == 0x2d) {
                        xVar13 = xRam000000011d81ccf8;
                      }
                      else if (iVar7 == 0x2e) {
                        xVar13 = xRam000000011d81cd00;
                      }
                      else if (iVar7 == 0x2f) {
                        xVar13 = xRam000000011d81cd08;
                      }
                      else if (iVar7 == 0x30) {
                        xVar13 = xRam000000011d81cd10;
                      }
                      else if (iVar7 == 0x31) {
                        xVar13 = xRam000000011d81cd18;
                      }
                      else if (iVar7 == 0x32) {
                        xVar13 = xRam000000011d81cd20;
                      }
                      else if (iVar7 == 0x33) {
                        xVar13 = xRam000000011d81cd28;
                      }
                      else {
                        xVar13 = xRam000000011d81cd30;
                        if (iVar7 != 0x34) {
                          xVar13 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar8)(xRam000000011d81d060,
                                CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                                xRam000000011d81cd70,0x5d4,xVar13,in_stack_00000090,uVar9);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  if (iVar7 == 1) {
                    xVar13 = xRam000000011d81cba0;
                  }
                  else if (iVar7 == 2) {
                    xVar13 = xRam000000011d81cb98;
                  }
                  else if (iVar7 == 3) {
                    xVar13 = xRam000000011d81cba8;
                  }
                  else if (iVar7 == 4) {
                    xVar13 = xRam000000011d81cbb0;
                  }
                  else if (iVar7 == 5) {
                    xVar13 = xRam000000011d81cbb8;
                  }
                  else if (iVar7 == 6) {
                    xVar13 = xRam000000011d81cbc0;
                  }
                  else if (iVar7 == 7) {
                    xVar13 = xRam000000011d81cbc8;
                  }
                  else if (iVar7 == 8) {
                    xVar13 = xRam000000011d81cbd0;
                  }
                  else if (iVar7 == 9) {
                    xVar13 = xRam000000011d81cbd8;
                  }
                  else if (iVar7 == 10) {
                    xVar13 = xRam000000011d81cbe0;
                  }
                  else if (iVar7 == 0xb) {
                    xVar13 = xRam000000011d81cbe8;
                  }
                  else if (iVar7 == 0xc) {
                    xVar13 = xRam000000011d81cbf0;
                  }
                  else if (iVar7 == 0xd) {
                    xVar13 = xRam000000011d81cbf8;
                  }
                  else if (iVar7 == 0xe) {
                    xVar13 = xRam000000011d81cc00;
                  }
                  else if (iVar7 == 0xf) {
                    xVar13 = xRam000000011d81cc08;
                  }
                  else if (iVar7 == 0x10) {
                    xVar13 = xRam000000011d81cc10;
                  }
                  else if (iVar7 == 0x11) {
                    xVar13 = xRam000000011d81cc18;
                  }
                  else if (iVar7 == 0x12) {
                    xVar13 = xRam000000011d81cc20;
                  }
                  else if (iVar7 == 0x13) {
                    xVar13 = xRam000000011d81cc28;
                  }
                  else if (iVar7 == 0x14) {
                    xVar13 = xRam000000011d81cc30;
                  }
                  else if (iVar7 == 0x15) {
                    xVar13 = xRam000000011d81cc38;
                  }
                  else if (iVar7 == 0x16) {
                    xVar13 = xRam000000011d81cc40;
                  }
                  else if (iVar7 == 0x17) {
                    xVar13 = xRam000000011d81cc48;
                  }
                  else if (iVar7 == 0x18) {
                    xVar13 = xRam000000011d81cc50;
                  }
                  else if (iVar7 == 0x19) {
                    xVar13 = xRam000000011d81cc58;
                  }
                  else if (iVar7 == 0x1a) {
                    xVar13 = xRam000000011d81cc60;
                  }
                  else if (iVar7 == 0x1b) {
                    xVar13 = xRam000000011d81cc68;
                  }
                  else if (iVar7 == 0x1c) {
                    xVar13 = xRam000000011d81cc70;
                  }
                  else if (iVar7 == 0x1d) {
                    xVar13 = xRam000000011d81cc78;
                  }
                  else if (iVar7 == 0x1e) {
                    xVar13 = xRam000000011d81cc80;
                  }
                  else if (iVar7 == 0x1f) {
                    xVar13 = xRam000000011d81cc88;
                  }
                  else if (iVar7 == 0x20) {
                    xVar13 = xRam000000011d81cc90;
                  }
                  else if (iVar7 == 0x21) {
                    xVar13 = xRam000000011d81cc98;
                  }
                  else if (iVar7 == 0x22) {
                    xVar13 = xRam000000011d81cca0;
                  }
                  else if (iVar7 == 0x23) {
                    xVar13 = xRam000000011d81cca8;
                  }
                  else if (iVar7 == 0x24) {
                    xVar13 = xRam000000011d81ccb0;
                  }
                  else if (iVar7 == 0x25) {
                    xVar13 = xRam000000011d81ccb8;
                  }
                  else if (iVar7 == 0x26) {
                    xVar13 = xRam000000011d81ccc0;
                  }
                  else if (iVar7 == 0x27) {
                    xVar13 = xRam000000011d81ccc8;
                  }
                  else if (iVar7 == 0x28) {
                    xVar13 = xRam000000011d81ccd0;
                  }
                  else if (iVar7 == 0x29) {
                    xVar13 = xRam000000011d81ccd8;
                  }
                  else if (iVar7 == 0x2a) {
                    xVar13 = xRam000000011d81cce0;
                  }
                  else if (iVar7 == 0x2b) {
                    xVar13 = xRam000000011d81cce8;
                  }
                  else if (iVar7 == 0x2c) {
                    xVar13 = xRam000000011d81ccf0;
                  }
                  else if (iVar7 == 0x2d) {
                    xVar13 = xRam000000011d81ccf8;
                  }
                  else if (iVar7 == 0x2e) {
                    xVar13 = xRam000000011d81cd00;
                  }
                  else if (iVar7 == 0x2f) {
                    xVar13 = xRam000000011d81cd08;
                  }
                  else if (iVar7 == 0x30) {
                    xVar13 = xRam000000011d81cd10;
                  }
                  else if (iVar7 == 0x31) {
                    xVar13 = xRam000000011d81cd18;
                  }
                  else if (iVar7 == 0x32) {
                    xVar13 = xRam000000011d81cd20;
                  }
                  else if (iVar7 == 0x33) {
                    xVar13 = xRam000000011d81cd28;
                  }
                  else {
                    xVar13 = xRam000000011d81cd30;
                    if (iVar7 != 0x34) {
                      xVar13 = xRam000000011d81caf8;
                    }
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x5d4,xRam000000011d81d068,xVar13,in_stack_00000090,uVar9
                                     );
                  goto code_r0x00011d800050;
                }
                if ((in_stack_00000090 & (uVar9 ^ 0xffffffff)) == 0) {
                  xStack00000000000000c8._4_4_ = 0;
                  if (*(int8 *)(unaff_x19 + 0x68) != 0) {
                    xStack00000000000000c8._4_4_ = 0x80;
                  }
                  if (*(int8 *)(unaff_x19 + 0x78) != 0) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x200;
                  }
                  if (((*(int8 *)(unaff_x19 + 0x88) != 0) &&
                      (*(char *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18 + 0xa10) != '\0')) &&
                     ((*(int8 *)(unaff_x19 + 0x188) != 0 && (*(int8 *)(*(int8 *)(unaff_x19 + 0x188) + 8) != 0)))) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x800;
                  }
                  if (*(int8 *)(unaff_x19 + 0x98) != 0) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x1000;
                  }
                  if (*(int8 *)(unaff_x19 + 0xa0) != 0) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x2000;
                  }
                  if (*(int8 *)(unaff_x19 + 0xa8) != 0) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x4000;
                  }
                  if (*(int8 *)(unaff_x19 + 0xb0) != 0) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x8000;
                  }
                  if (((*(int8 *)(unaff_x19 + 0xb8) != 0) && (*(int8 *)(unaff_x19 + 0x1b8) != 0)) &&
                     (*(int8 *)(*(int8 *)(unaff_x19 + 0x1b8) + 8) != 0)) {
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x10000;
                  }
                  iVar17 = *(int8 *)(unaff_x19 + 0xc0);
                  if (iVar17 == 0) {
code_r0x00011d808d18:
                    if (*(int8 *)(unaff_x19 + 0x90) != 0) {
code_r0x00011d808cb4:
                      xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x20000;
                      goto code_r0x00011d808cbc;
                    }
                    if (xStack00000000000000c8._4_4_ != 0) goto code_r0x00011d808cbc;
                  }
                  else {
                    if (((*(int4 *)(iVar17 + 0x14) != 0) && (*(int4 *)(iVar17 + 0x18) != 0)) &&
                       ((*(uint4 *)(iVar17 + 8) & 1) != 0)) {
                      xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x80000;
                    }
                    if (((((*(int4 *)(iVar17 + 0x24) == 0) || (*(int4 *)(iVar17 + 0x28) == 0)) &&
                         ((*(int4 *)(iVar17 + 0x34) == 0 || (*(int4 *)(iVar17 + 0x38) == 0)))) &&
                        ((*(int4 *)(iVar17 + 0x44) == 0 || (*(int4 *)(iVar17 + 0x48) == 0)))) ||
                       ((*(uint4 *)(iVar17 + 8) & 0x1e) == 0)) goto code_r0x00011d808d18;
                    xStack00000000000000c8._4_4_ = xStack00000000000000c8._4_4_ | 0x100000;
                    if (*(int8 *)(unaff_x19 + 0x90) != 0) goto code_r0x00011d808cb4;
code_r0x00011d808cbc:
                    iVar7 = func_0x00011d78f2c0();
                  }
                  *(char *)(iRam000000011d81cdf0 + 6) = *(char *)(iRam000000011d81cdf0 + 6) + '\x01';
                  func_0x00011da31390(unaff_w23,unaff_w24 + 3);
                  if (iStack0000000000000088 == 0) {
                    func_0x00011da32e30(unaff_w28,0x200000,0x21,in_stack_00000080,0xffffffff);
                  }
                  else {
                    func_0x00011da32e30(unaff_w28,0x200001,0x21,in_stack_00000080,1000);
                  }
                  if (iVar7 == 0) goto joined_r0x00011d800068;
                  goto code_r0x00011d800050;
                }
                if ((uVar9 >> 1 & 1) == 0) goto code_r0x00011d807edc;
                iVar7 = func_0x00011da32e30(unaff_w28,in_stack_00000090,0x21,in_stack_00000080,0);
                if (iVar7 != 0) {
                  func_0x00011d846360(0,1);
                  uVar10 = in_stack_00000090 & (uVar9 ^ 0xffffffff);
                  iVar7 = func_0x00011d8463b0(uVar10);
                  *(uint4 *)(unaff_x19 + 0x1f8) = uVar10;
                  func_0x00011d7ff510();
                  pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
                  if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
                        ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) &&
                       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
                      (*pcVar8)(xRam000000011d81d050,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x638,
                                iVar7,in_stack_000000d0);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x638,xRam000000011d81d058,iVar7,in_stack_000000d0);
                  pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
                  if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
                       (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 &&
                        (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
                      if (iVar7 == 0) {
                        xVar13 = xRam000000011d81cd38;
                      }
                      else if (iVar7 == 1) {
                        xVar13 = xRam000000011d81cba0;
                      }
                      else if (iVar7 == 2) {
                        xVar13 = xRam000000011d81cb98;
                      }
                      else if (iVar7 == 3) {
                        xVar13 = xRam000000011d81cba8;
                      }
                      else if (iVar7 == 4) {
                        xVar13 = xRam000000011d81cbb0;
                      }
                      else if (iVar7 == 5) {
                        xVar13 = xRam000000011d81cbb8;
                      }
                      else if (iVar7 == 6) {
                        xVar13 = xRam000000011d81cbc0;
                      }
                      else if (iVar7 == 7) {
                        xVar13 = xRam000000011d81cbc8;
                      }
                      else if (iVar7 == 8) {
                        xVar13 = xRam000000011d81cbd0;
                      }
                      else if (iVar7 == 9) {
                        xVar13 = xRam000000011d81cbd8;
                      }
                      else if (iVar7 == 10) {
                        xVar13 = xRam000000011d81cbe0;
                      }
                      else if (iVar7 == 0xb) {
                        xVar13 = xRam000000011d81cbe8;
                      }
                      else if (iVar7 == 0xc) {
                        xVar13 = xRam000000011d81cbf0;
                      }
                      else if (iVar7 == 0xd) {
                        xVar13 = xRam000000011d81cbf8;
                      }
                      else if (iVar7 == 0xe) {
                        xVar13 = xRam000000011d81cc00;
                      }
                      else if (iVar7 == 0xf) {
                        xVar13 = xRam000000011d81cc08;
                      }
                      else if (iVar7 == 0x10) {
                        xVar13 = xRam000000011d81cc10;
                      }
                      else if (iVar7 == 0x11) {
                        xVar13 = xRam000000011d81cc18;
                      }
                      else if (iVar7 == 0x12) {
                        xVar13 = xRam000000011d81cc20;
                      }
                      else if (iVar7 == 0x13) {
                        xVar13 = xRam000000011d81cc28;
                      }
                      else if (iVar7 == 0x14) {
                        xVar13 = xRam000000011d81cc30;
                      }
                      else if (iVar7 == 0x15) {
                        xVar13 = xRam000000011d81cc38;
                      }
                      else if (iVar7 == 0x16) {
                        xVar13 = xRam000000011d81cc40;
                      }
                      else if (iVar7 == 0x17) {
                        xVar13 = xRam000000011d81cc48;
                      }
                      else if (iVar7 == 0x18) {
                        xVar13 = xRam000000011d81cc50;
                      }
                      else if (iVar7 == 0x19) {
                        xVar13 = xRam000000011d81cc58;
                      }
                      else if (iVar7 == 0x1a) {
                        xVar13 = xRam000000011d81cc60;
                      }
                      else if (iVar7 == 0x1b) {
                        xVar13 = xRam000000011d81cc68;
                      }
                      else if (iVar7 == 0x1c) {
                        xVar13 = xRam000000011d81cc70;
                      }
                      else if (iVar7 == 0x1d) {
                        xVar13 = xRam000000011d81cc78;
                      }
                      else if (iVar7 == 0x1e) {
                        xVar13 = xRam000000011d81cc80;
                      }
                      else if (iVar7 == 0x1f) {
                        xVar13 = xRam000000011d81cc88;
                      }
                      else if (iVar7 == 0x20) {
                        xVar13 = xRam000000011d81cc90;
                      }
                      else if (iVar7 == 0x21) {
                        xVar13 = xRam000000011d81cc98;
                      }
                      else if (iVar7 == 0x22) {
                        xVar13 = xRam000000011d81cca0;
                      }
                      else if (iVar7 == 0x23) {
                        xVar13 = xRam000000011d81cca8;
                      }
                      else if (iVar7 == 0x24) {
                        xVar13 = xRam000000011d81ccb0;
                      }
                      else if (iVar7 == 0x25) {
                        xVar13 = xRam000000011d81ccb8;
                      }
                      else if (iVar7 == 0x26) {
                        xVar13 = xRam000000011d81ccc0;
                      }
                      else if (iVar7 == 0x27) {
                        xVar13 = xRam000000011d81ccc8;
                      }
                      else if (iVar7 == 0x28) {
                        xVar13 = xRam000000011d81ccd0;
                      }
                      else if (iVar7 == 0x29) {
                        xVar13 = xRam000000011d81ccd8;
                      }
                      else if (iVar7 == 0x2a) {
                        xVar13 = xRam000000011d81cce0;
                      }
                      else if (iVar7 == 0x2b) {
                        xVar13 = xRam000000011d81cce8;
                      }
                      else if (iVar7 == 0x2c) {
                        xVar13 = xRam000000011d81ccf0;
                      }
                      else if (iVar7 == 0x2d) {
                        xVar13 = xRam000000011d81ccf8;
                      }
                      else if (iVar7 == 0x2e) {
                        xVar13 = xRam000000011d81cd00;
                      }
                      else if (iVar7 == 0x2f) {
                        xVar13 = xRam000000011d81cd08;
                      }
                      else if (iVar7 == 0x30) {
                        xVar13 = xRam000000011d81cd10;
                      }
                      else if (iVar7 == 0x31) {
                        xVar13 = xRam000000011d81cd18;
                      }
                      else if (iVar7 == 0x32) {
                        xVar13 = xRam000000011d81cd20;
                      }
                      else if (iVar7 == 0x33) {
                        xVar13 = xRam000000011d81cd28;
                      }
                      else {
                        xVar13 = xRam000000011d81cd30;
                        if (iVar7 != 0x34) {
                          xVar13 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar8)(xRam000000011d81d060,
                                CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                                xRam000000011d81cd70,0x639,xVar13,in_stack_00000090,uVar9);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  if (iVar7 == 0) {
                    xVar13 = xRam000000011d81cd38;
                  }
                  else if (iVar7 == 1) {
                    xVar13 = xRam000000011d81cba0;
                  }
                  else if (iVar7 == 2) {
                    xVar13 = xRam000000011d81cb98;
                  }
                  else if (iVar7 == 3) {
                    xVar13 = xRam000000011d81cba8;
                  }
                  else if (iVar7 == 4) {
                    xVar13 = xRam000000011d81cbb0;
                  }
                  else if (iVar7 == 5) {
                    xVar13 = xRam000000011d81cbb8;
                  }
                  else if (iVar7 == 6) {
                    xVar13 = xRam000000011d81cbc0;
                  }
                  else if (iVar7 == 7) {
                    xVar13 = xRam000000011d81cbc8;
                  }
                  else if (iVar7 == 8) {
                    xVar13 = xRam000000011d81cbd0;
                  }
                  else if (iVar7 == 9) {
                    xVar13 = xRam000000011d81cbd8;
                  }
                  else if (iVar7 == 10) {
                    xVar13 = xRam000000011d81cbe0;
                  }
                  else if (iVar7 == 0xb) {
                    xVar13 = xRam000000011d81cbe8;
                  }
                  else if (iVar7 == 0xc) {
                    xVar13 = xRam000000011d81cbf0;
                  }
                  else if (iVar7 == 0xd) {
                    xVar13 = xRam000000011d81cbf8;
                  }
                  else if (iVar7 == 0xe) {
                    xVar13 = xRam000000011d81cc00;
                  }
                  else if (iVar7 == 0xf) {
                    xVar13 = xRam000000011d81cc08;
                  }
                  else if (iVar7 == 0x10) {
                    xVar13 = xRam000000011d81cc10;
                  }
                  else if (iVar7 == 0x11) {
                    xVar13 = xRam000000011d81cc18;
                  }
                  else if (iVar7 == 0x12) {
                    xVar13 = xRam000000011d81cc20;
                  }
                  else if (iVar7 == 0x13) {
                    xVar13 = xRam000000011d81cc28;
                  }
                  else if (iVar7 == 0x14) {
                    xVar13 = xRam000000011d81cc30;
                  }
                  else if (iVar7 == 0x15) {
                    xVar13 = xRam000000011d81cc38;
                  }
                  else if (iVar7 == 0x16) {
                    xVar13 = xRam000000011d81cc40;
                  }
                  else if (iVar7 == 0x17) {
                    xVar13 = xRam000000011d81cc48;
                  }
                  else if (iVar7 == 0x18) {
                    xVar13 = xRam000000011d81cc50;
                  }
                  else if (iVar7 == 0x19) {
                    xVar13 = xRam000000011d81cc58;
                  }
                  else if (iVar7 == 0x1a) {
                    xVar13 = xRam000000011d81cc60;
                  }
                  else if (iVar7 == 0x1b) {
                    xVar13 = xRam000000011d81cc68;
                  }
                  else if (iVar7 == 0x1c) {
                    xVar13 = xRam000000011d81cc70;
                  }
                  else if (iVar7 == 0x1d) {
                    xVar13 = xRam000000011d81cc78;
                  }
                  else if (iVar7 == 0x1e) {
                    xVar13 = xRam000000011d81cc80;
                  }
                  else if (iVar7 == 0x1f) {
                    xVar13 = xRam000000011d81cc88;
                  }
                  else if (iVar7 == 0x20) {
                    xVar13 = xRam000000011d81cc90;
                  }
                  else if (iVar7 == 0x21) {
                    xVar13 = xRam000000011d81cc98;
                  }
                  else if (iVar7 == 0x22) {
                    xVar13 = xRam000000011d81cca0;
                  }
                  else if (iVar7 == 0x23) {
                    xVar13 = xRam000000011d81cca8;
                  }
                  else if (iVar7 == 0x24) {
                    xVar13 = xRam000000011d81ccb0;
                  }
                  else if (iVar7 == 0x25) {
                    xVar13 = xRam000000011d81ccb8;
                  }
                  else if (iVar7 == 0x26) {
                    xVar13 = xRam000000011d81ccc0;
                  }
                  else if (iVar7 == 0x27) {
                    xVar13 = xRam000000011d81ccc8;
                  }
                  else if (iVar7 == 0x28) {
                    xVar13 = xRam000000011d81ccd0;
                  }
                  else if (iVar7 == 0x29) {
                    xVar13 = xRam000000011d81ccd8;
                  }
                  else if (iVar7 == 0x2a) {
                    xVar13 = xRam000000011d81cce0;
                  }
                  else if (iVar7 == 0x2b) {
                    xVar13 = xRam000000011d81cce8;
                  }
                  else if (iVar7 == 0x2c) {
                    xVar13 = xRam000000011d81ccf0;
                  }
                  else if (iVar7 == 0x2d) {
                    xVar13 = xRam000000011d81ccf8;
                  }
                  else if (iVar7 == 0x2e) {
                    xVar13 = xRam000000011d81cd00;
                  }
                  else if (iVar7 == 0x2f) {
                    xVar13 = xRam000000011d81cd08;
                  }
                  else if (iVar7 == 0x30) {
                    xVar13 = xRam000000011d81cd10;
                  }
                  else if (iVar7 == 0x31) {
                    xVar13 = xRam000000011d81cd18;
                  }
                  else if (iVar7 == 0x32) {
                    xVar13 = xRam000000011d81cd20;
                  }
                  else if (iVar7 == 0x33) {
                    xVar13 = xRam000000011d81cd28;
                  }
                  else {
                    xVar13 = xRam000000011d81cd30;
                    if (iVar7 != 0x34) {
                      xVar13 = xRam000000011d81caf8;
                    }
                  }
                  iVar7 = 0xc;
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x639,xRam000000011d81d068,xVar13,in_stack_00000090,uVar9
                                     );
                  goto code_r0x00011d800050;
                }
                uVar9 = uVar9 | xStack00000000000000c8._4_4_;
              } while( true );
            }
            pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
            if ((*(uint2 *)*pxVar15 >> 0xc & 1) == 0) goto code_r0x00011d807894;
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
               (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
                ))) {
              (*pcVar8)(xRam000000011d81cda8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x5ce,
                        xRam000000011d81cc00);
            }
            *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
            if (((((*piRam000000011d81cdb8 != 8) ||
                  (pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50), (*(uint2 *)*pxVar15 >> 0xc & 1) == 0)) ||
                 ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) == 0)) ||
                ((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 != 0 ||
                 ((*(uint2 *)*pxVar15 >> 1 & 1) == 0)))) ||
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 == (code *)0x0)) goto code_r0x00011d807894;
            xVar13 = 0x5ce;
            goto code_r0x00011d8096d0;
          }
          iVar5 = iVar7;
          if (iVar7 == 0xc) {
            iVar5 = func_0x00011d8463b0();
            *(uint4 *)(unaff_x19 + 0x1f8) = in_stack_00000090 & (uVar9 ^ 0xffffffff);
          }
          func_0x00011d7ff510();
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar6 = func_0x00011da31800(&xStack00000000000000f8), iVar6 == 0)) &&
               (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
                (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
              (*pcVar8)(xRam000000011d81d050,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x580,iVar5,
                        in_stack_000000d0);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x580,xRam000000011d81d058,iVar5,in_stack_000000d0);
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                 (iVar6 = func_0x00011da31800(&xStack00000000000000f8), iVar6 == 0)) &&
                ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              if (iVar5 == 0) {
                xVar13 = xRam000000011d81cd38;
              }
              else if (iVar5 == 1) {
                xVar13 = xRam000000011d81cba0;
              }
              else if (iVar5 == 2) {
                xVar13 = xRam000000011d81cb98;
              }
              else if (iVar5 == 3) {
                xVar13 = xRam000000011d81cba8;
              }
              else if (iVar5 == 4) {
                xVar13 = xRam000000011d81cbb0;
              }
              else if (iVar5 == 5) {
                xVar13 = xRam000000011d81cbb8;
              }
              else if (iVar5 == 6) {
                xVar13 = xRam000000011d81cbc0;
              }
              else if (iVar5 == 7) {
                xVar13 = xRam000000011d81cbc8;
              }
              else if (iVar5 == 8) {
                xVar13 = xRam000000011d81cbd0;
              }
              else if (iVar5 == 9) {
                xVar13 = xRam000000011d81cbd8;
              }
              else if (iVar5 == 10) {
                xVar13 = xRam000000011d81cbe0;
              }
              else if (iVar5 == 0xb) {
                xVar13 = xRam000000011d81cbe8;
              }
              else if (iVar5 == 0xc) {
                xVar13 = xRam000000011d81cbf0;
              }
              else if (iVar5 == 0xd) {
                xVar13 = xRam000000011d81cbf8;
              }
              else if (iVar5 == 0xe) {
                xVar13 = xRam000000011d81cc00;
              }
              else if (iVar5 == 0xf) {
                xVar13 = xRam000000011d81cc08;
              }
              else if (iVar5 == 0x10) {
                xVar13 = xRam000000011d81cc10;
              }
              else if (iVar5 == 0x11) {
                xVar13 = xRam000000011d81cc18;
              }
              else if (iVar5 == 0x12) {
                xVar13 = xRam000000011d81cc20;
              }
              else if (iVar5 == 0x13) {
                xVar13 = xRam000000011d81cc28;
              }
              else if (iVar5 == 0x14) {
                xVar13 = xRam000000011d81cc30;
              }
              else if (iVar5 == 0x15) {
                xVar13 = xRam000000011d81cc38;
              }
              else if (iVar5 == 0x16) {
                xVar13 = xRam000000011d81cc40;
              }
              else if (iVar5 == 0x17) {
                xVar13 = xRam000000011d81cc48;
              }
              else if (iVar5 == 0x18) {
                xVar13 = xRam000000011d81cc50;
              }
              else if (iVar5 == 0x19) {
                xVar13 = xRam000000011d81cc58;
              }
              else if (iVar5 == 0x1a) {
                xVar13 = xRam000000011d81cc60;
              }
              else if (iVar5 == 0x1b) {
                xVar13 = xRam000000011d81cc68;
              }
              else if (iVar5 == 0x1c) {
                xVar13 = xRam000000011d81cc70;
              }
              else if (iVar5 == 0x1d) {
                xVar13 = xRam000000011d81cc78;
              }
              else if (iVar5 == 0x1e) {
                xVar13 = xRam000000011d81cc80;
              }
              else if (iVar5 == 0x1f) {
                xVar13 = xRam000000011d81cc88;
              }
              else if (iVar5 == 0x20) {
                xVar13 = xRam000000011d81cc90;
              }
              else if (iVar5 == 0x21) {
                xVar13 = xRam000000011d81cc98;
              }
              else if (iVar5 == 0x22) {
                xVar13 = xRam000000011d81cca0;
              }
              else if (iVar5 == 0x23) {
                xVar13 = xRam000000011d81cca8;
              }
              else if (iVar5 == 0x24) {
                xVar13 = xRam000000011d81ccb0;
              }
              else if (iVar5 == 0x25) {
                xVar13 = xRam000000011d81ccb8;
              }
              else if (iVar5 == 0x26) {
                xVar13 = xRam000000011d81ccc0;
              }
              else if (iVar5 == 0x27) {
                xVar13 = xRam000000011d81ccc8;
              }
              else if (iVar5 == 0x28) {
                xVar13 = xRam000000011d81ccd0;
              }
              else if (iVar5 == 0x29) {
                xVar13 = xRam000000011d81ccd8;
              }
              else if (iVar5 == 0x2a) {
                xVar13 = xRam000000011d81cce0;
              }
              else if (iVar5 == 0x2b) {
                xVar13 = xRam000000011d81cce8;
              }
              else if (iVar5 == 0x2c) {
                xVar13 = xRam000000011d81ccf0;
              }
              else if (iVar5 == 0x2d) {
                xVar13 = xRam000000011d81ccf8;
              }
              else if (iVar5 == 0x2e) {
                xVar13 = xRam000000011d81cd00;
              }
              else if (iVar5 == 0x2f) {
                xVar13 = xRam000000011d81cd08;
              }
              else if (iVar5 == 0x30) {
                xVar13 = xRam000000011d81cd10;
              }
              else if (iVar5 == 0x31) {
                xVar13 = xRam000000011d81cd18;
              }
              else if (iVar5 == 0x32) {
                xVar13 = xRam000000011d81cd20;
              }
              else if (iVar5 == 0x33) {
                xVar13 = xRam000000011d81cd28;
              }
              else {
                xVar13 = xRam000000011d81cd30;
                if (iVar5 != 0x34) {
                  xVar13 = xRam000000011d81caf8;
                }
              }
              (*pcVar8)(xRam000000011d81d060,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                        xRam000000011d81cd70,0x581,xVar13,in_stack_00000090,uVar9);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          if (iVar5 == 0) {
            xVar13 = xRam000000011d81cd38;
          }
          else if (iVar5 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar5 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar5 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar5 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar5 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar5 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar5 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar5 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar5 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar5 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar5 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar5 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar5 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar5 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar5 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar5 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar5 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar5 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar5 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar5 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar5 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar5 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar5 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar5 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar5 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar5 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar5 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar5 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar5 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar5 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar5 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar5 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar5 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar5 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar5 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar5 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar5 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar5 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar5 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar5 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar5 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar5 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar5 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar5 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar5 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar5 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar5 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar5 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar5 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar5 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar5 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar5 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x581,xRam000000011d81d068,xVar13,in_stack_00000090,uVar9);
        }
        else {
          if ((xStack00000000000000c8._4_4_ >> 0x19 & 1) == 0) {
code_r0x00011d807bfc:
            func_0x00011d846360(0,1);
            iVar7 = 0x1e;
          }
          func_0x00011d7ff510();
          pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
          if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
               (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
                ))) {
              (*pcVar8)(xRam000000011d81d050,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x567,iVar7,
                        in_stack_000000d0);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x567,xRam000000011d81d058,iVar7,in_stack_000000d0);
          pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
          if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
               (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
                ))) {
              if (iVar7 == 1) {
                xVar13 = xRam000000011d81cba0;
              }
              else if (iVar7 == 2) {
                xVar13 = xRam000000011d81cb98;
              }
              else if (iVar7 == 3) {
                xVar13 = xRam000000011d81cba8;
              }
              else if (iVar7 == 4) {
                xVar13 = xRam000000011d81cbb0;
              }
              else if (iVar7 == 5) {
                xVar13 = xRam000000011d81cbb8;
              }
              else if (iVar7 == 6) {
                xVar13 = xRam000000011d81cbc0;
              }
              else if (iVar7 == 7) {
                xVar13 = xRam000000011d81cbc8;
              }
              else if (iVar7 == 8) {
                xVar13 = xRam000000011d81cbd0;
              }
              else if (iVar7 == 9) {
                xVar13 = xRam000000011d81cbd8;
              }
              else if (iVar7 == 10) {
                xVar13 = xRam000000011d81cbe0;
              }
              else if (iVar7 == 0xb) {
                xVar13 = xRam000000011d81cbe8;
              }
              else if (iVar7 == 0xc) {
                xVar13 = xRam000000011d81cbf0;
              }
              else if (iVar7 == 0xd) {
                xVar13 = xRam000000011d81cbf8;
              }
              else if (iVar7 == 0xe) {
                xVar13 = xRam000000011d81cc00;
              }
              else if (iVar7 == 0xf) {
                xVar13 = xRam000000011d81cc08;
              }
              else if (iVar7 == 0x10) {
                xVar13 = xRam000000011d81cc10;
              }
              else if (iVar7 == 0x11) {
                xVar13 = xRam000000011d81cc18;
              }
              else if (iVar7 == 0x12) {
                xVar13 = xRam000000011d81cc20;
              }
              else if (iVar7 == 0x13) {
                xVar13 = xRam000000011d81cc28;
              }
              else if (iVar7 == 0x14) {
                xVar13 = xRam000000011d81cc30;
              }
              else if (iVar7 == 0x15) {
                xVar13 = xRam000000011d81cc38;
              }
              else if (iVar7 == 0x16) {
                xVar13 = xRam000000011d81cc40;
              }
              else if (iVar7 == 0x17) {
                xVar13 = xRam000000011d81cc48;
              }
              else if (iVar7 == 0x18) {
                xVar13 = xRam000000011d81cc50;
              }
              else if (iVar7 == 0x19) {
                xVar13 = xRam000000011d81cc58;
              }
              else if (iVar7 == 0x1a) {
                xVar13 = xRam000000011d81cc60;
              }
              else if (iVar7 == 0x1b) {
                xVar13 = xRam000000011d81cc68;
              }
              else if (iVar7 == 0x1c) {
                xVar13 = xRam000000011d81cc70;
              }
              else if (iVar7 == 0x1d) {
                xVar13 = xRam000000011d81cc78;
              }
              else if (iVar7 == 0x1e) {
                xVar13 = xRam000000011d81cc80;
              }
              else if (iVar7 == 0x1f) {
                xVar13 = xRam000000011d81cc88;
              }
              else if (iVar7 == 0x20) {
                xVar13 = xRam000000011d81cc90;
              }
              else if (iVar7 == 0x21) {
                xVar13 = xRam000000011d81cc98;
              }
              else if (iVar7 == 0x22) {
                xVar13 = xRam000000011d81cca0;
              }
              else if (iVar7 == 0x23) {
                xVar13 = xRam000000011d81cca8;
              }
              else if (iVar7 == 0x24) {
                xVar13 = xRam000000011d81ccb0;
              }
              else if (iVar7 == 0x25) {
                xVar13 = xRam000000011d81ccb8;
              }
              else if (iVar7 == 0x26) {
                xVar13 = xRam000000011d81ccc0;
              }
              else if (iVar7 == 0x27) {
                xVar13 = xRam000000011d81ccc8;
              }
              else if (iVar7 == 0x28) {
                xVar13 = xRam000000011d81ccd0;
              }
              else if (iVar7 == 0x29) {
                xVar13 = xRam000000011d81ccd8;
              }
              else if (iVar7 == 0x2a) {
                xVar13 = xRam000000011d81cce0;
              }
              else if (iVar7 == 0x2b) {
                xVar13 = xRam000000011d81cce8;
              }
              else if (iVar7 == 0x2c) {
                xVar13 = xRam000000011d81ccf0;
              }
              else if (iVar7 == 0x2d) {
                xVar13 = xRam000000011d81ccf8;
              }
              else if (iVar7 == 0x2e) {
                xVar13 = xRam000000011d81cd00;
              }
              else if (iVar7 == 0x2f) {
                xVar13 = xRam000000011d81cd08;
              }
              else if (iVar7 == 0x30) {
                xVar13 = xRam000000011d81cd10;
              }
              else if (iVar7 == 0x31) {
                xVar13 = xRam000000011d81cd18;
              }
              else if (iVar7 == 0x32) {
                xVar13 = xRam000000011d81cd20;
              }
              else if (iVar7 == 0x33) {
                xVar13 = xRam000000011d81cd28;
              }
              else {
                xVar13 = xRam000000011d81cd30;
                if (iVar7 != 0x34) {
                  xVar13 = xRam000000011d81caf8;
                }
              }
              (*pcVar8)(xRam000000011d81d040,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                        xRam000000011d81cd70,0x568,xVar13,xStack00000000000000c8._4_4_);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          if (iVar7 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar7 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar7 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar7 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar7 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar7 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar7 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar7 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar7 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar7 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar7 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar7 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar7 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar7 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar7 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar7 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar7 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar7 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar7 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar7 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar7 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar7 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar7 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar7 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar7 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar7 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar7 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar7 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar7 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar7 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar7 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar7 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar7 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar7 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar7 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar7 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar7 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar7 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar7 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar7 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar7 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar7 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar7 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar7 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar7 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar7 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar7 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar7 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar7 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar7 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar7 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar7 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x568,xRam000000011d81d048,xVar13,xStack00000000000000c8._4_4_);
        }
      }
      else {
        pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
        if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
               (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
              ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)
             ) {
            if (iVar7 == 1) {
              xVar13 = xRam000000011d81cba0;
            }
            else if (iVar7 == 2) {
              xVar13 = xRam000000011d81cb98;
            }
            else if (iVar7 == 3) {
              xVar13 = xRam000000011d81cba8;
            }
            else if (iVar7 == 4) {
              xVar13 = xRam000000011d81cbb0;
            }
            else if (iVar7 == 5) {
              xVar13 = xRam000000011d81cbb8;
            }
            else if (iVar7 == 6) {
              xVar13 = xRam000000011d81cbc0;
            }
            else if (iVar7 == 7) {
              xVar13 = xRam000000011d81cbc8;
            }
            else if (iVar7 == 8) {
              xVar13 = xRam000000011d81cbd0;
            }
            else if (iVar7 == 9) {
              xVar13 = xRam000000011d81cbd8;
            }
            else if (iVar7 == 10) {
              xVar13 = xRam000000011d81cbe0;
            }
            else if (iVar7 == 0xb) {
              xVar13 = xRam000000011d81cbe8;
            }
            else if (iVar7 == 0xc) {
              xVar13 = xRam000000011d81cbf0;
            }
            else if (iVar7 == 0xd) {
              xVar13 = xRam000000011d81cbf8;
            }
            else if (iVar7 == 0xe) {
              xVar13 = xRam000000011d81cc00;
            }
            else if (iVar7 == 0xf) {
              xVar13 = xRam000000011d81cc08;
            }
            else if (iVar7 == 0x10) {
              xVar13 = xRam000000011d81cc10;
            }
            else if (iVar7 == 0x11) {
              xVar13 = xRam000000011d81cc18;
            }
            else if (iVar7 == 0x12) {
              xVar13 = xRam000000011d81cc20;
            }
            else if (iVar7 == 0x13) {
              xVar13 = xRam000000011d81cc28;
            }
            else if (iVar7 == 0x14) {
              xVar13 = xRam000000011d81cc30;
            }
            else if (iVar7 == 0x15) {
              xVar13 = xRam000000011d81cc38;
            }
            else if (iVar7 == 0x16) {
              xVar13 = xRam000000011d81cc40;
            }
            else if (iVar7 == 0x17) {
              xVar13 = xRam000000011d81cc48;
            }
            else if (iVar7 == 0x18) {
              xVar13 = xRam000000011d81cc50;
            }
            else if (iVar7 == 0x19) {
              xVar13 = xRam000000011d81cc58;
            }
            else if (iVar7 == 0x1a) {
              xVar13 = xRam000000011d81cc60;
            }
            else if (iVar7 == 0x1b) {
              xVar13 = xRam000000011d81cc68;
            }
            else if (iVar7 == 0x1c) {
              xVar13 = xRam000000011d81cc70;
            }
            else if (iVar7 == 0x1d) {
              xVar13 = xRam000000011d81cc78;
            }
            else if (iVar7 == 0x1e) {
              xVar13 = xRam000000011d81cc80;
            }
            else if (iVar7 == 0x1f) {
              xVar13 = xRam000000011d81cc88;
            }
            else if (iVar7 == 0x20) {
              xVar13 = xRam000000011d81cc90;
            }
            else if (iVar7 == 0x21) {
              xVar13 = xRam000000011d81cc98;
            }
            else if (iVar7 == 0x22) {
              xVar13 = xRam000000011d81cca0;
            }
            else if (iVar7 == 0x23) {
              xVar13 = xRam000000011d81cca8;
            }
            else if (iVar7 == 0x24) {
              xVar13 = xRam000000011d81ccb0;
            }
            else if (iVar7 == 0x25) {
              xVar13 = xRam000000011d81ccb8;
            }
            else if (iVar7 == 0x26) {
              xVar13 = xRam000000011d81ccc0;
            }
            else if (iVar7 == 0x27) {
              xVar13 = xRam000000011d81ccc8;
            }
            else if (iVar7 == 0x28) {
              xVar13 = xRam000000011d81ccd0;
            }
            else if (iVar7 == 0x29) {
              xVar13 = xRam000000011d81ccd8;
            }
            else if (iVar7 == 0x2a) {
              xVar13 = xRam000000011d81cce0;
            }
            else if (iVar7 == 0x2b) {
              xVar13 = xRam000000011d81cce8;
            }
            else if (iVar7 == 0x2c) {
              xVar13 = xRam000000011d81ccf0;
            }
            else if (iVar7 == 0x2d) {
              xVar13 = xRam000000011d81ccf8;
            }
            else if (iVar7 == 0x2e) {
              xVar13 = xRam000000011d81cd00;
            }
            else if (iVar7 == 0x2f) {
              xVar13 = xRam000000011d81cd08;
            }
            else if (iVar7 == 0x30) {
              xVar13 = xRam000000011d81cd10;
            }
            else if (iVar7 == 0x31) {
              xVar13 = xRam000000011d81cd18;
            }
            else if (iVar7 == 0x32) {
              xVar13 = xRam000000011d81cd20;
            }
            else if (iVar7 == 0x33) {
              xVar13 = xRam000000011d81cd28;
            }
            else {
              xVar13 = xRam000000011d81cd30;
              if (iVar7 != 0x34) {
                xVar13 = xRam000000011d81caf8;
              }
            }
            (*pcVar8)(xRam000000011d81d040,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                      xRam000000011d81cd70,0x54c,xVar13,xStack00000000000000c8._4_4_);
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
        func_0x00011ca37134(0,xRam000000011d81cd98,0x54c,xRam000000011d81d048,xVar13,xStack00000000000000c8._4_4_);
      }
    }
    else {
      if (((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) == 0) || (*(int2 *)*pxRam000000011d81cd68 == 0)) {
        if (iVar7 == 0) {
          if ((xStack00000000000000c8._4_4_ >> 0x17 & 1) != 0) goto code_r0x00011d807838;
          goto code_r0x00011d8078d4;
        }
      }
      else {
        iVar5 = func_0x00011da31800(&xStack00000000000000f8);
        if (iVar5 == 0) {
          if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))
          {
            (*pcVar8)(xRam000000011d81d038,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x535);
          }
          iVar1 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar1 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
          }
        }
        if (iVar7 == 0) {
          if ((xStack00000000000000c8._4_4_ >> 0x17 & 1) != 0) {
code_r0x00011d807838:
            if (*(char *)(unaff_x19 + 0x1c) == '\0') {
              *(xunknown1 *)(iRam000000011d81cdf0 + 0x10) = 1;
              func_0x00011d7fdf38();
              iVar7 = 0x33;
            }
            else {
              pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
              if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
                if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                     (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) &&
                    ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)) &&
                   (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
                  (*pcVar8)(xRam000000011d81cda8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x53f,
                            xRam000000011d81cc00);
                }
                *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
                if ((((*piRam000000011d81cdb8 == 8) &&
                     (pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50), (*(uint2 *)*pxVar15 >> 0xc & 1) != 0)) &&
                    (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
                     ((iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0 &&
                      ((*(uint2 *)*pxVar15 >> 1 & 1) != 0)))))) &&
                   (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
                  xVar13 = 0x53f;
code_r0x00011d8096d0:
                  (*pcVar8)(xRam000000011d81cdc0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,xVar13);
                }
              }
code_r0x00011d807894:
              iVar7 = 0xe;
            }
            goto code_r0x00011d800050;
          }
          if ((*(uint2 *)**(xunknown8 **)(unaff_x22 + 0xd50) >> 0xc & 1) == 0) goto code_r0x00011d807940;
code_r0x00011d8078d4:
          if ((((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0) && (*(int2 *)*pxRam000000011d81cd68 != 0)) &&
             (iVar7 = func_0x00011da31800(&xStack00000000000000f8), iVar7 == 0)) {
            if (((*(uint2 *)**(xunknown8 **)(unaff_x22 + 0xd50) >> 1 & 1) != 0) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              (*pcVar8)(xRam000000011d81cfe8,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x549);
            }
            iVar1 = *(int2 *)*pxRam000000011d81cd68;
            if (iVar1 != -1) {
              *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
            }
          }
          goto code_r0x00011d807940;
        }
        if ((*(uint2 *)**(xunknown8 **)(unaff_x22 + 0xd50) >> 0xc & 1) == 0) goto code_r0x00011d807658;
      }
      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
          (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
         (((*(uint2 *)**(xunknown8 **)(unaff_x22 + 0xd50) >> 1 & 1) != 0 &&
          (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
        (*pcVar8)(xRam000000011d81cd80,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                  xRam000000011d81cd70,0x537,xVar13);
      }
      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
code_r0x00011d807658:
      if (iVar7 == 1) {
        xVar13 = xRam000000011d81cba0;
      }
      else if (iVar7 == 2) {
        xVar13 = xRam000000011d81cb98;
      }
      else if (iVar7 == 3) {
        xVar13 = xRam000000011d81cba8;
      }
      else if (iVar7 == 4) {
        xVar13 = xRam000000011d81cbb0;
      }
      else if (iVar7 == 5) {
        xVar13 = xRam000000011d81cbb8;
      }
      else if (iVar7 == 6) {
        xVar13 = xRam000000011d81cbc0;
      }
      else if (iVar7 == 7) {
        xVar13 = xRam000000011d81cbc8;
      }
      else if (iVar7 == 8) {
        xVar13 = xRam000000011d81cbd0;
      }
      else if (iVar7 == 9) {
        xVar13 = xRam000000011d81cbd8;
      }
      else if (iVar7 == 10) {
        xVar13 = xRam000000011d81cbe0;
      }
      else if (iVar7 == 0xb) {
        xVar13 = xRam000000011d81cbe8;
      }
      else if (iVar7 == 0xc) {
        xVar13 = xRam000000011d81cbf0;
      }
      else if (iVar7 == 0xd) {
        xVar13 = xRam000000011d81cbf8;
      }
      else if (iVar7 == 0xe) {
        xVar13 = xRam000000011d81cc00;
      }
      else if (iVar7 == 0xf) {
        xVar13 = xRam000000011d81cc08;
      }
      else if (iVar7 == 0x10) {
        xVar13 = xRam000000011d81cc10;
      }
      else if (iVar7 == 0x11) {
        xVar13 = xRam000000011d81cc18;
      }
      else if (iVar7 == 0x12) {
        xVar13 = xRam000000011d81cc20;
      }
      else if (iVar7 == 0x13) {
        xVar13 = xRam000000011d81cc28;
      }
      else if (iVar7 == 0x14) {
        xVar13 = xRam000000011d81cc30;
      }
      else if (iVar7 == 0x15) {
        xVar13 = xRam000000011d81cc38;
      }
      else if (iVar7 == 0x16) {
        xVar13 = xRam000000011d81cc40;
      }
      else if (iVar7 == 0x17) {
        xVar13 = xRam000000011d81cc48;
      }
      else if (iVar7 == 0x18) {
        xVar13 = xRam000000011d81cc50;
      }
      else if (iVar7 == 0x19) {
        xVar13 = xRam000000011d81cc58;
      }
      else if (iVar7 == 0x1a) {
        xVar13 = xRam000000011d81cc60;
      }
      else if (iVar7 == 0x1b) {
        xVar13 = xRam000000011d81cc68;
      }
      else if (iVar7 == 0x1c) {
        xVar13 = xRam000000011d81cc70;
      }
      else if (iVar7 == 0x1d) {
        xVar13 = xRam000000011d81cc78;
      }
      else if (iVar7 == 0x1e) {
        xVar13 = xRam000000011d81cc80;
      }
      else if (iVar7 == 0x1f) {
        xVar13 = xRam000000011d81cc88;
      }
      else if (iVar7 == 0x20) {
        xVar13 = xRam000000011d81cc90;
      }
      else if (iVar7 == 0x21) {
        xVar13 = xRam000000011d81cc98;
      }
      else if (iVar7 == 0x22) {
        xVar13 = xRam000000011d81cca0;
      }
      else if (iVar7 == 0x23) {
        xVar13 = xRam000000011d81cca8;
      }
      else if (iVar7 == 0x24) {
        xVar13 = xRam000000011d81ccb0;
      }
      else if (iVar7 == 0x25) {
        xVar13 = xRam000000011d81ccb8;
      }
      else if (iVar7 == 0x26) {
        xVar13 = xRam000000011d81ccc0;
      }
      else if (iVar7 == 0x27) {
        xVar13 = xRam000000011d81ccc8;
      }
      else if (iVar7 == 0x28) {
        xVar13 = xRam000000011d81ccd0;
      }
      else if (iVar7 == 0x29) {
        xVar13 = xRam000000011d81ccd8;
      }
      else if (iVar7 == 0x2a) {
        xVar13 = xRam000000011d81cce0;
      }
      else if (iVar7 == 0x2b) {
        xVar13 = xRam000000011d81cce8;
      }
      else if (iVar7 == 0x2c) {
        xVar13 = xRam000000011d81ccf0;
      }
      else if (iVar7 == 0x2d) {
        xVar13 = xRam000000011d81ccf8;
      }
      else if (iVar7 == 0x2e) {
        xVar13 = xRam000000011d81cd00;
      }
      else if (iVar7 == 0x2f) {
        xVar13 = xRam000000011d81cd08;
      }
      else if (iVar7 == 0x30) {
        xVar13 = xRam000000011d81cd10;
      }
      else if (iVar7 == 0x31) {
        xVar13 = xRam000000011d81cd18;
      }
      else if (iVar7 == 0x32) {
        xVar13 = xRam000000011d81cd20;
      }
      else if (iVar7 == 0x33) {
        xVar13 = xRam000000011d81cd28;
      }
      else {
        xVar13 = xRam000000011d81cd30;
        if (iVar7 != 0x34) {
          xVar13 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x537,xRam000000011d81cd90,xVar13);
    }
code_r0x00011d800050:
    func_0x00011da31390(unaff_w23,unaff_w24 + -1);
    func_0x00011da31390(unaff_w23,unaff_w24);
  }
  else {
    pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
    if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
          (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
         (((*(uint2 *)*pxVar15 & 2) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
        if (iVar7 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar7 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar7 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar7 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar7 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar7 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar7 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar7 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar7 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar7 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar7 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar7 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar7 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar7 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar7 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar7 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar7 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar7 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar7 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar7 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar7 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar7 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar7 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar7 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar7 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar7 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar7 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar7 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar7 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar7 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar7 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar7 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar7 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar7 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar7 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar7 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar7 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar7 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar7 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar7 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar7 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar7 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar7 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar7 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar7 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar7 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar7 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar7 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar7 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar7 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar7 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar7 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
        (*pcVar8)(xRam000000011d81cd80,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                  xRam000000011d81cd70,0x42f,xVar13);
      }
      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
    }
    if (iVar7 == 1) {
      xVar13 = xRam000000011d81cba0;
    }
    else if (iVar7 == 2) {
      xVar13 = xRam000000011d81cb98;
    }
    else if (iVar7 == 3) {
      xVar13 = xRam000000011d81cba8;
    }
    else if (iVar7 == 4) {
      xVar13 = xRam000000011d81cbb0;
    }
    else if (iVar7 == 5) {
      xVar13 = xRam000000011d81cbb8;
    }
    else if (iVar7 == 6) {
      xVar13 = xRam000000011d81cbc0;
    }
    else if (iVar7 == 7) {
      xVar13 = xRam000000011d81cbc8;
    }
    else if (iVar7 == 8) {
      xVar13 = xRam000000011d81cbd0;
    }
    else if (iVar7 == 9) {
      xVar13 = xRam000000011d81cbd8;
    }
    else if (iVar7 == 10) {
      xVar13 = xRam000000011d81cbe0;
    }
    else if (iVar7 == 0xb) {
      xVar13 = xRam000000011d81cbe8;
    }
    else if (iVar7 == 0xc) {
      xVar13 = xRam000000011d81cbf0;
    }
    else if (iVar7 == 0xd) {
      xVar13 = xRam000000011d81cbf8;
    }
    else if (iVar7 == 0xe) {
      xVar13 = xRam000000011d81cc00;
    }
    else if (iVar7 == 0xf) {
      xVar13 = xRam000000011d81cc08;
    }
    else if (iVar7 == 0x10) {
      xVar13 = xRam000000011d81cc10;
    }
    else if (iVar7 == 0x11) {
      xVar13 = xRam000000011d81cc18;
    }
    else if (iVar7 == 0x12) {
      xVar13 = xRam000000011d81cc20;
    }
    else if (iVar7 == 0x13) {
      xVar13 = xRam000000011d81cc28;
    }
    else if (iVar7 == 0x14) {
      xVar13 = xRam000000011d81cc30;
    }
    else if (iVar7 == 0x15) {
      xVar13 = xRam000000011d81cc38;
    }
    else if (iVar7 == 0x16) {
      xVar13 = xRam000000011d81cc40;
    }
    else if (iVar7 == 0x17) {
      xVar13 = xRam000000011d81cc48;
    }
    else if (iVar7 == 0x18) {
      xVar13 = xRam000000011d81cc50;
    }
    else if (iVar7 == 0x19) {
      xVar13 = xRam000000011d81cc58;
    }
    else if (iVar7 == 0x1a) {
      xVar13 = xRam000000011d81cc60;
    }
    else if (iVar7 == 0x1b) {
      xVar13 = xRam000000011d81cc68;
    }
    else if (iVar7 == 0x1c) {
      xVar13 = xRam000000011d81cc70;
    }
    else if (iVar7 == 0x1d) {
      xVar13 = xRam000000011d81cc78;
    }
    else if (iVar7 == 0x1e) {
      xVar13 = xRam000000011d81cc80;
    }
    else if (iVar7 == 0x1f) {
      xVar13 = xRam000000011d81cc88;
    }
    else if (iVar7 == 0x20) {
      xVar13 = xRam000000011d81cc90;
    }
    else if (iVar7 == 0x21) {
      xVar13 = xRam000000011d81cc98;
    }
    else if (iVar7 == 0x22) {
      xVar13 = xRam000000011d81cca0;
    }
    else if (iVar7 == 0x23) {
      xVar13 = xRam000000011d81cca8;
    }
    else if (iVar7 == 0x24) {
      xVar13 = xRam000000011d81ccb0;
    }
    else if (iVar7 == 0x25) {
      xVar13 = xRam000000011d81ccb8;
    }
    else if (iVar7 == 0x26) {
      xVar13 = xRam000000011d81ccc0;
    }
    else if (iVar7 == 0x27) {
      xVar13 = xRam000000011d81ccc8;
    }
    else if (iVar7 == 0x28) {
      xVar13 = xRam000000011d81ccd0;
    }
    else if (iVar7 == 0x29) {
      xVar13 = xRam000000011d81ccd8;
    }
    else if (iVar7 == 0x2a) {
      xVar13 = xRam000000011d81cce0;
    }
    else if (iVar7 == 0x2b) {
      xVar13 = xRam000000011d81cce8;
    }
    else if (iVar7 == 0x2c) {
      xVar13 = xRam000000011d81ccf0;
    }
    else if (iVar7 == 0x2d) {
      xVar13 = xRam000000011d81ccf8;
    }
    else if (iVar7 == 0x2e) {
      xVar13 = xRam000000011d81cd00;
    }
    else if (iVar7 == 0x2f) {
      xVar13 = xRam000000011d81cd08;
    }
    else if (iVar7 == 0x30) {
      xVar13 = xRam000000011d81cd10;
    }
    else if (iVar7 == 0x31) {
      xVar13 = xRam000000011d81cd18;
    }
    else if (iVar7 == 0x32) {
      xVar13 = xRam000000011d81cd20;
    }
    else if (iVar7 == 0x33) {
      xVar13 = xRam000000011d81cd28;
    }
    else {
      xVar13 = xRam000000011d81cd30;
      if (iVar7 != 0x34) {
        xVar13 = xRam000000011d81caf8;
      }
    }
    func_0x00011ca37134(0,xRam000000011d81cd98,0x42f,xRam000000011d81cd90,xVar13);
code_r0x00011d8005e0:
    func_0x00011da31390(unaff_w23,unaff_w24 + -1);
    func_0x00011da31390(unaff_w23,unaff_w24);
    func_0x00011da349f0(7);
  }
joined_r0x00011d800068:
  if (unaff_x20 != (xunknown4 *)0x0) {
    func_0x00011da340a0(0xf,0xffffffff);
    pxVar15 = (xunknown8 *)0x0;
    if (*pcRam000000011d81cea8 != '\0') {
      xStack00000000000000f8._4_4_ = xStack00000000000000f8._4_4_ & 0xffffff00;
      pxVar15 = &xStack00000000000000f8;
      xStack00000000000000f8._0_4_ = *unaff_x20;
      in_stack_00000100 = 0;
      in_stack_00000108 = unaff_x20[0x265];
    }
    iVar5 = func_0x00011d844b30(0,*(xunknown2 *)(unaff_x20 + 2),(int8)&xStack00000000000000c8 + 1,unaff_x20 + 0x276,0,
                                pxVar15);
    if (xStack00000000000000c8._1_1_ == '\0') {
      func_0x00011d846360(0,0);
    }
    func_0x00011da349f0(0xf);
    if (iVar5 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar6 = func_0x00011da31800(&xStack00000000000000f8), iVar6 == 0)) &&
            ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
           (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          if (iVar5 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar5 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar5 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar5 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar5 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar5 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar5 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar5 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar5 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar5 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar5 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar5 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar5 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar5 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar5 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar5 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar5 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar5 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar5 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar5 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar5 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar5 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar5 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar5 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar5 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar5 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar5 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar5 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar5 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar5 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar5 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar5 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar5 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar5 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar5 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar5 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar5 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar5 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar5 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar5 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar5 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar5 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar5 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar5 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar5 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar5 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar5 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar5 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar5 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar5 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar5 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar5 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81d070,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x6d1,xVar13,*(xunknown2 *)(unaff_x20 + 2));
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar5 == 1) {
        xVar13 = xRam000000011d81cba0;
      }
      else if (iVar5 == 2) {
        xVar13 = xRam000000011d81cb98;
      }
      else if (iVar5 == 3) {
        xVar13 = xRam000000011d81cba8;
      }
      else if (iVar5 == 4) {
        xVar13 = xRam000000011d81cbb0;
      }
      else if (iVar5 == 5) {
        xVar13 = xRam000000011d81cbb8;
      }
      else if (iVar5 == 6) {
        xVar13 = xRam000000011d81cbc0;
      }
      else if (iVar5 == 7) {
        xVar13 = xRam000000011d81cbc8;
      }
      else if (iVar5 == 8) {
        xVar13 = xRam000000011d81cbd0;
      }
      else if (iVar5 == 9) {
        xVar13 = xRam000000011d81cbd8;
      }
      else if (iVar5 == 10) {
        xVar13 = xRam000000011d81cbe0;
      }
      else if (iVar5 == 0xb) {
        xVar13 = xRam000000011d81cbe8;
      }
      else if (iVar5 == 0xc) {
        xVar13 = xRam000000011d81cbf0;
      }
      else if (iVar5 == 0xd) {
        xVar13 = xRam000000011d81cbf8;
      }
      else if (iVar5 == 0xe) {
        xVar13 = xRam000000011d81cc00;
      }
      else if (iVar5 == 0xf) {
        xVar13 = xRam000000011d81cc08;
      }
      else if (iVar5 == 0x10) {
        xVar13 = xRam000000011d81cc10;
      }
      else if (iVar5 == 0x11) {
        xVar13 = xRam000000011d81cc18;
      }
      else if (iVar5 == 0x12) {
        xVar13 = xRam000000011d81cc20;
      }
      else if (iVar5 == 0x13) {
        xVar13 = xRam000000011d81cc28;
      }
      else if (iVar5 == 0x14) {
        xVar13 = xRam000000011d81cc30;
      }
      else if (iVar5 == 0x15) {
        xVar13 = xRam000000011d81cc38;
      }
      else if (iVar5 == 0x16) {
        xVar13 = xRam000000011d81cc40;
      }
      else if (iVar5 == 0x17) {
        xVar13 = xRam000000011d81cc48;
      }
      else if (iVar5 == 0x18) {
        xVar13 = xRam000000011d81cc50;
      }
      else if (iVar5 == 0x19) {
        xVar13 = xRam000000011d81cc58;
      }
      else if (iVar5 == 0x1a) {
        xVar13 = xRam000000011d81cc60;
      }
      else if (iVar5 == 0x1b) {
        xVar13 = xRam000000011d81cc68;
      }
      else if (iVar5 == 0x1c) {
        xVar13 = xRam000000011d81cc70;
      }
      else if (iVar5 == 0x1d) {
        xVar13 = xRam000000011d81cc78;
      }
      else if (iVar5 == 0x1e) {
        xVar13 = xRam000000011d81cc80;
      }
      else if (iVar5 == 0x1f) {
        xVar13 = xRam000000011d81cc88;
      }
      else if (iVar5 == 0x20) {
        xVar13 = xRam000000011d81cc90;
      }
      else if (iVar5 == 0x21) {
        xVar13 = xRam000000011d81cc98;
      }
      else if (iVar5 == 0x22) {
        xVar13 = xRam000000011d81cca0;
      }
      else if (iVar5 == 0x23) {
        xVar13 = xRam000000011d81cca8;
      }
      else if (iVar5 == 0x24) {
        xVar13 = xRam000000011d81ccb0;
      }
      else if (iVar5 == 0x25) {
        xVar13 = xRam000000011d81ccb8;
      }
      else if (iVar5 == 0x26) {
        xVar13 = xRam000000011d81ccc0;
      }
      else if (iVar5 == 0x27) {
        xVar13 = xRam000000011d81ccc8;
      }
      else if (iVar5 == 0x28) {
        xVar13 = xRam000000011d81ccd0;
      }
      else if (iVar5 == 0x29) {
        xVar13 = xRam000000011d81ccd8;
      }
      else if (iVar5 == 0x2a) {
        xVar13 = xRam000000011d81cce0;
      }
      else if (iVar5 == 0x2b) {
        xVar13 = xRam000000011d81cce8;
      }
      else if (iVar5 == 0x2c) {
        xVar13 = xRam000000011d81ccf0;
      }
      else if (iVar5 == 0x2d) {
        xVar13 = xRam000000011d81ccf8;
      }
      else if (iVar5 == 0x2e) {
        xVar13 = xRam000000011d81cd00;
      }
      else if (iVar5 == 0x2f) {
        xVar13 = xRam000000011d81cd08;
      }
      else if (iVar5 == 0x30) {
        xVar13 = xRam000000011d81cd10;
      }
      else if (iVar5 == 0x31) {
        xVar13 = xRam000000011d81cd18;
      }
      else if (iVar5 == 0x32) {
        xVar13 = xRam000000011d81cd20;
      }
      else if (iVar5 == 0x33) {
        xVar13 = xRam000000011d81cd28;
      }
      else {
        xVar13 = xRam000000011d81cd30;
        if (iVar5 != 0x34) {
          xVar13 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x6d1,xRam000000011d81d078,xVar13,*(xunknown2 *)(unaff_x20 + 2));
    }
    if (xStack00000000000000c8._1_1_ == '\0') {
      func_0x00011d7ffeb0(*(int8 *)(unaff_x20 + 0xc6) + 0xbdc,0);
      *piRam000000011d81cdb8 = 0;
      *pxRam000000011d81cf40 = 0;
      *puRam000000011d81cf30 = 0;
      *pxRam000000011d81d080 = 0;
      *pxRam000000011d81d088 = 0;
      *pxRam000000011d81cde0 = 0;
      if (*pcRam000000011d81cea8 != '\0') {
        *pcRam000000011d81cea8 = '\0';
      }
      pcVar3 = pcRam000000011d81ce68;
      if (*pcRam000000011d81ce68 != '\0') {
        func_0x00011daf0850(4,0);
        *pcVar3 = '\0';
      }
      if (iStack0000000000000088 == 0) {
        func_0x00011d7fdcc0(1);
        func_0x00011d7fdd00(1);
      }
      iVar5 = func_0x00011d729a90(in_stack_00000070._4_4_);
      if (iVar5 != 0) {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&xStack00000000000000f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
              (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
            if (iVar5 == 1) {
              xVar13 = xRam000000011d81cba0;
            }
            else if (iVar5 == 2) {
              xVar13 = xRam000000011d81cb98;
            }
            else if (iVar5 == 3) {
              xVar13 = xRam000000011d81cba8;
            }
            else if (iVar5 == 4) {
              xVar13 = xRam000000011d81cbb0;
            }
            else if (iVar5 == 5) {
              xVar13 = xRam000000011d81cbb8;
            }
            else if (iVar5 == 6) {
              xVar13 = xRam000000011d81cbc0;
            }
            else if (iVar5 == 7) {
              xVar13 = xRam000000011d81cbc8;
            }
            else if (iVar5 == 8) {
              xVar13 = xRam000000011d81cbd0;
            }
            else if (iVar5 == 9) {
              xVar13 = xRam000000011d81cbd8;
            }
            else if (iVar5 == 10) {
              xVar13 = xRam000000011d81cbe0;
            }
            else if (iVar5 == 0xb) {
              xVar13 = xRam000000011d81cbe8;
            }
            else if (iVar5 == 0xc) {
              xVar13 = xRam000000011d81cbf0;
            }
            else if (iVar5 == 0xd) {
              xVar13 = xRam000000011d81cbf8;
            }
            else if (iVar5 == 0xe) {
              xVar13 = xRam000000011d81cc00;
            }
            else if (iVar5 == 0xf) {
              xVar13 = xRam000000011d81cc08;
            }
            else if (iVar5 == 0x10) {
              xVar13 = xRam000000011d81cc10;
            }
            else if (iVar5 == 0x11) {
              xVar13 = xRam000000011d81cc18;
            }
            else if (iVar5 == 0x12) {
              xVar13 = xRam000000011d81cc20;
            }
            else if (iVar5 == 0x13) {
              xVar13 = xRam000000011d81cc28;
            }
            else if (iVar5 == 0x14) {
              xVar13 = xRam000000011d81cc30;
            }
            else if (iVar5 == 0x15) {
              xVar13 = xRam000000011d81cc38;
            }
            else if (iVar5 == 0x16) {
              xVar13 = xRam000000011d81cc40;
            }
            else if (iVar5 == 0x17) {
              xVar13 = xRam000000011d81cc48;
            }
            else if (iVar5 == 0x18) {
              xVar13 = xRam000000011d81cc50;
            }
            else if (iVar5 == 0x19) {
              xVar13 = xRam000000011d81cc58;
            }
            else if (iVar5 == 0x1a) {
              xVar13 = xRam000000011d81cc60;
            }
            else if (iVar5 == 0x1b) {
              xVar13 = xRam000000011d81cc68;
            }
            else if (iVar5 == 0x1c) {
              xVar13 = xRam000000011d81cc70;
            }
            else if (iVar5 == 0x1d) {
              xVar13 = xRam000000011d81cc78;
            }
            else if (iVar5 == 0x1e) {
              xVar13 = xRam000000011d81cc80;
            }
            else if (iVar5 == 0x1f) {
              xVar13 = xRam000000011d81cc88;
            }
            else if (iVar5 == 0x20) {
              xVar13 = xRam000000011d81cc90;
            }
            else if (iVar5 == 0x21) {
              xVar13 = xRam000000011d81cc98;
            }
            else if (iVar5 == 0x22) {
              xVar13 = xRam000000011d81cca0;
            }
            else if (iVar5 == 0x23) {
              xVar13 = xRam000000011d81cca8;
            }
            else if (iVar5 == 0x24) {
              xVar13 = xRam000000011d81ccb0;
            }
            else if (iVar5 == 0x25) {
              xVar13 = xRam000000011d81ccb8;
            }
            else if (iVar5 == 0x26) {
              xVar13 = xRam000000011d81ccc0;
            }
            else if (iVar5 == 0x27) {
              xVar13 = xRam000000011d81ccc8;
            }
            else if (iVar5 == 0x28) {
              xVar13 = xRam000000011d81ccd0;
            }
            else if (iVar5 == 0x29) {
              xVar13 = xRam000000011d81ccd8;
            }
            else if (iVar5 == 0x2a) {
              xVar13 = xRam000000011d81cce0;
            }
            else if (iVar5 == 0x2b) {
              xVar13 = xRam000000011d81cce8;
            }
            else if (iVar5 == 0x2c) {
              xVar13 = xRam000000011d81ccf0;
            }
            else if (iVar5 == 0x2d) {
              xVar13 = xRam000000011d81ccf8;
            }
            else if (iVar5 == 0x2e) {
              xVar13 = xRam000000011d81cd00;
            }
            else if (iVar5 == 0x2f) {
              xVar13 = xRam000000011d81cd08;
            }
            else if (iVar5 == 0x30) {
              xVar13 = xRam000000011d81cd10;
            }
            else if (iVar5 == 0x31) {
              xVar13 = xRam000000011d81cd18;
            }
            else if (iVar5 == 0x32) {
              xVar13 = xRam000000011d81cd20;
            }
            else if (iVar5 == 0x33) {
              xVar13 = xRam000000011d81cd28;
            }
            else {
              xVar13 = xRam000000011d81cd30;
              if (iVar5 != 0x34) {
                xVar13 = xRam000000011d81caf8;
              }
            }
            (*pcVar8)(xRam000000011d81cd80,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                      xRam000000011d81cd70,0x6ed,xVar13);
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        if (iVar5 == 1) {
          xVar13 = xRam000000011d81cba0;
        }
        else if (iVar5 == 2) {
          xVar13 = xRam000000011d81cb98;
        }
        else if (iVar5 == 3) {
          xVar13 = xRam000000011d81cba8;
        }
        else if (iVar5 == 4) {
          xVar13 = xRam000000011d81cbb0;
        }
        else if (iVar5 == 5) {
          xVar13 = xRam000000011d81cbb8;
        }
        else if (iVar5 == 6) {
          xVar13 = xRam000000011d81cbc0;
        }
        else if (iVar5 == 7) {
          xVar13 = xRam000000011d81cbc8;
        }
        else if (iVar5 == 8) {
          xVar13 = xRam000000011d81cbd0;
        }
        else if (iVar5 == 9) {
          xVar13 = xRam000000011d81cbd8;
        }
        else if (iVar5 == 10) {
          xVar13 = xRam000000011d81cbe0;
        }
        else if (iVar5 == 0xb) {
          xVar13 = xRam000000011d81cbe8;
        }
        else if (iVar5 == 0xc) {
          xVar13 = xRam000000011d81cbf0;
        }
        else if (iVar5 == 0xd) {
          xVar13 = xRam000000011d81cbf8;
        }
        else if (iVar5 == 0xe) {
          xVar13 = xRam000000011d81cc00;
        }
        else if (iVar5 == 0xf) {
          xVar13 = xRam000000011d81cc08;
        }
        else if (iVar5 == 0x10) {
          xVar13 = xRam000000011d81cc10;
        }
        else if (iVar5 == 0x11) {
          xVar13 = xRam000000011d81cc18;
        }
        else if (iVar5 == 0x12) {
          xVar13 = xRam000000011d81cc20;
        }
        else if (iVar5 == 0x13) {
          xVar13 = xRam000000011d81cc28;
        }
        else if (iVar5 == 0x14) {
          xVar13 = xRam000000011d81cc30;
        }
        else if (iVar5 == 0x15) {
          xVar13 = xRam000000011d81cc38;
        }
        else if (iVar5 == 0x16) {
          xVar13 = xRam000000011d81cc40;
        }
        else if (iVar5 == 0x17) {
          xVar13 = xRam000000011d81cc48;
        }
        else if (iVar5 == 0x18) {
          xVar13 = xRam000000011d81cc50;
        }
        else if (iVar5 == 0x19) {
          xVar13 = xRam000000011d81cc58;
        }
        else if (iVar5 == 0x1a) {
          xVar13 = xRam000000011d81cc60;
        }
        else if (iVar5 == 0x1b) {
          xVar13 = xRam000000011d81cc68;
        }
        else if (iVar5 == 0x1c) {
          xVar13 = xRam000000011d81cc70;
        }
        else if (iVar5 == 0x1d) {
          xVar13 = xRam000000011d81cc78;
        }
        else if (iVar5 == 0x1e) {
          xVar13 = xRam000000011d81cc80;
        }
        else if (iVar5 == 0x1f) {
          xVar13 = xRam000000011d81cc88;
        }
        else if (iVar5 == 0x20) {
          xVar13 = xRam000000011d81cc90;
        }
        else if (iVar5 == 0x21) {
          xVar13 = xRam000000011d81cc98;
        }
        else if (iVar5 == 0x22) {
          xVar13 = xRam000000011d81cca0;
        }
        else if (iVar5 == 0x23) {
          xVar13 = xRam000000011d81cca8;
        }
        else if (iVar5 == 0x24) {
          xVar13 = xRam000000011d81ccb0;
        }
        else if (iVar5 == 0x25) {
          xVar13 = xRam000000011d81ccb8;
        }
        else if (iVar5 == 0x26) {
          xVar13 = xRam000000011d81ccc0;
        }
        else if (iVar5 == 0x27) {
          xVar13 = xRam000000011d81ccc8;
        }
        else if (iVar5 == 0x28) {
          xVar13 = xRam000000011d81ccd0;
        }
        else if (iVar5 == 0x29) {
          xVar13 = xRam000000011d81ccd8;
        }
        else if (iVar5 == 0x2a) {
          xVar13 = xRam000000011d81cce0;
        }
        else if (iVar5 == 0x2b) {
          xVar13 = xRam000000011d81cce8;
        }
        else if (iVar5 == 0x2c) {
          xVar13 = xRam000000011d81ccf0;
        }
        else if (iVar5 == 0x2d) {
          xVar13 = xRam000000011d81ccf8;
        }
        else if (iVar5 == 0x2e) {
          xVar13 = xRam000000011d81cd00;
        }
        else if (iVar5 == 0x2f) {
          xVar13 = xRam000000011d81cd08;
        }
        else if (iVar5 == 0x30) {
          xVar13 = xRam000000011d81cd10;
        }
        else if (iVar5 == 0x31) {
          xVar13 = xRam000000011d81cd18;
        }
        else if (iVar5 == 0x32) {
          xVar13 = xRam000000011d81cd20;
        }
        else if (iVar5 == 0x33) {
          xVar13 = xRam000000011d81cd28;
        }
        else {
          xVar13 = xRam000000011d81cd30;
          if (iVar5 != 0x34) {
            xVar13 = xRam000000011d81caf8;
          }
        }
        func_0x00011ca37134(0,xRam000000011d81cd98,0x6ed,xRam000000011d81cd90,xVar13);
      }
      cVar4 = func_0x00011d7429d0(unaff_x20[1]);
      if (cVar4 != '\0') {
        func_0x00011da35800(3);
      }
      func_0x00011da35800(1);
      *(xunknown4 *)(unaff_x19 + 0x10) = 8;
      func_0x00011d829ba0(in_stack_00000070._4_4_,0);
      cVar4 = *(char *)(unaff_x19 + 0x1c);
      goto joined_r0x00011d8009b8;
    }
  }
  *(xunknown4 *)(unaff_x19 + 0x10) = 8;
  func_0x00011d829ba0(in_stack_00000070._4_4_,0);
  cVar4 = *(char *)(unaff_x19 + 0x1c);
joined_r0x00011d8009b8:
  if (cVar4 != '\0') {
    func_0x00011da46840();
    iVar5 = func_0x00011da323f0(unaff_w28,0x80000000);
    if (iVar5 != 0) {
      pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar6 = func_0x00011da31800(&xStack00000000000000f8), iVar6 == 0)) &&
           (((*(uint2 *)*pxVar15 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
        {
          if (iVar5 == 1) {
            xVar13 = xRam000000011d81cba0;
          }
          else if (iVar5 == 2) {
            xVar13 = xRam000000011d81cb98;
          }
          else if (iVar5 == 3) {
            xVar13 = xRam000000011d81cba8;
          }
          else if (iVar5 == 4) {
            xVar13 = xRam000000011d81cbb0;
          }
          else if (iVar5 == 5) {
            xVar13 = xRam000000011d81cbb8;
          }
          else if (iVar5 == 6) {
            xVar13 = xRam000000011d81cbc0;
          }
          else if (iVar5 == 7) {
            xVar13 = xRam000000011d81cbc8;
          }
          else if (iVar5 == 8) {
            xVar13 = xRam000000011d81cbd0;
          }
          else if (iVar5 == 9) {
            xVar13 = xRam000000011d81cbd8;
          }
          else if (iVar5 == 10) {
            xVar13 = xRam000000011d81cbe0;
          }
          else if (iVar5 == 0xb) {
            xVar13 = xRam000000011d81cbe8;
          }
          else if (iVar5 == 0xc) {
            xVar13 = xRam000000011d81cbf0;
          }
          else if (iVar5 == 0xd) {
            xVar13 = xRam000000011d81cbf8;
          }
          else if (iVar5 == 0xe) {
            xVar13 = xRam000000011d81cc00;
          }
          else if (iVar5 == 0xf) {
            xVar13 = xRam000000011d81cc08;
          }
          else if (iVar5 == 0x10) {
            xVar13 = xRam000000011d81cc10;
          }
          else if (iVar5 == 0x11) {
            xVar13 = xRam000000011d81cc18;
          }
          else if (iVar5 == 0x12) {
            xVar13 = xRam000000011d81cc20;
          }
          else if (iVar5 == 0x13) {
            xVar13 = xRam000000011d81cc28;
          }
          else if (iVar5 == 0x14) {
            xVar13 = xRam000000011d81cc30;
          }
          else if (iVar5 == 0x15) {
            xVar13 = xRam000000011d81cc38;
          }
          else if (iVar5 == 0x16) {
            xVar13 = xRam000000011d81cc40;
          }
          else if (iVar5 == 0x17) {
            xVar13 = xRam000000011d81cc48;
          }
          else if (iVar5 == 0x18) {
            xVar13 = xRam000000011d81cc50;
          }
          else if (iVar5 == 0x19) {
            xVar13 = xRam000000011d81cc58;
          }
          else if (iVar5 == 0x1a) {
            xVar13 = xRam000000011d81cc60;
          }
          else if (iVar5 == 0x1b) {
            xVar13 = xRam000000011d81cc68;
          }
          else if (iVar5 == 0x1c) {
            xVar13 = xRam000000011d81cc70;
          }
          else if (iVar5 == 0x1d) {
            xVar13 = xRam000000011d81cc78;
          }
          else if (iVar5 == 0x1e) {
            xVar13 = xRam000000011d81cc80;
          }
          else if (iVar5 == 0x1f) {
            xVar13 = xRam000000011d81cc88;
          }
          else if (iVar5 == 0x20) {
            xVar13 = xRam000000011d81cc90;
          }
          else if (iVar5 == 0x21) {
            xVar13 = xRam000000011d81cc98;
          }
          else if (iVar5 == 0x22) {
            xVar13 = xRam000000011d81cca0;
          }
          else if (iVar5 == 0x23) {
            xVar13 = xRam000000011d81cca8;
          }
          else if (iVar5 == 0x24) {
            xVar13 = xRam000000011d81ccb0;
          }
          else if (iVar5 == 0x25) {
            xVar13 = xRam000000011d81ccb8;
          }
          else if (iVar5 == 0x26) {
            xVar13 = xRam000000011d81ccc0;
          }
          else if (iVar5 == 0x27) {
            xVar13 = xRam000000011d81ccc8;
          }
          else if (iVar5 == 0x28) {
            xVar13 = xRam000000011d81ccd0;
          }
          else if (iVar5 == 0x29) {
            xVar13 = xRam000000011d81ccd8;
          }
          else if (iVar5 == 0x2a) {
            xVar13 = xRam000000011d81cce0;
          }
          else if (iVar5 == 0x2b) {
            xVar13 = xRam000000011d81cce8;
          }
          else if (iVar5 == 0x2c) {
            xVar13 = xRam000000011d81ccf0;
          }
          else if (iVar5 == 0x2d) {
            xVar13 = xRam000000011d81ccf8;
          }
          else if (iVar5 == 0x2e) {
            xVar13 = xRam000000011d81cd00;
          }
          else if (iVar5 == 0x2f) {
            xVar13 = xRam000000011d81cd08;
          }
          else if (iVar5 == 0x30) {
            xVar13 = xRam000000011d81cd10;
          }
          else if (iVar5 == 0x31) {
            xVar13 = xRam000000011d81cd18;
          }
          else if (iVar5 == 0x32) {
            xVar13 = xRam000000011d81cd20;
          }
          else if (iVar5 == 0x33) {
            xVar13 = xRam000000011d81cd28;
          }
          else {
            xVar13 = xRam000000011d81cd30;
            if (iVar5 != 0x34) {
              xVar13 = xRam000000011d81caf8;
            }
          }
          (*pcVar8)(xRam000000011d81d090,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x708,xVar13);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar5 == 1) {
        xVar13 = xRam000000011d81cba0;
      }
      else if (iVar5 == 2) {
        xVar13 = xRam000000011d81cb98;
      }
      else if (iVar5 == 3) {
        xVar13 = xRam000000011d81cba8;
      }
      else if (iVar5 == 4) {
        xVar13 = xRam000000011d81cbb0;
      }
      else if (iVar5 == 5) {
        xVar13 = xRam000000011d81cbb8;
      }
      else if (iVar5 == 6) {
        xVar13 = xRam000000011d81cbc0;
      }
      else if (iVar5 == 7) {
        xVar13 = xRam000000011d81cbc8;
      }
      else if (iVar5 == 8) {
        xVar13 = xRam000000011d81cbd0;
      }
      else if (iVar5 == 9) {
        xVar13 = xRam000000011d81cbd8;
      }
      else if (iVar5 == 10) {
        xVar13 = xRam000000011d81cbe0;
      }
      else if (iVar5 == 0xb) {
        xVar13 = xRam000000011d81cbe8;
      }
      else if (iVar5 == 0xc) {
        xVar13 = xRam000000011d81cbf0;
      }
      else if (iVar5 == 0xd) {
        xVar13 = xRam000000011d81cbf8;
      }
      else if (iVar5 == 0xe) {
        xVar13 = xRam000000011d81cc00;
      }
      else if (iVar5 == 0xf) {
        xVar13 = xRam000000011d81cc08;
      }
      else if (iVar5 == 0x10) {
        xVar13 = xRam000000011d81cc10;
      }
      else if (iVar5 == 0x11) {
        xVar13 = xRam000000011d81cc18;
      }
      else if (iVar5 == 0x12) {
        xVar13 = xRam000000011d81cc20;
      }
      else if (iVar5 == 0x13) {
        xVar13 = xRam000000011d81cc28;
      }
      else if (iVar5 == 0x14) {
        xVar13 = xRam000000011d81cc30;
      }
      else if (iVar5 == 0x15) {
        xVar13 = xRam000000011d81cc38;
      }
      else if (iVar5 == 0x16) {
        xVar13 = xRam000000011d81cc40;
      }
      else if (iVar5 == 0x17) {
        xVar13 = xRam000000011d81cc48;
      }
      else if (iVar5 == 0x18) {
        xVar13 = xRam000000011d81cc50;
      }
      else if (iVar5 == 0x19) {
        xVar13 = xRam000000011d81cc58;
      }
      else if (iVar5 == 0x1a) {
        xVar13 = xRam000000011d81cc60;
      }
      else if (iVar5 == 0x1b) {
        xVar13 = xRam000000011d81cc68;
      }
      else if (iVar5 == 0x1c) {
        xVar13 = xRam000000011d81cc70;
      }
      else if (iVar5 == 0x1d) {
        xVar13 = xRam000000011d81cc78;
      }
      else if (iVar5 == 0x1e) {
        xVar13 = xRam000000011d81cc80;
      }
      else if (iVar5 == 0x1f) {
        xVar13 = xRam000000011d81cc88;
      }
      else if (iVar5 == 0x20) {
        xVar13 = xRam000000011d81cc90;
      }
      else if (iVar5 == 0x21) {
        xVar13 = xRam000000011d81cc98;
      }
      else if (iVar5 == 0x22) {
        xVar13 = xRam000000011d81cca0;
      }
      else if (iVar5 == 0x23) {
        xVar13 = xRam000000011d81cca8;
      }
      else if (iVar5 == 0x24) {
        xVar13 = xRam000000011d81ccb0;
      }
      else if (iVar5 == 0x25) {
        xVar13 = xRam000000011d81ccb8;
      }
      else if (iVar5 == 0x26) {
        xVar13 = xRam000000011d81ccc0;
      }
      else if (iVar5 == 0x27) {
        xVar13 = xRam000000011d81ccc8;
      }
      else if (iVar5 == 0x28) {
        xVar13 = xRam000000011d81ccd0;
      }
      else if (iVar5 == 0x29) {
        xVar13 = xRam000000011d81ccd8;
      }
      else if (iVar5 == 0x2a) {
        xVar13 = xRam000000011d81cce0;
      }
      else if (iVar5 == 0x2b) {
        xVar13 = xRam000000011d81cce8;
      }
      else if (iVar5 == 0x2c) {
        xVar13 = xRam000000011d81ccf0;
      }
      else if (iVar5 == 0x2d) {
        xVar13 = xRam000000011d81ccf8;
      }
      else if (iVar5 == 0x2e) {
        xVar13 = xRam000000011d81cd00;
      }
      else if (iVar5 == 0x2f) {
        xVar13 = xRam000000011d81cd08;
      }
      else if (iVar5 == 0x30) {
        xVar13 = xRam000000011d81cd10;
      }
      else if (iVar5 == 0x31) {
        xVar13 = xRam000000011d81cd18;
      }
      else if (iVar5 == 0x32) {
        xVar13 = xRam000000011d81cd20;
      }
      else if (iVar5 == 0x33) {
        xVar13 = xRam000000011d81cd28;
      }
      else {
        xVar13 = xRam000000011d81cd30;
        if (iVar5 != 0x34) {
          xVar13 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x708,xRam000000011d81d098,xVar13);
    }
  }
  *(uint4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18) =
       *(uint4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18) | 0x10;
  pxVar15 = *(xunknown8 **)(unaff_x22 + 0xd50);
  if (((((*(uint2 *)*pxVar15 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
      (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) {
    if (((*(uint2 *)*pxVar15 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011d81d0a0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x710);
    }
    iVar1 = *(int2 *)*pxRam000000011d81cd68;
    if (iVar1 != -1) {
      *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
    }
  }
  func_0x00011da31390(unaff_w23,unaff_w24);
  return iVar7;
}
