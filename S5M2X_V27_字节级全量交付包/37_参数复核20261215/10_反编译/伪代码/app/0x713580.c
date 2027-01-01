
void F_713580(int8 param_1)

{
  int4 iVar1;
  xunknown4 *pxVar2;
  int8 iVar3;
  int4 iVar4;
  uint1 uVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint1 uVar8;
  xunknown2 xVar9;
  xunknown8 *pxVar10;
  uint4 *puVar11;
  int4 iVar12;
  uint4 uVar13;
  uint4 uVar14;
  int4 iVar15;
  uint4 uVar16;
  int8 iVar17;
  uint8 *puVar18;
  int8 iVar19;
  uint8 *puVar20;
  uint8 *puVar21;
  xunknown8 xVar22;
  uint4 uVar23;
  uint8 *puVar24;
  uint8 uVar25;
  uint4 uVar26;
  xunknown8 *pxVar27;
  uint8 uVar28;
  xunknown2 xStack_38;
  uint8 *puStack_28;
  xunknown2 xStack_20;
  xunknown2 xStack_1c;
  uint8 uStack_10;
  int8 iStack_8;
  
  iVar17 = *(int8 *)(param_1 + 0x10);
  pxVar2 = *(xunknown4 **)(iVar17 + 8);
  iVar3 = *(int8 *)(iVar17 + 0x10);
  pxVar27 = *(xunknown8 **)(iVar17 + 0x18);
  xVar22 = 0x8f;
  iStack_8 = iVar3;
  if (*(int8 *)(pxVar2 + 100) != 0) {
    if ((uint4)pxVar2[0x66] < 0x49b50) {
      func_0x00011d3c1460(0,0x49950 - (uint8)(uint4)pxVar2[0x66],xRam000000011d14a598,0x99);
      uStack_10 = uRam000000011d14a5a8;
      goto code_r0x00011d149790;
    }
    puVar18 = (uint8 *)func_0x00011d1fea20(*(int8 *)(pxVar2 + 100) + 0x1ffU & 0xfffffffffffffe00,1);
    if (pxVar2[0x62] != 1) {
      iVar17 = func_0x00011d1feb10(*(xunknown8 *)(pxVar2 + 4),1);
      iVar19 = func_0x00011d1feb10(*(xunknown8 *)(pxVar2 + 0xc),1);
      uVar16 = 2;
      if ((pxVar2[0x62] != 2) && (uVar16 = 4, pxVar2[0x62] != 4)) {
        func_0x00011d3c1440(0,xRam000000011d14a598,0x48d);
        uVar16 = 1;
      }
      iVar12 = pxVar2[8];
      if (uVar16 * iVar12 != 0) {
        uVar23 = 0;
        uVar26 = pxVar2[7];
        do {
          if (uVar26 != 0) {
            uVar14 = 0;
            if (uVar16 != 0) {
              uVar14 = uVar23 / uVar16;
            }
            uVar13 = 0;
            do {
              if (uVar23 != uVar14 * uVar16) {
                uVar26 = 0;
                if (uVar16 != 0) {
                  uVar26 = (uint4)pxVar2[6] / uVar16;
                }
                uVar26 = uVar13 + uVar26 * uVar23;
                *(xunknown1 *)(iVar17 + (uint8)uVar26) = 0x80;
                *(xunknown1 *)(iVar19 + (uint8)uVar26) = 0x80;
                uVar26 = pxVar2[7];
              }
              uVar13 = uVar13 + 1;
            } while (uVar13 < uVar26);
            iVar12 = pxVar2[8];
          }
          uVar23 = uVar23 + 1;
        } while (uVar23 < uVar16 * iVar12);
      }
    }
    xVar22 = xRam000000011d14a5c0;
    pxVar10 = pxRam000000011d14a5b0;
    pxRam000000011d14a5b0[1] = xRam000000011d14a5c8;
    *pxVar10 = xVar22;
    func_0x00011daf9b50();
    *pxRam000000011d14a5d0 = 0;
    func_0x00011daf9c30();
    uVar16 = 2;
    if ((pxVar2[0x62] != 2) && (uVar16 = 4, pxVar2[0x62] != 4)) {
      uVar16 = 1;
    }
    if (pxVar2[0x69] == 0) {
      *(xunknown4 *)pxRam000000011d14a5d8 = 0;
    }
    else {
      if (pxVar2[0x69] != 1) {
        xVar22 = 0xdf;
        goto code_r0x00011d149778;
      }
      *(xunknown4 *)pxRam000000011d14a5d8 = 1;
    }
    pxVar10 = pxRam000000011d14a5d8;
    *(xunknown4 *)((int8)pxRam000000011d14a5d8 + 4) = 1;
    *(xunknown4 *)((int8)pxVar10 + 0xc) = 0;
    *(xunknown4 *)(pxVar10 + 2) = 0;
    *(xunknown4 *)((int8)pxVar10 + 0x14) = 1;
    *(xunknown4 *)((int8)pxVar10 + 0x1c) = 0;
    *(xunknown4 *)(pxVar10 + 4) = 0;
    *(xunknown4 *)((int8)pxVar10 + 0x24) = 0;
    *(xunknown4 *)(pxVar10 + 5) = 0;
    *(uint4 *)(pxVar10 + 1) = (uint4)*(uint1 *)((int8)pxVar2 + 0x10a);
    *(uint4 *)(pxVar10 + 3) = (uint4)*(uint1 *)((int8)pxVar2 + 0x10b);
    func_0x00011dafa190();
    xVar22 = 0x117;
    if ((uint4)pxVar2[0x5b] < 9) {
      uVar23 = pxVar2[0x6b];
      if (uVar23 == 6) {
        iVar12 = 0x50;
      }
      else if (uVar23 < 7) {
        if (uVar23 == 4) {
          iVar12 = 0x30;
        }
        else if (uVar23 < 5) {
          iVar12 = 0x20;
          if (uVar23 != 3) goto code_r0x00011d149770;
        }
        else {
          iVar12 = 0x40;
        }
      }
      else if (uVar23 == 8) {
        iVar12 = 0x70;
      }
      else if (uVar23 < 8) {
        iVar12 = 0x60;
      }
      else {
        iVar12 = 0x80;
        if (uVar23 != 9) {
code_r0x00011d149770:
          xVar22 = 0x126;
          goto code_r0x00011d149778;
        }
      }
      if (pxVar2[0x6d] == 0) {
        iVar15 = 4;
      }
      else {
        if (pxVar2[0x6d] != 1) {
          xVar22 = 0x130;
          goto code_r0x00011d149778;
        }
        iVar15 = 8;
      }
      iVar1 = iVar15 + 1;
      if (*(char *)(pxVar2 + 0x6a) == '\0') {
        iVar1 = iVar15;
      }
      uVar5 = *(uint1 *)(pxVar2 + 0x6c);
      uVar6 = *(uint1 *)(pxVar2 + 0x70);
      uVar7 = *(uint1 *)(pxVar2 + 0x6e);
      uVar8 = *(uint1 *)((int8)pxVar2 + 0x1c1);
      iVar15 = pxVar2[7];
      uVar23 = 0;
      uVar26 = (uint4)uVar5;
      if (uVar26 != 0) {
        uVar23 = ((iVar15 + (uint4)uVar5) - iVar12) / uVar26;
      }
      uVar14 = 0;
      if (uVar6 != 0) {
        uVar14 = (uVar23 & 0xffff) / (uint4)uVar6;
      }
      if ((uVar14 & 1) == 0) {
        uVar14 = uVar14 - 1;
      }
      uVar23 = iVar12 + uVar26 * ((uVar6 * uVar14 & 0xffff) - 1);
      *(int2 *)((int8)puVar18 + 0x49944) = (int2)(uVar6 * uVar14);
      iVar4 = pxVar2[8];
      uVar26 = 0;
      if (uVar7 != 0) {
        uVar26 = ((uVar16 * iVar4 + (uint4)uVar7) - iVar1) / (uint4)uVar7;
      }
      uVar14 = 0;
      if (uVar8 != 0) {
        uVar14 = (uVar26 & 0xffff) / (uint4)uVar8;
      }
      if ((uVar14 & 1) == 0) {
        uVar14 = uVar14 - 1;
      }
      uVar26 = iVar1 + ((uVar8 * uVar14 & 0xffff) - 1) * (uint4)uVar7;
      uVar25 = CONCAT44(uVar26,uVar23) & 0xffff0000ffff;
      *(int2 *)((int8)puVar18 + 0x49946) = (int2)(uVar8 * uVar14);
      pxVar10 = pxRam000000011d14a5e0;
      *pxRam000000011d14a5e0 = *(xunknown8 *)(pxVar2 + 0xc);
      *(xunknown4 *)((int8)pxVar10 + 0x1c) = 0;
      *(xunknown4 *)(pxVar10 + 4) = 0;
      xVar9 = 0;
      if (uVar16 != 0) {
        xVar9 = (xunknown2)((uint4)pxVar2[0xe] / uVar16);
      }
      *(xunknown2 *)(pxVar10 + 1) = xVar9;
      uVar28 = CONCAT44(uVar16 * iVar4 - (uVar26 & 0xffff) >> 1,iVar15 - (uVar23 & 0xffff) >> 1) & 0xffff0000ffff;
      *(uint8 *)((int8)pxVar10 + 0x14) = uVar28;
      *(uint8 *)((int8)pxVar10 + 0xc) = uVar25;
      pxVar10[5] = *(xunknown8 *)(pxVar2 + 4);
      xVar9 = 0;
      if (uVar16 != 0) {
        xVar9 = (xunknown2)((uint4)pxVar2[6] / uVar16);
      }
      *(xunknown2 *)(pxVar10 + 6) = xVar9;
      *(uint8 *)((int8)pxVar10 + 0x3c) = uVar28;
      *(uint8 *)((int8)pxVar10 + 0x34) = uVar25;
      *(xunknown4 *)((int8)pxVar10 + 0x44) = 0;
      *(xunknown4 *)(pxVar10 + 9) = 0;
      func_0x00011daf9dc0();
      xVar22 = func_0x00011d1fec00(puVar18);
      pxVar10 = pxRam000000011d14a5e8;
      *pxRam000000011d14a5e8 = xVar22;
      func_0x00011daf9f70(pxVar10);
      xVar22 = func_0x00011d1fec00(puVar18);
      pxVar10 = pxRam000000011d14a5f0;
      *pxRam000000011d14a5f0 = xVar22;
      func_0x00011daf9ff0(pxVar10);
      uVar23 = pxVar2[0x6b];
      if (uVar23 == 6) {
code_r0x00011d1499d4:
        *puRam000000011d14a5f8 = uVar23;
      }
      else {
        if (6 < uVar23) {
          if (uVar23 != 8) {
            if (uVar23 < 8) {
              *puRam000000011d14a5f8 = 7;
              goto code_r0x00011d1499e4;
            }
            if (uVar23 != 9) goto code_r0x00011d149bd0;
          }
          goto code_r0x00011d1499d4;
        }
        if (uVar23 == 4) goto code_r0x00011d1499d4;
        if (uVar23 < 5) {
          if (uVar23 != 3) {
code_r0x00011d149bd0:
            xVar22 = 0x187;
            goto code_r0x00011d149bd4;
          }
          goto code_r0x00011d1499d4;
        }
        *puRam000000011d14a5f8 = 5;
      }
code_r0x00011d1499e4:
      if (pxVar2[0x6d] == 0) {
        puRam000000011d14a5f8[1] = 0;
      }
      else {
        if (pxVar2[0x6d] != 1) {
          xVar22 = 0x191;
code_r0x00011d149bd4:
          func_0x00011d3c1440(0,xRam000000011d14a598,xVar22);
          uStack_10 = uRam000000011d14a5a0;
          (*(code *)pxVar27[1])(*pxVar27,&uStack_10);
          return;
        }
        puRam000000011d14a5f8[1] = 1;
      }
      puVar11 = puRam000000011d14a5f8;
      uVar6 = *(uint1 *)(pxVar2 + 0x6e);
      *(uint2 *)(puRam000000011d14a5f8 + 2) = (uint2)uVar5;
      *(uint2 *)((int8)puVar11 + 10) = (uint2)uVar6;
      if (pxVar2[0x6f] != 2) {
        if (pxVar2[0x6f] == 3) {
          puVar11[3] = 3;
          *(xunknown1 *)(puVar11 + 4) = 0x10;
          xStack_1c = 0x20;
          goto code_r0x00011d149a48;
        }
        xVar22 = 0x1a6;
        goto code_r0x00011d149c60;
      }
      puVar11[3] = 2;
      *(xunknown1 *)(puVar11 + 4) = 8;
      xStack_1c = 0x10;
code_r0x00011d149a48:
      xVar22 = xRam000000011d14a600;
      puVar11 = puRam000000011d14a5f8;
      *(xunknown1 *)(puRam000000011d14a5f8 + 7) = *(xunknown1 *)((int8)pxVar2 + 0x1c3);
      *(xunknown1 *)((int8)puVar11 + 0x1d) = 1;
      uVar5 = *(uint1 *)(pxVar2 + 0x6a);
      *(xunknown8 *)(puVar11 + 5) = xVar22;
      puVar11[8] = (uint4)uVar5;
      puVar11[9] = 0;
      func_0x00011dafa0a0();
      pxVar10 = pxRam000000011d14a608;
      pxRam000000011d14a608[1] = 0x1010101010101010;
      *pxVar10 = 0x1010101010101010;
      pxVar10[3] = 0x1010101010101010;
      pxVar10[2] = 0x1010101010101010;
      *(xunknown1 *)(pxVar10 + 4) = 0x10;
      func_0x00011dafa290();
      *pxRam000000011d14a610 = *(xunknown1 *)(pxVar2 + 1);
      func_0x00011dafa260();
      pxVar10 = pxRam000000011d14a618;
      pxRam000000011d14a618[1] = 0x100000001;
      *pxVar10 = 0x100000001;
      func_0x00011daf9d70();
      func_0x00011d14ac50(pxVar2,puVar18,pxRam000000011d14a5e0,iVar3,xRam000000011d14a620);
      func_0x00011daf9ca0();
      func_0x00011daf9cc0(xRam000000011d14a628);
      *(uint4 *)(iRam000000011d14a630 + 0x20068) = *(uint4 *)(iRam000000011d14a630 + 0x20068) | 0x4000;
      *pxRam000000011d14a638 = *pxVar2;
      func_0x00011d50a100(xRam000000011d14a640);
      iVar15 = func_0x00011ca3694c(500);
      if (iVar15 == -0x320000) {
        func_0x00011daf9c00();
        uStack_10 = uRam000000011d14a648;
        goto code_r0x00011d149b8c;
      }
      func_0x00011dafa070(puRam000000011d14a650);
      uVar23 = *puRam000000011d14a650;
      *(int2 *)(puVar18 + 0x9328) = (int2)uVar23;
      xVar22 = 0x1f9;
      if ((uint4)*(uint2 *)((int8)puVar18 + 0x49946) * (uint4)*(uint2 *)((int8)puVar18 + 0x49944) == (uVar23 & 0xffff)
         ) {
        func_0x00011d5e6180(puVar18,0x10c00,0x1f9);
        func_0x00011d3c1460(((uint8)puVar18 & 7) == 0,puVar18,xRam000000011d14a598,0x22c);
        uVar23 = *puRam000000011d14a650;
        uVar26 = uVar23 >> 1;
        puStack_28 = puVar18;
        if (uVar26 != 0) {
          puVar20 = puVar18 + 0x4300;
          do {
            uVar25 = *puStack_28;
            *(int2 *)((int8)puVar20 + 2) = (int2)uVar25;
            *(int2 *)puVar20 = (int2)(uVar25 >> 0x10);
            *(uint2 *)(puVar20 + 1) = (uint2)(uVar25 >> 0x20) & 0x3f;
            *(uint2 *)((int8)puVar20 + 6) = (uint2)(uVar25 >> 0x26) & 3;
            *(uint2 *)((int8)puVar20 + 4) = (uint2)(uVar25 >> 0x28) & 0xfff;
            uVar25 = puStack_28[1];
            *(int2 *)((int8)puVar20 + 0xc) = (int2)uVar25;
            *(int2 *)((int8)puVar20 + 10) = (int2)(uVar25 >> 0x10);
            *(int2 *)(puVar20 + 2) = (int2)(uVar25 >> 0x20);
            *(int2 *)((int8)puVar20 + 0xe) = (int2)(uVar25 >> 0x30);
            uVar25 = puStack_28[2];
            *(uint2 *)((int8)puVar20 + 0x16) = (uint2)uVar25 & 0xff;
            *(uint2 *)((int8)puVar20 + 0x14) = (uint2)(uVar25 >> 8) & 0xff;
            *(uint2 *)((int8)puVar20 + 0x12) = (uint2)(uVar25 >> 0x10) & 0xff;
            *(int2 *)((int8)puVar20 + 0x1a) = (int2)(uVar25 >> 0x20);
            *(int2 *)(puVar20 + 3) = (int2)(uVar25 >> 0x30);
            uVar25 = puStack_28[3];
            *(uint2 *)(puVar20 + 4) = (uint2)uVar25 & 0x3f;
            *(uint2 *)((int8)puVar20 + 0x1e) = (uint2)((uint4)uVar25 >> 6) & 3;
            *(uint2 *)((int8)puVar20 + 0x1c) = (uint2)(uVar25 >> 8) & 0xfff;
            *(int2 *)((int8)puVar20 + 0x24) = (int2)(uVar25 >> 0x20);
            *(int2 *)((int8)puVar20 + 0x22) = (int2)(uVar25 >> 0x30);
            uVar25 = puStack_28[4];
            *(int2 *)(puVar20 + 5) = (int2)uVar25;
            *(int2 *)((int8)puVar20 + 0x26) = (int2)(uVar25 >> 0x10);
            *(uint2 *)((int8)puVar20 + 0x2e) = (uint2)(uVar25 >> 0x20) & 0xff;
            *(uint2 *)((int8)puVar20 + 0x2c) = (uint2)(uVar25 >> 0x28) & 0xff;
            *(uint2 *)((int8)puVar20 + 0x2a) = (uint2)(uVar25 >> 0x30) & 0xff;
            puStack_28 = puStack_28 + 5;
            puVar20 = puVar20 + 6;
          } while (puStack_28 != puVar18 + (uint8)(uVar26 - 1) * 5 + 5);
        }
        if ((uVar23 & 1) != 0) {
          uVar26 = uVar26 << 1;
          uVar25 = *puStack_28;
          *(int2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x21802) = (int2)uVar25;
          *(int2 *)(puVar18 + (uint8)uVar26 * 3 + 0x4300) = (int2)(uVar25 >> 0x10);
          *(uint2 *)(puVar18 + (uint8)uVar26 * 3 + 0x4301) = (uint2)(uVar25 >> 0x20) & 0x3f;
          *(uint2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x21806) = (uint2)(uVar25 >> 0x26) & 3;
          *(uint2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x21804) = (uint2)(uVar25 >> 0x28) & 0xfff;
          uVar25 = puStack_28[1];
          *(int2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x2180c) = (int2)uVar25;
          *(int2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x2180a) = (int2)(uVar25 >> 0x10);
          *(int2 *)(puVar18 + (uint8)uVar26 * 3 + 0x4302) = (int2)(uVar25 >> 0x20);
          *(int2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x2180e) = (int2)(uVar25 >> 0x30);
          uVar25 = puStack_28[2];
          *(uint2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x21816) = (uint2)uVar25 & 0xff;
          *(uint2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x21814) = (uint2)(uVar25 >> 8) & 0xff;
          *(uint2 *)((int8)puVar18 + (uint8)uVar26 * 0x18 + 0x21812) = (uint2)(uVar25 >> 0x10) & 0xff;
        }
        pxVar10 = pxRam000000011d14a660;
        pxRam000000011d14a660[1] = 0x100000001;
        *pxVar10 = 0x100000001;
        func_0x00011daf9d20();
        *(int2 *)(iVar3 + 0xae90) = (int2)pxVar2[7];
        *(int2 *)(iVar3 + 0xae94) = (int2)pxVar2[8];
        *(xunknown2 *)(iVar3 + 0xae98) = xStack_1c;
        xStack_20 = (xunknown2)iVar12;
        *(xunknown2 *)(iVar3 + 0xae9c) = xStack_20;
        *(xunknown1 *)(iVar3 + 0xaea0) = *(xunknown1 *)((int8)pxVar2 + 0x1c2);
        pxVar10 = pxRam000000011d14a5d8;
        if (*(char *)(pxVar2 + 0x5c) != '\0') {
          pxRam000000011d14a5d8[1] = 0;
          *pxVar10 = 0;
          pxVar10[3] = 0;
          pxVar10[2] = 0;
          *(xunknown4 *)(pxVar10 + 4) = 0;
          *(xunknown4 *)((int8)pxVar10 + 0x24) = 0;
          *(xunknown4 *)(pxVar10 + 5) = 0;
          func_0x00011dafa190();
          xVar22 = 0x2b2;
          if (8 < (uint4)pxVar2[0x5d]) {
code_r0x00011d149c60:
            func_0x00011d3c1440(0,xRam000000011d14a598,xVar22);
            uStack_10 = uRam000000011d14a5a0;
            goto code_r0x00011d149b8c;
          }
          uVar23 = pxVar2[0x72];
          if (uVar23 == 6) {
            iVar12 = 0x50;
          }
          else if (uVar23 < 7) {
            if (uVar23 == 4) {
              iVar12 = 0x30;
            }
            else if (uVar23 < 5) {
              if (uVar23 != 3) goto code_r0x00011d14a530;
              iVar12 = 0x20;
            }
            else {
              iVar12 = 0x40;
            }
          }
          else if (uVar23 == 8) {
            iVar12 = 0x70;
          }
          else if (uVar23 < 8) {
            iVar12 = 0x60;
          }
          else {
            if (uVar23 != 9) {
code_r0x00011d14a530:
              xVar22 = 0x2c1;
              goto code_r0x00011d149c60;
            }
            iVar12 = 0x80;
          }
          if (pxVar2[0x74] == 0) {
            iVar15 = 4;
          }
          else {
            xVar22 = 0x2cb;
            if (pxVar2[0x74] != 1) goto code_r0x00011d149c60;
            iVar15 = 8;
          }
          iVar1 = iVar15 + 1;
          if (*(char *)(pxVar2 + 0x71) == '\0') {
            iVar1 = iVar15;
          }
          uVar5 = *(uint1 *)(pxVar2 + 0x73);
          uVar6 = *(uint1 *)(pxVar2 + 0x77);
          uVar7 = *(uint1 *)(pxVar2 + 0x75);
          uVar8 = *(uint1 *)((int8)pxVar2 + 0x1dd);
          iVar15 = pxVar2[0x17];
          uVar23 = 0;
          uVar26 = (uint4)uVar5;
          if (uVar26 != 0) {
            uVar23 = ((iVar15 + (uint4)uVar5) - iVar12) / uVar26;
          }
          uVar14 = 0;
          if (uVar6 != 0) {
            uVar14 = (uVar23 & 0xffff) / (uint4)uVar6;
          }
          if ((uVar14 & 1) == 0) {
            uVar14 = uVar14 - 1;
          }
          uVar23 = iVar12 + uVar26 * ((uVar6 * uVar14 & 0xffff) - 1);
          *(int2 *)((int8)puVar18 + 0x4994c) = (int2)(uVar6 * uVar14);
          iVar4 = pxVar2[0x18];
          uVar26 = 0;
          if (uVar7 != 0) {
            uVar26 = ((uVar16 * iVar4 + (uint4)uVar7) - iVar1) / (uint4)uVar7;
          }
          uVar14 = 0;
          if (uVar8 != 0) {
            uVar14 = (uVar26 & 0xffff) / (uint4)uVar8;
          }
          if ((uVar14 & 1) == 0) {
            uVar14 = uVar14 - 1;
          }
          uVar26 = iVar1 + ((uVar8 * uVar14 & 0xffff) - 1) * (uint4)uVar7;
          uVar25 = CONCAT44(uVar26,uVar23) & 0xffff0000ffff;
          *(int2 *)((int8)puVar18 + 0x4994e) = (int2)(uVar8 * uVar14);
          pxVar10 = pxRam000000011d14a5e0;
          pxRam000000011d14a5e0[10] = *(xunknown8 *)(pxVar2 + 0x1c);
          *(xunknown4 *)((int8)pxVar10 + 0x6c) = 0;
          *(xunknown4 *)(pxVar10 + 0xe) = 0;
          xVar9 = 0;
          if (uVar16 != 0) {
            xVar9 = (xunknown2)((uint4)pxVar2[0x1e] / uVar16);
          }
          *(xunknown2 *)(pxVar10 + 0xb) = xVar9;
          uVar28 = CONCAT44(uVar16 * iVar4 - (uVar26 & 0xffff) >> 1,iVar15 - (uVar23 & 0xffff) >> 1) & 0xffff0000ffff;
          *(uint8 *)((int8)pxVar10 + 100) = uVar28;
          *(uint8 *)((int8)pxVar10 + 0x5c) = uVar25;
          pxVar10[0xf] = *(xunknown8 *)(pxVar2 + 0x14);
          xVar9 = 0;
          if (uVar16 != 0) {
            xVar9 = (xunknown2)((uint4)pxVar2[0x16] / uVar16);
          }
          *(xunknown2 *)(pxVar10 + 0x10) = xVar9;
          *(uint8 *)((int8)pxVar10 + 0x8c) = uVar28;
          *(uint8 *)((int8)pxVar10 + 0x84) = uVar25;
          *(xunknown4 *)((int8)pxVar10 + 0x94) = 0;
          *(xunknown4 *)(pxVar10 + 0x13) = 0;
          func_0x00011daf9dc0(pxVar10 + 10);
          puVar20 = puVar18 + 0x2180;
          xVar22 = func_0x00011d1fec00(puVar20);
          pxVar10 = pxRam000000011d14a5e8;
          *pxRam000000011d14a5e8 = xVar22;
          func_0x00011daf9f70(pxVar10);
          xVar22 = func_0x00011d1fec00(puVar20);
          pxVar10 = pxRam000000011d14a5f0;
          *pxRam000000011d14a5f0 = xVar22;
          func_0x00011daf9ff0(pxVar10);
          uVar16 = pxVar2[0x72];
          if (uVar16 == 6) {
code_r0x00011d14a0e8:
            *puRam000000011d14a5f8 = uVar16;
          }
          else {
            if (6 < uVar16) {
              if (uVar16 != 8) {
                if (uVar16 < 8) {
                  *puRam000000011d14a5f8 = 7;
                  goto code_r0x00011d14a0f4;
                }
                if (uVar16 != 9) goto code_r0x00011d14a4d8;
              }
              goto code_r0x00011d14a0e8;
            }
            if (uVar16 == 4) goto code_r0x00011d14a0e8;
            if (uVar16 < 5) {
              if (uVar16 != 3) {
code_r0x00011d14a4d8:
                xVar22 = 0x321;
                goto code_r0x00011d149c60;
              }
              goto code_r0x00011d14a0e8;
            }
            *puRam000000011d14a5f8 = 5;
          }
code_r0x00011d14a0f4:
          if (pxVar2[0x74] == 0) {
            puRam000000011d14a5f8[1] = 0;
          }
          else {
            if (pxVar2[0x74] != 1) {
              xVar22 = 0x32b;
              goto code_r0x00011d149c60;
            }
            puRam000000011d14a5f8[1] = 1;
          }
          puVar11 = puRam000000011d14a5f8;
          uVar6 = *(uint1 *)(pxVar2 + 0x75);
          *(uint2 *)(puRam000000011d14a5f8 + 2) = (uint2)uVar5;
          *(uint2 *)((int8)puVar11 + 10) = (uint2)uVar6;
          if (pxVar2[0x76] == 2) {
            puVar11[3] = 2;
            *(xunknown1 *)(puVar11 + 4) = 8;
            xStack_38 = 0x10;
          }
          else {
            if (pxVar2[0x76] != 3) {
              xVar22 = 0x340;
              goto code_r0x00011d149c60;
            }
            puVar11[3] = 3;
            *(xunknown1 *)(puVar11 + 4) = 0x10;
            xStack_38 = 0x20;
          }
          xVar22 = xRam000000011d14a600;
          puVar11 = puRam000000011d14a5f8;
          *(xunknown1 *)(puRam000000011d14a5f8 + 7) = *(xunknown1 *)((int8)pxVar2 + 0x1df);
          *(xunknown1 *)((int8)puVar11 + 0x1d) = 1;
          uVar5 = *(uint1 *)(pxVar2 + 0x71);
          *(xunknown8 *)(puVar11 + 5) = xVar22;
          puVar11[8] = (uint4)uVar5;
          puVar11[9] = 0;
          func_0x00011dafa0a0();
          pxVar10 = pxRam000000011d14a608;
          pxRam000000011d14a608[1] = 0x1010101010101010;
          *pxVar10 = 0x1010101010101010;
          pxVar10[3] = 0x1010101010101010;
          pxVar10[2] = 0x1010101010101010;
          *(xunknown1 *)(pxVar10 + 4) = 0x10;
          func_0x00011dafa290();
          *pxRam000000011d14a610 = *(xunknown1 *)(pxVar2 + 1);
          func_0x00011dafa260();
          pxVar10 = pxRam000000011d14a618;
          pxRam000000011d14a618[1] = 0x100000001;
          *pxVar10 = 0x100000001;
          func_0x00011daf9d70();
          func_0x00011daf9ca0();
          func_0x00011daf9cc0(xRam000000011d14a628);
          *(uint4 *)(iRam000000011d14a630 + 0x20068) = *(uint4 *)(iRam000000011d14a630 + 0x20068) | 0x4000;
          *pxRam000000011d14a638 = *pxVar2;
          func_0x00011d50a100(xRam000000011d14a640);
          iVar15 = func_0x00011ca3694c(500);
          puVar11 = puRam000000011d14a650;
          if (iVar15 == -0x320000) {
            func_0x00011daf9c00();
            func_0x00011d3c1440(0,xRam000000011d14a598,0x37d);
            uStack_10 = uRam000000011d14a648;
            goto code_r0x00011d149b8c;
          }
          func_0x00011dafa070(puRam000000011d14a650);
          uVar16 = *puVar11;
          *(int2 *)(puVar18 + 0x9329) = (int2)uVar16;
          if ((uint4)*(uint2 *)((int8)puVar18 + 0x4994e) * (uint4)*(uint2 *)((int8)puVar18 + 0x4994c) !=
              (uVar16 & 0xffff)) {
            xVar22 = 0x390;
            goto code_r0x00011d149b70;
          }
          func_0x00011d5e6180(puVar20,0x10c00);
          func_0x00011d3c1460(((uint8)puVar20 & 7) == 0,puVar20,xRam000000011d14a598,0x3c3);
          uVar16 = *puVar11;
          uVar23 = uVar16 >> 1;
          puVar21 = puVar18 + 0x6b14;
          puVar24 = puVar20 + (uint8)uVar23 * 5;
          for (; puVar20 != puVar24; puVar20 = puVar20 + 5) {
            uVar25 = *puVar20;
            *(int2 *)((int8)puVar21 + 2) = (int2)uVar25;
            *(int2 *)puVar21 = (int2)(uVar25 >> 0x10);
            *(uint2 *)(puVar21 + 1) = (uint2)(uVar25 >> 0x20) & 0x3f;
            *(uint2 *)((int8)puVar21 + 6) = (uint2)(uVar25 >> 0x26) & 3;
            *(uint2 *)((int8)puVar21 + 4) = (uint2)(uVar25 >> 0x28) & 0xfff;
            uVar25 = puVar20[1];
            *(int2 *)((int8)puVar21 + 0xc) = (int2)uVar25;
            *(int2 *)((int8)puVar21 + 10) = (int2)(uVar25 >> 0x10);
            *(int2 *)(puVar21 + 2) = (int2)(uVar25 >> 0x20);
            *(int2 *)((int8)puVar21 + 0xe) = (int2)(uVar25 >> 0x30);
            uVar25 = puVar20[2];
            *(uint2 *)((int8)puVar21 + 0x16) = (uint2)uVar25 & 0xff;
            *(uint2 *)((int8)puVar21 + 0x14) = (uint2)(uVar25 >> 8) & 0xff;
            *(uint2 *)((int8)puVar21 + 0x12) = (uint2)(uVar25 >> 0x10) & 0xff;
            *(int2 *)((int8)puVar21 + 0x1a) = (int2)(uVar25 >> 0x20);
            *(int2 *)(puVar21 + 3) = (int2)(uVar25 >> 0x30);
            uVar25 = puVar20[3];
            *(uint2 *)(puVar21 + 4) = (uint2)uVar25 & 0x3f;
            *(uint2 *)((int8)puVar21 + 0x1e) = (uint2)((uint4)uVar25 >> 6) & 3;
            *(uint2 *)((int8)puVar21 + 0x1c) = (uint2)(uVar25 >> 8) & 0xfff;
            *(int2 *)((int8)puVar21 + 0x24) = (int2)(uVar25 >> 0x20);
            *(int2 *)((int8)puVar21 + 0x22) = (int2)(uVar25 >> 0x30);
            uVar25 = puVar20[4];
            *(int2 *)(puVar21 + 5) = (int2)uVar25;
            *(int2 *)((int8)puVar21 + 0x26) = (int2)(uVar25 >> 0x10);
            *(uint2 *)((int8)puVar21 + 0x2e) = (uint2)(uVar25 >> 0x20) & 0xff;
            *(uint2 *)((int8)puVar21 + 0x2c) = (uint2)(uVar25 >> 0x28) & 0xff;
            *(uint2 *)((int8)puVar21 + 0x2a) = (uint2)(uVar25 >> 0x30) & 0xff;
            puVar21 = puVar21 + 6;
          }
          if ((uVar16 & 1) != 0) {
            uVar23 = uVar23 << 1;
            uVar25 = *puVar20;
            *(int2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358a2) = (int2)uVar25;
            *(int2 *)(puVar18 + (uint8)uVar23 * 3 + 0x6b14) = (int2)(uVar25 >> 0x10);
            *(uint2 *)(puVar18 + (uint8)uVar23 * 3 + 0x6b15) = (uint2)(uVar25 >> 0x20) & 0x3f;
            *(uint2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358a6) = (uint2)(uVar25 >> 0x26) & 3;
            *(uint2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358a4) = (uint2)(uVar25 >> 0x28) & 0xfff;
            uVar25 = puVar20[1];
            *(int2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358ac) = (int2)uVar25;
            *(int2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358aa) = (int2)(uVar25 >> 0x10);
            *(int2 *)(puVar18 + (uint8)uVar23 * 3 + 0x6b16) = (int2)(uVar25 >> 0x20);
            *(int2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358ae) = (int2)(uVar25 >> 0x30);
            uVar25 = puVar20[2];
            *(uint2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358b6) = (uint2)uVar25 & 0xff;
            *(uint2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358b4) = (uint2)(uVar25 >> 8) & 0xff;
            *(uint2 *)((int8)puVar18 + (uint8)uVar23 * 0x18 + 0x358b2) = (uint2)(uVar25 >> 0x10) & 0xff;
          }
          pxVar10 = pxRam000000011d14a660;
          pxRam000000011d14a660[1] = 0x100000001;
          *pxVar10 = 0x100000001;
          func_0x00011daf9d20();
          *(int2 *)(iVar3 + 0xae92) = (int2)pxVar2[0x17];
          *(int2 *)(iVar3 + 0xae96) = (int2)pxVar2[0x18];
          *(xunknown2 *)(iVar3 + 0xae9a) = xStack_38;
          puStack_28._0_2_ = (xunknown2)iVar12;
          *(xunknown2 *)(iVar3 + 0xae9e) = puStack_28._0_2_;
          *(xunknown1 *)(iVar3 + 0xaea1) = *(xunknown1 *)((int8)pxVar2 + 0x1de);
        }
        uVar16 = func_0x00011d14a820(pxVar2,puVar18 + 0x4300,iVar3);
        xVar22 = 0x418;
        if (uVar16 == 0) {
          uVar16 = func_0x00011d14a810(pxVar2,iVar3,pxVar27,puVar18,pxRam000000011d14a5e0,xRam000000011d14a620);
          uStack_10 = 0;
          if (uVar16 == 0) goto code_r0x00011d149b8c;
          xVar22 = 0x424;
        }
        func_0x00011d3c1440(0,xRam000000011d14a598,xVar22);
        uStack_10 = (uint8)uVar16;
      }
      else {
code_r0x00011d149b70:
        func_0x00011d3c1440(0,xRam000000011d14a598,xVar22);
        uStack_10 = uRam000000011d14a658;
      }
code_r0x00011d149b8c:
      (*(code *)pxVar27[1])(*pxVar27,&uStack_10);
      return;
    }
  }
code_r0x00011d149778:
  func_0x00011d3c1440(0,xRam000000011d14a598,xVar22);
  uStack_10 = uRam000000011d14a5a0;
code_r0x00011d149790:
  (*(code *)pxVar27[1])(*pxVar27,&uStack_10);
  return;
}
