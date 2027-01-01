
xunknown8 F_A3D3F0(int2 param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint1 uVar5;
  int2 iVar6;
  int4 iVar7;
  int4 iVar8;
  int8 iVar9;
  code *pcVar10;
  char *pcVar11;
  xunknown8 xVar12;
  int8 iVar13;
  int8 iVar14;
  int8 iVar15;
  uint4 uVar16;
  uint4 uVar17;
  int8 iVar18;
  uint8 uVar19;
  int8 iVar20;
  uint1 uStack_f;
  xunknown1 xStack_e;
  char cStack_d;
  char acStack_c [6];
  xunknown2 xStack_6;
  xunknown2 xStack_4;
  xunknown1 xStack_2;
  
  iVar7 = (int4)param_1;
  uStack_f = 0;
  if ((((*puRam000000011d474978 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 3 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    iVar9 = iRam000000011d474988 + (int8)iVar7 * 0x2d0;
    (*pcVar10)(xRam000000011d4749a0,xRam000000011d474998,0x56e,xRam000000011d474990,*(xunknown4 *)(iVar9 + 0x24),
               (int8)*(int2 *)(iVar9 + 4));
  }
  iVar14 = (int8)iVar7;
  iVar9 = iRam000000011d474988 + iVar14 * 0x2d0;
  uVar17 = *(uint4 *)(iVar9 + 8);
  uVar1 = uVar17 & 0xff;
  iVar15 = *(int8 *)(iVar9 + 0x28);
  if ((*(uint4 *)(iVar9 + 0x24) >> 1 & 1) == 0) {
    iVar8 = func_0x00011daae540(uVar1,iVar15 + 0x10);
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x581;
code_r0x00011d473a2c:
      (*pcVar10)(xRam000000011d4749b0,xVar12,xRam000000011d4749a8,xRam000000011d474998,xVar12,xRam000000011d474990,
                 iVar8);
      return 2;
    }
    iVar8 = func_0x00011daae6b0(uVar1,iVar15 + 0x22);
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x585;
      goto code_r0x00011d473a2c;
    }
  }
  iVar9 = iRam000000011d474988 + iVar14 * 0x2d0;
  if (*(int4 *)(iRam000000011d4749b8 + (uint8)*(uint2 *)(iVar9 + 0x50) * 0x2e0 + 0x2b8) == 0) {
    if ((((*puRam000000011d474978 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 3 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d4749c0,xRam000000011d474998,0x58a,xRam000000011d474990,(int8)*(int2 *)(iVar9 + 4));
    }
    iVar9 = iRam000000011d474988 + iVar14 * 0x2d0;
    if ((*(int2 *)(iVar9 + 0x52) != -1) &&
       (*(int4 *)(iRam000000011d474988 + (int8)*(int2 *)(iVar9 + 0x52) * 0x2d0) == 1)) {
      uVar3 = *(uint4 *)(iVar9 + 0x128);
      uVar2 = uVar3 & 0xf000;
      if (uVar2 == 0) {
        *(xunknown1 *)(iRam000000011d4749c8 + (int8)(int4)(uVar17 & 0xff) * 0x16 + 0xc) = 0;
      }
      else if (uVar2 == 0x1000) {
        *(xunknown1 *)(iRam000000011d4749c8 + (int8)(int4)(uVar17 & 0xff) * 0x16 + 0xc) = 1;
      }
      else if (uVar2 == 0x2000) {
        *(xunknown1 *)(iRam000000011d4749c8 + (int8)(int4)(uVar17 & 0xff) * 0x16 + 0xc) = 2;
      }
      else {
        if ((uVar2 - 0x3000 & 0xffffe000) != 0) {
          if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d4749d0,0x59f,xRam000000011d4749a8,xRam000000011d474998,0x59f,xRam000000011d474990
                       ,(int8)*(int2 *)(iVar9 + 4));
          }
          pcVar11 = (char *)func_0x00011d418e50(iVar7,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d4749d8);
          iVar9 = func_0x00011d418e50(iVar7,0);
          if (iVar9 == 0) {
            return 1;
          }
          xVar12 = 0x5a0;
          goto code_r0x00011d473d3c;
        }
        *(xunknown1 *)(iRam000000011d4749c8 + (int8)(int4)(uVar17 & 0xff) * 0x16 + 0xc) = 3;
      }
      uVar16 = uVar17 & 0xff;
      if ((uVar3 & 0xf0) == 0x10) {
        *(xunknown1 *)(iRam000000011d4749c8 + (int8)(int4)uVar16 * 0x16 + 0xd) = 1;
      }
      else {
        if ((uVar3 & 0xf0) != 0x20) {
          if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d4749f0,0x5ac,xRam000000011d4749a8,xRam000000011d474998,0x5ac,xRam000000011d474990
                       ,(int8)*(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 4));
          }
          pcVar11 = (char *)func_0x00011d418e50(iVar7,1);
          if (pcVar11 == (char *)0x0) {
            return 1;
          }
          if (*pcVar11 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d4749f8);
          iVar9 = func_0x00011d418e50(iVar7,0);
          xVar12 = 0x5ad;
          if (iVar9 == 0) {
            return 1;
          }
code_r0x00011d473d3c:
          func_0x00011db383d0(iVar9,0x20,xRam000000011d4749e8,xRam000000011d4749e0,xVar12);
          return 1;
        }
        *(xunknown1 *)(iRam000000011d4749c8 + (int8)(int4)uVar16 * 0x16 + 0xd) = 0;
      }
      iVar9 = (int8)(int4)uVar16;
      iVar13 = iRam000000011d4749c8 + iVar9 * 0x16;
      if (uVar2 == 0x3000) {
        *(xunknown1 *)(iVar13 + 0xe) = 0;
      }
      else {
        *(xunknown1 *)(iVar13 + 0xe) = 3;
      }
      if ((uVar3 & 0xf0000) == 0) {
        *(xunknown1 *)(iRam000000011d4749c8 + iVar9 * 0x16 + 0xf) = 0;
      }
      else {
        *(xunknown1 *)(iRam000000011d4749c8 + iVar9 * 0x16 + 0xf) = 1;
      }
      iVar8 = func_0x00011daaee20(uVar1,iRam000000011d4749c8 + (int8)(int4)uVar16 * 0x16);
      if (iVar8 != 0) {
        if ((*puRam000000011d474978 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar10 = (code *)func_0x00011ca368dc();
        if (pcVar10 == (code *)0x0) {
          return 2;
        }
        (*pcVar10)(xRam000000011d4749b0,0x5c2,xRam000000011d4749a8,xRam000000011d474998,0x5c2,xRam000000011d474990,
                   iVar8);
        return 2;
      }
    }
  }
  iVar9 = iRam000000011d474988 + iVar14 * 0x2d0;
  uVar3 = *(uint4 *)(iVar9 + 8);
  uVar2 = uVar3 & 0xff;
  iVar13 = *(int8 *)(iVar9 + 0x28);
  if ((*(int2 *)(iVar9 + 0x54) == -1) ||
     (*(int4 *)(iRam000000011d474988 + (int8)*(int2 *)(iVar9 + 0x54) * 0x2d0) != 8)) {
    *(xunknown1 *)(iRam000000011d474a00 + (int8)(int4)uVar2 * 0x38 + 5) = 1;
  }
  else {
    *(xunknown1 *)(iRam000000011d474a00 + (int8)(int4)uVar2 * 0x38 + 5) = 0;
  }
  iVar9 = (int8)(int4)uVar2;
  iVar20 = iRam000000011d474988 + iVar14 * 0x2d0;
  if (*(int2 *)(iVar20 + 0x5a) == -1) {
code_r0x00011d473a98:
    *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 6) = 0;
code_r0x00011d473664:
    iVar18 = iRam000000011d474a00;
    uVar3 = uVar3 & 0xff;
    iVar20 = iRam000000011d474a00 + iVar9 * 0x38;
    *(xunknown2 *)(iRam000000011d474a00 + iVar9 * 0x38) = *(xunknown2 *)(iVar13 + 8);
    iVar18 = iVar18 + (uint8)uVar2 * 0x38;
    iVar8 = func_0x00011daae7e0(uVar3,iVar18);
    if (iVar8 == 0) {
      if ((*(uint4 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 0x24) >> 1 & 1) == 0) {
        *(xunknown1 *)(iVar20 + 0x17) = *(xunknown1 *)(iVar13 + 0x2f);
        *(xunknown1 *)(iVar20 + 0x16) = *(xunknown1 *)(iVar13 + 0x2e);
        *(xunknown1 *)(iVar20 + 0x15) = *(xunknown1 *)(iVar13 + 0x2d);
        *(xunknown1 *)(iVar20 + 0x14) = *(xunknown1 *)(iVar13 + 0x2c);
        *(xunknown1 *)(iVar20 + 0x18) = *(xunknown1 *)(iVar13 + 0x30);
        iVar8 = func_0x00011daae930(uVar3,iVar18);
        if (((iVar8 != 0) && ((*puRam000000011d474978 & 1) != 0)) &&
           (((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0 &&
            (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
          xVar12 = 0x111f;
          goto code_r0x00011d4736e0;
        }
      }
    }
    else if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
            (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      xVar12 = 0x1108;
code_r0x00011d4736e0:
      (*pcVar10)(xRam000000011d4749b0,xVar12,xRam000000011d4749a8,xRam000000011d474a08,xVar12,xRam000000011d474990,
                 iVar8);
    }
  }
  else {
    iVar8 = *(int4 *)(iRam000000011d474988 + (int8)*(int2 *)(iVar20 + 0x5a) * 0x2d0);
    if (iVar8 != 1) {
      if (iVar8 == 0xe) {
        *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 6) = 1;
      }
      else {
        if (iVar8 != 10) goto code_r0x00011d473a98;
        *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 6) = 2;
      }
      goto code_r0x00011d473664;
    }
    uVar4 = *(uint4 *)(iVar20 + 300);
    uVar16 = uVar4 & 0xf000;
    if (uVar16 == 0) {
      *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 2) = 0;
code_r0x00011d473acc:
      if ((uVar4 & 0xf0) == 0x10) {
        *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 3) = 1;
      }
      else {
        if ((uVar4 & 0xf0) != 0x20) {
          if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d474a18,0x10dc,xRam000000011d4749a8,xRam000000011d474a08,0x10dc,
                       xRam000000011d474990,(int8)*(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 4));
          }
          goto code_r0x00011d473700;
        }
        *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 3) = 0;
      }
      iVar20 = iRam000000011d474a00 + iVar9 * 0x38;
      if ((uVar4 & 0xf0000) == 0) {
        *(xunknown1 *)(iVar20 + 4) = 0;
      }
      else {
        *(xunknown1 *)(iVar20 + 4) = 1;
      }
      goto code_r0x00011d473a98;
    }
    if (uVar16 == 0x1000) {
      *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 2) = 1;
      goto code_r0x00011d473acc;
    }
    if (uVar16 == 0x2000) {
      *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 2) = 2;
      goto code_r0x00011d473acc;
    }
    if ((uVar16 - 0x3000 & 0xffffe000) == 0) {
      *(xunknown1 *)(iRam000000011d474a00 + iVar9 * 0x38 + 2) = 3;
      goto code_r0x00011d473acc;
    }
    if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d474a10,0x10d0,xRam000000011d4749a8,xRam000000011d474a08,0x10d0,xRam000000011d474990,
                 (int8)*(int2 *)(iVar20 + 4));
    }
  }
code_r0x00011d473700:
  iVar13 = iRam000000011d474988 + iVar14 * 0x2d0;
  iVar6 = *(int2 *)(iVar13 + 0x52);
  iVar9 = (int8)iVar6;
  if ((iVar6 == -1) || (*(int4 *)(iRam000000011d474988 + (int8)(int4)iVar6 * 0x2d0) != 1)) {
    iVar13 = iRam000000011d474988 + iVar14 * 0x2d0;
    if (*(int4 *)(iRam000000011d4749b8 + (uint8)*(uint2 *)(iVar13 + 0x50) * 0x2e0 + 0x2b8) == 0) {
      if (((*puRam000000011d474978 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 3 & 1) != 0)) {
        pcVar10 = (code *)func_0x00011ca368dc();
        if (pcVar10 != (code *)0x0) {
          (*pcVar10)(xRam000000011d4749c0,xRam000000011d474998,0x5cf,xRam000000011d474990,(int8)*(int2 *)(iVar13 + 4))
          ;
        }
        iVar9 = (int8)*(int2 *)(iVar13 + 0x52);
      }
      iVar13 = iRam000000011d474988 +
               ((uint8)*(uint1 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 0x139) + iVar14 * 0x2d + 10) * 0x10;
      xStack_6 = *(xunknown2 *)(iVar13 + 8);
      xStack_4 = *(xunknown2 *)(iVar13 + 10);
      if ((int4)iVar9 == -1) {
code_r0x00011d4737ac:
        if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d474a20,0x5e0,xRam000000011d4749a8,xRam000000011d474998,0x5e0,xRam000000011d474990,
                     (int8)*(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 4));
        }
        pcVar11 = (char *)func_0x00011d418e50(iVar7,1);
        if ((pcVar11 == (char *)0x0) || (*pcVar11 != '\0')) {
          return 1;
        }
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d474a28);
        iVar9 = func_0x00011d418e50(iVar7,0);
        if (iVar9 == 0) {
          return 1;
        }
        func_0x00011db383d0(iVar9,0x20,xRam000000011d4749e8,xRam000000011d4749e0,0x5e1);
        return 1;
      }
      iVar8 = *(int4 *)(iRam000000011d474988 + iVar9 * 0x2d0);
      if (iVar8 == 5) {
        acStack_c[0] = '\0';
      }
      else {
        if (iVar8 != 6) goto code_r0x00011d4737ac;
        acStack_c[0] = '\x02';
      }
      xStack_2 = *(xunknown1 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 0xc);
      iVar8 = func_0x00011daaf220(uVar1,acStack_c);
      if (iVar8 != 0) {
        if ((*puRam000000011d474978 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar10 = (code *)func_0x00011ca368dc();
        if (pcVar10 == (code *)0x0) {
          return 2;
        }
        xVar12 = 0x5e8;
        goto code_r0x00011d474050;
      }
    }
  }
  else {
    uVar2 = uVar17 & 0xff;
    iVar8 = func_0x00011daaef20(uVar1,iRam000000011d474a70 + (uint8)uVar2 * 0x10);
    iVar9 = iRam000000011d4749c8;
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x5ee;
      goto code_r0x00011d474050;
    }
    if ((*(uint4 *)(iVar13 + 0x24) >> 1 & 1) == 0) {
      iVar13 = iRam000000011d4749c8 + (int8)(int4)uVar2 * 0x16;
      *(xunknown1 *)(iVar13 + 0x10) = *(xunknown1 *)(iVar15 + 0x31);
      *(xunknown1 *)(iVar13 + 0x11) = *(xunknown1 *)(iVar15 + 0x32);
      *(xunknown1 *)(iVar13 + 0x12) = *(xunknown1 *)(iVar15 + 0x33);
      *(xunknown1 *)(iVar13 + 0x13) = *(xunknown1 *)(iVar15 + 0x34);
      *(xunknown1 *)(iVar13 + 0x14) = *(xunknown1 *)(iVar15 + 0x35);
      *(xunknown1 *)(iVar13 + 0x15) = *(xunknown1 *)(iVar15 + 0x36);
      iVar8 = func_0x00011daaec20(uVar1,iVar9 + (uint8)uVar2 * 0x16);
      if (iVar8 != 0) {
        if ((*puRam000000011d474978 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar10 = (code *)func_0x00011ca368dc();
        if (pcVar10 == (code *)0x0) {
          return 2;
        }
        xVar12 = 0x5ff;
        goto code_r0x00011d474050;
      }
    }
  }
  iVar9 = iRam000000011d474988 + iVar14 * 0x2d0;
  if ((*(char *)(iVar9 + 0xc) == '\x01') &&
     ((iVar6 = *(int2 *)(iVar9 + 0x54), iVar6 == -1 || (*(int4 *)(iRam000000011d474988 + (int8)iVar6 * 0x2d0) != 1))))
  {
    iVar6 = *(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 0x5a);
    if ((iVar6 != -1) && (uVar19 = (uint8)(uVar17 & 0xff), *(int4 *)(iRam000000011d474988 + (int8)iVar6 * 0x2d0) == 1)
       ) {
code_r0x00011d4738a8:
      uVar17 = (uint4)uVar19;
      iVar8 = func_0x00011daaf130(uVar1,iRam000000011d474a78 + uVar19 * 0x18);
      if (iVar8 != 0) {
        if ((*puRam000000011d474978 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar10 = (code *)func_0x00011ca368dc();
        if (pcVar10 == (code *)0x0) {
          return 2;
        }
        xVar12 = 0x60e;
        goto code_r0x00011d474050;
      }
      goto code_r0x00011d4738cc;
    }
  }
  else {
    uVar17 = uVar17 & 0xff;
    uVar19 = (uint8)uVar17;
    iVar8 = func_0x00011daaf040(uVar1,iRam000000011d474a30 + uVar19 * 0x10);
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x607;
      goto code_r0x00011d474050;
    }
    iVar6 = *(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 0x5a);
    if ((iVar6 != -1) && (*(int4 *)(iRam000000011d474988 + (int8)iVar6 * 0x2d0) == 1)) goto code_r0x00011d4738a8;
code_r0x00011d4738cc:
    iVar9 = iRam000000011d474a38;
    iVar13 = iRam000000011d474988;
    iVar20 = iRam000000011d474988 + iVar14 * 0x2d0;
    if (*(char *)(iVar20 + 0xc) != '\x01') {
      *(xunknown1 *)(iRam000000011d474a38 + (int8)(int4)uVar17 * 6) = 0;
      iVar18 = iVar9 + (uint8)uVar17 * 6;
      if (*(char *)(iVar15 + 0xa4) == '\0') {
        iVar6 = *(int2 *)(iVar20 + 0x54);
        if (((iVar6 != -1) && (*(int4 *)(iVar13 + (int8)iVar6 * 0x2d0) == 8)) &&
           (iVar8 = func_0x00011dab2b40(uVar1,iVar18), iVar8 != 0)) {
          if ((*puRam000000011d474978 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar10 = (code *)func_0x00011ca368dc();
          if (pcVar10 == (code *)0x0) {
            return 2;
          }
          xVar12 = 0x63f;
          goto code_r0x00011d474050;
        }
      }
      else {
        iVar9 = iVar9 + (int8)(int4)uVar17 * 6;
        *(xunknown2 *)(iVar9 + 2) = *(xunknown2 *)(iVar15 + 0xa6);
        *(xunknown2 *)(iVar9 + 4) = *(xunknown2 *)(iVar15 + 0xa8);
      }
      iVar8 = func_0x00011dab01f0(uVar1,iVar18);
      if (iVar8 != 0) {
        if ((*puRam000000011d474978 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar10 = (code *)func_0x00011ca368dc();
        if (pcVar10 == (code *)0x0) {
          return 2;
        }
        xVar12 = 0x649;
        goto code_r0x00011d474050;
      }
    }
  }
  iVar9 = iRam000000011d474988 + iVar14 * 0x2d0;
  uVar17 = *(uint4 *)(iVar9 + 0x24);
  if ((((uVar17 >> 3 & 1) == 0) && (*(char *)(iVar15 + 0x32) == '\x01')) && (*(char *)(iVar9 + 0xc) != '\x01')) {
    iVar8 = func_0x00011dab0f00(uVar1,0,*(xunknown8 *)(iVar15 + 0x50));
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x651;
      goto code_r0x00011d474050;
    }
    iVar8 = func_0x00011dab0f00(uVar1,1,*(xunknown8 *)(iVar15 + 0x58));
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x654;
      goto code_r0x00011d474050;
    }
    iVar8 = func_0x00011dab0f00(uVar1,2,*(xunknown8 *)(iVar15 + 0x60));
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x657;
      goto code_r0x00011d474050;
    }
    uVar17 = *(uint4 *)(iVar9 + 0x24);
  }
  if (((uVar17 >> 4 & 1) == 0) && (*(char *)(iVar15 + 0x2c) == '\x01')) {
    iVar8 = func_0x00011dab1170(uVar1,0,*(xunknown8 *)(iVar15 + 0x70));
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x660;
      goto code_r0x00011d474050;
    }
    iVar8 = func_0x00011dab1170(uVar1,1,*(xunknown8 *)(iVar15 + 0x78));
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x663;
      goto code_r0x00011d474050;
    }
    iVar8 = func_0x00011dab1170(uVar1,2,*(xunknown8 *)(iVar15 + 0x80));
    if (iVar8 != 0) {
      if ((*puRam000000011d474978 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar10 = (code *)func_0x00011ca368dc();
      if (pcVar10 == (code *)0x0) {
        return 2;
      }
      xVar12 = 0x666;
      goto code_r0x00011d474050;
    }
    uVar17 = *(uint4 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 0x24);
  }
  uVar2 = *puRam000000011d474978;
  if (((uVar17 >> 2 & 1) != 0) || (iVar9 = iRam000000011d474988 + iVar14 * 0x2d0, *(char *)(iVar9 + 0xc) == '\x01')) {
joined_r0x00011d473f30:
    if ((((uVar2 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 3 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d474a68,xRam000000011d474998,0x6b7,xRam000000011d474990,
                 (int8)*(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 4));
    }
    return 0;
  }
  if (((uVar2 >> 0xc & 1) != 0) &&
     (((*(uint2 *)*pxRam000000011d474980 >> 3 & 1) != 0 &&
      (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
    (*pcVar10)(xRam000000011d474a40,xRam000000011d474998,0x677,xRam000000011d474990,(int8)*(int2 *)(iVar9 + 4),
               *(xunknown1 *)(iVar15 + 0x38),*(xunknown1 *)(iVar15 + 0x39),*(xunknown1 *)(iVar15 + 0x3a));
  }
  xStack_e = *(xunknown1 *)(iVar15 + 0x38);
  iVar8 = func_0x00011dab0ab0(uVar1);
  if (iVar8 == 0) {
    if (*(char *)(iVar15 + 0x39) == '\0') {
      uVar2 = *puRam000000011d474978;
      goto joined_r0x00011d473f30;
    }
    iVar8 = func_0x00011dab0b90(uVar1,&uStack_f);
    if (iVar8 == 0) {
      uVar5 = *(uint1 *)(iVar15 + 0x3a);
      if (uStack_f == uVar5) {
        iVar8 = func_0x00011daaf580(uVar1,&cStack_d);
        if (iVar8 != 0) {
          if ((*puRam000000011d474978 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar10 = (code *)func_0x00011ca368dc();
          if (pcVar10 == (code *)0x0) {
            return 2;
          }
          xVar12 = 0x686;
          goto code_r0x00011d474050;
        }
        if (cStack_d != '\0') {
          if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d474a48,0x68a,xRam000000011d4749a8,xRam000000011d474998,0x68a,xRam000000011d474990
                       ,(int8)*(int2 *)(iRam000000011d474988 + iVar14 * 0x2d0 + 4),*(xunknown1 *)(iVar15 + 0x3a));
          }
          pcVar11 = (char *)func_0x00011d418e50(iVar7,1);
          if (pcVar11 == (char *)0x0) {
            return 2;
          }
          if (*pcVar11 != '\0') {
            return 2;
          }
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d474a50);
          iVar9 = func_0x00011d418e50(iVar7,0);
          if (iVar9 == 0) {
            return 2;
          }
          func_0x00011db383d0(iVar9,0x20,xRam000000011d4749e8,xRam000000011d4749e0,0x68b);
          return 2;
        }
        uVar5 = *(uint1 *)(iVar15 + 0x3a);
      }
      uStack_f = uVar5;
      iVar8 = func_0x00011dab0c70(uVar1,*(xunknown1 *)(iRam000000011d474a58 + (int4)(uint4)uVar5),
                                  *(xunknown8 *)(iVar15 + 0x40));
      if (iVar8 == 0) {
        iVar8 = func_0x00011dab0c70(uVar1,*(xunknown1 *)(iRam000000011d474a60 + (uint8)uStack_f),
                                    *(xunknown8 *)(iVar15 + 0x48));
        if (iVar8 == 0) {
          uVar2 = *puRam000000011d474978;
          goto joined_r0x00011d473f30;
        }
        if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          xVar12 = 0x696;
          goto code_r0x00011d474050;
        }
      }
      else if ((((*puRam000000011d474978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) != 0)) &&
              (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        xVar12 = 0x693;
        goto code_r0x00011d474050;
      }
      return 2;
    }
    if ((*puRam000000011d474978 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return 2;
    }
    xVar12 = 0x681;
  }
  else {
    if ((*puRam000000011d474978 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d474980 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return 2;
    }
    xVar12 = 0x67c;
  }
code_r0x00011d474050:
  (*pcVar10)(xRam000000011d4749b0,xVar12,xRam000000011d4749a8,xRam000000011d474998,xVar12,xRam000000011d474990,iVar8);
  return 2;
}
