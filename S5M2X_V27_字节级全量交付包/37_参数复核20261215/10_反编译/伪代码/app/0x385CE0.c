
void F_385CE0(char *param_1,uint4 param_2,int8 *param_3,xunknown8 param_4,xunknown8 param_5,int8 param_6)

{
  xunknown1 *pxVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  uint4 uVar5;
  uint1 uVar6;
  int4 iVar7;
  bool bVar8;
  unkuint3 Var9;
  bool bVar10;
  int2 *piVar11;
  int8 iVar12;
  char cVar13;
  xunknown1 xVar14;
  uint2 uVar15;
  int2 iVar16;
  int4 *piVar17;
  xunknown1 *pxVar19;
  xunknown1 *pxVar18;
  uint4 uVar20;
  int4 iVar21;
  xunknown4 xVar22;
  xunknown8 xVar23;
  uint1 uVar24;
  int2 iVar25;
  int4 iVar26;
  xunknown8 xVar27;
  int8 iVar28;
  xunknown1 *pxVar29;
  uint2 uVar30;
  uint4 uVar31;
  uint4 uVar32;
  int4 *piVar33;
  int4 iVar34;
  int2 *piVar35;
  char *pcVar36;
  char *extraout_x11;
  uint4 uVar37;
  uint2 *puVar38;
  int8 iVar39;
  int2 *piVar40;
  uint1 uStack_5d;
  xunknown4 xStack_5c;
  xunknown4 xStack_58;
  uint1 uStack_54;
  uint1 uStack_53;
  uint1 uStack_52;
  uint1 uStack_51;
  uint1 uStack_50;
  uint1 uStack_4f;
  uint1 uStack_4c;
  uint1 uStack_4b;
  uint1 uStack_4a;
  uint1 uStack_49;
  xunknown2 xStack_48;
  xunknown2 xStack_46;
  xunknown2 xStack_44;
  xunknown2 xStack_42;
  xunknown8 xStack_40;
  int2 iStack_38;
  int2 iStack_36;
  xunknown8 xStack_30;
  xunknown4 xStack_28;
  xunknown4 xStack_24;
  xunknown4 xStack_20;
  xunknown8 xStack_18;
  uint4 uStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  piVar35 = piRam000000011cdbd4b0;
  param_2 = param_2 & 0xff;
  uStack_5d = 0;
  uVar5 = *(uint4 *)(piRam000000011cdbd4b0 + 0x2c);
  piVar33 = (int4 *)param_3[1];
  iVar16 = (int2)*(xunknown4 *)*param_3 + (int2)(((xunknown4 *)*param_3)[2] - 1 >> 1);
  *piRam000000011cdbd4b0 = iVar16;
  iVar25 = (int2)*(xunknown4 *)(*param_3 + 4) + (int2)(*(int4 *)(*param_3 + 0xc) - 1U >> 1);
  piVar35[1] = iVar25;
  iVar26 = *piVar33;
  *(int4 *)(piVar35 + 2) = iVar26;
  *(int4 *)(piVar35 + 4) = piVar33[1];
  iVar21 = piVar33[2];
  *(int4 *)(piVar35 + 6) = iVar21;
  *(int4 *)(piVar35 + 8) = piVar33[3];
  uVar15 = *(uint2 *)(param_3 + 2);
  uVar30 = *(uint2 *)((int8)param_3 + 0x12);
  *(uint4 *)(piVar35 + 2) = iVar26 * (uint4)uVar15;
  *(uint4 *)(piVar35 + 4) = *(int4 *)(piVar35 + 4) * (uint4)uVar30;
  iVar21 = (uint4)uVar15 * iVar21;
  iVar34 = (uint4)uVar30 * *(int4 *)(piVar35 + 8);
  *(int4 *)(piVar35 + 6) = iVar21;
  *(int4 *)(piVar35 + 8) = iVar34;
  *piVar35 = iVar16 * (int2)param_3[2];
  piVar35[1] = iVar25 * *(int2 *)((int8)param_3 + 0x12);
  iVar39 = iRam000000011cdbd4c0;
  iVar26 = *(int4 *)(iRam000000011cdbd4b8 + 0x6f0);
  if (iVar26 == 2) {
    *(xunknown4 *)(iRam000000011cdbd4c0 + 0xdc) = 0;
    *(xunknown4 *)(iVar39 + 0xe4) = 0;
  }
  iVar12 = iRam000000011cdbd4d8;
  iVar28 = iRam000000011cdbd4d0;
  iVar39 = iRam000000011cdbd4c0;
  piVar35 = piRam000000011cdbd4b0;
  uVar15 = *(uint2 *)(iRam000000011cdbd4c0 + 8) & 0xfff;
  if (uVar15 < 6) {
    if (uVar15 < 4) {
      if ((*(uint2 *)(iRam000000011cdbd4c0 + 8) & 0xfff) != 0) {
        if (uVar15 != 1) goto code_r0x00011cdbbfa8;
        if (*(char *)(iRam000000011cdbd4d0 + 0xb0) == '\x12') {
          if (*(char *)(iRam000000011cdbd4d0 + 0x2b7) == '\x01') {
            iVar25 = *(int2 *)(iRam000000011cdbd4d0 + 0x2b8) + 1;
            iVar16 = 0x15;
          }
          else {
            iVar16 = *(int2 *)(iRam000000011cdbd4d0 + 0x2ba) + 1;
            iVar25 = 0xf;
          }
          func_0x00011cdbb1f0(*(xunknown2 *)(iRam000000011cdbd4d0 + 0x282),iVar16,iVar25,param_2,
                              piRam000000011cdbd4b0 + 10);
          uVar32 = 3;
        }
        else if (*(char *)(iRam000000011cdbd4d0 + 0xb0) == '\x14') {
          uVar15 = *(uint2 *)(iRam000000011cdbd4d0 + 700);
          if (uVar15 == 4) {
            xVar27 = 9;
            xVar23 = 9;
          }
          else if (uVar15 < 5) {
            if (uVar15 < 3) {
              if (uVar15 == 0) {
code_r0x00011cdbbe44:
                xVar27 = 3;
                xVar23 = 3;
              }
              else {
                xVar27 = 5;
                xVar23 = 5;
              }
            }
            else {
              xVar27 = 7;
              xVar23 = 7;
            }
          }
          else if (uVar15 == 6) {
            xVar27 = 5;
            xVar23 = 7;
          }
          else if (uVar15 < 6) {
            xVar27 = 0xb;
            xVar23 = 0xb;
          }
          else if (uVar15 == 7) {
            xVar27 = 5;
            xVar23 = 9;
          }
          else {
            if (uVar15 == 8) goto code_r0x00011cdbbe44;
            func_0x00011d3c1460(0,uVar15,xRam000000011cdbd4c8,0x11d);
            xVar27 = 5;
            xVar23 = 5;
          }
          func_0x00011cdbb1f0(*(xunknown2 *)(iRam000000011cdbd4d0 + 0x282),xVar23,xVar27,param_2,
                              piRam000000011cdbd4b0 + 10);
          uVar32 = 4;
        }
        else {
          *(xunknown8 *)(piRam000000011cdbd4b0 + 10) = xRam000000011cdbd4e8;
          if (param_2 == 0xa4) {
            piVar35[0xc] = 0xf0;
          }
          else {
            piVar35[0xd] = (int2)((uint8)(param_2 * 0xf0 + 0x12) / 0x24);
          }
          uVar32 = 2;
        }
        uStack_5d = 1;
        *(xunknown1 *)(piRam000000011cdbd4b0 + 0x1b7) = 0;
        goto code_r0x00011cdbbfb0;
      }
      if (*(int4 *)(iRam000000011cdbd4c0 + 0xe8) != 0) {
        func_0x00011d3c1440(0,xRam000000011cdbd4c8,0x1c6);
        uStack_5d = 0;
code_r0x00011cdbc900:
        piVar35 = piRam000000011cdbd4b0;
        func_0x00011cdbb7d0(param_2,piRam000000011cdbd4b0 + 2,&xStack_18);
        iStack_38 = *piVar35;
        iStack_36 = piVar35[1];
        xStack_30 = CONCAT44(xStack_30._4_4_,*(xunknown4 *)piVar35);
        uVar32 = 0xff;
        xStack_40 = xStack_18;
        goto code_r0x00011cdbbfec;
      }
      cVar13 = *(char *)(iRam000000011cdbd4d0 + 0xb0);
      if ((*(char *)(iRam000000011cdbd4d0 + 0x115) == '\x01') || (cVar13 != '\t')) {
        piRam000000011cdbd4b0[10] = *(int2 *)(iRam000000011cdbd4d8 + 0x9a2);
        piVar35[0xb] = *(int2 *)(iVar12 + 0x9a4);
        piVar35 = piRam000000011cdbd4b0;
        uVar15 = (uint2)*(uint1 *)(iVar28 + 0x2d9);
        uVar30 = uVar15;
        if (*(uint1 *)(iVar28 + 0x2d9) != 1) {
          uVar15 = *(uint2 *)(iVar12 + 0x9a6);
          uVar30 = *(uint2 *)(iVar12 + 0x9a8);
        }
        piRam000000011cdbd4b0[0xd] = uVar30;
        piVar35[0xc] = uVar15;
        uStack_5d = 1;
      }
      else {
        piRam000000011cdbd4b0[10] = *(int2 *)(iRam000000011cdbd4d0 + 0xf4);
        piVar35[0xb] = *(int2 *)(iVar28 + 0xf6);
        piVar35[0xc] = *(int2 *)(iVar28 + 0xec);
        piVar35[0xd] = *(int2 *)(iVar28 + 0xee);
        uStack_5d = 1;
        func_0x00011cdbb690(param_2,iVar21,iVar34);
        if (uStack_5d == 0) goto code_r0x00011cdbc900;
        cVar13 = *(char *)(iVar28 + 0xb0);
        iVar26 = *(int4 *)(iRam000000011cdbd4b8 + 0x6f0);
      }
      iVar39 = iRam000000011cdbd4c0;
      piVar35 = piRam000000011cdbd4b0;
      if (cVar13 == '\x11') {
        uVar37 = (*(uint2 *)(iRam000000011cdbd4e0 + 0x558e) + 0x80) * 2 & 0xfffe;
        piRam000000011cdbd4b0[0xe] = piRam000000011cdbd4b0[10];
        piVar35[0xf] = piVar35[0xb];
        uVar32 = (uint2)piVar35[0xc] * uVar37 >> 8;
        if (0xffff < uVar32) {
          uVar32 = 0xffff;
        }
        piVar35[0x10] = (int2)uVar32;
        uVar32 = (uint2)piVar35[0xd] * uVar37 >> 8;
        if (0xffff < uVar32) {
          uVar32 = 0xffff;
        }
        piVar35[0x11] = (int2)uVar32;
        iVar39 = iRam000000011cdbd4c0;
        uStack_5d = uStack_5d + 1;
        if (iVar26 == 2) {
          *(xunknown4 *)(iRam000000011cdbd4c0 + 0xc0) = *(xunknown4 *)(piVar35 + 10);
          *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
          xVar22 = *(xunknown4 *)(piVar35 + 0x10);
          *(xunknown4 *)(iVar39 + 200) = *(xunknown4 *)(piVar35 + 0xe);
          *(xunknown4 *)(iVar39 + 0xcc) = xVar22;
        }
        uVar32 = 1;
      }
      else {
        if (iVar26 == 2) {
          xVar22 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
          *(xunknown4 *)(iRam000000011cdbd4c0 + 0xc0) = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
          *(xunknown4 *)(iVar39 + 0xc4) = xVar22;
        }
        uVar32 = 0;
      }
      goto code_r0x00011cdbbf04;
    }
    if (*(int4 *)(iRam000000011cdbd4d8 + 0x2ea0) == 1) {
      xStack_18 = *(xunknown8 *)(iRam000000011cdbd4d8 + 0x2e2c);
      func_0x00011cd8ddf0(&xStack_18);
      if ((((*(int2 *)(iVar12 + 0x279a) != -1) && (*(int2 *)(iVar12 + 0x279c) != -1)) &&
          (*(int2 *)(iVar12 + 0x279e) != -1)) &&
         ((*(int2 *)(iVar12 + 0x27a0) != -1 && (*(char *)(iVar39 + 0xf5) == '\0')))) {
        uVar24 = *(uint1 *)(iRam000000011cdbd4d0 + 0x1ac);
        if ((uVar24 == 0xff) &&
           ((*(int2 *)(iVar39 + 8) != 0x2004 || (uVar24 = *(uint1 *)(iRam000000011cdbd4d0 + 0x1ad), uVar24 == 0xff))))
        {
          iVar26 = (int4)*(int2 *)(iRam000000011cdbd4d8 + 0x2798);
          if (iVar26 == 0) {
            uVar24 = *(uint1 *)(iRam000000011cdbd4d8 + 0x1109);
            if (1 < uVar24) {
              uVar24 = 0;
            }
          }
          else if ((iVar26 < 0) || (uVar24 = 1, 2 < iVar26 - 3U)) {
            uVar24 = 0;
          }
        }
        uVar6 = *(uint1 *)(iRam000000011cdbd4e0 + 0x5597);
        uVar37 = (uint4)xStack_18._4_2_ * (uint4)*(uint1 *)(iRam000000011cdbd4e0 + 0x5596);
        uVar32 = uVar37 >> 8;
        uVar15 = (uint2)(uVar37 >> 8);
        if (uVar32 < uVar6 || uVar32 == uVar6) {
          uVar15 = (uint2)uVar6;
        }
        uVar32 = (uint4)xStack_18._6_2_ * (uint4)*(uint1 *)(iRam000000011cdbd4e0 + 0x5596);
        uVar30 = (uint2)(uVar32 >> 8);
        if (uVar32 >> 8 <= (uint4)uVar6) {
          uVar30 = (uint2)uVar6;
        }
        if (uVar24 == 0) {
          xStack_30 = CONCAT26(uVar30,CONCAT24(uVar15,CONCAT22(*(int2 *)(iVar12 + 0x27a0),*(int2 *)(iVar12 + 0x279e)))
                              );
          func_0x00011cd8ddf0();
          piVar35 = piRam000000011cdbd4b0;
          *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = (xunknown4)xStack_30;
          *(xunknown4 *)(piVar35 + 0xc) = xStack_30._4_4_;
          *(xunknown4 *)(piVar35 + 0xe) = (xunknown4)xStack_18;
          *(xunknown4 *)(piVar35 + 0x10) = xStack_18._4_4_;
          uStack_5d = 2;
          if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
            uVar32 = 5;
            xVar22 = 5;
            goto code_r0x00011cdbd29c;
          }
          *(xunknown1 *)(piVar35 + 0x1b7) = 0;
          uVar32 = 5;
        }
        else {
          xStack_30 = CONCAT26(uVar30,CONCAT24(uVar15,CONCAT22(*(int2 *)(iVar12 + 0x279c),*(int2 *)(iVar12 + 0x279a)))
                              );
          func_0x00011cd8ddf0();
          piVar35 = piRam000000011cdbd4b0;
          *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = (xunknown4)xStack_30;
          *(xunknown4 *)(piVar35 + 0xc) = xStack_30._4_4_;
          *(xunknown4 *)(piVar35 + 0xe) = (xunknown4)xStack_18;
          *(xunknown4 *)(piVar35 + 0x10) = xStack_18._4_4_;
          uStack_5d = 2;
          if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
            uVar32 = 6;
            xVar22 = 4;
code_r0x00011cdbd29c:
            iVar39 = iRam000000011cdbd4c0;
            *(xunknown4 *)(iRam000000011cdbd4c0 + 0xdc) = xVar22;
            piVar35 = piRam000000011cdbd4b0;
            *(xunknown4 *)(iVar39 + 0xc0) = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
            *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
            xVar22 = *(xunknown4 *)(piVar35 + 0xe);
            xVar2 = *(xunknown4 *)(piVar35 + 0x10);
            *(xunknown4 *)(iVar39 + 200) = xVar22;
            *(xunknown4 *)(iVar39 + 0xcc) = xVar2;
            *(xunknown4 *)(iVar39 + 0xd0) = xVar22;
            *(xunknown4 *)(iVar39 + 0xd4) = xVar2;
            goto code_r0x00011cdbc808;
          }
          *(xunknown1 *)(piVar35 + 0x1b7) = 0;
          uVar32 = 6;
        }
        goto code_r0x00011cdbbf18;
      }
      if ((*(int2 *)(iRam000000011cdbd4d8 + 0x2e60) == 0) || (*(int2 *)(iRam000000011cdbd4d8 + 0x2e62) == 0)) {
        uStack_10 = (uint4)xStack_18;
        xStack_c = CONCAT22(xStack_18._6_2_ * 3,xStack_18._4_2_ * 3);
      }
      else {
        uStack_10 = *(uint4 *)(iRam000000011cdbd4d8 + 0x2e5c);
        xStack_c = CONCAT22(*(int2 *)(iRam000000011cdbd4d8 + 0x2e62),*(int2 *)(iRam000000011cdbd4d8 + 0x2e60));
        func_0x00011cd8ddf0(&uStack_10);
      }
      piVar35 = piRam000000011cdbd4b0;
      *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = (xunknown4)xStack_18;
      *(xunknown4 *)(piVar35 + 0xc) = xStack_18._4_4_;
      *(uint4 *)(piVar35 + 0xe) = uStack_10;
      *(uint4 *)(piVar35 + 0x10) = xStack_c;
      if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
code_r0x00011cdbcfdc:
        iVar39 = iRam000000011cdbd4c0;
        piVar35 = piRam000000011cdbd4b0;
        uStack_5d = 2;
        uVar32 = 7;
        *(xunknown4 *)(iRam000000011cdbd4c0 + 0xd0) = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
        *(xunknown4 *)(iVar39 + 0xdc) = 7;
        *(xunknown4 *)(iVar39 + 0xd4) = *(xunknown4 *)(piVar35 + 0xc);
        cVar13 = func_0x00011cdcbc30(*(xunknown4 *)(iRam000000011cdbd4d8 + 0x2ea0));
        if (cVar13 != '\0') {
          *(xunknown4 *)(iVar39 + 0xc0) = *(xunknown4 *)(piVar35 + 10);
          *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
          *(xunknown4 *)(iVar39 + 200) = *(xunknown4 *)(piVar35 + 0xe);
          *(xunknown4 *)(iVar39 + 0xcc) = *(xunknown4 *)(piVar35 + 0x10);
        }
        goto code_r0x00011cdbbf04;
      }
      uVar32 = 7;
    }
    else {
      cVar13 = func_0x00011cdcbcd0();
      piVar35 = piRam000000011cdbd4b0;
      if (cVar13 == '\0') {
        cVar13 = func_0x00011cdcbc30(*(xunknown4 *)(iVar12 + 0x2ea0));
        piVar35 = piRam000000011cdbd4b0;
        if (cVar13 == '\0') {
          xVar14 = func_0x00011cdcbc70(*(xunknown4 *)(iVar12 + 0x2ea0));
          xVar23 = xRam000000011cdbd4c8;
          func_0x00011d3c1460(xVar14,*(xunknown4 *)(iVar12 + 0x2ea0),xRam000000011cdbd4c8,0x336);
          piVar35 = piRam000000011cdbd4b0;
          piVar40 = piRam000000011cdbd4b0 + 0xe;
          *(xunknown8 *)piVar40 = *(xunknown8 *)(iVar12 + 0x2e2c);
          func_0x00011cd8ddf0(piVar40);
          piVar35[10] = piVar35[0xe];
          piVar35[0xb] = piVar35[0xf];
          piVar35[0xc] = (uint2)piVar35[0x10] / 3;
          piVar35[0xd] = (uint2)piVar35[0x11] / 3;
          cVar13 = func_0x00011cdcbcc0(*(xunknown4 *)(iVar12 + 0x2ea0));
          if (cVar13 == '\0') {
            cVar13 = func_0x00011cdcbcf0(*(xunknown4 *)(iVar12 + 0x2ea0));
            if (cVar13 == '\0') {
              func_0x00011d3c1440(*(int4 *)(iVar12 + 0x2ea0) == 3,xVar23,0x316);
              if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                *(xunknown4 *)(iVar39 + 0xe4) = 1;
                *(xunknown4 *)(iVar39 + 0xc0) = *(xunknown4 *)(piVar35 + 10);
                *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
                *(xunknown4 *)(iVar39 + 200) = *(xunknown4 *)(piVar35 + 0xe);
                *(xunknown4 *)(iVar39 + 0xcc) = *(xunknown4 *)(piVar35 + 0x10);
              }
              uVar32 = 0xc;
            }
            else {
              if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                *(xunknown4 *)(iVar39 + 0xe4) = 6;
                *(xunknown4 *)(iVar39 + 0xc0) = *(xunknown4 *)(piVar35 + 10);
                *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
                *(xunknown4 *)(iVar39 + 200) = *(xunknown4 *)(piVar35 + 0xe);
                *(xunknown4 *)(iVar39 + 0xcc) = *(xunknown4 *)(piVar35 + 0x10);
              }
              uVar32 = 0xd;
            }
          }
          else {
            if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
              *(xunknown4 *)(iVar39 + 0xe4) = 3;
              *(xunknown4 *)(iVar39 + 0xc0) = *(xunknown4 *)(piVar35 + 10);
              *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
              *(xunknown4 *)(iVar39 + 200) = *(xunknown4 *)(piVar35 + 0xe);
              *(xunknown4 *)(iVar39 + 0xcc) = *(xunknown4 *)(piVar35 + 0x10);
            }
            uVar32 = 10;
          }
        }
        else {
          *(xunknown8 *)(piRam000000011cdbd4b0 + 10) = *(xunknown8 *)(iVar12 + 0x2e2c);
          func_0x00011cd8ddf0();
          piVar40 = piRam000000011cdbd4b0;
          iVar16 = *(int2 *)(iVar12 + 0x2e60);
          if ((iVar16 == 0) || (iVar25 = *(int2 *)(iVar12 + 0x2e62), iVar25 == 0)) {
            piRam000000011cdbd4b0[0xe] = piRam000000011cdbd4b0[10];
            piVar40[0xf] = piVar40[0xb];
            piVar40[0x10] = piVar40[0xc] * 3;
            piVar40[0x11] = piVar40[0xd] * 3;
          }
          else {
            piVar35[0xe] = *(int2 *)(iVar12 + 0x2e5c);
            piVar35[0xf] = *(int2 *)(iVar12 + 0x2e5e);
            piVar35[0x10] = iVar16;
            piVar35[0x11] = iVar25;
            func_0x00011cd8ddf0(piVar35 + 0xe);
          }
          iVar28 = iRam000000011cdbd4d8;
          iVar39 = iRam000000011cdbd4c0;
          if ((*(uint2 *)(iRam000000011cdbd4c0 + 8) & 0xfff) == 4) {
            if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) goto code_r0x00011cdbcfdc;
            uVar32 = 7;
          }
          else {
            cVar13 = func_0x00011cdcbcb0(*(xunknown4 *)(iRam000000011cdbd4d8 + 0x2ea0));
            if (cVar13 == '\0') {
              cVar13 = func_0x00011cdcbd20(*(xunknown4 *)(iVar28 + 0x2ea0));
              if (cVar13 == '\0') {
                if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                  *(xunknown4 *)(iVar39 + 0xe4) = 2;
                  xVar22 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
                  xVar3 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
                  xVar2 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
                  xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
                  *(xunknown4 *)(iVar39 + 0xc0) = xVar22;
                  *(xunknown4 *)(iVar39 + 0xc4) = xVar3;
                  *(xunknown4 *)(iVar39 + 200) = xVar2;
                  *(xunknown4 *)(iVar39 + 0xcc) = xVar4;
                  *(xunknown4 *)(iVar39 + 0xd0) = xVar22;
                  *(xunknown4 *)(iVar39 + 0xd4) = xVar3;
                }
                uVar32 = 0xb;
              }
              else {
                if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                  *(xunknown4 *)(iVar39 + 0xe4) = 7;
                  xVar22 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
                  xVar3 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
                  xVar2 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
                  xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
                  *(xunknown4 *)(iVar39 + 0xc0) = xVar22;
                  *(xunknown4 *)(iVar39 + 0xc4) = xVar3;
                  *(xunknown4 *)(iVar39 + 200) = xVar2;
                  *(xunknown4 *)(iVar39 + 0xcc) = xVar4;
                  *(xunknown4 *)(iVar39 + 0xd0) = xVar22;
                  *(xunknown4 *)(iVar39 + 0xd4) = xVar3;
                }
                uVar32 = 0xe;
              }
            }
            else {
              if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                *(xunknown4 *)(iVar39 + 0xe4) = 4;
                xVar22 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
                xVar3 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
                xVar2 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
                xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
                *(xunknown4 *)(iVar39 + 0xc0) = xVar22;
                *(xunknown4 *)(iVar39 + 0xc4) = xVar3;
                *(xunknown4 *)(iVar39 + 200) = xVar2;
                *(xunknown4 *)(iVar39 + 0xcc) = xVar4;
                *(xunknown4 *)(iVar39 + 0xd0) = xVar22;
                *(xunknown4 *)(iVar39 + 0xd4) = xVar3;
              }
              uVar32 = 9;
            }
          }
        }
      }
      else {
        *(xunknown8 *)(piRam000000011cdbd4b0 + 10) = *(xunknown8 *)(iVar12 + 0x2e2c);
        func_0x00011cd8ddf0();
        piVar35[0xe] = piVar35[10];
        piVar35[0xf] = piVar35[0xb];
        if ((**(uint1 **)(iRam000000011cdbd4b8 + 0x810) >> 3 & 1) == 0) {
          uVar30 = (uint2)*(uint1 *)(iRam000000011cdbd4e0 + 0x5585);
          uVar15 = uVar30;
          if ((uint2)*(uint1 *)(iRam000000011cdbd4e0 + 0x5585) <= (uint2)(piVar35[0xc] * 3)) {
            uVar15 = piVar35[0xc] * 3;
          }
          piVar35[0x10] = uVar15;
          if (uVar30 <= (uint2)(piVar35[0xd] * 3)) {
            uVar30 = piVar35[0xd] * 3;
          }
          piVar35[0x11] = uVar30;
        }
        else {
          uVar24 = *(uint1 *)(iRam000000011cdbd4e0 + 0x5585);
          uVar15 = piVar35[0xc];
          if ((uint2)piVar35[0xc] < (uint2)uVar24) {
            uVar15 = (uint2)uVar24;
          }
          piVar35[0x10] = uVar15;
          uVar15 = piVar35[0xd];
          if ((uint2)piVar35[0xd] < (uint2)uVar24) {
            uVar15 = (uint2)uVar24;
          }
          piVar35[0x11] = uVar15;
        }
        iVar39 = iRam000000011cdbd4c0;
        if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
          *(xunknown4 *)(iRam000000011cdbd4c0 + 0xe4) = 5;
          xVar22 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
          xVar3 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
          xVar2 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
          xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
          *(xunknown4 *)(iVar39 + 0xc0) = xVar22;
          *(xunknown4 *)(iVar39 + 0xc4) = xVar3;
          *(xunknown4 *)(iVar39 + 200) = xVar2;
          *(xunknown4 *)(iVar39 + 0xcc) = xVar4;
          *(xunknown4 *)(iVar39 + 0xd0) = xVar22;
          *(xunknown4 *)(iVar39 + 0xd4) = xVar3;
        }
        uVar32 = 8;
      }
    }
code_r0x00011cdbc808:
    uStack_5d = 2;
    *(xunknown1 *)(piRam000000011cdbd4b0 + 0x1b7) = 0;
code_r0x00011cdbbf18:
    *(xunknown1 *)((int8)piRam000000011cdbd4b0 + 0x36f) = 0;
  }
  else if (uVar15 == 6) {
    if ((uint1)(*(char *)(iRam000000011cdbd4d8 + 0x2ecd) - 2U) < 2) {
      xVar22 = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2eb8);
      *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2eb4);
      *(xunknown4 *)(piVar35 + 0xc) = xVar22;
    }
    else {
      xVar22 = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2f00);
      *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2efc);
      *(xunknown4 *)(piVar35 + 0xc) = xVar22;
    }
    piVar35 = piRam000000011cdbd4b0;
    uStack_5d = 1;
    func_0x00011cd8ddf0(piRam000000011cdbd4b0 + 10);
    func_0x00011cdbb690(param_2,*(xunknown4 *)(piVar35 + 6),*(xunknown4 *)(piVar35 + 8),&uStack_5d);
    iVar39 = iRam000000011cdbd4c0;
    if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
      *(xunknown4 *)(iRam000000011cdbd4c0 + 0xc0) = *(xunknown4 *)(piVar35 + 10);
      *(xunknown4 *)(iVar39 + 0xc4) = *(xunknown4 *)(piVar35 + 0xc);
    }
    uVar32 = 0xf;
code_r0x00011cdbbf04:
    if ((uStack_5d != 0) && (*(xunknown1 *)(piRam000000011cdbd4b0 + 0x1b7) = 0, uStack_5d != 1))
    goto code_r0x00011cdbbf18;
  }
  else {
code_r0x00011cdbbfa8:
    uVar32 = 0xff;
  }
code_r0x00011cdbbfb0:
  piVar35 = piRam000000011cdbd4b0;
  func_0x00011cdbb7d0(param_2,piRam000000011cdbd4b0 + 2,&xStack_18);
  iStack_38 = *piVar35;
  iStack_36 = piVar35[1];
  xStack_30 = CONCAT44(xStack_30._4_4_,*(xunknown4 *)piVar35);
  xStack_40 = xStack_18;
  if (uVar32 != 4) goto code_r0x00011cdbbfec;
  func_0x00011ca3625c(piVar35 + 0x2e,0,0x30b);
  iVar39 = iRam000000011cdbd4d0;
  uVar15 = *(uint2 *)(iRam000000011cdbd4d0 + 700);
  uVar30 = 4;
  if (uVar15 == 4) {
    iVar16 = 3;
    iVar25 = 9;
  }
  else if (uVar15 < 5) {
    if (uVar15 == 1) {
      uVar30 = 3;
      iVar16 = 1;
      iVar25 = 5;
    }
    else if (uVar15 == 0) {
      uVar30 = 2;
      iVar16 = 1;
      iVar25 = 3;
    }
    else {
      uVar30 = uVar15;
      if (uVar15 == 2) {
        iVar16 = 3;
        iVar25 = 5;
      }
      else {
        if (uVar15 != 3) goto code_r0x00011cdbd060;
        iVar25 = 7;
        iVar16 = 3;
      }
    }
  }
  else if (uVar15 == 6) {
    uVar30 = 2;
    iVar16 = 3;
    iVar25 = 7;
  }
  else if (uVar15 < 6) {
    iVar16 = 5;
    iVar25 = 0xb;
  }
  else if (uVar15 == 7) {
    uVar30 = 2;
    iVar16 = 3;
    iVar25 = 9;
  }
  else {
    if (uVar15 != 8) {
code_r0x00011cdbd060:
      func_0x00011d3c1460(0,uVar15,xRam000000011cdbd4c8,0x414);
      goto code_r0x00011cdbbfec;
    }
    uVar30 = 1;
    iVar16 = 3;
    iVar25 = 3;
  }
  uVar15 = 0;
  do {
    func_0x00011cdbb1f0(*(xunknown2 *)(iVar39 + 0x282),iVar25,iVar16,param_2,&xStack_48);
    func_0x00011cdbbb90(&xStack_40,&xStack_48,&uStack_4c,0);
    pxVar29 = (xunknown1 *)((int8)piRam000000011cdbd4b0 + (uint8)uStack_4c + (uint8)uStack_4b * 0x29 + 0x5c);
    if (uStack_49 != 0) {
      pxVar1 = pxVar29 + (uint8)(uStack_49 - 1) * 0x29 + 0x29;
      do {
        pxVar19 = pxVar29;
        if (uStack_4a != 0) {
          do {
            pxVar18 = pxVar19 + 1;
            *pxVar19 = 1;
            pxVar19 = pxVar18;
          } while (pxVar29 + (uint8)(uStack_4a - 1) + 1 != pxVar18);
        }
        pxVar29 = pxVar29 + 0x29;
      } while (pxVar29 != pxVar1);
    }
    uVar15 = uVar15 + 1 & 0xff;
    iVar25 = iVar25 + -2;
    iVar16 = iVar16 + 2;
  } while (uVar15 < uVar30);
code_r0x00011cdbbfec:
  piVar35 = piRam000000011cdbd4b0;
  *(uint1 *)(piRam000000011cdbd4b0 + 0x22) = uStack_5d;
  if (uStack_5d != 0) {
    iVar39 = 1;
    bVar10 = false;
    puVar38 = (uint2 *)(piVar35 + 0x12);
    piVar35 = piVar35 + 0x27;
    do {
      uStack_10 = *(uint4 *)(puVar38 + -8);
      xStack_c = *(uint4 *)(puVar38 + -6);
      func_0x00011cdbb530(&xStack_18);
      xStack_30 = CONCAT44(xStack_8,(xunknown4)xStack_30);
      xStack_28 = xStack_4;
      func_0x00011cdbba00(&xStack_30);
      *(xunknown4 *)puVar38 = xStack_24;
      *(xunknown4 *)(puVar38 + 2) = xStack_20;
      xStack_5c = 0;
      if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
        func_0x00011cdb1790(puVar38,&xStack_58);
        if ((*(char *)(iRam000000011cdbd4d8 + 0xcf0) == '\0') &&
           ((*(char *)(iRam000000011cdbd4d0 + 0x10a) == '\0' &&
            (pcVar36 = (char *)0x0, *(char *)(iRam000000011cdbd4d8 + 0x1810) != '\r')))) goto code_r0x00011cdbc4ac;
      }
      else {
        uStack_54 = param_1[0x7af1];
        uStack_53 = param_1[0x7af2];
        uStack_52 = param_1[0x7af3];
        uStack_51 = param_1[0x7af4];
        func_0x00011cdb1790(puVar38,&xStack_58);
        if (1 < uVar32) goto code_r0x00011cdbc0cc;
        uVar37 = (int4)((uint4)*puVar38 + (uint4)puVar38[2] + 1) >> 1;
        if ((uVar37 < *(uint2 *)(iRam000000011cdbd4f0 + 4)) ||
           ((int4)(10000 - (uint4)*(uint2 *)(iRam000000011cdbd4f0 + 4)) < (int4)uVar37)) {
code_r0x00011cdbc69c:
          Var9 = (unkuint3)xStack_58;
          xStack_58 = (uint4)(Var9 & 0xffff);
        }
        else {
          uVar37 = (int4)((uint4)puVar38[1] + (uint4)puVar38[3] + 1) >> 1;
          if ((uVar37 < *(uint2 *)(iRam000000011cdbd4f0 + 6)) ||
             ((int4)(10000 - (uint4)*(uint2 *)(iRam000000011cdbd4f0 + 6)) < (int4)uVar37)) goto code_r0x00011cdbc69c;
          uVar37 = xStack_58 >> 0x10 & 0xff;
          if ((uVar37 != 0) && (xStack_58 >> 0x18 != 0)) {
            iVar26 = uVar37 + (xStack_58 & 0xff) * 2;
            iVar34 = iVar26 + -0x29;
            iVar21 = (xStack_58 >> 0x18) + (xStack_58 >> 8 & 0xff) * 2;
            iVar7 = iVar21 + -0x13;
            if (0 < iVar34) {
              iVar34 = iVar26 + -0x28;
            }
            if (0 < iVar7) {
              iVar7 = iVar21 + -0x12;
            }
            iVar26 = (iVar34 >> 1) + 0x14;
            if ((((iVar26 < (int4)(uint4)uStack_54) || ((int4)((uint4)uStack_52 + (uint4)uStack_54 + -1) < iVar26)) ||
                (iVar26 = (iVar7 >> 1) + 9, iVar26 < (int4)(uint4)uStack_53)) ||
               ((int4)((uint4)uStack_51 + (uint4)uStack_53 + -1) < iVar26)) goto code_r0x00011cdbc69c;
          }
        }
code_r0x00011cdbc0cc:
        if (((*(char *)(iRam000000011cdbd4d8 + 0xcf0) == '\0') && (*(char *)(iRam000000011cdbd4d0 + 0x10a) == '\0'))
           && (pcVar36 = param_1 + 0x7aec, *(char *)(iRam000000011cdbd4d8 + 0x1810) != '\r')) {
code_r0x00011cdbc4ac:
          if (uVar32 - 2 < 3) {
            uStack_4c = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f7);
            uStack_4b = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f8);
            uStack_4a = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f5);
            uStack_49 = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f6);
            func_0x00011cdbb840(&uStack_4c,&xStack_58);
            pcVar36 = extraout_x11;
          }
          if (pcVar36 == (char *)0x0) goto code_r0x00011cdbc0f8;
        }
        func_0x00011cdbb840(&uStack_54,&xStack_58);
      }
code_r0x00011cdbc0f8:
      piVar40 = piRam000000011cdbd4b0;
      if (*(char *)((int8)piRam000000011cdbd4b0 + iVar39 + 0x36d) == '\0') {
        if ((((uint4)*(uint1 *)(piVar35 + -0xd) == (xStack_58 & 0xff)) &&
            (*(char *)((int8)piVar35 + -0x19) == xStack_58._1_1_)) && ((char)piVar35[-0xc] == xStack_58._2_1_)) {
          if (*(char *)((int8)piVar35 + -0x17) != xStack_58._3_1_) {
            bVar10 = true;
          }
        }
        else {
          bVar10 = true;
        }
        *(uint4 *)(piVar35 + -0xd) = xStack_58;
      }
      *(xunknown1 *)((int8)piVar35 + -9) = (xunknown1)xStack_58;
      *(uint1 *)(piVar35 + -4) = xStack_58._1_1_;
      *(uint1 *)((int8)piVar35 + -7) = xStack_58._2_1_;
      *(uint1 *)(piVar35 + -3) = xStack_58._3_1_;
      xStack_48 = (xunknown2)((uint4)*puVar38 + (uint4)puVar38[2] + 1 >> 1);
      xStack_46 = (xunknown2)((uint4)puVar38[1] + (uint4)puVar38[3] + 1 >> 1);
      xStack_44 = xStack_48;
      xStack_42 = xStack_46;
      func_0x00011cdb1790(&xStack_48,&uStack_50);
      uVar37 = xStack_58 >> 0x10 & 0xff;
      if (uVar37 == 0) {
        uVar31 = xStack_58 & 0xff;
      }
      else {
        uVar31 = xStack_58 & 0xff;
        if ((xStack_58 & 0xff) < (uint4)uStack_50) {
          uVar31 = ((xStack_58 & 0xff) + uVar37) - 1;
          if ((int4)(uint4)uStack_50 < (int4)uVar31) {
            uVar31 = (uint4)uStack_50;
          }
          uVar31 = uVar31 & 0xff;
        }
      }
      uVar37 = (uint4)xStack_58._1_1_;
      if ((xStack_58 >> 0x18 != 0) && (xStack_58._1_1_ < uStack_4f)) {
        uVar37 = ((uint4)xStack_58._1_1_ + (xStack_58 >> 0x18)) - 1;
        if ((int4)(uint4)uStack_4f < (int4)uVar37) {
          uVar37 = (uint4)uStack_4f;
        }
        uVar37 = uVar37 & 0xff;
      }
      iVar16 = (int2)uVar31 + (int2)uVar37 * 0x29;
      uStack_50 = (uint1)uVar31;
      uStack_4f = (uint1)uVar37;
      func_0x00011d3c1460(uVar31 < 0x2a,uVar31,xRam000000011cdbd4f8,0xc3);
      func_0x00011d3c1460(uVar37 < 0x14,uVar37,xRam000000011cdbd4f8,0xc4);
      *(uint1 *)((int8)piVar35 + -0x11) = (uint1)uVar37;
      piVar35[-8] = iVar16;
      piVar35[1] = iVar16;
      *(uint1 *)(piVar35 + -9) = (uint1)uVar31;
      *piVar35 = piVar35[-9];
      uVar37 = (uint4)xStack_58._2_1_;
      if (xStack_58._2_1_ < 0xe) {
        bVar8 = false;
        if (7 < xStack_58._3_1_) goto code_r0x00011cdbc274;
      }
      else {
code_r0x00011cdbc274:
        bVar8 = false;
        if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
          if (*(char *)((int8)piVar40 + iVar39 + 0x36d) == '\0') {
            if (*(int4 *)(param_6 + 4) == -0x800000) {
              if (param_1 == (char *)0x0) goto code_r0x00011cdbc81c;
              func_0x00011cdb8b20(param_1,param_4,param_5,&xStack_58,piVar35 + -9,piRam000000011cdbd4b0 + 0x2e,uVar32,
                                  &xStack_5c);
              uVar37 = xStack_58 >> 0x10 & 0xff;
            }
            else {
              xStack_5c = *(uint4 *)(param_6 + 0x12);
            }
            if (0x30a < xStack_5c._2_2_) goto code_r0x00011cdbc81c;
          }
          else {
code_r0x00011cdbc81c:
            xStack_5c = *(uint4 *)(piVar35 + -9);
          }
          *piVar35 = (int2)xStack_5c;
          piVar35[1] = xStack_5c._2_2_;
          if (0xd < uVar37) {
            iVar26 = (xStack_5c & 0xff) - 6;
            xVar14 = (xunknown1)xStack_58;
            if ((int4)(xStack_58 & 0xff) < iVar26) {
              iVar21 = uVar37 + (xStack_58 & 0xff) + -0xd;
              if (iVar26 < iVar21) {
                iVar21 = iVar26;
              }
              xVar14 = (xunknown1)iVar21;
            }
            *(xunknown1 *)((int8)piVar35 + -9) = xVar14;
            *(xunknown1 *)((int8)piVar35 + -7) = 0xd;
          }
          bVar8 = true;
          if (7 < xStack_58._3_1_) {
            iVar26 = (xStack_5c >> 8 & 0xff) - 3;
            uVar24 = xStack_58._1_1_;
            if ((int4)(uint4)xStack_58._1_1_ < iVar26) {
              iVar21 = (uint4)xStack_58._3_1_ + (uint4)xStack_58._1_1_ + -7;
              if (iVar26 < iVar21) {
                iVar21 = iVar26;
              }
              uVar24 = (uint1)iVar21;
            }
            *(uint1 *)(piVar35 + -4) = uVar24;
            *(xunknown1 *)(piVar35 + -3) = 7;
            bVar8 = true;
          }
        }
      }
      uVar20 = xStack_c >> 1 & 0x7fff;
      uVar31 = ((uStack_10 & 0xffff) + uVar20) * 0xc;
      iVar21 = (int4)(((uStack_10 >> 0x10) - (xStack_c >> 0x11)) * 0xc) / 0xf0;
      uVar37 = ((uStack_10 >> 0x10) + (xStack_c >> 0x11)) * 0xc;
      iVar26 = (int4)(((uStack_10 & 0xffff) - uVar20) * 0xc) / 0x140;
      if (0xb < iVar26) {
        iVar26 = 0xb;
      }
      if (iVar26 < 0) {
        iVar26 = 0;
      }
      uVar20 = 0;
      if ((uVar31 / 0x140 != 0) && (uVar20 = uVar31 / 0x140, 0xb < uVar20)) {
        uVar20 = 0xb;
      }
      if (0xb < iVar21) {
        iVar21 = 0xb;
      }
      if (iVar21 < 0) {
        iVar21 = 0;
      }
      iVar34 = 1;
      if (uVar37 / 0xf0 != 0) {
        uVar37 = uVar37 / 0xf0;
        if (0xb < uVar37) {
          uVar37 = 0xb;
        }
        iVar34 = uVar37 + 1;
      }
      if (iVar21 < iVar34) {
        uVar37 = 0;
        uVar31 = 0;
        iVar21 = iVar26 + iVar21 * 0xc;
        do {
          if (iVar26 < (int4)(uVar20 + 1)) {
            iVar28 = *(int8 *)(*(int8 *)(iRam000000011cdbd4d8 + 0x3070) + 0x58);
            piVar33 = (int4 *)(iVar28 + (int8)iVar21 * 4);
            do {
              piVar17 = piVar33 + 1;
              uVar37 = uVar37 + *piVar33;
              piVar33 = piVar17;
            } while ((int4 *)(iVar28 + 4 + ((uint8)(uVar20 - iVar26) + (int8)iVar21) * 4) != piVar17);
            uVar31 = (1 - iVar26) + uVar31 + uVar20;
          }
          iVar21 = iVar21 + 0xc;
        } while (iVar21 != iVar26 + iVar34 * 0xc);
        if (uVar31 == 0) goto code_r0x00011cdbc4cc;
        uVar20 = 0;
        if (uVar31 != 0) {
          uVar20 = uVar37 / uVar31;
        }
        iVar16 = (int2)(uVar20 >> 4);
      }
      else {
code_r0x00011cdbc4cc:
        iVar16 = 0;
      }
      piRam000000011cdbd4b0[iVar39 + 0x1b4] = iVar16;
      piVar11 = piRam000000011cdbd4b0;
      uVar37 = (uint4)uStack_5d;
      if ((((bVar8) && (*(char *)((int8)piVar40 + iVar39 + 0x36d) == '\0')) && (uStack_5d < 2)) &&
         ((uVar32 == 0 || (uVar32 - 2 < 3)))) {
        uVar31 = (uint4)uStack_5d;
        iVar28 = (int8)(int4)uVar31 + 2;
        piRam000000011cdbd4b0[iVar28 * 4 + 2] = puVar38[-8];
        piVar11[iVar28 * 4 + 3] = puVar38[-7];
        piVar11[iVar28 * 4 + 4] = puVar38[-6] / 3;
        piVar11[iVar28 * 4 + 5] = puVar38[-5] / 3;
        *(xunknown1 *)((int8)piVar11 + (int8)(int4)uVar31 + 0x36e) = 1;
        uVar37 = uVar31 + 1 & 0xff;
        uStack_5d = (uint1)(uVar31 + 1);
      }
      piVar40 = piRam000000011cdbd4b0;
      puVar38 = puVar38 + 4;
      piVar35 = piVar35 + 2;
      uVar31 = (uint4)iVar39;
      iVar39 = iVar39 + 1;
    } while (uVar31 < uVar37);
    *(char *)(piRam000000011cdbd4b0 + 0x2b) = (char)uVar37;
    *(char *)(piVar40 + 0x1b4) = (char)uVar37;
    if (bVar10) {
      func_0x00011cdb4100();
    }
  }
  if (uVar5 != uVar32) {
    func_0x00011cdb7d70();
  }
  *(uint4 *)(piRam000000011cdbd4b0 + 0x2c) = uVar32;
  return;
}
