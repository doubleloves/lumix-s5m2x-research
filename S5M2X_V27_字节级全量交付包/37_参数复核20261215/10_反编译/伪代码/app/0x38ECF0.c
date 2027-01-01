
xunknown1 F_38ECF0(uint4 param_1)

{
  bool bVar1;
  char cVar2;
  int4 iVar3;
  xunknown1 xVar4;
  xunknown1 xVar5;
  int8 *piVar6;
  bool bVar7;
  char cVar8;
  uint1 uVar9;
  uint1 uVar10;
  xunknown2 xVar11;
  uint2 uVar12;
  int4 iVar13;
  uint4 uVar14;
  uint4 uVar15;
  uint4 uVar16;
  int4 iVar17;
  xunknown4 xVar18;
  int4 iVar19;
  uint4 uVar20;
  char *pcVar21;
  int2 *piVar22;
  int2 iVar23;
  xunknown4 *pxVar24;
  uint8 uVar25;
  uint1 uVar26;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 iVar27;
  char *pcVar28;
  int8 iVar29;
  uint2 uVar30;
  uint2 uVar31;
  int8 unaff_x28;
  uint4 uStack0000000000000060;
  xunknown8 xStack0000000000000088;
  xunknown8 xStack0000000000000090;
  xunknown4 xStack0000000000000098;
  xunknown4 xStack000000000000009c;
  uint4 uStack00000000000000a0;
  int4 iStack00000000000000a4;
  int4 iStack00000000000000a8;
  xunknown2 xStack00000000000000ac;
  xunknown2 xStack00000000000000ae;
  xunknown2 xStack00000000000000b0;
  xunknown4 xStack00000000000000b4;
  xunknown4 xStack00000000000000b8;
  xunknown2 xStack00000000000000bc;
  xunknown2 xStack00000000000000be;
  xunknown2 xStack00000000000000c0;
  xunknown2 xStack00000000000000c2;
  uint4 uStack00000000000000c4;
  xunknown1 xStack00000000000000c8;
  
  iVar27 = *(int8 *)(unaff_x19 + 0x468);
  uVar10 = *(uint1 *)(iVar27 + 5);
  if (uVar10 == 3) {
    if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x2f32) != '\x01') goto code_r0x00011cdc4d80;
    bVar7 = *(char *)(iVar27 + 0x86) == '\0';
    bVar1 = param_1 != 1 || bVar7;
    if (param_1 == 1 && !bVar7) goto code_r0x00011cdc4d88;
    *(int2 *)(iVar27 + 6) = *(int2 *)(iVar27 + 6) + 1;
    cVar8 = func_0x00011cd899a0();
    if ((cVar8 != '\0') && ((*(uint1 *)(iVar27 + 0x6f8) & 1) == 0)) {
      func_0x00011cda1aa0(1,0);
    }
    if (((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x730) >> 2 & 1) == 0) ||
       (*(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 6) < 2)) {
code_r0x00011cdc5ff0:
      cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
      if (cVar8 != '\x01') goto code_r0x00011cdc51f8;
      if (*(int2 *)(*(int8 *)(unaff_x19 + 0x468) + 6) == 1) {
        *puRam000000011cdc74e0 = 0;
        *puRam000000011cdc74e8 = 0;
      }
code_r0x00011cdc6028:
      iVar27 = *(int8 *)(unaff_x19 + 0x468);
      if (*(int4 *)(iVar27 + 0x40) != -0x800000) {
        iVar17 = *(int4 *)(iVar27 + 0x3c) - *(int4 *)(iVar27 + 0x40);
        iVar19 = -iVar17;
        if (-1 < iVar17) {
          iVar19 = iVar17;
        }
        if ((int4)(uint4)*(uint2 *)(iVar27 + 10) < iVar19) {
          *(int2 *)(iVar27 + 10) = (int2)iVar19;
        }
      }
      cVar8 = (char)*(xunknown2 *)(iRam000000011cdc7498 + 0x54ee);
      iVar27 = *(int8 *)(unaff_x19 + 0x468);
      *(char *)(iVar27 + 0x86) = cVar8;
      if (1 < *(uint2 *)(iVar27 + 0x71a)) {
        *(char *)(iVar27 + 0x86) = cVar8 + (char)*(uint2 *)(iVar27 + 0x71a) + -1;
      }
code_r0x00011cdc6088:
      cVar8 = func_0x00011cda5ba0();
      if (cVar8 == '\0') {
        uVar10 = *(uint1 *)(iRam000000011cdc7498 + 0x54b8);
      }
      else {
code_r0x00011cdc6170:
        uVar10 = *(uint1 *)(iRam000000011cdc7498 + 0x54b9);
      }
      uVar15 = (uint4)uVar10;
      func_0x00011d272ca0(*piRam000000011cdc74c8 + 0x20);
      cVar8 = func_0x00011cda37c0();
      if (cVar8 == '\0') {
        uVar15 = uVar15 + 1;
        if (1 < *(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x71a)) goto code_r0x00011cdc60d8;
      }
      else if ((1 < *(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x71a)) && (uVar15 != 0)) {
code_r0x00011cdc60d8:
        uVar15 = uVar15 - 1 & 0xffff;
      }
      iVar27 = *(int8 *)(unaff_x19 + 0x468);
      if (*(int4 *)(iVar27 + 0x5cc) == 6) {
code_r0x00011cdc62e0:
        uVar16 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b7);
      }
      else {
        if ((**(uint1 **)(iVar27 + 0x7a8) >> 3 & 1) == 0) {
          if ((*(uint1 *)(iVar27 + 0x6fb) >> 4 & 1) != 0) goto code_r0x00011cdc62e0;
          if ((*(uint1 *)(iVar27 + 0x6fa) >> 1 & 1) == 0) goto code_r0x00011cdc6110;
        }
        else {
          if ((*(uint1 *)(iVar27 + 0x6fa) >> 1 & 1) == 0) {
            if (*(uint1 *)(iVar27 + 0xaf) < 2) {
              uVar16 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b5);
            }
            else {
code_r0x00011cdc6110:
              uVar16 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b4);
            }
            goto code_r0x00011cdc611c;
          }
          if ((*(uint1 *)(iVar27 + 0x6fb) >> 4 & 1) != 0) goto code_r0x00011cdc62e0;
        }
        uVar16 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54bb);
      }
code_r0x00011cdc611c:
      uStack0000000000000060 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b6);
      uVar31 = *(uint2 *)(iRam000000011cdc7498 + 0x54b0);
      uVar30 = *(uint2 *)(iRam000000011cdc7498 + 0x54b2);
      if (*(char *)((int8)piRam000000011cdc74c8 + 0xc) == '\x02') {
        if (uVar31 != 0) {
          uVar31 = uVar31 - 1;
        }
        if (uVar30 != 0) {
          uVar30 = uVar30 - 1;
        }
      }
    }
    else {
      if ((*pcRam000000011cdc74f0 == '\0') &&
         ((*pcRam000000011cdc7508 == '\0' && ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0x8d0) & 1) != 0)))) {
        cVar8 = func_0x00011cdaf680();
        if (((cVar8 == '\0') &&
            (((char)piRam000000011cdc74c8[0x1b] == '\0' &&
             ((*(char *)(iRam000000011cdc7510 + 0x10b) != '\x02' || (*(uint2 *)(iRam000000011cdc7510 + 0x1b4) < 0xb4))
             )))) && ((*(char *)(iRam000000011cdc7510 + 0x10a) != '\x01' ||
                      (*(int4 *)(*(int8 *)(unaff_x28 + 0x480) + 0x175c) != 1)))) {
          pcVar21 = *(char **)(unaff_x19 + 0x468);
          iVar19 = *(int4 *)(pcVar21 + 0x38);
          iVar17 = *(int4 *)(pcVar21 + 0x3c);
          uVar16 = iVar19 - iVar17;
          uVar15 = -uVar16;
          if (-1 < (int4)uVar16) {
            uVar15 = uVar16;
          }
          iVar13 = *(int4 *)((int8)piRam000000011cdc74c8 + 0x6c);
          iVar3 = 0;
          if (iVar13 != 0) {
            iVar3 = (int4)(((*(int4 *)(piRam000000011cdc7518 + (uint8)(uint1)pcVar21[0x8e] * 0x1e6 + 0x1b6) +
                            *(int4 *)((int8)piRam000000011cdc74c8 + 0x74)) - iVar13) * uVar15) / iVar13;
          }
          if (*(uint2 *)(pcVar21 + 10) >> 1 < uVar15) {
            if ((**(uint1 **)(pcVar21 + 0x740) & 1) == 0) {
code_r0x00011cdc5f0c:
              pcVar21 = *(char **)(unaff_x19 + 0x468);
              *(int4 *)(pcVar21 + 0x72c) = iVar19;
              xStack0000000000000090._4_4_ = 2;
              xStack0000000000000098 = func_0x00011cd76ac0(*piRam000000011cdc74c8);
              xStack000000000000009c = 8;
              if (*pcVar21 == '\x01') {
                iStack00000000000000a4 = iVar17 + iVar3;
                iStack00000000000000a8 = *(int4 *)(pcVar21 + 0x38) + iVar3;
              }
              else {
                iStack00000000000000a8 = iVar17 - iVar3;
                iStack00000000000000a4 = *(int4 *)(pcVar21 + 0x38) - iVar3;
              }
              uStack00000000000000a0 = (uint4)(*pcVar21 == '\x01');
              xStack00000000000000ac = func_0x00011cda53c0(iStack00000000000000a8 - iStack00000000000000a4);
              piVar6 = piRam000000011cdc74c8;
              xStack00000000000000ae = 0;
              iVar27 = *(int8 *)(unaff_x19 + 0x468);
              xStack00000000000000b0 = 0;
              if (*(uint2 *)(iVar27 + 0x71a) != 0) {
                xStack00000000000000b0 =
                     (xunknown2)
                     (((uint4)*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) << 5) / (uint4)*(uint2 *)(iVar27 + 0x71a)
                     );
              }
              iVar29 = *(int8 *)(unaff_x28 + 0x480);
              xStack00000000000000b4 = func_0x00011cd76a70(*(xunknown4 *)(iVar29 + 0xcc4),2);
              xStack00000000000000b8 = func_0x00011cd76a70(*(xunknown4 *)(iVar29 + 0xcc4),1);
              xStack00000000000000bc = 0;
              xStack00000000000000be = *(xunknown2 *)(iVar29 + 0x144a);
              xStack00000000000000c0 = *(xunknown2 *)(iVar27 + 0x70e);
              xStack00000000000000c2 = *(xunknown2 *)(iVar27 + 0x70c);
              uStack00000000000000c4 = *(uint1 *)(iVar27 + 0x705) >> 2 & 1;
              func_0x00011cda5510(piVar6,&xStack00000000000000c8);
              *pcRam000000011cdc74f0 = '\x01';
              func_0x00011cd768b0(&xStack0000000000000090);
            }
            else if (*pcVar21 == '\x01') {
              if (*(int4 *)(pcVar21 + 0x28) < iVar19 + iVar3) goto code_r0x00011cdc5f0c;
            }
            else if ((*pcVar21 == -1) && (iVar19 - iVar3 < *(int4 *)(pcVar21 + 0x28))) goto code_r0x00011cdc5f0c;
          }
        }
        goto code_r0x00011cdc5ff0;
      }
      cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
      if (cVar8 == '\x01') goto code_r0x00011cdc6028;
code_r0x00011cdc51f8:
      if (cVar8 != '\b') {
        if (cVar8 != '\x06') goto code_r0x00011cdc6088;
        goto code_r0x00011cdc6170;
      }
      iVar27 = *(int8 *)(unaff_x19 + 0x468);
      uVar15 = (*(uint2 *)(iVar27 + 0x71a) < 2) + 3;
      if ((*(int4 *)(iVar27 + 0x5cc) == 6) || ((*(uint1 *)(iVar27 + 0x6fb) >> 4 & 1) != 0)) {
        uVar16 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b7);
      }
      else {
        uVar16 = 0xb;
      }
      uStack0000000000000060 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b6);
      cVar8 = func_0x00011cda9b50();
      if ((cVar8 == '\0') && (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x784) != '\0')) {
        uVar31 = 4;
      }
      else {
        uVar31 = *(uint2 *)(iRam000000011cdc7498 + 0x54b0);
        if ((*(char *)((int8)piRam000000011cdc74c8 + 0xc) == '\x02') && (uVar31 != 0)) {
          uVar31 = uVar31 - 1;
        }
      }
      uVar30 = *(uint2 *)(iRam000000011cdc7498 + 0x54b2);
    }
    func_0x00011cda3180();
    func_0x00011cd9d2b0();
    if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\x01') {
      *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x1c) = *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x88);
    }
    else {
      xVar11 = func_0x00011cd89bd0();
      *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x1c) = xVar11;
    }
    iVar27 = *(int8 *)(unaff_x19 + 0x468);
    iVar17 = *(int4 *)(iVar27 + 0x3c) - *(int4 *)(iVar27 + 0x40);
    iVar19 = -iVar17;
    if (-1 < iVar17) {
      iVar19 = iVar17;
    }
    xVar11 = 0;
    if (iVar19 != 0) {
      xVar11 = (xunknown2)((int4)((*(uint2 *)(iVar27 + 0x1c) & 0xff) << 8) / iVar19);
    }
    *(xunknown2 *)(iVar27 + 0x1c) = xVar11;
    func_0x00011cd9e110(0);
    func_0x00011cd9f940(0);
    uVar14 = func_0x00011cda02f0(0);
    if (*(int4 *)(iRam000000011cdc7528 + (int8)(int4)(uint4)*puRam000000011cdc7520 * 0x30c8) == 2) {
      func_0x00011cda3870(2,iRam000000011cdc7528 + (uint8)*puRam000000011cdc7520 * 0x30c8);
      cVar8 = func_0x00011cda5360(iRam000000011cdc7528 + (uint8)*puRam000000011cdc7520 * 0x30c8);
      *puRam000000011cdc74f8 = 1;
      if ((**(uint1 **)(iVar27 + 0x740) & 1) == 0) {
        *pcRam000000011cdc74f0 = '\0';
      }
    }
    else {
      cVar8 = '\0';
    }
    xVar4 = (xunknown1)uVar30;
    if (uVar14 == 0) {
      pcVar21 = *(char **)(unaff_x19 + 0x468);
      if (((uint1)pcVar21[0xa8] < 2) &&
         ((pcVar21[0xaf] == '\0' ||
          ((((*(uint2 *)(piRam000000011cdc74c8 + 1) & 0xbfff) != 1 && (*pcVar21 == -1)) &&
           (iVar19 = func_0x00011d3709c0(), iVar19 != 4)))))) {
        pcVar21 = pcRam000000011cdc7500;
        pcVar28 = *(char **)(unaff_x19 + 0x468);
        if ((1 < (uint1)pcVar28[4]) || (iVar27 = *(int8 *)(unaff_x28 + 0x480), *(char *)(iVar27 + 0x144e) != '\0'))
        goto code_r0x00011cdc5310;
        uVar10 = 0;
        if (*puRam000000011cdc74f8 == 0) goto code_r0x00011cdc7050;
        if ((*pcRam000000011cdc7500 != '\0') || ((int4)*(char *)(iRam000000011cdc7530 + 0x14) + (int4)*pcVar28 != 0))
        goto code_r0x00011cdc5508;
        **(uint1 **)(pcVar28 + 0x7d8) = **(uint1 **)(pcVar28 + 0x7d8) | 0x80;
        *pcVar21 = '\x01';
        if (*pcVar28 == '\x01') {
          if ((uint1)pcVar28[4] < 2) {
            uVar14 = 3;
            goto code_r0x00011cdc6444;
          }
          if (*(int4 *)(iVar27 + 0xd64) != 3) goto code_r0x00011cdc6a14;
          uVar14 = 3;
          goto code_r0x00011cdc551c;
        }
        if ((*(int4 *)(iVar27 + 0xd64) == 3) && (*(int4 *)(pcVar28 + 0x5cc) == 0)) {
          uVar10 = 0;
          uVar14 = 3;
          goto code_r0x00011cdc5340;
        }
code_r0x00011cdc6a14:
        param_1 = (uint4)*(uint1 *)(iVar27 + 0xaa0);
code_r0x00011cdc5374:
        iVar27 = *(int8 *)(unaff_x19 + 0x468);
        *(uint1 *)(iVar27 + 0x6fa) = *(uint1 *)(iVar27 + 0x6fa) & 0xfe;
        if (uVar30 < *(uint1 *)(iVar27 + 8)) {
          *(xunknown1 *)(iVar27 + 8) = xVar4;
        }
        iVar27 = *(int8 *)(unaff_x19 + 0x468);
        uVar10 = *(char *)(iVar27 + 0xa8) + 1;
        *(uint1 *)(iVar27 + 0xa8) = uVar10;
        if ((*(uint1 *)(*(int8 *)(iVar27 + 0x7b8) + 1) >> 6 & 1) == 0) {
          uVar14 = ((uint2)uVar10 <= *(uint2 *)(iRam000000011cdc7498 + 0x5494)) + 2;
        }
        else {
          uVar14 = 3;
        }
        pcVar21 = *(char **)(unaff_x19 + 0x468);
        if (*pcVar21 == '\x01') {
          if (((uint1)pcVar21[0x6fa] >> 2 & 1) != 0) {
            pcVar21[0x6f9] = pcVar21[0x6f9] | 0x40;
          }
        }
        else if ((*pcVar21 == -1) && (((uint1)pcVar21[0x6fa] >> 3 & 1) != 0)) {
          pcVar21[0x6f9] = pcVar21[0x6f9] | 0x80;
        }
code_r0x00011cdc53f8:
        if (uVar14 == 1) goto code_r0x00011cdc5600;
        if ((int4)uVar14 < 2) {
          if (uVar14 == 0) goto code_r0x00011cdc4d80;
        }
        else {
          if (uVar14 == 2) goto code_r0x00011cdc5530;
          if (uVar14 == 3) goto code_r0x00011cdc5414;
        }
        goto code_r0x00011cdc41ec;
      }
code_r0x00011cdc5310:
      uVar10 = 0;
code_r0x00011cdc5314:
      if (*puRam000000011cdc74f8 != 0) {
        iVar27 = *(int8 *)(unaff_x28 + 0x480);
        if ((*(int4 *)(iVar27 + 0xd64) != 3) || (uVar14 = 0, *(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) != 0)) {
code_r0x00011cdc7050:
          uVar9 = *(uint1 *)(iVar27 + 0xaa0);
          goto code_r0x00011cdc6670;
        }
code_r0x00011cdc5340:
        if ((((*(uint1 *)(*(int8 *)(*(int8 *)(unaff_x19 + 0x468) + 0x7b8) + 1) >> 1 & 1) != 0) &&
            (func_0x00011cea99b0((int8)&xStack0000000000000088 + 6,(int8)&xStack0000000000000088 + 7), cVar8 != '\0'))
           && ((xStack0000000000000088._6_1_ == '\0' ||
               (*(int2 *)(pcRam000000011cdc7468 + 0x718) < *(int2 *)(iRam000000011cdc7498 + 0x5486))))) {
          *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x705) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x705) | 8;
          uVar14 = 2;
        }
        goto code_r0x00011cdc5350;
      }
      uVar9 = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
code_r0x00011cdc6670:
      if ((*(uint2 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde0) & 0x202) != 0 || uVar9 == 7) goto code_r0x00011cdc6688;
      if ((((uVar9 != 8) || (cVar8 = func_0x00011cda9b50(), cVar8 != '\0')) ||
          (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x784) == '\0')) &&
         (cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0), cVar8 != '\x02')) {
        if (cVar8 == '\b') {
          cVar8 = func_0x00011cda9b20();
          if ((cVar8 == '\0') ||
             (((**(char **)(unaff_x19 + 0x468) != -1 || (uVar12 = func_0x00011d1cc620(), 1 < uVar12)) &&
              ((**(char **)(unaff_x19 + 0x468) != '\x01' || (uVar12 = func_0x00011d1cc620(), uVar12 < 0x1d)))))) {
            uVar14 = uVar15 + uStack0000000000000060;
          }
          else {
            uVar14 = uVar15 + uStack0000000000000060;
            if (1 < uVar15) {
              uVar14 = uVar15 - 1;
            }
          }
          uVar14 = uVar14 & 0xffff;
          uVar9 = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 4);
          if (1 < uVar9) {
            if (uVar9 == 3) goto code_r0x00011cdc68b0;
            goto code_r0x00011cdc6688;
          }
code_r0x00011cdc6aa0:
          iVar27 = *(int8 *)(unaff_x19 + 0x468);
          if (((*(uint1 *)(iVar27 + 0x6fa) & (uVar9 ^ 0xff) & 1) == 0) || (*(uint1 *)(iVar27 + 8) != uVar30)) {
code_r0x00011cdc6ab0:
            cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            if ((uVar15 <= uVar14) || (cVar8 == '\x01')) goto code_r0x00011cdc70e8;
code_r0x00011cdc6ac8:
            if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) == '\0') {
              pcVar21 = *(char **)(unaff_x19 + 0x468);
              if (pcVar21[4] == '\x01') {
                if (cVar8 == '\b') {
                  *piRam000000011cdc7548 = *(int4 *)(pcVar21 + 0x80) + *(int4 *)(pcVar21 + 0x38);
                }
                else {
                  *piRam000000011cdc7548 =
                       *(int4 *)(pcVar21 + 0x38) + (int4)*pcVar21 * (uint4)*(uint2 *)(pcVar21 + 10);
                }
              }
code_r0x00011cdc6b08:
              iVar27 = *(int8 *)(unaff_x19 + 0x468);
              *(xunknown1 *)(iVar27 + 4) = 2;
              **(uint1 **)(iVar27 + 2000) = **(uint1 **)(iVar27 + 2000) | 0x20;
              func_0x00011cd8b880(3);
              func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
              *(xunknown1 *)(iVar27 + 0x560) = 2;
            }
            goto code_r0x00011cdc6688;
          }
          if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\b') {
            uVar12 = *(uint2 *)(iVar27 + 10);
            iVar17 = *(int4 *)(iVar27 + 0x3c) - *(int4 *)(iVar27 + 0x38);
            iVar19 = -iVar17;
            if (-1 < iVar17) {
              iVar19 = iVar17;
            }
            uVar20 = func_0x00011cd89bd0();
            if ((int4)(((uint4)*(uint2 *)(iRam000000011cdc7498 + 0x54d0) * (uVar20 & 0xffff)) / 10 + (uint4)uVar12) <
                iVar19) {
              *piRam000000011cdc7548 = *(int4 *)(pcRam000000011cdc7468 + 0x38);
            }
            goto code_r0x00011cdc6ab0;
          }
          if ((uint4)*(uint2 *)(iVar27 + 6) <= *puRam000000011cdc74e8 + 2) {
            *piRam000000011cdc7548 = *(int4 *)(iVar27 + 0x38);
          }
          cVar8 = '\b';
          if (uVar14 < uVar15) goto code_r0x00011cdc6ac8;
code_r0x00011cdc70e8:
          if ((*(char *)(*(int8 *)(unaff_x19 + 0x468) + 4) == '\x01') &&
             ((uVar10 != 0 || 2 < *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0xaf) || (uVar14 < uVar15 + 1)))) {
            cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) == '\0') {
              pcVar21 = *(char **)(unaff_x19 + 0x468);
              *puRam000000011cdc74e8 = *(uint2 *)(pcVar21 + 6);
              if (cVar8 == '\b') {
                iVar19 = *(int4 *)(pcVar21 + 0x80);
              }
              else {
                iVar19 = (int4)*pcVar21 * (uint4)*(uint2 *)(pcVar21 + 10);
              }
              iVar27 = *(int8 *)(unaff_x19 + 0x468);
              *piRam000000011cdc7548 = *(int4 *)(pcVar21 + 0x38) + iVar19;
              **(uint1 **)(iVar27 + 2000) = **(uint1 **)(iVar27 + 2000) | 0x80;
              *(xunknown1 *)(iVar27 + 4) = 0;
              *(xunknown1 *)(iVar27 + 8) = xVar4;
              func_0x00011cd8b880(0);
              func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
              *(xunknown1 *)(iVar27 + 0x560) = 2;
            }
            goto code_r0x00011cdc6688;
          }
          iVar27 = *(int8 *)(unaff_x19 + 0x468);
          cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
          if (((int4)(((uint4)*(uint2 *)(iVar27 + 6) - (uint4)*puRam000000011cdc74e0) - (uint4)*puRam000000011cdc74e8)
               < (int4)uVar16 || uVar14 <= uStack0000000000000060) ||
             (*(uint4 *)(iVar27 + 0x10) <= *(uint4 *)(iVar27 + 0xc))) goto code_r0x00011cdc6688;
          if (cVar8 != '\b') {
            if (uVar10 != 0) goto code_r0x00011cdc6698;
code_r0x00011cdc7150:
            if ((char)piRam000000011cdc74c8[0x1b] == '\0') {
              pcVar21 = *(char **)(unaff_x19 + 0x468);
              if (((uint1)pcVar21[0x6fa] >> 1 & 1) == 0) {
code_r0x00011cdc71b4:
                if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) == '\0') {
                  *puRam000000011cdc74e8 = *(uint2 *)(iVar27 + 6);
                  *puRam000000011cdc74e0 = 0;
                  iVar27 = *(int8 *)(unaff_x19 + 0x468);
                  uVar10 = *(uint1 *)(iVar27 + 8);
                  uVar12 = (uint2)uVar10;
                  if ((*(uint1 *)(iVar27 + 0xaf) < 3) && ((int2)piRam000000011cdc74c8[1] != 9)) {
                    if ((cVar8 == '\b') && (uVar30 <= uVar12)) {
code_r0x00011cdc7298:
                      *(uint1 *)(iVar27 + 8) = uVar10 + 1;
                    }
                    else {
                      if (((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a8) >> 4 & 1) == 0) ||
                         (((uint2)(uVar12 + 1) == uVar30 && (cVar8 = func_0x00011cda7750(0), cVar8 == '\0')))) {
                        iVar27 = *(int8 *)(unaff_x19 + 0x468);
                        uVar10 = *(uint1 *)(iVar27 + 8);
                        goto code_r0x00011cdc7298;
                      }
                      *(char *)(*(int8 *)(unaff_x19 + 0x468) + 8) =
                           *(char *)(*(int8 *)(unaff_x19 + 0x468) + 8) + '\x02';
                    }
                    if (uVar31 < *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 8)) {
                      *(char *)(*(int8 *)(unaff_x19 + 0x468) + 8) = (char)uVar31;
                    }
                  }
                  else if (uVar12 < uVar30) {
                    *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 8) = uVar10 + 1;
                  }
                  iVar27 = *(int8 *)(unaff_x19 + 0x468);
                  if (uVar30 < *(uint1 *)(iVar27 + 8)) {
                    *(uint1 *)(iVar27 + 0x6fa) = *(uint1 *)(iVar27 + 0x6fa) | 1;
                    *(xunknown1 *)(iVar27 + 4) = 1;
                    **(uint1 **)(iVar27 + 2000) = **(uint1 **)(iVar27 + 2000) | 0x10;
                  }
                  func_0x00011cd8b880(0);
                  goto code_r0x00011cdc6950;
                }
              }
              else {
                cVar2 = *pcVar21;
                iVar17 = *(int4 *)(pcVar21 + 0x2c) + (uint4)*(uint2 *)(pcVar21 + 10) * (int4)cVar2 * uVar16;
                iVar19 = *(int4 *)(pcVar21 + 0x20);
                if (*(int4 *)(pcVar21 + 0x20) < iVar17) {
                  iVar19 = iVar17;
                }
                iVar17 = *(int4 *)(pcVar21 + 0x24);
                if (iVar19 < *(int4 *)(pcVar21 + 0x24)) {
                  iVar17 = iVar19;
                }
                if (cVar2 == 1) {
                  if (iVar17 <= *(int4 *)(pcVar21 + 0x38)) goto code_r0x00011cdc71b4;
                }
                else if ((cVar2 == -1) && (*(int4 *)(pcVar21 + 0x38) <= iVar17)) goto code_r0x00011cdc71b4;
              }
            }
            goto code_r0x00011cdc6688;
          }
          if ((*(uint1 *)(iVar27 + 8) < uVar31) && (uVar10 == 0)) goto code_r0x00011cdc7150;
        }
        else {
          iVar27 = *(int8 *)(unaff_x19 + 0x468);
          iVar17 = *(int4 *)(iVar27 + 0x30) - *(int4 *)(iVar27 + 0x3c);
          iVar19 = -iVar17;
          if (-1 < iVar17) {
            iVar19 = iVar17;
          }
          uVar14 = 0;
          if (*(uint2 *)(iVar27 + 10) != 0) {
            uVar14 = iVar19 / (int4)(uint4)*(uint2 *)(iVar27 + 10);
          }
          uVar14 = uVar14 & 0xffff;
          uVar9 = *(uint1 *)(iVar27 + 4);
          if (uVar9 < 2) goto code_r0x00011cdc6aa0;
          if (uVar9 != 3) goto code_r0x00011cdc6698;
code_r0x00011cdc68b0:
          uVar31 = *puRam000000011cdc74e0;
          *puRam000000011cdc74e0 = uVar31 + 1;
          if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) != '\0') goto code_r0x00011cdc6688;
          if (uVar14 < uVar15) goto code_r0x00011cdc6b08;
          if (uVar14 <= *(uint1 *)(iRam000000011cdc7498 + 0x54ba) || (uint2)(uVar31 + 1) < 2)
          goto code_r0x00011cdc6688;
          iVar27 = *(int8 *)(unaff_x19 + 0x468);
          **(uint1 **)(iVar27 + 2000) = **(uint1 **)(iVar27 + 2000) | 0x40;
          *(xunknown1 *)(iVar27 + 4) = 0;
          if (uVar30 < *(uint1 *)(iVar27 + 8)) {
            *(xunknown1 *)(iVar27 + 8) = xVar4;
          }
          if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\b') {
            *puRam000000011cdc74e8 = *(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 6);
          }
          func_0x00011cd8b880(0);
code_r0x00011cdc6950:
          func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
          *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = 2;
code_r0x00011cdc6688:
          if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\b') goto code_r0x00011cdc6698;
        }
        pcVar21 = *(char **)(unaff_x19 + 0x468);
        if (pcVar21[0x784] == '\0') {
          pcVar21[0x560] = '\x03';
          *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)*pcVar21 * *(int2 *)(pcVar21 + 10);
          pcVar21[5] = '\x05';
        }
      }
code_r0x00011cdc6698:
      param_1 = (uint4)*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
      goto code_r0x00011cdc4d80;
    }
    if ((((uVar14 & 0xfffffffd) == 1) && (**(char **)(unaff_x19 + 0x468) == '\x01')) &&
       ((uint1)(*(char **)(unaff_x19 + 0x468))[4] < 2)) {
code_r0x00011cdc6444:
      if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x144e) != '\0') goto code_r0x00011cdc6278;
      uVar9 = *puRam000000011cdc74f8;
      uVar10 = 0;
      if (uVar9 != 0) {
        if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0x8d0) >> 3 & 1) == 0) {
          iVar19 = func_0x00011d3709c0();
          if (iVar19 == 4) goto code_r0x00011cdc6278;
          uVar12 = *(uint2 *)(piRam000000011cdc74c8 + 1);
          cVar2 = *(char *)(iRam000000011cdc7510 + 0xb0);
          piVar22 = piRam000000011cdc7540;
          for (uVar20 = 0; uVar20 < *(uint1 *)((int8)piRam000000011cdc74c8 + 10); uVar20 = uVar20 + 1) {
            if ((*piVar22 != -1) && (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x3c) < *(int4 *)(piVar22 + 2))) {
              if (uVar12 == 6) {
code_r0x00011cdc6ea4:
                if (uVar20 < 3) {
                  uVar10 = uVar9;
                }
              }
              else if (uVar12 < 7) {
                if (uVar12 == 0) goto code_r0x00011cdc6ea4;
                if ((uVar12 == 1) && (*(int2 *)(iRam000000011cdc7538 + 4) != -1)) {
                  if (*(int2 *)(iRam000000011cdc7538 + 4) == 0) {
                    uVar26 = (*(uint1 *)(iRam000000011cdc7538 + 0x122) ^ 1) & uVar20 < 9;
                    if (uVar26 != 0) {
                      uVar10 = uVar26;
                    }
                  }
                  else {
                    bVar7 = 1 < *(uint1 *)((int8)piRam000000011cdc74c8 + 0xb);
                    if (cVar2 != '\x13') {
                      bVar7 = cVar2 != '\x14' || 5 < *(uint1 *)((int8)piRam000000011cdc74c8 + 0xb);
                    }
                    if (*(uint1 *)(iRam000000011cdc7538 + 0x122) == 0) {
                      uVar26 = 0;
                      uVar25 = 0;
                      do {
                        if (((uVar20 == (uint4)uVar25) &&
                            ((*(uint8 *)(iRam000000011cdc7538 + 8) >> (uVar25 & 0x3f) & 1) != 0)) &&
                           (*(uint1 *)(iRam000000011cdc7460 + (uint8)*(uint1 *)(iRam000000011cdc7538 + 2) * 0x31 +
                                      uVar25) <= bVar7)) {
                          uVar26 = uVar9;
                        }
                        uVar25 = uVar25 + 1;
                      } while (uVar25 != 0x31);
                      if (uVar26 != 0) {
                        uVar10 = uVar26;
                      }
                    }
                  }
                }
              }
              else if ((uVar12 == 0x4000) || (uVar12 == 0x4006)) {
                if (cVar2 == '\x06' && uVar20 < 8) {
                  uVar10 = 1;
                }
                else if (uVar20 < 2) {
                  uVar10 = uVar9;
                }
              }
            }
            piVar22 = piVar22 + 0x1e6;
          }
          if (uVar10 == 0) goto code_r0x00011cdc6278;
          goto code_r0x00011cdc5314;
        }
        goto code_r0x00011cdc5508;
      }
    }
    else {
code_r0x00011cdc6278:
      uVar10 = 0;
      if (*puRam000000011cdc74f8 != 0) {
code_r0x00011cdc5508:
        uVar10 = 0;
        if (*(int4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xd64) == 3) {
code_r0x00011cdc551c:
          uVar10 = 0;
          if (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) == 0) goto code_r0x00011cdc5340;
        }
      }
    }
code_r0x00011cdc5350:
    uVar9 = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
    param_1 = (uint4)uVar9;
    if (uVar14 == 2 && uVar9 == 8) {
      iVar27 = *(int8 *)(unaff_x19 + 0x468);
      if (((uint2)*(uint1 *)(iVar27 + 0xa8) < *(uint2 *)(iRam000000011cdc7498 + 0x5494)) &&
         (*(int4 *)(iVar27 + 0x780) - 1U < 2)) {
        *(char *)(iVar27 + 0xa8) = (char)*(uint2 *)(iRam000000011cdc7498 + 0x5494) + -1;
        param_1 = 8;
        goto code_r0x00011cdc5374;
      }
code_r0x00011cdc5530:
      iVar27 = *(int8 *)(unaff_x19 + 0x468);
      if ((((*(int4 *)(iVar27 + 0x5cc) == 0) && (*pcRam000000011cdc7508 == '\0')) &&
          (iVar29 = *(int8 *)(unaff_x28 + 0x480), -1 < *(char *)(iVar29 + 0xde1))) &&
         (((cVar8 = func_0x00011cda7750(0), cVar8 == '\0' && (1 < *(int4 *)(iVar29 + 0xd64) - 5U)) &&
          (cVar8 = func_0x00011d272110(xRam000000011cdc7558), cVar8 == '\0')))) {
        if ((((*(uint1 *)(iVar29 + 0xddc) >> 4 & 1) == 0) &&
            (((**(uint1 **)(iVar27 + 0x7b0) >> 5 & 1) != 0 || ((*(uint1 *)(iVar27 + 0x6f9) >> 4 & 1) == 0)))) ||
           (iVar27 = *(int8 *)(unaff_x19 + 0x468), (**(uint1 **)(iVar27 + 0x7a0) >> 5 & 1) != 0)) {
          if ((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x705) >> 3 & 1) == 0) {
            if (1 < *(uint4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xd64)) goto code_r0x00011cdc6c7c;
            goto code_r0x00011cdc6c88;
          }
code_r0x00011cdc6210:
          iVar27 = *(int8 *)(unaff_x19 + 0x468);
          *(xunknown4 *)(iVar27 + 0x5cc) = 7;
          if ((**(uint1 **)(iVar27 + 0x7a0) >> 4 & 1) == 0) goto code_r0x00011cdc6ca0;
code_r0x00011cdc6228:
          **(xunknown4 **)(unaff_x20 + 0x470) = 0;
          *piRam000000011cdc7478 = 0;
          func_0x00011cd4e4c0(3,xRam000000011cdc7488);
        }
        else {
          if (*(uint4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xd64) < 2) {
            if ((*(uint1 *)(iVar27 + 0x6f8) >> 4 & 1) == 0) {
              func_0x00011cd8d800();
              func_0x00011cda1aa0(1,0);
              if ((*(uint1 *)(iVar27 + 0x6f8) >> 4 & 1) != 0) {
                *(uint1 *)(*(int8 *)(iVar27 + 2000) + 1) = *(uint1 *)(*(int8 *)(iVar27 + 2000) + 1) | 2;
                goto code_r0x00011cdc6cfc;
              }
            }
            else {
code_r0x00011cdc6cfc:
              if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) >> 4 & 1) != 0) {
                *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) = 2;
                goto code_r0x00011cdc6d14;
              }
            }
            if (1 < (*(uint2 *)(piRam000000011cdc74c8 + 1) & 0xffff0fff) - 7) {
              *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) = 3;
              func_0x00011cda88c0();
            }
code_r0x00011cdc6c88:
            if (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) == 0) goto code_r0x00011cdc5558;
            if ((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a0) >> 4 & 1) == 0) goto code_r0x00011cdc6ca0;
code_r0x00011cdc6ca4:
            iVar19 = *(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc);
            if (iVar19 == 7) goto code_r0x00011cdc6228;
          }
          else {
            if ((*(uint1 *)(iVar27 + 0x705) >> 3 & 1) != 0) goto code_r0x00011cdc6210;
code_r0x00011cdc6c7c:
            cVar8 = func_0x00011d370a00();
            if (cVar8 != '\0') goto code_r0x00011cdc6c88;
            iVar19 = -0x800000;
            iVar23 = 0;
            uVar16 = 0;
            uVar15 = 0;
            for (piVar22 = piRam000000011cdc7560;
                piRam000000011cdc7560 + (uint8)*(uint1 *)((int8)piRam000000011cdc74c8 + 10) * 0x1e6 != piVar22;
                piVar22 = piVar22 + 0x1e6) {
              if (*piVar22 == 1) {
                uVar15 = uVar15 + 1 & 0xffff;
              }
              if (piVar22[100] == 1) {
                uVar16 = uVar16 + 1 & 0xffff;
              }
              if (piVar22[200] == 1) {
                iVar23 = iVar23 + 1;
                if (iVar19 < *(int4 *)(piVar22 + 0xe8)) {
                  iVar19 = *(int4 *)(piVar22 + 0xe8);
                }
              }
            }
            iVar27 = *(int8 *)(unaff_x19 + 0x468);
            if (uVar15 + uVar16 == 0 && iVar23 != 0) {
              *(xunknown4 *)(iVar27 + 0x5cc) = 6;
              *(int4 *)(iVar27 + 0x5d4) = iVar19;
            }
            else {
              *(xunknown4 *)(iVar27 + 0x5cc) = 5;
            }
code_r0x00011cdc6d14:
            if ((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a0) >> 4 & 1) == 0) {
code_r0x00011cdc6ca0:
              func_0x00011cdc3d40();
              goto code_r0x00011cdc6ca4;
            }
            iVar19 = *(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc);
          }
          if (iVar19 - 5U < 2) {
            **(xunknown4 **)(unaff_x20 + 0x470) = 7;
            *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = 6;
            xVar18 = func_0x00011cd4e4c0(2,xRam000000011cdc7488);
            *piRam000000011cdc7490 = xVar18;
          }
          else {
            **(xunknown4 **)(unaff_x20 + 0x470) = 0;
            *piRam000000011cdc7478 = 0;
            func_0x00011cd4e4c0(1,xRam000000011cdc7488);
          }
        }
      }
      else {
code_r0x00011cdc5558:
        iVar27 = *(int8 *)(unaff_x19 + 0x468);
        **(uint1 **)(iVar27 + 0x7c8) = **(uint1 **)(iVar27 + 0x7c8) | 4;
        iVar29 = *(int8 *)(unaff_x28 + 0x480);
        *(xunknown4 *)(iVar27 + 0x544) = *(xunknown4 *)(iVar27 + 0x538);
        *(xunknown4 *)(iVar27 + 0x94) = *(xunknown4 *)(iVar27 + 0x554);
        *(uint1 *)(iVar29 + 0xddc) = *(uint1 *)(iVar29 + 0xddc) | 1;
        *(uint1 *)(iVar27 + 0x6f9) = *(uint1 *)(iVar27 + 0x6f9) | 8;
        if ((**(uint1 **)(iVar27 + 0x7a0) >> 4 & 1) == 0) {
          func_0x00011cdc3d40();
        }
        iVar27 = *(int8 *)(unaff_x19 + 0x468);
        if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\b') {
          *(xunknown1 *)(iVar27 + 0x560) = 6;
        }
        else if (*(int4 *)(iVar27 + 0x554) == -0x800000) {
          *(xunknown1 *)(iVar27 + 0x560) = 5;
          *(xunknown4 *)(iVar27 + 0x594) = *(xunknown4 *)(iVar27 + 0x550);
        }
        else {
          *(xunknown1 *)(iVar27 + 0x560) = 1;
          *(xunknown4 *)(iVar27 + 0x57c) = *(xunknown4 *)(iVar27 + 0x94);
        }
        *(xunknown1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xa78) = 1;
code_r0x00011cdc55e4:
        **(xunknown4 **)(unaff_x20 + 0x470) = 4;
      }
    }
    else {
      if (uVar14 != 1) {
        if (uVar14 == 3) goto code_r0x00011cdc5374;
        if (uVar14 == 0) goto code_r0x00011cdc6670;
        goto code_r0x00011cdc53f8;
      }
      pcVar21 = *(char **)(unaff_x19 + 0x468);
      if ((pcVar21[0x6fa] & 1U) == 0) goto code_r0x00011cdc660c;
      pcVar21[0x6fa] = pcVar21[0x6fa] & 0xfe;
      if (uVar9 == 1) goto code_r0x00011cdc5600;
      if (pcVar21[4] == '\x01') {
code_r0x00011cdc6a34:
        iVar27 = *(int8 *)(unaff_x19 + 0x468);
        *(uint1 *)(iVar27 + 0x6fa) = *(uint1 *)(iVar27 + 0x6fa) | 2;
        uVar10 = *(uint1 *)(iVar27 + 0x8a);
        if ((char)piRam000000011cdc7518[(uint8)uVar10 * 0x1e6 + 8] == '\x04') {
          *(uint1 *)(iVar27 + 0x6fb) = *(uint1 *)(iVar27 + 0x6fb) | 0x10;
        }
        iVar27 = *(int8 *)(unaff_x19 + 0x468);
        *(xunknown1 *)(iVar27 + 8) = xVar4;
        *(uint1 *)(iVar27 + 0x8b) = uVar10;
        *(char *)(iVar27 + 0xa8) = *(char *)(iVar27 + 0xa8) + '\x01';
code_r0x00011cdc5414:
        pcVar28 = *(char **)(unaff_x19 + 0x468);
        **(uint1 **)(pcVar28 + 0x7c8) = **(uint1 **)(pcVar28 + 0x7c8) | 2;
        func_0x00011cd9cb70();
        func_0x00011cda6e90(0);
        piVar6 = piRam000000011cdc74c8;
        func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
        func_0x00011cd8a980(0,*(uint1 *)((int8)piVar6 + 10) - 1);
        cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
        *(int4 *)(pcVar28 + 0x57c) = *(int4 *)(pcVar28 + 0x2c);
        pcVar21 = pcRam000000011cdc7550;
        if (cVar8 == '\b') {
          if (*(int4 *)(pcVar28 + 0x780) - 1U < 2) {
            pcVar28[0x560] = '\x03';
            *(uint4 *)(pcVar28 + 0x75c) =
                 *(int4 *)(pcVar28 + 0x2c) - (int4)*pcVar28 * (uint4)*(uint2 *)(pcVar28 + 0x758);
            xVar18 = func_0x00011cd8b6d0();
            *(xunknown4 *)(pcVar28 + 0x75c) = xVar18;
            *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)xVar18 - (int2)*(xunknown4 *)(pcVar28 + 0x38);
code_r0x00011cdc5d48:
            **(xunknown4 **)(unaff_x20 + 0x470) = 2;
          }
          else if (*pcRam000000011cdc7550 == '\0') {
            pcVar28[0x560] = '\x06';
            **(xunknown4 **)(unaff_x20 + 0x470) = 1;
          }
          else {
            pcVar28[0x560] = '\x06';
            pxVar24 = *(xunknown4 **)(unaff_x20 + 0x470);
            *pcVar21 = '\0';
            *pxVar24 = 1;
          }
        }
        else if (cVar8 == '\x01') {
          pcVar28[0x560] = '\a';
          *(int2 *)(pcVar28 + 0x84) = -((int2)*pcVar28 * *(int2 *)(pcVar28 + 0x14));
          **(xunknown4 **)(unaff_x20 + 0x470) = 2;
        }
        else {
          if (cVar8 != '\x02' && cVar8 != '\a') {
            if (((((uint1)pcVar28[0x6f8] >> 6 & 1) != 0) && (*(int4 *)(pcVar28 + 0x5cc) == 3)) &&
               (pcVar28[0x6fb] = pcVar28[0x6fb] | 8, (**(uint1 **)(pcVar28 + 0x7a0) >> 4 & 1) == 0)) {
              func_0x00011cdc3d40();
            }
            *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = 1;
            goto code_r0x00011cdc5d48;
          }
          pcVar28[0x560] = '\x02';
          **(xunknown4 **)(unaff_x20 + 0x470) = 3;
        }
      }
      else {
        if (*pcVar21 == '\x01') {
          if (*(int4 *)(pcVar21 + 0x90) <= *piRam000000011cdc7548) goto code_r0x00011cdc6a34;
        }
        else if ((*pcVar21 == -1) && (*piRam000000011cdc7548 <= *(int4 *)(pcVar21 + 0x90))) goto code_r0x00011cdc6a34;
code_r0x00011cdc660c:
        if ((uVar9 == 8) && (iVar27 = *(int8 *)(unaff_x19 + 0x468), *(char *)(iVar27 + 0x784) != '\0')) {
          cVar8 = func_0x00011cda9b80();
          *(char *)(iVar27 + 0x784) = cVar8;
          if (cVar8 == '\0') {
            *pcRam000000011cdc7550 = '\x01';
            *(uint1 *)(iVar27 + 0x6fa) = *(uint1 *)(iVar27 + 0x6fa) & 0xfe;
            *(char *)(iVar27 + 0xa8) = *(char *)(iVar27 + 0xa8) + '\x01';
            *(xunknown1 *)(iVar27 + 8) = xVar4;
            goto code_r0x00011cdc5414;
          }
        }
code_r0x00011cdc5600:
        iVar27 = iRam000000011cdc74d8;
        iVar29 = *(int8 *)(unaff_x19 + 0x468);
        uVar10 = *(uint1 *)(iVar29 + 0x8a);
        *(uint1 *)(iRam000000011cdc74d8 + 0xfe2) = uVar10;
        *(xunknown1 *)(iVar27 + 0xfe3) = 0;
        *(char *)(iVar27 + 0xfe4) = (char)piRam000000011cdc7518[(uint8)uVar10 * 0x1e6 + 8];
        *(xunknown1 *)(iVar27 + 0xfe5) = 0;
        xVar11 = *(xunknown2 *)(iVar29 + 0x90);
        xVar4 = (xunknown1)xVar11;
        *(xunknown1 *)(iVar27 + 0xfe0) = xVar4;
        xVar5 = (xunknown1)((uint2)xVar11 >> 8);
        *(xunknown1 *)(iVar27 + 0xfe1) = xVar5;
        *(xunknown1 *)(iVar27 + 0x1088) = xVar4;
        *(xunknown1 *)(iVar27 + 0x1089) = xVar5;
        *(xunknown4 *)(iVar29 + 0x544) = *(xunknown4 *)(iVar29 + 0x538);
        if (*(int4 *)(iVar29 + 0x6f0) == 1) {
          xVar11 = func_0x00011d1e6760();
          *(xunknown2 *)(iVar29 + 0x708) = xVar11;
        }
        piVar22 = piRam000000011cdc7518;
        iVar27 = iRam000000011cdc74d8;
        if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde1) >> 1 & 1) != 0) {
          xVar18 = *(xunknown4 *)(piRam000000011cdc7518 + 0x42);
          *(char *)(iRam000000011cdc74d8 + 0x10f6) = (char)xVar18;
          *(char *)(iVar27 + 0x10f7) = (char)((uint4)xVar18 >> 8);
          xVar18 = *(xunknown4 *)(piVar22 + 0x228);
          *(char *)(iVar27 + 0x10f8) = (char)xVar18;
          *(char *)(iVar27 + 0x10f9) = (char)((uint4)xVar18 >> 8);
          xVar18 = *(xunknown4 *)(piVar22 + 0x40e);
          *(char *)(iVar27 + 0x10fa) = (char)xVar18;
          *(char *)(iVar27 + 0x10fb) = (char)((uint4)xVar18 >> 8);
          xVar18 = *(xunknown4 *)(piVar22 + 0x5f4);
          *(char *)(iVar27 + 0x10fc) = (char)xVar18;
          *(char *)(iVar27 + 0x10fd) = (char)((uint4)xVar18 >> 8);
          xVar18 = *(xunknown4 *)(piVar22 + 0x7da);
          *(char *)(iVar27 + 0x10fe) = (char)xVar18;
          *(char *)(iVar27 + 0x10ff) = (char)((uint4)xVar18 >> 8);
        }
        piVar6 = piRam000000011cdc74c8;
        if ((char)piRam000000011cdc74c8[0x1b] == '\0') {
          *(xunknown2 *)(*(int8 *)(unaff_x28 + 0x480) + 0x8ca) = 0;
          *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x90);
          uVar31 = *(uint2 *)(piVar6 + 1);
          if (((uVar31 & 0xbfff) == 1 || (uVar31 == 7 || uVar31 == 8)) || ((int2)uVar31 < 0)) {
            func_0x00011cda1720();
          }
          iVar27 = *(int8 *)(unaff_x19 + 0x468);
          xVar18 = func_0x00011cd9c7c0(*(xunknown4 *)(iVar27 + 0x94));
          *(xunknown4 *)(iVar27 + 0x94) = xVar18;
        }
        else {
          func_0x00011cdc2260();
          uVar15 = func_0x00011cd89bd0();
          iVar27 = *(int8 *)(unaff_x28 + 0x480);
          uVar16 = func_0x00011cd8cac0(*(xunknown2 *)(*(int8 *)(iVar27 + 0x3070) + 0x16));
          uVar14 = func_0x00011cd8cac0(*(xunknown2 *)(iVar27 + 0x144a));
          xVar11 = 0;
          if ((uVar14 & 0xffff) != 0) {
            xVar11 = (xunknown2)(((uVar15 & 0xffff) * (uVar16 & 0xffff)) / (uVar14 & 0xffff));
          }
          *(xunknown2 *)(iVar27 + 0x8ca) = xVar11;
          *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94) = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x90);
        }
        if ((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a0) >> 4 & 1) == 0) {
          func_0x00011cdc3d40();
        }
        iVar27 = *(int8 *)(unaff_x28 + 0x480);
        *(uint1 *)(iVar27 + 0xddc) = *(uint1 *)(iVar27 + 0xddc) & 0xfe;
        pcVar21 = *(char **)(unaff_x19 + 0x468);
        pcVar21[0x6f9] = pcVar21[0x6f9] | 8;
        **(uint1 **)(pcVar21 + 0x7c8) = **(uint1 **)(pcVar21 + 0x7c8) | 8;
        cVar8 = *(char *)(iVar27 + 0xaa0);
        if (cVar8 != '\b') {
          if (cVar8 == '\x01') {
            pcVar21[0x560] = '\x01';
            if (*(uint2 *)(pcVar21 + 10) == 0) {
              iVar19 = (int4)*(int2 *)(pcVar21 + 0x88);
            }
            else {
              iVar19 = (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x54f0) * (uint4)*(uint2 *)(pcVar21 + 10);
            }
            iVar17 = *(int4 *)(pcVar21 + 0x94) - iVar19 * *pcVar21;
            iVar27 = *(int8 *)(unaff_x19 + 0x468);
            iVar19 = *(int4 *)(iVar27 + 0x20);
            *(int4 *)(iVar27 + 0x57c) = iVar17;
            if ((iVar17 < iVar19) || (iVar19 = *(int4 *)(iVar27 + 0x24), iVar19 < iVar17)) {
              *(int4 *)(iVar27 + 0x57c) = iVar19;
            }
code_r0x00011cdc5c34:
            **(xunknown4 **)(unaff_x20 + 0x470) = 6;
            goto code_r0x00011cdc41ec;
          }
          if (cVar8 != '\a' && cVar8 != '\x02') {
            if ((*(uint1 *)(iVar27 + 0xde0) >> 1 & 1) == 0) {
              pcVar21[0x560] = '\x01';
              *(xunknown1 *)(iVar27 + 0xa78) = 1;
              xVar18 = *(xunknown4 *)(pcVar21 + 0x94);
              **(xunknown4 **)(unaff_x20 + 0x470) = 4;
              *(xunknown4 *)(pcVar21 + 0x57c) = xVar18;
              if (((((pcVar21[0x6fa] & 0xcU) == 0) && (*(int4 *)(pcVar21 + 0x5cc) == 0)) &&
                  (iVar19 = func_0x00011d3709c0(), iVar19 != 4)) && (*pcVar21 == '\x01')) {
                uVar31 = *(uint2 *)(piRam000000011cdc74c8 + 1);
                uVar15 = (uint4)uVar31;
                if ((uVar31 & 0xbfff) == 0) {
                  uVar10 = bVar1;
                  if (*piRam000000011cdc7518 != 0) {
                    uVar15 = (uint4)uVar31;
                    uVar10 = func_0x00011cdc3e48();
                    if (uVar10 == 0) goto code_r0x00011cdc6b84;
                  }
                }
                else {
code_r0x00011cdc6b84:
                  if ((1 < (uVar15 - 7 & 0xffff)) && (uVar15 != 1)) goto code_r0x00011cdc6374;
                  uVar10 = bVar1;
                  if (*piRam000000011cdc7518 != 2) {
                    uVar10 = func_0x00011cdc3e48();
                  }
                }
              }
              else {
code_r0x00011cdc6374:
                uVar10 = 0;
              }
              iVar27 = *(int8 *)(unaff_x19 + 0x468);
              *(uint1 *)(iVar27 + 0x6f9) = *(uint1 *)(iVar27 + 0x6f9) & 0xfe | uVar10 & 1;
              if ((uVar10 & 1) != 0) {
                **(uint1 **)(iVar27 + 0x7c8) = **(uint1 **)(iVar27 + 0x7c8) | 0x20;
              }
              iVar27 = *(int8 *)(unaff_x28 + 0x480);
              if ((*(char *)(iVar27 + 0xaa0) == '\x06') || (cVar8 = func_0x00011cda5ba0(), cVar8 != '\0')) {
                *pcRam000000011cdc74a0 = 1;
              }
              else {
                func_0x00011d272ca0(*piRam000000011cdc74c8 + 0x20);
                cVar8 = func_0x00011cda37c0();
                if (cVar8 == '\0') {
                  if (*(char *)(iVar27 + 0xb7c) == '\x01') {
                    *pcRam000000011cdc74a0 = 3;
                  }
                  else {
                    if (*(char *)(iVar27 + 0xb7e) == '\0') goto code_r0x00011cdc6bec;
                    *pcRam000000011cdc74a0 = 4;
                  }
                }
                else {
code_r0x00011cdc6bec:
                  *pcRam000000011cdc74a0 = 2;
                }
              }
              goto code_r0x00011cdc41ec;
            }
            pcVar21[0x560] = '\x01';
            *(xunknown4 *)(pcVar21 + 0x57c) = *(xunknown4 *)(pcVar21 + 0x20);
            goto code_r0x00011cdc5c34;
          }
          pcVar21[0x560] = '\x01';
          *(xunknown4 *)(pcVar21 + 0x57c) = *(xunknown4 *)(pcVar21 + 0x94);
          goto code_r0x00011cdc55e4;
        }
        *(uint4 *)(pcVar21 + 0x760) = *(int4 *)(pcVar21 + 0x94) - (int4)*pcVar21 * (uint4)*(uint2 *)(pcVar21 + 0x758);
        xVar18 = func_0x00011cd8b6d0();
        *(xunknown4 *)(pcVar21 + 0x760) = xVar18;
        pcVar21[0x560] = '\x06';
        **(xunknown4 **)(unaff_x20 + 0x470) = 8;
      }
    }
  }
  else {
    if (uVar10 < 4) {
      if (uVar10 == 0) {
        iVar29 = *(int8 *)(unaff_x28 + 0x480);
        if (*(char *)(iVar29 + 0xb7c) == '\x01') {
          if (((*(uint1 *)(iVar27 + 0x6f8) >> 2 & 1) == 0) || (cVar8 = func_0x00011d1ced10(), cVar8 != '\x01')) {
            *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 5) = 1;
            param_1 = (uint4)*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
          }
          else {
            *(xunknown1 *)(iVar27 + 5) = 3;
            param_1 = (uint4)*(uint1 *)(iVar29 + 0xaa0);
          }
        }
        *puRam000000011cdc74e0 = 0;
        *puRam000000011cdc74e8 = 0;
        *pcRam000000011cdc74f0 = '\0';
        *puRam000000011cdc74f8 = 0;
        *pcRam000000011cdc7500 = '\0';
        *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f8) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f8) & 0xfe;
      }
      else if (uVar10 == 1) {
        cVar8 = func_0x00011d1ced10();
        if (cVar8 == '\0') goto code_r0x00011cdc580c;
        if (*(int4 *)(iVar27 + 0x5cc) - 2U < 2 || *(int4 *)(iVar27 + 0x5cc) - 5U < 3) {
          func_0x00011cd8d800();
          func_0x00011cda1aa0(0,0);
          piVar6 = piRam000000011cdc74c8;
          func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
          func_0x00011cd8a980(0,*(uint1 *)((int8)piVar6 + 10) - 1);
        }
        *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 5) = 3;
        param_1 = (uint4)*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
      }
    }
    else if (uVar10 == 5) {
      cVar8 = func_0x00011d1cccf0();
      if (cVar8 == '\0') {
        *(xunknown1 *)(iVar27 + 5) = 6;
        param_1 = (uint4)*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
      }
      else {
code_r0x00011cdc580c:
        param_1 = (uint4)*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
      }
    }
    else if ((uVar10 == 6) && (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x2f32) == '\x01')) {
      *(xunknown1 *)(iVar27 + 5) = 3;
    }
code_r0x00011cdc4d80:
    if (param_1 == 1) {
code_r0x00011cdc4d88:
      pcVar21 = *(char **)(unaff_x19 + 0x468);
      if (pcVar21[0x86] != '\0') {
        pcVar21[0x560] = '\a';
        *(int2 *)(pcVar21 + 0x84) = (int2)*pcVar21 * *(int2 *)(pcVar21 + 0x14);
      }
    }
  }
code_r0x00011cdc41ec:
  iVar27 = *(int8 *)(unaff_x19 + 0x468);
  if ((*(uint1 *)(iVar27 + 0x6f9) >> 3 & 1) == 0) {
    return 1;
  }
  if ((((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) & 1) == 0) && ((*(uint1 *)(iVar27 + 0x6f9) & 1) == 0)) &&
     (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\x01')) {
    iVar13 = func_0x00011d1cb3f0();
    iVar17 = *(int4 *)(iVar27 + 0x57c) - *(int4 *)(iVar27 + 0x38);
    iVar19 = -iVar17;
    if (-1 < iVar17) {
      iVar19 = iVar17;
    }
    iVar17 = 0;
    if (*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) != 0) {
      iVar17 = iVar13 / (int4)(uint4)*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c);
    }
    if (iVar19 < (int4)(iVar17 * (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x547e))) goto code_r0x00011cdc428c;
  }
  *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) | 4;
  if (**(int4 **)(unaff_x20 + 0x470) != 0) {
    return 1;
  }
code_r0x00011cdc428c:
  func_0x00011cda88c0(0);
  iVar27 = *(int8 *)(unaff_x19 + 0x468);
  *(uint1 *)(iVar27 + 0x6f9) = *(uint1 *)(iVar27 + 0x6f9) & 0xf7;
  if ((*(uint1 *)(iVar27 + 0x6fb) >> 2 & 1) == 0) {
    return 1;
  }
  func_0x00011cda3320();
  *(uint1 *)(iVar27 + 0x6fb) = *(uint1 *)(iVar27 + 0x6fb) & 0xfb;
  return 1;
}
