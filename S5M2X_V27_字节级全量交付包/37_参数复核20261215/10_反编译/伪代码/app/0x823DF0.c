
void F_823DF0(int8 param_1,xunknown4 *param_2,int8 param_3)

{
  code *UNRECOVERED_JUMPTABLE;
  xunknown4 *pxVar1;
  xunknown2 *pxVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  int2 iVar7;
  int2 iVar8;
  int2 iVar9;
  int2 iVar10;
  int4 iVar11;
  int4 iVar12;
  int4 iVar13;
  uint8 uVar14;
  uint8 uVar15;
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
  uint8 uVar29;
  xunknown4 *pxVar30;
  xunknown2 *pxVar31;
  xunknown8 xVar32;
  xunknown2 *pxVar33;
  int8 *piVar34;
  xunknown1 xVar35;
  xunknown2 xVar36;
  int8 iVar37;
  uint8 uVar38;
  int2 *piVar39;
  xunknown2 xVar40;
  int4 iVar41;
  xunknown4 *pxVar42;
  uint4 *puVar43;
  xunknown8 *pxVar44;
  int4 iVar45;
  uint8 uVar46;
  float4 *pfVar47;
  uint4 *puVar48;
  int8 iVar49;
  int8 iVar50;
  int8 iVar51;
  uint8 uVar52;
  int8 *piVar53;
  uint2 *puVar54;
  uint2 *puVar55;
  uint8 uVar56;
  uint8 uVar57;
  uint2 *puVar58;
  int8 *piVar59;
  uint2 *puVar60;
  float8 fVar61;
  float4 fVar62;
  float4 fVar63;
  float4 fVar64;
  float4 fVar65;
  float4 fVar66;
  uint4 uStack_40;
  uint4 uStack_30;
  uint4 uStack_2c;
  uint4 uStack_28;
  uint4 uStack_24;
  uint2 *puStack_20;
  uint2 *puStack_18;
  uint4 uStack_4;
  
  func_0x00011d262e50(*(xunknown2 *)(param_1 + 0x224),&uStack_30,0x100,0x200);
  xVar35 = 0;
  if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) >> 1 & 1) != 0) {
    xVar35 = *(xunknown1 *)(iRam000000011d25dae8 + 0xc540);
  }
  *(xunknown1 *)(param_2 + 0x94f) = xVar35;
  *(xunknown1 *)((int8)param_2 + 0x253d) = 0;
  *(char *)((int8)param_2 + 0x253e) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x17b28);
  *(bool *)(param_3 + 0xc) = *(int4 *)(param_1 + 0xa74) == 7;
  *(xunknown2 *)(param_2 + 1) = 0;
  *param_2 = 0;
  if (((*(uint4 *)(param_1 + 8) & 0xffff00) == 0) && (*(int4 *)(param_1 + 0xa74) != 7)) {
    *(xunknown2 *)((int8)param_2 + 6) = 0x109;
    *(xunknown2 *)(param_2 + 2) = 0x109;
    *(xunknown2 *)((int8)param_2 + 10) = 0x109;
  }
  else {
    *(xunknown2 *)((int8)param_2 + 6) = 0x100;
    *(xunknown2 *)(param_2 + 2) = 0x100;
    *(xunknown2 *)((int8)param_2 + 10) = 0x100;
  }
  uVar3 = *(uint2 *)(param_1 + 0x1da) - *(int2 *)(param_1 + 0x21a);
  if (-1 < *(int2 *)(param_1 + 0x21a)) {
    uVar3 = *(uint2 *)(param_1 + 0x1da);
  }
  xVar23 = 0x7ff;
  if ((((((uVar3 < 0x300) && (xVar23 = 0xa14, uVar3 < 0x2ab)) && (xVar23 = 0xcb2, uVar3 < 0x255)) &&
       ((xVar23 = 0xfff, uVar3 < 0x200 && (xVar23 = 0x1428, uVar3 < 0x1ab)))) && (xVar23 = 0x1965, uVar3 < 0x155)) &&
     (((xVar23 = 0x1fff, uVar3 < 0x100 && (xVar23 = 0x2850, uVar3 < 0xab)) && (xVar23 = 0x3fff, 0x54 < uVar3)))) {
    xVar23 = 0x32cb;
  }
  param_2[3] = xVar23;
  param_2[4] = 0x3fff;
  param_2[5] = xVar23;
  param_2[6] = 0x3fff;
  param_2[7] = xVar23;
  param_2[8] = 0x3fff;
  if (*(int4 *)(param_1 + 0xa74) == 7) {
    *(xunknown1 *)(param_3 + 0xe) = 0;
    *(xunknown1 *)(param_3 + 0x16) = 0;
    *(xunknown2 *)(param_3 + 0x18) = 0x400;
    *(xunknown2 *)(param_3 + 0x1a) = 0;
    *(xunknown2 *)(param_3 + 0x1c) = 0;
    *(xunknown2 *)(param_3 + 0x1e) = 0;
    *(xunknown2 *)(param_3 + 0x20) = 0x400;
    *(xunknown2 *)(param_3 + 0x22) = 0;
    *(xunknown2 *)(param_3 + 0x24) = 0;
    *(xunknown2 *)(param_3 + 0x26) = 0;
    *(xunknown2 *)(param_3 + 0x28) = 0x400;
    func_0x00011ca3625c(param_3 + 0x10,0,6);
  }
  else if ((*(int4 *)(param_1 + 0xa74) == 6) && (*(int2 *)(iRam000000011d25dae8 + 0xc7e0) != 0)) {
    puVar43 = &uStack_28;
    iVar41 = 0;
    iVar25 = *(int8 *)(param_1 + 0xac0);
    fVar66 = *(float4 *)(param_1 + 0xac8);
    pfVar47 = pfRam000000011d25daf0;
    puVar48 = puVar43;
    do {
      iVar24 = 0;
      fVar65 = *pfVar47;
      fVar64 = pfVar47[1];
      fVar63 = pfVar47[2];
      do {
        iVar37 = iVar25 + iVar24;
        fVar62 = (fVar65 * *(float4 *)(iVar25 + iVar24) + 0.0 + fVar64 * *(float4 *)(iVar37 + 0xc) +
                 *(float4 *)(iVar37 + 0x18) * fVar63) * fVar66;
        fVar61 = (float8)fVar62 * fRam000000011d25dd58;
        if (fVar62 < 0.0) {
          fVar61 = fVar61 - 0.5;
        }
        else {
          fVar61 = fVar61 + 0.5;
        }
        iVar22 = (int4)fVar61;
        *(int4 *)((int8)puVar48 + iVar24) = iVar22;
        iVar45 = -iVar22;
        if (-1 < iVar22) {
          iVar45 = iVar22;
        }
        if (iVar41 < iVar45) {
          iVar41 = iVar45;
        }
        iVar24 = iVar24 + 4;
      } while (iVar24 != 0xc);
      puVar48 = puVar48 + 3;
      pfVar47 = pfVar47 + 3;
    } while (pfRam000000011d25daf0 + 9 != pfVar47);
    *(xunknown1 *)(param_3 + 0xe) = 0;
    if (iVar41 < 0x1ffc1) {
      *(xunknown1 *)(param_3 + 0x16) = 0;
      iVar45 = 0x20;
      iVar41 = 6;
    }
    else if (iVar41 < 0x3ff81) {
      *(xunknown1 *)(param_3 + 0x16) = 1;
      iVar45 = 0x40;
      iVar41 = 7;
    }
    else if (iVar41 < 0x7ff01) {
      *(xunknown1 *)(param_3 + 0x16) = 2;
      iVar45 = 0x80;
      iVar41 = 8;
    }
    else if (iVar41 < 0xffe01) {
      *(xunknown1 *)(param_3 + 0x16) = 3;
      iVar45 = 0x100;
      iVar41 = 9;
    }
    else {
      *(xunknown1 *)(param_3 + 0x16) = 4;
      iVar45 = 0x200;
      iVar41 = 10;
    }
    pxVar33 = (xunknown2 *)(param_3 + 0x18);
    do {
      iVar25 = 0;
      pxVar31 = pxVar33;
      do {
        iVar22 = (int4)(iVar45 + puVar43[iVar25]) >> iVar41;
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
      puVar43 = puVar43 + 3;
    } while (&uStack_4 != puVar43);
    func_0x00011ca3625c(param_3 + 0x10,0,6);
  }
  else {
    uVar17 = *(uint1 *)(param_1 + 0x1ce);
    *(xunknown1 *)(param_3 + 0xe) = 1;
    if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) & 1) == 0) {
      iVar24 = (uint8)uVar17 * 0x424;
      xVar35 = *(xunknown1 *)(iRam000000011d25daf8 + (int8)(int4)(uint4)uVar17 * 0x424);
      iVar25 = iVar24 + 0x14 + iRam000000011d25daf8;
      iVar24 = iVar24 + 2 + iRam000000011d25daf8;
    }
    else {
      xVar35 = *(xunknown1 *)(iRam000000011d25dae8 + 0xc142);
      iVar25 = iRam000000011d25d9e0;
      iVar24 = iRam000000011d25d9e8;
    }
    *(xunknown1 *)(param_3 + 0x16) = xVar35;
    iVar37 = 0;
    do {
      iVar49 = iVar37 + 6;
      pxVar33 = (xunknown2 *)(param_3 + 0x18 + iVar37);
      do {
        *pxVar33 = (int2)((int8)((int8)*(int2 *)(iVar25 + iVar37) * (uint8)uStack_2c +
                                 (int8)*(int2 *)(iVar24 + iVar37) * (uint8)uStack_30 + 0x40000000) >> 0x1f);
        iVar37 = iVar37 + 2;
        pxVar33 = pxVar33 + 1;
      } while (iVar49 != iVar37);
    } while (iVar49 != 0x12);
    if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) & 1) == 0) {
      iVar24 = (uint8)uVar17 * 0x424;
      iVar25 = iVar24 + 0x2c + iRam000000011d25daf8;
      iVar24 = iVar24 + 0x26 + iRam000000011d25daf8;
    }
    else {
      iVar25 = iRam000000011d25d9f0;
      iVar24 = iRam000000011d25d9f8;
    }
    iVar37 = 0;
    do {
      *(int2 *)(param_3 + iVar37 + 0x10) =
           (int2)((int8)((int8)*(int2 *)(iVar25 + iVar37) * (uint8)uStack_2c +
                         (int8)*(int2 *)(iVar24 + iVar37) * (uint8)uStack_30 + 0x40000000) >> 0x1f);
      iVar49 = iRam000000011d25dae8;
      iVar37 = iVar37 + 2;
    } while (iVar37 != 6);
    if ((*(char *)(param_1 + 0xa73) == '\0') && (*(char *)(param_1 + 0x14) == '\x01')) {
      *(int2 *)(param_3 + 0x18) = *(int2 *)(param_3 + 0x18) + *(int2 *)(iRam000000011d25dae8 + 0x17ca0);
      *(int2 *)(param_3 + 0x1a) = *(int2 *)(param_3 + 0x1a) + *(int2 *)(iVar49 + 0x17ca2);
      *(int2 *)(param_3 + 0x1c) = *(int2 *)(param_3 + 0x1c) + *(int2 *)(iVar49 + 0x17ca4);
      *(int2 *)(param_3 + 0x1e) = *(int2 *)(param_3 + 0x1e) + *(int2 *)(iVar49 + 0x17ca6);
      *(int2 *)(param_3 + 0x20) = *(int2 *)(param_3 + 0x20) + *(int2 *)(iVar49 + 0x17ca8);
      *(int2 *)(param_3 + 0x22) = *(int2 *)(param_3 + 0x22) + *(int2 *)(iVar49 + 0x17caa);
      *(int2 *)(param_3 + 0x24) = *(int2 *)(param_3 + 0x24) + *(int2 *)(iVar49 + 0x17cac);
      *(int2 *)(param_3 + 0x26) = *(int2 *)(param_3 + 0x26) + *(int2 *)(iVar49 + 0x17cae);
      *(int2 *)(param_3 + 0x28) = *(int2 *)(param_3 + 0x28) + *(int2 *)(iVar49 + 0x17cb0);
      *(int2 *)(param_3 + 0x10) = *(int2 *)(param_3 + 0x10) + *(int2 *)(iVar49 + 0x17cb2);
      *(int2 *)(param_3 + 0x12) = *(int2 *)(param_3 + 0x12) + *(int2 *)(iVar49 + 0x17cb4);
      *(int2 *)(param_3 + 0x14) = *(int2 *)(param_3 + 0x14) + *(int2 *)(iVar49 + 0x17cb6);
    }
  }
  *(xunknown2 *)(param_3 + 0x2a) = 0x400;
  *(xunknown2 *)(param_3 + 0x36) = 0;
  *(xunknown2 *)(param_3 + 0x30) = 0;
  *(xunknown2 *)(param_3 + 0x2c) = 0x400;
  *(xunknown2 *)(param_3 + 0x38) = 0;
  *(xunknown2 *)(param_3 + 0x32) = 0;
  *(xunknown2 *)(param_3 + 0x2e) = 0x400;
  *(xunknown2 *)(param_3 + 0x3a) = 0;
  *(xunknown2 *)(param_3 + 0x34) = 0;
  *(xunknown1 *)(param_2 + 9) = 0x4d;
  *(xunknown1 *)((int8)param_2 + 0x25) = 0x96;
  *(xunknown1 *)((int8)param_2 + 0x26) = 0x1d;
  iVar25 = iRam000000011d25dae8;
  uVar20 = *(uint4 *)(param_1 + 0xa74);
  piVar53 = *(int8 **)(param_1 + 0xad8);
  if (uVar20 == 6) {
    if (*(int2 *)(iRam000000011d25dae8 + 0xc7e0) != 0) goto code_r0x00011d25ad04;
    if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) >> 3 & 1) == 0) {
code_r0x00011d25a1d0:
      if ((piVar53 == (int8 *)0x0) || (piVar53[4] == 0)) {
        cVar16 = *(char *)(param_1 + 0x2c);
        if (cVar16 == '\v') {
          *(xunknown1 *)(param_2 + 10) = 1;
          cVar16 = *(char *)(param_1 + 0x13);
          if (cVar16 == '\x01') {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25db58;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25db60;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25db68;
            param_2[0xc] = 0x1000d;
          }
          else if (cVar16 == '\0') {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25db40;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25db48;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25db50;
            param_2[0xc] = 0x1000c;
          }
          else if (cVar16 == '\x03') {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25db70;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25db78;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25db80;
            param_2[0xc] = 0x1000e;
          }
          else {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25db88;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25db90;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25db98;
            param_2[0xc] = 0x1000f;
          }
        }
        else if (cVar16 == '\x10') {
          *(xunknown1 *)(param_2 + 10) = 1;
          *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dba0;
          *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dba8;
          *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dbb0;
          param_2[0xc] = 0x10010;
        }
        else if (cVar16 == '\x0e') {
          *(xunknown1 *)(param_2 + 10) = 1;
          *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dbb8;
          *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dbc0;
          *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dbc8;
          param_2[0xc] = 0x10011;
        }
        else {
          *(char *)(param_2 + 10) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x17b20);
          uVar17 = *(uint1 *)(param_1 + 0x1ce);
          if (uVar17 == 9) {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc90;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc98;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dca0;
            param_2[0xc] = 0x10008;
          }
          else if (uVar17 < 10) {
            if (uVar17 == 2) {
              *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc00;
              *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc08;
              *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dc10;
              param_2[0xc] = 0x10002;
            }
            else if (uVar17 < 3) {
              if ((uVar17 == 0) || (uVar17 != 1)) {
code_r0x00011d25d8ac:
                *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dbd0;
                *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dbd8;
                *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dbe0;
                param_2[0xc] = 0x10000;
              }
              else {
                *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dbe8;
                *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dbf0;
                *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dbf8;
                param_2[0xc] = 0x10001;
              }
            }
            else if (uVar17 == 4) {
              *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc30;
              *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc38;
              *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dc40;
              param_2[0xc] = 0x10004;
            }
            else {
              if (3 < uVar17) {
                if (uVar17 == 7) goto code_r0x00011d25d844;
                goto code_r0x00011d25d8ac;
              }
              *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc18;
              *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc20;
              *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dc28;
              param_2[0xc] = 0x10003;
            }
          }
          else if (uVar17 == 0xf) {
code_r0x00011d25d844:
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc78;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc80;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dc88;
            param_2[0xc] = 0x10007;
          }
          else if (uVar17 < 0x10) {
            if (uVar17 == 10) {
              *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dca8;
              *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dcb0;
              *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dcb8;
              param_2[0xc] = 0x10009;
            }
            else {
              if (uVar17 != 0xc) goto code_r0x00011d25d8ac;
              *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dcc0;
              *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dcc8;
              *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dcd0;
              param_2[0xc] = 0x1000a;
            }
          }
          else if (uVar17 == 0x11) {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc60;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc68;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dc70;
            param_2[0xc] = 0x10006;
          }
          else if (uVar17 < 0x11) {
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dc48;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dc50;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dc58;
            param_2[0xc] = 0x10005;
          }
          else {
            if (uVar17 != 0x13) goto code_r0x00011d25d8ac;
            *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25dcd8;
            *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25dce0;
            *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25dce8;
            param_2[0xc] = 0x1000b;
          }
        }
      }
      else {
        *(char *)(param_2 + 10) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x17b20);
        iVar25 = piVar53[4];
        *(int8 *)(param_3 + 0x68) = iVar25;
        *(int8 *)(param_3 + 0x70) = iVar25 + 0x4cc4;
        *(int8 *)(param_3 + 0x78) = iVar25 + 0x9988;
        param_2[0xc] = (int4)piVar53[3];
      }
    }
    else {
      cVar16 = *pcRam000000011d25db00;
joined_r0x00011d25c0e4:
      if (cVar16 == '\0') goto code_r0x00011d25a1d0;
code_r0x00011d25c168:
      uVar17 = *puRam000000011d25db38;
code_r0x00011d25c180:
      *(char *)(param_2 + 10) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x17b20);
      *(xunknown8 *)(param_3 + 0x68) = xRam000000011d25db08;
      *(xunknown8 *)(param_3 + 0x70) = xRam000000011d25db18;
      *(xunknown8 *)(param_3 + 0x78) = xRam000000011d25db28;
      param_2[0xc] = (uint4)uVar17 << 0x18 | 0x10012;
    }
    iVar25 = iRam000000011d25dae8;
    if ((*(uint1 *)(param_1 + 0x1ce) & 0xf7) == 7) {
      *(xunknown2 *)((int8)param_2 + 0x2a) = *(xunknown2 *)(iRam000000011d25dae8 + 0x17b2a);
      *(char *)(param_2 + 0xb) = (char)*(xunknown2 *)(iVar25 + 0x17b2c);
      *(xunknown2 *)((int8)param_2 + 0x2e) = *(xunknown2 *)(iVar25 + 0x17b2e);
    }
    else {
      *(xunknown2 *)((int8)param_2 + 0x2a) = *(xunknown2 *)(iRam000000011d25dae8 + 0x17b22);
      *(char *)(param_2 + 0xb) = (char)*(xunknown2 *)(iVar25 + 0x17b24);
      *(xunknown2 *)((int8)param_2 + 0x2e) = *(xunknown2 *)(iVar25 + 0x17b26);
    }
  }
  else {
    if (uVar20 != 7) {
      if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) >> 3 & 1) != 0) {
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
          else if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) >> 3 & 1) != 0) {
            cVar16 = *pcRam000000011d25db00;
            goto joined_r0x00011d25c0e4;
          }
        }
        else if (*pcRam000000011d25db00 != '\0') goto code_r0x00011d25c168;
      }
      goto code_r0x00011d25a1d0;
    }
code_r0x00011d25ad04:
    *(xunknown1 *)(param_2 + 10) = 0;
    *(xunknown2 *)((int8)param_2 + 0x2a) = 0;
    *(xunknown1 *)(param_2 + 0xb) = 0x40;
    *(xunknown2 *)((int8)param_2 + 0x2e) = 0x4000;
    param_2[0xc] = 0x10012;
    *(xunknown8 *)(param_3 + 0x68) = 0;
    *(xunknown8 *)(param_3 + 0x70) = 0;
    *(xunknown8 *)(param_3 + 0x78) = 0;
  }
  if (((piVar53 != (int8 *)0x0) && (piVar53 != (int8 *)*piVar53)) && (*(int4 *)((int8)piVar53 + 0x1c) != 0)) {
    xVar23 = func_0x00011ca37a4c(0xb);
    piVar59 = piRam000000011d25dcf0;
    *(int4 *)((int8)piVar53 + 0x1c) = *(int4 *)((int8)piVar53 + 0x1c) + 1;
    piVar34 = (int8 *)*piVar59;
    if (piVar34 != piVar59 && piVar53 != piVar34) {
      piVar59 = (int8 *)*piVar34;
      while( true ) {
        pxVar44 = (xunknown8 *)piVar34[1];
        piVar59[1] = (int8)pxVar44;
        *pxVar44 = piVar59;
        *piVar34 = (int8)piVar34;
        piVar34[1] = (int8)piVar34;
        if ((*(int4 *)((int8)piVar34 + 0x1c) != 0) &&
           (iVar41 = *(int4 *)((int8)piVar34 + 0x1c) + -1, *(int4 *)((int8)piVar34 + 0x1c) = iVar41, iVar41 == 0)) {
          func_0x00011d2533a0();
        }
        piVar34 = piRam000000011d25dcf0;
        *(int4 *)(piRam000000011d25dcf0 + 2) = (int4)piRam000000011d25dcf0[2] + -1;
        if (piVar53 == piVar59 || piVar59 == piVar34) break;
        piVar34 = piVar59;
        piVar59 = (int8 *)*piVar59;
      }
    }
    func_0x00011ca36c9c(0xb,xVar23);
  }
  *(int8 **)(param_2 + 0xe) = piVar53;
  if (*(int4 *)(param_1 + 0xa74) == 6) {
    if (*(int2 *)(iRam000000011d25dae8 + 0xc7e0) == 0) goto code_r0x00011d25a278;
code_r0x00011d25abf8:
    *(xunknown2 *)(param_2 + 0x10) = 0x4d;
    *(xunknown2 *)((int8)param_2 + 0x42) = 0x96;
    *(xunknown2 *)(param_2 + 0x11) = 0x1d;
    *(xunknown2 *)((int8)param_2 + 0x46) = 0x1d5;
    *(xunknown2 *)(param_2 + 0x12) = 0x1ab;
    *(xunknown2 *)((int8)param_2 + 0x4a) = 0x80;
    *(xunknown2 *)(param_2 + 0x13) = 0x80;
    *(xunknown2 *)((int8)param_2 + 0x4e) = 0x195;
    *(xunknown2 *)(param_2 + 0x14) = 0x1eb;
    func_0x00011ca3625c((int8)param_2 + 0x52,0,0x20);
    func_0x00011ca3625c((int8)param_2 + 0x72,0,0x14);
    pxVar33 = (xunknown2 *)((int8)param_2 + 0x4be);
    do {
      pxVar31 = pxVar33 + -0x21c;
      do {
        pxVar2 = pxVar31 + 0x2d;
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
        } while (pxVar2 != pxVar31);
      } while (pxVar33 != pxVar2);
      pxVar33 = pxVar33 + 0x21c;
    } while ((xunknown2 *)((int8)param_2 + 0xd2e) != pxVar33);
    pxVar33 = (xunknown2 *)((int8)param_2 + 0x8f6);
    do {
      *pxVar33 = 0xfff;
      pxVar33[4] = 0x3fff;
      pxVar33[8] = 0;
      pxVar33[0xc] = 0;
      pxVar33 = pxVar33 + 1;
    } while ((xunknown2 *)((int8)param_2 + 0x8fe) != pxVar33);
    *(xunknown2 *)((int8)param_2 + 0x916) = 0;
    *(xunknown2 *)(param_2 + 0x246) = 0;
    *(xunknown2 *)((int8)param_2 + 0x91a) = 0;
  }
  else {
    if (*(int4 *)(param_1 + 0xa74) == 7) goto code_r0x00011d25abf8;
code_r0x00011d25a278:
    if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) >> 1 & 1) == 0) {
      iVar26 = (uint8)*(uint1 *)(param_1 + 0x1ce) * 0x424;
      puVar54 = (uint2 *)(iVar26 + 0x3ec + iRam000000011d25daf8);
      puVar55 = (uint2 *)(iVar26 + 0x3f6 + iRam000000011d25daf8);
      iVar25 = iVar26 + 0x32 + iRam000000011d25daf8;
      iVar37 = iVar26 + 100 + iRam000000011d25daf8;
      iVar24 = iVar26 + 0x44 + iRam000000011d25daf8;
      iVar49 = iVar26 + 0x314 + iRam000000011d25daf8;
      iVar50 = iVar26 + 0x8c + iRam000000011d25daf8;
      iVar51 = iVar26 + 0x164 + iRam000000011d25daf8;
      iVar26 = iVar26 + 0x23c + iRam000000011d25daf8;
    }
    else {
      puVar55 = (uint2 *)(iRam000000011d25da00 + 0xe2);
      puVar54 = (uint2 *)(iRam000000011d25da00 + 0xd8);
      iVar25 = iRam000000011d25da30;
      iVar37 = iRam000000011d25da20;
      iVar24 = iRam000000011d25da28;
      iVar49 = iRam000000011d25da00;
      iVar50 = iRam000000011d25da18;
      iVar51 = iRam000000011d25da10;
      iVar26 = iRam000000011d25da08;
    }
    iVar28 = iVar25 + 0x12;
    pxVar30 = param_2;
    do {
      iVar27 = 0;
      do {
        *(xunknown2 *)((int8)pxVar30 + iVar27 + 0x40) = *(xunknown2 *)(iVar25 + iVar27);
        iVar27 = iVar27 + 2;
      } while (iVar27 != 6);
      iVar25 = iVar25 + 6;
      pxVar30 = (xunknown4 *)((int8)pxVar30 + 6);
    } while (iVar28 != iVar25);
    iVar25 = iVar24 + 0x20;
    pxVar30 = param_2;
    do {
      iVar28 = 0;
      do {
        *(xunknown2 *)((int8)pxVar30 + iVar28 + 0x52) = *(xunknown2 *)(iVar24 + iVar28);
        iVar28 = iVar28 + 2;
      } while (iVar28 != 8);
      iVar24 = iVar24 + 8;
      pxVar30 = pxVar30 + 2;
    } while (iVar25 != iVar24);
    iVar25 = iVar37 + 0x28;
    pxVar30 = param_2;
    do {
      iVar24 = 0;
      do {
        *(char *)((int8)pxVar30 + iVar24 + 0x72) = (char)*(xunknown2 *)(iVar37 + iVar24 * 2);
        iVar24 = iVar24 + 1;
      } while (iVar24 != 5);
      iVar37 = iVar37 + 10;
      pxVar30 = (xunknown4 *)((int8)pxVar30 + 5);
    } while (iVar25 != iVar37);
    pxVar30 = param_2 + 0x26;
    iVar25 = 0;
    do {
      pxVar42 = (xunknown4 *)((int8)pxVar30 + -0x12);
      iVar24 = iVar25;
      do {
        pxVar1 = (xunknown4 *)((int8)pxVar42 + 6);
        iVar37 = iVar24;
        do {
          xVar19 = (xunknown2)
                   ((int8)((int8)*(int2 *)(iVar51 + iVar37) * (uint8)uStack_2c +
                           (int8)*(int2 *)(iVar50 + iVar37) * (uint8)uStack_30 + 0x40000000) >> 0x1f);
          *(xunknown2 *)pxVar42 = xVar19;
          xVar36 = (xunknown2)
                   ((int8)((int8)*(int2 *)(iVar49 + iVar37) * (uint8)uStack_2c +
                           (int8)*(int2 *)(iVar26 + iVar37) * (uint8)uStack_30 + 0x40000000) >> 0x1f);
          *(xunknown2 *)(pxVar42 + 0x10e) = xVar36;
          *(xunknown2 *)((int8)pxVar42 + 0x12) = xVar19;
          *(xunknown2 *)(pxVar42 + 9) = xVar19;
          *(xunknown2 *)((int8)pxVar42 + 0x36) = xVar19;
          *(xunknown2 *)(pxVar42 + 0x12) = xVar19;
          *(xunknown2 *)((int8)pxVar42 + 0x44a) = xVar36;
          *(xunknown2 *)(pxVar42 + 0x117) = xVar36;
          *(xunknown2 *)((int8)pxVar42 + 0x46e) = xVar36;
          *(xunknown2 *)(pxVar42 + 0x120) = xVar36;
          pxVar42 = (xunknown4 *)((int8)pxVar42 + 2);
          iVar37 = iVar37 + 2;
        } while (pxVar1 != pxVar42);
        iVar24 = iVar24 + 6;
      } while (pxVar30 != pxVar1);
      pxVar30 = (xunknown4 *)((int8)pxVar30 + 0x5a);
      iVar25 = iVar25 + 0x12;
    } while (param_2 + 0x134 != pxVar30);
    pxVar33 = (xunknown2 *)((int8)param_2 + 0x8f6);
    iVar25 = 0;
    do {
      *pxVar33 = 0xfff;
      pxVar33[4] = 0x3fff;
      pxVar33[8] = *(xunknown2 *)((int8)puVar54 + iVar25);
      pxVar33 = pxVar33 + 1;
      iVar25 = iVar25 + 2;
    } while (iVar25 != 8);
    *(uint2 *)((int8)param_2 + 0x916) = *puVar55;
    *(uint2 *)(param_2 + 0x246) = puVar55[1];
    *(uint2 *)((int8)param_2 + 0x91a) = puVar55[2];
    if ((uint4)*puVar54 == (uint4)puVar54[1]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      xVar19 = 0;
    }
    else {
      uVar3 = *puVar55;
      uVar38 = (uint8)uVar3;
      if (uVar3 == 0) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar20 = (uint4)puVar54[1] - (uint4)*puVar54;
        uVar46 = -(uint8)(uVar20 >> 0x1f);
        uVar29 = uVar46 & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        if ((int8)uVar46 < 0) {
          iVar41 = 0;
          if (uVar38 != 0) {
            iVar41 = (int4)((int8)(uVar29 - (int8)(((int4)(uVar3 + 1) >> 1) + -1)) / (int8)uVar38);
          }
        }
        else {
          iVar41 = 0;
          if (uVar38 != 0) {
            iVar41 = (int4)(((uVar3 >> 1) + uVar29) / uVar38);
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar41 != 0x7fffffff) {
          func_0x00011d3c1460(iVar41 < 0x7fc01);
          xVar19 = 0xfe00;
          if (-0x80000 < iVar41) {
            if (0x7fc00 < iVar41) {
              iVar41 = 0x7fc00;
            }
            xVar19 = (xunknown2)(((uint8)(iVar41 + 0x200) << 0x26) >> 0x30);
          }
          goto code_r0x00011d25a530;
        }
      }
      func_0x00011d3c1460(1);
      xVar19 = 0x1ff;
    }
code_r0x00011d25a530:
    *(xunknown2 *)((int8)param_2 + 0x90e) = xVar19;
    iVar25 = 2;
    do {
      uVar20 = (uint4)*(uint2 *)((int8)puVar54 + iVar25 + 2);
      if (*(uint2 *)((int8)puVar54 + iVar25) == uVar20) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        xVar19 = 0;
      }
      else {
        uVar21 = (uint4)*(uint2 *)((int8)puVar55 + iVar25 + -2);
        if (uVar21 == *(uint2 *)((int8)puVar55 + iVar25)) {
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
        }
        else {
          uVar20 = uVar20 - *(uint2 *)((int8)puVar54 + iVar25);
          iVar41 = *(uint2 *)((int8)puVar55 + iVar25) - uVar21;
          if (iVar41 < 1) {
            uVar38 = -(uint8)(-uVar20 >> 0x1f);
            uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
            iVar24 = (int8)-iVar41;
            if ((int8)uVar38 < 0) {
              iVar45 = 0;
              if (iVar24 != 0) {
                iVar45 = (int4)((int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar24);
              }
            }
            else {
              iVar45 = 0;
              if (iVar24 != 0) {
                iVar45 = (int4)((int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar24);
              }
            }
          }
          else {
            uVar38 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
            uVar46 = (uint8)iVar41;
            if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
              iVar45 = 0;
              if (uVar46 != 0) {
                iVar45 = (int4)((int8)(uVar38 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar46);
              }
            }
            else {
              iVar45 = 0;
              if (uVar46 != 0) {
                iVar45 = (int4)((uVar38 + (int8)(iVar41 >> 1)) / uVar46);
              }
            }
          }
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
          if (iVar45 != 0x7fffffff) {
            func_0x00011d3c1460(iVar45 < 0x7fc01);
            xVar19 = 0xfe00;
            if (-0x80000 < iVar45) {
              if (0x7fc00 < iVar45) {
                iVar45 = 0x7fc00;
              }
              xVar19 = (xunknown2)(((uint8)(iVar45 + 0x200) << 0x26) >> 0x30);
            }
            goto code_r0x00011d25a600;
          }
        }
        func_0x00011d3c1460(1);
        xVar19 = 0x1ff;
      }
code_r0x00011d25a600:
      *(xunknown2 *)((int8)param_2 + iVar25 + 0x90e) = xVar19;
      iVar25 = iVar25 + 2;
    } while (iVar25 != 8);
  }
  *(xunknown2 *)(param_2 + 0x247) = 0;
  *(xunknown2 *)((int8)param_2 + 0x91e) = 0;
  *(xunknown2 *)(param_2 + 0x248) = 0;
  *(xunknown2 *)((int8)param_2 + 0x922) = 0;
  *(xunknown2 *)(param_2 + 0x249) = 0;
  *(xunknown2 *)((int8)param_2 + 0x926) = 0;
  *(xunknown2 *)(param_2 + 0x24a) = 0;
  *(xunknown2 *)((int8)param_2 + 0x92a) = 0;
  *(xunknown2 *)(param_2 + 0x24b) = 0x202;
  *(xunknown1 *)((int8)param_2 + 0x92e) = 0;
  *(xunknown2 *)(param_2 + 0x24c) = 0;
  *(xunknown2 *)((int8)param_2 + 0x932) = 0;
  *(xunknown2 *)(param_2 + 0x24d) = 0;
  *(xunknown2 *)((int8)param_2 + 0x936) = 0;
  *(xunknown2 *)(param_2 + 0x24e) = 0;
  *(xunknown1 *)((int8)param_2 + 0x93a) = 0;
  xVar19 = 0;
  if (*(char *)(param_1 + 0x2c) == '\x01' || *(char *)(param_1 + 0x2c) == '\x12') {
    xVar19 = *(xunknown2 *)(iRam000000011d25dae8 + 0x17d10);
  }
  *(xunknown2 *)(param_2 + 0x24f) = xVar19;
  *(xunknown2 *)((int8)param_2 + 0x93e) = xVar19;
  *(xunknown2 *)(param_2 + 0x250) = xVar19;
  *(xunknown2 *)((int8)param_2 + 0x942) = xVar19;
  *(xunknown2 *)((int8)param_2 + 0x94a) = 0x3fff;
  *(xunknown2 *)(param_2 + 0x254) = 0x3fff;
  *(xunknown2 *)(param_2 + 0x253) = 0x3fff;
  *(xunknown2 *)((int8)param_2 + 0x952) = 0x3fff;
  *(xunknown2 *)((int8)param_2 + 0x94e) = 0x3fff;
  *(xunknown2 *)(param_2 + 0x255) = 0x3fff;
  param_2[0x251] = 0x964d0101;
  *(xunknown1 *)(param_2 + 0x252) = 0x1d;
  func_0x00011ca370a4((int8)param_2 + 0x956,param_1 + 0x26c,0x800);
  param_2[0x456] = *(xunknown4 *)(param_1 + 0xa6c);
  *(int8 *)(param_3 + 0x48) = (int8)param_2 + 0x956;
  *(xunknown1 *)(param_2 + 0x457) = 0;
  *(xunknown2 *)(param_2 + 0x458) = 0;
  *(xunknown2 *)((int8)param_2 + 0x1162) = 0;
  *(xunknown2 *)(param_2 + 0x459) = 0;
  *(xunknown2 *)(param_2 + 0x45a) = 0;
  *(xunknown2 *)((int8)param_2 + 0x116a) = 0;
  *(xunknown2 *)(param_2 + 0x45b) = 0;
  *(xunknown2 *)(param_2 + 0x45c) = 0x3fff;
  *(xunknown2 *)((int8)param_2 + 0x1172) = 0x3fff;
  *(xunknown2 *)(param_2 + 0x45d) = 0x3fff;
  *(xunknown2 *)((int8)param_2 + 0x1176) = 0x3fff;
  *(xunknown2 *)(param_2 + 0x45e) = 0x3fff;
  *(xunknown2 *)((int8)param_2 + 0x117a) = 0x3fff;
  *(xunknown2 *)((int8)param_2 + 0x115e) = 0x200;
  *(xunknown2 *)((int8)param_2 + 0x1166) = 0x200;
  *(xunknown2 *)((int8)param_2 + 0x116e) = 0x200;
  F_81D6F0(param_1,param_2 + 0x45f);
  if (*(char *)(param_1 + 0x18) == '\0') {
    if ((*(uint1 *)(param_1 + 0x1ce) & 0xf7) == 7) {
      param_2[0x4f8] = 2;
      param_2[0x533] = 0;
      *(xunknown2 *)(param_2 + 0x537) = 0x3ff;
      *(xunknown2 *)(param_2 + 0x552) = 0x3ff;
      *(xunknown2 *)((int8)param_2 + 0x1512) = 0x3ff;
      *(xunknown1 *)(param_2 + 0x544) = 0x80;
      *(xunknown1 *)(param_2 + 0x55f) = 0x80;
      *(xunknown1 *)((int8)param_2 + 0x1546) = 0x80;
      param_2[0x4f9] = 0x80;
    }
    else {
      param_2[0x4f8] = 0;
      param_2[0x533] = 0;
      *(xunknown2 *)(param_2 + 0x537) = 0x3ff;
      *(xunknown2 *)(param_2 + 0x552) = 0x3ff;
      *(xunknown2 *)((int8)param_2 + 0x1512) = 0x3ff;
      *(xunknown1 *)(param_2 + 0x544) = 0x80;
      *(xunknown1 *)(param_2 + 0x55f) = 0x80;
      *(xunknown1 *)((int8)param_2 + 0x1546) = 0x80;
      param_2[0x4f9] = 0;
    }
  }
  else {
    param_2[0x4f8] = 2;
    param_2[0x533] = 2;
    func_0x00011ceecb40(*(xunknown2 *)(param_1 + 0x1a),*(xunknown2 *)(param_1 + 0x1c),param_2 + 0x533);
    param_2[0x4f9] = 0;
  }
  *(xunknown2 *)(param_2 + 0x4fc) = 0;
  param_2[0x4fa] = 0;
  param_2[0x4fb] = 0;
  pxVar30 = (xunknown4 *)((int8)param_2 + 0x13f2);
  do {
    pxVar42 = (xunknown4 *)((int8)pxVar30 + 2);
    *(xunknown2 *)pxVar30 = 0;
    pxVar30 = pxVar42;
  } while (pxVar42 != param_2 + 0x50d);
  param_2[0x50d] = 0;
  param_2[0x50e] = 0;
  *(xunknown2 *)(param_2 + 0x50f) = 0;
  pxVar30 = (xunknown4 *)((int8)param_2 + 0x143e);
  do {
    pxVar42 = (xunknown4 *)((int8)pxVar30 + 2);
    *(xunknown2 *)pxVar30 = 0;
    pxVar30 = pxVar42;
  } while (param_2 + 0x520 != pxVar42);
  param_2[0x520] = 0;
  param_2[0x521] = 0;
  *(xunknown2 *)(param_2 + 0x522) = 0;
  pxVar30 = (xunknown4 *)((int8)param_2 + 0x148a);
  do {
    pxVar42 = (xunknown4 *)((int8)pxVar30 + 2);
    *(xunknown2 *)pxVar30 = 0;
    iVar25 = iRam000000011d25dae8;
    pxVar30 = pxVar42;
  } while (param_2 + 0x533 != pxVar42);
  param_2[0x534] = (uint4)*(uint2 *)(iRam000000011d25dae8 + 0x17c20);
  param_2[0x535] = 1;
  param_2[0x536] = (uint4)*(uint2 *)(iVar25 + 0x17c22);
  *(char *)(param_2 + 0x560) = (char)*(xunknown2 *)(iVar25 + 0x17c24);
  *(char *)((int8)param_2 + 0x1581) = (char)*(xunknown2 *)(iVar25 + 0x17c26);
  *(char *)((int8)param_2 + 0x1582) = (char)*(xunknown2 *)(iVar25 + 0x17c28);
  *(char *)((int8)param_2 + 0x1583) = (char)*(xunknown2 *)(iVar25 + 0x17c2a);
  param_2[0x561] = (uint4)*(uint2 *)(iVar25 + 0x17c2c);
  param_2[0x562] = 0x3ff03ff;
  *(xunknown2 *)(param_2 + 0x563) = 0x3ff;
  iVar18 = 0;
  piVar39 = (int2 *)((int8)param_2 + 0x14de);
  do {
    *piVar39 = iVar18;
    iVar18 = iVar18 + 0x20;
    piVar39 = piVar39 + 1;
  } while (iVar18 != 800);
  iVar18 = 0;
  piVar39 = (int2 *)(param_2 + 0x545);
  do {
    *piVar39 = iVar18;
    iVar18 = iVar18 + 0x20;
    piVar39 = piVar39 + 1;
  } while (iVar18 != 800);
  iVar18 = 0;
  piVar39 = (int2 *)((int8)param_2 + 0x154a);
  do {
    *piVar39 = iVar18;
    iVar18 = iVar18 + 0x20;
    piVar39 = piVar39 + 1;
  } while (iVar18 != 800);
  if (*(int4 *)(param_1 + 0xa74) == 6) {
    if (*(int2 *)(iRam000000011d25dae8 + 0xc7e0) == 0) goto code_r0x00011d25a8e0;
code_r0x00011d25abb4:
    *(xunknown1 *)(param_2 + 0x564) = 0;
    *(xunknown2 *)((int8)param_2 + 0x1592) = 0x200;
    *(xunknown2 *)(param_2 + 0x565) = 0;
    *(xunknown2 *)((int8)param_2 + 0x1596) = 0;
    *(xunknown2 *)(param_2 + 0x566) = 0;
    *(xunknown2 *)((int8)param_2 + 0x159a) = 0x200;
    *(xunknown2 *)(param_2 + 0x567) = 0;
    *(xunknown2 *)((int8)param_2 + 0x159e) = 0;
    *(xunknown2 *)(param_2 + 0x568) = 0;
    *(xunknown2 *)((int8)param_2 + 0x15a2) = 0x200;
    xVar19 = 0x3fff;
  }
  else {
    if (*(int4 *)(param_1 + 0xa74) == 7) goto code_r0x00011d25abb4;
code_r0x00011d25a8e0:
    if ((*(uint2 *)(iRam000000011d25dae8 + 0xc140) >> 2 & 1) == 0) {
      xVar35 = *(xunknown1 *)(iRam000000011d25daf8 + (int8)(int4)(uint4)*(uint1 *)(param_1 + 0x1ce) * 0x424 + 0x3fe);
      iVar24 = (uint8)*(uint1 *)(param_1 + 0x1ce) * 0x424;
      iVar25 = iVar24 + 0x400 + iRam000000011d25daf8;
      iVar24 = iVar24 + 0x412 + iRam000000011d25daf8;
    }
    else {
      xVar35 = *(xunknown1 *)(iRam000000011d25dae8 + 0xc542);
      iVar24 = iRam000000011d25da38;
      iVar25 = iRam000000011d25da40;
    }
    *(xunknown1 *)(param_2 + 0x564) = xVar35;
    iVar37 = 0;
    do {
      iVar49 = iVar37 + 6;
      pxVar33 = (xunknown2 *)((int8)param_2 + iVar37 + 0x1592);
      do {
        *pxVar33 = (int2)((int8)((int8)*(int2 *)(iVar24 + iVar37) * (uint8)uStack_2c +
                                 (int8)*(int2 *)(iVar25 + iVar37) * (uint8)uStack_30 + 0x40000000) >> 0x1f);
        iVar37 = iVar37 + 2;
        pxVar33 = pxVar33 + 1;
      } while (iVar37 != iVar49);
    } while (iVar37 != 0x12);
    xVar19 = 0x3ff;
  }
  *(xunknown2 *)(param_2 + 0x569) = xVar19;
  *(xunknown2 *)((int8)param_2 + 0x15a6) = xVar19;
  *(xunknown2 *)(param_2 + 0x56a) = xVar19;
  *(xunknown2 *)((int8)param_2 + 0x15aa) = xVar19;
  *(xunknown2 *)(param_2 + 0x56b) = xVar19;
  *(xunknown2 *)((int8)param_2 + 0x15ae) = xVar19;
  cVar16 = func_0x00011d3c8080(*(xunknown1 *)(param_1 + 8));
  if (cVar16 == '\0') {
    if (*(char *)(param_1 + 0xa73) == '\0') {
      pxVar33 = pxRam000000011d25da48;
    }
    else {
      cVar16 = *(char *)(param_1 + 0x1e);
      if (*(char *)(param_1 + 10) == '\0') {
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
    *(xunknown2 *)(param_2 + 0x56c) = *pxVar33;
    *(xunknown2 *)((int8)param_2 + 0x15b2) = pxVar33[1];
    *(xunknown2 *)(param_2 + 0x56d) = pxVar33[2];
    iVar18 = pxVar33[4];
    iVar7 = pxVar33[5];
    iVar8 = pxVar33[6];
    iVar9 = pxVar33[7];
    iVar10 = pxVar33[8];
    if (*(uint1 *)(param_1 + 0x12) < 0x15) {
      UNRECOVERED_JUMPTABLE =
           (code *)((int8)*(int2 *)(iRam000000011d25dd10 + (uint8)*(uint1 *)(param_1 + 0x12) * 2) * 4 + 0x11d25bee8);
                    /* WARNING: Could not recover jumptable at 0x00011d25bee4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE,0x11d25bee8,iRam000000011d25dae8 + 0x16000);
      return;
    }
    iVar41 = 0x80;
    if (*(uint1 *)(param_1 + 0xe) < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d25be0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d25dd18 + (uint8)*(uint1 *)(param_1 + 0xe) * 2) * 4 + 0x11d25be10))();
      return;
    }
    cVar16 = *(char *)(param_1 + 0x2c);
    if (cVar16 == '\x01') {
      iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b0c);
    }
    else if (cVar16 == '\0') {
      cVar16 = *(char *)(param_1 + 0x13);
      if (cVar16 == '\x01') {
        iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b00);
      }
      else if (cVar16 == '\0') {
        iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17afe);
      }
      else if (cVar16 == '\x03') {
        iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b04);
      }
      else if (cVar16 == '\x04') {
        iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b06);
      }
      else {
        iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b02);
      }
    }
    else if (cVar16 == '\x02') {
      iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b08);
    }
    else if (cVar16 == '\x11') {
      iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b0a);
    }
    if ((*(char *)(param_1 + 0x2a) == '4' || *(char *)(param_1 + 0x2a) == 'I') && (*(char *)(param_1 + 0xa72) == '\b')
       ) {
      iVar41 = (int4)*(int2 *)(iRam000000011d25dae8 + 0x17b0e);
    }
    *(int2 *)((int8)param_2 + 0x15b6) = (int2)(iVar41 * (int2)pxVar33[3] >> 7);
    *(int2 *)(param_2 + 0x56e) = (int2)(iVar41 * iVar18 >> 7);
    *(int2 *)((int8)param_2 + 0x15ba) = (int2)(iVar41 * iVar7 >> 7);
    *(int2 *)(param_2 + 0x56f) = (int2)(iVar41 * iVar8 >> 7);
    *(int2 *)((int8)param_2 + 0x15be) = (int2)(iVar41 * iVar9 >> 7);
    *(int2 *)(param_2 + 0x570) = (int2)(iVar41 * iVar10 >> 7);
  }
  else {
    uVar20 = *(uint1 *)(param_1 + 0x11) - 1 & 0xff;
    if (uVar20 < 4) {
      pxVar33 = *(xunknown2 **)(iRam000000011d25dd00 + (uint8)uVar20 * 8);
    }
    else {
      pxVar33 = pxRam000000011d25da48;
    }
    *(xunknown2 *)(param_2 + 0x56c) = *pxVar33;
    *(xunknown2 *)((int8)param_2 + 0x15b2) = pxVar33[1];
    *(xunknown2 *)(param_2 + 0x56d) = pxVar33[2];
    *(xunknown2 *)((int8)param_2 + 0x15b6) = 0;
    *(xunknown2 *)(param_2 + 0x56e) = 0;
    *(xunknown2 *)((int8)param_2 + 0x15ba) = 0;
    *(xunknown2 *)(param_2 + 0x56f) = 0;
    *(xunknown2 *)((int8)param_2 + 0x15be) = 0;
    *(xunknown2 *)(param_2 + 0x570) = 0;
  }
  *(xunknown1 *)((int8)param_2 + 0x15c2) = 0;
  iVar25 = iRam000000011d25dae8;
  *(char *)((int8)param_2 + 0x15c3) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x144ac);
  if (((*(uint2 *)(iVar25 + 0xc140) & 8) == 0 && *(int8 *)(param_1 + 0xad8) != 0) &&
     (*(int8 *)(*(int8 *)(param_1 + 0xad8) + 0x20) != 0)) {
    *(xunknown1 *)(param_2 + 0x571) = 1;
code_r0x00011d25ad40:
    if (*(char *)(param_1 + 0xa73) == '\0') {
code_r0x00011d25bb0c:
      xVar19 = 0x3ff;
      xVar36 = 0x100;
      xVar40 = 0;
      goto code_r0x00011d25b7a8;
    }
    if (*(char *)(param_1 + 0x1e) == '\x01') {
code_r0x00011d25b79c:
      xVar19 = 0x3ac;
      xVar36 = 0xdc;
      xVar40 = 0x40;
      goto code_r0x00011d25b7a8;
    }
    if (*(char *)(param_1 + 0x1e) != '\x02') goto code_r0x00011d25bb0c;
    *(xunknown2 *)((int8)param_2 + 0x15c6) = 0x40;
    *(xunknown2 *)(param_2 + 0x572) = 0xf0;
    *(xunknown2 *)((int8)param_2 + 0x15ca) = 0x3ff;
    if (*(char *)(param_1 + 0xa73) != '\0') goto code_r0x00011d25ad7c;
code_r0x00011d25b7bc:
    *(xunknown2 *)(param_2 + 0x573) = 0;
    cVar16 = *(char *)(param_3 + 0xc);
    iVar25 = iRam000000011d25dae8;
  }
  else {
    *(xunknown1 *)(param_2 + 0x571) = 1;
    if (*(char *)(param_1 + 9) == '\0') {
      if (*(char *)(param_1 + 10) == '\0') goto code_r0x00011d25ad40;
      cVar16 = *(char *)(param_1 + 0x1e);
      if (cVar16 != '\0') {
        if (cVar16 != '\x01') {
          func_0x00011d3c1460(0,cVar16,xRam000000011d25dd08,0xec5);
        }
        goto code_r0x00011d25b79c;
      }
      goto code_r0x00011d25bb0c;
    }
    if ((*(char *)(param_1 + 0xa73) == '\0') || (*(char *)(param_1 + 0x1e) != '\x01')) {
      iVar18 = *(int2 *)(param_1 + 0x1da);
      if (iVar18 < 0x100) {
        if (iVar18 < 0xab) {
          xVar19 = 899;
          if (0x54 < iVar18) {
            xVar19 = 0x36a;
          }
          xVar36 = 0x100;
          xVar40 = 0;
        }
        else {
          xVar19 = 0x352;
          xVar36 = 0x100;
          xVar40 = 0;
        }
      }
      else {
        xVar19 = 0x339;
        xVar36 = 0x100;
        xVar40 = 0;
      }
    }
    else {
      iVar18 = *(int2 *)(param_1 + 0x1da);
      if (iVar18 < 0x100) {
        if (iVar18 < 0xab) {
          xVar19 = 0x342;
          if (0x54 < iVar18) {
            xVar19 = 0x32c;
          }
          xVar36 = 0xdc;
          xVar40 = 0x40;
        }
        else {
          xVar19 = 0x318;
          xVar36 = 0xdc;
          xVar40 = 0x40;
        }
      }
      else {
        xVar19 = 0x302;
        xVar36 = 0xdc;
        xVar40 = 0x40;
      }
    }
code_r0x00011d25b7a8:
    *(xunknown2 *)((int8)param_2 + 0x15c6) = xVar40;
    *(xunknown2 *)(param_2 + 0x572) = xVar36;
    *(xunknown2 *)((int8)param_2 + 0x15ca) = xVar19;
    if (*(char *)(param_1 + 0xa73) == '\0') goto code_r0x00011d25b7bc;
code_r0x00011d25ad7c:
    iVar18 = func_0x00011d3cac40(*(xunknown1 *)(param_1 + 0x16));
    if (iVar18 == 0) goto code_r0x00011d25b7bc;
    uVar20 = (uint4)*(uint2 *)((int8)param_2 + 0x15ca) - (uint4)*(uint2 *)((int8)param_2 + 0x15c6) & 0xffff;
    xVar19 = 0;
    if (uVar20 != 0) {
      xVar19 = (xunknown2)
               ((int4)((uVar20 - 1) + (uint4)*(uint2 *)(param_2 + 0x572) * (uVar20 - (int4)iVar18)) / (int4)uVar20);
    }
    *(xunknown2 *)(param_2 + 0x572) = xVar19;
    *(uint2 *)((int8)param_2 + 0x15c6) = *(uint2 *)((int8)param_2 + 0x15c6) + iVar18;
    *(xunknown2 *)(param_2 + 0x573) = 0;
    cVar16 = *(char *)(param_3 + 0xc);
    iVar25 = iRam000000011d25dae8;
  }
  if (cVar16 != '\0') {
    uVar20 = *(uint4 *)(param_1 + 0xa74);
    goto joined_r0x00011d25b6e4;
  }
  iRam000000011d25dae8 = iVar25;
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(param_1 + 0xa71) == '\0') {
      xVar35 = (xunknown1)*(xunknown2 *)(iVar25 + 0x17400);
    }
    else {
      xVar35 = (xunknown1)*(xunknown2 *)(iVar25 + 0x17428);
    }
    *(xunknown1 *)(param_2 + 0x574) = xVar35;
    *(char *)((int8)param_2 + 0x15d1) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x17402);
    iVar25 = iRam000000011d25daa0;
    puVar55 = puRam000000011d25da98;
    puVar54 = puRam000000011d25da90;
  }
  else {
    if (*(uint4 *)(param_1 + 0xa74) - 1 < 5) {
      *(char *)(param_2 + 0x574) = (char)*(xunknown2 *)(iVar25 + 0x139e8);
      xVar35 = (xunknown1)*(xunknown2 *)(iVar25 + 0x139ea);
    }
    else {
      *(char *)(param_2 + 0x574) = (char)*(xunknown2 *)(iVar25 + 0x139c0);
      xVar35 = (xunknown1)*(xunknown2 *)(iVar25 + 0x139c2);
    }
    *(xunknown1 *)((int8)param_2 + 0x15d1) = xVar35;
    iVar25 = iRam000000011d25da88;
    puVar55 = puRam000000011d25da80;
    puVar54 = puRam000000011d25da78;
  }
  iVar24 = 0;
  do {
    *(xunknown2 *)((int8)param_2 + iVar24 + 0x15d2) = *(xunknown2 *)(iVar25 + iVar24);
    iVar24 = iVar24 + 2;
  } while (iVar24 != 0x12);
  *(char *)(param_2 + 0x579) = (char)*puVar55;
  *(char *)((int8)param_2 + 0x15e5) = (char)puVar55[1];
  *(char *)((int8)param_2 + 0x15e6) = (char)puVar55[2];
  *(char *)((int8)param_2 + 0x15e7) = (char)puVar55[3];
  *(uint2 *)(param_2 + 0x57c) = *puVar54;
  *(uint2 *)((int8)param_2 + 0x15f2) = puVar54[1];
  *(uint2 *)(param_2 + 0x57d) = puVar54[2];
  if ((uint4)*puVar55 == (uint4)puVar55[1]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar19 = 0;
  }
  else {
    uVar3 = *puVar54;
    uVar38 = (uint8)uVar3;
    if (uVar3 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar20 = (uint4)puVar55[1] - (uint4)*puVar55;
      uVar46 = -(uint8)(uVar20 >> 0x1f);
      uVar29 = uVar46 & 0xffff000000000000 | (uint8)uVar20 << 0x10;
      if ((int8)uVar46 < 0) {
        iVar41 = 0;
        if (uVar38 != 0) {
          iVar41 = (int4)((int8)(uVar29 - (int8)(((int4)(uVar3 + 1) >> 1) + -1)) / (int8)uVar38);
        }
      }
      else {
        iVar41 = 0;
        if (uVar38 != 0) {
          iVar41 = (int4)(((uVar3 >> 1) + uVar29) / uVar38);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar41 != 0x7fffffff) {
        func_0x00011d3c1460(iVar41 < 0x7fc01);
        xVar19 = 0xfe00;
        if (-0x80000 < iVar41) {
          if (0x7fc00 < iVar41) {
            iVar41 = 0x7fc00;
          }
          xVar19 = (xunknown2)(((uint8)(iVar41 + 0x200) << 0x26) >> 0x30);
        }
        goto code_r0x00011d25af1c;
      }
    }
    func_0x00011d3c1460(1);
    xVar19 = 0x1ff;
  }
code_r0x00011d25af1c:
  *(xunknown2 *)(param_2 + 0x57a) = xVar19;
  uVar38 = 0;
  if ((uint4)puVar55[1] != (uint4)puVar55[2]) {
    if ((uint4)*puVar54 == (uint4)puVar54[1]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)puVar55[2] - (uint4)puVar55[1];
      iVar41 = (uint4)puVar54[1] - (uint4)*puVar54;
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,3,6);
  *(xunknown2 *)((int8)param_2 + 0x15ea) = xVar19;
  uVar38 = 0;
  if ((uint4)puVar55[2] != (uint4)puVar55[3]) {
    if ((uint4)puVar54[1] == (uint4)puVar54[2]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)puVar55[3] - (uint4)puVar55[2];
      iVar41 = (uint4)puVar54[2] - (uint4)puVar54[1];
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,3,6);
  *(xunknown2 *)(param_2 + 0x57b) = xVar19;
  uVar38 = 0;
  if ((uint4)puVar55[3] != (uint4)puVar55[4]) {
    if ((uint4)puVar54[2] == (uint4)puVar54[3]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)puVar55[4] - (uint4)puVar55[3];
      iVar41 = (uint4)puVar54[3] - (uint4)puVar54[2];
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,3,6);
  *(xunknown2 *)((int8)param_2 + 0x15ee) = xVar19;
  iVar18 = *(int2 *)(param_1 + 0x1fa);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(param_1 + 0xa71) == '\0') {
      xVar35 = (xunknown1)*(xunknown2 *)(iRam000000011d25dae8 + 0x17506);
    }
    else {
      xVar35 = (xunknown1)*(xunknown2 *)(iRam000000011d25dae8 + 0x17508);
    }
    *(xunknown1 *)((int8)param_2 + 0x15f6) = xVar35;
    func_0x00011d2629b0(xRam000000011d25dd28,9,(int8)iVar18,&uStack_28);
  }
  else {
    *(char *)((int8)param_2 + 0x15f6) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x13a9a);
    func_0x00011d2629b0(xRam000000011d25dd20,7,(int8)iVar18,&uStack_28);
  }
  uVar21 = uStack_24;
  uVar20 = uStack_28;
  iVar25 = iRam000000011d25dae8;
  if ((*(char *)(param_1 + 0xa71) == '\0') || ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) != 0)) {
    xVar32 = 0;
    *(char *)((int8)param_2 + 0x15f7) =
         (char)((uint8)*puStack_18 * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)*puStack_20 + 0x40000000 >> 0x1f);
    uVar38 = (uint8)puStack_18[1] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[1] + 0x40000000 >> 0x1f;
    *(int2 *)(param_2 + 0x57e) = (int2)uVar38;
    uVar46 = (uint8)puStack_18[2] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[2] + 0x40000000 >> 0x1f;
    *(int2 *)((int8)param_2 + 0x15fa) = (int2)uVar46;
    *(int2 *)(param_2 + 0x57f) =
         (int2)((uint8)puStack_18[3] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[3] + 0x40000000 >> 0x1f
               );
    *(int2 *)((int8)param_2 + 0x15fe) =
         (int2)((uint8)puStack_18[4] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[4] + 0x40000000 >> 0x1f
               );
    uStack_40 = (uint4)((uint8)puStack_18[5] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[5] + 0x40000000
                       >> 0x1f) & 0xffff;
    uVar29 = (uint8)puStack_18[6] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[6] + 0x40000000 >> 0x1f;
    uVar57 = uVar29 & 0xffff;
    uVar14 = (uint8)puStack_18[7] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[7] + 0x40000000 >> 0x1f;
    uVar56 = uVar14 & 0xffff;
    uVar15 = (uint8)puStack_18[8] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[8] + 0x40000000 >> 0x1f;
    uVar52 = uVar15 & 0xffff;
    uVar3 = puStack_18[9];
    uVar4 = puStack_20[9];
    *(int2 *)(param_2 + 0x582) = (int2)uVar29;
    *(int2 *)((int8)param_2 + 0x160a) = (int2)uVar14;
    *(int2 *)(param_2 + 0x583) = (int2)uVar15;
    if (((uint4)uVar38 & 0xffff) != ((uint4)uVar46 & 0xffff)) {
      xVar32 = func_0x00011d253650(0,uVar57);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)(param_2 + 0x580) = xVar19;
    xVar32 = 0;
    if (*(int2 *)((int8)param_2 + 0x15fa) != *(int2 *)(param_2 + 0x57f)) {
      xVar32 = func_0x00011d253650(uVar57,uVar56);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)((int8)param_2 + 0x1602) = xVar19;
    xVar32 = 0;
    if (*(int2 *)(param_2 + 0x57f) != *(int2 *)((int8)param_2 + 0x15fe)) {
      xVar32 = func_0x00011d253650(uVar56,uVar52);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)(param_2 + 0x581) = xVar19;
    xVar32 = 0;
    if (*(uint2 *)((int8)param_2 + 0x15fe) != uStack_40) {
      xVar32 = func_0x00011d253650(uVar52,(uint8)uVar3 * (uint8)uVar21 + (uint8)uVar20 * (uint8)uVar4 + 0x40000000 >>
                                          0x1f & 0xffff);
    }
    xVar19 = func_0x00011d252ac0(xVar32,0,10);
    *(xunknown2 *)((int8)param_2 + 0x1606) = xVar19;
  }
  else {
    *(char *)((int8)param_2 + 0x15f7) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x1750a);
    *(xunknown2 *)(param_2 + 0x57e) = *(xunknown2 *)(iVar25 + 0x1750c);
    *(xunknown2 *)((int8)param_2 + 0x15fa) = *(xunknown2 *)(iVar25 + 0x1750e);
    *(xunknown2 *)(param_2 + 0x57f) = *(xunknown2 *)(iVar25 + 0x17510);
    *(xunknown2 *)((int8)param_2 + 0x15fe) = *(xunknown2 *)(iVar25 + 0x17512);
  }
  *(xunknown1 *)((int8)param_2 + 0x160e) = 0;
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(param_1 + 0xa71) == '\0') {
      xVar35 = (xunknown1)*(xunknown2 *)(iRam000000011d25dae8 + 0x17640);
    }
    else {
      xVar35 = (xunknown1)*(xunknown2 *)(iRam000000011d25dae8 + 0x1767e);
    }
    *(xunknown1 *)(param_2 + 0x586) = xVar35;
    iVar25 = iRam000000011d25dae8;
    *(char *)((int8)param_2 + 0x1619) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x17642);
    *(char *)((int8)param_2 + 0x161a) = (char)*(xunknown2 *)(iVar25 + 0x17644);
    *(char *)((int8)param_2 + 0x161b) = (char)*(xunknown2 *)(iVar25 + 0x17646);
    *(char *)((int8)param_2 + 0x161d) = (char)*(xunknown2 *)(iVar25 + 0x17648);
    uVar3 = *(uint2 *)(iVar25 + 0x1764a);
    *(uint2 *)((int8)param_2 + 0x161e) = uVar3;
    uVar4 = *(uint2 *)(iVar25 + 0x17652);
    *(uint2 *)((int8)param_2 + 0x1626) = uVar4;
    *(xunknown2 *)(param_2 + 0x58a) = *(xunknown2 *)(iVar25 + 0x17654);
    *(xunknown2 *)((int8)param_2 + 0x162a) = *(xunknown2 *)(iVar25 + 0x17656);
    *(xunknown2 *)(param_2 + 0x58b) = *(xunknown2 *)(iVar25 + 0x17658);
    *(xunknown2 *)((int8)param_2 + 0x162e) = *(xunknown2 *)(iVar25 + 0x1765a);
    *(xunknown2 *)(param_2 + 0x58e) = *(xunknown2 *)(iVar25 + 0x17664);
    *(xunknown2 *)(param_2 + 0x590) = *(xunknown2 *)(iVar25 + 0x1766c);
    *(xunknown2 *)((int8)param_2 + 0x1642) = *(xunknown2 *)(iVar25 + 0x1766e);
    *(xunknown2 *)(param_2 + 0x591) = *(xunknown2 *)(iVar25 + 0x17670);
    *(xunknown2 *)((int8)param_2 + 0x1646) = *(xunknown2 *)(iVar25 + 0x17672);
    *(xunknown2 *)(param_2 + 0x592) = *(xunknown2 *)(iVar25 + 0x17674);
    puVar55 = puRam000000011d25dac8;
    puVar54 = puRam000000011d25dad8;
    puVar58 = puRam000000011d25dad0;
    puVar60 = puRam000000011d25dae0;
  }
  else {
    if (*(char *)(param_1 + 9) == '\0') {
      if (*(char *)(param_1 + 10) == '\0' && *(uint4 *)(param_1 + 0xa74) - 1 < 5) {
        *(char *)(param_2 + 0x586) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x13be0);
      }
      else {
        *(char *)(param_2 + 0x586) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x13ba0);
      }
    }
    else {
      *(char *)(param_2 + 0x586) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x13bde);
    }
    iVar25 = iRam000000011d25dae8;
    *(char *)((int8)param_2 + 0x1619) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x13ba2);
    *(char *)((int8)param_2 + 0x161a) = (char)*(xunknown2 *)(iVar25 + 0x13ba4);
    *(char *)((int8)param_2 + 0x161b) = (char)*(xunknown2 *)(iVar25 + 0x13ba6);
    *(char *)((int8)param_2 + 0x161d) = (char)*(xunknown2 *)(iVar25 + 0x13ba8);
    uVar3 = *(uint2 *)(iVar25 + 0x13baa);
    *(uint2 *)((int8)param_2 + 0x161e) = uVar3;
    uVar4 = *(uint2 *)(iVar25 + 0x13bb2);
    *(uint2 *)((int8)param_2 + 0x1626) = uVar4;
    *(xunknown2 *)(param_2 + 0x58a) = *(xunknown2 *)(iVar25 + 0x13bb4);
    *(xunknown2 *)((int8)param_2 + 0x162a) = *(xunknown2 *)(iVar25 + 0x13bb6);
    *(xunknown2 *)(param_2 + 0x58b) = *(xunknown2 *)(iVar25 + 0x13bb8);
    *(xunknown2 *)((int8)param_2 + 0x162e) = *(xunknown2 *)(iVar25 + 0x13bba);
    *(xunknown2 *)(param_2 + 0x58e) = *(xunknown2 *)(iVar25 + 0x13bc4);
    *(xunknown2 *)(param_2 + 0x590) = *(xunknown2 *)(iVar25 + 0x13bcc);
    *(xunknown2 *)((int8)param_2 + 0x1642) = *(xunknown2 *)(iVar25 + 0x13bce);
    *(xunknown2 *)(param_2 + 0x591) = *(xunknown2 *)(iVar25 + 0x13bd0);
    *(xunknown2 *)((int8)param_2 + 0x1646) = *(xunknown2 *)(iVar25 + 0x13bd2);
    *(xunknown2 *)(param_2 + 0x592) = *(xunknown2 *)(iVar25 + 0x13bd4);
    puVar55 = puRam000000011d25daa8;
    puVar54 = puRam000000011d25dab8;
    puVar58 = puRam000000011d25dab0;
    puVar60 = puRam000000011d25dac0;
  }
  *(uint2 *)(param_2 + 0x589) = puVar60[1];
  *(uint2 *)(param_2 + 0x58d) = *puVar54;
  *(uint2 *)((int8)param_2 + 0x1636) = puVar54[2];
  *(uint2 *)((int8)param_2 + 0x163e) = puVar58[1];
  *(uint2 *)((int8)param_2 + 0x164e) = *puVar55;
  *(uint2 *)(param_2 + 0x594) = puVar55[2];
  uVar38 = 0;
  if ((uint4)uVar4 != (uint4)uVar3) {
    if ((uint4)*puVar60 == (uint4)puVar60[1]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar4;
      iVar41 = (uint4)puVar60[1] - (uint4)*puVar60;
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,6);
  *(xunknown2 *)(param_2 + 0x588) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)((int8)param_2 + 0x161e) != (uint4)*(uint2 *)(param_2 + 0x58a)) {
    if ((uint4)puVar60[1] == (uint4)puVar60[2]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(param_2 + 0x58a) - (uint4)*(uint2 *)((int8)param_2 + 0x161e);
      iVar41 = (uint4)puVar60[2] - (uint4)puVar60[1];
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,6);
  *(xunknown2 *)((int8)param_2 + 0x1622) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)(param_2 + 0x590) != (uint4)*(uint2 *)(param_2 + 0x58e)) {
    if ((uint4)*puVar58 == (uint4)puVar58[1]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(param_2 + 0x58e) - (uint4)*(uint2 *)(param_2 + 0x590);
      iVar41 = (uint4)puVar58[1] - (uint4)*puVar58;
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,6);
  *(xunknown2 *)((int8)param_2 + 0x163a) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)(param_2 + 0x58e) != (uint4)*(uint2 *)((int8)param_2 + 0x1642)) {
    if ((uint4)puVar58[1] == (uint4)puVar58[2]) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)((int8)param_2 + 0x1642) - (uint4)*(uint2 *)(param_2 + 0x58e);
      iVar41 = (uint4)puVar58[2] - (uint4)puVar58[1];
      if (iVar41 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)-iVar41;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar46 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar29 = (uint8)iVar41;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar29;
          }
        }
        else {
          uVar38 = 0;
          if (uVar29 != 0) {
            uVar38 = (uVar46 + (int8)(iVar41 >> 1)) / uVar29;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,6);
  *(xunknown2 *)(param_2 + 0x58f) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)((int8)param_2 + 0x162a) != (uint4)*(uint2 *)(param_2 + 0x58b)) {
    if ((uint4)*puVar54 * 0x400 == (uint4)puVar54[1] * 0x400) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(param_2 + 0x58b) - (uint4)*(uint2 *)((int8)param_2 + 0x162a);
      uVar21 = (uint4)puVar54[1] * 0x400 + (uint4)*puVar54 * -0x400;
      if ((int4)uVar21 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)((-uVar21 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar46 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (int8)(uVar29 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar46;
          }
        }
        else {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (uVar29 + (int8)((int4)uVar21 >> 1)) / uVar46;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,1,7);
  *(xunknown2 *)(param_2 + 0x58c) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)(param_2 + 0x58b) != (uint4)*(uint2 *)((int8)param_2 + 0x162e)) {
    if ((uint4)puVar54[2] * 0x400 == (uint4)puVar54[3] * 0x400) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)((int8)param_2 + 0x162e) - (uint4)*(uint2 *)(param_2 + 0x58b);
      uVar21 = (uint4)puVar54[3] * 0x400 + (uint4)puVar54[2] * -0x400;
      if ((int4)uVar21 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)((-uVar21 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar46 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (int8)(uVar29 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar46;
          }
        }
        else {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (uVar29 + (int8)((int4)uVar21 >> 1)) / uVar46;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,1,7);
  *(xunknown2 *)((int8)param_2 + 0x1632) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)(param_2 + 0x591) != (uint4)*(uint2 *)((int8)param_2 + 0x1646)) {
    if ((uint4)*puVar55 * 0x400 == (uint4)puVar55[1] * 0x400) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)((int8)param_2 + 0x1646) - (uint4)*(uint2 *)(param_2 + 0x591);
      uVar21 = (uint4)puVar55[1] * 0x400 + (uint4)*puVar55 * -0x400;
      if ((int4)uVar21 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)((-uVar21 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar46 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (int8)(uVar29 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar46;
          }
        }
        else {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (uVar29 + (int8)((int4)uVar21 >> 1)) / uVar46;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,1,7);
  *(xunknown2 *)((int8)param_2 + 0x164a) = xVar19;
  uVar38 = 0;
  if ((uint4)*(uint2 *)((int8)param_2 + 0x1646) != (uint4)*(uint2 *)(param_2 + 0x592)) {
    if ((uint4)puVar55[2] * 0x400 == (uint4)puVar55[3] * 0x400) {
      uVar38 = 0x7fffffff;
    }
    else {
      uVar20 = (uint4)*(uint2 *)(param_2 + 0x592) - (uint4)*(uint2 *)((int8)param_2 + 0x1646);
      uVar21 = (uint4)puVar55[3] * 0x400 + (uint4)puVar55[2] * -0x400;
      if ((int4)uVar21 < 1) {
        uVar38 = -(uint8)(-uVar20 >> 0x1f);
        uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar25 = (int8)(int4)-uVar21;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)(uVar46 - (int8)(int4)((1 - uVar21 >> 1) - 1)) / iVar25;
          }
        }
        else {
          uVar38 = 0;
          if (iVar25 != 0) {
            uVar38 = (int8)((-uVar21 >> 1) + uVar46) / iVar25;
          }
        }
      }
      else {
        uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar46 = (uint8)(int4)uVar21;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (int8)(uVar29 - (int8)(int4)((uVar21 >> 1) - 1)) / (int8)uVar46;
          }
        }
        else {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (uVar29 + (int8)((int4)uVar21 >> 1)) / uVar46;
          }
        }
      }
    }
  }
  xVar19 = func_0x00011d252ac0(uVar38,1,7);
  *(xunknown2 *)(param_2 + 0x593) = xVar19;
  *(xunknown2 *)(param_2 + 0x584) = 0;
  *(xunknown2 *)((int8)param_2 + 0x1612) = 0;
  *(xunknown2 *)(param_2 + 0x585) = 0;
  *(xunknown2 *)((int8)param_2 + 0x1616) = 0;
  *(xunknown1 *)(param_2 + 0x587) = 0;
  *(xunknown2 *)((int8)param_2 + 0x1652) = 0x200;
  *(xunknown2 *)(param_2 + 0x595) = 0;
  *(xunknown2 *)((int8)param_2 + 0x1656) = 0;
  *(xunknown2 *)(param_2 + 0x596) = 0;
  *(xunknown2 *)((int8)param_2 + 0x165a) = 0;
  *(xunknown2 *)(param_2 + 0x597) = 0x3ff;
  *(xunknown2 *)((int8)param_2 + 0x165e) = 0;
  *(xunknown2 *)(param_2 + 0x598) = 0x400;
  *(xunknown2 *)((int8)param_2 + 0x1662) = 0x400;
  *(xunknown2 *)(param_2 + 0x599) = 0;
  *(xunknown2 *)((int8)param_2 + 0x1666) = 0;
  *(xunknown2 *)(param_2 + 0x59a) = 0;
  *(xunknown2 *)((int8)param_2 + 0x166a) = 0;
  F_820930(param_1,param_2 + 0x59b,param_3 + 0x50);
  uVar20 = *(uint4 *)(param_1 + 0xa74);
  iVar25 = iRam000000011d25dae8;
joined_r0x00011d25b6e4:
  iRam000000011d25dae8 = iVar25;
  if (uVar20 == 7) {
    *(xunknown2 *)(param_2 + 0x946) = 0x800;
    *(xunknown1 *)((int8)param_2 + 0x251a) = 0;
    func_0x00011ca3625c(param_2 + 0x947,0,10);
    func_0x00011ca3625c((int8)param_2 + 0x2526,0,10);
    func_0x00011ca3625c(param_2 + 0x94c,0,8);
    *(xunknown2 *)(param_2 + 0x94e) = 0x3ff;
    *(xunknown2 *)((int8)param_2 + 0x253a) = 0;
    *(xunknown2 *)(param_3 + 0x80) = 0;
    *(xunknown1 *)(param_3 + 0x82) = 0;
    *(xunknown2 *)(param_3 + 0x84) = 0;
    *(xunknown2 *)(param_3 + 0x86) = 0;
    *(xunknown2 *)(param_3 + 0x88) = 0;
    *(xunknown2 *)(param_3 + 0x8a) = 0;
    *(xunknown2 *)(param_3 + 0x8c) = 0;
    return;
  }
  iVar24 = (int8)*(int2 *)(param_1 + 0x1fa);
  if ((uVar20 & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d25dd30,9,iVar24,&uStack_28);
    if (*(char *)(param_1 + 0xa71) == '\0') {
      xVar35 = *(xunknown1 *)(iRam000000011d25dae8 + 0x144a6);
    }
    else {
      xVar35 = *(xunknown1 *)(iRam000000011d25dae8 + 0x144ae);
    }
    *(xunknown1 *)(param_2 + 0x946) = xVar35;
    iVar25 = iRam000000011d25dae8;
    *(char *)((int8)param_2 + 0x2519) = (char)*(xunknown2 *)(iRam000000011d25dae8 + 0x144a8);
    cVar16 = *(char *)(iVar25 + 0x144aa);
    *(char *)((int8)param_2 + 0x251a) = cVar16;
  }
  else if (*(char *)(param_1 + 10) == '\0') {
    if (*(char *)(param_1 + 9) == '\0') {
      *(char *)(param_2 + 0x946) = (char)*(xunknown2 *)(iVar25 + 0x12d82);
      *(char *)((int8)param_2 + 0x2519) = (char)*(xunknown2 *)(iVar25 + 0x12d84);
      *(char *)((int8)param_2 + 0x251a) = (char)*(xunknown2 *)(iVar25 + 0x12d86);
      func_0x00011d2629b0(xRam000000011d25dd48,7,iVar24,&uStack_28);
      cVar16 = *(char *)((int8)param_2 + 0x251a);
    }
    else {
      *(char *)(param_2 + 0x946) = (char)*(xunknown2 *)(iVar25 + 0x12d8e);
      *(char *)((int8)param_2 + 0x2519) = (char)*(xunknown2 *)(iVar25 + 0x12d84);
      *(char *)((int8)param_2 + 0x251a) = (char)*(xunknown2 *)(iVar25 + 0x12d86);
      func_0x00011d2629b0(xRam000000011d25dd40,7,iVar24,&uStack_28);
      cVar16 = *(char *)((int8)param_2 + 0x251a);
    }
  }
  else {
    *(char *)(param_2 + 0x946) = (char)*(xunknown2 *)(iVar25 + 0x12d88);
    *(char *)((int8)param_2 + 0x2519) = (char)*(xunknown2 *)(iVar25 + 0x12d8a);
    *(char *)((int8)param_2 + 0x251a) = (char)*(xunknown2 *)(iVar25 + 0x12d8c);
    func_0x00011d2629b0(xRam000000011d25dd38,7,iVar24,&uStack_28);
    cVar16 = *(char *)((int8)param_2 + 0x251a);
  }
  uVar3 = *puStack_20;
  uVar4 = *puStack_18;
  uVar5 = puStack_20[1];
  uVar6 = puStack_18[1];
  iVar8 = (int2)((uint8)puStack_18[2] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[2] + 0x40000000 >>
                0x1f);
  iVar41 = (int4)iVar8;
  iVar9 = (int2)((uint8)puStack_18[3] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[3] + 0x40000000 >>
                0x1f);
  iVar45 = (int4)iVar9;
  iVar10 = (int2)((uint8)puStack_18[4] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[4] + 0x40000000 >>
                 0x1f);
  iVar22 = (int4)iVar10;
  iVar11 = (int4)(int2)((uint8)puStack_18[5] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[5] + 0x40000000
                       >> 0x1f);
  uVar46 = (uint8)puStack_18[6] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[6] + 0x40000000 >> 0x1f;
  uVar20 = (uint4)uVar46 & 0xffff;
  *(int2 *)(param_2 + 0x94c) = (int2)uVar46;
  *(int2 *)((int8)param_2 + 0x2532) =
       (int2)((uint8)puStack_18[7] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[7] + 0x40000000 >> 0x1f);
  *(int2 *)(param_2 + 0x94d) =
       (int2)((uint8)puStack_18[8] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[8] + 0x40000000 >> 0x1f);
  *(int2 *)((int8)param_2 + 0x2536) =
       (int2)((uint8)puStack_18[9] * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)puStack_20[9] + 0x40000000 >> 0x1f);
  iVar18 = (int2)((uint8)uVar4 * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)uVar3 + 0x40000000 >> 0x1f);
  *(int2 *)(param_2 + 0x947) = iVar18;
  iVar7 = (int2)((uint8)uVar6 * (uint8)uStack_24 + (uint8)uStack_28 * (uint8)uVar5 + 0x40000000 >> 0x1f);
  *(int2 *)((int8)param_2 + 0x251e) = iVar7;
  *(int2 *)(param_2 + 0x948) = iVar8;
  *(int2 *)((int8)param_2 + 0x2522) = iVar9;
  *(int2 *)(param_2 + 0x949) = iVar10;
  iVar12 = (int4)iVar18;
  iVar13 = (int4)iVar7;
  uVar38 = 0;
  if (cVar16 == '\0') {
    if (iVar12 != iVar13) {
      uVar38 = func_0x00011d253650();
    }
    xVar19 = func_0x00011d252ac0(uVar38,7,3);
    *(xunknown2 *)((int8)param_2 + 0x2526) = xVar19;
    xVar32 = 0;
    if (iVar41 != iVar13) {
      xVar32 = func_0x00011d253650(*(xunknown2 *)(param_2 + 0x94c),*(xunknown2 *)((int8)param_2 + 0x2532),iVar13,
                                   iVar41);
    }
    xVar19 = func_0x00011d252ac0(xVar32,7,3);
    *(xunknown2 *)(param_2 + 0x94a) = xVar19;
    uVar38 = 0;
    if (iVar41 != iVar45) {
      if ((uint4)*(uint2 *)((int8)param_2 + 0x2532) == (uint4)*(uint2 *)(param_2 + 0x94d)) {
        uVar38 = 0x7fffffff;
      }
      else {
        uVar20 = iVar45 - iVar41;
        iVar41 = (uint4)*(uint2 *)(param_2 + 0x94d) - (uint4)*(uint2 *)((int8)param_2 + 0x2532);
        if (iVar41 < 1) {
          uVar38 = -(uint8)(-uVar20 >> 0x1f);
          uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          iVar25 = (int8)-iVar41;
          if ((int8)uVar38 < 0) {
            uVar38 = 0;
            if (iVar25 != 0) {
              uVar38 = (int8)(uVar46 - (int8)(int4)((1U - iVar41 >> 1) - 1)) / iVar25;
            }
          }
          else {
            uVar38 = 0;
            if (iVar25 != 0) {
              uVar38 = (int8)(((uint4)-iVar41 >> 1) + uVar46) / iVar25;
            }
          }
        }
        else {
          uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar46 = (uint8)iVar41;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (int8)(uVar29 - (int8)(int4)((iVar41 + 1U >> 1) - 1)) / (int8)uVar46;
            }
          }
          else {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (uVar29 + (int8)(iVar41 >> 1)) / uVar46;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar38,7,3);
    *(xunknown2 *)((int8)param_2 + 0x252a) = xVar19;
    xVar32 = 0;
    if (iVar45 != iVar22) {
      xVar32 = func_0x00011d253650(*(xunknown2 *)(param_2 + 0x94d),*(xunknown2 *)((int8)param_2 + 0x2536),iVar45,
                                   iVar22);
    }
    xVar19 = func_0x00011d252ac0(xVar32,7,3);
    *(xunknown2 *)(param_2 + 0x94b) = xVar19;
    uVar3 = *(uint2 *)((int8)param_2 + 0x2536);
    uVar38 = 0;
    if (iVar22 != iVar11) {
      if (uVar3 == 0x3ff) {
        uVar38 = 0x7fffffff;
      }
      else {
        uVar20 = iVar11 - iVar22;
        iVar41 = 0x3ff - (uint4)uVar3;
        if (iVar41 == 0) {
          uVar21 = 0x7fffffff;
          if ((int4)uVar20 < 0) {
            uVar21 = 0x80000000;
          }
          uVar38 = (uint8)uVar21;
        }
        else if (iVar41 < 1) {
          uVar38 = -(uint8)(-uVar20 >> 0x1f);
          uVar29 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          uVar46 = (uint8)-iVar41;
          if ((int8)uVar38 < 0) {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (int8)(uVar29 - (int8)((int4)(uVar3 - 0x3fe) / 2 + -1)) / (int8)uVar46;
            }
          }
          else {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (uVar29 + (int8)(-iVar41 >> 1)) / uVar46;
            }
          }
        }
        else {
          uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar46 = (uint8)iVar41;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (int8)(uVar29 - (int8)((int4)(0x400 - (uint4)uVar3) / 2 + -1)) / (int8)uVar46;
            }
          }
          else {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (uVar29 + (int8)(iVar41 >> 1)) / uVar46;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar38,7,3);
    *(xunknown2 *)((int8)param_2 + 0x252e) = xVar19;
    *(xunknown2 *)(param_2 + 0x94e) = 0x3ff;
    *(xunknown2 *)((int8)param_2 + 0x253a) = 0;
    *(xunknown2 *)(param_3 + 0x80) = 0;
    cVar16 = *(char *)(param_1 + 0x2c);
  }
  else {
    if (iVar12 != iVar13) {
      if ((uVar46 & 0xffff) == 0) {
        uVar38 = 0x7fffffff;
      }
      else {
        uVar38 = -(uint8)((uint4)(iVar13 - iVar12) >> 0x1f);
        uVar29 = uVar38 & 0xffff000000000000 | (uint8)(uint4)(iVar13 - iVar12) << 0x10;
        uVar46 = uVar46 & 0xffff;
        if ((int8)uVar38 < 0) {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = (int8)(uVar29 - (int8)(((int4)(uVar20 + 1) >> 1) + -1)) / (int8)uVar46;
          }
        }
        else {
          uVar38 = 0;
          if (uVar46 != 0) {
            uVar38 = ((uVar20 >> 1) + uVar29) / uVar46;
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar38,7,3);
    *(xunknown2 *)((int8)param_2 + 0x2526) = xVar19;
    uVar3 = *(uint2 *)(param_2 + 0x94c);
    uVar38 = 0;
    if (iVar11 != iVar13) {
      if (uVar3 == 0x3ff) {
        uVar38 = 0x7fffffff;
      }
      else {
        uVar20 = iVar11 - iVar13;
        iVar11 = 0x3ff - (uint4)uVar3;
        if (iVar11 == 0) {
          uVar21 = 0x7fffffff;
          if ((int4)uVar20 < 0) {
            uVar21 = 0x80000000;
          }
          uVar38 = (uint8)uVar21;
        }
        else if (iVar11 < 1) {
          uVar38 = -(uint8)(-uVar20 >> 0x1f);
          uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          uVar29 = (uint8)-iVar11;
          if ((int8)uVar38 < 0) {
            uVar38 = 0;
            if (uVar29 != 0) {
              uVar38 = (int8)(uVar46 - (int8)((int4)(uVar3 - 0x3fe) / 2 + -1)) / (int8)uVar29;
            }
          }
          else {
            uVar38 = 0;
            if (uVar29 != 0) {
              uVar38 = (uVar46 + (int8)(-iVar11 >> 1)) / uVar29;
            }
          }
        }
        else {
          uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar46 = (uint8)iVar11;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (int8)(uVar29 - (int8)((int4)(0x400 - (uint4)uVar3) / 2 + -1)) / (int8)uVar46;
            }
          }
          else {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (uVar29 + (int8)(iVar11 >> 1)) / uVar46;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar38,7,3);
    *(xunknown2 *)(param_2 + 0x94a) = xVar19;
    xVar32 = 0;
    if (iVar41 != iVar45) {
      xVar32 = func_0x00011d253650(0,*(xunknown2 *)(param_2 + 0x94d),iVar41,iVar45);
    }
    xVar19 = func_0x00011d252ac0(xVar32,7,3);
    *(xunknown2 *)((int8)param_2 + 0x252a) = xVar19;
    uVar3 = *(uint2 *)(param_2 + 0x94d);
    uVar38 = 0;
    if (iVar45 != iVar22) {
      if (uVar3 == 0x3ff) {
        uVar38 = 0x7fffffff;
      }
      else {
        uVar20 = iVar22 - iVar45;
        iVar41 = 0x3ff - (uint4)uVar3;
        if (iVar41 == 0) {
          uVar21 = 0x7fffffff;
          if ((int4)uVar20 < 0) {
            uVar21 = 0x80000000;
          }
          uVar38 = (uint8)uVar21;
        }
        else if (iVar41 < 1) {
          uVar38 = -(uint8)(-uVar20 >> 0x1f);
          uVar46 = uVar38 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          uVar29 = (uint8)-iVar41;
          if ((int8)uVar38 < 0) {
            uVar38 = 0;
            if (uVar29 != 0) {
              uVar38 = (int8)(uVar46 - (int8)((int4)(uVar3 - 0x3fe) / 2 + -1)) / (int8)uVar29;
            }
          }
          else {
            uVar38 = 0;
            if (uVar29 != 0) {
              uVar38 = (uVar46 + (int8)(-iVar41 >> 1)) / uVar29;
            }
          }
        }
        else {
          uVar29 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar46 = (uint8)iVar41;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (int8)(uVar29 - (int8)((int4)(0x400 - (uint4)uVar3) / 2 + -1)) / (int8)uVar46;
            }
          }
          else {
            uVar38 = 0;
            if (uVar46 != 0) {
              uVar38 = (uVar29 + (int8)(iVar41 >> 1)) / uVar46;
            }
          }
        }
      }
    }
    xVar19 = func_0x00011d252ac0(uVar38,7,3);
    *(xunknown2 *)(param_2 + 0x94b) = xVar19;
    *(xunknown2 *)((int8)param_2 + 0x252e) = xVar19;
    *(xunknown2 *)(param_2 + 0x94e) = 0x3ff;
    *(xunknown2 *)((int8)param_2 + 0x253a) = 0;
    *(xunknown2 *)(param_3 + 0x80) = 0;
    cVar16 = *(char *)(param_1 + 0x2c);
  }
  if (cVar16 == '\x04') {
    *(xunknown1 *)(param_3 + 0x82) = 1;
    *(xunknown2 *)(param_3 + 0x84) = 0xffc0;
    *(xunknown2 *)(param_3 + 0x86) = 0x24;
    *(xunknown2 *)(param_3 + 0x88) = 0;
    *(xunknown2 *)(param_3 + 0x8a) = 0;
    *(xunknown2 *)(param_3 + 0x8c) = 0;
  }
  else if (*(char *)(param_1 + 0xf) == '\n') {
    *(xunknown1 *)(param_3 + 0x82) = 0;
    *(xunknown2 *)(param_3 + 0x84) = 0;
    *(xunknown2 *)(param_3 + 0x86) = 0;
    *(xunknown2 *)(param_3 + 0x88) = 0;
    *(xunknown2 *)(param_3 + 0x8a) = 0;
    *(xunknown2 *)(param_3 + 0x8c) = 0;
  }
  else {
    *(xunknown1 *)(param_3 + 0x82) = 1;
    if (*(uint1 *)(param_1 + 0xf) < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d25c530. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d25dd50 + (uint8)*(uint1 *)(param_1 + 0xf) * 2) * 4 + 0x11d25c534))();
      return;
    }
    *(xunknown1 *)(param_3 + 0x82) = 0;
    *(xunknown2 *)(param_3 + 0x84) = 0;
    *(xunknown2 *)(param_3 + 0x86) = 0;
    *(xunknown2 *)(param_3 + 0x88) = 0;
    *(xunknown2 *)(param_3 + 0x8a) = 0;
    *(xunknown2 *)(param_3 + 0x8c) = 0;
  }
  return;
}
