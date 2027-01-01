
void F_7F1B60(int4 *param_1,uint4 *param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  int8 iVar11;
  float8 fVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  int4 iVar16;
  int8 iVar17;
  int8 iVar18;
  int8 iVar19;
  uint4 uVar20;
  uint4 uVar21;
  xunknown8 xVar22;
  uint4 uVar23;
  int8 iVar24;
  uint4 uVar25;
  uint4 uVar26;
  uint4 uVar27;
  uint4 uVar28;
  float8 fVar29;
  char acStack_106d [4];
  char cStack_1069;
  xunknown1 axStack_1068 [12];
  xunknown1 axStack_105c [4];
  uint2 uStack_1058;
  uint2 uStack_1056;
  uint2 uStack_1052;
  uint2 uStack_1050;
  xunknown1 axStack_104e [4];
  uint2 uStack_104a;
  uint2 uStack_1048;
  uint4 auStack_1040 [16];
  float8 afStack_1000 [64];
  float8 afStack_e00 [192];
  float8 afStack_800 [64];
  float8 afStack_600 [192];
  
  xVar22 = *(xunknown8 *)(*(int8 *)(param_1 + 4) + 8);
  func_0x00011ca3625c(afStack_1000,0,0x800);
  func_0x00011ca3625c(afStack_800,0,0x800);
  *(xunknown1 *)(param_2 + 0x24) = 0;
  func_0x00011d3ae2c0(xVar22,acStack_106d);
  if ((cStack_1069 != '\0') && (2 < *param_1 - 0xbU && *param_1 != 0x11)) {
    func_0x00011d3ae300(xVar22,axStack_105c,axStack_104e);
    if ((uStack_1058 == 0) || (((uStack_1056 == 0 || (uStack_104a == 0)) || (uStack_1048 == 0)))) {
      func_0x00011d3c1440(0,xRam000000011d2282f0,0xaf);
    }
    else if (uStack_1058 == uStack_104a && uStack_1056 == uStack_1048) {
      uVar13 = func_0x00011cdb1d40();
      uVar14 = func_0x00011cdb1d70();
      *param_2 = (uint4)(*piRam000000011d2282f8 == 0);
      if (acStack_106d[0] == '\0') {
        uVar20 = 0;
        if (uStack_1056 != 0) {
          uVar20 = 4000 / uStack_1056;
        }
        uVar21 = (uint4)uStack_1058 + uVar13 * uStack_1058;
        uVar25 = 0;
        if (uVar21 != 0) {
          uVar25 = 6000 / uVar21;
        }
        uVar27 = (uint4)uStack_1058 + uVar14 * uStack_1058;
        uVar23 = 0;
        if (uVar27 != 0) {
          uVar23 = 6000 / uVar27;
        }
        uVar1 = *(uint4 *)(*(int8 *)(param_1 + 2) + 8);
        uVar6 = 0;
        if (uVar21 != 0) {
          uVar6 = uVar1 / uVar21;
        }
        uVar21 = 0;
        if (uVar27 != 0) {
          uVar21 = uVar1 / uVar27;
        }
        uVar27 = 0;
        if (uStack_1056 != 0) {
          uVar27 = *(uint4 *)(*(int8 *)(param_1 + 2) + 0xc) / (uint4)uStack_1056;
        }
      }
      else {
        uVar20 = (uint4)uStack_1058 + uVar13 * uStack_1058;
        uVar25 = 0;
        if (uVar20 != 0) {
          uVar25 = uStack_1052 / uVar20;
        }
        uVar20 = (uint4)uStack_1058 + uVar14 * uStack_1058;
        uVar23 = 0;
        if (uVar20 != 0) {
          uVar23 = uStack_1052 / uVar20;
        }
        uVar20 = 0;
        if (uStack_1056 != 0) {
          uVar20 = (uint4)uStack_1050 / (uint4)uStack_1056;
        }
        uVar27 = uVar20;
        uVar21 = uVar23;
        uVar6 = uVar25;
      }
      uVar1 = uVar6 + 7 >> 3;
      if (((uVar1 - 2 < 0xfe) && (uVar2 = uVar21 + 7 >> 3, uVar2 - 2 < 0xfe)) &&
         (uVar10 = uVar27 + 1 >> 1, uVar10 - 2 < 0xfe)) {
        uVar15 = func_0x00011d1c6db0();
        iVar16 = func_0x00011d1c6dc0();
        uVar3 = uVar20 - 1;
        uVar4 = uVar25 - 1;
        uVar5 = uVar23 - 1;
        uVar20 = (uVar3 >> 1) + (uVar20 - uVar27 >> 1) * (iVar16 + -1);
        uVar27 = uVar15 - 1;
        iVar17 = 0;
        do {
          iVar24 = 0;
          uVar7 = 0;
          if (uVar3 != 0) {
            uVar7 = uVar20 / uVar3;
          }
          uVar26 = (uVar4 >> 1) + (uVar25 - uVar6 >> 1) * uVar27;
          uVar28 = (uVar5 >> 1) + (uVar23 - uVar21 >> 1) * uVar27;
          do {
            uVar8 = 0;
            if (uVar4 != 0) {
              uVar8 = uVar26 / uVar4;
            }
            uVar9 = 0;
            if (uVar5 != 0) {
              uVar9 = uVar28 / uVar5;
            }
            auStack_1040[iVar24] = uVar9;
            if (uVar15 <= uVar8) {
              uVar8 = uVar27;
            }
            if (uVar15 <= uVar9) {
              auStack_1040[iVar24] = uVar27;
            }
            iVar18 = iVar17 + iVar24 * 0x10;
            func_0x00011d1c6420(0,uVar8,uVar7,axStack_1068,afStack_1000 + iVar18);
            func_0x00011d1c6420(0,auStack_1040[iVar24],uVar7,axStack_1068,afStack_800 + iVar18);
            iVar24 = iVar24 + 1;
            uVar26 = uVar26 + uVar1 * uVar27;
            uVar28 = uVar28 + uVar2 * uVar27;
          } while (iVar24 != 10);
          iVar17 = iVar17 + 1;
          uVar20 = uVar20 + uVar10 * (iVar16 + -1);
        } while (iVar17 != 3);
        iVar17 = 0x200;
        uVar21 = (uint4)(2 < uVar13);
        uVar20 = (uint4)(2 < uVar14);
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[5] = 0;
        param_2[6] = 0;
        param_2[9] = uVar1;
        param_2[10] = uVar10;
        param_2[0xd] = uVar2;
        param_2[0xe] = uVar10;
        param_2[0x11] = 8;
        param_2[0x15] = 8;
        param_2[0x22] = 0x40003fff;
        fVar12 = fRam000000011d228310;
        param_2[0x12] = 2;
        param_2[0x16] = 2;
        do {
          iVar24 = iVar17 * 4 + -0x800;
          iVar18 = iVar17 + -0x200;
          uVar25 = 0;
          do {
            if (afStack_e00[1] < afStack_1000[1]) {
              if (uVar21 + 4 < uVar25) {
                fVar29 = *(float8 *)((int8)afStack_1000 + iVar18);
                if (fVar29 < 16.0) goto code_r0x00011d227f98;
code_r0x00011d228054:
                *(xunknown2 *)(iVar24 + iRam000000011d228300) = 0xffff;
              }
              else {
                fVar29 = *(float8 *)((int8)afStack_1000 + iVar17);
                if (16.0 <= fVar29) goto code_r0x00011d228054;
code_r0x00011d227f98:
                *(int2 *)(iVar24 + iRam000000011d228300) = (int2)(int4)(fVar12 * fVar29 + 0.5);
              }
              if (uVar20 + 4 < uVar25) {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar18);
                goto joined_r0x00011d227fc4;
              }
              fVar29 = *(float8 *)((int8)afStack_800 + iVar17);
              iVar19 = iRam000000011d228300 + iVar24;
              if (fVar29 < 16.0) goto code_r0x00011d227fc8;
              *(xunknown2 *)(iVar19 + 0x400) = 0xffff;
            }
            else {
              if (uVar25 < 4 - uVar21) {
                fVar29 = 1.0 / *(float8 *)((int8)afStack_1000 + iVar18);
                if (fVar29 < 16.0) goto code_r0x00011d22800c;
code_r0x00011d228094:
                *(xunknown2 *)(iVar24 + iRam000000011d228300) = 0xffff;
              }
              else {
                fVar29 = 1.0 / *(float8 *)((int8)afStack_1000 + iVar17);
                if (16.0 <= fVar29) goto code_r0x00011d228094;
code_r0x00011d22800c:
                *(int2 *)(iVar24 + iRam000000011d228300) = (int2)(int4)(fVar12 * fVar29 + 0.5);
              }
              if (uVar25 < 4 - uVar20) {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar18);
              }
              else {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar17);
              }
              fVar29 = 1.0 / fVar29;
joined_r0x00011d227fc4:
              iVar19 = iRam000000011d228300 + iVar24;
              if (fVar29 < 16.0) {
code_r0x00011d227fc8:
                *(int2 *)(iVar19 + 0x400) = (int2)(int4)(fVar12 * fVar29 + 0.5);
              }
              else {
                *(xunknown2 *)(iVar19 + 0x400) = 0xffff;
              }
            }
            iVar19 = iRam000000011d228300;
            uVar25 = uVar25 + 1;
            iVar24 = iVar24 + 2;
            iVar18 = iVar18 + 0x80;
          } while (uVar25 != 10);
          iVar17 = iVar17 + 8;
        } while (iVar17 != 0x218);
        iVar17 = 0x200;
        uVar20 = (uint4)(2 < uVar13);
        uVar13 = (uint4)(2 < uVar14);
        param_2[3] = 0;
        param_2[4] = 0;
        param_2[7] = 0;
        param_2[8] = 0;
        param_2[0xb] = uVar1;
        param_2[0xc] = uVar10;
        param_2[0xf] = uVar2;
        param_2[0x10] = uVar10;
        param_2[0x13] = 8;
        param_2[0x17] = 8;
        *(int8 *)(param_2 + 0x1a) = iVar19;
        *(int8 *)(param_2 + 0x1e) = iVar19 + 0x400;
        param_2[0x14] = 2;
        param_2[0x18] = 2;
        fVar12 = fRam000000011d228310;
        do {
          iVar24 = iVar17 * 4 + -0x800;
          iVar18 = iVar17 + -0x200;
          uVar14 = 0;
          do {
            if (afStack_e00[1] < afStack_1000[1]) {
              if (uVar14 < 4 - uVar20) {
                fVar29 = *(float8 *)((int8)afStack_1000 + iVar18);
                if (fVar29 < 16.0) goto code_r0x00011d228144;
code_r0x00011d228208:
                *(xunknown2 *)(iRam000000011d228300 + iVar24 + 0x200) = 0xffff;
              }
              else {
                fVar29 = *(float8 *)((int8)afStack_1000 + iVar17);
                if (16.0 <= fVar29) goto code_r0x00011d228208;
code_r0x00011d228144:
                *(int2 *)(iRam000000011d228300 + iVar24 + 0x200) = (int2)(int4)(fVar12 * fVar29 + 0.5);
              }
              if (uVar14 < 4 - uVar13) {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar18);
                iVar19 = iRam000000011d228300 + iVar24;
                if (16.0 <= fVar29) goto code_r0x00011d2281ec;
              }
              else {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar17);
                iVar19 = iRam000000011d228300 + iVar24;
                if (16.0 <= fVar29) {
                  *(xunknown2 *)(iVar19 + 0x600) = 0xffff;
                  goto code_r0x00011d22817c;
                }
              }
code_r0x00011d228170:
              *(int2 *)(iVar19 + 0x600) = (int2)(int4)(fVar12 * fVar29 + 0.5);
            }
            else {
              if (uVar20 + 4 < uVar14) {
                fVar29 = *(float8 *)((int8)afStack_1000 + iVar18);
              }
              else {
                fVar29 = *(float8 *)((int8)afStack_1000 + iVar17);
              }
              if (16.0 <= 1.0 / fVar29) {
                *(xunknown2 *)(iRam000000011d228300 + iVar24 + 0x200) = 0xffff;
              }
              else {
                *(int2 *)(iRam000000011d228300 + iVar24 + 0x200) = (int2)(int4)(fVar12 * (1.0 / fVar29) + 0.5);
              }
              if (uVar13 + 4 < uVar14) {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar18);
              }
              else {
                fVar29 = *(float8 *)((int8)afStack_800 + iVar17);
              }
              fVar29 = 1.0 / fVar29;
              iVar19 = iRam000000011d228300 + iVar24;
              if (fVar29 < 16.0) goto code_r0x00011d228170;
code_r0x00011d2281ec:
              *(xunknown2 *)(iVar19 + 0x600) = 0xffff;
            }
code_r0x00011d22817c:
            iVar11 = iRam000000011d228308;
            iVar19 = iRam000000011d228300;
            uVar14 = uVar14 + 1;
            iVar24 = iVar24 + 2;
            iVar18 = iVar18 + 0x80;
          } while (uVar14 != 10);
          iVar17 = iVar17 + 8;
        } while (iVar17 != 0x218);
        *(int8 *)(param_2 + 0x1c) = iRam000000011d228300 + 0x200;
        *(int8 *)(param_2 + 0x20) = iVar19 + 0x600;
        iVar17 = 0;
        do {
          if (*(int2 *)(iVar17 + iVar11) != *(int2 *)(iVar17 + iVar19)) {
            *(xunknown1 *)(param_2 + 0x24) = 1;
            break;
          }
          iVar17 = iVar17 + 2;
        } while (iVar17 != 10);
        iVar17 = 0x20;
        do {
          if (*(int2 *)(iVar17 + iRam000000011d228308) != *(int2 *)(iVar17 + iRam000000011d228300)) {
            *(xunknown1 *)(param_2 + 0x24) = 1;
            break;
          }
          iVar17 = iVar17 + 2;
        } while (iVar17 != 0x2a);
        func_0x00011ca370a4(iRam000000011d228308,iRam000000011d228300,0x200);
      }
      else {
        func_0x00011d3c1440(0,xRam000000011d2282f0,0x10a);
      }
    }
    else {
      func_0x00011d3c1440(0,xRam000000011d2282f0,0xb7);
    }
  }
  return;
}
