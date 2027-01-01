
xunknown8 F_A65CA0(int2 param_1,int4 param_2)

{
  uint4 uVar1;
  int2 iVar2;
  xunknown1 xVar3;
  int8 iVar4;
  char cVar5;
  int4 iVar6;
  code *pcVar7;
  int8 iVar8;
  int8 iVar9;
  xunknown8 xVar10;
  int8 iVar11;
  uint8 uVar12;
  xunknown8 xStack_b0;
  xunknown8 xStack_a8;
  xunknown8 xStack_a0;
  xunknown8 xStack_98;
  xunknown8 xStack_90;
  xunknown8 xStack_88;
  xunknown4 xStack_80;
  xunknown8 xStack_7c;
  xunknown8 xStack_74;
  xunknown8 xStack_6c;
  xunknown8 xStack_64;
  xunknown8 xStack_5c;
  xunknown8 xStack_54;
  xunknown8 xStack_4c;
  xunknown8 xStack_44;
  xunknown8 xStack_3c;
  xunknown8 xStack_34;
  xunknown8 xStack_2c;
  xunknown8 xStack_24;
  xunknown8 xStack_1c;
  xunknown8 xStack_14;
  xunknown8 xStack_c;
  xunknown4 xStack_4;
  
  iVar4 = iRam000000011d49c2a8;
  uVar12 = (uint8)param_1;
  xStack_74 = 0;
  xStack_6c = 0;
  xStack_54 = 0;
  xStack_4c = 0;
  xStack_34 = 0;
  xStack_2c = 0;
  xStack_1c = 0;
  xStack_14 = 0;
  xStack_80 = 5;
  xStack_64 = 0x900000000;
  xStack_24 = 0x100000000;
  xStack_c = 0;
  xStack_4 = 0;
  xStack_7c = 0x30001;
  xStack_5c = 1;
  xStack_44 = 0xb00000000;
  xStack_3c = 0xff;
  xStack_b0 = *pxRam000000011d49c2a0;
  xStack_a8 = pxRam000000011d49c2a0[1];
  xStack_a0 = pxRam000000011d49c2a0[2];
  xStack_98 = pxRam000000011d49c2a0[3];
  xStack_90 = pxRam000000011d49c2a0[4];
  xStack_88 = pxRam000000011d49c2a0[5];
  iVar11 = iRam000000011d49c2a8 + uVar12 * 0x2d0;
  uVar1 = *(uint4 *)(iVar11 + 8);
  xVar3 = (xunknown1)uVar1;
  if (param_2 != 0) {
    if (*(int8 *)(iVar11 + 0x28) == 0) {
      if ((*puRam000000011d49c2b0 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar11 + 4);
      xVar10 = 0x338;
code_r0x00011d49bec0:
      (*pcVar7)(xRam000000011d49c2d8,xVar10,xRam000000011d49c2d0,xRam000000011d49c2c8,xVar10,xRam000000011d49c2c0,
                (int8)iVar2);
      return 0x102;
    }
    cVar5 = func_0x00011d40ac10(uVar12 & 0xffffffff,&xStack_80,4);
    if (cVar5 != '\0') {
      if ((*puRam000000011d49c2b0 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar11 + 4);
      xVar10 = 0x342;
code_r0x00011d49be58:
      (*pcVar7)(xRam000000011d49c2e0,xVar10,xRam000000011d49c2d0,xRam000000011d49c2c8,xVar10,xRam000000011d49c2c0,
                (int8)iVar2);
      return 0x102;
    }
    cVar5 = func_0x00011d40ada0(uVar12 & 0xffffffff,&xStack_b0,1);
    if (cVar5 != '\0') {
      if ((*puRam000000011d49c2b0 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar11 + 4);
      xVar10 = 0x34c;
code_r0x00011d49bf98:
      (*pcVar7)(xRam000000011d49c2e8,xVar10,xRam000000011d49c2d0,xRam000000011d49c2c8,xVar10,xRam000000011d49c2c0,
                (int8)iVar2);
      return 0x102;
    }
    func_0x00011d40b6f0(uVar12 & 0xffffffff);
    iVar8 = (int8)*(int2 *)(iVar11 + 0x192);
    *(xunknown4 *)(iVar11 + 0x274) = 0;
    if (*(int2 *)(iVar11 + 0x192) == -1) {
      iVar8 = -1;
    }
    else {
      iVar9 = iVar4 + iVar8 * 0x2d0;
      if (*(int4 *)(iVar4 + iVar8 * 0x2d0) == 1) {
        *(xunknown1 *)(iVar11 + 0x264) = 1;
        iVar2 = *(int2 *)(iVar9 + 0x5a);
        if (((iVar2 == -1) || (*(int4 *)(iVar4 + (int8)iVar2 * 0x2d0) != 0xe)) ||
           ((iVar2 = *(int2 *)(iVar9 + 0x5c), iVar2 == -1 || (*(int4 *)(iVar4 + (int8)iVar2 * 0x2d0) != 0xe))))
        goto code_r0x00011d49c1d0;
        *(xunknown1 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x264) = 2;
        goto code_r0x00011d49c1b8;
      }
    }
    cVar5 = *(char *)(iRam000000011d49c2a8 + iVar8 * 0x2d0 + 0x124);
    *(char *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x264) = cVar5;
    if (cVar5 == '\x01') {
code_r0x00011d49c1d0:
      *(xunknown1 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x279) = 0;
      return 0;
    }
code_r0x00011d49c1b8:
    *(xunknown1 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x279) = xVar3;
    return 0;
  }
  func_0x00011d40ba20(uVar12 & 0xffffffff);
  if (*(int8 *)(iVar11 + 0x28) == 0) {
    if ((*puRam000000011d49c2b0 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar7 = (code *)func_0x00011ca368dc();
    if (pcVar7 == (code *)0x0) {
      return 0x102;
    }
    iVar2 = *(int2 *)(iVar11 + 4);
    xVar10 = 0x2e7;
    goto code_r0x00011d49bec0;
  }
  cVar5 = func_0x00011d40ac10(uVar12 & 0xffffffff,&xStack_80,4);
  if (cVar5 != '\0') {
    if ((*puRam000000011d49c2b0 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar7 = (code *)func_0x00011ca368dc();
    if (pcVar7 == (code *)0x0) {
      return 0x102;
    }
    iVar2 = *(int2 *)(iVar11 + 4);
    xVar10 = 0x2f1;
    goto code_r0x00011d49be58;
  }
  cVar5 = func_0x00011d40ada0(uVar12 & 0xffffffff,&xStack_b0,1);
  if (cVar5 != '\0') {
    if ((*puRam000000011d49c2b0 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar7 = (code *)func_0x00011ca368dc();
    if (pcVar7 == (code *)0x0) {
      return 0x102;
    }
    iVar2 = *(int2 *)(iVar11 + 4);
    xVar10 = 0x2fb;
    goto code_r0x00011d49bf98;
  }
  func_0x00011d40b650(uVar12 & 0xffffffff);
  iVar8 = (int8)*(int2 *)(iVar11 + 0x52);
  if (*(int2 *)(iVar11 + 0x52) == -1) {
    iVar8 = -1;
    *(xunknown4 *)(iVar11 + 0x78) = 0;
    *(xunknown4 *)(iVar11 + 0x134) = 0;
code_r0x00011d49c130:
    cVar5 = *(char *)(iRam000000011d49c2a8 + iVar8 * 0x2d0 + 0x124);
    *(char *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x124) = cVar5;
    if (cVar5 != '\x01') {
code_r0x00011d49c154:
      *(xunknown1 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x139) = xVar3;
      goto code_r0x00011d49c040;
    }
  }
  else {
    iVar9 = iVar8 * 0x2d0;
    if (*(int4 *)(iVar4 + iVar9) == 0xb) {
      *(xunknown4 *)(iVar11 + 0x78) = 2;
      *(xunknown4 *)(iVar11 + 0x134) = 0;
      goto code_r0x00011d49c130;
    }
    *(xunknown4 *)(iVar11 + 0x78) = 0;
    *(xunknown4 *)(iVar11 + 0x134) = 0;
    if (*(int4 *)(iVar4 + iVar9) != 1) goto code_r0x00011d49c130;
    *(xunknown1 *)(iVar11 + 0x124) = 1;
    iVar2 = *(int2 *)(iVar4 + iVar9 + 0x5a);
    if ((((iVar2 != -1) && (*(int4 *)(iVar4 + (int8)iVar2 * 0x2d0) == 0xe)) &&
        (iVar2 = *(int2 *)(iVar4 + iVar9 + 0x5c), iVar2 != -1)) &&
       (*(int4 *)(iRam000000011d49c2a8 + (int8)iVar2 * 0x2d0) == 0xe)) {
      *(xunknown1 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x124) = 2;
      goto code_r0x00011d49c154;
    }
  }
  *(xunknown1 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 0x139) = 0;
code_r0x00011d49c040:
  iVar6 = func_0x00011ca37b2c(*(xunknown4 *)(iRam000000011d49c2f0 + (uint8)uVar1 * 4));
  if (iVar6 == 0) {
    func_0x00011d40ba20(uVar12 & 0xffffffff,1);
    return 0;
  }
  if ((((*puRam000000011d49c2b0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49c2b8 >> 2 & 1) == 0)) ||
     (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)) {
    return 0x102;
  }
  (*pcVar7)(xRam000000011d49c2f8,0x32a,xRam000000011d49c2d0,xRam000000011d49c2c8,0x32a,xRam000000011d49c2c0,
            (int8)*(int2 *)(iRam000000011d49c2a8 + uVar12 * 0x2d0 + 4));
  return 0x102;
}
