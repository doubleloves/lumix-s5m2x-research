
xunknown8 F_A3AE00(int2 param_1,int4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  int2 iVar3;
  xunknown1 xVar4;
  int8 iVar5;
  char cVar6;
  int4 iVar7;
  code *pcVar8;
  xunknown8 xVar9;
  int8 iVar10;
  int8 iVar11;
  uint8 uVar12;
  xunknown4 xStack_1b0;
  xunknown8 xStack_1ac;
  xunknown8 xStack_1a4;
  xunknown8 xStack_19c;
  xunknown8 xStack_194;
  xunknown8 xStack_18c;
  xunknown8 xStack_184;
  xunknown8 xStack_17c;
  xunknown8 xStack_174;
  xunknown8 xStack_16c;
  xunknown8 xStack_164;
  xunknown8 xStack_15c;
  xunknown8 xStack_154;
  xunknown8 xStack_14c;
  xunknown8 xStack_144;
  xunknown8 xStack_13c;
  xunknown8 xStack_134;
  xunknown8 xStack_12c;
  xunknown4 xStack_124;
  xunknown1 axStack_120 [288];
  
  uVar12 = (uint8)param_1;
  func_0x00011ca370a4(axStack_120,xRam000000011d471550,0x120);
  iVar11 = iRam000000011d471558;
  xStack_1a4 = 0;
  xStack_19c = 0;
  xStack_194 = 0;
  xStack_18c = 0;
  xStack_174 = 0;
  xStack_16c = 0;
  xStack_164 = 0;
  xStack_15c = 0;
  xStack_14c = 0;
  xStack_144 = 0;
  xStack_13c = 0;
  xStack_134 = 0;
  iVar10 = iRam000000011d471558 + uVar12 * 0x2d0;
  xStack_1b0 = 0xe;
  xStack_184 = 0xa00000000;
  xStack_12c = 0;
  xStack_124 = 0;
  xStack_1ac = 0xff;
  xStack_17c = 0xff;
  xStack_154 = 0x100000000;
  uVar2 = *(uint4 *)(iVar10 + 8);
  xVar4 = (xunknown1)uVar2;
  if (param_2 != 0) {
    if (*(int8 *)(iVar10 + 0x28) == 0) {
      if ((*puRam000000011d471560 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar8 = (code *)func_0x00011ca368dc();
      if (pcVar8 == (code *)0x0) {
        return 0x102;
      }
      iVar3 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x2cb;
      goto code_r0x00011d47100c;
    }
    cVar6 = func_0x00011d40ac10(uVar12 & 0xffffffff,axStack_120,9);
    if (cVar6 != '\0') {
      if ((*puRam000000011d471560 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar8 = (code *)func_0x00011ca368dc();
      if (pcVar8 == (code *)0x0) {
        return 0x102;
      }
      iVar3 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x2d5;
      goto code_r0x00011d470fa4;
    }
    cVar6 = func_0x00011d40ada0(uVar12 & 0xffffffff,&xStack_1b0,3);
    if (cVar6 != '\0') {
      if ((*puRam000000011d471560 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar8 = (code *)func_0x00011ca368dc();
      if (pcVar8 == (code *)0x0) {
        return 0x102;
      }
      iVar3 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x2df;
      goto code_r0x00011d471190;
    }
    func_0x00011d40b6f0(uVar12 & 0xffffffff);
    iVar5 = iRam000000011d471558;
    if (((*(int2 *)(iVar10 + 0x194) == -1) ||
        ((iVar7 = *(int4 *)(iVar11 + (int8)*(int2 *)(iVar10 + 0x194) * 0x2d0), iVar7 != 8 && (iVar7 != 1)))) &&
       (((iVar3 = *(int2 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x19a), iVar3 == -1 ||
         (*(int4 *)(iRam000000011d471558 + (int8)iVar3 * 0x2d0) != 1)) &&
        (iVar11 = iRam000000011d471558 + uVar12 * 0x2d0, *(char *)(iVar11 + 0xc) != '\x01')))) {
      if ((*puRam000000011d471560 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar8 = (code *)func_0x00011ca368dc();
      if (pcVar8 == (code *)0x0) {
        return 0x102;
      }
      iVar3 = *(int2 *)(iVar11 + 4);
      xVar9 = 0x2eb;
      goto code_r0x00011d4710f8;
    }
    iVar10 = iRam000000011d471558 + uVar12 * 0x2d0;
    iVar11 = (int8)*(int2 *)(iVar10 + 0x192);
    *(xunknown4 *)(iVar10 + 0x274) = 0;
    if (*(int2 *)(iVar10 + 0x192) == -1) {
      iVar11 = -1;
    }
    else {
      iVar1 = iVar5 + iVar11 * 0x2d0;
      if (*(int4 *)(iVar5 + iVar11 * 0x2d0) == 1) {
        *(xunknown1 *)(iVar10 + 0x264) = 1;
        iVar3 = *(int2 *)(iVar1 + 0x19a);
        if ((((iVar3 == -1) || (*(int4 *)(iVar5 + (int8)iVar3 * 0x2d0) != 9)) ||
            (iVar3 = *(int2 *)(iVar1 + 0x19c), iVar3 == -1)) || (*(int4 *)(iVar5 + (int8)iVar3 * 0x2d0) != 9))
        goto code_r0x00011d4714e4;
        *(xunknown1 *)(iVar10 + 0x264) = 2;
        goto code_r0x00011d4714cc;
      }
    }
    cVar6 = *(char *)(iRam000000011d471558 + iVar11 * 0x2d0 + 0x264);
    *(char *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x264) = cVar6;
    if (cVar6 == '\x01') {
code_r0x00011d4714e4:
      *(xunknown1 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x279) = 0;
      return 0;
    }
code_r0x00011d4714cc:
    *(xunknown1 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x279) = xVar4;
    return 0;
  }
  *(xunknown4 *)(iVar10 + 0x7c) = 0;
  if (*(int8 *)(iVar10 + 0x28) == 0) {
    if ((*puRam000000011d471560 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar8 = (code *)func_0x00011ca368dc();
    if (pcVar8 == (code *)0x0) {
      return 0x102;
    }
    iVar3 = *(int2 *)(iVar10 + 4);
    xVar9 = 0x277;
code_r0x00011d47100c:
    (*pcVar8)(xRam000000011d471588,xVar9,xRam000000011d471580,xRam000000011d471578,xVar9,xRam000000011d471570,
              (int8)iVar3);
    return 0x102;
  }
  cVar6 = func_0x00011d40ac10(uVar12 & 0xffffffff,axStack_120,9);
  if (cVar6 != '\0') {
    if ((*puRam000000011d471560 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar8 = (code *)func_0x00011ca368dc();
    if (pcVar8 == (code *)0x0) {
      return 0x102;
    }
    iVar3 = *(int2 *)(iVar10 + 4);
    xVar9 = 0x281;
code_r0x00011d470fa4:
    (*pcVar8)(xRam000000011d471590,xVar9,xRam000000011d471580,xRam000000011d471578,xVar9,xRam000000011d471570,
              (int8)iVar3);
    return 0x102;
  }
  cVar6 = func_0x00011d40ada0(uVar12 & 0xffffffff,&xStack_1b0,3);
  if (cVar6 != '\0') {
    if ((*puRam000000011d471560 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar8 = (code *)func_0x00011ca368dc();
    if (pcVar8 == (code *)0x0) {
      return 0x102;
    }
    iVar3 = *(int2 *)(iVar10 + 4);
    xVar9 = 0x28b;
code_r0x00011d471190:
    (*pcVar8)(xRam000000011d471598,xVar9,xRam000000011d471580,xRam000000011d471578,xVar9,xRam000000011d471570,
              (int8)iVar3);
    return 0x102;
  }
  func_0x00011d40b650(uVar12 & 0xffffffff);
  iVar5 = iRam000000011d471558;
  if ((((*(int2 *)(iVar10 + 0x54) == -1) ||
       ((iVar7 = *(int4 *)(iVar11 + (int8)*(int2 *)(iVar10 + 0x54) * 0x2d0), iVar7 != 8 && (iVar7 != 1)))) &&
      ((iVar3 = *(int2 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x5a), iVar3 == -1 ||
       (*(int4 *)(iRam000000011d471558 + (int8)iVar3 * 0x2d0) != 1)))) &&
     (iVar11 = iRam000000011d471558 + uVar12 * 0x2d0, *(char *)(iVar11 + 0xc) != '\x01')) {
    if ((*puRam000000011d471560 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar8 = (code *)func_0x00011ca368dc();
    if (pcVar8 == (code *)0x0) {
      return 0x102;
    }
    iVar3 = *(int2 *)(iVar11 + 4);
    xVar9 = 0x297;
code_r0x00011d4710f8:
    (*pcVar8)(xRam000000011d4715a0,xVar9,xRam000000011d471580,xRam000000011d471578,xVar9,xRam000000011d471570,
              (int8)iVar3);
    return 0x102;
  }
  iVar10 = iRam000000011d471558 + uVar12 * 0x2d0;
  iVar11 = (int8)*(int2 *)(iVar10 + 0x52);
  *(xunknown4 *)(iVar10 + 0x134) = 0;
  if (*(int2 *)(iVar10 + 0x52) == -1) {
    iVar11 = -1;
code_r0x00011d471288:
    cVar6 = *(char *)(iRam000000011d471558 + iVar11 * 0x2d0 + 0x124);
    *(char *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x124) = cVar6;
    if (cVar6 == '\x01') {
code_r0x00011d471348:
      *(xunknown1 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x139) = 0;
      goto code_r0x00011d4712bc;
    }
  }
  else {
    iVar1 = iVar5 + iVar11 * 0x2d0;
    if (*(int4 *)(iVar5 + iVar11 * 0x2d0) != 1) goto code_r0x00011d471288;
    *(xunknown1 *)(iVar10 + 0x124) = 1;
    iVar3 = *(int2 *)(iVar1 + 0x5a);
    if (((iVar3 == -1) || (*(int4 *)(iVar5 + (int8)iVar3 * 0x2d0) != 9)) ||
       ((iVar3 = *(int2 *)(iVar1 + 0x5c), iVar3 == -1 || (*(int4 *)(iVar5 + (int8)iVar3 * 0x2d0) != 9))))
    goto code_r0x00011d471348;
    *(xunknown1 *)(iVar10 + 0x124) = 2;
  }
  *(xunknown1 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x139) = xVar4;
code_r0x00011d4712bc:
  iVar7 = func_0x00011ca37b2c(*(xunknown4 *)(iRam000000011d4715a8 + ((uint8)uVar2 & 0xff) * 4));
  if (iVar7 == 0) {
    *(xunknown4 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 0x7c) = 1;
    return 0;
  }
  if ((((*puRam000000011d471560 & 1) == 0) || ((*(uint2 *)*pxRam000000011d471568 >> 2 & 1) == 0)) ||
     (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 == (code *)0x0)) {
    return 0x102;
  }
  (*pcVar8)(xRam000000011d4715b0,0x2bd,xRam000000011d471580,xRam000000011d471578,0x2bd,xRam000000011d471570,
            (int8)*(int2 *)(iRam000000011d471558 + uVar12 * 0x2d0 + 4));
  return 0x102;
}
