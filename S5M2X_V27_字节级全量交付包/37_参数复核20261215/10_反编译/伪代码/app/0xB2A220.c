
xunknown8 F_B2A220(int8 param_1)

{
  int4 iVar1;
  int4 iVar2;
  xunknown8 xVar3;
  xunknown4 xVar4;
  uint8 uVar5;
  uint8 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uStack_18;
  uint4 uStack_14;
  uint4 uStack_10;
  uint4 uStack_c;
  uint4 uStack_8;
  uint4 uStack_4;
  
  uStack_10 = 0;
  xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0,0x900);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0,&uStack_18);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0,uStack_18 & 0xfffff7ff);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  iVar1 = func_0x00011d5586b0(param_1,0x187);
  xVar4 = *(xunknown4 *)(param_1 + 0x18);
  xVar3 = *(xunknown8 *)(param_1 + 0x10);
  if ((iVar1 != 0) && (*(int4 *)(param_1 + 0x8c) == 1)) {
    uStack_4 = 0;
    xVar3 = func_0x00011d568540(xVar3,xVar4,0x3a8);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x3a8,uStack_4 | 2);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar4 = *(xunknown4 *)(param_1 + 0x18);
    xVar3 = *(xunknown8 *)(param_1 + 0x10);
  }
  xVar3 = func_0x00011d568600(xVar3,xVar4,0x3c,0xffffffff);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x3c,0);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  xVar4 = *(xunknown4 *)(param_1 + 0x18);
  xVar3 = *(xunknown8 *)(param_1 + 0x10);
  if (*(int4 *)(param_1 + 0xd0) == 0) {
    xVar3 = func_0x00011d568600(xVar3,xVar4,0x41c,*(xunknown4 *)(param_1 + 0x9c));
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x418,
                                *(xunknown4 *)(param_1 + 0x9c));
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x428,
                                *(xunknown4 *)(param_1 + 0x9c));
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x420,
                                *(xunknown4 *)(param_1 + 0x9c));
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x424,
                                *(xunknown4 *)(param_1 + 0x9c));
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar4 = *(xunknown4 *)(param_1 + 0x18);
    xVar3 = *(xunknown8 *)(param_1 + 0x10);
  }
  xVar3 = func_0x00011d568540(xVar3,xVar4,*(int4 *)(param_1 + 0x90) + 0x100,&uStack_14);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  uVar7 = uStack_14 | 1;
  if (*(int4 *)(param_1 + 0x20) - 0x4301U < 2) {
    uVar7 = uStack_14 | 3;
  }
  uStack_14 = uVar7;
  xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),
                              *(int4 *)(param_1 + 0x90) + 0x100);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  iVar1 = *(int4 *)(param_1 + 0x1c);
  if (iVar1 == 0x4000) {
    if (*(int4 *)(param_1 + 0x20) == 21000 || *(int4 *)(param_1 + 0x20) == 0x5222) {
      xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x10c,0x1d90880);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
      iVar1 = *(int4 *)(param_1 + 0x1c);
      goto code_r0x00011d56033c;
    }
  }
  else {
code_r0x00011d56033c:
    if (iVar1 == 0x1000) {
      if (*(int4 *)(param_1 + 0x20) == 0x5039 || *(int4 *)(param_1 + 0x20) == 0x5040) goto code_r0x00011d56075c;
    }
    else if ((iVar1 == 0x2000) && (*(int4 *)(param_1 + 0x20) == 0x5140)) {
code_r0x00011d56075c:
      xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x10c,0x15a0880);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
    }
  }
  iVar1 = func_0x00011d5586b0(param_1,0x6e);
  if ((iVar1 == 0) || (*(uint4 *)(param_1 + 0x20) < 0x5422)) {
    if ((uStack_10 == 0) &&
       (xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),
                                    *(int4 *)(param_1 + 0x90) + 0x104,&uStack_10), (int4)xVar3 < 0)) {
      return xVar3;
    }
    uStack_10 = uStack_10 | 0x8000;
  }
  if ((*(int4 *)(param_1 + 0x1c) == 0x2000) && (*(int4 *)(param_1 + 0x20) == 0x5108)) {
    xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x480,&uStack_14);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    uStack_14 = uStack_14 & 0xffffff7f | 8;
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x480);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
  }
  xVar3 = F_B29EC0(param_1,*(xunknown8 *)(*(int8 *)(*(int8 *)(param_1 + 8) + 0x38) + 0x1b0));
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  if ((0x3ff < *(uint4 *)(param_1 + 0x1c) && *(uint4 *)(param_1 + 0x1c) != 0x420) &&
     (iVar1 = func_0x00011d5586b0(param_1,0x13b), iVar1 == 0)) {
    if ((uStack_10 == 0) &&
       (xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),
                                    *(int4 *)(param_1 + 0x90) + 0x104,&uStack_10), (int4)xVar3 < 0)) {
      return xVar3;
    }
    uStack_10 = uStack_10 | 0x10;
  }
  if (*(int4 *)(param_1 + 0x268) != 0) {
    xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x414,&uStack_4);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    uStack_4 = uStack_4 & 0xffffff00 | (uint4)*(uint1 *)(param_1 + 0x268);
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x414);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
  }
  iVar1 = *(int4 *)(param_1 + 0x1c);
  if (iVar1 == 0x1000) {
    if (*(int4 *)(param_1 + 0x20) == 0x5035) {
      xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x414,&uStack_14);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
      uStack_14 = uStack_14 | 0x1000;
      xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x414);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
      iVar1 = *(int4 *)(param_1 + 0x1c);
      goto code_r0x00011d560408;
    }
code_r0x00011d56042c:
    uVar7 = uStack_10;
    iVar1 = func_0x00011d5586b0(param_1,0xeb);
    if (iVar1 != 0) {
      iVar1 = func_0x00011d5586b0(param_1,0x160);
      if (iVar1 == 0) goto code_r0x00011d5606b8;
    }
  }
  else {
code_r0x00011d560408:
    uVar7 = uStack_10;
    if (iVar1 == 0x4000) {
      if (*(int4 *)(param_1 + 0x20) != 0x5222) goto code_r0x00011d56042c;
    }
    else if ((iVar1 != 0x2000) || (*(int4 *)(param_1 + 0x20) != 0x5108)) goto code_r0x00011d56042c;
code_r0x00011d5606b8:
    if (uVar7 == 0) {
      xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),
                                  *(int4 *)(param_1 + 0x90) + 0x104,&uStack_10);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
      uVar7 = uStack_10;
    }
    uVar7 = uVar7 | 0x80;
    uStack_10 = uVar7;
  }
  iVar1 = func_0x00011d5586b0(param_1,0x13f);
  if ((iVar1 == 0) || (iVar1 = func_0x00011d5586b0(param_1,0x180), iVar1 != 0)) {
    if ((*(int4 *)(param_1 + 0x1c) == 0x880) && (*(int4 *)(param_1 + 0x20) == 0x5106)) goto code_r0x00011d56096c;
code_r0x00011d560788:
    uVar6 = (uint8)*(uint4 *)(param_1 + 0x18);
    xVar3 = *(xunknown8 *)(param_1 + 0x10);
    if (uVar7 == 0) {
      xVar3 = func_0x00011d568540(xVar3,uVar6,*(int4 *)(param_1 + 0x90) + 0x104,&uStack_10);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
      uVar6 = (uint8)*(uint4 *)(param_1 + 0x18);
      xVar3 = *(xunknown8 *)(param_1 + 0x10);
      uVar7 = uStack_10;
    }
  }
  else {
    if ((uVar7 == 0) &&
       (xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),
                                    *(int4 *)(param_1 + 0x90) + 0x104,&uStack_10), (int4)xVar3 < 0)) {
      return xVar3;
    }
    uVar7 = uStack_10 | 0x400000;
    if ((*(int4 *)(param_1 + 0x1c) == 0x880) && (uStack_10 = uVar7, *(int4 *)(param_1 + 0x20) == 0x5106)) {
code_r0x00011d56096c:
      *(xunknown4 *)(*(int8 *)(param_1 + 8) + 0xf0) = 140000;
      goto code_r0x00011d560788;
    }
    uVar6 = (uint8)*(uint4 *)(param_1 + 0x18);
    xVar3 = *(xunknown8 *)(param_1 + 0x10);
  }
  uStack_10 = uVar7 | 0x30000;
  uVar5 = (uint8)uStack_10;
  iVar1 = func_0x00011d5586b0(param_1,0xe7);
  if (iVar1 != 0) {
    iVar1 = func_0x00011d5586b0(param_1,0x17c);
    if (iVar1 == 0) {
      uStack_10 = uVar7 | 0x30040;
      uVar5 = (uint8)uStack_10;
      iVar1 = func_0x00011d5586b0(param_1,0xe7);
      if (iVar1 == 0) goto code_r0x00011d5604b0;
    }
    iVar1 = func_0x00011d5586b0(param_1,0x17f);
    if (iVar1 == 0) {
      uStack_10 = uStack_10 | 8;
      uVar5 = (uint8)uStack_10;
    }
  }
code_r0x00011d5604b0:
  xVar3 = func_0x00011d568600(xVar3,uVar6 & 0xffffffff,*(int4 *)(param_1 + 0x90) + 0x104,uVar5 & 0xffffffff);
  if ((int4)xVar3 < 0) {
    return xVar3;
  }
  xVar4 = *(xunknown4 *)(param_1 + 0x18);
  iVar1 = *(int4 *)(param_1 + 0x1c);
  uVar7 = *(uint4 *)(param_1 + 0x20);
  xVar3 = *(xunknown8 *)(param_1 + 0x10);
  if (iVar1 == 0x2000) {
    if ((uVar7 == 0x5108) || (uVar7 == 0xffff5450)) goto code_r0x00011d56086c;
code_r0x00011d560940:
    if (*(uint4 *)(param_1 + 0x20) < 0x5421) goto code_r0x00011d560544;
code_r0x00011d560510:
    iVar1 = func_0x00011d5586b0(param_1,1);
    if (iVar1 != 0) {
      xVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x10c,&uStack_14);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
      uStack_14 = uStack_14 | 0x20000;
      xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x10c);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
    }
  }
  else {
    if (iVar1 == 800) {
      if ((uVar7 != 0x5007) && (uVar7 != 0x5303)) goto code_r0x00011d560940;
code_r0x00011d56086c:
      xVar3 = func_0x00011d568600(xVar3,xVar4,8,0x2200);
      if ((int4)xVar3 < 0) {
        return xVar3;
      }
    }
    else {
      if (iVar1 == 0x880) {
        if (uVar7 != 0x5106) {
code_r0x00011d560504:
          if (uVar7 < 0x5421) goto code_r0x00011d560544;
          goto code_r0x00011d560510;
        }
        goto code_r0x00011d56086c;
      }
      if (iVar1 == 0x400) {
        if (uVar7 != 0x4645) goto code_r0x00011d560504;
        goto code_r0x00011d56086c;
      }
    }
    if (0x5420 < *(uint4 *)(param_1 + 0x20)) goto code_r0x00011d560510;
  }
  xVar4 = *(xunknown4 *)(param_1 + 0x18);
  xVar3 = *(xunknown8 *)(param_1 + 0x10);
  if ((*(int4 *)(param_1 + 0x1c) == 0x2500) && (*(int4 *)(param_1 + 0x20) == 0x5422)) {
    xVar3 = func_0x00011d568540(xVar3,xVar4,0x90,&uStack_14);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    uStack_14 = uStack_14 & 0xfffffffc | 2;
    xVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x90);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    xVar4 = *(xunknown4 *)(param_1 + 0x18);
    xVar3 = *(xunknown8 *)(param_1 + 0x10);
  }
code_r0x00011d560544:
  iVar1 = func_0x00011d56ad70(xVar3,0,&uStack_c,&uStack_8);
  if (iVar1 != -0xd) {
    uVar7 = 0xffffffff;
    iVar1 = 0;
    do {
      iVar2 = func_0x00011d56ad70(xVar3,iVar1,&uStack_c,&uStack_8);
      if (iVar2 == 0) {
        uVar8 = uStack_c >> 4 & 1;
        if ((uVar7 != 0xffffffff) && (uVar8 != uVar7)) {
          func_0x00011d551200(xRam000000011d560af0);
          return 0;
        }
        iVar2 = ((uStack_c >> 1) + 0x70) * 4;
        uVar7 = uStack_c & 1;
        uStack_8 = uStack_8 & 0xffff;
        func_0x00011d568540(xVar3,xVar4,iVar2,&uStack_4);
        uStack_4 = uStack_8 << (uint8)(uVar7 << 4) | uStack_4;
        func_0x00011d568600(xVar3,xVar4,iVar2);
        uVar7 = uVar8;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0x10);
    if (uVar7 != 0xffffffff) {
      func_0x00011d568600(xVar3,xVar4,0xec,uVar7 << 8 | 1);
    }
  }
  return 0;
}
