
void F_443870(void)

{
  int2 iVar1;
  int2 iVar2;
  uint1 uVar3;
  int2 iVar4;
  uint2 uVar5;
  uint2 uVar6;
  int2 iVar7;
  xunknown8 xVar8;
  char *pcVar9;
  char cVar10;
  xunknown4 xVar11;
  uint4 uVar12;
  xunknown4 xVar13;
  int4 iVar14;
  uint4 uVar15;
  int4 *piVar16;
  xunknown2 xVar17;
  uint2 uVar18;
  int4 iVar19;
  uint8 uVar20;
  xunknown2 xVar21;
  int4 iVar22;
  uint8 uVar23;
  int8 iVar24;
  int4 *piVar25;
  int4 iVar26;
  char cVar27;
  char cVar28;
  char cVar29;
  char cVar30;
  int4 unaff_w19;
  uint4 uVar31;
  uint8 uVar32;
  int4 iVar33;
  int8 unaff_x21;
  int8 iVar34;
  int4 iVar35;
  uint8 uVar36;
  uint4 uVar37;
  int2 *unaff_x25;
  int4 iVar38;
  int8 unaff_x27;
  int8 in_stack_00000090;
  xunknown4 xStack000000000000009c;
  int4 *in_stack_000000a0;
  uint4 uStack00000000000000ac;
  uint4 uStack00000000000000b0;
  uint4 uStack00000000000000b4;
  xunknown8 *pxStack00000000000000b8;
  xunknown8 *pxStack00000000000000c0;
  uint4 uStack00000000000000c8;
  xunknown2 xStack00000000000000dc;
  int4 *in_stack_000000e0;
  xunknown4 xStack00000000000000ec;
  xunknown8 xStack00000000000000f8;
  xunknown8 xStack0000000000000100;
  xunknown4 xStack0000000000000108;
  xunknown4 xStack000000000000010c;
  int4 iStack0000000000000110;
  xunknown4 xStack0000000000000114;
  xunknown4 xStack0000000000000118;
  xunknown4 xStack000000000000011c;
  xunknown8 xStack0000000000000120;
  xunknown4 xStack0000000000000128;
  xunknown4 xStack000000000000012c;
  xunknown4 xStack0000000000000130;
  xunknown4 xStack0000000000000134;
  int4 iStack0000000000000138;
  xunknown4 xStack000000000000013c;
  xunknown4 in_stack_00000140;
  uint4 uStack0000000000000144;
  uint4 in_stack_00000148;
  uint4 uStack000000000000014c;
  uint4 uStack0000000000000150;
  int2 iStack0000000000000154;
  uint2 uStack0000000000000156;
  int2 in_stack_00000158;
  int4 iStack000000000000015c;
  uint4 uStack0000000000000160;
  uint4 uStack0000000000000164;
  uint4 uStack0000000000000168;
  uint4 uStack000000000000016c;
  xunknown8 xStack0000000000000170;
  xunknown8 xStack0000000000000178;
  xunknown4 xStack00000000000001b0;
  xunknown4 xStack00000000000001b4;
  xunknown4 xStack00000000000001b8;
  xunknown4 xStack00000000000001bc;
  xunknown8 xStack00000000000001c0;
  xunknown8 xStack00000000000001c8;
  int4 iStack00000000000001d0;
  int4 iStack00000000000001d4;
  xunknown4 xStack00000000000001d8;
  int4 iStack00000000000001dc;
  xunknown8 in_stack_000001e0;
  int4 iStack00000000000001e8;
  xunknown4 xStack00000000000001ec;
  xunknown1 xStack00000000000001f0;
  int8 in_stack_00000240;
  uint4 in_stack_00000248;
  uint4 in_stack_0000024c;
  uint2 in_stack_00000250;
  int2 in_stack_00000252;
  int4 in_stack_00000254;
  int4 in_stack_00000258;
  int4 iStack_7ffffffc;
  xunknown8 axStack_7ffffff8 [268435455];
  
  unaff_x25[0x1e4] = -1;
  unaff_x25[0x1e5] = 0x7fff;
  *(int4 *)(unaff_x21 + 4) = 0x6b0 - (int4)((uint8)((int8)unaff_w19 * 0x7fffffff + 0x8000) >> 0x10);
  *(xunknown4 *)(unaff_x21 + 8) = 0x80000000;
  *(xunknown4 *)(unaff_x21 + 0xc) = 0x7fffffff;
  xVar8 = xRam000000011ce7ada0;
  iVar14 = *(int4 *)(unaff_x27 + 0x14);
  iVar38 = *(int4 *)(unaff_x27 + 0x1c);
  func_0x00011d3c1440(1,xRam000000011ce7ada0,0x124);
  func_0x00011d3c1440(1,xVar8,0x125);
  func_0x00011d3c1440(unaff_x25 != (int2 *)0xfffffffffffffc28,xVar8,0x126);
  if (iVar14 == iVar38) {
    uVar32 = 0x7fffffff;
    iVar22 = 0x7fffffff;
  }
  else {
    iVar38 = iVar38 - iVar14;
    if (iVar38 < 1) {
      iVar22 = 0;
      if ((int8)-iVar38 != 0) {
        iVar22 = (int4)((-0x1900000 - (int8)(int4)((1U - iVar38 >> 1) - 1)) / (int8)-iVar38);
      }
      uVar32 = (uint8)iVar22;
    }
    else {
      uVar32 = 0;
      if ((int8)iVar38 != 0) {
        uVar32 = ((int8)(iVar38 >> 1) + 0x1900000U) / (uint8)(int8)iVar38;
      }
      iVar22 = (int4)uVar32;
    }
  }
  uVar36 = 0;
  uVar15 = 0;
  iVar38 = 0;
  *(int4 *)(unaff_x25 + 0x1ec) = iVar22;
  *(int4 *)(unaff_x25 + 0x1ee) = 0x6b0 - (int4)((int8)iVar14 * uVar32 + 0x8000 >> 0x10);
  unaff_x25[0x1f0] = 0;
  unaff_x25[0x1f1] = -0x8000;
  unaff_x25[0x1f2] = -1;
  iVar24 = iRam000000011ce7ada8;
  unaff_x25[499] = 0x7fff;
  xVar11 = func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),*(xunknown2 *)(iRam000000011ce7ada8 + 0x836));
  *(xunknown4 *)(unaff_x25 + 500) = xVar11;
  *(uint4 *)(unaff_x25 + 0x1f6) = (uint4)*(uint2 *)(iVar24 + 0x860);
  *(uint4 *)(unaff_x25 + 0x1f8) = (uint4)*(uint2 *)(iVar24 + 0x862);
  *(uint4 *)(unaff_x25 + 0x1fa) = (uint4)*(uint2 *)(iVar24 + 0x864);
  xVar11 = *(xunknown4 *)(unaff_x27 + 8);
  iVar34 = *(int8 *)(unaff_x27 + 0x28);
  xStack000000000000009c = func_0x00011cd50040(xVar11,*(xunknown2 *)(iVar24 + 0x834));
  uVar12 = func_0x00011cd50040(xVar11,*(xunknown2 *)(iVar24 + 0x838));
  pcVar9 = pcRam000000011ce7adb0;
  do {
    while( true ) {
      uVar31 = *(uint4 *)(iVar34 + uVar36 * 4) >> 4 & 0xffff;
      if (uVar12 <= uVar31) {
        iVar38 = iVar38 + 1;
      }
      uVar15 = uVar15 + uVar31;
      if ((*pcVar9 == '\0') || ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) == 0)) break;
      func_0x00011d130240(xRam000000011ce7adc8,xRam000000011ce7adc0,0x30d,uVar36 & 0xffffffff);
      uVar36 = uVar36 + 1;
      if (uVar36 == 0x90) goto code_r0x00011ce79a1c;
    }
    uVar36 = uVar36 + 1;
  } while (uVar36 != 0x90);
code_r0x00011ce79a1c:
  xVar13 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011ce7ada8 + 0x880),
                               *(xunknown2 *)(iRam000000011ce7ada8 + 0x882),xStack000000000000009c,uVar12,iVar38);
  uVar32 = (uint8)uVar15 * 0xe38e39 + 0x40000000 >> 0x1f;
  cVar10 = *pcRam000000011ce7adb0;
  *(xunknown4 *)(unaff_x25 + 0x1fc) = xVar13;
  xStack00000000000000ec = (xunknown4)uVar32;
  in_stack_00000140 = xStack00000000000000ec;
  if ((cVar10 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7add0,xRam000000011ce7adc0,0x317,xVar13,uVar32,xVar11,xStack000000000000009c,
                        uVar12);
  }
  xVar11 = *(xunknown4 *)(unaff_x27 + 8);
  uStack00000000000000b0 = func_0x00011cd50040(xVar11,*(xunknown2 *)(iRam000000011ce7ada8 + 0x83a));
  uStack0000000000000144 = uStack00000000000000b0;
  uStack00000000000000b4 = func_0x00011cd50040(xVar11,0xffffff00);
  in_stack_00000148 = uStack00000000000000b4;
  uStack00000000000000c8 = func_0x00011cd50040(uVar32,0xffffff00);
  uStack000000000000014c = uStack00000000000000c8;
  uStack0000000000000150 = func_0x00011cd50040(uVar32,0x100);
  cVar10 = *(char *)(unaff_x27 + 4);
  if (cVar10 != '\0') {
    uStack0000000000000160 =
         func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),0xb00 - (uint4)*(uint2 *)(unaff_x27 + 2));
    uStack0000000000000164 =
         func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),0x1200 - (uint4)*(uint2 *)(unaff_x27 + 2));
    uStack0000000000000168 =
         func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),0xb00 - (uint4)*(uint2 *)(unaff_x27 + 2));
    uStack000000000000016c =
         func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),0x1200 - (uint4)*(uint2 *)(unaff_x27 + 2));
    xVar8 = xRam000000011ce7ada0;
    xStack0000000000000120._4_4_ = 0;
    xStack000000000000012c = 0x10000;
    xStack0000000000000134 = 0x10000;
    uVar32 = (uint8)*(uint4 *)(unaff_x27 + 8);
    xStack0000000000000120._0_4_ = (uint4)(uVar32 * 0x4000 + 0x8000 >> 0x10);
    xStack0000000000000128 = (xunknown4)(uVar32 * 0xb4fe + 0x8000 >> 0x10);
    iStack0000000000000138 = *(uint4 *)(unaff_x27 + 8) << 2;
    xStack0000000000000130 = (xunknown4)(uVar32 * 0x169fc + 0x8000 >> 0x10);
    xStack000000000000013c = 0x20000;
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x140);
    func_0x00011d3c1440(1,xVar8,0x141);
    func_0x00011d3c1440(1,xVar8,0x142);
    xVar8 = xRam000000011ce7ada0;
    iVar24 = 0;
    piVar16 = (int4 *)&xStack0000000000000120;
    do {
      do {
        piVar25 = piVar16;
        iVar24 = iVar24 + 1;
        piVar16 = piVar25 + 2;
      } while (iVar24 == 0);
      if ((int4)iVar24 == 4) break;
      iVar19 = 0;
      iVar14 = *piVar25;
      iVar38 = *piVar16;
      iVar22 = piVar25[3];
      if (piVar25[1] != iVar22) {
        if (iVar14 == iVar38) {
          iVar22 = iVar22 - (int4)((uint8)((int8)iVar14 * 0x7fffffff + 0x8000) >> 0x10);
          iVar19 = 0x7fffffff;
        }
        else {
          uVar15 = iVar22 - piVar25[1];
          iVar26 = iVar38 - iVar14;
          if (iVar26 < 1) {
            uVar32 = -(uint8)(-uVar15 >> 0x1f);
            uVar12 = -iVar26;
            if ((int8)uVar32 < 0) {
              uVar36 = -(int8)(int4)((1U - iVar26 >> 1) - 1);
            }
            else {
              uVar36 = (uint8)(uVar12 >> 1);
            }
            iVar19 = 0;
            if ((int8)(int4)uVar12 != 0) {
              iVar19 = (int4)((int8)(uVar36 + (uVar32 & 0xffff000000000000 | (uint8)-uVar15 << 0x10)) /
                             (int8)(int4)uVar12);
            }
            iVar22 = iVar22 - (int4)((uint8)((int8)iVar19 * (int8)iVar38 + 0x8000) >> 0x10);
          }
          else {
            uVar32 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
            uVar36 = (uint8)iVar26;
            if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
              iVar19 = 0;
              if (uVar36 != 0) {
                iVar19 = (int4)((int8)(uVar32 - (int8)(int4)((iVar26 + 1U >> 1) - 1)) / (int8)uVar36);
              }
              iVar22 = iVar22 - (int4)((uint8)((int8)iVar19 * (int8)iVar38 + 0x8000) >> 0x10);
            }
            else {
              iVar19 = 0;
              if (uVar36 != 0) {
                iVar19 = (int4)((uVar32 + (int8)(iVar26 >> 1)) / uVar36);
              }
              iVar22 = iVar22 - (int4)((uint8)((int8)iVar19 * (int8)iVar38 + 0x8000) >> 0x10);
            }
          }
        }
      }
      *(uint8 *)((int8)register0x00000008 + iVar24 * 0x10 + 0x1f8) = CONCAT44(iVar38,iVar14);
      *(uint8 *)(&xStack00000000000001f0 + iVar24 * 0x10) = CONCAT44(iVar22,iVar19);
    } while ((int4)iVar24 != 4);
    uVar32 = (uint8)*(uint4 *)(unaff_x27 + 8);
    iStack0000000000000110 = *(uint4 *)(unaff_x27 + 8) << 1;
    uVar15 = (uint4)(uVar32 * 0x5aa0 + 0x8000 >> 0x10);
    xStack0000000000000100._4_4_ = 0;
    xStack000000000000011c = 0;
    xStack0000000000000108 = (xunknown4)(uVar32 * 0x8000 + 0x8000 >> 0x10);
    xStack000000000000010c = 0x10000;
    xStack0000000000000114 = 0x10000;
    xStack0000000000000118 = (xunknown4)(uVar32 * 0x2d3f8 + 0x8000 >> 0x10);
    xStack0000000000000100._0_4_ = uVar15;
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x140);
    func_0x00011d3c1440(1,xVar8,0x141);
    func_0x00011d3c1440(1,xVar8,0x142);
    xVar8 = xRam000000011ce7ada0;
    piVar16 = (int4 *)&xStack0000000000000100;
    iVar24 = 0;
code_r0x00011ce7a6cc:
    xStack0000000000000170 = 0;
    xStack0000000000000178._0_4_ = 0x80000000;
    xStack0000000000000178._4_4_ = uVar15;
    piVar25 = piVar16;
code_r0x00011ce7a6d8:
    iVar24 = iVar24 + 1;
    piVar16 = piVar25 + 2;
    if (iVar24 != 0) {
      if ((int4)iVar24 != 4) goto code_r0x00011ce7a6ec;
      xStack00000000000001b0 = 0;
      xStack00000000000001b4 = xStack000000000000011c;
      xStack00000000000001b8 = xStack0000000000000118;
      xStack00000000000001bc = 0x7fffffff;
      goto code_r0x00011ce7a784;
    }
    goto code_r0x00011ce7a6cc;
  }
  uStack00000000000000ac = 0;
  _xStack00000000000000dc = 0;
  in_stack_00000252 = 0;
  iVar1 = 0;
  iVar2 = 0;
  goto code_r0x00011ce79b24;
code_r0x00011ce7a6ec:
  iVar19 = 0;
  iVar14 = *piVar25;
  iVar38 = *piVar16;
  iVar22 = piVar25[3];
  if (piVar25[1] != iVar22) {
    if (iVar14 == iVar38) {
      iVar22 = iVar22 - (int4)((uint8)((int8)iVar14 * 0x7fffffff + 0x8000) >> 0x10);
      iVar19 = 0x7fffffff;
    }
    else {
      uVar12 = iVar22 - piVar25[1];
      iVar26 = iVar38 - iVar14;
      if (iVar26 < 1) {
        uVar32 = -(uint8)(-uVar12 >> 0x1f);
        uVar31 = -iVar26;
        if ((int8)uVar32 < 0) {
          uVar36 = -(int8)(int4)((1U - iVar26 >> 1) - 1);
        }
        else {
          uVar36 = (uint8)(uVar31 >> 1);
        }
        iVar19 = 0;
        if ((int8)(int4)uVar31 != 0) {
          iVar19 = (int4)((int8)(uVar36 + (uVar32 & 0xffff000000000000 | (uint8)-uVar12 << 0x10)) / (int8)(int4)uVar31
                         );
        }
        iVar22 = iVar22 - (int4)((uint8)((int8)iVar19 * (int8)iVar38 + 0x8000) >> 0x10);
      }
      else {
        uVar32 = -(uint8)(uVar12 >> 0x1f) & 0xffff000000000000 | (uint8)uVar12 << 0x10;
        uVar36 = (uint8)iVar26;
        if ((int8)-(uint8)(uVar12 >> 0x1f) < 0) {
          iVar19 = 0;
          if (uVar36 != 0) {
            iVar19 = (int4)((int8)(uVar32 - (int8)(int4)((iVar26 + 1U >> 1) - 1)) / (int8)uVar36);
          }
          iVar22 = iVar22 - (int4)((uint8)((int8)iVar19 * (int8)iVar38 + 0x8000) >> 0x10);
        }
        else {
          iVar19 = 0;
          if (uVar36 != 0) {
            iVar19 = (int4)((uVar32 + (int8)(iVar26 >> 1)) / uVar36);
          }
          iVar22 = iVar22 - (int4)((uint8)((int8)iVar19 * (int8)iVar38 + 0x8000) >> 0x10);
        }
      }
    }
  }
  (&xStack0000000000000178)[iVar24 * 2] = CONCAT44(iVar38,iVar14);
  (&xStack0000000000000170)[iVar24 * 2] = CONCAT44(iVar22,iVar19);
  piVar25 = piVar16;
  if ((int4)iVar24 == 4) {
code_r0x00011ce7a784:
    uVar23 = (uint8)*(uint4 *)(unaff_x27 + 8) * 0xb44 + 0x8000;
    uVar36 = (uint8)*(uint4 *)(unaff_x27 + 8) * 0x2d0e + 0x8000;
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x140);
    func_0x00011d3c1440(1,xVar8,0x141);
    func_0x00011d3c1440(1,xVar8,0x142);
    iVar33 = (int4)(uVar36 >> 0x10);
    iVar35 = (int4)(uVar23 >> 0x10);
    iVar19 = iVar33 - iVar35;
    iVar14 = -iVar19;
    iVar24 = 0;
    cVar27 = '\0';
    cVar28 = '\0';
    cVar29 = '\0';
    cVar30 = '\0';
    uVar32 = _xStack00000000000001d8 & 0xffffffff;
    iVar22 = iStack00000000000001d0;
    iVar38 = iStack00000000000001d4;
    iVar26 = iStack00000000000001dc;
    goto code_r0x00011ce7a8a8;
  }
  goto code_r0x00011ce7a6d8;
code_r0x00011ce7a8a8:
  do {
    iVar24 = iVar24 + 1;
  } while (iVar24 == 0);
  if ((int4)iVar24 == 2) {
    if (cVar10 != '\0') {
      xStack00000000000001c0._0_4_ = 0;
      xStack00000000000001c0._4_4_ = 0x20000;
      xStack00000000000001c8._0_4_ = 0x80000000;
      xStack00000000000001c8._4_4_ = iVar35;
    }
    if (cVar30 != '\0') {
      _iStack00000000000001d0 = CONCAT44(iStack00000000000001d4,iVar22);
    }
    if (cVar29 != '\0') {
      _iStack00000000000001d0 = CONCAT44(iVar38,iStack00000000000001d0);
    }
    if (cVar28 != '\0') {
      _xStack00000000000001d8 = CONCAT44(iStack00000000000001dc,(int4)uVar32);
    }
    if (cVar27 != '\0') {
      _xStack00000000000001d8 = CONCAT44(iVar26,xStack00000000000001d8);
    }
    in_stack_000001e0 = 0;
    xStack00000000000001ec = 0x7fffffff;
    iStack00000000000001e8 = iVar33;
    goto code_r0x00011ce7acd0;
  }
  if (iVar35 == iVar33) {
    iVar34 = 0x7fffffff;
    iVar22 = 0x7fffffff;
  }
  else if (iVar19 < 1) {
    iVar22 = 0;
    if ((int8)iVar14 != 0) {
      iVar22 = (int4)(((int8)(iVar14 / 2) + 0x200000000U) / (uint8)(int8)iVar14);
    }
    iVar34 = (int8)iVar22;
  }
  else {
    iVar22 = 0;
    if ((int8)iVar19 != 0) {
      iVar22 = (int4)((-0x200000000 - (int8)((iVar19 + 1) / 2 + -1)) / (int8)iVar19);
    }
    iVar34 = (int8)iVar22;
  }
  iVar38 = -(int4)((uVar36 >> 0x10) * iVar34 + 0x8000 >> 0x10);
  if ((int4)iVar24 != 2) {
    uVar32 = uVar23 >> 0x10;
    iVar26 = iVar33;
    cVar27 = cVar10;
    cVar28 = cVar10;
    cVar29 = cVar10;
    cVar30 = cVar10;
    goto code_r0x00011ce7a8a8;
  }
  if (cVar10 != '\0') {
    xStack00000000000001c0._0_4_ = 0;
    xStack00000000000001c0._4_4_ = 0x20000;
    xStack00000000000001c8._0_4_ = 0x80000000;
    xStack00000000000001c8._4_4_ = iVar35;
  }
  _iStack00000000000001d0 = CONCAT44(iVar38,iVar22);
  _xStack00000000000001d8 = CONCAT44(iVar33,iVar35);
code_r0x00011ce7acd0:
  if (*(uint1 *)(unaff_x27 + 0xc) < 9) {
    uVar32 = 1L << ((uint8)*(uint1 *)(unaff_x27 + 0xc) & 0x3f);
    if ((uVar32 & 0x180) == 0) {
      if ((uVar32 & 0x60) == 0) {
        if ((uVar32 & 0x18) == 0) goto code_r0x00011ce7acfc;
        in_stack_00000240 = iRam000000011ce7add8 + 0x90;
      }
      else {
        in_stack_00000240 = iRam000000011ce7add8 + 0x120;
      }
    }
    else {
      in_stack_00000240 = iRam000000011ce7add8 + 0x1b0;
    }
  }
  else {
code_r0x00011ce7acfc:
    in_stack_00000240 = iRam000000011ce7add8;
  }
  uStack00000000000000b0 = uStack0000000000000144;
  uStack00000000000000b4 = in_stack_00000148;
  uStack00000000000000c8 = uStack000000000000014c;
  xStack00000000000000ec = in_stack_00000140;
  uStack00000000000000ac = (uint4)uStack0000000000000156;
  _xStack00000000000000dc = (uint4)in_stack_00000250;
  iVar1 = iStack0000000000000154;
  iVar2 = in_stack_00000158;
code_r0x00011ce79b24:
  pxStack00000000000000c0 = &xStack0000000000000120;
  pxStack00000000000000b8 = &xStack0000000000000100;
  iVar38 = 0;
  iVar14 = 0;
  func_0x00011ca3625c(in_stack_00000090 + 0x242,0,0x2c);
  uVar32 = 0;
  do {
    while( true ) {
      uVar36 = 0x7fffffff;
      uVar15 = *(uint4 *)(*(int8 *)(unaff_x27 + 0x28) + uVar32 * 4);
      iVar24 = uVar32 * 2;
      uVar18 = *(uint2 *)(*(int8 *)(unaff_x27 + 0x30) + iVar24);
      uVar5 = *(uint2 *)(*(int8 *)(unaff_x27 + 0x38) + iVar24);
      uVar6 = *(uint2 *)(*(int8 *)(unaff_x27 + 0x40) + iVar24);
      xStack000000000000009c = (xunknown4)uVar32;
      uVar12 = (uint4)uVar18;
      if (uVar18 != 0) {
        uVar31 = 0;
        if (uVar12 != 0) {
          uVar31 = CONCAT22(uVar5,uVar18 >> 1) / uVar12;
        }
        if (0x7fffffff < uVar31) {
          uVar31 = 0x7fffffff;
        }
        uVar36 = (uint8)uVar31;
      }
      uVar23 = 0x7fffffff;
      uVar31 = (uint4)uVar6;
      if (uVar31 != 0) {
        uVar37 = 0;
        if (uVar31 != 0) {
          uVar37 = CONCAT22(uVar5,uVar6 >> 1) / uVar31;
        }
        if (0x7fffffff < uVar37) {
          uVar37 = 0x7fffffff;
        }
        uVar23 = (uint8)uVar37;
      }
      iVar22 = *(int4 *)(unaff_x25 + 0x1e6) + (int4)((int8)*(int4 *)(unaff_x25 + 0x1e4) * uVar36 + 0x8000 >> 0x10);
      iVar19 = *(int4 *)(unaff_x25 + 0x1ee) + (int4)((int8)*(int4 *)(unaff_x25 + 0x1ec) * uVar23 + 0x8000 >> 0x10);
      xVar21 = 0;
      if (0 < iVar22) {
        if (0x1000 < iVar22) {
          iVar22 = 0x1000;
        }
        xVar21 = (xunknown2)iVar22;
      }
      xVar17 = 0;
      if (0 < iVar19) {
        if (0x1000 < iVar19) {
          iVar19 = 0x1000;
        }
        xVar17 = (xunknown2)iVar19;
      }
      xStack0000000000000120._0_4_ = CONCAT22(xVar17,xVar21);
      func_0x00011ce6dde0(pxStack00000000000000c0,pxStack00000000000000b8,(int8)&xStack00000000000000f8 + 7);
      iVar14 = iVar14 + ((uint4)xStack0000000000000120 & 0xffff);
      iVar38 = iVar38 + ((uint4)xStack0000000000000120 >> 0x10);
      uVar15 = uVar15 >> 4 & 0xffff;
      if ((((*(uint4 *)(unaff_x25 + 0x1f6) < uVar12) || (*(uint4 *)(unaff_x25 + 0x1f8) < (uint4)uVar5)) ||
          (*(uint4 *)(unaff_x25 + 0x1fa) < (uint4)uVar6)) ||
         ((*(uint4 *)(unaff_x25 + 500) < uVar15 || (uVar15 < *(uint4 *)(unaff_x25 + 0x1fc))))) {
        *(char *)((int8)in_stack_000000a0 + uVar32 + 0x24) = (char)(uint4)xStack0000000000000100;
      }
      else {
        iVar24 = in_stack_00000090 + (uint8)(uint4)xStack0000000000000100 * 2;
        *(int2 *)(iVar24 + 0x242) = *(int2 *)(iVar24 + 0x242) + 1;
        *(char *)((int8)in_stack_000000a0 + uVar32 + 0x24) = (char)(uint4)xStack0000000000000100 + -0x80;
      }
      if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce7ade8,xRam000000011ce7ade0,0x3fd,uVar32 & 0xffffffff,uVar18,uVar5,uVar6);
      }
      uVar36 = (uint8)uVar15;
      if (uVar15 <= uStack00000000000000b0) {
        iVar1 = iVar1 + 1;
        iStack0000000000000154 = iVar1;
      }
      if (uVar15 <= uStack00000000000000b4) {
        uVar12 = uStack00000000000000ac + 1;
        uStack00000000000000ac = uVar12 & 0xffff;
        uStack0000000000000156 = (uint2)uVar12;
      }
      if ((uStack00000000000000c8 <= uVar15) && (uVar15 <= uStack0000000000000150)) {
        iVar2 = iVar2 + 1;
        in_stack_00000158 = iVar2;
      }
      if (*(char *)(unaff_x27 + 4) != '\0') break;
      *(uint4 *)(in_stack_00000090 + uVar32 * 4) = (uint4)xStack0000000000000100;
      uVar32 = uVar32 + 1;
      if (uVar32 == 0x90) goto code_r0x00011ce79ffc;
    }
    uVar12 = 4;
    uVar23 = 0;
    do {
      while( true ) {
        uVar31 = (uint4)uVar23 + uVar12 >> 1;
        iVar24 = (uint8)uVar31 * 0x10;
        piVar16 = (int4 *)(&xStack00000000000001f0 + iVar24);
        if (*(int4 *)((int8)register0x00000008 + iVar24 + 0x1f8) <= (int4)uVar15) break;
        uVar12 = uVar31 - 1;
        if (uVar12 <= (uint4)uVar23) goto code_r0x00011ce79dc8;
      }
      if ((int4)uVar15 <= *(int4 *)((int8)register0x00000008 + iVar24 + 0x1fc)) goto code_r0x00011ce79dd4;
      uVar23 = (uint8)(uVar31 + 1);
    } while (uVar31 + 1 < uVar12);
code_r0x00011ce79dc8:
    piVar16 = (int4 *)(&xStack00000000000001f0 + uVar23 * 0x10);
code_r0x00011ce79dd4:
    iVar22 = piVar16[1] + (int4)((int8)*piVar16 * uVar36 + 0x8000 >> 0x10);
    if ((((xStack00000000000000f8._7_1_ & 1) != 0) && (uStack0000000000000160 < uVar15)) &&
       (uVar15 < uStack0000000000000164)) {
      in_stack_00000248 = in_stack_00000248 + iVar22;
      _xStack00000000000000dc = _xStack00000000000000dc + 1 & 0xffff;
    }
    if ((((xStack00000000000000f8._7_1_ >> 1 & 1) != 0) && (uStack0000000000000168 < uVar15)) &&
       (uVar15 < uStack000000000000016c)) {
      in_stack_0000024c = in_stack_0000024c + iVar22;
      in_stack_00000252 = in_stack_00000252 + 1;
    }
    iVar19 = 0;
    if ((uint4)xStack0000000000000100 - 1 < 2 || (uint4)xStack0000000000000100 == 5) {
      uVar12 = 4;
      uVar23 = 0;
      do {
        while( true ) {
          uVar31 = (uint4)uVar23 + uVar12 >> 1;
          uVar20 = (uint8)uVar31;
          piVar16 = (int4 *)(&xStack0000000000000170 + uVar20 * 2);
          if (*(int4 *)(&xStack0000000000000178 + uVar20 * 2) <= (int4)uVar15) break;
          uVar12 = uVar31 - 1;
          if (uVar12 <= (uint4)uVar23) goto code_r0x00011ce79ed4;
        }
        if ((int4)uVar15 <= *(int4 *)((int8)&xStack0000000000000178 + uVar20 * 0x10 + 4)) goto code_r0x00011ce79ee0;
        uVar23 = (uint8)(uVar31 + 1);
      } while (uVar31 + 1 < uVar12);
code_r0x00011ce79ed4:
      piVar16 = (int4 *)(&xStack0000000000000170 + uVar23 * 2);
code_r0x00011ce79ee0:
      iVar19 = piVar16[1] + (int4)((int8)*piVar16 * uVar36 + 0x8000 >> 0x10);
    }
    uVar12 = 2;
    uVar23 = 0;
    in_stack_00000254 = iVar19 + in_stack_00000254;
    do {
      while( true ) {
        uVar31 = (uint4)uVar23 + uVar12 >> 1;
        uVar20 = (uint8)uVar31;
        piVar16 = (int4 *)(&xStack00000000000001c0 + uVar20 * 2);
        if (*(int4 *)(&xStack00000000000001c8 + uVar20 * 2) <= (int4)uVar15) break;
        uVar12 = uVar31 - 1;
        if (uVar12 <= (uint4)uVar23) goto code_r0x00011ce79f54;
      }
      if ((int4)uVar15 <= *(int4 *)((int8)&xStack00000000000001c8 + uVar20 * 0x10 + 4)) goto code_r0x00011ce79f60;
      uVar23 = (uint8)(uVar31 + 1);
    } while (uVar31 + 1 < uVar12);
code_r0x00011ce79f54:
    piVar16 = (int4 *)(&xStack00000000000001c0 + uVar23 * 2);
code_r0x00011ce79f60:
    iVar26 = *piVar16;
    iVar19 = piVar16[1];
    uVar3 = *(uint1 *)(in_stack_00000240 + uVar32);
    func_0x00011d3c1440(1,xRam000000011ce7ada0,0x7a);
    in_stack_00000258 =
         in_stack_00000258 +
         (int4)((uint8)uVar3 * 0x800 * (uint8)(uint4)(iVar19 + (int4)((int8)iVar26 * uVar36 + 0x8000 >> 0x10)) +
                0x8000 >> 0x10);
    if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7adf8,xRam000000011ce7adf0,0x1d1,xStack000000000000009c,iVar22,uVar36,
                          in_stack_00000248,_xStack00000000000000dc);
    }
    *(uint4 *)(in_stack_00000090 + uVar32 * 4) = (uint4)xStack0000000000000100;
    uVar32 = uVar32 + 1;
  } while (uVar32 != 0x90);
code_r0x00011ce79ffc:
  pcVar9 = pcRam000000011ce7adb0;
  cVar10 = *pcRam000000011ce7adb0;
  *(int2 *)(in_stack_000000a0 + 8) = (int2)((uint8)(iVar14 + 0x48U) / 0x90);
  *(int2 *)((int8)in_stack_000000a0 + 0x22) = (int2)((uint8)(iVar38 + 0x48U) / 0x90);
  if ((cVar10 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7ae00,xRam000000011ce7ade0,0x40d,(iVar14 + 0x48U) / 0x90 & 0xffff,
                        (iVar38 + 0x48U) / 0x90 & 0xffff);
    cVar10 = *pcVar9;
  }
  uVar32 = 0;
  while( true ) {
    if ((cVar10 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7ae08,xRam000000011ce7ade0,0x411,uVar32 & 0xffffffff,
                          *(xunknown2 *)(in_stack_00000090 + uVar32 * 2 + 0x242));
    }
    if (uVar32 == 0x15) break;
    uVar32 = uVar32 + 1;
    cVar10 = *pcRam000000011ce7adb0;
  }
  iVar7 = *unaff_x25;
  iVar4 = *(int2 *)(in_stack_00000090 + 0x268);
  if (iVar4 != 0) {
    if ((char)unaff_x25[1] == '\0') {
      *(int2 *)(in_stack_00000090 + 0x252) = iVar4 + *(int2 *)(in_stack_00000090 + 0x252);
      *(xunknown2 *)(in_stack_00000090 + 0x268) = 0;
    }
    else {
      *(int2 *)(in_stack_00000090 + 0x24e) = iVar4 + *(int2 *)(in_stack_00000090 + 0x24e);
      *(xunknown2 *)(in_stack_00000090 + 0x268) = 0;
    }
  }
  if (*(int2 *)(in_stack_00000090 + 0x26a) == 0) {
    cVar10 = *pcRam000000011ce7adb0;
  }
  else {
    uVar15 = func_0x00011ce6dd50((int8)iVar7);
    pcVar9 = pcRam000000011ce7adb0;
    cVar10 = *pcRam000000011ce7adb0;
    uVar18 = *(uint2 *)(in_stack_00000090 + 0x26a);
    uVar32 = (uint8)uVar15 * (uint8)uVar18 + 0x8000;
    if ((cVar10 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7ae18,xRam000000011ce7ae10,0x34f,0x14,7,8,uVar15,uVar32 >> 0x10 & 0xffffffff)
      ;
      cVar10 = *pcVar9;
      uVar18 = *(uint2 *)(in_stack_00000090 + 0x26a);
    }
    iVar4 = (int2)(uVar32 >> 0x10);
    *(int2 *)(in_stack_00000090 + 0x252) = iVar4 + *(int2 *)(in_stack_00000090 + 0x252);
    *(uint2 *)(in_stack_00000090 + 0x250) = uVar18 + (*(int2 *)(in_stack_00000090 + 0x250) - iVar4);
    *(xunknown2 *)(in_stack_00000090 + 0x26a) = 0;
  }
  if (*(int2 *)(in_stack_00000090 + 0x26c) != 0) {
    *(int2 *)(in_stack_00000090 + 0x252) = *(int2 *)(in_stack_00000090 + 0x26c) + *(int2 *)(in_stack_00000090 + 0x252)
    ;
    *(xunknown2 *)(in_stack_00000090 + 0x26c) = 0;
  }
  if (*(int2 *)(in_stack_00000090 + 0x266) != 0) {
    *(int2 *)(in_stack_00000090 + 0x242) = *(int2 *)(in_stack_00000090 + 0x266) + *(int2 *)(in_stack_00000090 + 0x242)
    ;
    *(xunknown2 *)(in_stack_00000090 + 0x266) = 0;
  }
  if (*(int2 *)(in_stack_00000090 + 0x264) != 0) {
    *(int2 *)(in_stack_00000090 + 0x242) = *(int2 *)(in_stack_00000090 + 0x264) + *(int2 *)(in_stack_00000090 + 0x242)
    ;
    *(xunknown2 *)(in_stack_00000090 + 0x264) = 0;
  }
  if ((cVar10 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7ae20,xRam000000011ce7ade0,0x41b,*(xunknown2 *)(in_stack_00000090 + 0x250),
                        *(xunknown2 *)(in_stack_00000090 + 0x24e),*(xunknown2 *)(in_stack_00000090 + 0x252),
                        *(xunknown2 *)(in_stack_00000090 + 0x242));
  }
  xVar11 = func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),0);
  xVar13 = func_0x00011cd50040(*(xunknown4 *)(unaff_x27 + 8),0x100);
  iVar14 = func_0x00011cf04910(10,0x28,0,0x8000,iVar1);
  uVar12 = func_0x00011cf04910(0x48,0x6c,0,0x8000,uStack00000000000000ac);
  uVar32 = func_0x00011cf04910(0x1e,0x48,0x8000,0,iVar2);
  uVar36 = func_0x00011cf04910(xVar11,xVar13,0x10000,0,xStack00000000000000ec);
  uVar15 = (uint4)((uVar32 & 0xffffffff) * (uVar36 & 0xffffffff) + 0x8000 >> 0x10);
  if (uVar15 < uVar12) {
    uVar15 = uVar12;
  }
  iVar38 = iVar14 + uVar15;
  if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce7ae30,xRam000000011ce7ae28,0x283,iVar1,uStack00000000000000ac,iVar2,iVar14,
                        uVar12);
  }
  *in_stack_000000a0 = iVar38;
  cVar10 = *(char *)(unaff_x27 + 4);
  iStack000000000000015c = iVar38;
  if (cVar10 == '\0') {
    in_stack_0000024c = 0;
    in_stack_00000248 = 0;
    iVar19 = 0;
    iVar22 = 0;
    iVar14 = 0;
    uVar15 = 0;
  }
  else {
    uVar15 = func_0x00011cf04910(0x200000,0x400000,0x10000,0x20000,in_stack_00000258);
    if ((((*(uint2 *)(in_stack_00000090 + 0x24c) < 4) || (*(uint2 *)(in_stack_00000090 + 0x246) < 4)) ||
        (*(uint2 *)(in_stack_00000090 + 0x244) < 4)) ||
       (((*(uint2 *)(in_stack_00000090 + 0x248) < 4 && (*(uint2 *)(in_stack_00000090 + 0x25a) < 4)) &&
        (*(uint2 *)(in_stack_00000090 + 0x256) < 4)))) {
      uVar32 = 0x10000;
    }
    else {
      uVar12 = func_0x00011cf04910(0x180000,0x240000,0x10000,0x30000,in_stack_00000254);
      uVar32 = (uint8)uVar12;
      cVar10 = uVar12 < 0x30000;
    }
    iVar14 = (int4)uVar32;
    iVar22 = (int4)(((uint8)in_stack_00000248 * (uint8)uVar15 + 0x8000 >> 0x10 & 0xffffffff) * uVar32 + 0x8000 >> 0x10
                   );
    if (cVar10 == '\0' || 0x1ffff < uVar15) {
      uVar23 = ((uint8)uVar15 * (uint8)in_stack_0000024c + 0x8000 >> 0x10 & 0xffffffff) * uVar32 + 0x8000;
      uVar36 = uVar23 >> 0x10 & 0xffffffff;
      uVar12 = (int4)(uVar23 >> 0x10) + 0x8000U >> 0x10;
    }
    else {
      uVar12 = 0;
      uVar36 = 0;
    }
    iVar19 = (int4)uVar36;
    func_0x00011cee51b0(iVar22 + 0x8000U >> 0x10,uVar12);
    if ((*pcRam000000011ce7adb0 != '\0') && ((*(uint2 *)(iRam000000011ce7adb8 + 2) >> 4 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce7ae40,xRam000000011ce7ae38,0x20d,uVar15,uVar32,iVar22,uVar36);
    }
  }
  *(xunknown2 *)(in_stack_000000a0 + 3) = xStack00000000000000dc;
  *(int2 *)((int8)in_stack_000000a0 + 0xe) = in_stack_00000252;
  in_stack_000000a0[1] = iVar22;
  in_stack_000000a0[2] = iVar19;
  in_stack_000000a0[4] = uVar15;
  in_stack_000000a0[5] = iVar14;
  in_stack_000000a0[6] = in_stack_00000248;
  in_stack_000000a0[7] = in_stack_0000024c;
  *in_stack_000000e0 = iVar38;
  func_0x00011ca370a4(in_stack_000000a0 + 0x2d,*(xunknown8 *)(unaff_x27 + 0x30),0x120);
  func_0x00011ca370a4(in_stack_000000a0 + 0x75,*(xunknown8 *)(unaff_x27 + 0x38),0x120);
  func_0x00011ca370a4(in_stack_000000a0 + 0xbd,*(xunknown8 *)(unaff_x27 + 0x40),0x120);
  func_0x00011d3c1440(1,xRam000000011ce7ada0,0x81);
  *(int2 *)(in_stack_00000090 + 0x240) = (int2)(iVar38 + 0x100U >> 9);
  *(bool *)(in_stack_00000090 + 0x26e) =
       *(uint2 *)(iRam000000011ce7ada8 + 0x886) < *(uint2 *)(in_stack_00000090 + 0x256);
  return;
}
