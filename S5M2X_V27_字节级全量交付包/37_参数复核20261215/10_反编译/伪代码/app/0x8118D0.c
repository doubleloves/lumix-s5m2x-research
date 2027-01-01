
void F_8118D0(xunknown8 param_1)

{
  uint4 uVar1;
  int4 iVar2;
  uint2 uVar3;
  uint2 uVar4;
  xunknown1 xVar5;
  xunknown2 xVar6;
  uint4 uVar7;
  uint4 uVar8;
  xunknown8 xVar9;
  xunknown2 *pxVar10;
  xunknown2 *pxVar11;
  uint2 uVar12;
  int4 iVar13;
  xunknown4 *pxVar14;
  xunknown8 xVar15;
  int8 iVar16;
  int8 iVar17;
  int4 *piVar18;
  int8 unaff_x19;
  int8 unaff_x20;
  char *unaff_x21;
  char cVar19;
  uint2 *puVar20;
  char cVar21;
  int4 iVar22;
  int8 unaff_x28;
  xunknown8 in_stack_00000068;
  xunknown4 in_stack_00000078;
  uint4 uStack0000000000000080;
  uint4 uStack0000000000000084;
  uint4 uStack0000000000000090;
  uint4 uStack0000000000000094;
  uint2 *puStack0000000000000098;
  xunknown8 xStack00000000000000d8;
  int4 iStack00000000000000e0;
  int4 iStack00000000000000f0;
  int4 iStack00000000000000f4;
  int4 iStack00000000000000f8;
  int4 iStack00000000000000fc;
  int4 iStack0000000000000100;
  int4 iStack0000000000000104;
  int4 iStack0000000000000108;
  int4 iStack000000000000010c;
  
  func_0x00011ca370a4(param_1,xRam000000011d24a678,0x30);
  func_0x00011ca370a4();
  func_0x00011ca370a4();
  xVar5 = func_0x00011d1c4320();
  *(xunknown1 *)(unaff_x20 + 0x1268) = xVar5;
  iVar16 = iRam000000011d24a698;
  *(uint1 *)(unaff_x20 + 0x1269) = *(uint1 *)(*(int8 *)(iRam000000011d24a698 + 0xb68) + 1) >> 2 & 1;
  *(int2 *)(unaff_x20 + 0x126a) = (int2)*(xunknown4 *)(iVar16 + 0xc60);
  *(int2 *)(unaff_x20 + 0x126c) = (int2)*(xunknown4 *)(iVar16 + 0xc5c);
  func_0x00011cebd780(unaff_x20 + 0x126e,unaff_x20 + 0x1270);
  func_0x00011d23eb30(unaff_x28 + 0x218);
  *(xunknown1 *)(unaff_x19 + 0xd) = 0;
  if ((*(char *)(iVar16 + 0x2f47) == '\0') || ((*(uint1 *)(iVar16 + 0x2f4c) >> 4 & 1) == 0)) {
    if (*(int4 *)(unaff_x21 + 0xa74) == 0) {
      uVar7 = *(uint4 *)(unaff_x21 + 0xad4);
      if (uVar7 == 0xb) {
        xVar6 = 0x100;
        *(xunknown4 *)(unaff_x28 + 0x24c) = 0;
        *(xunknown4 *)(unaff_x28 + 0x26c) = 0xb;
        iVar13 = 0xb;
      }
      else if (uVar7 < 0xc) {
        if (uVar7 == 9) {
          iVar13 = 0xb;
          *(xunknown4 *)(unaff_x28 + 0x24c) = 2;
          *(xunknown4 *)(unaff_x28 + 0x26c) = 0xb;
          xVar6 = 0x40;
        }
        else {
          if (uVar7 != 10) {
code_r0x00011d2477a8:
            func_0x00011d3c1460(0,uVar7,xRam000000011d24a470,0xefa);
            goto code_r0x00011d2477c0;
          }
          iVar13 = 0xb;
          *(xunknown4 *)(unaff_x28 + 0x24c) = 1;
          *(xunknown4 *)(unaff_x28 + 0x26c) = 0xb;
          xVar6 = 0x80;
        }
      }
      else if (uVar7 == 0xe) {
        iVar13 = 8;
        xVar6 = 0x100;
        *(xunknown4 *)(unaff_x28 + 0x24c) = 0;
        *(xunknown4 *)(unaff_x28 + 0x26c) = 8;
      }
      else if (uVar7 == 0x10) {
code_r0x00011d2477c0:
        iVar13 = 0;
        xVar6 = 0x100;
        *(xunknown4 *)(unaff_x28 + 0x24c) = 0;
        *(xunknown4 *)(unaff_x28 + 0x26c) = 0;
      }
      else {
        if (uVar7 != 0xc) goto code_r0x00011d2477a8;
        iVar13 = 10;
        xVar6 = 0x100;
        *(xunknown4 *)(unaff_x28 + 0x24c) = 0;
        *(xunknown4 *)(unaff_x28 + 0x26c) = 10;
      }
      *(xunknown2 *)(unaff_x28 + 0x244) = xVar6;
      *(xunknown2 *)(unaff_x28 + 0x246) = xVar6;
      *(xunknown2 *)(unaff_x28 + 0x248) = xVar6;
      *(xunknown2 *)(unaff_x28 + 0x24a) = xVar6;
      *(xunknown4 *)(unaff_x28 + 0x250) = 0;
      *(xunknown4 *)(unaff_x28 + 0x254) = 0;
      *(xunknown4 *)(unaff_x28 + 600) = 0x32ade3da;
      *(xunknown4 *)(unaff_x28 + 0x25c) = 0x40808f04;
      *(xunknown4 *)(unaff_x28 + 0x260) = 0x446519fc;
      *(xunknown4 *)(unaff_x28 + 0x264) = 0x88b6a5d5;
      *(xunknown4 *)(unaff_x28 + 0x268) = 0xffff;
      *(bool *)(unaff_x19 + 0xe) = iVar13 != 0;
    }
    else {
      func_0x00011d23eb30(unaff_x28 + 0x244);
      *(xunknown1 *)(unaff_x19 + 0xe) = 0;
    }
  }
  else {
    func_0x00011cb2b6e0(unaff_x28 + 0x244,unaff_x28 + 0x246,unaff_x28 + 0x24a);
    xVar9 = xRam000000011d24a6a0;
    *(xunknown4 *)(unaff_x28 + 0x24c) = 0;
    uVar3 = *(uint2 *)(unaff_x28 + 0x244);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    *(int2 *)(unaff_x28 + 0x244) = (int2)((int4)(uVar7 + 2) >> 2);
    uVar3 = *(uint2 *)(unaff_x28 + 0x246);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    xVar6 = (xunknown2)(uVar7 + 2 >> 2);
    *(xunknown2 *)(unaff_x28 + 0x246) = xVar6;
    *(xunknown2 *)(unaff_x28 + 0x248) = xVar6;
    uVar3 = *(uint2 *)(unaff_x28 + 0x24a);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    *(int2 *)(unaff_x28 + 0x24a) = (int2)((int4)(uVar7 + 2) >> 2);
    *(xunknown4 *)(unaff_x28 + 0x26c) = 0;
    *(xunknown4 *)(unaff_x28 + 0x250) = 0;
    *(xunknown4 *)(unaff_x28 + 0x254) = 0;
    *(xunknown4 *)(unaff_x28 + 600) = 0x32ade3da;
    *(xunknown4 *)(unaff_x28 + 0x268) = 0;
    *(xunknown4 *)(unaff_x28 + 0x25c) = 0x40808f04;
    *(xunknown4 *)(unaff_x28 + 0x260) = 0x446519fc;
    *(xunknown4 *)(unaff_x28 + 0x264) = 0x88b6a5d5;
    *(xunknown1 *)(unaff_x19 + 0xe) = 1;
  }
  *(xunknown2 *)(unaff_x28 + 0x270) = 0x80;
  *(xunknown1 *)(unaff_x28 + 0x272) = 0;
  *(xunknown2 *)(unaff_x28 + 0x27c) = 0xffff;
  *(xunknown2 *)(unaff_x28 + 0x284) = 0;
  *(xunknown4 *)(unaff_x28 + 0x274) = 0x1000100;
  *(xunknown4 *)(unaff_x28 + 0x278) = 0;
  *(xunknown4 *)(unaff_x28 + 0x280) = 0xfffff000;
  cVar21 = *unaff_x21;
  *(xunknown1 *)(unaff_x28 + 0x28c) = 1;
  *(xunknown2 *)(unaff_x28 + 0x290) = 0x80;
  *(xunknown1 *)(unaff_x28 + 0x292) = 0;
  *(xunknown2 *)(unaff_x28 + 0x29c) = 0xffff;
  *(xunknown2 *)(unaff_x28 + 0x2a4) = 0;
  *(uint4 *)(unaff_x28 + 0x288) = (uint4)(cVar21 != '\0');
  *(xunknown4 *)(unaff_x28 + 0x294) = 0x1000100;
  *(xunknown4 *)(unaff_x28 + 0x298) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2a0) = 0xfffff000;
  *(xunknown2 *)(unaff_x28 + 0x28e) = 0x20;
  cVar21 = *unaff_x21;
  *(xunknown1 *)(unaff_x28 + 0x2ac) = 1;
  *(xunknown2 *)(unaff_x28 + 0x2ae) = 0x20;
  *(uint4 *)(unaff_x28 + 0x2a8) = (uint4)(cVar21 != '\0');
  if ((*(uint4 *)(unaff_x21 + 0xab4) >> 0xe & 1) == 0) {
    *(xunknown1 *)(unaff_x19 + 0xf) = 0;
  }
  else {
    func_0x00011d3c1440(*(int2 *)(unaff_x21 + 0x222) != 0,xRam000000011d24a470,0xfd6);
    xVar9 = xRam000000011d24a6a0;
    *(xunknown4 *)(unaff_x28 + 0x2b8) = 0;
    uVar3 = *(uint2 *)(unaff_x21 + 0x222);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    *(int2 *)(unaff_x28 + 0x2b0) = (int2)((int4)(uVar7 + 2) >> 2);
    uVar3 = *(uint2 *)(unaff_x21 + 0x220);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    *(int2 *)(unaff_x28 + 0x2b2) = (int2)((int4)(uVar7 + 2) >> 2);
    uVar3 = *(uint2 *)(unaff_x21 + 0x21e);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    *(int2 *)(unaff_x28 + 0x2b4) = (int2)((int4)(uVar7 + 2) >> 2);
    uVar3 = *(uint2 *)(unaff_x21 + 0x21c);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0x9f);
    func_0x00011d3c1460(1,in_stack_00000068,xVar9,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar3 + 0x8003),in_stack_00000068,xVar9,0xa1);
    uVar7 = (uint4)uVar3;
    if (0x7ffc < uVar3) {
      uVar7 = 0x7ffc;
    }
    *(int2 *)(unaff_x28 + 0x2b6) = (int2)((int4)(uVar7 + 2) >> 2);
    *(xunknown4 *)(unaff_x28 + 700) = 0;
    *(xunknown4 *)(unaff_x28 + 0x2c0) = 0;
    if ((*(int4 *)(unaff_x21 + 0xa74) - 1U < 5) && (unaff_x21[9] != '\0')) {
      uVar7 = 0;
      if (*(uint2 *)(iRam000000011d24a468 + 0x13ec6) <= *(uint2 *)(unaff_x21 + 0x218)) {
        uVar7 = (uint4)*(uint2 *)(iRam000000011d24a468 + 0x13ec0);
      }
    }
    else {
      uVar7 = 0;
    }
    *(uint4 *)(unaff_x28 + 0x2d8) = uVar7;
    *(xunknown4 *)(unaff_x28 + 0x2c4) = 0x32ade3da;
    *(xunknown4 *)(unaff_x28 + 0x2c8) = 0x40808f04;
    *(xunknown4 *)(unaff_x28 + 0x2cc) = 0x446519fc;
    *(xunknown4 *)(unaff_x28 + 0x2d0) = 0x88b6a5d5;
    *(uint4 *)(unaff_x28 + 0x2d4) =
         CONCAT22(*(xunknown2 *)(iRam000000011d24a468 + 0x13ec2),*(xunknown2 *)(iRam000000011d24a468 + 0x13ec4));
    *(xunknown1 *)(unaff_x19 + 0xf) = 1;
  }
  if ((*(uint4 *)(unaff_x21 + 0xab4) >> 0xf & 1) == 0) {
    *(xunknown1 *)(unaff_x19 + 1) = 0;
    *(xunknown1 *)(unaff_x19 + 2) = 0;
    if ((*(uint4 *)(unaff_x21 + 0xab4) >> 0xf & 1) == 0) goto code_r0x00011d2479bc;
code_r0x00011d247c10:
    if (((*(uint4 *)(unaff_x21 + 0xa74) < 6 || *(uint4 *)(unaff_x21 + 0xa74) == 8) && (unaff_x21[0xa85] == '\0')) &&
       ((*(int2 *)(unaff_x21 + 0x1f8) <= *(int2 *)(iRam000000011d24a468 + 0x17982) ||
        (*(int2 *)(iRam000000011d24a468 + 0x17984) <= *(int2 *)(unaff_x21 + 0x1fa))))) {
      xVar9 = xRam000000011d24a440;
      xVar15 = xRam000000011d24a438;
    }
    else {
      xVar9 = xRam000000011d24a430;
      xVar15 = xRam000000011d24a428;
    }
    func_0x00011d242410(xVar9,xVar15,unaff_x28 + 0x2fec);
    *(xunknown1 *)(unaff_x19 + 0x16) = 1;
    uVar7 = *(uint4 *)(unaff_x21 + 0xab4);
  }
  else {
    *(xunknown4 *)(unaff_x28 + 0x2fe4) = 0x200;
    *(xunknown4 *)(unaff_x28 + 0x2fe8) = 0xfffffe00;
    *(xunknown1 *)(unaff_x19 + 1) = 1;
    *(xunknown1 *)(unaff_x19 + 2) = 1;
    if ((*(uint4 *)(unaff_x21 + 0xab4) >> 0xf & 1) != 0) goto code_r0x00011d247c10;
code_r0x00011d2479bc:
    *(xunknown1 *)(unaff_x19 + 0x16) = 0;
    uVar7 = *(uint4 *)(unaff_x21 + 0xab4);
  }
  if ((uVar7 >> 0xf & 1) == 0) {
    *(xunknown1 *)(unaff_x19 + 0x18) = 0;
    goto code_r0x00011d2479cc;
  }
  if (*(int4 *)(unaff_x21 + 0xa90) == -1) {
    cVar19 = '\0';
    cVar21 = '\0';
    uVar3 = *(uint2 *)(iRam000000011d24a468 + 0xb5de);
    uVar7 = *(uint4 *)(unaff_x21 + 0xa74);
    if ((uVar7 & 0xfffffff7) == 0) goto code_r0x00011d247c7c;
code_r0x00011d248310:
    if (((((uVar3 >> 1 & 1) != 0) && (4 < uVar7 - 1)) || ((uint2)((uint2)(uVar7 == 4) & uVar3 >> 2) != 0)) ||
       ((uVar7 = 0, (uVar3 >> 3 & 1) != 0 && (uVar7 = (uint4)(uint1)unaff_x21[0xa85], unaff_x21[0xa85] != 0)))) {
      uVar7 = (uint4)(1 < *(int4 *)(unaff_x21 + 0xa78) - 1U);
    }
  }
  else {
    iVar16 = func_0x00011d26c890();
    cVar21 = *(char *)(iVar16 + 0x24);
    cVar19 = *(char *)(iVar16 + 0x25);
    uVar3 = *(uint2 *)(iRam000000011d24a468 + 0xb5de);
    uVar7 = *(uint4 *)(unaff_x21 + 0xa74);
    if ((uVar7 & 0xfffffff7) != 0) goto code_r0x00011d248310;
code_r0x00011d247c7c:
    uVar12 = uVar3 >> 2;
    if (unaff_x21[0x29] == '\0') {
      uVar12 = uVar3;
    }
    uVar7 = uVar12 & 1;
  }
  iVar16 = 0x11d24a000;
  uVar3 = *(uint2 *)(unaff_x21 + 0x1d0);
  uVar12 = *(uint2 *)(unaff_x21 + 0x1d2);
  if (cVar21 != '\0') {
    uVar3 = uVar3 >> 1;
    uVar12 = uVar12 >> 1;
  }
  uVar4 = uVar3 >> 1;
  if (cVar19 == '\0') {
    uVar4 = uVar3;
  }
  func_0x00011d23f130(uVar4,uVar12,unaff_x28 + 0x2dc);
  xVar9 = xRam000000011d24a6a8;
  if ((uVar7 == 0) || (unaff_x21[0x24d] == '\0')) {
    func_0x00011ca3625c(unaff_x28 + 0x3200,0,0x908);
    iVar16 = iRam000000011d24a6b0;
    if (*(int4 *)(unaff_x21 + 4) == 2) {
      *(xunknown1 *)(iRam000000011d24a6b0 + 0xbc2) = 0;
      *(xunknown1 *)(iVar16 + 0xbc3) = 0;
    }
    if ((*(int4 *)(unaff_x21 + 0xa74) == 0) &&
       (pxVar11 = (xunknown2 *)func_0x00011cee1fe0(in_stack_00000078), pxVar11 != (xunknown2 *)0x0)) {
      *pxVar11 = 0;
      pxVar11[1] = 0;
      pxVar11[2] = 0;
      pxVar11[3] = 0;
      pxVar11[4] = 0;
      pxVar11[5] = 0;
      pxVar11[6] = 0;
      pxVar11[7] = 0;
      pxVar11[8] = 0;
      pxVar11[9] = 0;
      pxVar11[10] = 0;
      pxVar11[0xb] = 0;
      *(xunknown1 *)(pxVar11 + 0xc) = 0;
    }
  }
  else {
    uVar3 = *(uint2 *)(*(int8 *)(iVar16 + 0x468) + 0xb5e0);
    uVar7 = ((uint4)uVar3 * 0x10000 + 0x32) / 100;
    if (uVar3 == 100) {
      uVar7 = 0x10000;
    }
    iVar13 = *(uint2 *)(unaff_x21 + 0x266) * uVar7 + 0x80;
    iVar22 = *(uint2 *)(unaff_x21 + 0x266) * uVar7 + 0x17f;
    if (-1 < iVar13) {
      iVar22 = iVar13;
    }
    iVar13 = ((iVar22 >> 8) * 1000 + 0xb9a) / 0x1734;
    uStack0000000000000080 = (uint4)(uint1)unaff_x21[0x26a];
    uStack0000000000000084 = (uint4)(uint1)unaff_x21[0x26b];
    uVar7 = *(uint4 *)(unaff_x21 + 0xa7c) & 0x7f;
    uVar8 = *(uint4 *)(unaff_x21 + 0xa7c) >> 8 & 0x7f;
    if (cVar21 != '\0') {
      uVar7 = uVar7 << 1;
      uVar8 = uVar8 << 1;
    }
    uVar1 = uVar7 << 1;
    if (cVar19 == '\0') {
      uVar1 = uVar7;
    }
    if (uVar1 != 1 || uVar8 != 1) {
      uStack0000000000000080 = uStack0000000000000080 * uVar1 & 0xffff;
      uStack0000000000000084 = uStack0000000000000084 * uVar8;
    }
    uStack0000000000000090 = (uint4)(uint1)unaff_x21[0x268];
    uStack0000000000000094 = (uint4)(uint1)unaff_x21[0x269];
    if (unaff_x21[0x28] == '\0') {
      uStack0000000000000090 = uStack0000000000000090 + 1;
      uStack0000000000000094 = uStack0000000000000094 + 1;
    }
    else {
      iVar13 = iVar13 * 2;
    }
    func_0x00011d3c1440(1,xRam000000011d24a6a8,0x7a);
    xStack00000000000000d8._0_4_ =
         (1 << (uint8)(5 - uStack0000000000000090 & 0x1f)) + uStack0000000000000080 * 0x400 >>
         (uint8)(6 - uStack0000000000000090 & 0x1f);
    func_0x00011d3c1440(1,xVar9,0x7a);
    xStack00000000000000d8._4_4_ =
         (1 << (uint8)(5 - uStack0000000000000094 & 0x1f)) + uStack0000000000000084 * 0x400 >>
         (uint8)(6 - uStack0000000000000094 & 0x1f);
    piVar18 = &iStack00000000000000e0;
    iVar22 = 0;
    puVar20 = (uint2 *)(unaff_x21 + 0x24e);
    do {
      uVar3 = puVar20[4];
      iVar22 = iVar22 + (1 << (uint8)(*puVar20 & 0x1f)) * 0x10000;
      *piVar18 = iVar22;
      func_0x00011d3c1440(1,xVar9,0x88);
      uVar12 = puVar20[8];
      puVar20 = puVar20 + 1;
      piVar18[4] = (int4)((uint8)((int8)((int2)uVar3 * -0x100) * (int8)iVar13 + 0x8000) >> 0x10);
      func_0x00011d3c1440(1,xVar9,0x88);
      piVar18[8] = (int4)((uint8)((int8)((int2)uVar12 * -0x100) * (int8)iVar13 + 0x8000) >> 0x10);
      piVar18 = piVar18 + 1;
    } while (&iStack00000000000000f0 != piVar18);
    if ((*(int4 *)(unaff_x21 + 0xa74) == 0) &&
       (pxVar11 = (xunknown2 *)func_0x00011cee1fe0(in_stack_00000078), pxVar11 != (xunknown2 *)0x0)) {
      piVar18 = &iStack00000000000000f0;
      iVar13 = 0;
      pxVar10 = pxVar11;
      puStack0000000000000098 = (uint2 *)(unaff_x21 + 0x24e);
      do {
        xVar6 = 0x8001;
        iVar16 = (int8)*piVar18 * 1000 + 0x8000;
        iVar17 = iVar16 >> 0x10;
        if ((-0x7fff < iVar17) && (xVar6 = (xunknown2)((uint8)iVar16 >> 0x10), 0x7ffe < iVar17)) {
          xVar6 = 0x7fff;
        }
        pxVar10[4] = xVar6;
        xVar6 = 0x8001;
        iVar16 = (int8)piVar18[4] * 1000 + 0x8000;
        iVar17 = iVar16 >> 0x10;
        if ((-0x7fff < iVar17) && (xVar6 = (xunknown2)((uint8)iVar16 >> 0x10), 0x7ffe < iVar17)) {
          xVar6 = 0x7fff;
        }
        pxVar10[8] = xVar6;
        piVar18 = piVar18 + 1;
        puVar20 = puStack0000000000000098 + 1;
        iVar22 = 0;
        if ((uint1)unaff_x21[0x26a] != 0) {
          iVar22 = (((1 << (uint8)(*puStack0000000000000098 & 0x1f)) << (uint8)(5 - (uint1)unaff_x21[0x268] & 0x1f))
                   << 6) / (int4)(uint4)(uint1)unaff_x21[0x26a];
        }
        iVar2 = iVar22 * 2;
        if (unaff_x21[0x28] == '\0') {
          iVar2 = iVar22;
        }
        iVar13 = iVar13 + iVar2;
        *pxVar10 = (int2)iVar13;
        pxVar10 = pxVar10 + 1;
        puStack0000000000000098 = puVar20;
      } while (puVar20 != (uint2 *)(unaff_x21 + 0x256));
      *(xunknown1 *)(pxVar11 + 0xc) = 1;
    }
    iVar16 = iRam000000011d24a6b0;
    if (*(int4 *)(unaff_x21 + 4) == 2) {
      *(xunknown1 *)(iRam000000011d24a6b0 + 0xbc0) = 1;
      *(xunknown1 *)(iVar16 + 0xbc1) = 0;
      uVar7 = uStack0000000000000090 | (uint4)(uint1)unaff_x21[0x24d] << 0xc | uStack0000000000000094 << 4;
      *(char *)(iVar16 + 0xbc2) = (char)uVar7;
      *(char *)(iVar16 + 0xbc3) = (char)(uVar7 >> 8);
      *(xunknown1 *)(iVar16 + 0xbc4) = 0;
      *(xunknown1 *)(iVar16 + 0xbc5) = 0;
      *(char *)(iVar16 + 0xbc6) = (char)uStack0000000000000084;
      *(uint1 *)(iVar16 + 0xbc7) = (uint1)(uStack0000000000000084 >> 8) | (uint1)uStack0000000000000080;
      *(xunknown1 *)(iVar16 + 0xbc8) = 0;
      *(xunknown1 *)(iVar16 + 0xbc9) = 0;
      uVar3 = *(uint2 *)(unaff_x21 + 0x254);
      xVar6 = *(xunknown2 *)(unaff_x21 + 0x252);
      uVar7 = (uint4)*(uint2 *)(unaff_x21 + 0x24e) | (uint4)*(uint2 *)(unaff_x21 + 0x250) << 4;
      *(char *)(iVar16 + 0xbca) = (char)uVar7;
      *(uint1 *)(iVar16 + 0xbcb) = (uint1)xVar6 | (uint1)(((uint4)uVar3 << 0xc) >> 8) | (uint1)(uVar7 >> 8);
      xVar9 = xRam000000011d24a6a8;
      func_0x00011d3c1440(1,xRam000000011d24a6a8,0x8f);
      iVar13 = iStack00000000000000f0;
      func_0x00011d3c1440(1,xVar9,0x8f);
      *(char *)(iVar16 + 0xbcc) = (char)(iVar13 + 0x400U >> 0xb);
      *(char *)(iVar16 + 0xbcd) = (char)(iStack00000000000000f4 + 0x400 >> 0xb);
      func_0x00011d3c1440(1,xVar9,0x8f);
      iVar13 = iStack00000000000000f8;
      func_0x00011d3c1440(1,xVar9,0x8f);
      *(char *)(iVar16 + 0xbce) = (char)(iVar13 + 0x400U >> 0xb);
      *(char *)(iVar16 + 0xbcf) = (char)(iStack00000000000000fc + 0x400 >> 0xb);
      *(xunknown1 *)(iVar16 + 0xbd0) = 0;
      *(xunknown1 *)(iVar16 + 0xbd1) = 0;
      *(char *)(iVar16 + 0xbd2) = (char)*(xunknown2 *)(iVar16 + 0xbca);
      *(char *)(iVar16 + 0xbd3) = (char)((uint2)*(xunknown2 *)(iVar16 + 0xbca) >> 8);
      func_0x00011d3c1440(1,xVar9,0x8f);
      iVar13 = iStack0000000000000100;
      func_0x00011d3c1440(1,xVar9,0x8f);
      *(char *)(iVar16 + 0xbd4) = (char)(iVar13 + 0x400U >> 0xb);
      *(char *)(iVar16 + 0xbd5) = (char)(iStack0000000000000104 + 0x400 >> 0xb);
      func_0x00011d3c1440(1,xVar9,0x8f);
      iVar13 = iStack0000000000000108;
      func_0x00011d3c1440(1,xVar9,0x8f);
      *(char *)(iVar16 + 0xbd6) = (char)(iVar13 + 0x400U >> 0xb);
      *(char *)(iVar16 + 0xbd7) = (char)(iStack000000000000010c + 0x400 >> 0xb);
    }
    func_0x00011d241aa0(*(xunknown4 *)(unaff_x21 + 0xa7c),&xStack00000000000000d8,unaff_x28 + 0x2e0,unaff_x28 + 0x2e2,
                        unaff_x28 + 0x3100,cVar21,cVar19);
  }
  *(xunknown4 *)(unaff_x28 + 0x3100) = 0x100;
  func_0x00011d5e6180(unaff_x28 + 0x3200,0x908);
  xVar9 = func_0x00011d1fec00(unaff_x28 + 0x3200);
  *(xunknown8 *)(unaff_x28 + 0x310) = xVar9;
  *(xunknown1 *)(unaff_x19 + 0x18) = 1;
code_r0x00011d2479cc:
  if ((*(uint4 *)(unaff_x21 + 0xab4) >> 0xf & 1) == 0) {
    *(xunknown1 *)(unaff_x19 + 0x1c) = 0;
    *(xunknown4 *)(unaff_x19 + 0x20) = 0;
    uVar7 = *(uint4 *)(unaff_x21 + 0xab4);
  }
  else {
    *(xunknown4 *)(unaff_x28 + 0x3c00) = 1;
    pxVar11 = (xunknown2 *)(unaff_x28 + 0x3c08);
    *(xunknown4 *)(unaff_x28 + 0x3c04) = 0;
    do {
      *pxVar11 = 0;
      pxVar11[3] = 0x800;
      pxVar11[6] = 0xf800;
      pxVar11[9] = 0xe00;
      pxVar11[0xc] = 0xf200;
      pxVar11[0xf] = 0;
      pxVar11[0x12] = 0;
      pxVar11[0x15] = 0xffff;
      pxVar11[0x18] = 0;
      pxVar11[0x1b] = 0xffff;
      pxVar11[0x1e] = 0;
      pxVar11[0x21] = 0xffff;
      pxVar11[0x24] = 0;
      pxVar11[0x27] = 0xffff;
      pxVar11[0x2a] = 0;
      pxVar11 = pxVar11 + 1;
    } while ((xunknown2 *)(unaff_x28 + 0x3c0e) != pxVar11);
    *(xunknown2 *)(unaff_x28 + 0x3c62) = 0;
    *(xunknown2 *)(unaff_x28 + 0x3c64) = 0;
    *(xunknown2 *)(unaff_x28 + 0x3c66) = 0;
    *(xunknown2 *)(unaff_x28 + 0x3c68) = 0;
    *(xunknown4 *)(unaff_x28 + 0x3c6c) = 1;
    *(xunknown4 *)(unaff_x28 + 0x3c70) = 1;
    *(xunknown4 *)(unaff_x28 + 0x2f4) = 1;
    *(xunknown4 *)(unaff_x28 + 0x2f8) = 1;
    *(xunknown4 *)(unaff_x28 + 0x2fc) = 0x1000100;
    *(xunknown4 *)(unaff_x28 + 0x300) = 0;
    *(xunknown4 *)(unaff_x28 + 0x304) = 0;
    *(xunknown4 *)(unaff_x28 + 0x308) = 0;
    *(xunknown1 *)(unaff_x19 + 0x1c) = 1;
    *(xunknown4 *)(unaff_x19 + 0x20) = 1;
    uVar7 = *(uint4 *)(unaff_x21 + 0xab4);
  }
  if ((uVar7 >> 0xf & 1) == 0) {
    *(xunknown1 *)(unaff_x19 + 0x17) = 0;
  }
  else {
    if (((*(uint4 *)(unaff_x21 + 0xa74) == 8 || *(uint4 *)(unaff_x21 + 0xa74) < 6) && (unaff_x21[0xa85] == '\0')) &&
       ((*(int2 *)(unaff_x21 + 0x1f8) <= *(int2 *)(iRam000000011d24a468 + 0x17982) ||
        (*(int2 *)(iRam000000011d24a468 + 0x17984) <= *(int2 *)(unaff_x21 + 0x1fa))))) {
      xVar9 = xRam000000011d24a460;
      xVar15 = xRam000000011d24a458;
    }
    else {
      xVar9 = xRam000000011d24a450;
      xVar15 = xRam000000011d24a448;
    }
    func_0x00011d242410(xVar9,xVar15,unaff_x28 + 0x304a);
    *(xunknown1 *)(unaff_x19 + 0x17) = 1;
  }
  *(xunknown1 *)(unaff_x19 + 0xc) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2e00) = 0xf0100;
  *(xunknown4 *)(unaff_x28 + 0x2e04) = 0x32ade3da;
  *(xunknown4 *)(unaff_x28 + 0x2e08) = 0x40808f04;
  *(xunknown4 *)(unaff_x28 + 0x2e0c) = 0x446519fc;
  *(xunknown4 *)(unaff_x28 + 0x2e10) = 0x88b6a5d5;
  if (unaff_x21[0x1f] == '\x01') {
    pxVar11 = (xunknown2 *)(*(int8 *)(iRam000000011d24a6b8 + 0x1978) + 0xc);
    pxVar10 = (xunknown2 *)(unaff_x28 + 0x2e14);
    pxVar14 = (xunknown4 *)(unaff_x28 + 0x2ed8);
    do {
      *pxVar10 = *pxVar11;
      pxVar10[0x31] = pxVar11[0x31];
      *pxVar14 = 0;
      pxVar11 = pxVar11 + 1;
      pxVar10 = pxVar10 + 1;
      pxVar14 = pxVar14 + 1;
    } while ((xunknown2 *)(unaff_x28 + 0x2e76) != pxVar10);
    *(xunknown1 *)(unaff_x19 + 0x14) = 1;
  }
  else {
    pxVar11 = (xunknown2 *)(unaff_x28 + 0x2e14);
    pxVar14 = (xunknown4 *)(unaff_x28 + 0x2ed8);
    do {
      *pxVar11 = 0;
      pxVar11[0x31] = 0;
      *pxVar14 = 0;
      pxVar11 = pxVar11 + 1;
      pxVar14 = pxVar14 + 1;
    } while ((xunknown2 *)(unaff_x28 + 0x2e74) != pxVar11);
    *(xunknown2 *)(unaff_x28 + 0x2e74) = 0xffff;
    *(xunknown2 *)(unaff_x28 + 0x2ed6) = 0xffff;
    *(xunknown4 *)(unaff_x28 + 0x2f98) = 0x8000;
    *(xunknown1 *)(unaff_x19 + 0x14) = 0;
  }
  *(xunknown4 *)(unaff_x28 + 0x2f9c) = 0x10000;
  *(xunknown4 *)(unaff_x28 + 0x2fa0) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fa4) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fa8) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fac) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fb0) = 0x10000;
  *(xunknown4 *)(unaff_x28 + 0x2fb4) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fb8) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fbc) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fc0) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fc4) = 0x10000;
  *(xunknown4 *)(unaff_x28 + 0x2fc8) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fcc) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fd0) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fd4) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fd8) = 0x10000;
  *(xunknown4 *)(unaff_x28 + 0x2fe0) = 0;
  *(xunknown4 *)(unaff_x28 + 0x2fdc) = 0xffff;
  *(xunknown1 *)(unaff_x19 + 0x15) = 0;
  return;
}
