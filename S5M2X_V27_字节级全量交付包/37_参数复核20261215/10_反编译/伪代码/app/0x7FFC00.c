
void F_7FFC00(int8 param_1,uint4 param_2,uint4 param_3)

{
  uint1 uVar1;
  uint1 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint4 uVar6;
  int4 iVar7;
  uint8 uVar8;
  uint8 uVar9;
  xunknown1 xVar10;
  uint8 uVar11;
  int8 iVar12;
  xunknown8 xVar13;
  
  param_2 = param_2 & 0xffff;
  if ((uint4)*(uint1 *)(param_1 + 0x12) == (uint4)*(uint1 *)(param_1 + 0x13)) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
code_r0x00011d2361fc:
    *(xunknown1 *)(param_1 + 0x18) = xVar10;
    uVar1 = *(uint1 *)(param_1 + 0x13);
    uVar2 = *(uint1 *)(param_1 + 0x14);
    if (uVar1 == uVar2) goto code_r0x00011d235cf8;
code_r0x00011d236210:
    if ((uint4)*(uint2 *)(param_1 + 0x1e) == (uint4)*(uint2 *)(param_1 + 0x20)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236318:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar2 - (uint4)uVar1;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x20) - (uint4)*(uint2 *)(param_1 + 0x1e);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236318;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x19) = xVar10;
    uVar1 = *(uint1 *)(param_1 + 0x14);
    uVar2 = *(uint1 *)(param_1 + 0x15);
    if (uVar1 != uVar2) goto code_r0x00011d236344;
code_r0x00011d235d64:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x1a) = 0;
    uVar1 = *(uint1 *)(param_1 + 0x15);
    uVar2 = *(uint1 *)(param_1 + 0x16);
    if (uVar1 == uVar2) goto code_r0x00011d235dd0;
code_r0x00011d236478:
    if ((uint4)*(uint2 *)(param_1 + 0x22) == (uint4)*(uint2 *)(param_1 + 0x24)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236580:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar2 - (uint4)uVar1;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x24) - (uint4)*(uint2 *)(param_1 + 0x22);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236580;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x1b) = xVar10;
    uVar1 = *(uint1 *)(param_1 + 0x16);
    uVar2 = *(uint1 *)(param_1 + 0x17);
    if (uVar1 != uVar2) goto code_r0x00011d2365ac;
code_r0x00011d235e3c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x1c) = 0;
    uVar1 = *(uint1 *)(param_1 + 0x17);
    if (uVar1 == param_2) goto code_r0x00011d235ea4;
code_r0x00011d2366dc:
    uVar3 = *(uint2 *)(param_1 + 0x26);
    if (uVar3 != 0x3ff) {
      param_2 = param_2 - uVar1;
      iVar7 = 0x3ff - (uint4)uVar3;
      if (iVar7 != 0) {
        if (iVar7 < 1) {
          uVar9 = -(uint8)(-param_2 >> 0x1f);
          uVar8 = uVar9 & 0xffff000000000000 | (uint8)-param_2 << 0x10;
          iVar7 = -iVar7;
          uVar11 = (uint8)iVar7;
          if ((int8)uVar9 < 0) {
            iVar7 = uVar3 - 0x3fe;
            goto code_r0x00011d237218;
          }
code_r0x00011d236ec0:
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar8 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
        else {
          uVar8 = -(uint8)(param_2 >> 0x1f) & 0xffff000000000000 | (uint8)param_2 << 0x10;
          uVar11 = (uint8)iVar7;
          if (-1 < (int8)-(uint8)(param_2 >> 0x1f)) goto code_r0x00011d236ec0;
          iVar7 = 0x400 - (uint4)uVar3;
code_r0x00011d237218:
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar8 - (int8)(iVar7 / 2 + -1)) / (int8)uVar11);
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(~uVar6 >> 0x1f);
        if (uVar6 == 0x7fffffff) goto code_r0x00011d236740;
        func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
        if ((int4)uVar6 < 1) {
          xVar10 = 0;
        }
        else {
          if (0x3fc00 < (int4)uVar6) {
            uVar6 = 0x3fc00;
          }
          xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
        }
        goto code_r0x00011d236758;
      }
      if (-1 < (int4)param_2) goto code_r0x00011d236700;
      xVar13 = 0;
      goto code_r0x00011d235ea8;
    }
code_r0x00011d236700:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
code_r0x00011d236740:
    func_0x00011d3c1460(1);
    xVar10 = 0xff;
code_r0x00011d236758:
    *(xunknown1 *)(param_1 + 0x1d) = xVar10;
    uVar3 = *(uint2 *)(param_1 + 0x38);
    uVar4 = *(uint2 *)(param_1 + 0x3a);
    if (uVar3 != uVar4) goto code_r0x00011d23676c;
code_r0x00011d235f14:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x44) = 0;
    uVar3 = *(uint2 *)(param_1 + 0x3a);
    uVar4 = *(uint2 *)(param_1 + 0x3c);
    if (uVar3 == uVar4) goto code_r0x00011d235f80;
code_r0x00011d236830:
    if ((uint4)*(uint2 *)(param_1 + 0x4a) == (uint4)*(uint2 *)(param_1 + 0x4c)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236938:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar4 - (uint4)uVar3;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x4c) - (uint4)*(uint2 *)(param_1 + 0x4a);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236938;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x45) = xVar10;
    uVar3 = *(uint2 *)(param_1 + 0x3c);
    uVar4 = *(uint2 *)(param_1 + 0x3e);
    if (uVar3 != uVar4) goto code_r0x00011d236964;
code_r0x00011d235fec:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x46) = 0;
    uVar3 = *(uint2 *)(param_1 + 0x3e);
    uVar4 = *(uint2 *)(param_1 + 0x40);
    if (uVar3 == uVar4) goto code_r0x00011d236058;
code_r0x00011d236a98:
    if ((uint4)*(uint2 *)(param_1 + 0x4e) == (uint4)*(uint2 *)(param_1 + 0x50)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236ba0:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar4 - (uint4)uVar3;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x50) - (uint4)*(uint2 *)(param_1 + 0x4e);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236ba0;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x47) = xVar10;
    uVar3 = *(uint2 *)(param_1 + 0x40);
    uVar4 = *(uint2 *)(param_1 + 0x42);
    if (uVar3 != uVar4) goto code_r0x00011d236bcc;
code_r0x00011d2360c4:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x48) = 0;
    uVar3 = *(uint2 *)(param_1 + 0x42);
  }
  else {
    uVar3 = *(uint2 *)(param_1 + 0x1e);
    uVar9 = (uint8)uVar3;
    if (uVar3 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d2370b4:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
      goto code_r0x00011d2361fc;
    }
    uVar6 = (uint4)*(uint1 *)(param_1 + 0x13) - (uint4)*(uint1 *)(param_1 + 0x12);
    uVar11 = -(uint8)(uVar6 >> 0x1f);
    uVar8 = uVar11 & 0xffff000000000000 | (uint8)uVar6 << 0x10;
    if ((int8)uVar11 < 0) {
      uVar6 = 0;
      if (uVar9 != 0) {
        uVar6 = (uint4)((int8)(uVar8 - (int8)(((int4)(uVar3 + 1) >> 1) + -1)) / (int8)uVar9);
      }
    }
    else {
      uVar6 = 0;
      if (uVar9 != 0) {
        uVar6 = (uint4)(((uVar3 >> 1) + uVar8) / uVar9);
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar6 >> 0x1f);
    if (uVar6 == 0x7fffffff) goto code_r0x00011d2370b4;
    func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
    if ((int4)uVar6 < 1) {
      xVar10 = 0;
      goto code_r0x00011d2361fc;
    }
    if (0x3fc00 < (int4)uVar6) {
      uVar6 = 0x3fc00;
    }
    *(char *)(param_1 + 0x18) = (char)(uVar6 + 0x200 >> 10);
    uVar1 = *(uint1 *)(param_1 + 0x13);
    uVar2 = *(uint1 *)(param_1 + 0x14);
    if (uVar1 != uVar2) goto code_r0x00011d236210;
code_r0x00011d235cf8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x19) = 0;
    uVar1 = *(uint1 *)(param_1 + 0x14);
    uVar2 = *(uint1 *)(param_1 + 0x15);
    if (uVar1 == uVar2) goto code_r0x00011d235d64;
code_r0x00011d236344:
    if ((uint4)*(uint2 *)(param_1 + 0x20) == (uint4)*(uint2 *)(param_1 + 0x22)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d23644c:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar2 - (uint4)uVar1;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x22) - (uint4)*(uint2 *)(param_1 + 0x20);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d23644c;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x1a) = xVar10;
    uVar1 = *(uint1 *)(param_1 + 0x15);
    uVar2 = *(uint1 *)(param_1 + 0x16);
    if (uVar1 != uVar2) goto code_r0x00011d236478;
code_r0x00011d235dd0:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x1b) = 0;
    uVar1 = *(uint1 *)(param_1 + 0x16);
    uVar2 = *(uint1 *)(param_1 + 0x17);
    if (uVar1 == uVar2) goto code_r0x00011d235e3c;
code_r0x00011d2365ac:
    if ((uint4)*(uint2 *)(param_1 + 0x24) == (uint4)*(uint2 *)(param_1 + 0x26)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d2366b4:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar2 - (uint4)uVar1;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x26) - (uint4)*(uint2 *)(param_1 + 0x24);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d2366b4;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x1c) = xVar10;
    uVar1 = *(uint1 *)(param_1 + 0x17);
    if (uVar1 != param_2) goto code_r0x00011d2366dc;
code_r0x00011d235ea4:
    xVar13 = 1;
code_r0x00011d235ea8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(xVar13);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x1d) = 0;
    uVar3 = *(uint2 *)(param_1 + 0x38);
    uVar4 = *(uint2 *)(param_1 + 0x3a);
    if (uVar3 == uVar4) goto code_r0x00011d235f14;
code_r0x00011d23676c:
    uVar5 = *(uint2 *)(param_1 + 0x4a);
    uVar9 = (uint8)uVar5;
    if (uVar5 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236dd4:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar11 = -(uint8)((uint4)uVar4 - (uint4)uVar3 >> 0x1f);
      uVar8 = uVar11 & 0xffff000000000000 | (uint8)((uint4)uVar4 - (uint4)uVar3) << 0x10;
      if ((int8)uVar11 < 0) {
        uVar6 = 0;
        if (uVar9 != 0) {
          uVar6 = (uint4)((int8)(uVar8 - (int8)(((int4)(uVar5 + 1) >> 1) + -1)) / (int8)uVar9);
        }
      }
      else {
        uVar6 = 0;
        if (uVar9 != 0) {
          uVar6 = (uint4)(((uVar5 >> 1) + uVar8) / uVar9);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236dd4;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x44) = xVar10;
    uVar3 = *(uint2 *)(param_1 + 0x3a);
    uVar4 = *(uint2 *)(param_1 + 0x3c);
    if (uVar3 != uVar4) goto code_r0x00011d236830;
code_r0x00011d235f80:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x45) = 0;
    uVar3 = *(uint2 *)(param_1 + 0x3c);
    uVar4 = *(uint2 *)(param_1 + 0x3e);
    if (uVar3 == uVar4) goto code_r0x00011d235fec;
code_r0x00011d236964:
    if ((uint4)*(uint2 *)(param_1 + 0x4c) == (uint4)*(uint2 *)(param_1 + 0x4e)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236a6c:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar4 - (uint4)uVar3;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x4e) - (uint4)*(uint2 *)(param_1 + 0x4c);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236a6c;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x46) = xVar10;
    uVar3 = *(uint2 *)(param_1 + 0x3e);
    uVar4 = *(uint2 *)(param_1 + 0x40);
    if (uVar3 != uVar4) goto code_r0x00011d236a98;
code_r0x00011d236058:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x47) = 0;
    uVar3 = *(uint2 *)(param_1 + 0x40);
    uVar4 = *(uint2 *)(param_1 + 0x42);
    if (uVar3 == uVar4) goto code_r0x00011d2360c4;
code_r0x00011d236bcc:
    if ((uint4)*(uint2 *)(param_1 + 0x50) == (uint4)*(uint2 *)(param_1 + 0x52)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d236cd4:
      func_0x00011d3c1460(1);
      xVar10 = 0xff;
    }
    else {
      uVar6 = (uint4)uVar4 - (uint4)uVar3;
      iVar7 = (uint4)*(uint2 *)(param_1 + 0x52) - (uint4)*(uint2 *)(param_1 + 0x50);
      if (iVar7 < 1) {
        uVar9 = -(uint8)(-uVar6 >> 0x1f);
        uVar11 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
        iVar12 = (int8)-iVar7;
        if ((int8)uVar9 < 0) {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(uVar11 - (int8)(int4)((1U - iVar7 >> 1) - 1)) / iVar12);
          }
        }
        else {
          uVar6 = 0;
          if (iVar12 != 0) {
            uVar6 = (uint4)((int8)(((uint4)-iVar7 >> 1) + uVar11) / iVar12);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
        uVar11 = (uint8)iVar7;
        if ((int8)-(uint8)(uVar6 >> 0x1f) < 0) {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((int8)(uVar9 - (int8)(int4)((iVar7 + 1U >> 1) - 1)) / (int8)uVar11);
          }
        }
        else {
          uVar6 = 0;
          if (uVar11 != 0) {
            uVar6 = (uint4)((uVar9 + (int8)(iVar7 >> 1)) / uVar11);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar6 >> 0x1f);
      if (uVar6 == 0x7fffffff) goto code_r0x00011d236cd4;
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if ((int4)uVar6 < 1) {
        xVar10 = 0;
      }
      else {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        xVar10 = (xunknown1)(uVar6 + 0x200 >> 10);
      }
    }
    *(xunknown1 *)(param_1 + 0x48) = xVar10;
    uVar3 = *(uint2 *)(param_1 + 0x42);
  }
  if ((uint4)uVar3 == (param_3 & 0xffff)) {
    xVar13 = 1;
code_r0x00011d236130:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(xVar13);
    func_0x00011d3c1460(1);
    *(xunknown1 *)(param_1 + 0x49) = 0;
    return;
  }
  uVar4 = *(uint2 *)(param_1 + 0x52);
  if (uVar4 == 0x7fff) {
code_r0x00011d236d24:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar6 = (param_3 & 0xffff) - (uint4)uVar3;
    iVar7 = 0x7fff - (uint4)uVar4;
    if (iVar7 == 0) {
      xVar13 = 0;
      if ((int4)uVar6 < 0) goto code_r0x00011d236130;
      goto code_r0x00011d236d24;
    }
    if (iVar7 < 1) {
      uVar9 = -(uint8)(-uVar6 >> 0x1f);
      uVar8 = uVar9 & 0xffff000000000000 | (uint8)-uVar6 << 0x10;
      iVar7 = -iVar7;
      uVar11 = (uint8)iVar7;
      if ((int8)uVar9 < 0) {
        iVar7 = uVar4 - 0x7ffe;
        goto code_r0x00011d2371f8;
      }
code_r0x00011d236e00:
      uVar6 = 0;
      if (uVar11 != 0) {
        uVar6 = (uint4)((uVar8 + (int8)(iVar7 >> 1)) / uVar11);
      }
    }
    else {
      uVar8 = -(uint8)(uVar6 >> 0x1f) & 0xffff000000000000 | (uint8)uVar6 << 0x10;
      uVar11 = (uint8)iVar7;
      if (-1 < (int8)-(uint8)(uVar6 >> 0x1f)) goto code_r0x00011d236e00;
      iVar7 = 0x8000 - (uint4)uVar4;
code_r0x00011d2371f8:
      uVar6 = 0;
      if (uVar11 != 0) {
        uVar6 = (uint4)((int8)(uVar8 - (int8)(iVar7 / 2 + -1)) / (int8)uVar11);
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(~uVar6 >> 0x1f);
    if (uVar6 != 0x7fffffff) {
      func_0x00011d3c1460((int4)(uVar6 + 0x200) >> 10 < 0x100);
      if (0 < (int4)uVar6) {
        if (0x3fc00 < (int4)uVar6) {
          uVar6 = 0x3fc00;
        }
        *(char *)(param_1 + 0x49) = (char)(uVar6 + 0x200 >> 10);
        return;
      }
      xVar10 = 0;
      goto code_r0x00011d236d7c;
    }
  }
  func_0x00011d3c1460(1);
  xVar10 = 0xff;
code_r0x00011d236d7c:
  *(xunknown1 *)(param_1 + 0x49) = xVar10;
  return;
}
