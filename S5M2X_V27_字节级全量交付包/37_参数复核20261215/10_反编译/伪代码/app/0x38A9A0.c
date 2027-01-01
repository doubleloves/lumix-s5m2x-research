
void F_38A9A0(uint4 param_1,int8 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  xunknown1 *pxVar3;
  xunknown4 xVar4;
  xunknown4 xVar5;
  xunknown4 xVar6;
  uint4 uVar7;
  uint1 uVar8;
  int4 iVar9;
  bool bVar10;
  unkuint3 Var11;
  bool bVar12;
  int2 *piVar13;
  int8 iVar14;
  int8 iVar15;
  char cVar16;
  xunknown1 xVar17;
  uint2 uVar18;
  int2 iVar19;
  int4 *piVar20;
  xunknown1 *pxVar22;
  xunknown1 *pxVar21;
  char *pcVar23;
  uint4 uVar24;
  int4 iVar25;
  xunknown4 xVar26;
  xunknown8 xVar27;
  uint1 uVar28;
  int2 iVar29;
  int4 iVar30;
  xunknown8 xVar31;
  int8 iVar32;
  xunknown1 *pxVar33;
  uint2 uVar34;
  uint4 uVar35;
  uint4 uVar36;
  int4 *piVar37;
  int4 iVar38;
  int2 *piVar39;
  char *pcVar40;
  char *extraout_x11;
  uint4 uVar41;
  uint2 *puVar42;
  int8 iVar43;
  int2 *piVar44;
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
  
  iVar15 = iRam000000011cdc09c0;
  piVar39 = piRam000000011cdbd4b0;
  iVar1 = iRam000000011cdc09c0 + 0xa8;
  iVar2 = iRam000000011cdc09c0 + 0x84;
  pcVar23 = *(char **)(iRam000000011cdc09c0 + 0xc0);
  param_1 = param_1 & 0xff;
  uStack_5d = 0;
  uVar7 = *(uint4 *)(piRam000000011cdbd4b0 + 0x2c);
  piVar37 = (int4 *)param_2[1];
  iVar19 = (int2)*(xunknown4 *)*param_2 + (int2)(((xunknown4 *)*param_2)[2] - 1 >> 1);
  *piRam000000011cdbd4b0 = iVar19;
  iVar29 = (int2)*(xunknown4 *)(*param_2 + 4) + (int2)(*(int4 *)(*param_2 + 0xc) - 1U >> 1);
  piVar39[1] = iVar29;
  iVar30 = *piVar37;
  *(int4 *)(piVar39 + 2) = iVar30;
  *(int4 *)(piVar39 + 4) = piVar37[1];
  iVar25 = piVar37[2];
  *(int4 *)(piVar39 + 6) = iVar25;
  *(int4 *)(piVar39 + 8) = piVar37[3];
  uVar18 = *(uint2 *)(param_2 + 2);
  uVar34 = *(uint2 *)((int8)param_2 + 0x12);
  *(uint4 *)(piVar39 + 2) = iVar30 * (uint4)uVar18;
  *(uint4 *)(piVar39 + 4) = *(int4 *)(piVar39 + 4) * (uint4)uVar34;
  iVar25 = (uint4)uVar18 * iVar25;
  iVar38 = (uint4)uVar34 * *(int4 *)(piVar39 + 8);
  *(int4 *)(piVar39 + 6) = iVar25;
  *(int4 *)(piVar39 + 8) = iVar38;
  *piVar39 = iVar19 * (int2)param_2[2];
  piVar39[1] = iVar29 * *(int2 *)((int8)param_2 + 0x12);
  iVar43 = iRam000000011cdbd4c0;
  iVar30 = *(int4 *)(iRam000000011cdbd4b8 + 0x6f0);
  if (iVar30 == 2) {
    *(xunknown4 *)(iRam000000011cdbd4c0 + 0xdc) = 0;
    *(xunknown4 *)(iVar43 + 0xe4) = 0;
  }
  iVar14 = iRam000000011cdbd4d8;
  iVar32 = iRam000000011cdbd4d0;
  iVar43 = iRam000000011cdbd4c0;
  piVar39 = piRam000000011cdbd4b0;
  uVar18 = *(uint2 *)(iRam000000011cdbd4c0 + 8) & 0xfff;
  if (uVar18 < 6) {
    if (uVar18 < 4) {
      if ((*(uint2 *)(iRam000000011cdbd4c0 + 8) & 0xfff) != 0) {
        if (uVar18 != 1) goto code_r0x00011cdbbfa8;
        if (*(char *)(iRam000000011cdbd4d0 + 0xb0) == '\x12') {
          if (*(char *)(iRam000000011cdbd4d0 + 0x2b7) == '\x01') {
            iVar29 = *(int2 *)(iRam000000011cdbd4d0 + 0x2b8) + 1;
            iVar19 = 0x15;
          }
          else {
            iVar19 = *(int2 *)(iRam000000011cdbd4d0 + 0x2ba) + 1;
            iVar29 = 0xf;
          }
          func_0x00011cdbb1f0(*(xunknown2 *)(iRam000000011cdbd4d0 + 0x282),iVar19,iVar29,param_1,
                              piRam000000011cdbd4b0 + 10);
          uVar36 = 3;
        }
        else if (*(char *)(iRam000000011cdbd4d0 + 0xb0) == '\x14') {
          uVar18 = *(uint2 *)(iRam000000011cdbd4d0 + 700);
          if (uVar18 == 4) {
            xVar31 = 9;
            xVar27 = 9;
          }
          else if (uVar18 < 5) {
            if (uVar18 < 3) {
              if (uVar18 == 0) {
code_r0x00011cdbbe44:
                xVar31 = 3;
                xVar27 = 3;
              }
              else {
                xVar31 = 5;
                xVar27 = 5;
              }
            }
            else {
              xVar31 = 7;
              xVar27 = 7;
            }
          }
          else if (uVar18 == 6) {
            xVar31 = 5;
            xVar27 = 7;
          }
          else if (uVar18 < 6) {
            xVar31 = 0xb;
            xVar27 = 0xb;
          }
          else if (uVar18 == 7) {
            xVar31 = 5;
            xVar27 = 9;
          }
          else {
            if (uVar18 == 8) goto code_r0x00011cdbbe44;
            func_0x00011d3c1460(0,uVar18,xRam000000011cdbd4c8,0x11d);
            xVar31 = 5;
            xVar27 = 5;
          }
          func_0x00011cdbb1f0(*(xunknown2 *)(iRam000000011cdbd4d0 + 0x282),xVar27,xVar31,param_1,
                              piRam000000011cdbd4b0 + 10);
          uVar36 = 4;
        }
        else {
          *(xunknown8 *)(piRam000000011cdbd4b0 + 10) = xRam000000011cdbd4e8;
          if (param_1 == 0xa4) {
            piVar39[0xc] = 0xf0;
          }
          else {
            piVar39[0xd] = (int2)((uint8)(param_1 * 0xf0 + 0x12) / 0x24);
          }
          uVar36 = 2;
        }
        uStack_5d = 1;
        *(xunknown1 *)(piRam000000011cdbd4b0 + 0x1b7) = 0;
        goto code_r0x00011cdbbfb0;
      }
      if (*(int4 *)(iRam000000011cdbd4c0 + 0xe8) != 0) {
        func_0x00011d3c1440(0,xRam000000011cdbd4c8,0x1c6);
        uStack_5d = 0;
code_r0x00011cdbc900:
        piVar39 = piRam000000011cdbd4b0;
        func_0x00011cdbb7d0(param_1,piRam000000011cdbd4b0 + 2,&xStack_18);
        iStack_38 = *piVar39;
        iStack_36 = piVar39[1];
        xStack_30 = CONCAT44(xStack_30._4_4_,*(xunknown4 *)piVar39);
        uVar36 = 0xff;
        xStack_40 = xStack_18;
        goto code_r0x00011cdbbfec;
      }
      cVar16 = *(char *)(iRam000000011cdbd4d0 + 0xb0);
      if ((*(char *)(iRam000000011cdbd4d0 + 0x115) == '\x01') || (cVar16 != '\t')) {
        piRam000000011cdbd4b0[10] = *(int2 *)(iRam000000011cdbd4d8 + 0x9a2);
        piVar39[0xb] = *(int2 *)(iVar14 + 0x9a4);
        piVar39 = piRam000000011cdbd4b0;
        uVar18 = (uint2)*(uint1 *)(iVar32 + 0x2d9);
        uVar34 = uVar18;
        if (*(uint1 *)(iVar32 + 0x2d9) != 1) {
          uVar18 = *(uint2 *)(iVar14 + 0x9a6);
          uVar34 = *(uint2 *)(iVar14 + 0x9a8);
        }
        piRam000000011cdbd4b0[0xd] = uVar34;
        piVar39[0xc] = uVar18;
        uStack_5d = 1;
      }
      else {
        piRam000000011cdbd4b0[10] = *(int2 *)(iRam000000011cdbd4d0 + 0xf4);
        piVar39[0xb] = *(int2 *)(iVar32 + 0xf6);
        piVar39[0xc] = *(int2 *)(iVar32 + 0xec);
        piVar39[0xd] = *(int2 *)(iVar32 + 0xee);
        uStack_5d = 1;
        func_0x00011cdbb690(param_1,iVar25,iVar38);
        if (uStack_5d == 0) goto code_r0x00011cdbc900;
        cVar16 = *(char *)(iVar32 + 0xb0);
        iVar30 = *(int4 *)(iRam000000011cdbd4b8 + 0x6f0);
      }
      iVar43 = iRam000000011cdbd4c0;
      piVar39 = piRam000000011cdbd4b0;
      if (cVar16 == '\x11') {
        uVar41 = (*(uint2 *)(iRam000000011cdbd4e0 + 0x558e) + 0x80) * 2 & 0xfffe;
        piRam000000011cdbd4b0[0xe] = piRam000000011cdbd4b0[10];
        piVar39[0xf] = piVar39[0xb];
        uVar36 = (uint2)piVar39[0xc] * uVar41 >> 8;
        if (0xffff < uVar36) {
          uVar36 = 0xffff;
        }
        piVar39[0x10] = (int2)uVar36;
        uVar36 = (uint2)piVar39[0xd] * uVar41 >> 8;
        if (0xffff < uVar36) {
          uVar36 = 0xffff;
        }
        piVar39[0x11] = (int2)uVar36;
        iVar43 = iRam000000011cdbd4c0;
        uStack_5d = uStack_5d + 1;
        if (iVar30 == 2) {
          *(xunknown4 *)(iRam000000011cdbd4c0 + 0xc0) = *(xunknown4 *)(piVar39 + 10);
          *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
          xVar26 = *(xunknown4 *)(piVar39 + 0x10);
          *(xunknown4 *)(iVar43 + 200) = *(xunknown4 *)(piVar39 + 0xe);
          *(xunknown4 *)(iVar43 + 0xcc) = xVar26;
        }
        uVar36 = 1;
      }
      else {
        if (iVar30 == 2) {
          xVar26 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
          *(xunknown4 *)(iRam000000011cdbd4c0 + 0xc0) = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
          *(xunknown4 *)(iVar43 + 0xc4) = xVar26;
        }
        uVar36 = 0;
      }
      goto code_r0x00011cdbbf04;
    }
    if (*(int4 *)(iRam000000011cdbd4d8 + 0x2ea0) == 1) {
      xStack_18 = *(xunknown8 *)(iRam000000011cdbd4d8 + 0x2e2c);
      func_0x00011cd8ddf0(&xStack_18);
      if ((((*(int2 *)(iVar14 + 0x279a) != -1) && (*(int2 *)(iVar14 + 0x279c) != -1)) &&
          (*(int2 *)(iVar14 + 0x279e) != -1)) &&
         ((*(int2 *)(iVar14 + 0x27a0) != -1 && (*(char *)(iVar43 + 0xf5) == '\0')))) {
        uVar28 = *(uint1 *)(iRam000000011cdbd4d0 + 0x1ac);
        if ((uVar28 == 0xff) &&
           ((*(int2 *)(iVar43 + 8) != 0x2004 || (uVar28 = *(uint1 *)(iRam000000011cdbd4d0 + 0x1ad), uVar28 == 0xff))))
        {
          iVar30 = (int4)*(int2 *)(iRam000000011cdbd4d8 + 0x2798);
          if (iVar30 == 0) {
            uVar28 = *(uint1 *)(iRam000000011cdbd4d8 + 0x1109);
            if (1 < uVar28) {
              uVar28 = 0;
            }
          }
          else if ((iVar30 < 0) || (uVar28 = 1, 2 < iVar30 - 3U)) {
            uVar28 = 0;
          }
        }
        uVar8 = *(uint1 *)(iRam000000011cdbd4e0 + 0x5597);
        uVar41 = (uint4)xStack_18._4_2_ * (uint4)*(uint1 *)(iRam000000011cdbd4e0 + 0x5596);
        uVar36 = uVar41 >> 8;
        uVar18 = (uint2)(uVar41 >> 8);
        if (uVar36 < uVar8 || uVar36 == uVar8) {
          uVar18 = (uint2)uVar8;
        }
        uVar36 = (uint4)xStack_18._6_2_ * (uint4)*(uint1 *)(iRam000000011cdbd4e0 + 0x5596);
        uVar34 = (uint2)(uVar36 >> 8);
        if (uVar36 >> 8 <= (uint4)uVar8) {
          uVar34 = (uint2)uVar8;
        }
        if (uVar28 == 0) {
          xStack_30 = CONCAT26(uVar34,CONCAT24(uVar18,CONCAT22(*(int2 *)(iVar14 + 0x27a0),*(int2 *)(iVar14 + 0x279e)))
                              );
          func_0x00011cd8ddf0();
          piVar39 = piRam000000011cdbd4b0;
          *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = (xunknown4)xStack_30;
          *(xunknown4 *)(piVar39 + 0xc) = xStack_30._4_4_;
          *(xunknown4 *)(piVar39 + 0xe) = (xunknown4)xStack_18;
          *(xunknown4 *)(piVar39 + 0x10) = xStack_18._4_4_;
          uStack_5d = 2;
          if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
            uVar36 = 5;
            xVar26 = 5;
            goto code_r0x00011cdbd29c;
          }
          *(xunknown1 *)(piVar39 + 0x1b7) = 0;
          uVar36 = 5;
        }
        else {
          xStack_30 = CONCAT26(uVar34,CONCAT24(uVar18,CONCAT22(*(int2 *)(iVar14 + 0x279c),*(int2 *)(iVar14 + 0x279a)))
                              );
          func_0x00011cd8ddf0();
          piVar39 = piRam000000011cdbd4b0;
          *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = (xunknown4)xStack_30;
          *(xunknown4 *)(piVar39 + 0xc) = xStack_30._4_4_;
          *(xunknown4 *)(piVar39 + 0xe) = (xunknown4)xStack_18;
          *(xunknown4 *)(piVar39 + 0x10) = xStack_18._4_4_;
          uStack_5d = 2;
          if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
            uVar36 = 6;
            xVar26 = 4;
code_r0x00011cdbd29c:
            iVar43 = iRam000000011cdbd4c0;
            *(xunknown4 *)(iRam000000011cdbd4c0 + 0xdc) = xVar26;
            piVar39 = piRam000000011cdbd4b0;
            *(xunknown4 *)(iVar43 + 0xc0) = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
            *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
            xVar26 = *(xunknown4 *)(piVar39 + 0xe);
            xVar4 = *(xunknown4 *)(piVar39 + 0x10);
            *(xunknown4 *)(iVar43 + 200) = xVar26;
            *(xunknown4 *)(iVar43 + 0xcc) = xVar4;
            *(xunknown4 *)(iVar43 + 0xd0) = xVar26;
            *(xunknown4 *)(iVar43 + 0xd4) = xVar4;
            goto code_r0x00011cdbc808;
          }
          *(xunknown1 *)(piVar39 + 0x1b7) = 0;
          uVar36 = 6;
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
      piVar39 = piRam000000011cdbd4b0;
      *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = (xunknown4)xStack_18;
      *(xunknown4 *)(piVar39 + 0xc) = xStack_18._4_4_;
      *(uint4 *)(piVar39 + 0xe) = uStack_10;
      *(uint4 *)(piVar39 + 0x10) = xStack_c;
      if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
code_r0x00011cdbcfdc:
        iVar43 = iRam000000011cdbd4c0;
        piVar39 = piRam000000011cdbd4b0;
        uStack_5d = 2;
        uVar36 = 7;
        *(xunknown4 *)(iRam000000011cdbd4c0 + 0xd0) = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
        *(xunknown4 *)(iVar43 + 0xdc) = 7;
        *(xunknown4 *)(iVar43 + 0xd4) = *(xunknown4 *)(piVar39 + 0xc);
        cVar16 = func_0x00011cdcbc30(*(xunknown4 *)(iRam000000011cdbd4d8 + 0x2ea0));
        if (cVar16 != '\0') {
          *(xunknown4 *)(iVar43 + 0xc0) = *(xunknown4 *)(piVar39 + 10);
          *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
          *(xunknown4 *)(iVar43 + 200) = *(xunknown4 *)(piVar39 + 0xe);
          *(xunknown4 *)(iVar43 + 0xcc) = *(xunknown4 *)(piVar39 + 0x10);
        }
        goto code_r0x00011cdbbf04;
      }
      uVar36 = 7;
    }
    else {
      cVar16 = func_0x00011cdcbcd0();
      piVar39 = piRam000000011cdbd4b0;
      if (cVar16 == '\0') {
        cVar16 = func_0x00011cdcbc30(*(xunknown4 *)(iVar14 + 0x2ea0));
        piVar39 = piRam000000011cdbd4b0;
        if (cVar16 == '\0') {
          xVar17 = func_0x00011cdcbc70(*(xunknown4 *)(iVar14 + 0x2ea0));
          xVar27 = xRam000000011cdbd4c8;
          func_0x00011d3c1460(xVar17,*(xunknown4 *)(iVar14 + 0x2ea0),xRam000000011cdbd4c8,0x336);
          piVar39 = piRam000000011cdbd4b0;
          piVar44 = piRam000000011cdbd4b0 + 0xe;
          *(xunknown8 *)piVar44 = *(xunknown8 *)(iVar14 + 0x2e2c);
          func_0x00011cd8ddf0(piVar44);
          piVar39[10] = piVar39[0xe];
          piVar39[0xb] = piVar39[0xf];
          piVar39[0xc] = (uint2)piVar39[0x10] / 3;
          piVar39[0xd] = (uint2)piVar39[0x11] / 3;
          cVar16 = func_0x00011cdcbcc0(*(xunknown4 *)(iVar14 + 0x2ea0));
          if (cVar16 == '\0') {
            cVar16 = func_0x00011cdcbcf0(*(xunknown4 *)(iVar14 + 0x2ea0));
            if (cVar16 == '\0') {
              func_0x00011d3c1440(*(int4 *)(iVar14 + 0x2ea0) == 3,xVar27,0x316);
              if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                *(xunknown4 *)(iVar43 + 0xe4) = 1;
                *(xunknown4 *)(iVar43 + 0xc0) = *(xunknown4 *)(piVar39 + 10);
                *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
                *(xunknown4 *)(iVar43 + 200) = *(xunknown4 *)(piVar39 + 0xe);
                *(xunknown4 *)(iVar43 + 0xcc) = *(xunknown4 *)(piVar39 + 0x10);
              }
              uVar36 = 0xc;
            }
            else {
              if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                *(xunknown4 *)(iVar43 + 0xe4) = 6;
                *(xunknown4 *)(iVar43 + 0xc0) = *(xunknown4 *)(piVar39 + 10);
                *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
                *(xunknown4 *)(iVar43 + 200) = *(xunknown4 *)(piVar39 + 0xe);
                *(xunknown4 *)(iVar43 + 0xcc) = *(xunknown4 *)(piVar39 + 0x10);
              }
              uVar36 = 0xd;
            }
          }
          else {
            if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
              *(xunknown4 *)(iVar43 + 0xe4) = 3;
              *(xunknown4 *)(iVar43 + 0xc0) = *(xunknown4 *)(piVar39 + 10);
              *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
              *(xunknown4 *)(iVar43 + 200) = *(xunknown4 *)(piVar39 + 0xe);
              *(xunknown4 *)(iVar43 + 0xcc) = *(xunknown4 *)(piVar39 + 0x10);
            }
            uVar36 = 10;
          }
        }
        else {
          *(xunknown8 *)(piRam000000011cdbd4b0 + 10) = *(xunknown8 *)(iVar14 + 0x2e2c);
          func_0x00011cd8ddf0();
          piVar44 = piRam000000011cdbd4b0;
          iVar19 = *(int2 *)(iVar14 + 0x2e60);
          if ((iVar19 == 0) || (iVar29 = *(int2 *)(iVar14 + 0x2e62), iVar29 == 0)) {
            piRam000000011cdbd4b0[0xe] = piRam000000011cdbd4b0[10];
            piVar44[0xf] = piVar44[0xb];
            piVar44[0x10] = piVar44[0xc] * 3;
            piVar44[0x11] = piVar44[0xd] * 3;
          }
          else {
            piVar39[0xe] = *(int2 *)(iVar14 + 0x2e5c);
            piVar39[0xf] = *(int2 *)(iVar14 + 0x2e5e);
            piVar39[0x10] = iVar19;
            piVar39[0x11] = iVar29;
            func_0x00011cd8ddf0(piVar39 + 0xe);
          }
          iVar32 = iRam000000011cdbd4d8;
          iVar43 = iRam000000011cdbd4c0;
          if ((*(uint2 *)(iRam000000011cdbd4c0 + 8) & 0xfff) == 4) {
            if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) goto code_r0x00011cdbcfdc;
            uVar36 = 7;
          }
          else {
            cVar16 = func_0x00011cdcbcb0(*(xunknown4 *)(iRam000000011cdbd4d8 + 0x2ea0));
            if (cVar16 == '\0') {
              cVar16 = func_0x00011cdcbd20(*(xunknown4 *)(iVar32 + 0x2ea0));
              if (cVar16 == '\0') {
                if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                  *(xunknown4 *)(iVar43 + 0xe4) = 2;
                  xVar26 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
                  xVar5 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
                  xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
                  xVar6 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
                  *(xunknown4 *)(iVar43 + 0xc0) = xVar26;
                  *(xunknown4 *)(iVar43 + 0xc4) = xVar5;
                  *(xunknown4 *)(iVar43 + 200) = xVar4;
                  *(xunknown4 *)(iVar43 + 0xcc) = xVar6;
                  *(xunknown4 *)(iVar43 + 0xd0) = xVar26;
                  *(xunknown4 *)(iVar43 + 0xd4) = xVar5;
                }
                uVar36 = 0xb;
              }
              else {
                if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                  *(xunknown4 *)(iVar43 + 0xe4) = 7;
                  xVar26 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
                  xVar5 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
                  xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
                  xVar6 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
                  *(xunknown4 *)(iVar43 + 0xc0) = xVar26;
                  *(xunknown4 *)(iVar43 + 0xc4) = xVar5;
                  *(xunknown4 *)(iVar43 + 200) = xVar4;
                  *(xunknown4 *)(iVar43 + 0xcc) = xVar6;
                  *(xunknown4 *)(iVar43 + 0xd0) = xVar26;
                  *(xunknown4 *)(iVar43 + 0xd4) = xVar5;
                }
                uVar36 = 0xe;
              }
            }
            else {
              if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
                *(xunknown4 *)(iVar43 + 0xe4) = 4;
                xVar26 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
                xVar5 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
                xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
                xVar6 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
                *(xunknown4 *)(iVar43 + 0xc0) = xVar26;
                *(xunknown4 *)(iVar43 + 0xc4) = xVar5;
                *(xunknown4 *)(iVar43 + 200) = xVar4;
                *(xunknown4 *)(iVar43 + 0xcc) = xVar6;
                *(xunknown4 *)(iVar43 + 0xd0) = xVar26;
                *(xunknown4 *)(iVar43 + 0xd4) = xVar5;
              }
              uVar36 = 9;
            }
          }
        }
      }
      else {
        *(xunknown8 *)(piRam000000011cdbd4b0 + 10) = *(xunknown8 *)(iVar14 + 0x2e2c);
        func_0x00011cd8ddf0();
        piVar39[0xe] = piVar39[10];
        piVar39[0xf] = piVar39[0xb];
        if ((**(uint1 **)(iRam000000011cdbd4b8 + 0x810) >> 3 & 1) == 0) {
          uVar34 = (uint2)*(uint1 *)(iRam000000011cdbd4e0 + 0x5585);
          uVar18 = uVar34;
          if ((uint2)*(uint1 *)(iRam000000011cdbd4e0 + 0x5585) <= (uint2)(piVar39[0xc] * 3)) {
            uVar18 = piVar39[0xc] * 3;
          }
          piVar39[0x10] = uVar18;
          if (uVar34 <= (uint2)(piVar39[0xd] * 3)) {
            uVar34 = piVar39[0xd] * 3;
          }
          piVar39[0x11] = uVar34;
        }
        else {
          uVar28 = *(uint1 *)(iRam000000011cdbd4e0 + 0x5585);
          uVar18 = piVar39[0xc];
          if ((uint2)piVar39[0xc] < (uint2)uVar28) {
            uVar18 = (uint2)uVar28;
          }
          piVar39[0x10] = uVar18;
          uVar18 = piVar39[0xd];
          if ((uint2)piVar39[0xd] < (uint2)uVar28) {
            uVar18 = (uint2)uVar28;
          }
          piVar39[0x11] = uVar18;
        }
        iVar43 = iRam000000011cdbd4c0;
        if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
          *(xunknown4 *)(iRam000000011cdbd4c0 + 0xe4) = 5;
          xVar26 = *(xunknown4 *)(piRam000000011cdbd4b0 + 10);
          xVar5 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xc);
          xVar4 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0xe);
          xVar6 = *(xunknown4 *)(piRam000000011cdbd4b0 + 0x10);
          *(xunknown4 *)(iVar43 + 0xc0) = xVar26;
          *(xunknown4 *)(iVar43 + 0xc4) = xVar5;
          *(xunknown4 *)(iVar43 + 200) = xVar4;
          *(xunknown4 *)(iVar43 + 0xcc) = xVar6;
          *(xunknown4 *)(iVar43 + 0xd0) = xVar26;
          *(xunknown4 *)(iVar43 + 0xd4) = xVar5;
        }
        uVar36 = 8;
      }
    }
code_r0x00011cdbc808:
    uStack_5d = 2;
    *(xunknown1 *)(piRam000000011cdbd4b0 + 0x1b7) = 0;
code_r0x00011cdbbf18:
    *(xunknown1 *)((int8)piRam000000011cdbd4b0 + 0x36f) = 0;
  }
  else if (uVar18 == 6) {
    if ((uint1)(*(char *)(iRam000000011cdbd4d8 + 0x2ecd) - 2U) < 2) {
      xVar26 = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2eb8);
      *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2eb4);
      *(xunknown4 *)(piVar39 + 0xc) = xVar26;
    }
    else {
      xVar26 = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2f00);
      *(xunknown4 *)(piRam000000011cdbd4b0 + 10) = *(xunknown4 *)(iRam000000011cdbd4d8 + 0x2efc);
      *(xunknown4 *)(piVar39 + 0xc) = xVar26;
    }
    piVar39 = piRam000000011cdbd4b0;
    uStack_5d = 1;
    func_0x00011cd8ddf0(piRam000000011cdbd4b0 + 10);
    func_0x00011cdbb690(param_1,*(xunknown4 *)(piVar39 + 6),*(xunknown4 *)(piVar39 + 8),&uStack_5d);
    iVar43 = iRam000000011cdbd4c0;
    if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
      *(xunknown4 *)(iRam000000011cdbd4c0 + 0xc0) = *(xunknown4 *)(piVar39 + 10);
      *(xunknown4 *)(iVar43 + 0xc4) = *(xunknown4 *)(piVar39 + 0xc);
    }
    uVar36 = 0xf;
code_r0x00011cdbbf04:
    if ((uStack_5d != 0) && (*(xunknown1 *)(piRam000000011cdbd4b0 + 0x1b7) = 0, uStack_5d != 1))
    goto code_r0x00011cdbbf18;
  }
  else {
code_r0x00011cdbbfa8:
    uVar36 = 0xff;
  }
code_r0x00011cdbbfb0:
  piVar39 = piRam000000011cdbd4b0;
  func_0x00011cdbb7d0(param_1,piRam000000011cdbd4b0 + 2,&xStack_18);
  iStack_38 = *piVar39;
  iStack_36 = piVar39[1];
  xStack_30 = CONCAT44(xStack_30._4_4_,*(xunknown4 *)piVar39);
  xStack_40 = xStack_18;
  if (uVar36 != 4) goto code_r0x00011cdbbfec;
  func_0x00011ca3625c(piVar39 + 0x2e,0,0x30b);
  iVar43 = iRam000000011cdbd4d0;
  uVar18 = *(uint2 *)(iRam000000011cdbd4d0 + 700);
  uVar34 = 4;
  if (uVar18 == 4) {
    iVar19 = 3;
    iVar29 = 9;
  }
  else if (uVar18 < 5) {
    if (uVar18 == 1) {
      uVar34 = 3;
      iVar19 = 1;
      iVar29 = 5;
    }
    else if (uVar18 == 0) {
      uVar34 = 2;
      iVar19 = 1;
      iVar29 = 3;
    }
    else {
      uVar34 = uVar18;
      if (uVar18 == 2) {
        iVar19 = 3;
        iVar29 = 5;
      }
      else {
        if (uVar18 != 3) goto code_r0x00011cdbd060;
        iVar29 = 7;
        iVar19 = 3;
      }
    }
  }
  else if (uVar18 == 6) {
    uVar34 = 2;
    iVar19 = 3;
    iVar29 = 7;
  }
  else if (uVar18 < 6) {
    iVar19 = 5;
    iVar29 = 0xb;
  }
  else if (uVar18 == 7) {
    uVar34 = 2;
    iVar19 = 3;
    iVar29 = 9;
  }
  else {
    if (uVar18 != 8) {
code_r0x00011cdbd060:
      func_0x00011d3c1460(0,uVar18,xRam000000011cdbd4c8,0x414);
      goto code_r0x00011cdbbfec;
    }
    uVar34 = 1;
    iVar19 = 3;
    iVar29 = 3;
  }
  uVar18 = 0;
  do {
    func_0x00011cdbb1f0(*(xunknown2 *)(iVar43 + 0x282),iVar29,iVar19,param_1,&xStack_48);
    func_0x00011cdbbb90(&xStack_40,&xStack_48,&uStack_4c,0);
    pxVar33 = (xunknown1 *)((int8)piRam000000011cdbd4b0 + (uint8)uStack_4c + (uint8)uStack_4b * 0x29 + 0x5c);
    if (uStack_49 != 0) {
      pxVar3 = pxVar33 + (uint8)(uStack_49 - 1) * 0x29 + 0x29;
      do {
        pxVar22 = pxVar33;
        if (uStack_4a != 0) {
          do {
            pxVar21 = pxVar22 + 1;
            *pxVar22 = 1;
            pxVar22 = pxVar21;
          } while (pxVar33 + (uint8)(uStack_4a - 1) + 1 != pxVar21);
        }
        pxVar33 = pxVar33 + 0x29;
      } while (pxVar33 != pxVar3);
    }
    uVar18 = uVar18 + 1 & 0xff;
    iVar29 = iVar29 + -2;
    iVar19 = iVar19 + 2;
  } while (uVar18 < uVar34);
code_r0x00011cdbbfec:
  piVar39 = piRam000000011cdbd4b0;
  *(uint1 *)(piRam000000011cdbd4b0 + 0x22) = uStack_5d;
  if (uStack_5d != 0) {
    iVar43 = 1;
    bVar12 = false;
    puVar42 = (uint2 *)(piVar39 + 0x12);
    piVar39 = piVar39 + 0x27;
    do {
      uStack_10 = *(uint4 *)(puVar42 + -8);
      xStack_c = *(uint4 *)(puVar42 + -6);
      func_0x00011cdbb530(&xStack_18);
      xStack_30 = CONCAT44(xStack_8,(xunknown4)xStack_30);
      xStack_28 = xStack_4;
      func_0x00011cdbba00(&xStack_30);
      *(xunknown4 *)puVar42 = xStack_24;
      *(xunknown4 *)(puVar42 + 2) = xStack_20;
      xStack_5c = 0;
      if ((pcVar23 == (char *)0x0) || (*pcVar23 == '\0')) {
        func_0x00011cdb1790(puVar42,&xStack_58);
        if ((*(char *)(iRam000000011cdbd4d8 + 0xcf0) == '\0') &&
           ((*(char *)(iRam000000011cdbd4d0 + 0x10a) == '\0' &&
            (pcVar40 = (char *)0x0, *(char *)(iRam000000011cdbd4d8 + 0x1810) != '\r')))) goto code_r0x00011cdbc4ac;
      }
      else {
        uStack_54 = pcVar23[0x7af1];
        uStack_53 = pcVar23[0x7af2];
        uStack_52 = pcVar23[0x7af3];
        uStack_51 = pcVar23[0x7af4];
        func_0x00011cdb1790(puVar42,&xStack_58);
        if (1 < uVar36) goto code_r0x00011cdbc0cc;
        uVar41 = (int4)((uint4)*puVar42 + (uint4)puVar42[2] + 1) >> 1;
        if ((uVar41 < *(uint2 *)(iRam000000011cdbd4f0 + 4)) ||
           ((int4)(10000 - (uint4)*(uint2 *)(iRam000000011cdbd4f0 + 4)) < (int4)uVar41)) {
code_r0x00011cdbc69c:
          Var11 = (unkuint3)xStack_58;
          xStack_58 = (uint4)(Var11 & 0xffff);
        }
        else {
          uVar41 = (int4)((uint4)puVar42[1] + (uint4)puVar42[3] + 1) >> 1;
          if ((uVar41 < *(uint2 *)(iRam000000011cdbd4f0 + 6)) ||
             ((int4)(10000 - (uint4)*(uint2 *)(iRam000000011cdbd4f0 + 6)) < (int4)uVar41)) goto code_r0x00011cdbc69c;
          uVar41 = xStack_58 >> 0x10 & 0xff;
          if ((uVar41 != 0) && (xStack_58 >> 0x18 != 0)) {
            iVar30 = uVar41 + (xStack_58 & 0xff) * 2;
            iVar38 = iVar30 + -0x29;
            iVar25 = (xStack_58 >> 0x18) + (xStack_58 >> 8 & 0xff) * 2;
            iVar9 = iVar25 + -0x13;
            if (0 < iVar38) {
              iVar38 = iVar30 + -0x28;
            }
            if (0 < iVar9) {
              iVar9 = iVar25 + -0x12;
            }
            iVar30 = (iVar38 >> 1) + 0x14;
            if ((((iVar30 < (int4)(uint4)uStack_54) || ((int4)((uint4)uStack_52 + (uint4)uStack_54 + -1) < iVar30)) ||
                (iVar30 = (iVar9 >> 1) + 9, iVar30 < (int4)(uint4)uStack_53)) ||
               ((int4)((uint4)uStack_51 + (uint4)uStack_53 + -1) < iVar30)) goto code_r0x00011cdbc69c;
          }
        }
code_r0x00011cdbc0cc:
        if (((*(char *)(iRam000000011cdbd4d8 + 0xcf0) == '\0') && (*(char *)(iRam000000011cdbd4d0 + 0x10a) == '\0'))
           && (pcVar40 = pcVar23 + 0x7aec, *(char *)(iRam000000011cdbd4d8 + 0x1810) != '\r')) {
code_r0x00011cdbc4ac:
          if (uVar36 - 2 < 3) {
            uStack_4c = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f7);
            uStack_4b = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f8);
            uStack_4a = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f5);
            uStack_49 = *(uint1 *)(iRam000000011cdbd4d0 + 0x4f6);
            func_0x00011cdbb840(&uStack_4c,&xStack_58);
            pcVar40 = extraout_x11;
          }
          if (pcVar40 == (char *)0x0) goto code_r0x00011cdbc0f8;
        }
        func_0x00011cdbb840(&uStack_54,&xStack_58);
      }
code_r0x00011cdbc0f8:
      piVar44 = piRam000000011cdbd4b0;
      if (*(char *)((int8)piRam000000011cdbd4b0 + iVar43 + 0x36d) == '\0') {
        if ((((uint4)*(uint1 *)(piVar39 + -0xd) == (xStack_58 & 0xff)) &&
            (*(char *)((int8)piVar39 + -0x19) == xStack_58._1_1_)) && ((char)piVar39[-0xc] == xStack_58._2_1_)) {
          if (*(char *)((int8)piVar39 + -0x17) != xStack_58._3_1_) {
            bVar12 = true;
          }
        }
        else {
          bVar12 = true;
        }
        *(uint4 *)(piVar39 + -0xd) = xStack_58;
      }
      *(xunknown1 *)((int8)piVar39 + -9) = (xunknown1)xStack_58;
      *(uint1 *)(piVar39 + -4) = xStack_58._1_1_;
      *(uint1 *)((int8)piVar39 + -7) = xStack_58._2_1_;
      *(uint1 *)(piVar39 + -3) = xStack_58._3_1_;
      xStack_48 = (xunknown2)((uint4)*puVar42 + (uint4)puVar42[2] + 1 >> 1);
      xStack_46 = (xunknown2)((uint4)puVar42[1] + (uint4)puVar42[3] + 1 >> 1);
      xStack_44 = xStack_48;
      xStack_42 = xStack_46;
      func_0x00011cdb1790(&xStack_48,&uStack_50);
      uVar41 = xStack_58 >> 0x10 & 0xff;
      if (uVar41 == 0) {
        uVar35 = xStack_58 & 0xff;
      }
      else {
        uVar35 = xStack_58 & 0xff;
        if ((xStack_58 & 0xff) < (uint4)uStack_50) {
          uVar35 = ((xStack_58 & 0xff) + uVar41) - 1;
          if ((int4)(uint4)uStack_50 < (int4)uVar35) {
            uVar35 = (uint4)uStack_50;
          }
          uVar35 = uVar35 & 0xff;
        }
      }
      uVar41 = (uint4)xStack_58._1_1_;
      if ((xStack_58 >> 0x18 != 0) && (xStack_58._1_1_ < uStack_4f)) {
        uVar41 = ((uint4)xStack_58._1_1_ + (xStack_58 >> 0x18)) - 1;
        if ((int4)(uint4)uStack_4f < (int4)uVar41) {
          uVar41 = (uint4)uStack_4f;
        }
        uVar41 = uVar41 & 0xff;
      }
      iVar19 = (int2)uVar35 + (int2)uVar41 * 0x29;
      uStack_50 = (uint1)uVar35;
      uStack_4f = (uint1)uVar41;
      func_0x00011d3c1460(uVar35 < 0x2a,uVar35,xRam000000011cdbd4f8,0xc3);
      func_0x00011d3c1460(uVar41 < 0x14,uVar41,xRam000000011cdbd4f8,0xc4);
      *(uint1 *)((int8)piVar39 + -0x11) = (uint1)uVar41;
      piVar39[-8] = iVar19;
      piVar39[1] = iVar19;
      *(uint1 *)(piVar39 + -9) = (uint1)uVar35;
      *piVar39 = piVar39[-9];
      uVar41 = (uint4)xStack_58._2_1_;
      if (xStack_58._2_1_ < 0xe) {
        bVar10 = false;
        if (7 < xStack_58._3_1_) goto code_r0x00011cdbc274;
      }
      else {
code_r0x00011cdbc274:
        bVar10 = false;
        if (*(int4 *)(iRam000000011cdbd4b8 + 0x6f0) == 2) {
          if (*(char *)((int8)piVar44 + iVar43 + 0x36d) == '\0') {
            if (*(int4 *)(iVar15 + 4) == -0x800000) {
              if (pcVar23 == (char *)0x0) goto code_r0x00011cdbc81c;
              func_0x00011cdb8b20(pcVar23,iVar2,iVar1,&xStack_58,piVar39 + -9,piRam000000011cdbd4b0 + 0x2e,uVar36,
                                  &xStack_5c);
              uVar41 = xStack_58 >> 0x10 & 0xff;
            }
            else {
              xStack_5c = *(uint4 *)(iVar15 + 0x12);
            }
            if (0x30a < xStack_5c._2_2_) goto code_r0x00011cdbc81c;
          }
          else {
code_r0x00011cdbc81c:
            xStack_5c = *(uint4 *)(piVar39 + -9);
          }
          *piVar39 = (int2)xStack_5c;
          piVar39[1] = xStack_5c._2_2_;
          if (0xd < uVar41) {
            iVar30 = (xStack_5c & 0xff) - 6;
            xVar17 = (xunknown1)xStack_58;
            if ((int4)(xStack_58 & 0xff) < iVar30) {
              iVar25 = uVar41 + (xStack_58 & 0xff) + -0xd;
              if (iVar30 < iVar25) {
                iVar25 = iVar30;
              }
              xVar17 = (xunknown1)iVar25;
            }
            *(xunknown1 *)((int8)piVar39 + -9) = xVar17;
            *(xunknown1 *)((int8)piVar39 + -7) = 0xd;
          }
          bVar10 = true;
          if (7 < xStack_58._3_1_) {
            iVar30 = (xStack_5c >> 8 & 0xff) - 3;
            uVar28 = xStack_58._1_1_;
            if ((int4)(uint4)xStack_58._1_1_ < iVar30) {
              iVar25 = (uint4)xStack_58._3_1_ + (uint4)xStack_58._1_1_ + -7;
              if (iVar30 < iVar25) {
                iVar25 = iVar30;
              }
              uVar28 = (uint1)iVar25;
            }
            *(uint1 *)(piVar39 + -4) = uVar28;
            *(xunknown1 *)(piVar39 + -3) = 7;
            bVar10 = true;
          }
        }
      }
      uVar24 = xStack_c >> 1 & 0x7fff;
      uVar35 = ((uStack_10 & 0xffff) + uVar24) * 0xc;
      iVar25 = (int4)(((uStack_10 >> 0x10) - (xStack_c >> 0x11)) * 0xc) / 0xf0;
      uVar41 = ((uStack_10 >> 0x10) + (xStack_c >> 0x11)) * 0xc;
      iVar30 = (int4)(((uStack_10 & 0xffff) - uVar24) * 0xc) / 0x140;
      if (0xb < iVar30) {
        iVar30 = 0xb;
      }
      if (iVar30 < 0) {
        iVar30 = 0;
      }
      uVar24 = 0;
      if ((uVar35 / 0x140 != 0) && (uVar24 = uVar35 / 0x140, 0xb < uVar24)) {
        uVar24 = 0xb;
      }
      if (0xb < iVar25) {
        iVar25 = 0xb;
      }
      if (iVar25 < 0) {
        iVar25 = 0;
      }
      iVar38 = 1;
      if (uVar41 / 0xf0 != 0) {
        uVar41 = uVar41 / 0xf0;
        if (0xb < uVar41) {
          uVar41 = 0xb;
        }
        iVar38 = uVar41 + 1;
      }
      if (iVar25 < iVar38) {
        uVar41 = 0;
        uVar35 = 0;
        iVar25 = iVar30 + iVar25 * 0xc;
        do {
          if (iVar30 < (int4)(uVar24 + 1)) {
            iVar32 = *(int8 *)(*(int8 *)(iRam000000011cdbd4d8 + 0x3070) + 0x58);
            piVar37 = (int4 *)(iVar32 + (int8)iVar25 * 4);
            do {
              piVar20 = piVar37 + 1;
              uVar41 = uVar41 + *piVar37;
              piVar37 = piVar20;
            } while ((int4 *)(iVar32 + 4 + ((uint8)(uVar24 - iVar30) + (int8)iVar25) * 4) != piVar20);
            uVar35 = (1 - iVar30) + uVar35 + uVar24;
          }
          iVar25 = iVar25 + 0xc;
        } while (iVar25 != iVar30 + iVar38 * 0xc);
        if (uVar35 == 0) goto code_r0x00011cdbc4cc;
        uVar24 = 0;
        if (uVar35 != 0) {
          uVar24 = uVar41 / uVar35;
        }
        iVar19 = (int2)(uVar24 >> 4);
      }
      else {
code_r0x00011cdbc4cc:
        iVar19 = 0;
      }
      piRam000000011cdbd4b0[iVar43 + 0x1b4] = iVar19;
      piVar13 = piRam000000011cdbd4b0;
      uVar41 = (uint4)uStack_5d;
      if ((((bVar10) && (*(char *)((int8)piVar44 + iVar43 + 0x36d) == '\0')) && (uStack_5d < 2)) &&
         ((uVar36 == 0 || (uVar36 - 2 < 3)))) {
        uVar35 = (uint4)uStack_5d;
        iVar32 = (int8)(int4)uVar35 + 2;
        piRam000000011cdbd4b0[iVar32 * 4 + 2] = puVar42[-8];
        piVar13[iVar32 * 4 + 3] = puVar42[-7];
        piVar13[iVar32 * 4 + 4] = puVar42[-6] / 3;
        piVar13[iVar32 * 4 + 5] = puVar42[-5] / 3;
        *(xunknown1 *)((int8)piVar13 + (int8)(int4)uVar35 + 0x36e) = 1;
        uVar41 = uVar35 + 1 & 0xff;
        uStack_5d = (uint1)(uVar35 + 1);
      }
      piVar44 = piRam000000011cdbd4b0;
      puVar42 = puVar42 + 4;
      piVar39 = piVar39 + 2;
      uVar35 = (uint4)iVar43;
      iVar43 = iVar43 + 1;
    } while (uVar35 < uVar41);
    *(char *)(piRam000000011cdbd4b0 + 0x2b) = (char)uVar41;
    *(char *)(piVar44 + 0x1b4) = (char)uVar41;
    if (bVar12) {
      func_0x00011cdb4100();
    }
  }
  if (uVar7 != uVar36) {
    func_0x00011cdb7d70();
  }
  *(uint4 *)(piRam000000011cdbd4b0 + 0x2c) = uVar36;
  return;
}
