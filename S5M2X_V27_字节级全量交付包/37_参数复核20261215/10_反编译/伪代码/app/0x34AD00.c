
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_34AD00(void)

{
  char *pcVar1;
  char *pcVar2;
  int4 iVar3;
  uint1 uVar4;
  int2 iVar5;
  uint2 uVar6;
  int2 iVar7;
  int2 iVar8;
  int4 iVar9;
  int2 iVar10;
  char *pcVar11;
  int8 *piVar12;
  uint1 uVar13;
  char cVar14;
  xunknown1 xVar15;
  char cVar16;
  uint1 uVar17;
  xunknown2 xVar18;
  uint4 uVar19;
  xunknown4 xVar20;
  uint4 uVar21;
  int4 iVar22;
  int4 iVar23;
  xunknown4 *pxVar24;
  uint8 uVar25;
  int4 iVar26;
  int8 iVar27;
  uint4 uVar28;
  uint8 uVar29;
  uint2 *puVar30;
  int8 iVar31;
  int4 extraout_w8;
  xunknown8 extraout_x8;
  int4 extraout_w9;
  uint8 extraout_x9;
  int4 extraout_w10;
  uint8 extraout_x10;
  int4 extraout_w11;
  uint4 extraout_w12;
  int4 extraout_w13;
  uint4 extraout_w14;
  int4 extraout_w15;
  xunknown1 extraout_w18;
  xunknown8 xVar32;
  int4 iVar33;
  uint4 uVar34;
  int4 iVar35;
  int4 iStack_70;
  bool bStack_64;
  xunknown8 xStack_58;
  xunknown1 axStack_50 [4];
  xunknown4 xStack_4c;
  xunknown4 xStack_48;
  xunknown4 xStack_44;
  uint4 uStack_40;
  int4 iStack_3c;
  int4 iStack_38;
  xunknown2 xStack_34;
  xunknown2 xStack_32;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  xunknown2 xStack_24;
  xunknown2 xStack_22;
  xunknown2 xStack_20;
  xunknown2 xStack_1e;
  uint4 uStack_1c;
  xunknown1 axStack_18 [24];
  
  pcVar1 = pcRam000000011cd82740;
  uVar13 = pcRam000000011cd82740[5];
  if (uVar13 == 2) {
    cVar14 = func_0x00011d1ced10();
    if (cVar14 != '\0') {
code_r0x00011cd80de8:
      if (((uint1)pcVar1[0x6fe] >> 5 & 1) == 0) {
        func_0x00011cd8d800();
        func_0x00011cda1aa0(0,1);
        piVar12 = piRam000000011cd82790;
        func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cd82790 + 10) - 1);
        func_0x00011cd8a980(0,*(uint1 *)((int8)piVar12 + 10) - 1);
        pcVar1[0x6fe] = pcVar1[0x6fe] | 0x20;
      }
      pcRam000000011cd82740[5] = '\x03';
    }
code_r0x00011cd80d44:
    *puRam000000011cd82750 = 0;
    uVar19 = (uint4)(uint1)pcRam000000011cd82740[0x6ff];
    goto code_r0x00011cd80d58;
  }
  if (uVar13 < 3) {
    if (uVar13 == 0) {
      if (pcRam000000011cd82740[0x6fb] < '\0') {
        func_0x00011cdac8e0(6);
        pcVar1[5] = '\x02';
      }
      else {
        cVar14 = func_0x00011d1cccf0();
        if (cVar14 == '\0') {
          cVar14 = func_0x00011d1ad610();
          pcVar1 = pcRam000000011cd82740;
          if ((((cVar14 == '\0') || (*(int4 *)(iRam000000011cd82748 + 0x9ec) == 0)) &&
              (*(char *)(iRam000000011cd82748 + 0xb7c) == '\x01')) &&
             (((uint1)pcRam000000011cd82740[0x6fb] >> 1 & 1) == 0)) {
            func_0x00011cdac8e0(6);
            pcVar1[0x560] = '\x02';
            pcVar1[5] = '\x01';
            *(xunknown4 *)(pcVar1 + 0x57c) = *(xunknown4 *)(pcVar1 + 0x30);
          }
        }
      }
      *pcRam000000011cd82758 = '\0';
      *pcRam000000011cd82760 = '\0';
      *pcRam000000011cd82768 = '\0';
      *pcRam000000011cd82770 = '\0';
      *pcRam000000011cd82778 = '\0';
      *puRam000000011cd82780 = 0;
      *puRam000000011cd82788 = 0;
      *puRam000000011cd82750 = 0;
      pcVar1 = pcRam000000011cd82740;
      pcRam000000011cd82740[0x6f8] = pcRam000000011cd82740[0x6f8] & 0xfe;
      uVar19 = (uint4)(uint1)pcVar1[0x6ff];
      goto code_r0x00011cd80d58;
    }
    if (uVar13 == 1) {
      if (*(char *)(iRam000000011cd82748 + 0xb7c) == '\x01') {
        if ((((uint1)pcRam000000011cd82740[0x6f8] >> 2 & 1) != 0) &&
           (cVar14 = func_0x00011d1ced10(), cVar14 == '\x01')) goto code_r0x00011cd80de8;
        pcRam000000011cd82740[5] = '\x02';
      }
      goto code_r0x00011cd80d44;
    }
  }
  else {
    if (uVar13 == 3) {
      if (*(char *)(iRam000000011cd82748 + 0x2f32) != '\x01') {
        uVar19 = (uint4)(uint1)pcRam000000011cd82740[0x6ff];
        goto code_r0x00011cd80d58;
      }
      iVar5 = *(int2 *)(pcRam000000011cd82740 + 6);
      if (iVar5 == 0) {
        *piRam000000011cd82798 = *(int4 *)(pcRam000000011cd82740 + 0x3c);
code_r0x00011cd8117c:
        *(int2 *)(pcRam000000011cd82740 + 6) = iVar5 + 1;
      }
      else {
        if ((iVar5 != 1) || (4 < *puRam000000011cd82750)) goto code_r0x00011cd8117c;
        iVar23 = *(int4 *)(pcRam000000011cd82740 + 0x3c) - *(int4 *)(pcRam000000011cd82740 + 0x40);
        if (0 < *pcRam000000011cd82740 * iVar23) {
          iVar33 = -iVar23;
          if (-1 < iVar23) {
            iVar33 = iVar23;
          }
          if ((int4)(*(uint2 *)(pcRam000000011cd82740 + 10) / 10) <= iVar33) {
            iVar33 = *(int4 *)(pcRam000000011cd82740 + 0x3c) - *piRam000000011cd82798;
            iVar23 = -iVar33;
            if (-1 < iVar33) {
              iVar23 = iVar33;
            }
            if ((int4)(uint4)(*(uint2 *)(pcRam000000011cd82740 + 10) >> 2) <= iVar23) goto code_r0x00011cd8117c;
          }
        }
        *puRam000000011cd82750 = *puRam000000011cd82750 + 1;
      }
      cVar14 = func_0x00011cd899a0();
      if ((cVar14 != '\0') && ((pcRam000000011cd82740[0x6f8] & 1U) == 0)) {
        func_0x00011cda1aa0(1,0);
      }
      if (((-1 < *(char *)(*(int8 *)(pcRam000000011cd82740 + 0x730) + 1)) &&
          (1 < *(uint2 *)(pcRam000000011cd82740 + 6))) && (*pcRam000000011cd82768 == '\0')) {
        if (pcRam000000011cd82740[0x6ff] < '\0') {
          cVar14 = *pcRam000000011cd82760;
        }
        else {
          cVar14 = *pcRam000000011cd82770;
        }
        if (((cVar14 == '\0') && (*pcRam000000011cd827a0 == '\0')) &&
           ((*(uint1 *)(iRam000000011cd82748 + 0x8d0) & 1) != 0)) {
          cVar14 = func_0x00011cdaf680();
          pcVar1 = pcRam000000011cd82740;
          if (cVar14 == '\0') {
            iVar23 = *(int4 *)((int8)piRam000000011cd82790 + 0x6c);
            iVar33 = *(int4 *)((int8)piRam000000011cd82790 + 0x74);
            iVar9 = *(int4 *)(pcRam000000011cd82740 + 0x38) - *(int4 *)(pcRam000000011cd82740 + 0x3c);
            iVar22 = *(int4 *)(iRam000000011cd827a8 + (uint8)(uint1)pcRam000000011cd82740[0x8e] * 0x3cc + 0x36c);
            if (pcRam000000011cd82740[8] == '\0') {
              xVar32 = 4;
              iVar35 = *(int4 *)(pcRam000000011cd82740 + 0x44);
              iVar26 = iVar9 + *(int4 *)(pcRam000000011cd82740 + 0x580);
              uVar34 = *(int4 *)(pcRam000000011cd82740 + 0x40) - iVar35;
              uVar21 = -uVar34;
              if (-1 < (int4)uVar34) {
                uVar21 = uVar34;
              }
            }
            else if ((pcRam000000011cd82740[8] == '\x01') ||
                    (uVar21 = func_0x00011d272ca0(xRam000000011cd827b0), 0xef < uVar21)) {
              xVar32 = 3;
              iVar35 = *(int4 *)(pcRam000000011cd82740 + 0x40);
              uVar34 = *(int4 *)(pcRam000000011cd82740 + 0x3c) - iVar35;
              uVar21 = -uVar34;
              if (-1 < (int4)uVar34) {
                uVar21 = uVar34;
              }
              iVar26 = (*(int4 *)(pcRam000000011cd82740 + 0x38) - *(int4 *)(pcRam000000011cd82740 + 0x3c)) / 2 +
                       *(int4 *)(pcRam000000011cd82740 + 0x580);
            }
            else {
              xVar32 = 2;
              iVar35 = *(int4 *)(pcVar1 + 0x3c);
              iVar26 = *(int4 *)(pcVar1 + 0x580);
              uVar34 = *(int4 *)(pcVar1 + 0x38) - iVar35;
              uVar21 = -uVar34;
              if (-1 < (int4)uVar34) {
                uVar21 = uVar34;
              }
            }
            pcVar1 = pcRam000000011cd82740;
            if (*(uint2 *)(pcRam000000011cd82740 + 10) >> 1 < uVar21) {
              iVar3 = -iVar9;
              if (-1 < iVar9) {
                iVar3 = iVar9;
              }
              iVar9 = 0;
              if (iVar23 != 0) {
                iVar9 = (((iVar33 + iVar22) - iVar23) * iVar3) / iVar23;
              }
              if (*(int4 *)(iRam000000011cd82748 + 0x9ec) == 0) {
code_r0x00011cd825e0:
                *(xunknown4 *)(pcRam000000011cd82740 + 0x72c) = *(xunknown4 *)(pcRam000000011cd82740 + 0x38);
                xStack_4c = 8;
                xStack_48 = func_0x00011cd76ac0(*piRam000000011cd82790);
                xStack_44 = 8;
                if (*pcVar1 == '\x01') {
                  iStack_3c = iVar35 + iVar9;
                  iStack_38 = *(int4 *)(pcVar1 + 0x38) + iVar9;
                }
                else {
                  iStack_38 = iVar35 - iVar9;
                  iStack_3c = *(int4 *)(pcVar1 + 0x38) - iVar9;
                }
                uStack_40 = (uint4)(*pcVar1 == '\x01');
                xStack_34 = func_0x00011cda53c0(iStack_38 - iStack_3c);
                iVar31 = iRam000000011cd82748;
                xStack_32 = 0;
                xStack_2c = func_0x00011cd76a70(*(xunknown4 *)(iRam000000011cd82748 + 0xcc4),xVar32);
                xStack_28 = func_0x00011cd76a70(*(xunknown4 *)(iVar31 + 0xcc4),1);
                xStack_24 = 1;
                xStack_22 = *(xunknown2 *)(iVar31 + 0x144a);
                xStack_20 = *(xunknown2 *)(pcRam000000011cd82740 + 0x70e);
                xStack_1e = *(xunknown2 *)(pcRam000000011cd82740 + 0x70c);
                uStack_1c = (uint1)pcRam000000011cd82740[0x705] >> 2 & 1;
                func_0x00011cda5510(piRam000000011cd82790,axStack_18);
                *pcRam000000011cd82768 = '\x01';
                *pcRam000000011cd82770 = '\x01';
                F_3408B0(axStack_50);
              }
              else if (*pcRam000000011cd82740 == '\x01') {
                if (iVar26 < iVar9 + *(int4 *)(pcRam000000011cd82740 + 0x38)) goto code_r0x00011cd825e0;
              }
              else if ((*pcRam000000011cd82740 == -1) && (*(int4 *)(pcRam000000011cd82740 + 0x38) - iVar9 < iVar26))
              goto code_r0x00011cd825e0;
            }
          }
        }
      }
      iVar31 = iRam000000011cd827b8;
      uVar13 = *(uint1 *)(iRam000000011cd827b8 + 0x54b8);
      func_0x00011d272ca0(*piRam000000011cd82790 + 0x20);
      cVar14 = func_0x00011cda37c0();
      uVar21 = (uint4)uVar13;
      if (cVar14 == '\0') {
        uVar21 = uVar21 + 1;
      }
      if (((**(uint1 **)(pcRam000000011cd82740 + 0x7a8) >> 3 & 1) == 0) || (1 < (uint1)pcRam000000011cd82740[0xaf])) {
        uVar13 = *(uint1 *)(iRam000000011cd827b8 + 0x54b4);
      }
      else {
        uVar13 = *(uint1 *)(iVar31 + 0x54b5);
      }
      uVar34 = (uint4)uVar13;
      if (((*(uint2 *)(piRam000000011cd82790 + 1) & 0xfff) == 4) &&
         ((*(uint4 *)((int8)piRam000000011cd82790 + 0xdc) & 0xfffffffd) != 0)) {
        uVar34 = (uint4)uVar13 << 1;
        if ((uint1)pcRam000000011cd82740[0xaf] < 2) {
          uVar34 = (uint4)uVar13;
        }
      }
      func_0x00011cda3180();
      func_0x00011cd9d2b0();
      iVar23 = *(int4 *)(pcRam000000011cd82740 + 0x580);
      if (((uint1)pcRam000000011cd82740[8] < 2) || (*(int4 *)(iRam000000011cd82748 + 0x14f8) == 0x102)) {
        iVar33 = iVar23 + (int4)*pcRam000000011cd82740 * (uint4)*(uint2 *)(pcRam000000011cd82740 + 10);
        iVar23 = *(int4 *)(pcRam000000011cd82740 + 0x20);
        if (*(int4 *)(pcRam000000011cd82740 + 0x20) < iVar33) {
          iVar23 = iVar33;
        }
        if (*(int4 *)(pcRam000000011cd82740 + 0x24) < iVar23) {
          iVar23 = *(int4 *)(pcRam000000011cd82740 + 0x24);
        }
      }
      if (((uint1)pcRam000000011cd82740[0x6ff] >> 6 & 1) == 0) {
        uVar19 = (uint4)*puRam000000011cd827c0;
        uVar28 = (uint4)*(uint2 *)(pcRam000000011cd82740 + 6);
        if ((*puRam000000011cd827c0 <= uVar28) && (*(char *)(iRam000000011cd82748 + 0xb7c) == '\x01')) {
          if (*pcRam000000011cd82740 == '\x01') {
            if (iVar23 <= *(int4 *)(pcRam000000011cd82740 + 0x3c)) goto code_r0x00011cd812ec;
          }
          else if ((*pcRam000000011cd82740 == -1) && (*(int4 *)(pcRam000000011cd82740 + 0x3c) <= iVar23)) {
code_r0x00011cd812ec:
            pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] | 0x40;
            goto code_r0x00011cd810e0;
          }
        }
code_r0x00011cd810b8:
        if (((uVar19 != 0xffff) && (uVar19 + 0xf <= uVar28)) && (*(char *)(iRam000000011cd82748 + 0xb7c) == '\x01')) {
          if (*pcRam000000011cd82740 == '\x01') {
            if (*(int4 *)(pcRam000000011cd82740 + 0x580) <= *(int4 *)(pcRam000000011cd82740 + 0x3c))
            goto code_r0x00011cd82160;
          }
          else if ((*pcRam000000011cd82740 == -1) &&
                  (*(int4 *)(pcRam000000011cd82740 + 0x3c) <= *(int4 *)(pcRam000000011cd82740 + 0x580))) {
code_r0x00011cd82160:
            pcRam000000011cd82740[0x700] = pcRam000000011cd82740[0x700] | 4;
          }
        }
      }
      else {
        if (*(char *)(iRam000000011cd82748 + 0xb7c) != '\x01') {
          uVar28 = (uint4)*(uint2 *)(pcRam000000011cd82740 + 6);
          uVar19 = (uint4)*puRam000000011cd827c0;
          goto code_r0x00011cd810b8;
        }
        pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] | 0x10;
      }
code_r0x00011cd810e0:
      uVar19 = func_0x00011cd89bd0();
      iVar33 = *(int4 *)(pcRam000000011cd82740 + 0x3c) - *(int4 *)(pcRam000000011cd82740 + 0x40);
      iVar23 = -iVar33;
      if (-1 < iVar33) {
        iVar23 = iVar33;
      }
      xVar18 = 0;
      if (iVar23 != 0) {
        xVar18 = (xunknown2)((int4)((uVar19 & 0xff) << 8) / iVar23);
      }
      *(xunknown2 *)(pcRam000000011cd82740 + 0x1c) = xVar18;
      func_0x00011cd9e110(6);
      func_0x00011cd9f940(6);
      uVar13 = func_0x00011cda02f0(6);
      if (*(int4 *)(iRam000000011cd827d0 + (int8)(int4)(uint4)*puRam000000011cd827c8 * 0x30c8) == 8) {
        func_0x00011cda3870(8,iRam000000011cd827d0 + (uint8)*puRam000000011cd827c8 * 0x30c8);
        *pcRam000000011cd82768 = '\0';
        *pcRam000000011cd82758 = '\x01';
      }
      pcVar1 = pcRam000000011cd82740;
      uVar17 = pcRam000000011cd82740[0x6ff];
      uVar19 = (uint4)uVar17;
      if (uVar13 == 0) {
        if (-1 < (char)uVar17) goto code_r0x00011cd80d58;
        if (pcRam000000011cd82740[0xa8] == '\0') {
          if (pcRam000000011cd82740[0xaf] != '\0') {
            if (*pcRam000000011cd82740 == -1) {
              iVar23 = func_0x00011d3709c0();
              uVar17 = pcVar1[0x6ff];
              uVar19 = (uint4)uVar17;
              if (((iVar23 != 4) && ((uint1)pcVar1[4] < 2)) && (*pcRam000000011cd82758 != '\0'))
              goto code_r0x00011cd82200;
joined_r0x00011cd825c8:
              if (-1 < (char)uVar17) goto code_r0x00011cd80d58;
            }
            goto code_r0x00011cd81694;
          }
          if ((1 < (uint1)pcRam000000011cd82740[4]) || (*pcRam000000011cd82758 == '\0')) goto code_r0x00011cd81694;
code_r0x00011cd82200:
          if (*pcRam000000011cd82778 == '\0') {
            cVar14 = *pcRam000000011cd82740;
            if ((int4)*(char *)(iRam000000011cd827d8 + 0x14) + (int4)cVar14 != 0) goto joined_r0x00011cd825c8;
            *pcRam000000011cd82778 = '\x01';
            if (-1 < (char)uVar17) goto code_r0x00011cd81568;
            if (cVar14 == 1) {
              uVar13 = 3;
              goto code_r0x00011cd8224c;
            }
            goto code_r0x00011cd81524;
          }
          if ((char)uVar17 < '\0') goto code_r0x00011cd81694;
        }
        else {
code_r0x00011cd81694:
          iVar27 = iRam000000011cd827b8;
          puVar30 = puRam000000011cd82780;
          iVar31 = iRam000000011cd82748;
          pcVar1 = pcRam000000011cd82740;
          if (*(char *)(iRam000000011cd82748 + 0xaa0) != '\x02') {
            iVar33 = *(int4 *)(pcRam000000011cd82740 + 0x30) - *(int4 *)(pcRam000000011cd82740 + 0x3c);
            iVar23 = -iVar33;
            if (-1 < iVar33) {
              iVar23 = iVar33;
            }
            uVar19 = 0;
            if (*(uint2 *)(pcRam000000011cd82740 + 10) != 0) {
              uVar19 = iVar23 / (int4)(uint4)*(uint2 *)(pcRam000000011cd82740 + 10);
            }
            uVar19 = uVar19 & 0xffff;
            if ((uint1)pcRam000000011cd82740[4] < 2) {
              if (uVar19 < uVar21 && *(char *)(iRam000000011cd82748 + 0xaa0) != '\x01') {
                if (*(char *)(iRam000000011cd82748 + 0xb7e) == '\0') {
                  pcRam000000011cd82740[4] = '\x02';
code_r0x00011cd8253c:
                  func_0x00011cd8b880(3);
                  func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd82790 + 10) - 1);
                  pcVar1[0x560] = '\x02';
                  goto code_r0x00011cd822fc;
                }
              }
              else {
                uVar13 = *(uint1 *)(iRam000000011cd827b8 + 0x5824);
                uVar17 = pcRam000000011cd82740[0xaf];
                if ((uVar17 < 3) || ((uint1)pcRam000000011cd82740[8] <= uVar13)) {
                  if (((int4)uVar34 <=
                       (int4)(((uint4)*(uint2 *)(pcRam000000011cd82740 + 6) - (uint4)*puRam000000011cd82780) -
                             (uint4)*puRam000000011cd82788)) &&
                     (((*(uint2 *)(iRam000000011cd827b8 + 0x5844) < uVar19 &&
                       (*(uint4 *)(pcRam000000011cd82740 + 0xc) < *(uint4 *)(pcRam000000011cd82740 + 0x10))) &&
                      (*(char *)(iRam000000011cd82748 + 0xb7e) == '\0')))) {
                    *puRam000000011cd82788 = *(uint2 *)(pcRam000000011cd82740 + 6);
                    *puVar30 = 0;
                    uVar4 = pcVar1[8];
                    if (uVar17 < 3) {
                      if ((uint2)uVar4 < *(uint2 *)(iVar27 + 0x584e)) goto code_r0x00011cd824f8;
                    }
                    else if (uVar4 < uVar13) {
code_r0x00011cd824f8:
                      pcVar1[8] = uVar4 + 1;
                    }
                    func_0x00011cd8b880(6);
                    if ((uint2)(uint1)pcRam000000011cd82740[8] <= *(uint2 *)(iRam000000011cd827b8 + 0x5cf2))
                    goto code_r0x00011cd81734;
code_r0x00011cd81748:
                    pcVar1 = pcRam000000011cd82740;
                    pcRam000000011cd82740[0x560] = '\x02';
                    uVar19 = (uint4)(uint1)pcVar1[0x6ff];
                    goto code_r0x00011cd80d58;
                  }
                }
                else if (*(char *)(iRam000000011cd82748 + 0xb7e) == '\0') {
                  *puRam000000011cd82788 = *(uint2 *)(pcRam000000011cd82740 + 6);
                  pcVar1[8] = uVar13;
                  func_0x00011cd8b880(6);
                  func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd82790 + 10) - 1);
                  pcVar1[0x560] = '\x02';
                  goto code_r0x00011cd822fc;
                }
              }
            }
            else {
              if (pcRam000000011cd82740[4] != 3) {
code_r0x00011cd822fc:
                uVar19 = (uint4)(uint1)pcVar1[0x6ff];
                goto code_r0x00011cd80d58;
              }
              *puRam000000011cd82780 = *puRam000000011cd82780 + 1;
              iVar27 = iRam000000011cd827b8;
              if (*(char *)(iVar31 + 0xb7e) == '\0') {
                if (uVar19 < uVar21) {
                  pcVar1[4] = '\x02';
                  goto code_r0x00011cd8253c;
                }
                if (*(uint1 *)(iRam000000011cd827b8 + 0x54ba) < uVar19) {
                  pcVar1[4] = '\0';
                  if (*(uint2 *)(iVar27 + 0x5cf2) < (uint2)(uint1)pcVar1[8]) {
                    pcVar1[8] = (char)*(uint2 *)(iVar27 + 0x5cf2);
                  }
                  func_0x00011cd8b880(6);
code_r0x00011cd81734:
                  func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cd82790 + 10) - 1);
                  goto code_r0x00011cd81748;
                }
              }
            }
          }
        }
        uVar19 = (uint4)(uint1)pcRam000000011cd82740[0x6ff];
        goto code_r0x00011cd80d58;
      }
      if ((uVar13 & 0xfd) == 1) {
        if ((char)uVar17 < '\0') {
          if (*pcRam000000011cd82740 == '\x01') {
code_r0x00011cd8224c:
            iVar23 = func_0x00011d3709c0();
            if ((((iVar23 != 4) && ((uint1)pcRam000000011cd82740[4] < 2)) && (*pcRam000000011cd82758 != '\0')) &&
               (((*(uint1 *)(iRam000000011cd82748 + 0x8d0) >> 3 & 1) == 0 &&
                ((*(uint2 *)(piRam000000011cd82790 + 1) & 0xbfff) != 1)))) {
              uVar29 = (uint8)*(uint1 *)((int8)piRam000000011cd82790 + 10);
              uVar28 = 0;
              xVar32 = 0xffff;
              uVar25 = (uint8)*(uint4 *)(pcRam000000011cd82740 + 0x38);
              puVar30 = puRam000000011cd827e0;
              for (uVar19 = 0; uVar19 < (uint4)uVar29; uVar19 = uVar19 + 1) {
                if (((uint4)*puVar30 != (uint4)xVar32) && ((int4)uVar25 < *(int4 *)(puVar30 + 2))) {
                  uVar17 = func_0x00011cd80a90(uVar19);
                  if (uVar17 != 0) {
                    uVar28 = (uint4)uVar17;
                  }
                  xVar32 = extraout_x8;
                  uVar25 = extraout_x9;
                  uVar29 = extraout_x10;
                }
                puVar30 = puVar30 + 0x1e6;
              }
              if (uVar28 != 0) {
                uVar19 = (uint4)(uint1)pcRam000000011cd82740[0x6ff];
                if (-1 < pcRam000000011cd82740[0x6ff]) goto code_r0x00011cd80d58;
                goto code_r0x00011cd81694;
              }
            }
            goto code_r0x00011cd82268;
          }
          goto code_r0x00011cd81514;
        }
code_r0x00011cd81278:
        if (uVar13 != 1) {
code_r0x00011cd81280:
          if (uVar13 != 2) {
            if (uVar13 != 3) {
              return 3;
            }
code_r0x00011cd81568:
            uVar13 = *(uint1 *)((int8)piRam000000011cd82790 + 10);
            if (uVar13 != 0) {
              iVar31 = iRam000000011cd827a8 + 0x788;
              xVar20 = *(xunknown4 *)(pcRam000000011cd82740 + 0x6ec);
              pxVar24 = pxRam000000011cd827e8;
              do {
                *(xunknown2 *)(pxVar24 + 1) = 0;
                *(xunknown2 *)((int8)pxVar24 + 6) = 0;
                *(xunknown1 *)(pxVar24 + 2) = 0;
                *pxVar24 = xVar20;
                pxVar24 = pxVar24 + 0xf3;
              } while (pxVar24 != (xunknown4 *)(iVar31 + (uint8)(uVar13 - 1) * 0x3cc));
            }
            pcVar1 = pcRam000000011cd82740;
            pcRam000000011cd82740[0xa8] = pcRam000000011cd82740[0xa8] + '\x01';
            func_0x00011cd9cb70();
            func_0x00011cda6e90(6);
            pcVar1[0x6fe] = pcVar1[0x6fe] & 0xdf;
            pcVar2 = pcRam000000011cd82740;
            if ((pcVar1[0x564] == '\x06') && (((uint1)pcVar1[0x6fb] >> 1 & 1) != 0)) {
              pcVar1[5] = '\a';
              return 3;
            }
            *(xunknown4 *)(pcRam000000011cd82740 + 0x57c) = *(xunknown4 *)(pcRam000000011cd82740 + 0x2c);
            pcVar2[0x560] = '\x01';
            return 3;
          }
          goto code_r0x00011cd81328;
        }
      }
      else {
code_r0x00011cd82268:
        if (-1 < pcRam000000011cd82740[0x6ff]) goto code_r0x00011cd81278;
code_r0x00011cd81514:
        if (uVar13 != 1) {
          if (uVar13 == 3) {
code_r0x00011cd81524:
            if (*(uint2 *)(iRam000000011cd827b8 + 0x5cf2) < (uint2)(uint1)pcRam000000011cd82740[8]) {
              pcRam000000011cd82740[8] = (char)*(uint2 *)(iRam000000011cd827b8 + 0x5cf2);
            }
            if ((*pcRam000000011cd82740 == '\x01') && (((uint1)pcRam000000011cd82740[0x6fa] >> 2 & 1) != 0)) {
              pcRam000000011cd82740[0x6f9] = pcRam000000011cd82740[0x6f9] | 0x40;
            }
            goto code_r0x00011cd81568;
          }
          goto code_r0x00011cd81280;
        }
        if (*(uint2 *)(iRam000000011cd827b8 + 0x5cf2) < (uint2)(uint1)pcRam000000011cd82740[8]) {
          pcRam000000011cd82740[8] = (char)*(uint2 *)(iRam000000011cd827b8 + 0x5cf2);
        }
      }
      iVar31 = iRam000000011cd827f0;
      uVar25 = (uint8)(uint1)pcRam000000011cd82740[0x8a];
      iVar27 = iRam000000011cd827a8 + uVar25 * 0x3cc;
      if ((*(int4 *)(iVar27 + 0x60) == *(int4 *)(iVar27 + 0x78)) ||
         (bStack_64 = false, *(int4 *)(iVar27 + 0x128) == *(int4 *)(iVar27 + 0x140))) {
        if (*(int4 *)(iRam000000011cd827a8 + uVar25 * 0x3cc + 0x18) == 0) {
          bStack_64 = false;
        }
        else {
          if (*(int4 *)(pcRam000000011cd82740 + 0x2c) == *(int4 *)(pcRam000000011cd82740 + 0x24)) {
code_r0x00011cd81328:
            uVar13 = *(uint1 *)((int8)piRam000000011cd82790 + 10);
            if (uVar13 != 0) {
              iVar31 = iRam000000011cd827a8 + 0x788;
              xVar20 = *(xunknown4 *)(pcRam000000011cd82740 + 0x6ec);
              pxVar24 = pxRam000000011cd827e8;
              do {
                *(xunknown2 *)(pxVar24 + 1) = 0;
                *(xunknown2 *)((int8)pxVar24 + 6) = 0;
                *(xunknown1 *)(pxVar24 + 2) = 0;
                *pxVar24 = xVar20;
                pxVar24 = pxVar24 + 0xf3;
              } while ((xunknown4 *)(iVar31 + (uint8)(uVar13 - 1) * 0x3cc) != pxVar24);
            }
            pcVar1 = pcRam000000011cd82740;
            cVar14 = pcRam000000011cd82740[0x6ff];
            pcVar1[0x588] = '\0';
            pcVar1[0x589] = '\0';
            pcVar1[0x58a] = '\0';
            pcVar1[0x58b] = '\0';
            if (cVar14 < '\0') {
              pcVar1[0x6ff] = pcVar1[0x6ff] & 0x7d;
              pcVar1[0x6fe] = pcVar1[0x6fe] & 0x7f;
              *(xunknown4 *)(pcVar1 + 0x94) = *(xunknown4 *)(pcVar1 + 0x554);
              iVar31 = iRam000000011cd82748;
              *(uint1 *)(iRam000000011cd82748 + 0xddc) = *(uint1 *)(iRam000000011cd82748 + 0xddc) | 1;
              if (*(int4 *)(iVar31 + 0xd38) == 1) {
                func_0x00011cda88c0(0);
              }
              func_0x00011cd5cd00();
              return 4;
            }
            if (*(uint4 *)(pcVar1 + 0x5ac) < (uint4)(*(int4 *)(pcVar1 + 0x6ec) - *(int4 *)(pcVar1 + 0x5b4))) {
              pcVar1[0x6ff] = pcVar1[0x6ff] & 0xf3U | 0x82;
            }
            else {
              pcVar1[0x6ff] = pcVar1[0x6ff] & 0xfdU | 0xc;
            }
            pcVar1 = pcRam000000011cd82740;
            pcVar1[0x58e] = '\0';
            pcVar1[0x58f] = '\0';
            cVar14 = func_0x00011cd80b60(0);
            pcVar1[8] = cVar14;
            pcVar1[0xa8] = '\0';
            func_0x00011cd9cb70();
            uVar13 = func_0x00011cd89ab0();
            iVar31 = iRam000000011cd82748;
            *(uint1 *)(iRam000000011cd82748 + 0xddc) =
                 *(uint1 *)(iRam000000011cd82748 + 0xddc) & 0xe0 |
                 *(uint1 *)(iRam000000011cd82748 + 0xddc) & 0xf | (uVar13 & 1) << 4;
            pcVar1[0x6f8] = pcVar1[0x6f8] & 0xbf;
            func_0x00011cda6e90(6);
            if (*(int4 *)(iVar31 + 0x9ec) == 0) {
              *puRam000000011cd827c0 = 0xffff;
              pcVar1[0x6ff] = pcVar1[0x6ff] & 0xdf;
            }
            else {
              func_0x00011cd80cb0();
            }
            pcVar1 = pcRam000000011cd82740;
            pcRam000000011cd82740[0x6fe] = pcRam000000011cd82740[0x6fe] & 0xdf;
            pcVar2 = pcRam000000011cd82740;
            if ((pcVar1[0x564] == '\x06') && (((uint1)pcVar1[0x6fb] >> 1 & 1) != 0)) {
              pcVar1[5] = '\a';
            }
            else {
              *(xunknown4 *)(pcRam000000011cd82740 + 0x57c) = *(xunknown4 *)(pcRam000000011cd82740 + 0x2c);
              pcVar2[0x560] = '\x01';
            }
            func_0x00011cd5cd00();
            return 3;
          }
          bStack_64 = *(int4 *)(pcRam000000011cd82740 + 0x20) == *(int4 *)(pcRam000000011cd82740 + 0x2c);
        }
      }
      *(char *)(iRam000000011cd827f0 + 0xfe2) = pcRam000000011cd82740[0x8a];
      *(xunknown1 *)(iVar31 + 0xfe3) = 0;
      *(xunknown1 *)(iVar31 + 0xfe4) = *(xunknown1 *)(iRam000000011cd827a8 + uVar25 * 0x3cc + 0x10);
      *(xunknown1 *)(iVar31 + 0xfe5) = 0;
      pcVar1 = pcRam000000011cd82740;
      xVar20 = *(xunknown4 *)(pcRam000000011cd82740 + 0x90);
      *(char *)(iVar31 + 0xfe0) = (char)xVar20;
      *(char *)(iVar31 + 0xfe1) = (char)((uint4)xVar20 >> 8);
      xVar18 = func_0x00011d1e6630();
      *(char *)(iVar31 + 0xff0) = (char)xVar18;
      *(char *)(iVar31 + 0xff1) = (char)((uint2)xVar18 >> 8);
      xVar18 = func_0x00011d1e6760();
      *(xunknown2 *)(pcVar1 + 0x708) = xVar18;
      *(uint1 *)(iRam000000011cd82748 + 0xddc) = *(uint1 *)(iRam000000011cd82748 + 0xddc) & 0xfe;
      uVar6 = *(uint2 *)(piRam000000011cd82790 + 1);
      xVar20 = *(xunknown4 *)(pcVar1 + 0x90);
      *(xunknown4 *)(pcVar1 + 0x94) = xVar20;
      if ((uVar6 & 0xbfff) == 1) {
        func_0x00011cda1720();
        xVar20 = *(xunknown4 *)(pcVar1 + 0x94);
      }
      xVar20 = func_0x00011cd9c7c0(xVar20);
      *(xunknown4 *)(pcRam000000011cd82740 + 0x94) = xVar20;
      if (*(int4 *)(iRam000000011cd82748 + 0xd38) == 1) {
        func_0x00011cda88c0(0);
      }
      pcVar11 = pcRam000000011cd82740;
      pcRam000000011cd82740[0x6fa] = pcRam000000011cd82740[0x6fa] | 0x60;
      pcVar11[0x57b] = *pcVar11;
      pcVar1 = pcVar11 + 0x5dc;
      pcVar2 = pcVar11 + 0x609;
      *(xunknown4 *)(pcVar11 + 0xa4) = *(xunknown4 *)(pcVar11 + 0x580);
      xVar32 = xRam000000011cd827f8;
      func_0x00011cd8d610(pcVar1,xRam000000011cd827f8);
      func_0x00011cd8d610(pcVar2,xVar32);
      func_0x00011cd8d610(pcVar11 + 0x636,xVar32);
      func_0x00011ca370a4(pcVar11 + 0x636,pcVar2,0x2d);
      func_0x00011ca370a4(pcVar2,pcVar1,0x2d);
      func_0x00011ca370a4(pcVar1,xVar32,0x2d);
      iVar7 = *(int2 *)(iRam000000011cd827b8 + 0x5cea);
      iVar5 = *(int2 *)(iRam000000011cd827b8 + 0x5cec);
      iVar35 = (int4)-iVar5;
      iVar23 = *(int4 *)(pcVar11 + 0x5ac);
      uVar21 = func_0x00011cd89bd0();
      uVar21 = uVar21 & 0xffff;
      iVar33 = *(int4 *)(pcVar11 + 0x94);
      iVar22 = *(int4 *)(pcVar11 + 0x9c);
      iVar9 = *(int4 *)(pcVar11 + 0x6ec) - *(int4 *)(pcVar11 + 0x59c);
      uVar34 = func_0x00011cd8cac0(*(xunknown2 *)(iRam000000011cd82748 + 0x144a));
      iVar33 = (uVar34 & 0xffff) * (iVar33 - iVar22);
      if (uVar21 == 0) {
        iVar8 = *(int2 *)(pcVar11 + 0x58e);
        iVar22 = *(int4 *)(iRam000000011cd82800 + 0x14);
        iVar26 = iVar33;
        if ((iVar9 != 0) && (iVar26 = 0, iVar9 != 0)) {
          iVar26 = iVar33 / iVar9;
        }
        iVar10 = (int2)iVar26;
        uVar34 = func_0x00011cd8cac0((int8)*(int2 *)(iRam000000011cd82748 + 0x144a));
        iVar22 = (uVar34 & 0xffff) * iVar22;
      }
      else {
        iVar22 = 0;
        if (uVar21 != 0) {
          iVar22 = iVar33 / (int4)uVar21;
        }
        iVar8 = *(int2 *)(pcVar11 + 0x58e);
        iVar33 = *(int4 *)(iRam000000011cd82800 + 0x14);
        iVar26 = iVar22;
        if ((iVar9 != 0) && (iVar26 = 0, iVar9 != 0)) {
          iVar26 = iVar22 / iVar9;
        }
        iVar10 = (int2)iVar26;
        uVar34 = func_0x00011cd8cac0((int8)*(int2 *)(iRam000000011cd82748 + 0x144a));
        iVar22 = 0;
        if (uVar21 != 0) {
          iVar22 = (int4)((uVar34 & 0xffff) * iVar33) / (int4)uVar21;
        }
      }
      pcVar1 = pcRam000000011cd82740;
      iStack_70 = (int4)iVar8;
      iVar8 = (int2)(iVar22 / 1000);
      if (iVar8 < 1) {
        iVar33 = (int4)(int2)(iVar8 - iVar5);
        if (iVar8 == 0) {
          iVar33 = iVar35;
        }
      }
      else {
        iVar7 = iVar7 + iVar8;
        iVar33 = iVar35;
      }
      *(int2 *)(pcRam000000011cd82740 + 0x58e) = iVar10;
      pcVar2 = pcRam000000011cd82740;
      uVar13 = pcVar1[0x6ff];
      if ((uVar13 >> 3 & 1) == 0) {
        if ((((int4)iVar10 <= (int4)iVar7) || (uVar34 = 1, iStack_70 <= -(int4)iVar7)) &&
           (uVar34 = 0, iVar10 < iVar33)) {
          uVar34 = (uint4)(iStack_70 < -iVar33);
        }
      }
      else {
        if (*(int4 *)(pcVar1 + 0x5b0) != -0x800000) {
          iVar22 = *(int4 *)(pcVar1 + 0x94) - *(int4 *)(pcVar1 + 0x5b0);
          iVar33 = -iVar22;
          if (-1 < iVar22) {
            iVar33 = iVar22;
          }
          uVar34 = 0;
          if (iVar33 < (int4)((uVar21 * 0x14) / 10 & 0xffff)) goto code_r0x00011cd81a1c;
        }
        uVar34 = (uVar13 ^ 4) >> 2 & 1;
      }
code_r0x00011cd81a1c:
      if ((char)uVar13 < '\0') {
        if ((iVar23 < *(int4 *)(pcRam000000011cd82740 + 0x6ec) - *(int4 *)(pcRam000000011cd82740 + 0x5b4)) &&
           ((uVar13 & 8) != 0)) goto code_r0x00011cd81d68;
        pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] & 0x7f;
code_r0x00011cd81d78:
        pcVar1 = pcRam000000011cd82740;
        uVar25 = (uint8)(uint1)pcRam000000011cd82740[0x8a];
        iVar33 = *(int4 *)(iRam000000011cd827a8 + uVar25 * 0x3cc + 0x18);
        pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] & 0xf7;
        iVar23 = *(int4 *)(pcVar1 + 0x94);
        xVar20 = *(xunknown4 *)(pcVar1 + 0x598);
        *(int4 *)(pcVar1 + 0x580) = iVar23;
        *(int4 *)(pcVar1 + 0x588) = iVar33;
        *(xunknown4 *)(pcVar1 + 0x59c) = xVar20;
        pcVar2 = pcRam000000011cd82740;
        if ((iVar33 == 0) || (1 < (uint1)pcVar1[8])) {
          *(int4 *)(pcRam000000011cd82740 + 0x5b0) = iVar23;
          *(xunknown4 *)(pcVar2 + 0x5b4) = xVar20;
        }
      }
      else {
        if ((uVar13 & 8) != 0 &&
            iVar23 < *(int4 *)(pcRam000000011cd82740 + 0x6ec) - *(int4 *)(pcRam000000011cd82740 + 0x5b4)) {
code_r0x00011cd81d68:
          pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] | 0x80;
          goto code_r0x00011cd81d78;
        }
        pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] & 0x7f;
        if (uVar34 == 0) goto code_r0x00011cd81d78;
        cVar14 = -1;
        if (*(int4 *)(pcVar2 + 0xa4) < *(int4 *)(pcVar2 + 0x94)) {
          cVar14 = '\x01';
        }
        pcVar2[3] = cVar14;
        func_0x00011cd5cd00();
        pcVar2[0x6ff] = pcVar2[0x6ff] | 8;
        iVar23 = *(int4 *)(pcVar2 + 0x5b0);
        if (iVar23 == -0x800000) {
          iVar23 = *(int4 *)(pcVar2 + 0x9c);
        }
        uVar25 = (uint8)(uint1)pcVar2[0x8a];
        xVar20 = *(xunknown4 *)(pcVar2 + 0x598);
        *(int4 *)(pcVar2 + 0x580) = iVar23;
      }
      pcVar1 = pcRam000000011cd82740;
      pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] & 0xfb;
      pcVar1[0x8c] = (char)uVar25;
      iVar31 = iRam000000011cd827a8;
      uVar13 = *(uint1 *)((int8)piRam000000011cd82790 + 10);
      if (uVar13 != 0) {
        uVar21 = 0;
        iVar27 = 0;
        do {
          iVar27 = iVar31 + iVar27 * 0x3cc;
          uVar21 = (uint4)(int2)((int2)uVar21 + 1);
          *(xunknown4 *)(iVar27 + 0xc) = *(xunknown4 *)(iVar27 + 8);
          iVar27 = (int8)(int4)uVar21;
        } while (uVar13 != uVar21 && (int4)uVar21 <= (int4)(uint4)uVar13);
      }
      iVar31 = iRam000000011cd827a8;
      pcVar1 = pcRam000000011cd82740;
      func_0x00011cd5be90(iVar23,xVar20,*pcRam000000011cd82740,
                          *(xunknown4 *)(iRam000000011cd827a8 + uVar25 * 0x3cc + 0x18));
      func_0x00011cda7010();
      iVar27 = iRam000000011cd82808;
      xVar15 = func_0x00011cd5d180(*(xunknown1 *)(iRam000000011cd82808 + 3),1);
      *(xunknown1 *)(iVar27 + 3) = xVar15;
      uVar13 = func_0x00011cda7060(0,pcVar1[0x8a],1,iRam000000011cd827d8);
      *(uint1 *)(iRam000000011cd82748 + 0x2ea8) =
           *(uint1 *)(iRam000000011cd82748 + 0x2ea8) & 0x80 |
           *(uint1 *)(iRam000000011cd82748 + 0x2ea8) & 0x3f | (uVar13 & 1) << 6;
      xStack_58 = *pxRam000000011cd82810;
      uVar13 = axStack_50[(uint8)(uint1)pcVar1[8] - 8];
      uVar21 = func_0x00011cd89bd0();
      pcVar2 = pcRam000000011cd82740;
      uVar21 = ((uVar21 & 0xffff) * (uint4)uVar13) / 10;
      if (uVar21 == 0) {
        uVar21 = 1;
      }
      cVar14 = *pcRam000000011cd82758;
      iVar33 = *(int4 *)(pcVar1 + 0x90);
      iVar22 = iVar33 - *(int4 *)(pcVar1 + 0x9c);
      iVar23 = -iVar22;
      if (-1 < iVar22) {
        iVar23 = iVar22;
      }
      if (((int4)uVar21 < iVar23) || (*(int4 *)(iVar31 + (uint8)(uint1)pcVar1[0x8a] * 0x3cc + 0x18) != 0)) {
        pcRam000000011cd82740[0x6fe] = pcRam000000011cd82740[0x6fe] & 0x7f;
        *(int4 *)(pcVar2 + 0x9c) = iVar33;
        pcVar1 = pcRam000000011cd82740;
        if ((cVar14 != '\0') && (cVar14 = '\0', (*(uint2 *)(piRam000000011cd82790 + 1) & 0xbfff) != 1))
        goto code_r0x00011cd81d1c;
        pcRam000000011cd82740[0x6fa] = pcRam000000011cd82740[0x6fa] & 0xfc;
        pcVar1[0x6fb] = pcVar1[0x6fb] & 0x7f;
        xVar15 = 0;
code_r0x00011cd81c10:
        pcVar1 = pcRam000000011cd82740;
        pcRam000000011cd82740[0xa8] = bStack_64;
        pcVar1[0x6ff] = pcVar1[0x6ff] & 0xfd;
        cVar14 = func_0x00011cd80b60(xVar15);
        pcVar1[8] = cVar14;
        func_0x00011cd9cb70();
        uVar13 = func_0x00011cd89ab0();
        iVar31 = iRam000000011cd82748;
        *(uint1 *)(iRam000000011cd82748 + 0xddc) =
             *(uint1 *)(iRam000000011cd82748 + 0xddc) & 0xe0 |
             *(uint1 *)(iRam000000011cd82748 + 0xddc) & 0xf | (uVar13 & 1) << 4;
        pcVar1[0x6f8] = pcVar1[0x6f8] & 0xbf;
        func_0x00011cda6e90(6);
        pcVar1[0xa8] = '\0';
        if (*(int4 *)(iVar31 + 0x9ec) == 0) {
          *puRam000000011cd827c0 = 0xffff;
          pcVar1[0x6ff] = pcVar1[0x6ff] & 0xdf;
        }
        else {
          func_0x00011cd80cb0();
        }
        pcVar1 = pcRam000000011cd82740;
        pcRam000000011cd82740[0x6fe] = pcRam000000011cd82740[0x6fe] & 0xdf;
        pcVar2 = pcRam000000011cd82740;
        if ((pcVar1[0x564] == '\x06') && (((uint1)pcVar1[0x6fb] >> 1 & 1) != 0)) {
          pcVar1[5] = '\a';
          xVar32 = 3;
        }
        else {
          xVar32 = 3;
          *(xunknown4 *)(pcRam000000011cd82740 + 0x57c) = *(xunknown4 *)(pcRam000000011cd82740 + 0x2c);
          pcVar2[0x560] = '\x01';
        }
      }
      else {
        pcVar1[0x6fe] = pcVar1[0x6fe] & 0x7f;
        *(int4 *)(pcVar1 + 0x9c) = iVar33;
        pcVar1 = pcRam000000011cd82740;
        if ((cVar14 == '\0') || ((*(uint2 *)(piRam000000011cd82790 + 1) & 0xbfff) == 1)) {
          pcRam000000011cd82740[0x6fa] = pcRam000000011cd82740[0x6fa] & 0xfc;
          pcVar1[0x6fb] = pcVar1[0x6fb] & 0x7f;
        }
        else {
code_r0x00011cd81d1c:
          if (((pcRam000000011cd82740[0x6ff] & 1U) == 0) && (iVar23 = func_0x00011d3709c0(), iVar23 != 4)) {
            func_0x00011cd89bd0();
            uVar25 = 10;
            if (*(char *)((int8)piRam000000011cd82790 + 10) != '\0') {
              uVar29 = 0;
              iVar31 = 0x3cc;
              do {
                iVar23 = (int4)uVar29;
                cVar16 = func_0x00011cd80a90(uVar29,uVar25);
                if (((cVar16 == '\0') ||
                    (uVar25 = iRam000000011cd827a8 + iVar23 * iVar31, *(uint2 *)(uVar25 + 0x3a0) == extraout_w12)) ||
                   (*(int4 *)(uVar25 + 0x3a4) - extraout_w13 <= extraout_w10)) {
                  iVar27 = iRam000000011cd827a8 + iVar23 * iVar31;
                  uVar6 = *(int2 *)(iVar27 + 0x3c2) + 1;
                  uVar25 = (uint8)(uint4)uVar6;
                  *(uint2 *)(iVar27 + 0x3c2) = uVar6;
                  uVar21 = extraout_w14;
                  iVar23 = extraout_w15;
                  if (1 < uVar6) {
                    *(xunknown2 *)(iVar27 + 0x3c0) = 0;
                    *(xunknown1 *)(iVar27 + 0x3c4) = 0;
                    *(int4 *)(iVar27 + 0x3bc) = extraout_w9;
                  }
                }
                else {
                  uVar6 = *(int2 *)(uVar25 + 0x3c0) + 1;
                  *(uint2 *)(uVar25 + 0x3c0) = uVar6;
                  *(xunknown2 *)(uVar25 + 0x3c2) = 0;
                  uVar34 = (uint4)(extraout_w11 < extraout_w9 - *(int4 *)(uVar25 + 0x3bc) && 2 < uVar6);
                  uVar21 = extraout_w14;
                  iVar23 = extraout_w15;
                  if (uVar34 != 0) {
                    *(xunknown2 *)(uVar25 + 0x3c0) = 0;
                    *(xunknown1 *)(uVar25 + 0x3c4) = extraout_w18;
                    *(int4 *)(uVar25 + 0x3bc) = extraout_w9;
                    uVar21 = uVar34;
                    iVar23 = *(int4 *)(uVar25 + 0x3a4);
                  }
                }
                pcVar1 = pcRam000000011cd82740;
                uVar34 = (uint4)(int2)((int2)uVar29 + 1);
                uVar29 = (uint8)uVar34;
              } while ((int4)uVar34 < extraout_w8);
              if (uVar21 != 0) {
                pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] | 0x80;
                pcVar1[0x6fe] = pcVar1[0x6fe] | 0x80;
                iVar31 = iRam000000011cd827d8;
                uVar13 = pcVar1[0x705];
                *(int4 *)(iRam000000011cd827d8 + 0x10) = iVar23;
                pcVar1[0x705] = uVar13 | 3;
                *(xunknown1 *)(iVar31 + 0x14) = 1;
                iVar31 = iRam000000011cd827f0;
                iVar23 = *(uint2 *)(iRam000000011cd827f0 + 0x10d0) + 1;
                *(char *)(iRam000000011cd827f0 + 0x10d0) = (char)iVar23;
                *(char *)(iVar31 + 0x10d1) = (char)((uint4)iVar23 >> 8);
              }
            }
          }
          pcVar1 = pcRam000000011cd82740;
          pcRam000000011cd82740[0x6fa] = pcRam000000011cd82740[0x6fa] & 0xfc;
          pcVar1[0x6fb] = pcVar1[0x6fb] & 0x7f;
          if (cVar14 == '\0') {
            xVar15 = 0;
            goto code_r0x00011cd81c10;
          }
        }
        if ((((*(char *)(iRam000000011cd82748 + 0xd68) != '\x06') || (cVar14 = func_0x00011cd5ba40(), cVar14 != '\0'))
            || ((cVar14 = func_0x00011cd5bc10(), cVar14 != '\0' ||
                ((*(char *)(iRam000000011cd82800 + 0x33) == '\x01' ||
                 (*(char *)(iRam000000011cd82800 + 0x34) == '\x01')))))) ||
           (*(char *)(iRam000000011cd82800 + 0x35) == '\x01')) {
          xVar15 = 1;
          if (((uint1)pcRam000000011cd82740[0x6ff] >> 1 & 1) == 0) goto code_r0x00011cd81c10;
          pcRam000000011cd82740[0x6ff] = pcRam000000011cd82740[0x6ff] & 0xfd;
        }
        func_0x00011cd5cd00();
        xVar32 = 4;
      }
      cVar14 = func_0x00011cdaf430();
      if ((cVar14 == '\0') || (cVar14 = func_0x00011cdc0020(4), cVar14 == '\0')) {
        return xVar32;
      }
      func_0x00011cdc0130(0);
      pcRam000000011cd82740[0x706] = pcRam000000011cd82740[0x706] & 0xdd;
      return xVar32;
    }
    if (uVar13 == 7) {
      uVar19 = (uint4)(uint1)pcRam000000011cd82740[0x6ff];
      if ((*(char *)(iRam000000011cd82748 + 0xb7c) == '\x01') && (((uint1)pcRam000000011cd82740[0x6fb] >> 1 & 1) == 0)
         ) {
        pcRam000000011cd82740[0x560] = '\x01';
        pcVar1[5] = '\0';
        *puRam000000011cd82750 = 0;
        *(xunknown4 *)(pcVar1 + 0x57c) = *(xunknown4 *)(pcVar1 + 0x2c);
      }
      goto code_r0x00011cd80d58;
    }
  }
  uVar19 = (uint4)(uint1)pcRam000000011cd82740[0x6ff];
code_r0x00011cd80d58:
  if ((uVar19 >> 6 & 1) != 0) {
    pcRam000000011cd82740[0x560] = '\x06';
  }
  return 3;
}
