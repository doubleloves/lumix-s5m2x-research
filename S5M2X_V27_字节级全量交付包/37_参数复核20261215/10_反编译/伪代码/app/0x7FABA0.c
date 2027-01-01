
void F_7FABA0(int8 param_1,int8 param_2,int8 param_3)

{
  char cVar1;
  char cVar2;
  int2 iVar3;
  xunknown1 xVar4;
  xunknown2 xVar5;
  xunknown2 xVar6;
  xunknown2 xVar7;
  xunknown1 xVar8;
  xunknown1 xVar9;
  uint2 uVar10;
  xunknown2 xVar11;
  uint4 uVar12;
  uint8 uVar13;
  uint8 uVar14;
  int4 iVar15;
  int4 iVar16;
  uint8 uVar17;
  xunknown2 *pxVar18;
  uint2 *puVar19;
  uint2 *puVar20;
  uint1 *puVar21;
  uint1 uVar22;
  uint4 uVar23;
  int8 iVar24;
  int8 iVar25;
  uint4 *puStack_48;
  uint1 auStack_2a [2];
  uint2 auStack_28 [2];
  xunknown2 xStack_24;
  xunknown2 xStack_22;
  uint4 uStack_20;
  uint4 uStack_1c;
  uint2 *puStack_18;
  uint2 *puStack_10;
  
  *(xunknown1 *)(param_2 + 9) = 0;
  F_7F76A0();
  cVar1 = *(char *)(param_1 + 9);
  cVar2 = *(char *)(param_1 + 10);
  iVar3 = *(int2 *)(param_1 + 0x1fa) + -0x100;
  if (1 < (uint1)(*(char *)(param_1 + 8) - 0xfU)) {
    iVar3 = *(int2 *)(param_1 + 0x1fa);
  }
  iVar15 = (int4)iVar3;
  uVar12 = *(uint4 *)(param_1 + 0xa74);
  if (uVar12 == 0xc) {
    if (cVar1 == '\0') {
      if (cVar2 == '\0') {
        func_0x00011d2629b0(xRam000000011d232be8,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc10);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232be0,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b84);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232bd8,7,iVar15,&uStack_20);
      *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10bc4);
    }
  }
  else if (uVar12 < 0xd) {
    if (uVar12 == 9) {
code_r0x00011d230e74:
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232c78,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfb6c);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232c70,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11ae0);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c68,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b20);
      }
    }
    else if (uVar12 < 10) {
      if (uVar12 == 6) goto code_r0x00011d230e74;
code_r0x00011d230e38:
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232ca8,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd3c);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232ca0,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11cb0);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c98,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10cf0);
      }
    }
    else if (uVar12 == 10) {
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232c90,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfbac);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232c88,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b20);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c80,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b60);
      }
    }
    else {
      if (uVar12 != 0xb) goto code_r0x00011d230e38;
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232bd0,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfbde);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232bc8,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b52);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232bb8,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b92);
      }
    }
  }
  else if (uVar12 == 0xf) {
    if (cVar1 == '\0') {
      if (cVar2 == '\0') {
        func_0x00011d2629b0(xRam000000011d232c30,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfca6);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c28,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c1a);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232c20,7,iVar15,&uStack_20);
      *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c5a);
    }
  }
  else if (uVar12 < 0x10) {
    if (uVar12 == 0xd) {
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232c00,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc42);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232bf8,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11bb6);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232bf0,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10bf6);
      }
    }
    else {
      if (uVar12 != 0xe) goto code_r0x00011d230e38;
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232c18,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc74);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232c10,7,iVar15,&uStack_20);
          *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11be8);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c08,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c28);
      }
    }
  }
  else if (uVar12 == 0x10) {
    if (cVar1 == '\0') {
      if (cVar2 == '\0') {
        func_0x00011d2629b0(xRam000000011d232c48,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfcd8);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c40,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c4c);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232c38,7,iVar15,&uStack_20);
      *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c8c);
    }
  }
  else {
    if (uVar12 != 0x11) goto code_r0x00011d230e38;
    if (cVar1 == '\0') {
      if (cVar2 == '\0') {
        func_0x00011d2629b0(xRam000000011d232c60,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd0a);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c58,7,iVar15,&uStack_20);
        *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c7e);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232c50,7,iVar15,&uStack_20);
      *(char *)(param_2 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10cbe);
    }
  }
  puStack_48 = &uStack_20;
  puVar21 = (uint1 *)(param_2 + 0xb2);
  iVar24 = 0;
  xVar4 = (xunknown1)
          ((uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f);
  *(xunknown1 *)(param_2 + 0xb2) = xVar4;
  *(xunknown1 *)(param_2 + 0xb3) = xVar4;
  *(xunknown1 *)(param_2 + 0xb4) = xVar4;
  xVar4 = (xunknown1)
          ((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(param_2 + 0xb5) = xVar4;
  *(xunknown1 *)(param_2 + 0xb6) = xVar4;
  *(xunknown1 *)(param_2 + 0xb7) = xVar4;
  xVar4 = (xunknown1)
          ((uint8)puStack_10[3] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >> 0x1f);
  xStack_24 = CONCAT11(xVar4,xVar4);
  xStack_22 = CONCAT11(xStack_22._1_1_,xVar4);
  xVar4 = (xunknown1)
          ((uint8)puStack_10[2] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(param_2 + 0xb8) = xVar4;
  *(xunknown1 *)(param_2 + 0xb9) = xVar4;
  *(xunknown1 *)(param_2 + 0xba) = xVar4;
  pxVar18 = (xunknown2 *)(param_2 + 0xac);
  do {
    if ((uint4)*puVar21 == (uint4)puVar21[6]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      xVar11 = 0;
    }
    else {
      uVar12 = (uint4)*(uint1 *)((int8)auStack_28 + iVar24 + 4);
      if (puVar21[3] == uVar12) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar23 = (uint4)puVar21[6] - (uint4)*puVar21;
        iVar15 = uVar12 - puVar21[3];
        if (iVar15 < 1) {
          uVar13 = -(uint8)(-uVar23 >> 0x1f);
          uVar17 = uVar13 & 0xffff000000000000 | (uint8)-uVar23 << 0x10;
          iVar25 = (int8)-iVar15;
          if ((int8)uVar13 < 0) {
            iVar16 = 0;
            if (iVar25 != 0) {
              iVar16 = (int4)((int8)(uVar17 - (int8)(int4)((1U - iVar15 >> 1) - 1)) / iVar25);
            }
          }
          else {
            iVar16 = 0;
            if (iVar25 != 0) {
              iVar16 = (int4)((int8)(((uint4)-iVar15 >> 1) + uVar17) / iVar25);
            }
          }
        }
        else {
          uVar13 = -(uint8)(uVar23 >> 0x1f) & 0xffff000000000000 | (uint8)uVar23 << 0x10;
          uVar17 = (uint8)iVar15;
          if ((int8)-(uint8)(uVar23 >> 0x1f) < 0) {
            iVar16 = 0;
            if (uVar17 != 0) {
              iVar16 = (int4)((int8)(uVar13 - (int8)(int4)((iVar15 + 1U >> 1) - 1)) / (int8)uVar17);
            }
          }
          else {
            iVar16 = 0;
            if (uVar17 != 0) {
              iVar16 = (int4)((uVar13 + (int8)(iVar15 >> 1)) / uVar17);
            }
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar16 != 0x7fffffff) {
          func_0x00011d3c1460(iVar16 < 0xfff01);
          xVar11 = 0xf000;
          if (-0x100000 < iVar16) {
            if (0xfff00 < iVar16) {
              iVar16 = 0xfff00;
            }
            xVar11 = (xunknown2)((uint4)(iVar16 + 0x80) >> 8);
          }
          goto code_r0x00011d231010;
        }
      }
      func_0x00011d3c1460(1);
      xVar11 = 0xfff;
    }
code_r0x00011d231010:
    *pxVar18 = xVar11;
    iVar24 = iVar24 + 1;
    puVar21 = puVar21 + 1;
    pxVar18 = pxVar18 + 1;
  } while (iVar24 != 3);
  *(xunknown1 *)(param_2 + 0xaa) = 0;
  iVar24 = param_2 + 0xbc;
  cVar1 = *(char *)(param_1 + 9);
  cVar2 = *(char *)(param_1 + 10);
  iVar3 = *(int2 *)(param_1 + 0x1fa) + -0x100;
  if (1 < (uint1)(*(char *)(param_1 + 8) - 0xfU)) {
    iVar3 = *(int2 *)(param_1 + 0x1fa);
  }
  iVar15 = (int4)iVar3;
  uVar12 = *(uint4 *)(param_1 + 0xa74);
  if (uVar12 == 0xc) {
    if (cVar1 == '\0') {
      if (cVar2 == '\0') {
        func_0x00011d2629b0(xRam000000011d232d08,7,iVar15,puStack_48);
        func_0x00011d22d5e0(xRam000000011d232d10,auStack_28,auStack_2a,iVar24);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232cf8,7,iVar15,puStack_48);
        func_0x00011d22d5e0(xRam000000011d232d00,auStack_28,auStack_2a,iVar24);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232ce8,7,iVar15,puStack_48);
      func_0x00011d22d5e0(xRam000000011d232cf0,auStack_28,auStack_2a,iVar24);
    }
    goto code_r0x00011d2310c0;
  }
  if (uVar12 < 0xd) {
    if (uVar12 == 9) {
code_r0x00011d2322f4:
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232e28,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232e30,auStack_28,auStack_2a,iVar24);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232e18,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232e20,auStack_28,auStack_2a,iVar24);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232e08,7,iVar15,puStack_48);
        func_0x00011d22d5e0(xRam000000011d232e10,auStack_28,auStack_2a,iVar24);
      }
      goto code_r0x00011d2310c0;
    }
    if (uVar12 < 10) {
      if (uVar12 == 6) goto code_r0x00011d2322f4;
    }
    else {
      if (uVar12 == 10) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232e58,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232e60,auStack_28,auStack_2a,iVar24);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232e48,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232e50,auStack_28,auStack_2a,iVar24);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232e38,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232e40,auStack_28,auStack_2a,iVar24);
        }
        goto code_r0x00011d2310c0;
      }
      if (uVar12 == 0xb) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232cd8,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232ce0,auStack_28,auStack_2a,iVar24);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232cc8,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232cd0,auStack_28,auStack_2a,iVar24);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232cb8,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232cc0,auStack_28,auStack_2a,iVar24);
        }
        goto code_r0x00011d2310c0;
      }
    }
  }
  else {
    if (uVar12 == 0xf) {
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232d98,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232da0,auStack_28,auStack_2a,iVar24);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232d88,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232d90,auStack_28,auStack_2a,iVar24);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232d78,7,iVar15,puStack_48);
        func_0x00011d22d5e0(xRam000000011d232d80,auStack_28,auStack_2a,iVar24);
      }
      goto code_r0x00011d2310c0;
    }
    if (uVar12 < 0x10) {
      if (uVar12 == 0xd) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232d38,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232d40,auStack_28,auStack_2a,iVar24);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232d28,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232d30,auStack_28,auStack_2a,iVar24);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232d18,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232d20,auStack_28,auStack_2a,iVar24);
        }
        goto code_r0x00011d2310c0;
      }
      if (uVar12 == 0xe) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232d68,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232d70,auStack_28,auStack_2a,iVar24);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232d58,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232d60,auStack_28,auStack_2a,iVar24);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232d48,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232d50,auStack_28,auStack_2a,iVar24);
        }
        goto code_r0x00011d2310c0;
      }
    }
    else {
      if (uVar12 == 0x10) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232dc8,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232dd0,auStack_28,auStack_2a,iVar24);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232db8,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232dc0,auStack_28,auStack_2a,iVar24);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232da8,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232db0,auStack_28,auStack_2a,iVar24);
        }
        goto code_r0x00011d2310c0;
      }
      if (uVar12 == 0x11) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232df8,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232e00,auStack_28,auStack_2a,iVar24);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232de8,7,iVar15,puStack_48);
            func_0x00011d22d5e0(xRam000000011d232df0,auStack_28,auStack_2a,iVar24);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232dd8,7,iVar15,puStack_48);
          func_0x00011d22d5e0(xRam000000011d232de0,auStack_28,auStack_2a,iVar24);
        }
        goto code_r0x00011d2310c0;
      }
    }
  }
  if (cVar1 == '\0') {
    if (cVar2 == '\0') {
      func_0x00011d2629b0(xRam000000011d232e88,7,iVar15,puStack_48);
      func_0x00011d22d5e0(xRam000000011d232e90,auStack_28,auStack_2a,iVar24);
    }
    else {
      func_0x00011d2629b0(xRam000000011d232e78,7,iVar15,puStack_48);
      func_0x00011d22d5e0(xRam000000011d232e80,auStack_28,auStack_2a,iVar24);
    }
  }
  else {
    func_0x00011d2629b0(xRam000000011d232e68,7,iVar15,puStack_48);
    func_0x00011d22d5e0(xRam000000011d232e70,auStack_28,auStack_2a,iVar24);
  }
code_r0x00011d2310c0:
  puVar21 = (uint1 *)(param_2 + 0xf4);
  iVar24 = 0;
  xVar11 = (xunknown2)
           ((uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f);
  *(xunknown2 *)(param_2 + 0xce) = xVar11;
  xVar5 = (xunknown2)
          ((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f);
  *(xunknown2 *)(param_2 + 0xd0) = xVar5;
  xVar6 = (xunknown2)
          ((uint8)puStack_10[2] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >> 0x1f);
  *(xunknown2 *)(param_2 + 0xd2) = xVar6;
  xVar7 = (xunknown2)
          ((uint8)puStack_10[3] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >> 0x1f);
  *(xunknown2 *)(param_2 + 0xd4) = xVar7;
  xStack_24 = (xunknown2)
              ((uint8)puStack_10[4] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f)
  ;
  xVar4 = (xunknown1)
          ((uint8)puStack_10[5] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(param_2 + 0xf4) = xVar4;
  xVar8 = (xunknown1)
          ((uint8)puStack_10[6] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[6] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(param_2 + 0xf5) = xVar8;
  xVar9 = (xunknown1)
          ((uint8)puStack_10[7] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[7] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(param_2 + 0xf6) = xVar9;
  *(xunknown2 *)(param_2 + 0xd6) = xVar11;
  *(xunknown2 *)(param_2 + 0xd8) = xVar5;
  *(xunknown2 *)(param_2 + 0xda) = xVar6;
  *(xunknown2 *)(param_2 + 0xdc) = xVar7;
  *(xunknown1 *)(param_2 + 0xf7) = xVar4;
  *(xunknown1 *)(param_2 + 0xf8) = xVar8;
  *(xunknown1 *)(param_2 + 0xf9) = xVar9;
  puVar19 = (uint2 *)(param_2 + 0xc0);
  uVar23 = (uint4)*(uint2 *)(param_2 + 0xce);
  uVar12 = (uint4)*(uint2 *)(param_2 + 0xd0);
  xStack_22 = xStack_24;
  if (*(uint2 *)(param_2 + 0xce) == *(uint2 *)(param_2 + 0xd0)) goto code_r0x00011d231a18;
code_r0x00011d2311e8:
  uVar10 = *puVar19;
  uVar13 = (uint8)uVar10;
  if (uVar10 == 0) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar17 = -(uint8)(uVar12 - uVar23 >> 0x1f);
    uVar14 = uVar17 & 0xffff000000000000 | (uint8)(uVar12 - uVar23) << 0x10;
    if ((int8)uVar17 < 0) {
      iVar15 = 0;
      if (uVar13 != 0) {
        iVar15 = (int4)((int8)(uVar14 - (int8)(((int4)(uVar10 + 1) >> 1) + -1)) / (int8)uVar13);
      }
    }
    else {
      iVar15 = 0;
      if (uVar13 != 0) {
        iVar15 = (int4)(((uVar10 >> 1) + uVar14) / uVar13);
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar15 != 0x7fffffff) {
      func_0x00011d3c1460(iVar15 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar15) {
        if (0xfff80 < iVar15) {
          iVar15 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar15 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d231274;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d231274:
  puVar19[0xf] = uVar10;
  uVar23 = (uint4)puVar19[8];
  uVar12 = (uint4)puVar19[9];
  if (puVar19[8] == puVar19[9]) goto code_r0x00011d231a70;
code_r0x00011d231288:
  if ((uint4)*puVar19 == (uint4)puVar19[1]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar23;
    iVar15 = (uint4)puVar19[1] - (uint4)*puVar19;
    if (iVar15 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar17 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar25 = (int8)-iVar15;
      if ((int8)uVar13 < 0) {
        iVar16 = 0;
        if (iVar25 != 0) {
          iVar16 = (int4)((int8)(uVar17 - (int8)(int4)((1U - iVar15 >> 1) - 1)) / iVar25);
        }
      }
      else {
        iVar16 = 0;
        if (iVar25 != 0) {
          iVar16 = (int4)((int8)(((uint4)-iVar15 >> 1) + uVar17) / iVar25);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar17 = (uint8)iVar15;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        iVar16 = 0;
        if (uVar17 != 0) {
          iVar16 = (int4)((int8)(uVar13 - (int8)(int4)((iVar15 + 1U >> 1) - 1)) / (int8)uVar17);
        }
      }
      else {
        iVar16 = 0;
        if (uVar17 != 0) {
          iVar16 = (int4)((uVar13 + (int8)(iVar15 >> 1)) / uVar17);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar16 != 0x7fffffff) {
      func_0x00011d3c1460(iVar16 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar16) {
        if (0xfff80 < iVar16) {
          iVar16 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar16 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d231328;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d231328:
  puVar19[0x10] = uVar10;
  uVar23 = (uint4)puVar19[9];
  uVar12 = (uint4)puVar19[10];
  if (puVar19[9] == puVar19[10]) goto code_r0x00011d231ac8;
code_r0x00011d23133c:
  if ((uint4)puVar19[1] == (uint4)puVar19[2]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar23;
    iVar15 = (uint4)puVar19[2] - (uint4)puVar19[1];
    if (iVar15 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar17 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar25 = (int8)-iVar15;
      if ((int8)uVar13 < 0) {
        iVar16 = 0;
        if (iVar25 != 0) {
          iVar16 = (int4)((int8)(uVar17 - (int8)(int4)((1U - iVar15 >> 1) - 1)) / iVar25);
        }
      }
      else {
        iVar16 = 0;
        if (iVar25 != 0) {
          iVar16 = (int4)((int8)(((uint4)-iVar15 >> 1) + uVar17) / iVar25);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar17 = (uint8)iVar15;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        iVar16 = 0;
        if (uVar17 != 0) {
          iVar16 = (int4)((int8)(uVar13 - (int8)(int4)((iVar15 + 1U >> 1) - 1)) / (int8)uVar17);
        }
      }
      else {
        iVar16 = 0;
        if (uVar17 != 0) {
          iVar16 = (int4)((uVar13 + (int8)(iVar15 >> 1)) / uVar17);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar16 != 0x7fffffff) {
      func_0x00011d3c1460(iVar16 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar16) {
        if (0xfff80 < iVar16) {
          iVar16 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar16 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d2313dc;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d2313dc:
  puVar19[0x11] = uVar10;
  uVar23 = (uint4)puVar19[10];
  uVar12 = (uint4)auStack_28[iVar24 + 2];
  if (puVar19[10] == auStack_28[iVar24 + 2]) goto code_r0x00011d231b24;
code_r0x00011d2313f4:
  if ((uint4)puVar19[2] == (uint4)auStack_28[iVar24]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar23;
    iVar15 = (uint4)auStack_28[iVar24] - (uint4)puVar19[2];
    if (iVar15 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar17 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar25 = (int8)-iVar15;
      if ((int8)uVar13 < 0) {
        iVar16 = 0;
        if (iVar25 != 0) {
          iVar16 = (int4)((int8)(uVar17 - (int8)(int4)((1U - iVar15 >> 1) - 1)) / iVar25);
        }
      }
      else {
        iVar16 = 0;
        if (iVar25 != 0) {
          iVar16 = (int4)((int8)(((uint4)-iVar15 >> 1) + uVar17) / iVar25);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar17 = (uint8)iVar15;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        iVar16 = 0;
        if (uVar17 != 0) {
          iVar16 = (int4)((int8)(uVar13 - (int8)(int4)((iVar15 + 1U >> 1) - 1)) / (int8)uVar17);
        }
      }
      else {
        iVar16 = 0;
        if (uVar17 != 0) {
          iVar16 = (int4)((uVar13 + (int8)(iVar15 >> 1)) / uVar17);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar16 != 0x7fffffff) {
      func_0x00011d3c1460(iVar16 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar16) {
        if (0xfff80 < iVar16) {
          iVar16 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar16 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d231498;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d231498:
  puVar19[0x12] = uVar10;
  uVar23 = (uint4)*puVar21;
  uVar12 = (uint4)puVar21[1];
  if (*puVar21 == puVar21[1]) goto code_r0x00011d231b7c;
code_r0x00011d2314ac:
  uVar22 = puVar21[0xd];
  uVar13 = (uint8)uVar22;
  if (uVar22 == 0) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar17 = -(uint8)(uVar12 - uVar23 >> 0x1f);
    uVar14 = uVar17 & 0xffff000000000000 | (uint8)(uVar12 - uVar23) << 0x10;
    if ((int8)uVar17 < 0) {
      uVar12 = 0;
      if (uVar13 != 0) {
        uVar12 = (uint4)((int8)(uVar14 - (int8)(((int4)(uVar22 + 1) >> 1) + -1)) / (int8)uVar13);
      }
    }
    else {
      uVar12 = 0;
      if (uVar13 != 0) {
        uVar12 = (uint4)(((uVar22 >> 1) + uVar14) / uVar13);
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar12 >> 0x1f);
    if (uVar12 != 0x7fffffff) {
      func_0x00011d3c1460((int4)(uVar12 + 0x800) >> 0xc < 0x100);
      if ((int4)uVar12 < 1) {
        uVar22 = 0;
      }
      else {
        if (0xff000 < (int4)uVar12) {
          uVar12 = 0xff000;
        }
        uVar22 = (uint1)(uVar12 + 0x800 >> 0xc);
      }
      goto code_r0x00011d23155c;
    }
  }
  func_0x00011d3c1460(1);
  uVar22 = 0xff;
code_r0x00011d23155c:
  puVar21[6] = uVar22;
  uVar23 = (uint4)puVar21[1];
  uVar12 = (uint4)puVar21[2];
  if (puVar21[1] == puVar21[2]) goto code_r0x00011d231be8;
code_r0x00011d231570:
  if ((uint4)puVar21[0xd] == (uint4)puVar21[0xe]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar23;
    iVar15 = (uint4)puVar21[0xe] - (uint4)puVar21[0xd];
    if (iVar15 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar17 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar25 = (int8)-iVar15;
      if ((int8)uVar13 < 0) {
        uVar12 = 0;
        if (iVar25 != 0) {
          uVar12 = (uint4)((int8)(uVar17 - (int8)(int4)((1U - iVar15 >> 1) - 1)) / iVar25);
        }
      }
      else {
        uVar12 = 0;
        if (iVar25 != 0) {
          uVar12 = (uint4)((int8)(((uint4)-iVar15 >> 1) + uVar17) / iVar25);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar17 = (uint8)iVar15;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        uVar12 = 0;
        if (uVar17 != 0) {
          uVar12 = (uint4)((int8)(uVar13 - (int8)(int4)((iVar15 + 1U >> 1) - 1)) / (int8)uVar17);
        }
      }
      else {
        uVar12 = 0;
        if (uVar17 != 0) {
          uVar12 = (uint4)((uVar13 + (int8)(iVar15 >> 1)) / uVar17);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar12 >> 0x1f);
    if (uVar12 != 0x7fffffff) {
      func_0x00011d3c1460((int4)(uVar12 + 0x800) >> 0xc < 0x100);
      if ((int4)uVar12 < 1) {
        uVar22 = 0;
      }
      else {
        if (0xff000 < (int4)uVar12) {
          uVar12 = 0xff000;
        }
        uVar22 = (uint1)(uVar12 + 0x800 >> 0xc);
      }
      goto code_r0x00011d231634;
    }
  }
  func_0x00011d3c1460(1);
  uVar22 = 0xff;
code_r0x00011d231634:
  puVar21[7] = uVar22;
  uVar23 = (uint4)puVar21[2];
  uVar22 = *(uint1 *)(param_2 + iVar24 + 0x106);
  uVar12 = (uint4)uVar22;
  if (puVar21[2] == uVar22) goto code_r0x00011d231c58;
code_r0x00011d23164c:
  puVar20 = puVar19;
  if ((uint4)puVar21[0xe] == (uint4)auStack_2a[iVar24]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar23;
    iVar15 = (uint4)auStack_2a[iVar24] - (uint4)puVar21[0xe];
    if (iVar15 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar17 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar25 = (int8)-iVar15;
      if ((int8)uVar13 < 0) {
        uVar12 = 0;
        if (iVar25 != 0) {
          uVar12 = (uint4)((int8)(uVar17 - (int8)(int4)((1U - iVar15 >> 1) - 1)) / iVar25);
        }
      }
      else {
        uVar12 = 0;
        if (iVar25 != 0) {
          uVar12 = (uint4)((int8)(((uint4)-iVar15 >> 1) + uVar17) / iVar25);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar17 = (uint8)iVar15;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        uVar12 = 0;
        if (uVar17 != 0) {
          uVar12 = (uint4)((int8)(uVar13 - (int8)(int4)((iVar15 + 1U >> 1) - 1)) / (int8)uVar17);
        }
      }
      else {
        uVar12 = 0;
        if (uVar17 != 0) {
          uVar12 = (uint4)((uVar13 + (int8)(iVar15 >> 1)) / uVar17);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar12 >> 0x1f);
    if (uVar12 != 0x7fffffff) {
      func_0x00011d3c1460((int4)(uVar12 + 0x800) >> 0xc < 0x100);
      if ((int4)uVar12 < 1) {
        uVar12 = 0;
      }
      else {
        if (0xff000 < (int4)uVar12) {
          uVar12 = 0xff000;
        }
        uVar12 = uVar12 + 0x800 >> 0xc & 0xff;
      }
      goto code_r0x00011d231714;
    }
  }
  func_0x00011d3c1460(1);
  uVar12 = 0xff;
code_r0x00011d231714:
  do {
    puVar21[8] = (uint1)uVar12;
    puVar19 = puVar20 + 4;
    puVar21 = puVar21 + 3;
    if (iVar24 != 0) {
      *(xunknown2 *)(param_2 + 0xf0) = 0;
      cVar1 = *(char *)(param_1 + 9);
      cVar2 = *(char *)(param_1 + 10);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      if (uVar12 == 0xc) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc2e);
          }
          else {
            *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11ba2);
          }
        }
        else {
          *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10be2);
        }
        goto code_r0x00011d231778;
      }
      if (uVar12 < 0xd) {
        if (uVar12 == 9) {
code_r0x00011d2323d0:
          if (cVar1 == '\0') {
            if (cVar2 == '\0') {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfb90);
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b04);
            }
          }
          else {
            *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b44);
          }
          goto code_r0x00011d231778;
        }
        if (uVar12 < 10) {
          if (uVar12 == 6) goto code_r0x00011d2323d0;
        }
        else {
          if (uVar12 == 10) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfbca);
              }
              else {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b3e);
              }
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b7e);
            }
            goto code_r0x00011d231778;
          }
          if (uVar12 == 0xb) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfbfc);
              }
              else {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b70);
              }
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10bb0);
            }
            goto code_r0x00011d231778;
          }
        }
      }
      else {
        if (uVar12 == 0xf) {
          if (cVar1 == '\0') {
            if (cVar2 == '\0') {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfcc4);
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c38);
            }
          }
          else {
            *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c78);
          }
          goto code_r0x00011d231778;
        }
        if (uVar12 < 0x10) {
          if (uVar12 == 0xd) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc60);
              }
              else {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11bd4);
              }
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c14);
            }
            goto code_r0x00011d231778;
          }
          if (uVar12 == 0xe) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc92);
              }
              else {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c06);
              }
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c46);
            }
            goto code_r0x00011d231778;
          }
        }
        else {
          if (uVar12 == 0x10) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfcf6);
              }
              else {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c6a);
              }
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10caa);
            }
            goto code_r0x00011d231778;
          }
          if (uVar12 == 0x11) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd28);
              }
              else {
                *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c9c);
              }
            }
            else {
              *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10cdc);
            }
            goto code_r0x00011d231778;
          }
        }
      }
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd5a);
        }
        else {
          *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11cce);
        }
      }
      else {
        *(char *)(param_2 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10d0e);
      }
code_r0x00011d231778:
      *(xunknown4 *)(param_2 + 0x10c) = 0xca6b1b0b;
      *(xunknown4 *)(param_2 + 0x110) = 0x4af0f22a;
      *(xunknown4 *)(param_2 + 0x114) = 0x45d58dfa;
      *(xunknown4 *)(param_2 + 0x118) = 0x9c19570b;
      if (*(uint4 *)(param_1 + 0xa74) == 8 || *(uint4 *)(param_1 + 0xa74) < 6) {
        xVar11 = *(xunknown2 *)(iRam000000011d232bc0 + 0xfd58);
      }
      else {
        xVar11 = *(xunknown2 *)(iRam000000011d232bc0 + 0xfb88);
      }
      *(xunknown2 *)(param_3 + 0x98) = xVar11;
      iVar24 = iRam000000011d232bc0;
      *(xunknown2 *)(param_3 + 0x9a) = *(xunknown2 *)(iRam000000011d232bc0 + 0xfb8a);
      *(xunknown2 *)(param_3 + 0x9c) = *(xunknown2 *)(iVar24 + 0xfb8c);
      *(xunknown2 *)(param_3 + 0x9e) = *(xunknown2 *)(iVar24 + 0xfb8e);
      return;
    }
    iVar24 = 1;
    uVar23 = (uint4)puVar20[0xb];
    uVar12 = (uint4)puVar20[0xc];
    if (uVar23 != uVar12) goto code_r0x00011d2311e8;
code_r0x00011d231a18:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar19[0xf] = 0;
    uVar23 = (uint4)puVar19[8];
    uVar12 = (uint4)puVar19[9];
    if (uVar23 != uVar12) goto code_r0x00011d231288;
code_r0x00011d231a70:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar19[0x10] = 0;
    uVar23 = (uint4)puVar19[9];
    uVar12 = (uint4)puVar19[10];
    if (uVar23 != uVar12) goto code_r0x00011d23133c;
code_r0x00011d231ac8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar19[0x11] = 0;
    uVar23 = (uint4)puVar19[10];
    uVar12 = (uint4)auStack_28[iVar24 + 2];
    if (uVar23 != uVar12) goto code_r0x00011d2313f4;
code_r0x00011d231b24:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar19[0x12] = 0;
    uVar23 = (uint4)*puVar21;
    uVar12 = (uint4)puVar21[1];
    if (uVar23 != uVar12) goto code_r0x00011d2314ac;
code_r0x00011d231b7c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar21[6] = 0;
    uVar23 = (uint4)puVar21[1];
    uVar12 = (uint4)puVar21[2];
    if (uVar23 != uVar12) goto code_r0x00011d231570;
code_r0x00011d231be8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar21[7] = 0;
    uVar23 = (uint4)puVar21[2];
    uVar12 = (uint4)*(uint1 *)(param_2 + iVar24 + 0x106);
    if (uVar23 != uVar12) goto code_r0x00011d23164c;
code_r0x00011d231c58:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    uVar12 = 0;
    puVar20 = puVar19;
  } while( true );
}
