
xunknown8 F_1872B0(int8 param_1,int8 param_2,xunknown4 *param_3)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  xunknown4 *pxVar3;
  uint8 uVar4;
  int4 iVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint1 uVar8;
  char cVar9;
  uint4 uVar10;
  xunknown4 xVar11;
  xunknown8 xVar12;
  xunknown8 xVar13;
  
  uVar6 = *(uint1 *)(param_2 + 0x180);
  uVar7 = *(uint1 *)(param_2 + 0x405);
  xVar13 = *(xunknown8 *)(param_2 + 0x148);
  uVar4 = *(uint8 *)(param_2 + 0x150);
  if (param_3 == (xunknown4 *)0x0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x13d);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bdbe0,0x13e);
    return 1;
  }
  xVar11 = 3;
  uVar8 = uVar7 & *(uint1 *)(param_2 + 0x431);
  if ((uVar8 == 0) && (xVar11 = 2, uVar7 != 0)) {
    xVar11 = 3;
  }
  *param_3 = xVar11;
  param_3[1] = (uint4)uVar6;
  iVar1 = param_1 + 0x20;
  cVar9 = func_0x00011f56f140(*(xunknown4 *)(param_2 + 0x29c));
  if (cVar9 == '\0') {
    pxVar2 = param_3 + 2;
    pxVar3 = param_3 + 4;
    cVar9 = func_0x00011f56f130(*(xunknown4 *)(param_2 + 0x29c));
    if (cVar9 != '\0') {
      cVar9 = func_0x00011f563db0(iVar1,0,pxVar2,pxVar3);
      if (cVar9 == '\0') {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x153);
        xVar13 = 0x153;
code_r0x00011f59d628:
        func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bdbe0,xVar13);
        return 1;
      }
      cVar9 = func_0x00011f563d40(iVar1,0,param_3 + 6,param_3 + 8);
      if (cVar9 == '\0') {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x154);
        xVar13 = 0x154;
        goto code_r0x00011f59d628;
      }
      goto code_r0x00011f59d334;
    }
    cVar9 = func_0x00011f56ef00(*(xunknown4 *)(param_2 + 0x3a8));
    if (cVar9 == '\0') {
      cVar9 = func_0x00011f563db0(iVar1,0,pxVar2,pxVar3);
      if (cVar9 == '\0') {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x15c);
        xVar13 = 0x15c;
        goto code_r0x00011f59d628;
      }
      cVar9 = func_0x00011f563d40(iVar1,0,param_3 + 6,param_3 + 8);
      if (cVar9 == '\0') {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x15d);
        xVar13 = 0x15d;
        goto code_r0x00011f59d628;
      }
      goto code_r0x00011f59d334;
    }
    cVar9 = func_0x00011f563db0(iVar1,1,pxVar2,pxVar3);
    if (cVar9 == '\0') {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x158);
      xVar13 = 0x158;
      goto code_r0x00011f59d628;
    }
    cVar9 = func_0x00011f563d40(iVar1,1,param_3 + 6,param_3 + 8);
    if (cVar9 == '\0') {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x159);
      xVar13 = 0x159;
      goto code_r0x00011f59d628;
    }
    *(xunknown1 *)(param_3 + 0x21) = 1;
  }
  else {
    cVar9 = func_0x00011f563d40(iVar1,0,param_3 + 6,param_3 + 8);
    if (cVar9 == '\0') {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,0x14f);
      func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bdbe0,0x14f);
      return 1;
    }
code_r0x00011f59d334:
    *(xunknown1 *)(param_3 + 0x21) = 2;
  }
  xVar11 = 1;
  param_3[10] = 1;
  if (uVar8 == 0 && uVar7 == 1) {
    param_3[0xc] = 1;
    *(xunknown8 *)(param_3 + 0xd) = 0;
    *(xunknown8 *)(param_3 + 0x10) = 0;
    param_3[0x12] = 0;
    param_3[0x18] = 0;
    *(xunknown8 *)(param_3 + 0x16) = 0;
    *(xunknown8 *)(param_3 + 0x14) = 0;
  }
  else {
    if (*(int4 *)(param_2 + 0x400) == 4) {
      xVar11 = 2;
    }
    else if (*(int4 *)(param_2 + 0x400) != 6) {
      xVar13 = 0x170;
      goto code_r0x00011f59d37c;
    }
    param_3[0xc] = xVar11;
    xVar11 = func_0x00011f560fe0(*(xunknown4 *)(param_2 + 0x410));
    param_3[0xd] = xVar11;
    uVar10 = *(uint4 *)(param_2 + 0x408);
    if (uVar10 == 2) {
code_r0x00011f59d7b4:
      param_3[0xe] = uVar10;
    }
    else if (uVar10 < 2) {
      param_3[0xe] = 1;
    }
    else {
      if (uVar10 == 3) {
        uVar10 = 4;
        goto code_r0x00011f59d7b4;
      }
      if (uVar10 != 4) {
        xVar13 = 0x184;
        goto code_r0x00011f59d37c;
      }
      param_3[0xe] = 6;
    }
    if (*(int4 *)(param_2 + 0x414) == 0xff) {
      xVar13 = 0x187;
      goto code_r0x00011f59d37c;
    }
    param_3[0xf] = *(int4 *)(param_2 + 0x414);
    if (*(int4 *)(param_2 + 0x410) == 0) {
      param_3[0x11] = 0x400;
    }
    else {
      if (*(int4 *)(param_2 + 0x410) != 4) {
        xVar13 = 0x18e;
        goto code_r0x00011f59d37c;
      }
      param_3[0x11] = 0x800;
    }
    xVar11 = func_0x00011f560d10(*(xunknown4 *)(param_2 + 0x418));
    param_3[0x10] = xVar11;
    xVar11 = func_0x00011f561180(*(xunknown4 *)(param_2 + 0x418));
    param_3[0x12] = xVar11;
    xVar12 = func_0x00011f59d1d0(param_1,*(xunknown4 *)(param_2 + 0x418));
    *(xunknown8 *)(param_3 + 0x14) = xVar12;
    if (uVar4 < (uint8)(uint4)param_3[0x12] * 0x32) {
      xVar13 = 0x199;
      goto code_r0x00011f59d37c;
    }
    *(xunknown8 *)(param_3 + 0x16) = xVar13;
    param_3[0x18] = (int4)uVar4;
  }
  if (*(int4 *)(param_2 + 0x42c) == 0) {
    param_3[0x1b] = 0;
  }
  else {
    if (*(int4 *)(param_2 + 0x42c) != 1) {
      return 2;
    }
    param_3[0x1b] = 1;
  }
  iVar5 = *(int4 *)(param_2 + 4);
  *(uint1 *)(param_3 + 0x19) = uVar8;
  xVar11 = 0x20207471;
  if (1 < iVar5 - 0xcU && iVar5 != 0x11) {
    xVar11 = 0x3234706d;
  }
  *(xunknown4 *)((int8)param_3 + 0x65) = xVar11;
  iVar5 = *(int4 *)(param_2 + 0x164);
  xVar11 = func_0x00011f56f9a0(*(xunknown4 *)(param_2 + 4),iVar5,*(xunknown4 *)(param_2 + 0x168),
                               *(xunknown1 *)(param_2 + 0x24));
  param_3[0x1c] = xVar11;
  xVar11 = func_0x00011f561400(*(xunknown4 *)(param_2 + 0x400),*(xunknown1 *)(param_2 + 0x423));
  param_3[0x1d] = xVar11;
  if (iVar5 == 0x18) {
    xVar11 = func_0x00011f8b7130();
    param_3[0x1f] = xVar11;
  }
  cVar9 = func_0x00011f56ef70(*(xunknown4 *)(param_2 + 4));
  if (cVar9 == '\0') {
    cVar9 = func_0x00011f56efb0(*(xunknown4 *)(param_2 + 4));
    if (cVar9 == '\0') {
      uVar6 = *(uint1 *)(param_2 + 0x2dc);
      goto code_r0x00011f59d4b4;
    }
code_r0x00011f59d7a4:
    param_3[0x1e] = 1;
  }
  else {
    uVar6 = *(uint1 *)(param_2 + 0x2f0);
code_r0x00011f59d4b4:
    uVar10 = (uint4)uVar6;
    if (uVar10 != 2) {
      if (uVar10 < 2) goto code_r0x00011f59d7a4;
      if ((uVar10 != 3) && (uVar10 != 4)) {
        xVar13 = 0x1da;
code_r0x00011f59d37c:
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,xVar13);
        return 2;
      }
    }
    param_3[0x1e] = uVar10;
  }
  param_3[0x20] = *(xunknown4 *)(param_2 + 0x444);
  return 0;
}
