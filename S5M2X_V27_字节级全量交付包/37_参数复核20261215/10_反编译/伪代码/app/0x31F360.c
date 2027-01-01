
void F_31F360(int4 param_1)

{
  uint1 uVar1;
  int8 iVar2;
  char cVar3;
  char cVar4;
  xunknown1 *pxVar5;
  uint4 uVar6;
  uint1 *puVar7;
  char *pcVar8;
  int8 iVar9;
  char *pcVar10;
  char *pcVar11;
  uint1 uVar12;
  int4 extraout_w8;
  int4 extraout_w8_00;
  int8 iVar13;
  int8 extraout_x9;
  int8 extraout_x9_00;
  int8 iVar14;
  int8 extraout_x10;
  int8 extraout_x10_00;
  uint4 uVar15;
  uint8 uVar17;
  uint8 uVar16;
  uint8 uVar18;
  uint1 auStack_98 [24];
  xunknown8 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown8 xStack_60;
  xunknown8 xStack_58;
  xunknown1 xStack_50;
  xunknown1 xStack_4f;
  xunknown1 xStack_4e;
  xunknown1 xStack_4d;
  xunknown1 xStack_4c;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown1 xStack_10;
  xunknown1 xStack_f;
  xunknown1 xStack_e;
  xunknown1 xStack_d;
  xunknown1 xStack_c;
  
  xStack_78 = xRam000000011cd559f8;
  xStack_80 = xRam000000011cd559f0;
  xStack_68 = xRam000000011cd55a08;
  xStack_70 = xRam000000011cd55a00;
  xStack_58 = xRam000000011cd55a18;
  xStack_60 = xRam000000011cd55a10;
  xStack_50 = 4;
  xStack_4f = 7;
  xStack_4e = 10;
  xStack_4d = 0xd;
  xStack_4c = 0x10;
  iVar13 = 0x11cd55000;
  uVar15 = (uint4)*(uint1 *)(iRam000000011cd55a20 + 0x8e);
  if (param_1 == 2) {
    xStack_38 = xRam000000011cd55a98;
    xStack_40 = xRam000000011cd55a90;
    xStack_28 = xRam000000011cd55aa8;
    xStack_30 = xRam000000011cd55aa0;
    xStack_18 = xRam000000011cd55ab8;
    xStack_20 = xRam000000011cd55ab0;
    xStack_10 = 3;
    xStack_f = 3;
    xStack_e = 3;
    xStack_d = 3;
    xStack_c = 3;
    cVar4 = *(char *)(iRam000000011cd55a88 + (int8)(int4)uVar15 * 0x3cc + 900);
    if (cVar4 < -1) {
      uVar1 = *(uint1 *)(iRam000000011cd55a60 + 10);
      if (uVar1 < 3) {
        return;
      }
      uVar12 = *(uint1 *)((int8)&xStack_40 + (int8)(int4)uVar15);
      puVar7 = (uint1 *)((int8)&xStack_40 + 2);
      pxVar5 = (xunknown1 *)(iRam000000011cd55a88 + 0xb2d);
      iVar13 = iRam000000011cd55a88 + 0xef9;
      do {
        if (*puVar7 < uVar12) {
          *pxVar5 = 1;
        }
        puVar7 = puVar7 + 1;
        pxVar5 = pxVar5 + 0x3cc;
      } while ((xunknown1 *)(iVar13 + ((uint8)(uVar1 - 3) & 0xff) * 0x3cc) != pxVar5);
      return;
    }
    if (cVar4 < '\x02') {
      return;
    }
    uVar1 = *(uint1 *)(iRam000000011cd55a60 + 10);
    if (uVar1 < 3) {
      return;
    }
    uVar12 = *(uint1 *)((int8)&xStack_40 + (int8)(int4)uVar15);
    puVar7 = (uint1 *)((int8)&xStack_40 + 2);
    pxVar5 = (xunknown1 *)(iRam000000011cd55a88 + 0xb2d);
    iVar13 = iRam000000011cd55a88 + 0xef9;
    do {
      if (uVar12 < *puVar7) {
        *pxVar5 = 1;
      }
      puVar7 = puVar7 + 1;
      pxVar5 = pxVar5 + 0x3cc;
    } while ((xunknown1 *)(iVar13 + ((uint8)(uVar1 - 3) & 0xff) * 0x3cc) != pxVar5);
    return;
  }
  auStack_98[0] = 0x11;
  auStack_98[1] = 0x17;
  auStack_98[2] = 0x1d;
  auStack_98[3] = 0x23;
  auStack_98[4] = 0x29;
  auStack_98[5] = 0x2f;
  auStack_98[6] = 2;
  auStack_98[7] = 7;
  auStack_98[8] = 0xc;
  auStack_98[9] = 0x12;
  auStack_98[10] = 0x18;
  auStack_98[0xb] = 0x1e;
  auStack_98[0xc] = 0x27;
  auStack_98[0xd] = 0x2d;
  auStack_98[0xe] = 0x33;
  auStack_98[0xf] = 6;
  auStack_98[0x10] = 0xb;
  auStack_98[0x11] = 0x10;
  auStack_98[0x12] = 0x16;
  auStack_98[0x13] = 0x1c;
  auStack_98[0x14] = 0x22;
  auStack_98[0x15] = 0x28;
  auStack_98[0x16] = 0x2e;
  auStack_98[0x17] = 0x34;
  xStack_38 = xRam000000011cd55a38;
  xStack_40 = xRam000000011cd55a30;
  xStack_28 = xRam000000011cd55a48;
  xStack_30 = xRam000000011cd55a40;
  xStack_18 = xRam000000011cd55a58;
  xStack_20 = xRam000000011cd55a50;
  xStack_10 = 1;
  xStack_f = 0;
  xStack_e = 2;
  xStack_d = 2;
  xStack_c = 2;
  iVar14 = 0x11cd55000;
  uVar1 = *(uint1 *)(iRam000000011cd55a60 + 10);
  if (uVar1 != 0) {
    if ((uint1)(uVar1 - 1) < 0xf) {
      uVar6 = 0;
      iVar2 = iRam000000011cd55a88;
    }
    else {
      uVar12 = 0;
      pcVar8 = pcRam000000011cd55a78;
      pcVar10 = pcRam000000011cd55a70;
      pxVar5 = pxRam000000011cd55a68;
      pcVar11 = pcRam000000011cd55a80;
      do {
        uVar16 = CONCAT71((unkint7)(((uint8)CONCAT15(-(pcVar10[0x798] == '\x01'),
                                                     CONCAT14(-(pcVar10[0x3cc] == '\x01'),
                                                              CONCAT13(-(*pcVar10 == '\x01'),
                                                                       CONCAT12(-(pxVar5[0xf2f] == '\x01'),
                                                                                CONCAT11(-(pxVar5[0xb63] == '\x01'),
                                                                                         -(pxVar5[0x797] == '\x01'))))
                                                             )) << 0x10) >> 8),-(pxVar5[-1] == '\x01')) &
                 0xffffffffffffff01;
        uVar17 = CONCAT62((unkint6)(uVar16 >> 0x10),CONCAT11(-(pxVar5[0x3cb] == '\x01'),(char)uVar16)) &
                 0xffffffffffff01ff;
        uVar16 = CONCAT53((unkint5)(uVar17 >> 0x18),CONCAT12((char)(uVar16 >> 0x10),(int2)uVar17)) &
                 0xffffffffff01ffff;
        uVar17 = CONCAT44((int4)(uVar16 >> 0x20),CONCAT13((char)(uVar17 >> 0x18),(unkint3)uVar16)) &
                 0xffffffff01ffffff;
        uVar16 = CONCAT35((unkint3)(uVar17 >> 0x28),CONCAT14((char)(uVar16 >> 0x20),(int4)uVar17)) &
                 0xffffff01ffffffff;
        uVar17 = CONCAT26((int2)(uVar16 >> 0x30),CONCAT15((char)(uVar17 >> 0x28),(unkint5)uVar16)) &
                 0xffff01ffffffffff;
        uVar16 = CONCAT17((char)(uVar17 >> 0x38),CONCAT16((char)(uVar16 >> 0x30),(unkint6)uVar17)) & 0x101ffffffffffff
        ;
        uVar17 = CONCAT71((unkint7)(((uint8)CONCAT15(-(*pcVar11 == '\x01'),
                                                     CONCAT14(-(pcVar8[0xf30] == '\x01'),
                                                              CONCAT13(-(pcVar8[0xb64] == '\x01'),
                                                                       CONCAT12(-(pcVar8[0x798] == '\x01'),
                                                                                CONCAT11(-(pcVar8[0x3cc] == '\x01'),
                                                                                         -(*pcVar8 == '\x01')))))) <<
                                    0x10) >> 8),-(pcVar10[0xb64] == '\x01')) & 0xffffffffffffff01;
        uVar18 = CONCAT62((unkint6)(uVar17 >> 0x10),CONCAT11(-(pcVar10[0xf30] == '\x01'),(char)uVar17)) &
                 0xffffffffffff01ff;
        uVar17 = CONCAT53((unkint5)(uVar18 >> 0x18),CONCAT12((char)(uVar17 >> 0x10),(int2)uVar18)) &
                 0xffffffffff01ffff;
        uVar18 = CONCAT44((int4)(uVar17 >> 0x20),CONCAT13((char)(uVar18 >> 0x18),(unkint3)uVar17)) &
                 0xffffffff01ffffff;
        uVar17 = CONCAT35((unkint3)(uVar18 >> 0x28),CONCAT14((char)(uVar17 >> 0x20),(int4)uVar18)) &
                 0xffffff01ffffffff;
        uVar18 = CONCAT26((int2)(uVar17 >> 0x30),CONCAT15((char)(uVar18 >> 0x28),(unkint5)uVar17)) &
                 0xffff01ffffffffff;
        uVar17 = CONCAT17((char)(uVar18 >> 0x38),CONCAT16((char)(uVar17 >> 0x30),(unkint6)uVar18)) & 0x101ffffffffffff
        ;
        *pxVar5 = (char)uVar16;
        pxVar5[0x3cc] = (char)(uVar16 >> 8);
        pxVar5[0x798] = (char)(uVar16 >> 0x10);
        pxVar5[0xb64] = (char)(uVar16 >> 0x18);
        pxVar5[0xf30] = (char)(uVar16 >> 0x20);
        pcVar10[1] = (char)(uVar16 >> 0x28);
        pcVar10[0x3cd] = (char)(uVar16 >> 0x30);
        pcVar10[0x799] = (char)(uVar16 >> 0x38);
        pcVar10[0xb65] = (char)uVar17;
        pcVar10[0xf31] = (char)(uVar17 >> 8);
        pcVar8[1] = (char)(uVar17 >> 0x10);
        pcVar8[0x3cd] = (char)(uVar17 >> 0x18);
        pcVar8[0x799] = (char)(uVar17 >> 0x20);
        pcVar8[0xb65] = (char)(uVar17 >> 0x28);
        pcVar8[0xf31] = (char)(uVar17 >> 0x30);
        pcVar11[1] = (char)(uVar17 >> 0x38);
        uVar12 = uVar12 + 1;
        pxVar5 = pxVar5 + 0x3cc0;
        pcVar10 = pcVar10 + 0x3cc0;
        pcVar8 = pcVar8 + 0x3cc0;
        pcVar11 = pcVar11 + 0x3cc0;
      } while (uVar12 < uVar1 >> 4);
      uVar6 = uVar1 & 0xf0;
      iVar2 = iRam000000011cd55a88;
      if (uVar6 == uVar1) goto code_r0x00011cd55728;
    }
    do {
      iVar9 = iVar2 + (int8)(int4)uVar6 * 0x3cc;
      *(bool *)(iVar9 + 0x395) = *(char *)(iVar9 + 0x394) == '\x01';
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 <= uVar1 && uVar1 != uVar6);
  }
code_r0x00011cd55728:
  iVar2 = iRam000000011cd55a88;
  cVar4 = *(char *)((int8)&xStack_40 + (int8)(int4)uVar15);
  if (cVar4 == '\0') {
    iVar9 = 0;
    do {
      *(xunknown1 *)(iVar2 + (uint8)auStack_98[iVar9 + 0xc] * 0x3cc + 0x395) = 1;
      *(xunknown1 *)(iVar2 + (uint8)auStack_98[iVar9] * 0x3cc + 0x395) = 1;
      iVar9 = iVar9 + 1;
    } while (iVar9 != 0xc);
  }
  else if (cVar4 == '\x01') {
    cVar3 = func_0x00011cd55240(1);
    iVar2 = iRam000000011cd55a88;
    uVar1 = auStack_98[(int8)(int4)(uint4)*(uint1 *)(*(int8 *)(extraout_x9 + 0xa20) + 0x8e) + 0x18];
    uVar12 = 0;
    iVar9 = 0;
    while( true ) {
      *(char *)(iVar2 + (uint8)auStack_98[iVar9 + 0xc] * 0x3cc + 0x395) = cVar4;
      if ((cVar3 != '\0' && uVar12 <= uVar1) && (cVar3 == '\0' || uVar1 != uVar12)) {
        *(char *)(iVar2 + (uint8)auStack_98[iVar9] * 0x3cc + 0x395) = cVar4;
      }
      iVar13 = extraout_x9;
      iVar14 = extraout_x10;
      param_1 = extraout_w8;
      if (iVar9 + 1 == 0xc) break;
      uVar12 = auStack_98[(int8)(int4)(uint4)auStack_98[iVar9 + 1] + 0x18];
      iVar9 = iVar9 + 1;
    }
  }
  else if (cVar4 == '\x02') {
    cVar4 = func_0x00011cd55240(2);
    iVar2 = iRam000000011cd55a88;
    uVar1 = auStack_98[(int8)(int4)(uint4)*(uint1 *)(*(int8 *)(extraout_x9_00 + 0xa20) + 0x8e) + 0x18];
    uVar12 = 0xd;
    iVar9 = 0;
    while( true ) {
      *(xunknown1 *)(iVar2 + (uint8)auStack_98[iVar9] * 0x3cc + 0x395) = 1;
      if (cVar4 != '\0' && uVar1 < uVar12) {
        *(xunknown1 *)(iVar2 + (uint8)auStack_98[iVar9 + 0xc] * 0x3cc + 0x395) = 1;
      }
      iVar13 = extraout_x9_00;
      iVar14 = extraout_x10_00;
      param_1 = extraout_w8_00;
      if (iVar9 + 1 == 0xc) break;
      uVar12 = auStack_98[(int8)(int4)(uint4)auStack_98[iVar9 + 0xd] + 0x18];
      iVar9 = iVar9 + 1;
    }
  }
  if (param_1 == 1) {
    uVar1 = *(uint1 *)(*(int8 *)(iVar13 + 0xa20) + 0x8e);
    cVar4 = *(char *)(iRam000000011cd55a88 + (int8)(int4)(uint4)uVar1 * 0x3cc + 899);
    if (cVar4 < -1) {
      uVar12 = *(uint1 *)(*(int8 *)(iVar14 + 0xa60) + 10);
      if (2 < uVar12) {
        uVar1 = auStack_98[(int8)(int4)(uint4)uVar1 + 0x18];
        puVar7 = (uint1 *)((int8)&xStack_80 + 2);
        pxVar5 = (xunknown1 *)(iRam000000011cd55a88 + 0xb2d);
        iVar13 = iRam000000011cd55a88 + 0xef9;
        do {
          if (*puVar7 < uVar1) {
            *pxVar5 = 1;
          }
          puVar7 = puVar7 + 1;
          pxVar5 = pxVar5 + 0x3cc;
        } while ((xunknown1 *)(iVar13 + ((uint8)(uVar12 - 3) & 0xff) * 0x3cc) != pxVar5);
        return;
      }
    }
    else if (('\x01' < cVar4) && (uVar12 = *(uint1 *)(*(int8 *)(iVar14 + 0xa60) + 10), 2 < uVar12)) {
      uVar1 = auStack_98[(int8)(int4)(uint4)uVar1 + 0x18];
      puVar7 = (uint1 *)((int8)&xStack_80 + 2);
      pxVar5 = (xunknown1 *)(iRam000000011cd55a88 + 0xb2d);
      iVar13 = iRam000000011cd55a88 + 0xef9;
      do {
        if (uVar1 < *puVar7) {
          *pxVar5 = 1;
        }
        puVar7 = puVar7 + 1;
        pxVar5 = pxVar5 + 0x3cc;
      } while ((xunknown1 *)(iVar13 + ((uint8)(uVar12 - 3) & 0xff) * 0x3cc) != pxVar5);
      return;
    }
  }
  return;
}
