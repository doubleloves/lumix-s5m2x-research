
void F_7FAE30(xunknown8 param_1,int4 param_2,xunknown8 param_3,xunknown8 param_4,int4 param_5,int4 param_6)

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
  uint4 uVar15;
  int4 iVar16;
  int4 iVar17;
  uint8 uVar18;
  xunknown2 *pxVar19;
  uint2 *puVar20;
  uint2 *puVar21;
  int8 unaff_x21;
  uint1 *puVar22;
  int8 unaff_x24;
  uint1 uVar23;
  uint4 uVar24;
  int8 iVar25;
  int8 iVar26;
  xunknown8 *pxStack0000000000000068;
  int8 in_stack_00000078;
  xunknown1 xStack0000000000000086;
  xunknown8 xStack0000000000000088;
  xunknown8 xStack0000000000000090;
  uint2 *in_stack_00000098;
  uint2 *in_stack_000000a0;
  
  if (param_2 == 6) {
    pxStack0000000000000068 = &xStack0000000000000090;
    if (param_5 == 0) {
      if (param_6 == 0) {
        func_0x00011d2629b0(xRam000000011d232c78,7,param_3,pxStack0000000000000068);
        *(char *)(unaff_x21 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfb6c);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232c70,7,param_3,pxStack0000000000000068);
        *(char *)(unaff_x21 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11ae0);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232c68,7,param_3,pxStack0000000000000068);
      *(char *)(unaff_x21 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b20);
    }
  }
  else {
    pxStack0000000000000068 = &xStack0000000000000090;
    if (param_5 == 0) {
      if (param_6 == 0) {
        func_0x00011d2629b0(xRam000000011d232ca8,7,param_3,pxStack0000000000000068);
        *(char *)(unaff_x21 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd3c);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232ca0,7,param_3,pxStack0000000000000068);
        *(char *)(unaff_x21 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11cb0);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232c98,7,param_3,pxStack0000000000000068);
      *(char *)(unaff_x21 + 0xab) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10cf0);
    }
  }
  puVar22 = (uint1 *)(unaff_x21 + 0xb2);
  iVar25 = 0;
  xVar4 = (xunknown1)
          ((uint8)*in_stack_000000a0 * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)*in_stack_00000098 + 0x40000000 >> 0x1f);
  *(xunknown1 *)(unaff_x21 + 0xb2) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xb3) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xb4) = xVar4;
  xVar4 = (xunknown1)
          ((uint8)in_stack_000000a0[1] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[1] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(unaff_x21 + 0xb5) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xb6) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xb7) = xVar4;
  xVar4 = (xunknown1)
          ((uint8)in_stack_000000a0[3] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[3] + 0x40000000 >> 0x1f);
  xStack0000000000000088._4_2_ = CONCAT11(xVar4,xVar4);
  xStack0000000000000088._6_2_ = CONCAT11(xStack0000000000000088._7_1_,xVar4);
  xVar4 = (xunknown1)
          ((uint8)in_stack_000000a0[2] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[2] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(unaff_x21 + 0xb8) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xb9) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xba) = xVar4;
  pxVar19 = (xunknown2 *)(unaff_x21 + 0xac);
  do {
    if ((uint4)*puVar22 == (uint4)puVar22[6]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      xVar11 = 0;
    }
    else {
      uVar12 = (uint4)*(uint1 *)((int8)&xStack0000000000000088 + iVar25 + 4);
      if (puVar22[3] == uVar12) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar24 = (uint4)puVar22[6] - (uint4)*puVar22;
        iVar16 = uVar12 - puVar22[3];
        if (iVar16 < 1) {
          uVar13 = -(uint8)(-uVar24 >> 0x1f);
          uVar18 = uVar13 & 0xffff000000000000 | (uint8)-uVar24 << 0x10;
          iVar26 = (int8)-iVar16;
          if ((int8)uVar13 < 0) {
            iVar17 = 0;
            if (iVar26 != 0) {
              iVar17 = (int4)((int8)(uVar18 - (int8)(int4)((1U - iVar16 >> 1) - 1)) / iVar26);
            }
          }
          else {
            iVar17 = 0;
            if (iVar26 != 0) {
              iVar17 = (int4)((int8)(((uint4)-iVar16 >> 1) + uVar18) / iVar26);
            }
          }
        }
        else {
          uVar13 = -(uint8)(uVar24 >> 0x1f) & 0xffff000000000000 | (uint8)uVar24 << 0x10;
          uVar18 = (uint8)iVar16;
          if ((int8)-(uint8)(uVar24 >> 0x1f) < 0) {
            iVar17 = 0;
            if (uVar18 != 0) {
              iVar17 = (int4)((int8)(uVar13 - (int8)(int4)((iVar16 + 1U >> 1) - 1)) / (int8)uVar18);
            }
          }
          else {
            iVar17 = 0;
            if (uVar18 != 0) {
              iVar17 = (int4)((uVar13 + (int8)(iVar16 >> 1)) / uVar18);
            }
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar17 != 0x7fffffff) {
          func_0x00011d3c1460(iVar17 < 0xfff01);
          xVar11 = 0xf000;
          if (-0x100000 < iVar17) {
            if (0xfff00 < iVar17) {
              iVar17 = 0xfff00;
            }
            xVar11 = (xunknown2)((uint4)(iVar17 + 0x80) >> 8);
          }
          goto code_r0x00011d231010;
        }
      }
      func_0x00011d3c1460(1);
      xVar11 = 0xfff;
    }
code_r0x00011d231010:
    *pxVar19 = xVar11;
    iVar25 = iVar25 + 1;
    puVar22 = puVar22 + 1;
    pxVar19 = pxVar19 + 1;
  } while (iVar25 != 3);
  *(xunknown1 *)(unaff_x21 + 0xaa) = 0;
  iVar25 = unaff_x21 + 0xbc;
  cVar1 = *(char *)(unaff_x24 + 9);
  cVar2 = *(char *)(unaff_x24 + 10);
  iVar3 = *(int2 *)(unaff_x24 + 0x1fa) + -0x100;
  if (1 < (uint1)(*(char *)(unaff_x24 + 8) - 0xfU)) {
    iVar3 = *(int2 *)(unaff_x24 + 0x1fa);
  }
  iVar16 = (int4)iVar3;
  uVar12 = *(uint4 *)(unaff_x24 + 0xa74);
  if (uVar12 == 0xc) {
    if (cVar1 == '\0') {
      if (cVar2 == '\0') {
        func_0x00011d2629b0(xRam000000011d232d08,7,iVar16,pxStack0000000000000068);
        pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
        func_0x00011d22d5e0(xRam000000011d232d10,&xStack0000000000000088,pxStack0000000000000068,iVar25);
      }
      else {
        func_0x00011d2629b0(xRam000000011d232cf8,7,iVar16,pxStack0000000000000068);
        pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
        func_0x00011d22d5e0(xRam000000011d232d00,&xStack0000000000000088,pxStack0000000000000068,iVar25);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d232ce8,7,iVar16,pxStack0000000000000068);
      pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
      func_0x00011d22d5e0(xRam000000011d232cf0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
    }
    goto code_r0x00011d2310c0;
  }
  if (uVar12 < 0xd) {
    if (uVar12 == 9) {
code_r0x00011d2322f4:
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232e28,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232e30,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232e18,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232e20,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232e08,7,iVar16,pxStack0000000000000068);
        pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
        func_0x00011d22d5e0(xRam000000011d232e10,&xStack0000000000000088,pxStack0000000000000068,iVar25);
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
            func_0x00011d2629b0(xRam000000011d232e58,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232e60,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232e48,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232e50,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232e38,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232e40,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        goto code_r0x00011d2310c0;
      }
      if (uVar12 == 0xb) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232cd8,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232ce0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232cc8,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232cd0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232cb8,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232cc0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        goto code_r0x00011d2310c0;
      }
    }
  }
  else {
    if (uVar12 == 0xf) {
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          func_0x00011d2629b0(xRam000000011d232d98,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232da0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        else {
          func_0x00011d2629b0(xRam000000011d232d88,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232d90,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d232d78,7,iVar16,pxStack0000000000000068);
        pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
        func_0x00011d22d5e0(xRam000000011d232d80,&xStack0000000000000088,pxStack0000000000000068,iVar25);
      }
      goto code_r0x00011d2310c0;
    }
    if (uVar12 < 0x10) {
      if (uVar12 == 0xd) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232d38,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232d40,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232d28,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232d30,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232d18,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232d20,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        goto code_r0x00011d2310c0;
      }
      if (uVar12 == 0xe) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232d68,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232d70,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232d58,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232d60,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232d48,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232d50,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        goto code_r0x00011d2310c0;
      }
    }
    else {
      if (uVar12 == 0x10) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232dc8,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232dd0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232db8,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232dc0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232da8,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232db0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        goto code_r0x00011d2310c0;
      }
      if (uVar12 == 0x11) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            func_0x00011d2629b0(xRam000000011d232df8,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232e00,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
          else {
            func_0x00011d2629b0(xRam000000011d232de8,7,iVar16,pxStack0000000000000068);
            pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
            func_0x00011d22d5e0(xRam000000011d232df0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d232dd8,7,iVar16,pxStack0000000000000068);
          pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
          func_0x00011d22d5e0(xRam000000011d232de0,&xStack0000000000000088,pxStack0000000000000068,iVar25);
        }
        goto code_r0x00011d2310c0;
      }
    }
  }
  if (cVar1 == '\0') {
    if (cVar2 == '\0') {
      func_0x00011d2629b0(xRam000000011d232e88,7,iVar16,pxStack0000000000000068);
      pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
      func_0x00011d22d5e0(xRam000000011d232e90,&xStack0000000000000088,pxStack0000000000000068,iVar25);
    }
    else {
      func_0x00011d2629b0(xRam000000011d232e78,7,iVar16,pxStack0000000000000068);
      pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
      func_0x00011d22d5e0(xRam000000011d232e80,&xStack0000000000000088,pxStack0000000000000068,iVar25);
    }
  }
  else {
    func_0x00011d2629b0(xRam000000011d232e68,7,iVar16,pxStack0000000000000068);
    pxStack0000000000000068 = (xunknown8 *)&xStack0000000000000086;
    func_0x00011d22d5e0(xRam000000011d232e70,&xStack0000000000000088,pxStack0000000000000068,iVar25);
  }
code_r0x00011d2310c0:
  puVar22 = (uint1 *)(unaff_x21 + 0xf4);
  iVar25 = 0;
  xVar11 = (xunknown2)
           ((uint8)*in_stack_000000a0 * (uint8)xStack0000000000000090._4_4_ +
            (uint8)(uint4)xStack0000000000000090 * (uint8)*in_stack_00000098 + 0x40000000 >> 0x1f);
  *(xunknown2 *)(unaff_x21 + 0xce) = xVar11;
  xVar5 = (xunknown2)
          ((uint8)in_stack_000000a0[1] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[1] + 0x40000000 >> 0x1f);
  *(xunknown2 *)(unaff_x21 + 0xd0) = xVar5;
  xVar6 = (xunknown2)
          ((uint8)in_stack_000000a0[2] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[2] + 0x40000000 >> 0x1f);
  *(xunknown2 *)(unaff_x21 + 0xd2) = xVar6;
  xVar7 = (xunknown2)
          ((uint8)in_stack_000000a0[3] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[3] + 0x40000000 >> 0x1f);
  *(xunknown2 *)(unaff_x21 + 0xd4) = xVar7;
  xStack0000000000000088._4_2_ =
       (xunknown2)
       ((uint8)in_stack_000000a0[4] * (uint8)xStack0000000000000090._4_4_ +
        (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[4] + 0x40000000 >> 0x1f);
  xVar4 = (xunknown1)
          ((uint8)in_stack_000000a0[5] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[5] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(unaff_x21 + 0xf4) = xVar4;
  xVar8 = (xunknown1)
          ((uint8)in_stack_000000a0[6] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[6] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(unaff_x21 + 0xf5) = xVar8;
  xVar9 = (xunknown1)
          ((uint8)in_stack_000000a0[7] * (uint8)xStack0000000000000090._4_4_ +
           (uint8)(uint4)xStack0000000000000090 * (uint8)in_stack_00000098[7] + 0x40000000 >> 0x1f);
  *(xunknown1 *)(unaff_x21 + 0xf6) = xVar9;
  *(xunknown2 *)(unaff_x21 + 0xd6) = xVar11;
  *(xunknown2 *)(unaff_x21 + 0xd8) = xVar5;
  *(xunknown2 *)(unaff_x21 + 0xda) = xVar6;
  *(xunknown2 *)(unaff_x21 + 0xdc) = xVar7;
  *(xunknown1 *)(unaff_x21 + 0xf7) = xVar4;
  *(xunknown1 *)(unaff_x21 + 0xf8) = xVar8;
  *(xunknown1 *)(unaff_x21 + 0xf9) = xVar9;
  puVar20 = (uint2 *)(unaff_x21 + 0xc0);
  uVar24 = (uint4)*(uint2 *)(unaff_x21 + 0xce);
  uVar12 = (uint4)*(uint2 *)(unaff_x21 + 0xd0);
  xStack0000000000000088._6_2_ = xStack0000000000000088._4_2_;
  if (*(uint2 *)(unaff_x21 + 0xce) == *(uint2 *)(unaff_x21 + 0xd0)) goto code_r0x00011d231a18;
code_r0x00011d2311e8:
  uVar10 = *puVar20;
  uVar13 = (uint8)uVar10;
  if (uVar10 == 0) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar18 = -(uint8)(uVar12 - uVar24 >> 0x1f);
    uVar14 = uVar18 & 0xffff000000000000 | (uint8)(uVar12 - uVar24) << 0x10;
    if ((int8)uVar18 < 0) {
      iVar16 = 0;
      if (uVar13 != 0) {
        iVar16 = (int4)((int8)(uVar14 - (int8)(((int4)(uVar10 + 1) >> 1) + -1)) / (int8)uVar13);
      }
    }
    else {
      iVar16 = 0;
      if (uVar13 != 0) {
        iVar16 = (int4)(((uVar10 >> 1) + uVar14) / uVar13);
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
      goto code_r0x00011d231274;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d231274:
  puVar20[0xf] = uVar10;
  uVar24 = (uint4)puVar20[8];
  uVar12 = (uint4)puVar20[9];
  if (puVar20[8] == puVar20[9]) goto code_r0x00011d231a70;
code_r0x00011d231288:
  if ((uint4)*puVar20 == (uint4)puVar20[1]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar24;
    iVar16 = (uint4)puVar20[1] - (uint4)*puVar20;
    if (iVar16 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar18 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar26 = (int8)-iVar16;
      if ((int8)uVar13 < 0) {
        iVar17 = 0;
        if (iVar26 != 0) {
          iVar17 = (int4)((int8)(uVar18 - (int8)(int4)((1U - iVar16 >> 1) - 1)) / iVar26);
        }
      }
      else {
        iVar17 = 0;
        if (iVar26 != 0) {
          iVar17 = (int4)((int8)(((uint4)-iVar16 >> 1) + uVar18) / iVar26);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar18 = (uint8)iVar16;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        iVar17 = 0;
        if (uVar18 != 0) {
          iVar17 = (int4)((int8)(uVar13 - (int8)(int4)((iVar16 + 1U >> 1) - 1)) / (int8)uVar18);
        }
      }
      else {
        iVar17 = 0;
        if (uVar18 != 0) {
          iVar17 = (int4)((uVar13 + (int8)(iVar16 >> 1)) / uVar18);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar17 != 0x7fffffff) {
      func_0x00011d3c1460(iVar17 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar17) {
        if (0xfff80 < iVar17) {
          iVar17 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar17 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d231328;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d231328:
  puVar20[0x10] = uVar10;
  uVar24 = (uint4)puVar20[9];
  uVar12 = (uint4)puVar20[10];
  if (puVar20[9] == puVar20[10]) goto code_r0x00011d231ac8;
code_r0x00011d23133c:
  if ((uint4)puVar20[1] == (uint4)puVar20[2]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar24;
    iVar16 = (uint4)puVar20[2] - (uint4)puVar20[1];
    if (iVar16 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar18 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar26 = (int8)-iVar16;
      if ((int8)uVar13 < 0) {
        iVar17 = 0;
        if (iVar26 != 0) {
          iVar17 = (int4)((int8)(uVar18 - (int8)(int4)((1U - iVar16 >> 1) - 1)) / iVar26);
        }
      }
      else {
        iVar17 = 0;
        if (iVar26 != 0) {
          iVar17 = (int4)((int8)(((uint4)-iVar16 >> 1) + uVar18) / iVar26);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar18 = (uint8)iVar16;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        iVar17 = 0;
        if (uVar18 != 0) {
          iVar17 = (int4)((int8)(uVar13 - (int8)(int4)((iVar16 + 1U >> 1) - 1)) / (int8)uVar18);
        }
      }
      else {
        iVar17 = 0;
        if (uVar18 != 0) {
          iVar17 = (int4)((uVar13 + (int8)(iVar16 >> 1)) / uVar18);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar17 != 0x7fffffff) {
      func_0x00011d3c1460(iVar17 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar17) {
        if (0xfff80 < iVar17) {
          iVar17 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar17 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d2313dc;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d2313dc:
  puVar20[0x11] = uVar10;
  uVar24 = (uint4)puVar20[10];
  uVar10 = *(uint2 *)((int8)&xStack0000000000000088 + iVar25 * 2 + 4);
  uVar12 = (uint4)uVar10;
  if (puVar20[10] == uVar10) goto code_r0x00011d231b24;
code_r0x00011d2313f4:
  uVar15 = (uint4)*(uint2 *)((int8)&xStack0000000000000088 + iVar25 * 2);
  if (puVar20[2] == uVar15) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar24;
    iVar16 = uVar15 - puVar20[2];
    if (iVar16 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar18 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar26 = (int8)-iVar16;
      if ((int8)uVar13 < 0) {
        iVar17 = 0;
        if (iVar26 != 0) {
          iVar17 = (int4)((int8)(uVar18 - (int8)(int4)((1U - iVar16 >> 1) - 1)) / iVar26);
        }
      }
      else {
        iVar17 = 0;
        if (iVar26 != 0) {
          iVar17 = (int4)((int8)(((uint4)-iVar16 >> 1) + uVar18) / iVar26);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar18 = (uint8)iVar16;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        iVar17 = 0;
        if (uVar18 != 0) {
          iVar17 = (int4)((int8)(uVar13 - (int8)(int4)((iVar16 + 1U >> 1) - 1)) / (int8)uVar18);
        }
      }
      else {
        iVar17 = 0;
        if (uVar18 != 0) {
          iVar17 = (int4)((uVar13 + (int8)(iVar16 >> 1)) / uVar18);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar17 != 0x7fffffff) {
      func_0x00011d3c1460(iVar17 < 0xfff81);
      uVar10 = 0xe000;
      if (-0x100000 < iVar17) {
        if (0xfff80 < iVar17) {
          iVar17 = 0xfff80;
        }
        uVar10 = (uint2)(((uint8)(iVar17 + 0x40) << 0x29) >> 0x30);
      }
      goto code_r0x00011d231498;
    }
  }
  func_0x00011d3c1460(1);
  uVar10 = 0x1fff;
code_r0x00011d231498:
  puVar20[0x12] = uVar10;
  uVar24 = (uint4)*puVar22;
  uVar12 = (uint4)puVar22[1];
  if (*puVar22 == puVar22[1]) goto code_r0x00011d231b7c;
code_r0x00011d2314ac:
  uVar23 = puVar22[0xd];
  uVar13 = (uint8)uVar23;
  if (uVar23 == 0) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar18 = -(uint8)(uVar12 - uVar24 >> 0x1f);
    uVar14 = uVar18 & 0xffff000000000000 | (uint8)(uVar12 - uVar24) << 0x10;
    if ((int8)uVar18 < 0) {
      uVar12 = 0;
      if (uVar13 != 0) {
        uVar12 = (uint4)((int8)(uVar14 - (int8)(((int4)(uVar23 + 1) >> 1) + -1)) / (int8)uVar13);
      }
    }
    else {
      uVar12 = 0;
      if (uVar13 != 0) {
        uVar12 = (uint4)(((uVar23 >> 1) + uVar14) / uVar13);
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar12 >> 0x1f);
    if (uVar12 != 0x7fffffff) {
      func_0x00011d3c1460((int4)(uVar12 + 0x800) >> 0xc < 0x100);
      if ((int4)uVar12 < 1) {
        uVar23 = 0;
      }
      else {
        if (0xff000 < (int4)uVar12) {
          uVar12 = 0xff000;
        }
        uVar23 = (uint1)(uVar12 + 0x800 >> 0xc);
      }
      goto code_r0x00011d23155c;
    }
  }
  func_0x00011d3c1460(1);
  uVar23 = 0xff;
code_r0x00011d23155c:
  puVar22[6] = uVar23;
  uVar24 = (uint4)puVar22[1];
  uVar12 = (uint4)puVar22[2];
  if (puVar22[1] == puVar22[2]) goto code_r0x00011d231be8;
code_r0x00011d231570:
  if ((uint4)puVar22[0xd] == (uint4)puVar22[0xe]) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar24;
    iVar16 = (uint4)puVar22[0xe] - (uint4)puVar22[0xd];
    if (iVar16 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar18 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar26 = (int8)-iVar16;
      if ((int8)uVar13 < 0) {
        uVar12 = 0;
        if (iVar26 != 0) {
          uVar12 = (uint4)((int8)(uVar18 - (int8)(int4)((1U - iVar16 >> 1) - 1)) / iVar26);
        }
      }
      else {
        uVar12 = 0;
        if (iVar26 != 0) {
          uVar12 = (uint4)((int8)(((uint4)-iVar16 >> 1) + uVar18) / iVar26);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar18 = (uint8)iVar16;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        uVar12 = 0;
        if (uVar18 != 0) {
          uVar12 = (uint4)((int8)(uVar13 - (int8)(int4)((iVar16 + 1U >> 1) - 1)) / (int8)uVar18);
        }
      }
      else {
        uVar12 = 0;
        if (uVar18 != 0) {
          uVar12 = (uint4)((uVar13 + (int8)(iVar16 >> 1)) / uVar18);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar12 >> 0x1f);
    if (uVar12 != 0x7fffffff) {
      func_0x00011d3c1460((int4)(uVar12 + 0x800) >> 0xc < 0x100);
      if ((int4)uVar12 < 1) {
        uVar23 = 0;
      }
      else {
        if (0xff000 < (int4)uVar12) {
          uVar12 = 0xff000;
        }
        uVar23 = (uint1)(uVar12 + 0x800 >> 0xc);
      }
      goto code_r0x00011d231634;
    }
  }
  func_0x00011d3c1460(1);
  uVar23 = 0xff;
code_r0x00011d231634:
  puVar22[7] = uVar23;
  uVar24 = (uint4)puVar22[2];
  uVar23 = *(uint1 *)(unaff_x21 + iVar25 + 0x106);
  uVar12 = (uint4)uVar23;
  if (puVar22[2] == uVar23) goto code_r0x00011d231c58;
code_r0x00011d23164c:
  puVar21 = puVar20;
  if ((uint4)puVar22[0xe] == (uint4)*(uint1 *)((int8)pxStack0000000000000068 + iVar25)) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar12 = uVar12 - uVar24;
    iVar16 = (uint4)*(uint1 *)((int8)pxStack0000000000000068 + iVar25) - (uint4)puVar22[0xe];
    if (iVar16 < 1) {
      uVar13 = -(uint8)(-uVar12 >> 0x1f);
      uVar18 = uVar13 & 0xffff000000000000 | (uint8)-uVar12 << 0x10;
      iVar26 = (int8)-iVar16;
      if ((int8)uVar13 < 0) {
        uVar12 = 0;
        if (iVar26 != 0) {
          uVar12 = (uint4)((int8)(uVar18 - (int8)(int4)((1U - iVar16 >> 1) - 1)) / iVar26);
        }
      }
      else {
        uVar12 = 0;
        if (iVar26 != 0) {
          uVar12 = (uint4)((int8)(((uint4)-iVar16 >> 1) + uVar18) / iVar26);
        }
      }
    }
    else {
      uVar13 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
      uVar18 = (uint8)iVar16;
      if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
        uVar12 = 0;
        if (uVar18 != 0) {
          uVar12 = (uint4)((int8)(uVar13 - (int8)(int4)((iVar16 + 1U >> 1) - 1)) / (int8)uVar18);
        }
      }
      else {
        uVar12 = 0;
        if (uVar18 != 0) {
          uVar12 = (uint4)((uVar13 + (int8)(iVar16 >> 1)) / uVar18);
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
    puVar22[8] = (uint1)uVar12;
    puVar20 = puVar21 + 4;
    puVar22 = puVar22 + 3;
    if (iVar25 != 0) {
      *(xunknown2 *)(unaff_x21 + 0xf0) = 0;
      cVar1 = *(char *)(unaff_x24 + 9);
      cVar2 = *(char *)(unaff_x24 + 10);
      uVar12 = *(uint4 *)(unaff_x24 + 0xa74);
      if (uVar12 == 0xc) {
        if (cVar1 == '\0') {
          if (cVar2 == '\0') {
            *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc2e);
          }
          else {
            *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11ba2);
          }
        }
        else {
          *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10be2);
        }
        goto code_r0x00011d231778;
      }
      if (uVar12 < 0xd) {
        if (uVar12 == 9) {
code_r0x00011d2323d0:
          if (cVar1 == '\0') {
            if (cVar2 == '\0') {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfb90);
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b04);
            }
          }
          else {
            *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b44);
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
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfbca);
              }
              else {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b3e);
              }
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10b7e);
            }
            goto code_r0x00011d231778;
          }
          if (uVar12 == 0xb) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfbfc);
              }
              else {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11b70);
              }
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10bb0);
            }
            goto code_r0x00011d231778;
          }
        }
      }
      else {
        if (uVar12 == 0xf) {
          if (cVar1 == '\0') {
            if (cVar2 == '\0') {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfcc4);
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c38);
            }
          }
          else {
            *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c78);
          }
          goto code_r0x00011d231778;
        }
        if (uVar12 < 0x10) {
          if (uVar12 == 0xd) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc60);
              }
              else {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11bd4);
              }
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c14);
            }
            goto code_r0x00011d231778;
          }
          if (uVar12 == 0xe) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfc92);
              }
              else {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c06);
              }
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10c46);
            }
            goto code_r0x00011d231778;
          }
        }
        else {
          if (uVar12 == 0x10) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfcf6);
              }
              else {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c6a);
              }
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10caa);
            }
            goto code_r0x00011d231778;
          }
          if (uVar12 == 0x11) {
            if (cVar1 == '\0') {
              if (cVar2 == '\0') {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd28);
              }
              else {
                *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11c9c);
              }
            }
            else {
              *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10cdc);
            }
            goto code_r0x00011d231778;
          }
        }
      }
      if (cVar1 == '\0') {
        if (cVar2 == '\0') {
          *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0xfd5a);
        }
        else {
          *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x11cce);
        }
      }
      else {
        *(char *)(unaff_x21 + 0x108) = (char)*(xunknown2 *)(iRam000000011d232bc0 + 0x10d0e);
      }
code_r0x00011d231778:
      *(xunknown4 *)(unaff_x21 + 0x10c) = 0xca6b1b0b;
      *(xunknown4 *)(unaff_x21 + 0x110) = 0x4af0f22a;
      *(xunknown4 *)(unaff_x21 + 0x114) = 0x45d58dfa;
      *(xunknown4 *)(unaff_x21 + 0x118) = 0x9c19570b;
      if (*(uint4 *)(unaff_x24 + 0xa74) == 8 || *(uint4 *)(unaff_x24 + 0xa74) < 6) {
        xVar11 = *(xunknown2 *)(iRam000000011d232bc0 + 0xfd58);
      }
      else {
        xVar11 = *(xunknown2 *)(iRam000000011d232bc0 + 0xfb88);
      }
      *(xunknown2 *)(in_stack_00000078 + 0x98) = xVar11;
      iVar25 = iRam000000011d232bc0;
      *(xunknown2 *)(in_stack_00000078 + 0x9a) = *(xunknown2 *)(iRam000000011d232bc0 + 0xfb8a);
      *(xunknown2 *)(in_stack_00000078 + 0x9c) = *(xunknown2 *)(iVar25 + 0xfb8c);
      *(xunknown2 *)(in_stack_00000078 + 0x9e) = *(xunknown2 *)(iVar25 + 0xfb8e);
      return;
    }
    iVar25 = 1;
    uVar24 = (uint4)puVar21[0xb];
    uVar12 = (uint4)puVar21[0xc];
    if (uVar24 != uVar12) goto code_r0x00011d2311e8;
code_r0x00011d231a18:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar20[0xf] = 0;
    uVar24 = (uint4)puVar20[8];
    uVar12 = (uint4)puVar20[9];
    if (uVar24 != uVar12) goto code_r0x00011d231288;
code_r0x00011d231a70:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar20[0x10] = 0;
    uVar24 = (uint4)puVar20[9];
    uVar12 = (uint4)puVar20[10];
    if (uVar24 != uVar12) goto code_r0x00011d23133c;
code_r0x00011d231ac8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar20[0x11] = 0;
    uVar24 = (uint4)puVar20[10];
    uVar12 = (uint4)*(uint2 *)((int8)&xStack0000000000000088 + iVar25 * 2 + 4);
    if (uVar24 != uVar12) goto code_r0x00011d2313f4;
code_r0x00011d231b24:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar20[0x12] = 0;
    uVar24 = (uint4)*puVar22;
    uVar12 = (uint4)puVar22[1];
    if (uVar24 != uVar12) goto code_r0x00011d2314ac;
code_r0x00011d231b7c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar22[6] = 0;
    uVar24 = (uint4)puVar22[1];
    uVar12 = (uint4)puVar22[2];
    if (uVar24 != uVar12) goto code_r0x00011d231570;
code_r0x00011d231be8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    puVar22[7] = 0;
    uVar24 = (uint4)puVar22[2];
    uVar12 = (uint4)*(uint1 *)(unaff_x21 + iVar25 + 0x106);
    if (uVar24 != uVar12) goto code_r0x00011d23164c;
code_r0x00011d231c58:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    uVar12 = 0;
    puVar21 = puVar20;
  } while( true );
}
