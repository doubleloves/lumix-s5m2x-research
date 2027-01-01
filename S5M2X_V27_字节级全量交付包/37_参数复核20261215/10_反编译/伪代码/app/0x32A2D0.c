
int4 F_32A2D0(void)

{
  int4 iVar1;
  int4 iVar2;
  int4 iVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  char cVar8;
  int4 iVar9;
  char *pcVar10;
  char *pcVar11;
  int8 iVar12;
  int8 *piVar13;
  char cVar14;
  xunknown1 xVar15;
  uint1 uVar16;
  xunknown2 xVar17;
  int2 iVar18;
  int4 iVar19;
  xunknown4 xVar20;
  int4 iVar21;
  uint4 uVar22;
  char *pcVar23;
  uint4 uVar24;
  int8 iVar25;
  uint1 *puVar26;
  int4 iVar27;
  uint4 uVar28;
  xunknown1 *pxVar29;
  uint4 uVar30;
  uint4 uVar31;
  uint1 uVar32;
  uint4 uVar33;
  xunknown8 xVar34;
  xunknown1 axStack_50 [4];
  xunknown4 xStack_4c;
  xunknown4 xStack_48;
  xunknown4 xStack_44;
  uint4 uStack_40;
  int4 iStack_3c;
  int4 iStack_38;
  xunknown2 xStack_34;
  xunknown2 xStack_32;
  xunknown2 xStack_30;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  xunknown2 xStack_24;
  xunknown2 xStack_22;
  xunknown2 xStack_20;
  xunknown2 xStack_1e;
  uint4 uStack_1c;
  xunknown1 axStack_18 [24];
  
  pcVar23 = pcRam000000011cd61f68;
  pxVar29 = pxRam000000011cd61f60;
  *pcRam000000011cd61f58 = '\0';
  *pxVar29 = 0;
  if (((((**(uint1 **)(pcVar23 + 0x800) >> 6 & 1) != 0) && (cVar14 = func_0x00011cd5dce0(), cVar14 == '\x01')) &&
      ((*(uint1 *)(iRam000000011cd61f70 + 0xddc) >> 4 & 1) != 0)) && ((uint1)pcVar23[0xa8] < 2)) {
    *pxVar29 = 1;
  }
  iVar12 = iRam000000011cd61f70;
  pcVar23 = pcRam000000011cd61f68;
  cVar14 = pcRam000000011cd61f68[5];
  if (cVar14 == '\x01') {
    if (*(char *)(iRam000000011cd61f70 + 0xb7c) == '\x01') {
      if (((uint1)pcRam000000011cd61f68[0x6f8] >> 2 & 1) != 0) {
        cVar14 = func_0x00011d1ced10();
        if (cVar14 == '\x01') goto code_r0x00011cd606bc;
        cVar14 = *pcRam000000011cd61f58;
        pcVar23[5] = '\x02';
        goto code_r0x00011cd60484;
      }
      pcRam000000011cd61f68[5] = '\x02';
code_r0x00011cd606e4:
      uVar22 = (uint4)*(uint2 *)(pcRam000000011cd61f68 + 6);
      goto code_r0x00011cd6035c;
    }
code_r0x00011cd60614:
    if (*(int2 *)(pcRam000000011cd61f68 + 6) == 0) goto code_r0x00011cd604b4;
code_r0x00011cd60360:
    pcVar23 = pcRam000000011cd61f78;
    iVar12 = iRam000000011cd61f70;
    if (((pcRam000000011cd61f78[0x48] != '\0') || ((int2)piRam000000011cd61f80[1] != 0x2001)) ||
       (*(int4 *)(iRam000000011cd61f70 + 0x9ec) != 0)) goto code_r0x00011cd604b4;
    iVar19 = func_0x00011cd8d770(*(xunknown1 *)(iRam000000011cd61f70 + 0x2780));
    cVar14 = func_0x00011cd7bdb0();
    if (((cVar14 != '\0') && (iVar19 - 1U < 2)) &&
       (cVar14 = func_0x00011cdcbce0(*(xunknown4 *)(iVar12 + 0x2ea0)), cVar14 != '\0')) {
      pcVar23[0x48] = '\x01';
      pcVar23[0x4a] = -1;
      pcVar23[0x4b] = -1;
      pcVar23[0x49] = '\0';
      xVar34 = xRam000000011cd61fe0;
      *(int4 *)(pcVar23 + 0x44) = iVar19;
      func_0x00011cd9cb00(xVar34);
      iVar12 = iRam000000011cd61fa8;
      func_0x00011cd9cb00(iRam000000011cd61fa8 + (uint8)(uint1)pcVar23[0x49] * 0x3cc + 0xe8);
      func_0x00011cd9cb00(iVar12 + (uint8)(uint1)pcVar23[0x49] * 0x3cc + 0x1b0);
      func_0x00011cd8e0d0(4);
      func_0x00011cd8d800();
      func_0x00011cda1aa0(0,1);
      func_0x00011cd89c10(pcVar23[0x49],pcVar23[0x49]);
      func_0x00011cd8a980(pcVar23[0x49],pcVar23[0x49]);
      pcRam000000011cd61f68[0x6fe] = pcRam000000011cd61f68[0x6fe] | 0x20;
    }
  }
  else {
    if (cVar14 != '\0') {
      if (cVar14 == '\x02') {
        cVar14 = func_0x00011d1ced10();
        if (cVar14 != '\0') {
code_r0x00011cd606bc:
          if (((uint1)pcVar23[0x6fe] >> 5 & 1) == 0) {
            func_0x00011cd8d800();
            func_0x00011cda1aa0(0,1);
            piVar13 = piRam000000011cd61f80;
            func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
            func_0x00011cd8a980(0,*(uint1 *)((int8)piVar13 + 10) - 1);
            pcVar23[0x6fe] = pcVar23[0x6fe] | 0x20;
          }
          pcRam000000011cd61f68[5] = '\x03';
        }
        cVar14 = *pcRam000000011cd61f58;
        goto code_r0x00011cd60484;
      }
      if (cVar14 != '\x03') goto code_r0x00011cd60614;
      uVar22 = (uint4)*(uint2 *)(pcRam000000011cd61f68 + 6);
      if (*(char *)(iRam000000011cd61f70 + 0x2f32) != '\x01') goto code_r0x00011cd6035c;
      *(uint2 *)(pcRam000000011cd61f68 + 6) = *(uint2 *)(pcRam000000011cd61f68 + 6) + 1;
      cVar14 = func_0x00011cd899a0();
      if ((cVar14 != '\0') && ((pcVar23[0x6f8] & 1U) == 0)) {
        func_0x00011cda1aa0(1,0);
      }
      iVar18 = *(int2 *)(pcRam000000011cd61f78 + 0x4a);
      if (iVar18 < 0) {
        iVar18 = iVar18 + 1;
        if (*(int2 *)(iRam000000011cd61f70 + 0xd9c) != 0) {
          iVar18 = 1;
        }
      }
      else {
        iVar18 = iVar18 + 1;
      }
      *(int2 *)(pcRam000000011cd61f78 + 0x4a) = iVar18;
      pcVar23 = pcRam000000011cd61f68;
      if (((**(char **)(pcRam000000011cd61f68 + 0x730) < '\0') && (1 < *(uint2 *)(pcRam000000011cd61f68 + 6))) &&
         ((*pcRam000000011cd61f88 == '\0' &&
          (((*pcRam000000011cd61fa0 == '\0' && ((*(uint1 *)(iRam000000011cd61f70 + 0x8d0) & 1) != 0)) &&
           (cVar14 = func_0x00011cdaf680(), cVar14 == '\0')))))) {
        iVar21 = *(int4 *)(iRam000000011cd61fa8 + (uint8)(uint1)pcVar23[0x8e] * 0x3cc + 0x36c);
        iVar1 = *(int4 *)((int8)piRam000000011cd61f80 + 0x6c);
        iVar2 = *(int4 *)((int8)piRam000000011cd61f80 + 0x74);
        iVar19 = *(int4 *)(pcVar23 + 0x38);
        iVar9 = *(int4 *)(pcVar23 + 0x3c);
        if ((pcVar23[8] == '\0') || (uVar22 = func_0x00011d272ca0(xRam000000011cd61fb0), 0xef < uVar22)) {
          xVar34 = 3;
          iVar3 = *(int4 *)(pcRam000000011cd61f68 + 0x40);
          iVar27 = (*(int4 *)(pcRam000000011cd61f68 + 0x38) - *(int4 *)(pcRam000000011cd61f68 + 0x3c)) / 2 +
                   *(int4 *)(pcRam000000011cd61f68 + 0x580);
          uVar33 = *(int4 *)(pcRam000000011cd61f68 + 0x3c) - iVar3;
          uVar22 = -uVar33;
          if (-1 < (int4)uVar33) {
            uVar22 = uVar33;
          }
        }
        else {
          xVar34 = 2;
          iVar3 = *(int4 *)(pcVar23 + 0x3c);
          iVar27 = *(int4 *)(pcVar23 + 0x580);
          uVar33 = *(int4 *)(pcVar23 + 0x38) - iVar3;
          uVar22 = -uVar33;
          if (-1 < (int4)uVar33) {
            uVar22 = uVar33;
          }
        }
        pcVar23 = pcRam000000011cd61f68;
        if (*(uint2 *)(pcRam000000011cd61f68 + 10) >> 1 < uVar22) {
          iVar19 = iVar19 - iVar9;
          iVar9 = -iVar19;
          if (-1 < iVar19) {
            iVar9 = iVar19;
          }
          iVar19 = 0;
          if (iVar1 != 0) {
            iVar19 = (((iVar2 + iVar21) - iVar1) * iVar9) / iVar1;
          }
          if (*(int4 *)(iRam000000011cd61f70 + 0x9ec) == 0) {
code_r0x00011cd61374:
            *(xunknown4 *)(pcRam000000011cd61f68 + 0x72c) = *(xunknown4 *)(pcRam000000011cd61f68 + 0x38);
            xStack_4c = 8;
            xStack_48 = func_0x00011cd76ac0(*piRam000000011cd61f80);
            xStack_44 = 8;
            if (*pcVar23 == '\x01') {
              iStack_3c = iVar3 + iVar19;
              iStack_38 = *(int4 *)(pcVar23 + 0x38) + iVar19;
            }
            else {
              iStack_38 = iVar3 - iVar19;
              iStack_3c = *(int4 *)(pcVar23 + 0x38) - iVar19;
            }
            uStack_40 = (uint4)(*pcVar23 == '\x01');
            xStack_34 = func_0x00011cda53c0(iStack_38 - iStack_3c);
            iVar12 = iRam000000011cd61f70;
            pcVar23 = pcRam000000011cd61f68;
            xStack_32 = 0;
            xStack_30 = 0;
            if (*(uint2 *)(pcRam000000011cd61f68 + 0x71a) != 0) {
              xStack_30 = (xunknown2)
                          (((uint4)*(uint2 *)((int8)piRam000000011cd61f80 + 0x1c) << 5) /
                          (uint4)*(uint2 *)(pcRam000000011cd61f68 + 0x71a));
            }
            xStack_2c = func_0x00011cd76a70(*(xunknown4 *)(iRam000000011cd61f70 + 0xcc4),xVar34);
            xStack_28 = func_0x00011cd76a70(*(xunknown4 *)(iVar12 + 0xcc4),1);
            xStack_24 = 1;
            xStack_22 = *(xunknown2 *)(iVar12 + 0x144a);
            xStack_20 = *(xunknown2 *)(pcVar23 + 0x70e);
            xStack_1e = *(xunknown2 *)(pcVar23 + 0x70c);
            uStack_1c = (uint1)pcVar23[0x705] >> 2 & 1;
            func_0x00011cda5510(piRam000000011cd61f80,axStack_18);
            func_0x00011cd768b0(axStack_50);
            *pcRam000000011cd61f88 = '\x01';
          }
          else if (*pcRam000000011cd61f68 == '\x01') {
            if (iVar27 < iVar19 + *(int4 *)(pcRam000000011cd61f68 + 0x38)) goto code_r0x00011cd61374;
          }
          else if ((*pcRam000000011cd61f68 == -1) && (*(int4 *)(pcRam000000011cd61f68 + 0x38) - iVar19 < iVar27))
          goto code_r0x00011cd61374;
        }
      }
      iVar12 = iRam000000011cd61fb8;
      uVar16 = *(uint1 *)(iRam000000011cd61fb8 + 0x54b8);
      func_0x00011d272ca0(*piRam000000011cd61f80 + 0x20);
      cVar14 = func_0x00011cda37c0();
      uVar22 = (uint4)uVar16;
      if (cVar14 == '\0') {
        uVar22 = uVar22 + 1;
      }
      if (*(int4 *)(iRam000000011cd61f70 + 0x9ec) == 0) {
        uVar33 = (uint4)*(uint2 *)(iVar12 + 0x5842);
      }
      else {
        if (((**(uint1 **)(pcRam000000011cd61f68 + 0x7a8) >> 3 & 1) == 0) || (1 < (uint1)pcRam000000011cd61f68[0xaf]))
        {
          uVar16 = *(uint1 *)(iRam000000011cd61fb8 + 0x54b4);
        }
        else {
          uVar16 = *(uint1 *)(iVar12 + 0x54b5);
        }
        uVar33 = (uint4)uVar16;
        if (((*(uint2 *)(piRam000000011cd61f80 + 1) & 0xfff) == 4) &&
           ((*(uint4 *)((int8)piRam000000011cd61f80 + 0xdc) & 0xfffffffd) != 0)) {
          uVar33 = (uint4)uVar16 << 1;
          if ((uint1)pcRam000000011cd61f68[0xaf] < 2) {
            uVar33 = (uint4)uVar16;
          }
        }
        func_0x00011cda3180();
      }
      func_0x00011cd9d2b0();
      if (*(char *)(iRam000000011cd61f70 + 0xaa0) == '\x01') {
        uVar24 = (uint4)*(uint2 *)(pcRam000000011cd61f68 + 0x88);
      }
      else {
        uVar24 = func_0x00011cd89bd0();
        uVar24 = uVar24 & 0xffff;
      }
      iVar9 = *(int4 *)(pcRam000000011cd61f68 + 0x3c) - *(int4 *)(pcRam000000011cd61f68 + 0x40);
      iVar19 = -iVar9;
      if (-1 < iVar9) {
        iVar19 = iVar9;
      }
      xVar17 = 0;
      if (iVar19 != 0) {
        xVar17 = (xunknown2)((int4)((uVar24 & 0xff) << 8) / iVar19);
      }
      *(xunknown2 *)(pcRam000000011cd61f68 + 0x1c) = xVar17;
      if (*(int4 *)(iRam000000011cd61f70 + 0x9ec) == 0) {
        func_0x00011cd9e110(4);
        func_0x00011cd9f940(4);
      }
      else {
        func_0x00011cd9e110(6);
        func_0x00011cd9f940(6);
      }
      if (*(int4 *)(iRam000000011cd61f70 + 0x9ec) == 0) {
        cVar14 = func_0x00011cda02f0(4);
        *pcRam000000011cd61f58 = cVar14;
      }
      else {
        cVar14 = func_0x00011cda02f0(6);
        *pcRam000000011cd61f58 = cVar14;
      }
      if (*(int4 *)(iRam000000011cd61fc8 + (int8)(int4)(uint4)*puRam000000011cd61fc0 * 0x30c8) != 8) {
        cVar14 = *pcRam000000011cd61f58;
code_r0x00011cd60dac:
        if (cVar14 != '\x01') {
          if (cVar14 == '\0') goto code_r0x00011cd604d4;
          if (cVar14 != '\x03') goto code_r0x00011cd60484;
code_r0x00011cd60dc0:
          pcVar23 = pcRam000000011cd61f68;
          pcRam000000011cd61f68[0x6fa] = pcRam000000011cd61f68[0x6fa] & 0xfe;
          if (*(uint2 *)(iRam000000011cd61fb8 + 0x5846) < (uint2)(uint1)pcVar23[8]) {
            pcVar23[8] = (char)*(uint2 *)(iRam000000011cd61fb8 + 0x5846);
          }
          pcVar23 = pcRam000000011cd61f68;
          cVar14 = pcRam000000011cd61f68[0xa8];
          pcRam000000011cd61f68[0xa8] = cVar14 + 1U;
          cVar8 = *pcVar23;
          if ((*(int4 *)(iRam000000011cd61f70 + 0x9ec) != 0) ||
             ((uint2)(uint1)(cVar14 + 1U) <= *(uint2 *)(iRam000000011cd61fb8 + 0x5840))) {
            if (cVar8 != '\x01') goto code_r0x00011cd60568;
            cVar14 = *pcRam000000011cd61f58;
            if (((uint1)pcRam000000011cd61f68[0x6fa] >> 2 & 1) == 0) goto code_r0x00011cd60484;
code_r0x00011cd6185c:
            pcRam000000011cd61f68[0x6f9] = pcRam000000011cd61f68[0x6f9] | 0x40;
            goto code_r0x00011cd60484;
          }
          *pcRam000000011cd61f58 = '\x02';
          if ((cVar8 == '\x01') && (cVar14 = '\x02', ((uint1)pcVar23[0x6fa] >> 2 & 1) != 0))
          goto code_r0x00011cd6185c;
          goto code_r0x00011cd607b8;
        }
        cVar14 = func_0x00011cd5dce0();
        pcVar23 = pcRam000000011cd61f68;
        if (cVar14 != '\x01') {
          if ((*pcRam000000011cd61f78 == '\x02') && (((uint1)pcRam000000011cd61f68[0x6fd] >> 4 & 1) != 0)) {
            cVar14 = func_0x00011cd58f80(*(xunknown4 *)(iRam000000011cd61f70 + 0x9ec),
                                         *(xunknown1 *)(iRam000000011cd61f70 + 0xd68));
            if (cVar14 == '\0') {
              pcVar23[0x6fd] = pcVar23[0x6fd] & 0xfd;
            }
            pcVar23 = pcRam000000011cd61f68;
            *(xunknown4 *)(pcRam000000011cd61f68 + 0x9c) = *(xunknown4 *)(pcRam000000011cd61f68 + 0x90);
            if (((uint1)pcVar23[0x6fd] >> 1 & 1) != 0) {
              cVar14 = *pcRam000000011cd61f58;
              pcVar23[0x6f9] = pcVar23[0x6f9] & 0x3f;
              goto code_r0x00011cd60484;
            }
            uVar16 = pcVar23[0xa8];
            if (uVar16 == 0) {
              pcVar23[0xa8] = '\x01';
            }
            else if (1 < uVar16) {
              pcVar23[0xa8] = uVar16 - 1;
            }
            iVar12 = iRam000000011cd61fb8;
            pcVar23 = pcRam000000011cd61f68;
            if (*(uint1 *)(iRam000000011cd61fb8 + 0x5849) < (uint1)pcRam000000011cd61f68[8]) {
              uVar16 = pcRam000000011cd61f68[8] - 1;
              pcRam000000011cd61f68[8] = uVar16;
              if (*(uint2 *)(iVar12 + 0x5846) < (uint2)uVar16) {
                pcVar23[8] = (char)*(uint2 *)(iVar12 + 0x5846);
              }
            }
            pcVar23 = pcRam000000011cd61f68;
            pcRam000000011cd61f68[0x6fd] = pcRam000000011cd61f68[0x6fd] | 2;
            pcVar23[0x6fa] = pcVar23[0x6fa] & 0xfc;
          }
          else {
            if ((pcRam000000011cd61f68[0x6fa] & 1U) == 0) goto code_r0x00011cd615ac;
            pcRam000000011cd61f68[0x6fa] = pcRam000000011cd61f68[0x6fa] & 0xfe;
            pcVar10 = pcRam000000011cd61f68;
            if (pcVar23[4] != '\x01') {
              if (*pcVar23 == '\x01') {
                if (*piRam000000011cd61fd8 < *(int4 *)(pcVar23 + 0x90)) goto code_r0x00011cd615ac;
              }
              else if ((*pcVar23 != -1) || (*(int4 *)(pcVar23 + 0x90) < *piRam000000011cd61fd8)) {
code_r0x00011cd615ac:
                pcVar23[0x6f9] = pcVar23[0x6f9] & 0x3f;
                goto code_r0x00011cd608a8;
              }
            }
            pcRam000000011cd61f68[0x6fa] = pcRam000000011cd61f68[0x6fa] | 2;
            uVar16 = pcVar10[0x8a];
            if (*(char *)(iRam000000011cd61fa8 + (uint8)uVar16 * 0x3cc + 0x10) == '\x04') {
              pcVar10[0x6fb] = pcVar10[0x6fb] | 0x10;
            }
            pcVar23 = pcRam000000011cd61f68;
            pcRam000000011cd61f68[8] = (char)*(xunknown2 *)(iRam000000011cd61fb8 + 0x5846);
            pcVar23[0x8b] = uVar16;
            pcVar23[0xa8] = pcVar23[0xa8] + '\x01';
          }
          *pcRam000000011cd61f58 = '\x03';
          pcVar23[0x6f9] = pcVar23[0x6f9] & 0x3f;
          goto code_r0x00011cd60568;
        }
        pcRam000000011cd61f68[0x6f9] = pcRam000000011cd61f68[0x6f9] & 0x3f;
        goto code_r0x00011cd608a8;
      }
      func_0x00011cda3870(8,iRam000000011cd61fc8 + (uint8)*puRam000000011cd61fc0 * 0x30c8);
      cVar14 = *pcRam000000011cd61f58;
      if (cVar14 != '\0') goto code_r0x00011cd60dac;
      if ((((*(uint8 *)(pcRam000000011cd61f68 + 0xa8) & 0xff000000000000ff) == 0) &&
          ((uint1)pcRam000000011cd61f68[4] < 2)) &&
         ((int4)*(char *)(iRam000000011cd61fd0 + 0x14) + (int4)*pcRam000000011cd61f68 == 0)) {
        *pcRam000000011cd61f58 = '\x03';
        goto code_r0x00011cd60dc0;
      }
code_r0x00011cd604d4:
      pcVar23 = pcRam000000011cd61f68;
      uVar24 = (uint4)*(uint1 *)(iRam000000011cd61f70 + 0xaa0);
      if (*(uint1 *)(iRam000000011cd61f70 + 0xaa0) == 2) goto code_r0x00011cd61808;
      iVar19 = *(int4 *)(iRam000000011cd61f70 + 0x9ec);
      if ((((iVar19 != 0) && ((*(uint1 *)(iRam000000011cd61f70 + 0xddc) & 1) == 0)) &&
          ((uint4)(*(int4 *)(pcRam000000011cd61f68 + 0x6ec) - *(int4 *)(pcRam000000011cd61f68 + 0x598)) <
           *(uint4 *)(pcRam000000011cd61f68 + 0x548))) &&
         ((int4)*pcRam000000011cd61f68 * *(int4 *)(pcRam000000011cd61f68 + 0x34) <
          (int4)*pcRam000000011cd61f68 * *(int4 *)(pcRam000000011cd61f68 + 0x3c))) {
        pcRam000000011cd61f68[0x6fa] = pcRam000000011cd61f68[0x6fa] & 0xfc;
        if (*(uint2 *)(iRam000000011cd61fb8 + 0x5846) < (uint2)(uint1)pcVar23[8]) {
          pcVar23[8] = (char)*(uint2 *)(iRam000000011cd61fb8 + 0x5846);
        }
        *pcRam000000011cd61f58 = '\x03';
        goto code_r0x00011cd60568;
      }
      uVar4 = *(uint2 *)(pcRam000000011cd61f68 + 10);
      uVar30 = (uint4)uVar4;
      uVar16 = pcRam000000011cd61f68[4];
      uVar31 = (uint4)uVar16;
      iVar21 = *(int4 *)(pcRam000000011cd61f68 + 0x30) - *(int4 *)(pcRam000000011cd61f68 + 0x3c);
      iVar9 = -iVar21;
      if (-1 < iVar21) {
        iVar9 = iVar21;
      }
      uVar28 = 0;
      if (uVar4 != 0) {
        uVar28 = iVar9 / (int4)(uint4)uVar4;
      }
      uVar28 = uVar28 & 0xffff;
      if (1 < uVar16) {
        if (uVar16 != 3) {
          uVar22 = (uint4)*(uint2 *)(pcRam000000011cd61f68 + 6);
          goto code_r0x00011cd6035c;
        }
        *puRam000000011cd61f90 = *puRam000000011cd61f90 + 1;
        iVar12 = iRam000000011cd61fb8;
        if (*(char *)(iRam000000011cd61f70 + 0xb7e) != '\0') goto code_r0x00011cd61808;
        if (uVar28 < uVar22) goto code_r0x00011cd61b20;
        if (uVar28 <= *(uint1 *)(iRam000000011cd61fb8 + 0x54ba)) goto code_r0x00011cd61808;
        **(uint1 **)(pcVar23 + 2000) = **(uint1 **)(pcVar23 + 2000) | 0x40;
        pcVar23[4] = '\0';
        if (*(uint2 *)(iVar12 + 0x5846) < (uint2)(uint1)pcVar23[8]) {
          pcVar23[8] = (char)*(uint2 *)(iVar12 + 0x5846);
        }
code_r0x00011cd61938:
        func_0x00011cd8b880(4);
        func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
        pcRam000000011cd61f68[0x560] = '\x02';
        cVar14 = *pcRam000000011cd61f58;
        goto code_r0x00011cd60484;
      }
      cVar14 = func_0x00011cd5dce0();
      pcVar10 = pcRam000000011cd61f68;
      if (cVar14 == '\x01') {
        if (uVar28 < uVar22) {
          if (*(char *)(iRam000000011cd61f70 + 0xb7e) == '\0') {
code_r0x00011cd61b20:
            pcVar23[4] = '\x02';
            **(uint1 **)(pcVar23 + 2000) = **(uint1 **)(pcVar23 + 2000) | 0x20;
            func_0x00011cd8b880(3);
            func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
            pcVar23[0x560] = '\x02';
            cVar14 = *pcRam000000011cd61f58;
            goto code_r0x00011cd60484;
          }
        }
        else if (*(char *)(iRam000000011cd61f70 + 0xb7e) == '\0') {
          cVar14 = func_0x00011cd58ad0();
          pcVar23[8] = cVar14;
          func_0x00011cd8b880(4);
          if (*(int4 *)(pcVar23 + 0xc) != *(int4 *)(pcVar23 + 0x568)) {
            func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
            pcVar23[0x560] = '\x02';
            cVar14 = *pcRam000000011cd61f58;
            goto code_r0x00011cd60484;
          }
code_r0x00011cd61cb4:
          cVar14 = *pcRam000000011cd61f58;
          goto code_r0x00011cd60484;
        }
code_r0x00011cd61808:
        uVar22 = (uint4)*(uint2 *)(pcRam000000011cd61f68 + 6);
      }
      else {
        if (iVar19 == 0) {
          if (pcVar23[0xaf] != '\x03') {
            uVar16 = *(uint1 *)(iRam000000011cd61fb8 + 0x5827);
            goto code_r0x00011cd61750;
          }
          if ((pcVar23[0x6fa] & 1U) == 0) {
            uVar16 = *(uint1 *)(iRam000000011cd61fb8 + 0x5826);
          }
          else {
            uVar16 = *(uint1 *)(iRam000000011cd61fb8 + 0x5825);
          }
          uVar32 = 3;
          if (uVar22 <= uVar28 || uVar24 == 1) goto code_r0x00011cd61c54;
code_r0x00011cd61bc4:
          if (*(char *)(iRam000000011cd61f70 + 0xb7e) == '\0') {
            if (uVar31 == 1) {
              *piRam000000011cd61fd8 = *(int4 *)(pcRam000000011cd61f68 + 0x38) + (int4)*pcRam000000011cd61f68 * uVar30
              ;
            }
            pcVar23 = pcRam000000011cd61f68;
            pcRam000000011cd61f68[4] = '\x02';
            puVar26 = *(uint1 **)(pcVar23 + 2000);
            *puVar26 = *puVar26 | 0x20;
            func_0x00011cd8b880(3);
            func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
            pcVar23[0x560] = '\x02';
            cVar14 = *pcRam000000011cd61f58;
            goto code_r0x00011cd60484;
          }
          goto code_r0x00011cd61808;
        }
        uVar16 = *(uint1 *)(iRam000000011cd61fb8 + 0x5824);
code_r0x00011cd61750:
        if (uVar24 != 1 && uVar28 < uVar22) goto code_r0x00011cd61bc4;
        uVar32 = pcRam000000011cd61f68[0xaf];
        if (2 < uVar32) {
code_r0x00011cd61c54:
          if (uVar16 < (uint1)pcRam000000011cd61f68[8]) {
            if (*(char *)(iRam000000011cd61f70 + 0xb7e) == '\0') {
              if (uVar31 == 1) {
                cVar14 = *pcRam000000011cd61f68;
                pcRam000000011cd61f68[4] = '\0';
                *piRam000000011cd61fd8 = *(int4 *)(pcVar10 + 0x38) + (int4)cVar14 * uVar30;
                puVar26 = *(uint1 **)(pcVar10 + 2000);
                *puVar26 = *puVar26 | 0x80;
              }
              pcVar23 = pcRam000000011cd61f68;
              *puRam000000011cd61f98 = *(uint2 *)(pcRam000000011cd61f68 + 6);
              pcVar23[8] = uVar16;
              func_0x00011cd8b880(4);
              func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
              pcVar23[0x560] = '\x02';
              goto code_r0x00011cd61cb4;
            }
            goto code_r0x00011cd61808;
          }
        }
        uVar22 = (uint4)*(uint2 *)(pcRam000000011cd61f68 + 6);
        if ((((int4)((uVar22 - *puRam000000011cd61f90) - (uint4)*puRam000000011cd61f98) < (int4)uVar33) ||
            (uVar28 <= *(uint2 *)(iRam000000011cd61fb8 + 0x5844))) ||
           (*(uint4 *)(pcRam000000011cd61f68 + 0x10) <= *(uint4 *)(pcRam000000011cd61f68 + 0xc)))
        goto code_r0x00011cd6035c;
        if (((uint1)pcRam000000011cd61f68[0x6fa] >> 1 & 1) == 0) {
code_r0x00011cd61df0:
          if (*(char *)(iRam000000011cd61f70 + 0xb7e) == '\0') {
            *puRam000000011cd61f98 = *(uint2 *)(pcRam000000011cd61f68 + 6);
            *puRam000000011cd61f90 = 0;
            if (uVar32 < 3) {
              cVar14 = func_0x00011cda7750(0);
              uVar16 = pcRam000000011cd61f68[8];
              if (cVar14 == '\0') {
                if ((uint2)uVar16 < *(uint2 *)(iRam000000011cd61fb8 + 0x584e)) goto code_r0x00011cd61ec0;
              }
              else if ((uint2)uVar16 < *(uint2 *)(iRam000000011cd61fb8 + 0x5820)) {
code_r0x00011cd61ec0:
                pcRam000000011cd61f68[8] = uVar16 + 1;
              }
            }
            else if ((uint1)pcRam000000011cd61f68[8] < uVar16) {
              pcRam000000011cd61f68[8] = pcRam000000011cd61f68[8] + 1;
            }
            pcVar23 = pcRam000000011cd61f68;
            if (*(uint2 *)(iRam000000011cd61fb8 + 0x5846) < (uint2)(uint1)pcRam000000011cd61f68[8]) {
              pcRam000000011cd61f68[0x6fa] = pcRam000000011cd61f68[0x6fa] | 1;
              pcVar23[4] = '\x01';
              puVar26 = *(uint1 **)(pcVar23 + 2000);
              *puVar26 = *puVar26 | 0x10;
            }
            goto code_r0x00011cd61938;
          }
        }
        else {
          cVar14 = *pcRam000000011cd61f68;
          iVar9 = *(int4 *)(pcRam000000011cd61f68 + 0x2c) + (int4)cVar14 * uVar30 * uVar33;
          iVar19 = *(int4 *)(pcRam000000011cd61f68 + 0x20);
          if (*(int4 *)(pcRam000000011cd61f68 + 0x20) < iVar9) {
            iVar19 = iVar9;
          }
          iVar9 = *(int4 *)(pcRam000000011cd61f68 + 0x24);
          if (iVar19 < *(int4 *)(pcRam000000011cd61f68 + 0x24)) {
            iVar9 = iVar19;
          }
          if (cVar14 == 1) {
            if (iVar9 <= *(int4 *)(pcRam000000011cd61f68 + 0x38)) goto code_r0x00011cd61df0;
          }
          else if ((cVar14 == -1) && (*(int4 *)(pcRam000000011cd61f68 + 0x38) <= iVar9)) goto code_r0x00011cd61df0;
        }
      }
code_r0x00011cd6035c:
      if (uVar22 == 0) goto code_r0x00011cd604b4;
      goto code_r0x00011cd60360;
    }
    if (*(char *)(iRam000000011cd61f70 + 0xaa0) == '\x02') {
      cVar14 = func_0x00011d1ced10();
      if (cVar14 == '\0') {
code_r0x00011cd609ec:
        cVar14 = *pcRam000000011cd61f58;
      }
      else {
        if (((pcRam000000011cd61f78[0x48] == '\0') || (pcVar23[0xa8] == '\0')) &&
           (func_0x00011cdac8e0(4), (*(uint4 *)(piRam000000011cd61f80 + 1) & 0xffffff) == 0x352001)) {
          F_31F360(0);
        }
        pcVar23 = pcRam000000011cd61f68;
        if (((uint1)pcRam000000011cd61f68[0x6fe] >> 5 & 1) == 0) {
          func_0x00011cd8d800();
          func_0x00011cda1aa0(0,1);
          piVar13 = piRam000000011cd61f80;
          func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cd61f80 + 10) - 1);
          func_0x00011cd8a980(0,*(uint1 *)((int8)piVar13 + 10) - 1);
          pcVar23[0x6fe] = pcVar23[0x6fe] | 0x20;
        }
        pcRam000000011cd61f68[5] = '\x03';
        cVar14 = *pcRam000000011cd61f58;
      }
    }
    else if (pcRam000000011cd61f68[0x6fb] < '\0') {
      if ((pcRam000000011cd61f78[0x48] != '\0') && (pcRam000000011cd61f68[0xa8] != '\0')) {
        pcRam000000011cd61f68[5] = '\x02';
        *pcRam000000011cd61f88 = '\0';
        *puRam000000011cd61f90 = 0;
        *puRam000000011cd61f98 = 0;
        pcVar23[0x6f8] = pcVar23[0x6f8] & 0xfe;
        goto code_r0x00011cd606e4;
      }
      func_0x00011cdac8e0(4);
      if ((*(uint4 *)(piRam000000011cd61f80 + 1) & 0xffffff) == 0x352001) {
        F_31F360(0);
      }
      cVar14 = *pcRam000000011cd61f58;
      pcRam000000011cd61f68[5] = '\x02';
    }
    else {
      cVar14 = func_0x00011d1ccd70();
      if ((((cVar14 != '\0') || ((cVar14 = func_0x00011d1ad610(), cVar14 != '\0' && (*(int4 *)(iVar12 + 0x9ec) != 0)))
           ) || (*(char *)(iRam000000011cd61f70 + 0xb7c) != '\x01')) ||
         (((uint1)pcRam000000011cd61f68[0x6fb] >> 1 & 1) != 0)) goto code_r0x00011cd609ec;
      if (((pcRam000000011cd61f78[0x48] == '\0') || (pcRam000000011cd61f68[0xa8] == '\0')) &&
         (func_0x00011cdac8e0(4), (*(uint4 *)(piRam000000011cd61f80 + 1) & 0xffffff) == 0x352001)) {
        F_31F360(0);
      }
      pcVar23 = pcRam000000011cd61f68;
      pcRam000000011cd61f68[0x560] = '\x02';
      *(xunknown4 *)(pcVar23 + 0x57c) = *(xunknown4 *)(pcVar23 + 0x30);
      pcVar23[5] = '\x01';
      cVar14 = *pcRam000000011cd61f58;
    }
    *pcRam000000011cd61f88 = '\0';
    *puRam000000011cd61f90 = 0;
    *puRam000000011cd61f98 = 0;
    pcRam000000011cd61f68[0x6f8] = pcRam000000011cd61f68[0x6f8] & 0xfe;
code_r0x00011cd60484:
    pcVar23 = pcRam000000011cd61f78;
    if (cVar14 == '\x01') {
code_r0x00011cd608a8:
      iVar12 = iRam000000011cd61fe8;
      pcVar23 = pcRam000000011cd61f68;
      uVar16 = pcRam000000011cd61f68[0x8a];
      *(uint1 *)(iRam000000011cd61fe8 + 0xfe2) = uVar16;
      *(xunknown1 *)(iVar12 + 0xfe3) = 0;
      *(xunknown1 *)(iVar12 + 0xfe4) = *(xunknown1 *)(iRam000000011cd61fa8 + (uint8)uVar16 * 0x3cc + 0x10);
      *(xunknown1 *)(iVar12 + 0xfe5) = 0;
      xVar20 = *(xunknown4 *)(pcVar23 + 0x90);
      *(char *)(iVar12 + 0xfe0) = (char)xVar20;
      *(char *)(iVar12 + 0xfe1) = (char)((uint4)xVar20 >> 8);
      xVar17 = func_0x00011d1e6760();
      *(xunknown2 *)(pcVar23 + 0x708) = xVar17;
      *(uint1 *)(iRam000000011cd61f70 + 0xddc) = *(uint1 *)(iRam000000011cd61f70 + 0xddc) & 0xfe;
      uVar4 = *(uint2 *)(piRam000000011cd61f80 + 1);
      xVar20 = *(xunknown4 *)(pcVar23 + 0x90);
      *(xunknown4 *)(pcVar23 + 0x94) = xVar20;
      if ((uVar4 & 0xbfff) == 1) {
        func_0x00011cda1720();
        xVar20 = *(xunknown4 *)(pcVar23 + 0x94);
      }
      xVar20 = func_0x00011cd9c7c0(xVar20);
      iVar12 = iRam000000011cd61f70;
      pcVar10 = pcRam000000011cd61f68;
      pcVar23 = pcRam000000011cd61f68 + 0x7c8;
      *(xunknown4 *)(pcRam000000011cd61f68 + 0x94) = xVar20;
      **(uint1 **)pcVar23 = **(uint1 **)pcVar23 | 8;
      if (*(int4 *)(iVar12 + 0x9ec) == 0) {
        cVar14 = func_0x00011cd5dce0();
        iVar19 = 4;
        if (cVar14 == '\x01') {
          *pxRam000000011cd61ff8 = 1;
          iVar21 = func_0x00011cda77d0();
          uVar22 = func_0x00011cd89bd0();
          iVar25 = iRam000000011cd61fb8;
          uVar4 = *(uint2 *)(iRam000000011cd61fb8 + 0x6296);
          uVar5 = *(uint2 *)(iRam000000011cd61fb8 + 0x6294);
          uVar33 = func_0x00011cd89bd0();
          uVar6 = *(uint2 *)(iVar25 + 0x6294);
          iVar9 = *(int4 *)(pcVar10 + 0x94) - *(int4 *)(pcVar10 + 0x38);
          iVar19 = -iVar9;
          if (-1 < iVar9) {
            iVar19 = iVar9;
          }
          uVar7 = *(uint2 *)(pcVar10 + 10);
          uVar24 = func_0x00011cd89bd0();
          pcVar23 = pcRam000000011cd61f68;
          if ((int4)((uVar24 & 0xffff) * (uint4)uVar6) < (int4)(iVar19 + (uint4)uVar7)) {
            iVar9 = *(int4 *)(pcVar10 + 0x94);
            uVar22 = (uint4)uVar5 * (uVar33 & 0xffff) + ((int4)((uVar22 & 0xffff) * iVar21) / 10) * (uint4)uVar4;
            iVar21 = iVar9 - *(int4 *)(pcVar10 + 0x38);
            iVar19 = -iVar21;
            if (-1 < iVar21) {
              iVar19 = iVar21;
            }
            if (0xffff < uVar22) {
              uVar22 = 0xffff;
            }
            if ((((int4)(iVar19 + (uint4)*(uint2 *)(pcVar10 + 10)) <= (int4)uVar22) ||
                ((*(uint1 *)(iVar12 + 0xddc) >> 4 & 1) != 0)) ||
               ((*(int4 *)(iRam000000011cd61fa8 + (uint8)(uint1)pcVar10[0x8e] * 0x3cc + 8) != -0x800000 ||
                (*(int2 *)(iVar25 + 0x6298) != 1)))) {
              pcRam000000011cd61f68[0x560] = '\x01';
              *(int4 *)(pcVar23 + 0x57c) = iVar9;
              iVar19 = 0;
              goto code_r0x00011cd6095c;
            }
          }
          pcRam000000011cd61f68[0x560] = '\x06';
          iVar19 = 0;
        }
code_r0x00011cd6095c:
        if ((uint2)((int2)piRam000000011cd61f80[1] + 0xdffcU) < 3 || (int2)piRam000000011cd61f80[1] == 0x2001) {
          pcRam000000011cd61f68[0x8e] = pcRam000000011cd61f68[0x8a];
        }
      }
      else {
        xVar17 = func_0x00011d1e6630();
        iVar25 = iRam000000011cd61fe8;
        *(char *)(iRam000000011cd61fe8 + 0xff0) = (char)xVar17;
        *(char *)(iVar25 + 0xff1) = (char)((uint2)xVar17 >> 8);
        cVar14 = func_0x00011cd58f80(*(xunknown4 *)(iVar12 + 0x9ec),*(xunknown1 *)(iVar12 + 0xd68));
        if (cVar14 == '\0') {
          pcVar10[0x6fd] = pcVar10[0x6fd] & 0xfd;
        }
        *(xunknown4 *)(pcRam000000011cd61f68 + 0x9c) = *(xunknown4 *)(pcRam000000011cd61f68 + 0x90);
        if (*(int4 *)(iRam000000011cd61f70 + 0xd38) == 1) {
          func_0x00011cda88c0(0);
        }
        pcVar23 = pcRam000000011cd61f68;
        pcRam000000011cd61f68[0x6fa] = pcRam000000011cd61f68[0x6fa] | 0x60;
        cVar14 = *pcVar23;
        pcVar23[0x57b] = cVar14;
        pcVar23[0x8c] = pcVar23[0x8a];
        *(xunknown4 *)(pcVar23 + 0xa4) = *(xunknown4 *)(pcVar23 + 0x580);
        xVar20 = *(xunknown4 *)(pcVar23 + 0x94);
        *(xunknown4 *)(pcVar23 + 0x580) = xVar20;
        iVar12 = iRam000000011cd61fa8;
        uVar16 = *(uint1 *)((int8)piRam000000011cd61f80 + 10);
        if (uVar16 != 0) {
          iVar19 = 0;
          iVar25 = 0;
          do {
            iVar25 = iVar12 + iVar25 * 0x3cc;
            iVar19 = (int4)(int2)((int2)iVar19 + 1);
            *(xunknown4 *)(iVar25 + 0xc) = *(xunknown4 *)(iVar25 + 8);
            iVar25 = (int8)iVar19;
          } while (iVar19 < (int4)(uint4)uVar16);
        }
        pcVar10 = pcRam000000011cd61f68;
        F_325E90(xVar20,*(xunknown4 *)(pcRam000000011cd61f68 + 0x598),(int8)cVar14,0);
        func_0x00011cda7010();
        iVar12 = iRam000000011cd61ff0;
        xVar15 = func_0x00011cd5d180(*(xunknown1 *)(iRam000000011cd61ff0 + 3),1);
        *(xunknown1 *)(iVar12 + 3) = xVar15;
        uVar22 = func_0x00011cda7060(0,pcVar10[0x8a],1,iRam000000011cd61fd0);
        iVar12 = iRam000000011cd61f70;
        *(uint1 *)(iRam000000011cd61f70 + 0x2ea8) =
             *(uint1 *)(iRam000000011cd61f70 + 0x2ea8) & 0x80 |
             *(uint1 *)(iRam000000011cd61f70 + 0x2ea8) & 0x3f | (uint1)((uVar22 & 1) << 6);
        uVar16 = *(uint1 *)(*(int8 *)(pcVar10 + 0x7e8) + 1);
        *(uint1 *)(*(int8 *)(pcVar10 + 0x7e8) + 1) = uVar16 & 0xc0 | uVar16 & 0x1f | (uint1)((uVar22 & 1) << 5);
        pcVar10[0x6fa] = pcVar10[0x6fa] & 0xfc;
        pcVar10[0x6fb] = pcVar10[0x6fb] & 0x7f;
        pcVar23 = pcRam000000011cd61f78;
        if (((uint1)pcVar10[0x6fd] >> 1 & 1) == 0) {
          uVar16 = pcVar10[8];
          if (uVar16 < *(uint1 *)(iRam000000011cd61fb8 + 0x584b)) {
code_r0x00011cd60ee8:
            pcRam000000011cd61f68[8] = uVar16 + 1;
          }
code_r0x00011cd60ef4:
          pcRam000000011cd61f68[0x6fd] = pcRam000000011cd61f68[0x6fd] | 2;
        }
        else {
          if (*pcRam000000011cd61f78 == '\x05') {
            pcVar10[0x560] = '\x01';
            *(xunknown4 *)(pcVar10 + 0x57c) = *(xunknown4 *)(pcVar10 + 0x94);
            iVar19 = 8;
            if (*pcRam000000011cd61f58 != '\0') {
              pcVar23[3] = '\0';
              pcVar23[4] = '\0';
            }
            goto code_r0x00011cd6086c;
          }
          if (*(char *)(iVar12 + 0xd68) == '\x06') {
            if ((*(uint2 *)(piRam000000011cd61f80 + 1) & 0xfff) == 6) {
              if (((*(int2 *)(iVar12 + 0x2f00) == *(int2 *)((int8)piRam000000011cd61f80 + 0x86)) &&
                  ((int2)piRam000000011cd61f80[0x11] == *(int2 *)(iVar12 + 0x2f02))) &&
                 (*(int4 *)(iVar12 + 0x2efc) == (int4)((uint8)piRam000000011cd61f80[0x10] >> 0x10)))
              goto code_r0x00011cd615dc;
              goto code_r0x00011cd60b74;
            }
            if ((((*(uint2 *)(piRam000000011cd61f80 + 1) & 0xfff) == 4) && (*(char *)(iVar12 + 0x2780) != '\0')) &&
               ((*(int4 *)(iVar12 + 0x2690) != (int4)((uint8)piRam000000011cd61f80[0x10] >> 0x10) ||
                (*(int2 *)((int8)piRam000000011cd61f80 + 0x86) != *(int2 *)(iVar12 + 0x2694)))))
            goto code_r0x00011cd60b74;
code_r0x00011cd615dc:
            if (pcRam000000011cd61f78[0x33] != '\x01') {
              if (pcRam000000011cd61f78[0x34] != '\x01') {
                if (pcRam000000011cd61f78[0x35] != '\x01') {
                  pcRam000000011cd61f78[5] = '\0';
                  pcVar23[0xd] = '\0';
                  pcVar23[0x20] = '\0';
                  pcVar23[0x21] = '\0';
                  pcVar23[0x22] = '\0';
                  pcVar23[0x23] = '\0';
                  pcVar23[0x24] = '\0';
                  pcVar23[0x25] = '\0';
                  pcVar23[0x26] = '\0';
                  pcVar23[0x27] = '\0';
                  pcVar23[0x28] = '\0';
                  pcVar23[0x29] = '\0';
                  pcVar23[0x2a] = '\0';
                  pcVar23[0x2b] = '\0';
                  pcVar23[0x2c] = '\0';
                  pcVar23[0x2d] = '\0';
                  pcVar23[0x2e] = '\0';
                  pcVar23[0x2f] = '\0';
                  pcVar23[0x10] = '\0';
                  pcVar23[0x11] = '\0';
                  pcVar23[0x12] = '\0';
                  pcVar23[0x13] = '\0';
                  pcVar23[0x14] = '\0';
                  pcVar23[0x15] = '\0';
                  pcVar23[0x16] = '\0';
                  pcVar23[0x17] = '\0';
                  pcVar23[0x18] = '\0';
                  pcVar23[0x19] = '\0';
                  pcVar23[0x1a] = '\0';
                  pcVar23[0x1b] = '\0';
                  pcRam000000011cd61f68[0x57a] = '\x01';
                  iVar12 = iRam000000011cd61fe8;
                  *(xunknown1 *)(iRam000000011cd61fe8 + 0xf3e) = 0;
                  *(xunknown1 *)(iVar12 + 0xf3f) = 0;
                  *(xunknown1 *)(iVar12 + 0xf3c) = 0;
                  *(xunknown1 *)(iVar12 + 0xf3d) = 0;
                  iVar19 = 4;
                  goto code_r0x00011cd6098c;
                }
                goto code_r0x00011cd60b90;
              }
              goto code_r0x00011cd61238;
            }
            if (*(uint1 *)(iRam000000011cd61fb8 + 0x584b) <= (uint1)pcRam000000011cd61f68[8])
            goto code_r0x00011cd60ef4;
code_r0x00011cd60bec:
            cVar14 = func_0x00011cd5b370();
            if ((cVar14 != '\0') &&
               (*(uint2 *)(iRam000000011cd61fb8 + 0x5aae) <= *(uint2 *)(iRam000000011cd61f70 + 0xba0))) {
              uVar16 = pcRam000000011cd61f68[8];
              goto code_r0x00011cd60ee8;
            }
            goto code_r0x00011cd60ef4;
          }
code_r0x00011cd60b74:
          if ((pcRam000000011cd61f78[0x33] == '\x01') || (pcRam000000011cd61f78[0x34] == '\x01')) {
code_r0x00011cd61238:
            if (*(uint1 *)(iRam000000011cd61fb8 + 0x584b) <= (uint1)pcRam000000011cd61f68[8])
            goto code_r0x00011cd60ef4;
            goto code_r0x00011cd60bec;
          }
code_r0x00011cd60b90:
          if (pcRam000000011cd61f78[0x35] == '\x01') goto code_r0x00011cd61238;
          cVar14 = func_0x00011cd5b370();
          if ((cVar14 != '\0') &&
             (*(uint2 *)(iRam000000011cd61fb8 + 0x5aae) <= *(uint2 *)(iRam000000011cd61f70 + 0xba0))) {
            uVar16 = pcRam000000011cd61f68[8];
            if (uVar16 < *(uint1 *)(iRam000000011cd61fb8 + 0x584b)) {
              if (((uint1)pcRam000000011cd61f68[0x6fd] >> 1 & 1) != 0) goto code_r0x00011cd60bec;
              goto code_r0x00011cd60ee8;
            }
            goto code_r0x00011cd60ef4;
          }
          uVar16 = pcRam000000011cd61f68[8];
          if ((uVar16 != 0) &&
             ((1 < uVar16 || (*(uint2 *)(iRam000000011cd61f70 + 0xba0) < *(uint2 *)(iRam000000011cd61fb8 + 0x5ab0)))))
          {
            pcRam000000011cd61f68[8] = uVar16 - 1;
          }
        }
        pcVar23 = pcRam000000011cd61f68;
        pcRam000000011cd61f68[0xa8] = '\0';
        func_0x00011cd9cb70();
        uVar16 = func_0x00011cd89ab0();
        *(uint1 *)(iRam000000011cd61f70 + 0xddc) =
             *(uint1 *)(iRam000000011cd61f70 + 0xddc) & 0xe0 |
             *(uint1 *)(iRam000000011cd61f70 + 0xddc) & 0xf | (uVar16 & 1) << 4;
        pcVar23[0x6f8] = pcVar23[0x6f8] & 0xbf;
        if (((pcRam000000011cd61f78[0x33] == '\x01') || (pcRam000000011cd61f78[0x34] == '\x01')) ||
           (pcRam000000011cd61f78[0x35] == '\x01')) {
          func_0x00011cda6e90(4);
        }
        else {
          func_0x00011cda6e90(6);
        }
        pcVar23 = pcRam000000011cd61f68;
        pcRam000000011cd61f68[0x6fe] = pcRam000000011cd61f68[0x6fe] & 0xdf;
        *(xunknown4 *)(pcVar23 + 0x57c) = *(xunknown4 *)(pcVar23 + 0x2c);
        cVar14 = *(char *)(iRam000000011cd61f70 + 0xaa0);
        if (cVar14 != '\x02') {
          cVar14 = '\x01';
        }
        pcVar23[0x560] = cVar14;
        cVar14 = func_0x00011cdaf430();
        if ((cVar14 == '\0') || (cVar14 = func_0x00011cdc0020(4), cVar14 == '\0')) {
          iVar19 = 3;
        }
        else {
          func_0x00011cdc0130(0);
          pcVar23[0x706] = pcVar23[0x706] & 0xdd;
          iVar19 = 3;
        }
      }
code_r0x00011cd6098c:
      if ((((**(uint1 **)(pcRam000000011cd61f68 + 0x738) >> 6 & 1) != 0) && (*pcRam000000011cd61f78 == '\x02')) &&
         (((uint1)pcRam000000011cd61f68[0x6fd] >> 4 & 1) != 0)) {
        pcRam000000011cd61f68[0x6fd] = pcRam000000011cd61f68[0x6fd] & 0xbfU | 0x80;
      }
      pcVar23 = pcRam000000011cd61f78;
      if (*pcRam000000011cd61f58 != '\0') {
        pcRam000000011cd61f78[3] = '\0';
        pcVar23[4] = '\0';
      }
      if (iVar19 != 3) goto code_r0x00011cd6086c;
      goto code_r0x00011cd604b4;
    }
    if (cVar14 == '\0') goto code_r0x00011cd606e4;
    if (cVar14 == '\x02') {
code_r0x00011cd607b8:
      pcVar23 = pcRam000000011cd61f68;
      **(uint1 **)(pcRam000000011cd61f68 + 0x7c8) = **(uint1 **)(pcRam000000011cd61f68 + 0x7c8) | 4;
      *(xunknown4 *)(pcVar23 + 0x94) = *(xunknown4 *)(pcVar23 + 0x554);
      iVar12 = iRam000000011cd61f70;
      *(uint1 *)(iRam000000011cd61f70 + 0xddc) = *(uint1 *)(iRam000000011cd61f70 + 0xddc) | 1;
      if (*(int4 *)(iVar12 + 0xd38) == 1) {
        func_0x00011cd5a880();
      }
      pcVar23 = pcRam000000011cd61f78;
      pcRam000000011cd61f78[5] = '\0';
      pcVar23[0xd] = '\0';
      pcVar23[0x20] = '\0';
      pcVar23[0x21] = '\0';
      pcVar23[0x22] = '\0';
      pcVar23[0x23] = '\0';
      pcVar23[0x24] = '\0';
      pcVar23[0x25] = '\0';
      pcVar23[0x26] = '\0';
      pcVar23[0x27] = '\0';
      pcVar23[0x28] = '\0';
      pcVar11 = pcRam000000011cd61f68;
      pcVar23[0x29] = '\0';
      pcVar23[0x2a] = '\0';
      pcVar23[0x2b] = '\0';
      pcVar23[0x2c] = '\0';
      pcVar23[0x2d] = '\0';
      pcVar23[0x2e] = '\0';
      pcVar23[0x2f] = '\0';
      pcRam000000011cd61f68[0x57a] = '\x01';
      iVar12 = iRam000000011cd61fe8;
      piVar13 = piRam000000011cd61f80;
      pcVar10 = pcRam000000011cd61f58;
      pcVar23[0x10] = '\0';
      pcVar23[0x11] = '\0';
      pcVar23[0x12] = '\0';
      pcVar23[0x13] = '\0';
      pcVar23[0x14] = '\0';
      pcVar23[0x15] = '\0';
      pcVar23[0x16] = '\0';
      pcVar23[0x17] = '\0';
      pcVar23[0x18] = '\0';
      pcVar23[0x19] = '\0';
      pcVar23[0x1a] = '\0';
      pcVar23[0x1b] = '\0';
      *(xunknown1 *)(iVar12 + 0xf3e) = 0;
      *(xunknown1 *)(iVar12 + 0xf3f) = 0;
      *(xunknown1 *)(iVar12 + 0xf3c) = 0;
      *(xunknown1 *)(iVar12 + 0xf3d) = 0;
      iVar18 = (int2)piVar13[1];
      cVar14 = *pcVar10;
      if (iVar18 == 0x2001) {
        pcVar11[0x8e] = (*(char *)((int8)piVar13 + 10) == '5') + '\b';
        pcVar23 = pcRam000000011cd61f78;
joined_r0x00011cd60a0c:
        pcRam000000011cd61f78 = pcVar23;
        if (cVar14 != '\0') {
code_r0x00011cd60860:
          pcVar23[3] = '\0';
          pcVar23[4] = '\0';
        }
      }
      else {
        if (iVar18 != 0x2004) {
          if (iVar18 == 0x2006) {
            pcVar11[0x8e] = '\0';
            pcVar23 = pcRam000000011cd61f78;
          }
          else {
            pcVar23 = pcRam000000011cd61f78;
            if (iVar18 == 0x2005) {
              pcVar11[0x8e] = '\0';
              pcVar23 = pcRam000000011cd61f78;
            }
          }
          goto joined_r0x00011cd60a0c;
        }
        pcVar11[0x8e] = '\0';
        if (cVar14 != '\0') goto code_r0x00011cd60860;
      }
      iVar19 = 4;
code_r0x00011cd6086c:
      *pxRam000000011cd62000 = 0;
      *pxRam000000011cd61f60 = 0;
      return iVar19;
    }
    if (cVar14 != '\x03') {
      pcRam000000011cd61f78[3] = '\0';
      pcVar23[4] = '\0';
      goto code_r0x00011cd604b4;
    }
code_r0x00011cd60568:
    pcVar23 = pcRam000000011cd61f68;
    **(uint1 **)(pcRam000000011cd61f68 + 0x7c8) = **(uint1 **)(pcRam000000011cd61f68 + 0x7c8) | 2;
    func_0x00011cd9cb70();
    func_0x00011cda6e90(4);
    pcVar23[0x6fe] = pcVar23[0x6fe] & 0xdf;
    pcVar10 = pcRam000000011cd61f68;
    if (*(char *)(iRam000000011cd61f70 + 0xaa0) == '\x02') {
      pcVar23[0x560] = '\x02';
      *(xunknown4 *)(pcVar23 + 0x57c) = *(xunknown4 *)(pcVar23 + 0x2c);
    }
    else if ((((**(uint1 **)(pcVar23 + 0x7a8) >> 5 & 1) == 0) || (-1 < *(int2 *)(pcVar23 + 0x7e))) ||
            ((*pcRam000000011cd61f78 != '\x02' || ((*(uint8 *)(pcVar23 + 0x6f8) & 0x100000020000) != 0x100000000000)))
            ) {
      pcRam000000011cd61f68[0x6fb] = pcRam000000011cd61f68[0x6fb] & 0x7f;
      *(xunknown4 *)(pcVar10 + 0x57c) = *(xunknown4 *)(pcVar10 + 0x2c);
      pcVar10[0x560] = '\x01';
    }
    else {
      pcVar23[0x6fb] = pcVar23[0x6fb] | 0x80;
      pcVar23[0x560] = '\x02';
      *(xunknown4 *)(pcVar23 + 0x57c) = *(xunknown4 *)(pcVar23 + 0x30);
    }
  }
  pcVar23 = pcRam000000011cd61f78;
  if (*pcRam000000011cd61f58 != '\0') {
    pcRam000000011cd61f78[3] = '\0';
    pcVar23[4] = '\0';
  }
code_r0x00011cd604b4:
  *pxRam000000011cd61f60 = 0;
  return 3;
}
