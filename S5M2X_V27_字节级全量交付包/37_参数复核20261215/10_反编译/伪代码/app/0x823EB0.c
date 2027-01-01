
void F_823EB0(void)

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
  uint8 uVar13;
  uint8 uVar14;
  xunknown1 xVar15;
  char cVar16;
  uint1 uVar17;
  int2 iVar18;
  xunknown2 xVar19;
  uint4 uVar20;
  uint4 uVar21;
  int4 iVar22;
  xunknown4 xVar23;
  int8 iVar24;
  int8 iVar25;
  int8 iVar26;
  int8 iVar27;
  int8 iVar28;
  int8 iVar29;
  uint8 uVar30;
  xunknown2 *pxVar31;
  xunknown8 xVar32;
  xunknown2 *pxVar33;
  int8 *piVar34;
  xunknown2 xVar35;
  int8 iVar36;
  uint8 uVar37;
  int2 *piVar38;
  xunknown2 xVar39;
  int4 iVar40;
  xunknown8 *pxVar41;
  int4 iVar42;
  uint8 uVar43;
  float4 *pfVar44;
  xunknown8 *pxVar45;
  int8 iVar46;
  int8 iVar47;
  int8 iVar48;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  uint8 uVar49;
  int8 *piVar50;
  uint2 *puVar51;
  uint2 *puVar52;
  uint8 uVar53;
  int8 unaff_x25;
  uint8 uVar54;
  uint2 *puVar55;
  int8 *piVar56;
  uint2 *puVar57;
  float8 fVar58;
  float4 fVar59;
  float4 fVar60;
  float4 fVar61;
  float4 fVar62;
  float4 fVar63;
  int8 in_stack_00000068;
  uint4 uStack0000000000000070;
  uint8 in_stack_00000080;
  xunknown8 xStack0000000000000088;
  uint2 *in_stack_00000090;
  uint2 *in_stack_00000098;
  xunknown8 xStack00000000000000ac;
  
  *(xunknown2 *)(unaff_x25 + 6) = 0x100;
  *(xunknown2 *)(unaff_x25 + 8) = 0x100;
  *(xunknown2 *)(unaff_x25 + 10) = 0x100;
  uVar2 = *(uint2 *)(unaff_x19 + 0x1da) - *(int2 *)(unaff_x19 + 0x21a);
  if (-1 < *(int2 *)(unaff_x19 + 0x21a)) {
    uVar2 = *(uint2 *)(unaff_x19 + 0x1da);
  }
  xVar23 = 0x7ff;
  if ((((((uVar2 < 0x300) && (xVar23 = 0xa14, uVar2 < 0x2ab)) && (xVar23 = 0xcb2, uVar2 < 0x255)) &&
       ((xVar23 = 0xfff, uVar2 < 0x200 && (xVar23 = 0x1428, uVar2 < 0x1ab)))) && (xVar23 = 0x1965, uVar2 < 0x155)) &&
     (((xVar23 = 0x1fff, uVar2 < 0x100 && (xVar23 = 0x2850, uVar2 < 0xab)) && (xVar23 = 0x3fff, 0x54 < uVar2)))) {
    xVar23 = 0x32cb;
  }
  *(xunknown4 *)(unaff_x25 + 0xc) = xVar23;
  *(xunknown4 *)(unaff_x25 + 0x10) = 0x3fff;
  *(xunknown4 *)(unaff_x25 + 0x14) = xVar23;
  *(xunknown4 *)(unaff_x25 + 0x18) = 0x3fff;
  *(xunknown4 *)(unaff_x25 + 0x1c) = xVar23;
  *(xunknown4 *)(unaff_x25 + 0x20) = 0x3fff;
  if (*(int4 *)(unaff_x19 + 0xa74) == 7) {
    *(xunknown1 *)(unaff_x20 + 0xe) = 0;
    *(xunknown1 *)(unaff_x20 + 0x16) = 0;
    *(xunknown2 *)(unaff_x20 + 0x18) = 0x400;
    *(xunknown2 *)(unaff_x20 + 0x1a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x1c) = 0;
    *(xunknown2 *)(unaff_x20 + 0x1e) = 0;
    *(xunknown2 *)(unaff_x20 + 0x20) = 0x400;
    *(xunknown2 *)(unaff_x20 + 0x22) = 0;
    *(xunknown2 *)(unaff_x20 + 0x24) = 0;
    *(xunknown2 *)(unaff_x20 + 0x26) = 0;
    *(xunknown2 *)(unaff_x20 + 0x28) = 0x400;
    func_0x00011ca3625c(unaff_x20 + 0x10,0,6);
  }
  else if ((*(int4 *)(unaff_x19 + 0xa74) == 6) && (*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc7e0) != 0)) {
    pxVar41 = &xStack0000000000000088;
    iVar40 = 0;
    iVar25 = *(int8 *)(unaff_x19 + 0xac0);
    fVar63 = *(float4 *)(unaff_x19 + 0xac8);
    pfVar44 = pfRam000000011d25daf0;
    pxVar45 = pxVar41;
    do {
      iVar24 = 0;
      fVar62 = *pfVar44;
      fVar61 = pfVar44[1];
      fVar60 = pfVar44[2];
      do {
        iVar36 = iVar25 + iVar24;
        fVar59 = (fVar62 * *(float4 *)(iVar25 + iVar24) + 0.0 + fVar61 * *(float4 *)(iVar36 + 0xc) +
                 *(float4 *)(iVar36 + 0x18) * fVar60) * fVar63;
        fVar58 = (float8)fVar59 * fRam000000011d25dd58;
        if (fVar59 < 0.0) {
          fVar58 = fVar58 - 0.5;
        }
        else {
          fVar58 = fVar58 + 0.5;
        }
        iVar22 = (int4)fVar58;
        *(int4 *)((int8)pxVar45 + iVar24) = iVar22;
        iVar42 = -iVar22;
        if (-1 < iVar22) {
          iVar42 = iVar22;
        }
        if (iVar40 < iVar42) {
          iVar40 = iVar42;
        }
        iVar24 = iVar24 + 4;
      } while (iVar24 != 0xc);
      pxVar45 = (xunknown8 *)((int8)pxVar45 + 0xc);
      pfVar44 = pfVar44 + 3;
    } while (pfRam000000011d25daf0 + 9 != pfVar44);
    *(xunknown1 *)(unaff_x20 + 0xe) = 0;
    if (iVar40 < 0x1ffc1) {
      *(xunknown1 *)(unaff_x20 + 0x16) = 0;
      iVar42 = 0x20;
      iVar40 = 6;
    }
    else if (iVar40 < 0x3ff81) {
      *(xunknown1 *)(unaff_x20 + 0x16) = 1;
      iVar42 = 0x40;
      iVar40 = 7;
    }
    else if (iVar40 < 0x7ff01) {
      *(xunknown1 *)(unaff_x20 + 0x16) = 2;
      iVar42 = 0x80;
      iVar40 = 8;
    }
    else if (iVar40 < 0xffe01) {
      *(xunknown1 *)(unaff_x20 + 0x16) = 3;
      iVar42 = 0x100;
      iVar40 = 9;
    }
    else {
      *(xunknown1 *)(unaff_x20 + 0x16) = 4;
      iVar42 = 0x200;
      iVar40 = 10;
    }
    pxVar33 = (xunknown2 *)(unaff_x20 + 0x18);
    do {
      iVar25 = 0;
      pxVar31 = pxVar33;
      do {
        iVar22 = iVar42 + *(int4 *)((int8)pxVar41 + iVar25 * 4) >> iVar40;
        xVar19 = 0xf800;
        if (-0x800 < iVar22) {
          if (0x7ff < iVar22) {
            iVar22 = 0x7ff;
          }
          xVar19 = (xunknown2)iVar22;
        }
        *pxVar31 = xVar19;
        iVar25 = iVar25 + 1;
        pxVar31 = pxVar31 + 1;
      } while (iVar25 != 3);
      pxVar33 = pxVar33 + 3;
      pxVar41 = (xunknown8 *)((int8)pxVar41 + 0xc);
    } while (&xStack00000000000000ac != pxVar41);
    func_0x00011ca3625c(unaff_x20 + 0x10,0,6);
  }
  else {
    uVar17 = *(uint1 *)(unaff_x19 + 0x1ce);
    *(xunknown1 *)(unaff_x20 + 0xe) = 1;
    if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) & 1) == 0) {
      iVar24 = (uint8)uVar17 * 0x424;
      xVar15 = *(xunknown1 *)(iRam000000011d25daf8 + (int8)(int4)(uint4)uVar17 * 0x424);
      iVar25 = iVar24 + 0x14 + iRam000000011d25daf8;
      iVar24 = iVar24 + 2 + iRam000000011d25daf8;
    }
    else {
      xVar15 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc142);
      iVar25 = iRam000000011d25d9e0;
      iVar24 = iRam000000011d25d9e8;
    }
    *(xunknown1 *)(unaff_x20 + 0x16) = xVar15;
    iVar36 = 0;
    do {
      iVar46 = iVar36 + 6;
      pxVar33 = (xunknown2 *)(unaff_x20 + 0x18 + iVar36);
      do {
        *pxVar33 = (int2)((int8)((int8)*(int2 *)(iVar25 + iVar36) * (uint8)in_stack_00000080._4_4_ +
                                 (int8)*(int2 *)(iVar24 + iVar36) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >>
                         0x1f);
        iVar36 = iVar36 + 2;
        pxVar33 = pxVar33 + 1;
      } while (iVar46 != iVar36);
    } while (iVar46 != 0x12);
    if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) & 1) == 0) {
      iVar24 = (uint8)uVar17 * 0x424;
      iVar25 = iVar24 + 0x2c + iRam000000011d25daf8;
      iVar24 = iVar24 + 0x26 + iRam000000011d25daf8;
    }
    else {
      iVar25 = iRam000000011d25d9f0;
      iVar24 = iRam000000011d25d9f8;
    }
    iVar36 = 0;
    do {
      *(int2 *)(unaff_x20 + iVar36 + 0x10) =
           (int2)((int8)((int8)*(int2 *)(iVar25 + iVar36) * (uint8)in_stack_00000080._4_4_ +
                         (int8)*(int2 *)(iVar24 + iVar36) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >> 0x1f);
      iVar36 = iVar36 + 2;
    } while (iVar36 != 6);
    if ((*(char *)(unaff_x19 + 0xa73) == '\0') && (*(char *)(unaff_x19 + 0x14) == '\x01')) {
      iVar25 = *(int8 *)(unaff_x21 + 0xae8);
      *(int2 *)(unaff_x20 + 0x18) = *(int2 *)(unaff_x20 + 0x18) + *(int2 *)(iVar25 + 0x17ca0);
      *(int2 *)(unaff_x20 + 0x1a) = *(int2 *)(unaff_x20 + 0x1a) + *(int2 *)(iVar25 + 0x17ca2);
      *(int2 *)(unaff_x20 + 0x1c) = *(int2 *)(unaff_x20 + 0x1c) + *(int2 *)(iVar25 + 0x17ca4);
      *(int2 *)(unaff_x20 + 0x1e) = *(int2 *)(unaff_x20 + 0x1e) + *(int2 *)(iVar25 + 0x17ca6);
      *(int2 *)(unaff_x20 + 0x20) = *(int2 *)(unaff_x20 + 0x20) + *(int2 *)(iVar25 + 0x17ca8);
      *(int2 *)(unaff_x20 + 0x22) = *(int2 *)(unaff_x20 + 0x22) + *(int2 *)(iVar25 + 0x17caa);
      *(int2 *)(unaff_x20 + 0x24) = *(int2 *)(unaff_x20 + 0x24) + *(int2 *)(iVar25 + 0x17cac);
      *(int2 *)(unaff_x20 + 0x26) = *(int2 *)(unaff_x20 + 0x26) + *(int2 *)(iVar25 + 0x17cae);
      *(int2 *)(unaff_x20 + 0x28) = *(int2 *)(unaff_x20 + 0x28) + *(int2 *)(iVar25 + 0x17cb0);
      *(int2 *)(unaff_x20 + 0x10) = *(int2 *)(unaff_x20 + 0x10) + *(int2 *)(iVar25 + 0x17cb2);
      *(int2 *)(unaff_x20 + 0x12) = *(int2 *)(unaff_x20 + 0x12) + *(int2 *)(iVar25 + 0x17cb4);
      *(int2 *)(unaff_x20 + 0x14) = *(int2 *)(unaff_x20 + 0x14) + *(int2 *)(iVar25 + 0x17cb6);
    }
  }
  *(xunknown2 *)(unaff_x20 + 0x2a) = 0x400;
  *(xunknown2 *)(unaff_x20 + 0x36) = 0;
  *(xunknown2 *)(unaff_x20 + 0x30) = 0;
  *(xunknown2 *)(unaff_x20 + 0x2c) = 0x400;
  *(xunknown2 *)(unaff_x20 + 0x38) = 0;
  *(xunknown2 *)(unaff_x20 + 0x32) = 0;
  *(xunknown2 *)(unaff_x20 + 0x2e) = 0x400;
  *(xunknown2 *)(unaff_x20 + 0x3a) = 0;
  *(xunknown2 *)(unaff_x20 + 0x34) = 0;
  *(xunknown1 *)(unaff_x25 + 0x24) = 0x4d;
  *(xunknown1 *)(unaff_x25 + 0x25) = 0x96;
  *(xunknown1 *)(unaff_x25 + 0x26) = 0x1d;
  uVar20 = *(uint4 *)(unaff_x19 + 0xa74);
  piVar50 = *(int8 **)(unaff_x19 + 0xad8);
  if (uVar20 == 6) {
    if (*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc7e0) != 0) goto code_r0x00011d25ad04;
    if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) >> 3 & 1) == 0) {
code_r0x00011d25a1d0:
      if ((piVar50 == (int8 *)0x0) || (piVar50[4] == 0)) {
        cVar16 = *(char *)(unaff_x19 + 0x2c);
        if (cVar16 == '\v') {
          *(xunknown1 *)(unaff_x25 + 0x28) = 1;
          cVar16 = *(char *)(unaff_x19 + 0x13);
          if (cVar16 == '\x01') {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25db58;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25db60;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25db68;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x1000d;
          }
          else if (cVar16 == '\0') {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25db40;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25db48;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25db50;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x1000c;
          }
          else if (cVar16 == '\x03') {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25db70;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25db78;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25db80;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x1000e;
          }
          else {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25db88;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25db90;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25db98;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x1000f;
          }
        }
        else if (cVar16 == '\x10') {
          *(xunknown1 *)(unaff_x25 + 0x28) = 1;
          *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dba0;
          *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dba8;
          *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dbb0;
          *(xunknown4 *)(unaff_x25 + 0x30) = 0x10010;
        }
        else if (cVar16 == '\x0e') {
          *(xunknown1 *)(unaff_x25 + 0x28) = 1;
          *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dbb8;
          *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dbc0;
          *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dbc8;
          *(xunknown4 *)(unaff_x25 + 0x30) = 0x10011;
        }
        else {
          *(char *)(unaff_x25 + 0x28) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b20);
          uVar17 = *(uint1 *)(unaff_x19 + 0x1ce);
          if (uVar17 == 9) {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc90;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc98;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dca0;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x10008;
          }
          else if (uVar17 < 10) {
            if (uVar17 == 2) {
              *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc00;
              *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc08;
              *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc10;
              *(xunknown4 *)(unaff_x25 + 0x30) = 0x10002;
            }
            else if (uVar17 < 3) {
              if ((uVar17 == 0) || (uVar17 != 1)) {
code_r0x00011d25d8ac:
                *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dbd0;
                *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dbd8;
                *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dbe0;
                *(xunknown4 *)(unaff_x25 + 0x30) = 0x10000;
              }
              else {
                *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dbe8;
                *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dbf0;
                *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dbf8;
                *(xunknown4 *)(unaff_x25 + 0x30) = 0x10001;
              }
            }
            else if (uVar17 == 4) {
              *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc30;
              *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc38;
              *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc40;
              *(xunknown4 *)(unaff_x25 + 0x30) = 0x10004;
            }
            else {
              if (3 < uVar17) {
                if (uVar17 == 7) goto code_r0x00011d25d844;
                goto code_r0x00011d25d8ac;
              }
              *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc18;
              *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc20;
              *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc28;
              *(xunknown4 *)(unaff_x25 + 0x30) = 0x10003;
            }
          }
          else if (uVar17 == 0xf) {
code_r0x00011d25d844:
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc78;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc80;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc88;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x10007;
          }
          else if (uVar17 < 0x10) {
            if (uVar17 == 10) {
              *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dca8;
              *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dcb0;
              *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dcb8;
              *(xunknown4 *)(unaff_x25 + 0x30) = 0x10009;
            }
            else {
              if (uVar17 != 0xc) goto code_r0x00011d25d8ac;
              *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dcc0;
              *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dcc8;
              *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dcd0;
              *(xunknown4 *)(unaff_x25 + 0x30) = 0x1000a;
            }
          }
          else if (uVar17 == 0x11) {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc60;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc68;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc70;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x10006;
          }
          else if (uVar17 < 0x11) {
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dc48;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dc50;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dc58;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x10005;
          }
          else {
            if (uVar17 != 0x13) goto code_r0x00011d25d8ac;
            *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25dcd8;
            *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25dce0;
            *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25dce8;
            *(xunknown4 *)(unaff_x25 + 0x30) = 0x1000b;
          }
        }
      }
      else {
        *(char *)(unaff_x25 + 0x28) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b20);
        iVar25 = piVar50[4];
        *(int8 *)(unaff_x20 + 0x68) = iVar25;
        *(int8 *)(unaff_x20 + 0x70) = iVar25 + 0x4cc4;
        *(int8 *)(unaff_x20 + 0x78) = iVar25 + 0x9988;
        *(int4 *)(unaff_x25 + 0x30) = (int4)piVar50[3];
      }
    }
    else {
      cVar16 = *pcRam000000011d25db00;
joined_r0x00011d25c0e4:
      if (cVar16 == '\0') goto code_r0x00011d25a1d0;
code_r0x00011d25c168:
      uVar17 = *puRam000000011d25db38;
code_r0x00011d25c180:
      *(char *)(unaff_x25 + 0x28) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b20);
      *(xunknown8 *)(unaff_x20 + 0x68) = xRam000000011d25db08;
      *(xunknown8 *)(unaff_x20 + 0x70) = xRam000000011d25db18;
      *(xunknown8 *)(unaff_x20 + 0x78) = xRam000000011d25db28;
      *(uint4 *)(unaff_x25 + 0x30) = (uint4)uVar17 << 0x18 | 0x10012;
    }
    iVar25 = *(int8 *)(unaff_x21 + 0xae8);
    if ((*(uint1 *)(unaff_x19 + 0x1ce) & 0xf7) == 7) {
      *(xunknown2 *)(unaff_x25 + 0x2a) = *(xunknown2 *)(iVar25 + 0x17b2a);
      *(char *)(unaff_x25 + 0x2c) = (char)*(xunknown2 *)(iVar25 + 0x17b2c);
      *(xunknown2 *)(unaff_x25 + 0x2e) = *(xunknown2 *)(iVar25 + 0x17b2e);
    }
    else {
      *(xunknown2 *)(unaff_x25 + 0x2a) = *(xunknown2 *)(iVar25 + 0x17b22);
      *(char *)(unaff_x25 + 0x2c) = (char)*(xunknown2 *)(iVar25 + 0x17b24);
      *(xunknown2 *)(unaff_x25 + 0x2e) = *(xunknown2 *)(iVar25 + 0x17b26);
    }
  }
  else {
    if (uVar20 != 7) {
      iVar25 = *(int8 *)(unaff_x21 + 0xae8);
      if ((*(uint2 *)(iVar25 + 0xc140) >> 3 & 1) != 0) {
        if ((uVar20 & 0xfffffff7) == 0) {
          cVar16 = func_0x00011d252860(xRam000000011d25db10,xRam000000011d25db08);
          if (((cVar16 == '\0') &&
              (cVar16 = func_0x00011d252860(xRam000000011d25db20,xRam000000011d25db18), cVar16 == '\0')) &&
             (cVar16 = func_0x00011d252860(xRam000000011d25db30,xRam000000011d25db28), cVar16 == '\0')) {
            uVar17 = *puRam000000011d25db38 + 1;
            *puRam000000011d25db38 = uVar17;
            *pcRam000000011d25db00 = '\x01';
            if ((*(uint2 *)(iVar25 + 0xc140) >> 3 & 1) != 0) goto code_r0x00011d25c180;
          }
          else if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) >> 3 & 1) != 0) {
            cVar16 = *pcRam000000011d25db00;
            goto joined_r0x00011d25c0e4;
          }
        }
        else if (*pcRam000000011d25db00 != '\0') goto code_r0x00011d25c168;
      }
      goto code_r0x00011d25a1d0;
    }
code_r0x00011d25ad04:
    *(xunknown1 *)(unaff_x25 + 0x28) = 0;
    *(xunknown2 *)(unaff_x25 + 0x2a) = 0;
    *(xunknown1 *)(unaff_x25 + 0x2c) = 0x40;
    *(xunknown2 *)(unaff_x25 + 0x2e) = 0x4000;
    *(xunknown4 *)(unaff_x25 + 0x30) = 0x10012;
    *(xunknown8 *)(unaff_x20 + 0x68) = 0;
    *(xunknown8 *)(unaff_x20 + 0x70) = 0;
    *(xunknown8 *)(unaff_x20 + 0x78) = 0;
  }
  if (((piVar50 != (int8 *)0x0) && (piVar50 != (int8 *)*piVar50)) && (*(int4 *)((int8)piVar50 + 0x1c) != 0)) {
    xVar23 = func_0x00011ca37a4c(0xb);
    piVar56 = piRam000000011d25dcf0;
    *(int4 *)((int8)piVar50 + 0x1c) = *(int4 *)((int8)piVar50 + 0x1c) + 1;
    piVar34 = (int8 *)*piVar56;
    if (piVar34 != piVar56 && piVar50 != piVar34) {
      piVar56 = (int8 *)*piVar34;
      while( true ) {
        pxVar41 = (xunknown8 *)piVar34[1];
        piVar56[1] = (int8)pxVar41;
        *pxVar41 = piVar56;
        *piVar34 = (int8)piVar34;
        piVar34[1] = (int8)piVar34;
        if ((*(int4 *)((int8)piVar34 + 0x1c) != 0) &&
           (iVar40 = *(int4 *)((int8)piVar34 + 0x1c) + -1, *(int4 *)((int8)piVar34 + 0x1c) = iVar40, iVar40 == 0)) {
          func_0x00011d2533a0();
        }
        piVar34 = piRam000000011d25dcf0;
        *(int4 *)(piRam000000011d25dcf0 + 2) = (int4)piRam000000011d25dcf0[2] + -1;
        if (piVar50 == piVar56 || piVar56 == piVar34) break;
        piVar34 = piVar56;
        piVar56 = (int8 *)*piVar56;
      }
    }
    func_0x00011ca36c9c(0xb,xVar23);
  }
  *(int8 **)(unaff_x25 + 0x38) = piVar50;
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
    pxVar33 = (xunknown2 *)(unaff_x25 + 0x4be);
    do {
      pxVar31 = pxVar33 + -0x21c;
      do {
        pxVar1 = pxVar31 + 0x2d;
        do {
          *pxVar31 = 0x400;
          pxVar31[1] = 0;
          pxVar31[2] = 0;
          pxVar31[3] = 0;
          pxVar31[4] = 0x400;
          pxVar31[5] = 0;
          pxVar31[6] = 0;
          pxVar31[7] = 0;
          pxVar31[8] = 0x400;
          pxVar31 = pxVar31 + 9;
        } while (pxVar1 != pxVar31);
      } while (pxVar33 != pxVar1);
      pxVar33 = pxVar33 + 0x21c;
    } while ((xunknown2 *)(unaff_x25 + 0xd2e) != pxVar33);
    pxVar33 = (xunknown2 *)(unaff_x25 + 0x8f6);
    do {
      *pxVar33 = 0xfff;
      pxVar33[4] = 0x3fff;
      pxVar33[8] = 0;
      pxVar33[0xc] = 0;
      pxVar33 = pxVar33 + 1;
    } while ((xunknown2 *)(unaff_x25 + 0x8fe) != pxVar33);
    *(xunknown2 *)(unaff_x25 + 0x916) = 0;
    *(xunknown2 *)(unaff_x25 + 0x918) = 0;
    *(xunknown2 *)(unaff_x25 + 0x91a) = 0;
  }
  else {
    if (*(int4 *)(unaff_x19 + 0xa74) == 7) goto code_r0x00011d25abf8;
code_r0x00011d25a278:
    if ((*(uint2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc140) >> 1 & 1) == 0) {
      iVar26 = (uint8)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424;
      puVar51 = (uint2 *)(iVar26 + 0x3ec + iRam000000011d25daf8);
      puVar52 = (uint2 *)(iVar26 + 0x3f6 + iRam000000011d25daf8);
      iVar25 = iVar26 + 0x32 + iRam000000011d25daf8;
      iVar36 = iVar26 + 100 + iRam000000011d25daf8;
      iVar24 = iVar26 + 0x44 + iRam000000011d25daf8;
      iVar46 = iVar26 + 0x314 + iRam000000011d25daf8;
      iVar47 = iVar26 + 0x8c + iRam000000011d25daf8;
      iVar48 = iVar26 + 0x164 + iRam000000011d25daf8;
      iVar26 = iVar26 + 0x23c + iRam000000011d25daf8;
    }
    else {
      puVar52 = (uint2 *)(iRam000000011d25da00 + 0xe2);
      puVar51 = (uint2 *)(iRam000000011d25da00 + 0xd8);
      iVar25 = iRam000000011d25da30;
      iVar36 = iRam000000011d25da20;
      iVar24 = iRam000000011d25da28;
      iVar46 = iRam000000011d25da00;
      iVar47 = iRam000000011d25da18;
      iVar48 = iRam000000011d25da10;
      iVar26 = iRam000000011d25da08;
    }
    iVar29 = iVar25 + 0x12;
    iVar28 = unaff_x25;
    do {
      iVar27 = 0;
      do {
        *(xunknown2 *)(iVar28 + iVar27 + 0x40) = *(xunknown2 *)(iVar25 + iVar27);
        iVar27 = iVar27 + 2;
      } while (iVar27 != 6);
      iVar25 = iVar25 + 6;
      iVar28 = iVar28 + 6;
    } while (iVar29 != iVar25);
    iVar25 = iVar24 + 0x20;
    iVar29 = unaff_x25;
    do {
      iVar28 = 0;
      do {
        *(xunknown2 *)(iVar29 + iVar28 + 0x52) = *(xunknown2 *)(iVar24 + iVar28);
        iVar28 = iVar28 + 2;
      } while (iVar28 != 8);
      iVar24 = iVar24 + 8;
      iVar29 = iVar29 + 8;
    } while (iVar25 != iVar24);
    iVar25 = iVar36 + 0x28;
    iVar24 = unaff_x25;
    do {
      iVar29 = 0;
      do {
        *(char *)(iVar24 + iVar29 + 0x72) = (char)*(xunknown2 *)(iVar36 + iVar29 * 2);
        iVar29 = iVar29 + 1;
      } while (iVar29 != 5);
      iVar36 = iVar36 + 10;
      iVar24 = iVar24 + 5;
    } while (iVar25 != iVar36);
    pxVar33 = (xunknown2 *)(unaff_x25 + 0x98);
    iVar25 = 0;
    do {
      pxVar31 = pxVar33 + -9;
      iVar24 = iVar25;
      do {
        pxVar1 = pxVar31 + 3;
        iVar36 = iVar24;
        do {
          xVar19 = (xunknown2)
                   ((int8)((int8)*(int2 *)(iVar48 + iVar36) * (uint8)in_stack_00000080._4_4_ +
                           (int8)*(int2 *)(iVar47 + iVar36) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >> 0x1f);
          *pxVar31 = xVar19;
          xVar35 = (xunknown2)
                   ((int8)((int8)*(int2 *)(iVar46 + iVar36) * (uint8)in_stack_00000080._4_4_ +
                           (int8)*(int2 *)(iVar26 + iVar36) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >> 0x1f);
          pxVar31[0x21c] = xVar35;
          pxVar31[9] = xVar19;
          pxVar31[0x12] = xVar19;
          pxVar31[0x1b] = xVar19;
          pxVar31[0x24] = xVar19;
          pxVar31[0x225] = xVar35;
          pxVar31[0x22e] = xVar35;
          pxVar31[0x237] = xVar35;
          pxVar31[0x240] = xVar35;
          pxVar31 = pxVar31 + 1;
          iVar36 = iVar36 + 2;
        } while (pxVar1 != pxVar31);
        iVar24 = iVar24 + 6;
      } while (pxVar33 != pxVar1);
      pxVar33 = pxVar33 + 0x2d;
      iVar25 = iVar25 + 0x12;
    } while ((xunknown2 *)(unaff_x25 + 0x4d0) != pxVar33);
    pxVar33 = (xunknown2 *)(unaff_x25 + 0x8f6);
    iVar25 = 0;
    do {
      *pxVar33 = 0xfff;
      pxVar33[4] = 0x3fff;
      pxVar33[8] = *(xunknown2 *)((int8)puVar51 + iVar25);
      pxVar33 = pxVar33 + 1;
      iVar25 = iVar25 + 2;
    } while (iVar25 != 8);
    *(uint2 *)(unaff_x25 + 0x916) = *puVar52;
    *(uint2 *)(unaff_x25 + 0x918) = puVar52[1];
    *(uint2 *)(unaff_x25 + 0x91a) = puVar52[2];
    if ((uint4)*puVar51 == (uint4)puVar51[1]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      xVar19 = 0;
    }
    else {
      uVar2 = *puVar52;
      uVar37 = (uint8)uVar2;
      if (uVar2 == 0) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar20 = (uint4)puVar51[1] - (uint4)*puVar51;
        uVar43 = -(uint8)(uVar20 >> 0x1f);
        uVar30 = uVar43 & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        if ((int8)uVar43 < 0) {
          iVar40 = 0;
          if (uVar37 != 0) {
            iVar40 = (int4)((int8)(uVar30 - (int8)(((int4)(uVar2 + 1) >> 1) + -1)) / (int8)uVar37);
          }
        }
        else {
          iVar40 = 0;
          if (uVar37 != 0) {
            iVar40 = (int4)(((uVar2 >> 1) + uVar30) / uVar37);
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar40 != 0x7fffffff) {
          func_0x00011d3c1460(iVar40 < 0x7fc01);
          xVar19 = 0xfe00;
          if (-0x80000 < iVar40) {
            if (0x7fc00 < iVar40) {
              iVar40 = 0x7fc00;
            }
            xVar19 = (xunknown2)(((uint8)(iVar40 + 0x200) << 0x26) >> 0x30);
          }
          goto code_r0x00011d25a530;
        }
      }
      func_0x00011d3c1460(1);
      xVar19 = 0x1ff;
    }
code_r0x00011d25a530:
    *(xunknown2 *)(unaff_x25 + 0x90e) = xVar19;
    iVar25 = 2;
    do {
      uVar20 = (uint4)*(uint2 *)((int8)puVar51 + iVar25 + 2);
      if (*(uint2 *)((int8)puVar51 + iVar25) == uVar20) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        xVar19 = 0;
      }
      else {
        uVar21 = (uint4)*(uint2 *)((int8)puVar52 + iVar25 + -2);
        if (uVar21 == *(uint2 *)((int8)puVar52 + iVar25)) {
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
        }
        else {
          uVar20 = uVar20 - *(uint2 *)((int8)puVar51 + iVar25);
          iVar40 = *(uint2 *)((int8)puVar52 + iVar25) - uVar21;
          if (iVar40 < 1) {
            uVar37 = -(uint8)(-uVar20 >> 0x1f);
            uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar24 = (int8)-iVar40;
            if ((int8)uVar37 < 0) {
              iVar42 = 0;
              if (iVar24 != 0) {
                iVar42 = (int4)((int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar24);
              }
            }
            else {
              iVar42 = 0;
              if (iVar24 != 0) {
                iVar42 = (int4)((int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar24);
              }
            }
          }
          else {
            uVar37 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar43 = (uint8)iVar40;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              iVar42 = 0;
              if (uVar43 != 0) {
                iVar42 = (int4)((int8)(uVar37 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar43);
              }
            }
            else {
              iVar42 = 0;
              if (uVar43 != 0) {
                iVar42 = (int4)((uVar37 + (int8)(iVar40 >> 1)) / uVar43);
              }
            }
          }
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
          if (iVar42 != 0x7fffffff) {
            func_0x00011d3c1460(iVar42 < 0x7fc01);
            xVar19 = 0xfe00;
            if (-0x80000 < iVar42) {
              if (0x7fc00 < iVar42) {
                iVar42 = 0x7fc00;
              }
              xVar19 = (xunknown2)(((uint8)(iVar42 + 0x200) << 0x26) >> 0x30);
            }
            goto code_r0x00011d25a600;
          }
        }
        func_0x00011d3c1460(1);
        xVar19 = 0x1ff;
      }
code_r0x00011d25a600:
      *(xunknown2 *)(unaff_x25 + iVar25 + 0x90e) = xVar19;
      iVar25 = iVar25 + 2;
    } while (iVar25 != 8);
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
  pxVar33 = (xunknown2 *)(unaff_x25 + 0x13f2);
  do {
    pxVar31 = pxVar33 + 1;
    *pxVar33 = 0;
    pxVar33 = pxVar31;
  } while (pxVar31 != (xunknown2 *)(unaff_x25 + 0x1434));
  *(xunknown4 *)(unaff_x25 + 0x1434) = 0;
  *(xunknown4 *)(unaff_x25 + 0x1438) = 0;
  *(xunknown2 *)(unaff_x25 + 0x143c) = 0;
  pxVar33 = (xunknown2 *)(unaff_x25 + 0x143e);
  do {
    pxVar31 = pxVar33 + 1;
    *pxVar33 = 0;
    pxVar33 = pxVar31;
  } while ((xunknown2 *)(unaff_x25 + 0x1480) != pxVar31);
  *(xunknown4 *)(unaff_x25 + 0x1480) = 0;
  *(xunknown4 *)(unaff_x25 + 0x1484) = 0;
  *(xunknown2 *)(unaff_x25 + 0x1488) = 0;
  pxVar33 = (xunknown2 *)(unaff_x25 + 0x148a);
  do {
    pxVar31 = pxVar33 + 1;
    *pxVar33 = 0;
    pxVar33 = pxVar31;
  } while ((xunknown2 *)(unaff_x25 + 0x14cc) != pxVar31);
  iVar25 = *(int8 *)(unaff_x21 + 0xae8);
  *(uint4 *)(unaff_x25 + 0x14d0) = (uint4)*(uint2 *)(iVar25 + 0x17c20);
  *(xunknown4 *)(unaff_x25 + 0x14d4) = 1;
  *(uint4 *)(unaff_x25 + 0x14d8) = (uint4)*(uint2 *)(iVar25 + 0x17c22);
  *(char *)(unaff_x25 + 0x1580) = (char)*(xunknown2 *)(iVar25 + 0x17c24);
  *(char *)(unaff_x25 + 0x1581) = (char)*(xunknown2 *)(iVar25 + 0x17c26);
  *(char *)(unaff_x25 + 0x1582) = (char)*(xunknown2 *)(iVar25 + 0x17c28);
  *(char *)(unaff_x25 + 0x1583) = (char)*(xunknown2 *)(iVar25 + 0x17c2a);
  *(uint4 *)(unaff_x25 + 0x1584) = (uint4)*(uint2 *)(iVar25 + 0x17c2c);
  *(xunknown4 *)(unaff_x25 + 0x1588) = 0x3ff03ff;
  *(xunknown2 *)(unaff_x25 + 0x158c) = 0x3ff;
  iVar18 = 0;
  piVar38 = (int2 *)(unaff_x25 + 0x14de);
  do {
    *piVar38 = iVar18;
    iVar18 = iVar18 + 0x20;
    piVar38 = piVar38 + 1;
  } while (iVar18 != 800);
  iVar18 = 0;
  piVar38 = (int2 *)(unaff_x25 + 0x1514);
  do {
    *piVar38 = iVar18;
    iVar18 = iVar18 + 0x20;
    piVar38 = piVar38 + 1;
  } while (iVar18 != 800);
  iVar18 = 0;
  piVar38 = (int2 *)(unaff_x25 + 0x154a);
  do {
    *piVar38 = iVar18;
    iVar18 = iVar18 + 0x20;
    piVar38 = piVar38 + 1;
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
      xVar15 = *(xunknown1 *)(iRam000000011d25daf8 + (int8)(int4)(uint4)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424 + 0x3fe)
      ;
      iVar24 = (uint8)*(uint1 *)(unaff_x19 + 0x1ce) * 0x424;
      iVar25 = iVar24 + 0x400 + iRam000000011d25daf8;
      iVar24 = iVar24 + 0x412 + iRam000000011d25daf8;
    }
    else {
      xVar15 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0xc542);
      iVar24 = iRam000000011d25da38;
      iVar25 = iRam000000011d25da40;
    }
    *(xunknown1 *)(unaff_x25 + 0x1590) = xVar15;
    iVar36 = 0;
    do {
      iVar46 = iVar36 + 6;
      pxVar33 = (xunknown2 *)(unaff_x25 + 0x1592 + iVar36);
      do {
        *pxVar33 = (int2)((int8)((int8)*(int2 *)(iVar24 + iVar36) * (uint8)in_stack_00000080._4_4_ +
                                 (int8)*(int2 *)(iVar25 + iVar36) * (in_stack_00000080 & 0xffffffff) + 0x40000000) >>
                         0x1f);
        iVar36 = iVar36 + 2;
        pxVar33 = pxVar33 + 1;
      } while (iVar36 != iVar46);
    } while (iVar36 != 0x12);
    xVar19 = 0x3ff;
  }
  *(xunknown2 *)(unaff_x25 + 0x15a4) = xVar19;
  *(xunknown2 *)(unaff_x25 + 0x15a6) = xVar19;
  *(xunknown2 *)(unaff_x25 + 0x15a8) = xVar19;
  *(xunknown2 *)(unaff_x25 + 0x15aa) = xVar19;
  *(xunknown2 *)(unaff_x25 + 0x15ac) = xVar19;
  *(xunknown2 *)(unaff_x25 + 0x15ae) = xVar19;
  cVar16 = func_0x00011d3c8080(*(xunknown1 *)(unaff_x19 + 8));
  if (cVar16 == '\0') {
    if (*(char *)(unaff_x19 + 0xa73) == '\0') {
      pxVar33 = pxRam000000011d25da48;
    }
    else {
      cVar16 = *(char *)(unaff_x19 + 0x1e);
      if (*(char *)(unaff_x19 + 10) == '\0') {
        if (cVar16 == '\0') {
          pxVar33 = pxRam000000011d25da60;
        }
        else if (cVar16 == '\x01') {
          pxVar33 = pxRam000000011d25da68;
        }
        else {
          func_0x00011d3c1460(cVar16 == '\x02',cVar16,xRam000000011d25dd08,0xd8b);
          pxVar33 = pxRam000000011d25da70;
        }
      }
      else if (cVar16 == '\x01') {
        pxVar33 = pxRam000000011d25da50;
      }
      else {
        func_0x00011d3c1460(cVar16 == '\0',cVar16,xRam000000011d25dd08,0xd7c);
        pxVar33 = pxRam000000011d25da58;
      }
    }
    *(xunknown2 *)(unaff_x25 + 0x15b0) = *pxVar33;
    *(xunknown2 *)(unaff_x25 + 0x15b2) = pxVar33[1];
    *(xunknown2 *)(unaff_x25 + 0x15b4) = pxVar33[2];
    iVar18 = pxVar33[4];
    iVar6 = pxVar33[5];
    iVar7 = pxVar33[6];
    iVar8 = pxVar33[7];
    iVar9 = pxVar33[8];
    if (*(uint1 *)(unaff_x19 + 0x12) < 0x15) {
      UNRECOVERED_JUMPTABLE =
           (code *)((int8)*(int2 *)(iRam000000011d25dd10 + (uint8)*(uint1 *)(unaff_x19 + 0x12) * 2) * 4 + 0x11d25bee8)
      ;
                    /* WARNING: Could not recover jumptable at 0x00011d25bee4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE,0x11d25bee8,*(int8 *)(unaff_x21 + 0xae8) + 0x16000);
      return;
    }
    iVar40 = 0x80;
    if (*(uint1 *)(unaff_x19 + 0xe) < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d25be0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d25dd18 + (uint8)*(uint1 *)(unaff_x19 + 0xe) * 2) * 4 + 0x11d25be10))();
      return;
    }
    cVar16 = *(char *)(unaff_x19 + 0x2c);
    if (cVar16 == '\x01') {
      iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0c);
    }
    else if (cVar16 == '\0') {
      cVar16 = *(char *)(unaff_x19 + 0x13);
      if (cVar16 == '\x01') {
        iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b00);
      }
      else if (cVar16 == '\0') {
        iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17afe);
      }
      else if (cVar16 == '\x03') {
        iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b04);
      }
      else if (cVar16 == '\x04') {
        iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b06);
      }
      else {
        iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b02);
      }
    }
    else if (cVar16 == '\x02') {
      iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b08);
    }
    else if (cVar16 == '\x11') {
      iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0a);
    }
    if ((*(char *)(unaff_x19 + 0x2a) == '4' || *(char *)(unaff_x19 + 0x2a) == 'I') &&
       (*(char *)(unaff_x19 + 0xa72) == '\b')) {
      iVar40 = (int4)*(int2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17b0e);
    }
    *(int2 *)(unaff_x25 + 0x15b6) = (int2)(iVar40 * (int2)pxVar33[3] >> 7);
    *(int2 *)(unaff_x25 + 0x15b8) = (int2)(iVar40 * iVar18 >> 7);
    *(int2 *)(unaff_x25 + 0x15ba) = (int2)(iVar40 * iVar6 >> 7);
    *(int2 *)(unaff_x25 + 0x15bc) = (int2)(iVar40 * iVar7 >> 7);
    *(int2 *)(unaff_x25 + 0x15be) = (int2)(iVar40 * iVar8 >> 7);
    *(int2 *)(unaff_x25 + 0x15c0) = (int2)(iVar40 * iVar9 >> 7);
  }
  else {
    uVar20 = *(uint1 *)(unaff_x19 + 0x11) - 1 & 0xff;
    if (uVar20 < 4) {
      pxVar33 = *(xunknown2 **)(iRam000000011d25dd00 + (uint8)uVar20 * 8);
    }
    else {
      pxVar33 = pxRam000000011d25da48;
    }
    *(xunknown2 *)(unaff_x25 + 0x15b0) = *pxVar33;
    *(xunknown2 *)(unaff_x25 + 0x15b2) = pxVar33[1];
    *(xunknown2 *)(unaff_x25 + 0x15b4) = pxVar33[2];
    *(xunknown2 *)(unaff_x25 + 0x15b6) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15b8) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15ba) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15bc) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15be) = 0;
    *(xunknown2 *)(unaff_x25 + 0x15c0) = 0;
  }
  *(xunknown1 *)(unaff_x25 + 0x15c2) = 0;
  iVar25 = *(int8 *)(unaff_x21 + 0xae8);
  *(char *)(unaff_x25 + 0x15c3) = (char)*(xunknown2 *)(iVar25 + 0x144ac);
  if (((*(uint2 *)(iVar25 + 0xc140) & 8) == 0 && *(int8 *)(unaff_x19 + 0xad8) != 0) &&
     (*(int8 *)(*(int8 *)(unaff_x19 + 0xad8) + 0x20) != 0)) {
    *(xunknown1 *)(unaff_x25 + 0x15c4) = 1;
code_r0x00011d25ad40:
    if (*(char *)(unaff_x19 + 0xa73) == '\0') {
code_r0x00011d25bb0c:
      xVar19 = 0x3ff;
      xVar35 = 0x100;
      xVar39 = 0;
      goto code_r0x00011d25b7a8;
    }
    if (*(char *)(unaff_x19 + 0x1e) == '\x01') {
code_r0x00011d25b79c:
      xVar19 = 0x3ac;
      xVar35 = 0xdc;
      xVar39 = 0x40;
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
      iVar18 = *(int2 *)(unaff_x19 + 0x1da);
      if (iVar18 < 0x100) {
        if (iVar18 < 0xab) {
          xVar19 = 899;
          if (0x54 < iVar18) {
            xVar19 = 0x36a;
          }
          xVar35 = 0x100;
          xVar39 = 0;
        }
        else {
          xVar19 = 0x352;
          xVar35 = 0x100;
          xVar39 = 0;
        }
      }
      else {
        xVar19 = 0x339;
        xVar35 = 0x100;
        xVar39 = 0;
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
          xVar35 = 0xdc;
          xVar39 = 0x40;
        }
        else {
          xVar19 = 0x318;
          xVar35 = 0xdc;
          xVar39 = 0x40;
        }
      }
      else {
        xVar19 = 0x302;
        xVar35 = 0xdc;
        xVar39 = 0x40;
      }
    }
code_r0x00011d25b7a8:
    *(xunknown2 *)(unaff_x25 + 0x15c6) = xVar39;
    *(xunknown2 *)(unaff_x25 + 0x15c8) = xVar35;
    *(xunknown2 *)(unaff_x25 + 0x15ca) = xVar19;
    if (*(char *)(unaff_x19 + 0xa73) == '\0') goto code_r0x00011d25b7bc;
code_r0x00011d25ad7c:
    iVar18 = func_0x00011d3cac40(*(xunknown1 *)(unaff_x19 + 0x16));
    if (iVar18 == 0) goto code_r0x00011d25b7bc;
    uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x15ca) - (uint4)*(uint2 *)(unaff_x25 + 0x15c6) & 0xffff;
    xVar19 = 0;
    if (uVar20 != 0) {
      xVar19 = (xunknown2)
               ((int4)((uVar20 - 1) + (uint4)*(uint2 *)(unaff_x25 + 0x15c8) * (uVar20 - (int4)iVar18)) / (int4)uVar20)
      ;
    }
    *(xunknown2 *)(unaff_x25 + 0x15c8) = xVar19;
    *(uint2 *)(unaff_x25 + 0x15c6) = *(uint2 *)(unaff_x25 + 0x15c6) + iVar18;
    *(xunknown2 *)(unaff_x25 + 0x15cc) = 0;
    cVar16 = *(char *)(unaff_x20 + 0xc);
  }
  if (cVar16 != '\0') {
    uVar20 = *(uint4 *)(unaff_x19 + 0xa74);
    goto joined_r0x00011d25b6e4;
  }
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar15 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17400);
    }
    else {
      xVar15 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17428);
    }
    *(xunknown1 *)(unaff_x25 + 0x15d0) = xVar15;
    *(char *)(unaff_x25 + 0x15d1) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17402);
    iVar25 = iRam000000011d25daa0;
    puVar52 = puRam000000011d25da98;
    puVar51 = puRam000000011d25da90;
  }
  else {
    iVar25 = *(int8 *)(unaff_x21 + 0xae8);
    if (*(uint4 *)(unaff_x19 + 0xa74) - 1 < 5) {
      *(char *)(unaff_x25 + 0x15d0) = (char)*(xunknown2 *)(iVar25 + 0x139e8);
      xVar15 = (xunknown1)*(xunknown2 *)(iVar25 + 0x139ea);
    }
    else {
      *(char *)(unaff_x25 + 0x15d0) = (char)*(xunknown2 *)(iVar25 + 0x139c0);
      xVar15 = (xunknown1)*(xunknown2 *)(iVar25 + 0x139c2);
    }
    *(xunknown1 *)(unaff_x25 + 0x15d1) = xVar15;
    iVar25 = iRam000000011d25da88;
    puVar52 = puRam000000011d25da80;
    puVar51 = puRam000000011d25da78;
  }
  iVar24 = 0;
  do {
    *(xunknown2 *)(unaff_x25 + iVar24 + 0x15d2) = *(xunknown2 *)(iVar25 + iVar24);
    iVar24 = iVar24 + 2;
  } while (iVar24 != 0x12);
  *(char *)(unaff_x25 + 0x15e4) = (char)*puVar52;
  *(char *)(unaff_x25 + 0x15e5) = (char)puVar52[1];
  *(char *)(unaff_x25 + 0x15e6) = (char)puVar52[2];
  *(char *)(unaff_x25 + 0x15e7) = (char)puVar52[3];
  *(uint2 *)(unaff_x25 + 0x15f0) = *puVar51;
  *(uint2 *)(unaff_x25 + 0x15f2) = puVar51[1];
  *(uint2 *)(unaff_x25 + 0x15f4) = puVar51[2];
  if ((uint4)*puVar52 == (uint4)puVar52[1]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar19 = 0;
  }
  else {
    uVar2 = *puVar51;
    uVar37 = (uint8)uVar2;
    if (uVar2 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar20 = (uint4)puVar52[1] - (uint4)*puVar52;
      uVar43 = -(uint8)(uVar20 >> 0x1f);
      uVar30 = uVar43 & 0xffff000000000000 | (uint8)uVar20 << 0x10;
      if ((int8)uVar43 < 0) {
        iVar40 = 0;
        if (uVar37 != 0) {
          iVar40 = (int4)((int8)(uVar30 - (int8)(((int4)(uVar2 + 1) >> 1) + -1)) / (int8)uVar37);
        }
      }
      else {
        iVar40 = 0;
        if (uVar37 != 0) {
          iVar40 = (int4)(((uVar2 >> 1) + uVar30) / uVar37);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar40 != 0x7fffffff) {
        func_0x00011d3c1460(iVar40 < 0x7fc01);
        xVar19 = 0xfe00;
        if (-0x80000 < iVar40) {
          if (0x7fc00 < iVar40) {
            iVar40 = 0x7fc00;
          }
          xVar19 = (xunknown2)(((uint8)(iVar40 + 0x200) << 0x26) >> 0x30);
        }
        goto code_r0x00011d25af1c;
      }
    }
    func_0x00011d3c1460(1);
    xVar19 = 0x1ff;
  }
code_r0x00011d25af1c:
  *(xunknown2 *)(unaff_x25 + 0x15e8) = xVar19;
  uVar37 = 0;
  if ((uint4)puVar52[1] != (uint4)puVar52[2]) {
    if ((uint4)*puVar51 == (uint4)puVar51[1]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)puVar52[2] - (uint4)puVar52[1];
      iVar40 = (uint4)puVar51[1] - (uint4)*puVar51;
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,3,6);
  *(xunknown2 *)(unaff_x25 + 0x15ea) = xVar19;
  uVar37 = 0;
  if ((uint4)puVar52[2] != (uint4)puVar52[3]) {
    if ((uint4)puVar51[1] == (uint4)puVar51[2]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)puVar52[3] - (uint4)puVar52[2];
      iVar40 = (uint4)puVar51[2] - (uint4)puVar51[1];
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,3,6);
  *(xunknown2 *)(unaff_x25 + 0x15ec) = xVar19;
  uVar37 = 0;
  if ((uint4)puVar52[3] != (uint4)puVar52[4]) {
    if ((uint4)puVar51[2] == (uint4)puVar51[3]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)puVar52[4] - (uint4)puVar52[3];
      iVar40 = (uint4)puVar51[3] - (uint4)puVar51[2];
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,3,6);
  *(xunknown2 *)(unaff_x25 + 0x15ee) = xVar19;
  iVar18 = *(int2 *)(unaff_x19 + 0x1fa);
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar15 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17506);
    }
    else {
      xVar15 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17508);
    }
    *(xunknown1 *)(unaff_x25 + 0x15f6) = xVar15;
    func_0x00011d2629b0(xRam000000011d25dd28,9,(int8)iVar18,&xStack0000000000000088);
  }
  else {
    *(char *)(unaff_x25 + 0x15f6) = (char)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x13a9a);
    func_0x00011d2629b0(xRam000000011d25dd20,7,(int8)iVar18,&xStack0000000000000088);
  }
  uVar21 = xStack0000000000000088._4_4_;
  uVar20 = (uint4)xStack0000000000000088;
  if ((*(char *)(unaff_x19 + 0xa71) == '\0') || ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) != 0)) {
    xVar32 = 0;
    *(char *)(unaff_x25 + 0x15f7) =
         (char)((uint8)*in_stack_00000098 * (uint8)xStack0000000000000088._4_4_ +
                (uint8)(uint4)xStack0000000000000088 * (uint8)*in_stack_00000090 + 0x40000000 >> 0x1f);
    uVar37 = (uint8)in_stack_00000098[1] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[1] + 0x40000000 >> 0x1f;
    *(int2 *)(unaff_x25 + 0x15f8) = (int2)uVar37;
    uVar43 = (uint8)in_stack_00000098[2] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[2] + 0x40000000 >> 0x1f;
    *(int2 *)(unaff_x25 + 0x15fa) = (int2)uVar43;
    *(int2 *)(unaff_x25 + 0x15fc) =
         (int2)((uint8)in_stack_00000098[3] * (uint8)xStack0000000000000088._4_4_ +
                (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[3] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x25 + 0x15fe) =
         (int2)((uint8)in_stack_00000098[4] * (uint8)xStack0000000000000088._4_4_ +
                (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[4] + 0x40000000 >> 0x1f);
    uStack0000000000000070 =
         (uint4)((uint8)in_stack_00000098[5] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[5] + 0x40000000 >> 0x1f) & 0xffff;
    uVar30 = (uint8)in_stack_00000098[6] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[6] + 0x40000000 >> 0x1f;
    uVar54 = uVar30 & 0xffff;
    uVar13 = (uint8)in_stack_00000098[7] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[7] + 0x40000000 >> 0x1f;
    uVar53 = uVar13 & 0xffff;
    uVar14 = (uint8)in_stack_00000098[8] * (uint8)xStack0000000000000088._4_4_ +
             (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[8] + 0x40000000 >> 0x1f;
    uVar49 = uVar14 & 0xffff;
    uVar2 = in_stack_00000098[9];
    uVar3 = in_stack_00000090[9];
    *(int2 *)(unaff_x25 + 0x1608) = (int2)uVar30;
    *(int2 *)(unaff_x25 + 0x160a) = (int2)uVar13;
    *(int2 *)(unaff_x25 + 0x160c) = (int2)uVar14;
    if (((uint4)uVar37 & 0xffff) != ((uint4)uVar43 & 0xffff)) {
      xVar32 = func_0x00011d253650(0,uVar54);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1600) = xVar19;
    xVar32 = 0;
    if (*(int2 *)(unaff_x25 + 0x15fa) != *(int2 *)(unaff_x25 + 0x15fc)) {
      xVar32 = func_0x00011d253650(uVar54,uVar53);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1602) = xVar19;
    xVar32 = 0;
    if (*(int2 *)(unaff_x25 + 0x15fc) != *(int2 *)(unaff_x25 + 0x15fe)) {
      xVar32 = func_0x00011d253650(uVar53,uVar49);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1604) = xVar19;
    xVar32 = 0;
    if (*(uint2 *)(unaff_x25 + 0x15fe) != uStack0000000000000070) {
      xVar32 = func_0x00011d253650(uVar49,(uint8)uVar2 * (uint8)uVar21 + (uint8)uVar20 * (uint8)uVar3 + 0x40000000 >>
                                          0x1f & 0xffff);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)(unaff_x25 + 0x1606) = xVar19;
  }
  else {
    iVar25 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x15f7) = (char)*(xunknown2 *)(iVar25 + 0x1750a);
    *(xunknown2 *)(unaff_x25 + 0x15f8) = *(xunknown2 *)(iVar25 + 0x1750c);
    *(xunknown2 *)(unaff_x25 + 0x15fa) = *(xunknown2 *)(iVar25 + 0x1750e);
    *(xunknown2 *)(unaff_x25 + 0x15fc) = *(xunknown2 *)(iVar25 + 0x17510);
    *(xunknown2 *)(unaff_x25 + 0x15fe) = *(xunknown2 *)(iVar25 + 0x17512);
  }
  *(xunknown1 *)(unaff_x25 + 0x160e) = 0;
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar15 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x17640);
    }
    else {
      xVar15 = (xunknown1)*(xunknown2 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x1767e);
    }
    *(xunknown1 *)(unaff_x25 + 0x1618) = xVar15;
    iVar25 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x1619) = (char)*(xunknown2 *)(iVar25 + 0x17642);
    *(char *)(unaff_x25 + 0x161a) = (char)*(xunknown2 *)(iVar25 + 0x17644);
    *(char *)(unaff_x25 + 0x161b) = (char)*(xunknown2 *)(iVar25 + 0x17646);
    *(char *)(unaff_x25 + 0x161d) = (char)*(xunknown2 *)(iVar25 + 0x17648);
    uVar2 = *(uint2 *)(iVar25 + 0x1764a);
    *(uint2 *)(unaff_x25 + 0x161e) = uVar2;
    uVar3 = *(uint2 *)(iVar25 + 0x17652);
    *(uint2 *)(unaff_x25 + 0x1626) = uVar3;
    *(xunknown2 *)(unaff_x25 + 0x1628) = *(xunknown2 *)(iVar25 + 0x17654);
    *(xunknown2 *)(unaff_x25 + 0x162a) = *(xunknown2 *)(iVar25 + 0x17656);
    *(xunknown2 *)(unaff_x25 + 0x162c) = *(xunknown2 *)(iVar25 + 0x17658);
    *(xunknown2 *)(unaff_x25 + 0x162e) = *(xunknown2 *)(iVar25 + 0x1765a);
    *(xunknown2 *)(unaff_x25 + 0x1638) = *(xunknown2 *)(iVar25 + 0x17664);
    *(xunknown2 *)(unaff_x25 + 0x1640) = *(xunknown2 *)(iVar25 + 0x1766c);
    *(xunknown2 *)(unaff_x25 + 0x1642) = *(xunknown2 *)(iVar25 + 0x1766e);
    *(xunknown2 *)(unaff_x25 + 0x1644) = *(xunknown2 *)(iVar25 + 0x17670);
    *(xunknown2 *)(unaff_x25 + 0x1646) = *(xunknown2 *)(iVar25 + 0x17672);
    *(xunknown2 *)(unaff_x25 + 0x1648) = *(xunknown2 *)(iVar25 + 0x17674);
    puVar52 = puRam000000011d25dac8;
    puVar51 = puRam000000011d25dad8;
    puVar55 = puRam000000011d25dad0;
    puVar57 = puRam000000011d25dae0;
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
    iVar25 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x1619) = (char)*(xunknown2 *)(iVar25 + 0x13ba2);
    *(char *)(unaff_x25 + 0x161a) = (char)*(xunknown2 *)(iVar25 + 0x13ba4);
    *(char *)(unaff_x25 + 0x161b) = (char)*(xunknown2 *)(iVar25 + 0x13ba6);
    *(char *)(unaff_x25 + 0x161d) = (char)*(xunknown2 *)(iVar25 + 0x13ba8);
    uVar2 = *(uint2 *)(iVar25 + 0x13baa);
    *(uint2 *)(unaff_x25 + 0x161e) = uVar2;
    uVar3 = *(uint2 *)(iVar25 + 0x13bb2);
    *(uint2 *)(unaff_x25 + 0x1626) = uVar3;
    *(xunknown2 *)(unaff_x25 + 0x1628) = *(xunknown2 *)(iVar25 + 0x13bb4);
    *(xunknown2 *)(unaff_x25 + 0x162a) = *(xunknown2 *)(iVar25 + 0x13bb6);
    *(xunknown2 *)(unaff_x25 + 0x162c) = *(xunknown2 *)(iVar25 + 0x13bb8);
    *(xunknown2 *)(unaff_x25 + 0x162e) = *(xunknown2 *)(iVar25 + 0x13bba);
    *(xunknown2 *)(unaff_x25 + 0x1638) = *(xunknown2 *)(iVar25 + 0x13bc4);
    *(xunknown2 *)(unaff_x25 + 0x1640) = *(xunknown2 *)(iVar25 + 0x13bcc);
    *(xunknown2 *)(unaff_x25 + 0x1642) = *(xunknown2 *)(iVar25 + 0x13bce);
    *(xunknown2 *)(unaff_x25 + 0x1644) = *(xunknown2 *)(iVar25 + 0x13bd0);
    *(xunknown2 *)(unaff_x25 + 0x1646) = *(xunknown2 *)(iVar25 + 0x13bd2);
    *(xunknown2 *)(unaff_x25 + 0x1648) = *(xunknown2 *)(iVar25 + 0x13bd4);
    puVar52 = puRam000000011d25daa8;
    puVar51 = puRam000000011d25dab8;
    puVar55 = puRam000000011d25dab0;
    puVar57 = puRam000000011d25dac0;
  }
  *(uint2 *)(unaff_x25 + 0x1624) = puVar57[1];
  *(uint2 *)(unaff_x25 + 0x1634) = *puVar51;
  *(uint2 *)(unaff_x25 + 0x1636) = puVar51[2];
  *(uint2 *)(unaff_x25 + 0x163e) = puVar55[1];
  *(uint2 *)(unaff_x25 + 0x164e) = *puVar52;
  *(uint2 *)(unaff_x25 + 0x1650) = puVar52[2];
  uVar37 = 0;
  if ((uint4)uVar3 != (uint4)uVar2) {
    if ((uint4)*puVar57 == (uint4)puVar57[1]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)uVar2 - (uint4)uVar3;
      iVar40 = (uint4)puVar57[1] - (uint4)*puVar57;
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,6);
  *(xunknown2 *)(unaff_x25 + 0x1620) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x161e) != (uint4)*(uint2 *)(unaff_x25 + 0x1628)) {
    if ((uint4)puVar57[1] == (uint4)puVar57[2]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1628) - (uint4)*(uint2 *)(unaff_x25 + 0x161e);
      iVar40 = (uint4)puVar57[2] - (uint4)puVar57[1];
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,6);
  *(xunknown2 *)(unaff_x25 + 0x1622) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1640) != (uint4)*(uint2 *)(unaff_x25 + 0x1638)) {
    if ((uint4)*puVar55 == (uint4)puVar55[1]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1638) - (uint4)*(uint2 *)(unaff_x25 + 0x1640);
      iVar40 = (uint4)puVar55[1] - (uint4)*puVar55;
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,6);
  *(xunknown2 *)(unaff_x25 + 0x163a) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1638) != (uint4)*(uint2 *)(unaff_x25 + 0x1642)) {
    if ((uint4)puVar55[1] == (uint4)puVar55[2]) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1642) - (uint4)*(uint2 *)(unaff_x25 + 0x1638);
      iVar40 = (uint4)puVar55[2] - (uint4)puVar55[1];
      if (iVar40 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar40;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar43 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar30 = (uint8)iVar40;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar30;
          }
        }
        else {
          uVar37 = 0;
          if (uVar30 != 0) {
            uVar37 = (uVar43 + (int8)(iVar40 >> 1)) / uVar30;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,6);
  *(xunknown2 *)(unaff_x25 + 0x163c) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x162a) != (uint4)*(uint2 *)(unaff_x25 + 0x162c)) {
    if ((uint4)*puVar51 * 0x400 == (uint4)puVar51[1] * 0x400) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x162c) - (uint4)*(uint2 *)(unaff_x25 + 0x162a);
      uVar21 = (uint4)puVar51[1] * 0x400 + (uint4)*puVar51 * -0x400;
      if ((int4)uVar21 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)((-uVar21 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar43 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (int8)(uVar30 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar43;
          }
        }
        else {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (uVar30 + (int8)((int4)uVar21 >> 1)) / uVar43;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,1,7);
  *(xunknown2 *)(unaff_x25 + 0x1630) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x162c) != (uint4)*(uint2 *)(unaff_x25 + 0x162e)) {
    if ((uint4)puVar51[2] * 0x400 == (uint4)puVar51[3] * 0x400) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x162e) - (uint4)*(uint2 *)(unaff_x25 + 0x162c);
      uVar21 = (uint4)puVar51[3] * 0x400 + (uint4)puVar51[2] * -0x400;
      if ((int4)uVar21 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)((-uVar21 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar43 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (int8)(uVar30 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar43;
          }
        }
        else {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (uVar30 + (int8)((int4)uVar21 >> 1)) / uVar43;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,1,7);
  *(xunknown2 *)(unaff_x25 + 0x1632) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1644) != (uint4)*(uint2 *)(unaff_x25 + 0x1646)) {
    if ((uint4)*puVar52 * 0x400 == (uint4)puVar52[1] * 0x400) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1646) - (uint4)*(uint2 *)(unaff_x25 + 0x1644);
      uVar21 = (uint4)puVar52[1] * 0x400 + (uint4)*puVar52 * -0x400;
      if ((int4)uVar21 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)((-uVar21 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar43 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (int8)(uVar30 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar43;
          }
        }
        else {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (uVar30 + (int8)((int4)uVar21 >> 1)) / uVar43;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,1,7);
  *(xunknown2 *)(unaff_x25 + 0x164a) = xVar19;
  uVar37 = 0;
  if ((uint4)*(uint2 *)(unaff_x25 + 0x1646) != (uint4)*(uint2 *)(unaff_x25 + 0x1648)) {
    if ((uint4)puVar52[2] * 0x400 == (uint4)puVar52[3] * 0x400) {
      uVar37 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(unaff_x25 + 0x1648) - (uint4)*(uint2 *)(unaff_x25 + 0x1646);
      uVar21 = (uint4)puVar52[3] * 0x400 + (uint4)puVar52[2] * -0x400;
      if ((int4)uVar21 < 1) {
        uVar37 = -(uint8)(-uVar20 >> 0x1f);
        uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)(uVar43 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar37 = 0;
          if (iVar25 != 0) {
            uVar37 = (int8)((-uVar21 >> 1) + uVar43) / iVar25;
          }
        }
      }
      else {
        uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar43 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (int8)(uVar30 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar43;
          }
        }
        else {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (uVar30 + (int8)((int4)uVar21 >> 1)) / uVar43;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar37,1,7);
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
  iVar25 = (int8)*(int2 *)(unaff_x19 + 0x1fa);
  if ((uVar20 & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d25dd30,9,iVar25,&xStack0000000000000088);
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar15 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x144a6);
    }
    else {
      xVar15 = *(xunknown1 *)(*(int8 *)(unaff_x21 + 0xae8) + 0x144ae);
    }
    *(xunknown1 *)(unaff_x25 + 0x2518) = xVar15;
    iVar25 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar25 + 0x144a8);
    cVar16 = *(char *)(iVar25 + 0x144aa);
    *(char *)(unaff_x25 + 0x251a) = cVar16;
  }
  else if (*(char *)(unaff_x19 + 10) == '\0') {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      iVar24 = *(int8 *)(unaff_x21 + 0xae8);
      *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar24 + 0x12d82);
      *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar24 + 0x12d84);
      *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar24 + 0x12d86);
      func_0x00011d2629b0(xRam000000011d25dd48,7,iVar25,&xStack0000000000000088);
      cVar16 = *(char *)(unaff_x25 + 0x251a);
    }
    else {
      iVar24 = *(int8 *)(unaff_x21 + 0xae8);
      *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar24 + 0x12d8e);
      *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar24 + 0x12d84);
      *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar24 + 0x12d86);
      func_0x00011d2629b0(xRam000000011d25dd40,7,iVar25,&xStack0000000000000088);
      cVar16 = *(char *)(unaff_x25 + 0x251a);
    }
  }
  else {
    iVar24 = *(int8 *)(unaff_x21 + 0xae8);
    *(char *)(unaff_x25 + 0x2518) = (char)*(xunknown2 *)(iVar24 + 0x12d88);
    *(char *)(unaff_x25 + 0x2519) = (char)*(xunknown2 *)(iVar24 + 0x12d8a);
    *(char *)(unaff_x25 + 0x251a) = (char)*(xunknown2 *)(iVar24 + 0x12d8c);
    func_0x00011d2629b0(xRam000000011d25dd38,7,iVar25,&xStack0000000000000088);
    cVar16 = *(char *)(unaff_x25 + 0x251a);
  }
  uVar2 = *in_stack_00000090;
  uVar3 = *in_stack_00000098;
  uVar4 = in_stack_00000090[1];
  uVar5 = in_stack_00000098[1];
  iVar7 = (int2)((uint8)in_stack_00000098[2] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[2] + 0x40000000 >> 0x1f);
  iVar40 = (int4)iVar7;
  iVar8 = (int2)((uint8)in_stack_00000098[3] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[3] + 0x40000000 >> 0x1f);
  iVar42 = (int4)iVar8;
  iVar9 = (int2)((uint8)in_stack_00000098[4] * (uint8)xStack0000000000000088._4_4_ +
                 (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[4] + 0x40000000 >> 0x1f);
  iVar22 = (int4)iVar9;
  iVar10 = (int4)(int2)((uint8)in_stack_00000098[5] * (uint8)xStack0000000000000088._4_4_ +
                        (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[5] + 0x40000000 >> 0x1f);
  uVar43 = (uint8)in_stack_00000098[6] * (uint8)xStack0000000000000088._4_4_ +
           (uint8)(uint4)xStack0000000000000088 * (uint8)in_stack_00000090[6] + 0x40000000 >> 0x1f;
  uVar20 = (uint4)uVar43 & 0xffff;
  *(int2 *)(unaff_x25 + 0x2530) = (int2)uVar43;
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
  iVar11 = (int4)iVar18;
  iVar12 = (int4)iVar6;
  uVar37 = 0;
  if (cVar16 == '\0') {
    if (iVar11 != iVar12) {
      uVar37 = func_0x00011d253650();
    }
    xVar19 = func_0x00011d252ac0(uVar37,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2526) = xVar19;
    xVar32 = 0;
    if (iVar40 != iVar12) {
      xVar32 = func_0x00011d253650(*(xunknown2 *)(unaff_x25 + 0x2530),*(xunknown2 *)(unaff_x25 + 0x2532),iVar12,iVar40
                                  );
    }
    xVar19 = func_0x00011d252ac0(xVar32,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2528) = xVar19;
    uVar37 = 0;
    if (iVar40 != iVar42) {
      if ((uint4)*(uint2 *)(unaff_x25 + 0x2532) == (uint4)*(uint2 *)(unaff_x25 + 0x2534)) {
        uVar37 = 0x7fffffff;
      }
      else {
        uVar20 = iVar42 - iVar40;
        iVar40 = (uint4)*(uint2 *)(unaff_x25 + 0x2534) - (uint4)*(uint2 *)(unaff_x25 + 0x2532);
        if (iVar40 < 1) {
          uVar37 = -(uint8)(-uVar20 >> 0x1f);
          uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          iVar25 = (int8)-iVar40;
          if ((int8)uVar37 < 0) {
            uVar37 = 0;
            if (iVar25 != 0) {
              uVar37 = (int8)(uVar43 - (int8)(int4)((1U - iVar40 >> 1) - 1)) / iVar25;
            }
          }
          else {
            uVar37 = 0;
            if (iVar25 != 0) {
              uVar37 = (int8)(((uint4)-iVar40 >> 1) + uVar43) / iVar25;
            }
          }
        }
        else {
          uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar43 = (uint8)iVar40;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (int8)(uVar30 - (int8)(int4)((iVar40 + 1U >> 1) - 1)) / (int8)uVar43;
            }
          }
          else {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (uVar30 + (int8)(iVar40 >> 1)) / uVar43;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar37,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252a) = xVar19;
    xVar32 = 0;
    if (iVar42 != iVar22) {
      xVar32 = func_0x00011d253650(*(xunknown2 *)(unaff_x25 + 0x2534),*(xunknown2 *)(unaff_x25 + 0x2536),iVar42,iVar22
                                  );
    }
    xVar19 = func_0x00011d252ac0(xVar32,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252c) = xVar19;
    uVar2 = *(uint2 *)(unaff_x25 + 0x2536);
    uVar37 = 0;
    if (iVar22 != iVar10) {
      if (uVar2 == 0x3ff) {
        uVar37 = 0x7fffffff;
      }
      else {
        uVar20 = iVar10 - iVar22;
        iVar40 = 0x3ff - (uint4)uVar2;
        if (iVar40 == 0) {
          uVar21 = 0x7fffffff;
          if ((int4)uVar20 < 0) {
            uVar21 = 0x80000000;
          }
          uVar37 = (uint8)uVar21;
        }
        else if (iVar40 < 1) {
          uVar37 = -(uint8)(-uVar20 >> 0x1f);
          uVar30 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          uVar43 = (uint8)-iVar40;
          if ((int8)uVar37 < 0) {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (int8)(uVar30 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar43;
            }
          }
          else {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (uVar30 + (int8)(-iVar40 >> 1)) / uVar43;
            }
          }
        }
        else {
          uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar43 = (uint8)iVar40;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (int8)(uVar30 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar43;
            }
          }
          else {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (uVar30 + (int8)(iVar40 >> 1)) / uVar43;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar37,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252e) = xVar19;
    *(xunknown2 *)(unaff_x25 + 0x2538) = 0x3ff;
    *(xunknown2 *)(unaff_x25 + 0x253a) = 0;
    *(xunknown2 *)(unaff_x20 + 0x80) = 0;
    cVar16 = *(char *)(unaff_x19 + 0x2c);
  }
  else {
    if (iVar11 != iVar12) {
      if ((uVar43 & 0xffff) == 0) {
        uVar37 = 0x7fffffff;
      }
      else {
        uVar37 = -(uint8)((uint4)(iVar12 - iVar11) >> 0x1f);
        uVar30 = uVar37 & 0xffff000000000000 | (uint8)(uint4)(iVar12 - iVar11) << 0x10;
        uVar43 = uVar43 & 0xffff;
        if ((int8)uVar37 < 0) {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = (int8)(uVar30 - (int8)(((int4)(uVar20 + 1) >> 1) + -1)) / (int8)uVar43;
          }
        }
        else {
          uVar37 = 0;
          if (uVar43 != 0) {
            uVar37 = ((uVar20 >> 1) + uVar30) / uVar43;
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar37,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2526) = xVar19;
    uVar2 = *(uint2 *)(unaff_x25 + 0x2530);
    uVar37 = 0;
    if (iVar10 != iVar12) {
      if (uVar2 == 0x3ff) {
        uVar37 = 0x7fffffff;
      }
      else {
        uVar20 = iVar10 - iVar12;
        iVar10 = 0x3ff - (uint4)uVar2;
        if (iVar10 == 0) {
          uVar21 = 0x7fffffff;
          if ((int4)uVar20 < 0) {
            uVar21 = 0x80000000;
          }
          uVar37 = (uint8)uVar21;
        }
        else if (iVar10 < 1) {
          uVar37 = -(uint8)(-uVar20 >> 0x1f);
          uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          uVar30 = (uint8)-iVar10;
          if ((int8)uVar37 < 0) {
            uVar37 = 0;
            if (uVar30 != 0) {
              uVar37 = (int8)(uVar43 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar30;
            }
          }
          else {
            uVar37 = 0;
            if (uVar30 != 0) {
              uVar37 = (uVar43 + (int8)(-iVar10 >> 1)) / uVar30;
            }
          }
        }
        else {
          uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar43 = (uint8)iVar10;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (int8)(uVar30 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar43;
            }
          }
          else {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (uVar30 + (int8)(iVar10 >> 1)) / uVar43;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar37,7,3);
    *(xunknown2 *)(unaff_x25 + 0x2528) = xVar19;
    xVar32 = 0;
    if (iVar40 != iVar42) {
      xVar32 = func_0x00011d253650(0,*(xunknown2 *)(unaff_x25 + 0x2534),iVar40,iVar42);
    }
    xVar19 = func_0x00011d252ac0(xVar32,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252a) = xVar19;
    uVar2 = *(uint2 *)(unaff_x25 + 0x2534);
    uVar37 = 0;
    if (iVar42 != iVar22) {
      if (uVar2 == 0x3ff) {
        uVar37 = 0x7fffffff;
      }
      else {
        uVar20 = iVar22 - iVar42;
        iVar40 = 0x3ff - (uint4)uVar2;
        if (iVar40 == 0) {
          uVar21 = 0x7fffffff;
          if ((int4)uVar20 < 0) {
            uVar21 = 0x80000000;
          }
          uVar37 = (uint8)uVar21;
        }
        else if (iVar40 < 1) {
          uVar37 = -(uint8)(-uVar20 >> 0x1f);
          uVar43 = uVar37 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          uVar30 = (uint8)-iVar40;
          if ((int8)uVar37 < 0) {
            uVar37 = 0;
            if (uVar30 != 0) {
              uVar37 = (int8)(uVar43 - (int8)((int4)(uVar2 - 0x3fe) / 2 + -1)) / (int8)uVar30;
            }
          }
          else {
            uVar37 = 0;
            if (uVar30 != 0) {
              uVar37 = (uVar43 + (int8)(-iVar40 >> 1)) / uVar30;
            }
          }
        }
        else {
          uVar30 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar43 = (uint8)iVar40;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (int8)(uVar30 - (int8)((int4)(0x400 - (uint4)uVar2) / 2 + -1)) / (int8)uVar43;
            }
          }
          else {
            uVar37 = 0;
            if (uVar43 != 0) {
              uVar37 = (uVar30 + (int8)(iVar40 >> 1)) / uVar43;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar37,7,3);
    *(xunknown2 *)(unaff_x25 + 0x252c) = xVar19;
    *(xunknown2 *)(unaff_x25 + 0x252e) = xVar19;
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
