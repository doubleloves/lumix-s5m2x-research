
void F_805650(int8 param_1,xunknown4 param_2,xunknown1 *param_3)

{
  char cVar1;
  char cVar2;
  uint2 uVar3;
  int4 iVar4;
  xunknown8 xVar5;
  xunknown2 xVar6;
  uint2 uVar7;
  uint4 uVar8;
  uint8 uVar9;
  uint4 uVar10;
  int4 iVar11;
  uint8 uVar12;
  int8 iVar13;
  uint2 *puVar14;
  int8 iVar15;
  int8 iVar16;
  xunknown2 *pxVar17;
  xunknown1 *pxVar18;
  xunknown1 *pxStack_68;
  uint2 auStack_4a [5];
  xunknown8 xStack_40;
  xunknown4 xStack_38;
  xunknown2 xStack_34;
  xunknown8 xStack_32;
  xunknown2 xStack_2a;
  xunknown2 xStack_28;
  xunknown8 xStack_20;
  xunknown4 xStack_18;
  xunknown2 xStack_14;
  xunknown8 xStack_12;
  xunknown2 xStack_a;
  xunknown2 xStack_8;
  
  uVar8 = *(uint4 *)(param_1 + 0xab4);
  if ((uVar8 >> 0x11 & 1) != 0) {
    *param_3 = 1;
    *(xunknown4 *)(param_3 + 4) = param_2;
    *(xunknown4 *)(param_3 + 8) = 0xe0c0001;
    *(xunknown8 *)(param_3 + 0x10) = 0;
    *(xunknown8 *)(param_3 + 0x18) = 0;
    *(xunknown8 *)(param_3 + 0x20) = 0;
    *(xunknown8 *)(param_3 + 0x28) = 0;
    *(xunknown2 *)(param_3 + 0xc) = 0x200;
    *(xunknown8 *)(param_3 + 0x30) = xRam000000011d23c020;
    uVar8 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar8 >> 0x12 & 1) == 0) goto joined_r0x00011d23b8b0;
  param_3[0x38] = 1;
  *(xunknown4 *)(param_3 + 0x3c) = param_2;
  *(xunknown8 *)(param_3 + 0x70) = 0xfffff800fffff800;
  *(xunknown4 *)(param_3 + 0x78) = 0xfffff800;
  func_0x00011ce77420(param_1 + 0xaa0,&xStack_20);
  uVar8 = (uint4)xStack_20;
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(~uVar8 >> 0x1f);
  if (uVar8 == 0x7fffffff) {
    func_0x00011d3c1460(1);
code_r0x00011d23b780:
    if (0x7ff00 < (int4)uVar8) {
      uVar8 = 0x7ff00;
    }
    xVar6 = (xunknown2)(uVar8 + 0x80 >> 8);
  }
  else {
    func_0x00011d3c1460((int4)(uVar8 + 0x80) >> 8 < 0x800);
    xVar6 = 0;
    if (0 < (int4)uVar8) goto code_r0x00011d23b780;
  }
  *(xunknown2 *)(param_3 + 0x48) = xVar6;
  *(xunknown2 *)(param_3 + 0x4a) = 0x100;
  uVar8 = xStack_20._4_4_;
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(~uVar8 >> 0x1f);
  if (uVar8 == 0x7fffffff) {
    func_0x00011d3c1460(1);
code_r0x00011d23b81c:
    if (0x7ff00 < (int4)uVar8) {
      uVar8 = 0x7ff00;
    }
    *(int2 *)(param_3 + 0x4c) = (int2)(uVar8 + 0x80 >> 8);
    if (*(uint2 *)(param_3 + 0x48) < 0x100 || (int4)(uVar8 + 0x80) >> 8 < 0x100) goto code_r0x00011d23b848;
  }
  else {
    func_0x00011d3c1460((int4)(uVar8 + 0x80) >> 8 < 0x800);
    if (0 < (int4)uVar8) goto code_r0x00011d23b81c;
    *(xunknown2 *)(param_3 + 0x4c) = 0;
code_r0x00011d23b848:
    func_0x00011d3c1440(0,xRam000000011d23c030,0xa27);
  }
  *(xunknown2 *)(param_3 + 0x4e) = 0xffff;
  *(xunknown2 *)(param_3 + 0x50) = 0xffff;
  *(xunknown2 *)(param_3 + 0x52) = 0xffff;
  param_3[0x7c] = 0;
  *(xunknown2 *)(param_3 + 0x7e) = 0x200;
  param_3[0x80] = 0;
  *(xunknown2 *)(param_3 + 0x82) = 0x200;
  param_3[0x84] = 0;
  *(xunknown2 *)(param_3 + 0x86) = 0x200;
  *(xunknown8 *)(param_3 + 0x60) = xRam000000011d23c038;
  *(xunknown8 *)(param_3 + 0x68) = xRam000000011d23c040;
  uVar8 = *(uint4 *)(param_1 + 0xab4);
joined_r0x00011d23b8b0:
  if ((uVar8 >> 0x13 & 1) == 0) {
    return;
  }
  param_3[0x88] = 1;
  xVar5 = xRam000000011d23c048;
  *(xunknown4 *)(param_3 + 0x8c) = param_2;
  *(xunknown2 *)(param_3 + 0x130) = 0;
  *(xunknown8 *)(param_3 + 0xb0) = xVar5;
  *(xunknown8 *)(param_3 + 0xb8) = xRam000000011d23c050;
  auStack_4a[1] = 0;
  pxVar17 = (xunknown2 *)(iRam000000011d23c058 + 2);
  iVar15 = iRam000000011d23c060;
  pxStack_68 = param_3;
  do {
    auStack_4a[0] = 0;
    auStack_4a[2] = *pxVar17;
    auStack_4a[3] = pxVar17[1];
    auStack_4a[4] = 0x1fff;
    iVar16 = 0;
    pxVar18 = pxStack_68;
    do {
      *(xunknown2 *)(pxVar18 + 0x100) = *(xunknown2 *)(iVar15 + iVar16);
      uVar7 = *(uint2 *)((int8)auStack_4a + iVar16);
      *(uint2 *)(pxVar18 + 0x120) = uVar7;
      uVar8 = (uint4)*(uint2 *)(iVar15 + iVar16 + 2);
      if (*(uint2 *)(iVar15 + iVar16) == uVar8) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        xVar6 = 0;
      }
      else {
        uVar10 = (uint4)*(uint2 *)((int8)auStack_4a + iVar16 + 2);
        if (uVar7 == uVar10) {
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
        }
        else {
          uVar8 = uVar8 - *(uint2 *)(iVar15 + iVar16);
          iVar4 = uVar10 - uVar7;
          if (iVar4 < 1) {
            uVar9 = -(uint8)(-uVar8 >> 0x1f);
            uVar12 = uVar9 & 0xffff000000000000 | (uint8)-uVar8 << 0x10;
            iVar13 = (int8)-iVar4;
            if ((int8)uVar9 < 0) {
              iVar11 = 0;
              if (iVar13 != 0) {
                iVar11 = (int4)((int8)(uVar12 - (int8)(int4)((1U - iVar4 >> 1) - 1)) / iVar13);
              }
            }
            else {
              iVar11 = 0;
              if (iVar13 != 0) {
                iVar11 = (int4)((int8)(((uint4)-iVar4 >> 1) + uVar12) / iVar13);
              }
            }
          }
          else {
            uVar9 = -(uint8)(uVar8 >> 0x1f) & 0xffff000000000000 | (uint8)uVar8 << 0x10;
            uVar12 = (uint8)iVar4;
            if ((int8)-(uint8)(uVar8 >> 0x1f) < 0) {
              iVar11 = 0;
              if (uVar12 != 0) {
                iVar11 = (int4)((int8)(uVar9 - (int8)(int4)((iVar4 + 1U >> 1) - 1)) / (int8)uVar12);
              }
            }
            else {
              iVar11 = 0;
              if (uVar12 != 0) {
                iVar11 = (int4)((uVar9 + (int8)(iVar4 >> 1)) / uVar12);
              }
            }
          }
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
          if (iVar11 != 0x7fffffff) {
            func_0x00011d3c1460(iVar11 < 0x1fe01);
            xVar6 = 0xff00;
            if (-0x20000 < iVar11) {
              if (0x1fe00 < iVar11) {
                iVar11 = 0x1fe00;
              }
              xVar6 = (xunknown2)(((uint8)(iVar11 + 0x100) << 0x27) >> 0x30);
            }
            goto code_r0x00011d23ba18;
          }
        }
        func_0x00011d3c1460(1);
        xVar6 = 0xff;
      }
code_r0x00011d23ba18:
      *(xunknown2 *)(pxVar18 + 0x110) = xVar6;
      pxVar18 = pxVar18 + 2;
      iVar16 = iVar16 + 2;
    } while (iVar16 != 8);
    iVar15 = iVar15 + 10;
    pxStack_68 = pxStack_68 + 8;
    if (pxStack_68 == param_3 + 0x10) break;
    auStack_4a[1] = pxVar17[2];
    pxVar17 = pxVar17 + 3;
  } while( true );
  func_0x00011ca370a4(param_3 + 0x1de,xRam000000011d23c068,0xe);
  func_0x00011ca370a4(param_3 + 0x1be,xRam000000011d23c070,0x10);
  iVar15 = iRam000000011d23c078;
  *(xunknown2 *)(param_3 + 0x1cc) = *(xunknown2 *)(iRam000000011d23c078 + 0x17d7a);
  func_0x00011ca370a4(param_3 + 0x1ce,xRam000000011d23c080,0x10);
  func_0x00011ca370a4(param_3 + 0x17e,xRam000000011d23c088,0x40);
  param_3[0x9d] = 1;
  param_3[0x9e] = 0;
  param_3[0x9f] = 0xc;
  param_3[0xa0] = 0xe;
  param_3[0xa1] = 0;
  param_3[0xa2] = 0;
  *(xunknown8 *)(param_3 + 0xc0) = 0;
  *(xunknown8 *)(param_3 + 200) = 0;
  *(xunknown8 *)(param_3 + 0xd0) = 0;
  *(xunknown8 *)(param_3 + 0xd8) = 0;
  *(xunknown4 *)(param_3 + 500) = 0;
  param_3[0x17c] = 0;
  param_3[0x132] = 0;
  cVar1 = *(char *)(param_1 + 0x204);
  if (cVar1 == '\0') {
    xStack_34 = 0;
    xStack_40 = 0;
    xStack_38 = 0;
    xStack_20 = 0x400040004000000;
    xStack_18 = 0x4000400;
    xStack_14 = 0x400;
    goto code_r0x00011d23bbc4;
  }
  cVar2 = *(char *)(param_1 + 0x2a);
  if (*(uint4 *)(param_1 + 0xa74) == 4) {
    if (cVar2 == '4') {
      func_0x00011d23ab90(cVar1,&xStack_40,&xStack_20);
      goto code_r0x00011d23bbc4;
    }
  }
  else {
    if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) != 0) {
      iVar16 = 0;
      uVar7 = *(uint2 *)(param_1 + 0x206);
      if (cVar2 == '4' || cVar2 == 'I') {
        do {
          iVar13 = iVar16 + iVar15;
          *(int2 *)((int8)auStack_4a + iVar16 + 10) =
               (int2)((uint8)((uint4)*(uint2 *)(iVar13 + 0x17d3e) * (uint4)uVar7 + 0x7f) / 0xff);
          *(xunknown2 *)((int8)&xStack_20 + iVar16) = *(xunknown2 *)(iVar13 + 0x17d4c);
          iVar16 = iVar16 + 2;
        } while (iVar16 != 0xe);
      }
      else {
        do {
          iVar13 = iVar16 + iVar15;
          *(int2 *)((int8)auStack_4a + iVar16 + 10) =
               (int2)((uint8)((uint4)*(uint2 *)(iVar13 + 0x17d22) * (uint4)uVar7 + 0x7f) / 0xff);
          *(xunknown2 *)((int8)&xStack_20 + iVar16) = *(xunknown2 *)(iVar13 + 0x17d30);
          iVar16 = iVar16 + 2;
        } while (iVar16 != 0xe);
      }
      goto code_r0x00011d23bbc4;
    }
    if (cVar2 == '4') {
      func_0x00011d23ab90(cVar1,&xStack_40,&xStack_20);
      goto code_r0x00011d23bbc4;
    }
  }
  F_804C80(cVar1,&xStack_40,&xStack_20);
code_r0x00011d23bbc4:
  xStack_2a = 0;
  xStack_28 = 0;
  xStack_a = 0x400;
  xStack_8 = 0x400;
  puVar14 = (uint2 *)(param_3 + 0x134);
  iVar15 = 0;
  xStack_32 = 0;
  xStack_12 = 0x400040004000400;
  do {
    while( true ) {
      uVar7 = *(uint2 *)((int8)auStack_4a + iVar15 + 10);
      *puVar14 = uVar7;
      uVar3 = *(uint2 *)((int8)&xStack_20 + iVar15);
      puVar14[0x18] = uVar3;
      uVar8 = (uint4)*(uint2 *)((int8)auStack_4a + iVar15 + 0xc);
      if (uVar7 != uVar8) break;
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      puVar14[0xc] = 0;
      *(xunknown2 *)(iVar15 + iRam000000011d23c090) = 0;
      puVar14 = puVar14 + 1;
      iVar15 = iVar15 + 2;
      if (iVar15 == 0x18) goto code_r0x00011d23bd34;
    }
    uVar10 = (uint4)*(uint2 *)((int8)&xStack_20 + iVar15 + 2);
    if (uVar3 == uVar10) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d23be40:
      func_0x00011d3c1460(1);
      uVar7 = 0x3fff;
    }
    else {
      uVar8 = uVar8 - uVar7;
      iVar4 = uVar10 - uVar3;
      if (iVar4 < 1) {
        uVar9 = -(uint8)(-uVar8 >> 0x1f);
        uVar12 = uVar9 & 0xffff000000000000 | (uint8)-uVar8 << 0x10;
        iVar16 = (int8)-iVar4;
        if ((int8)uVar9 < 0) {
          iVar11 = 0;
          if (iVar16 != 0) {
            iVar11 = (int4)((int8)(uVar12 - (int8)(int4)((1U - iVar4 >> 1) - 1)) / iVar16);
          }
        }
        else {
          iVar11 = 0;
          if (iVar16 != 0) {
            iVar11 = (int4)((int8)(((uint4)-iVar4 >> 1) + uVar12) / iVar16);
          }
        }
      }
      else {
        uVar9 = -(uint8)(uVar8 >> 0x1f) & 0xffff000000000000 | (uint8)uVar8 << 0x10;
        uVar12 = (uint8)iVar4;
        if ((int8)-(uint8)(uVar8 >> 0x1f) < 0) {
          iVar11 = 0;
          if (uVar12 != 0) {
            iVar11 = (int4)((int8)(uVar9 - (int8)(int4)((iVar4 + 1U >> 1) - 1)) / (int8)uVar12);
          }
        }
        else {
          iVar11 = 0;
          if (uVar12 != 0) {
            iVar11 = (int4)((uVar9 + (int8)(iVar4 >> 1)) / uVar12);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar11 == 0x7fffffff) goto code_r0x00011d23be40;
      func_0x00011d3c1460(iVar11 < 0xfffc1);
      uVar7 = 0xc000;
      if (-0x100000 < iVar11) {
        if (0xfffc0 < iVar11) {
          iVar11 = 0xfffc0;
        }
        uVar7 = (uint2)(((uint8)(iVar11 + 0x20) << 0x2a) >> 0x30);
      }
    }
    puVar14[0xc] = uVar7;
    *(uint2 *)(iVar15 + iRam000000011d23c090) = uVar7;
    puVar14 = puVar14 + 1;
    iVar15 = iVar15 + 2;
  } while (iVar15 != 0x18);
code_r0x00011d23bd34:
  iVar15 = iRam000000011d23c098;
  *(xunknown1 *)(iRam000000011d23c098 + 0xb7a) = *(xunknown1 *)(param_1 + 0x204);
  *(xunknown1 *)(iVar15 + 0xb7b) = 0;
  xVar6 = *(xunknown2 *)(param_1 + 0x206);
  *(char *)(iVar15 + 0xb7c) = (char)xVar6;
  *(char *)(iVar15 + 0xb7d) = (char)((uint2)xVar6 >> 8);
  param_3[0x99] = 0xe;
  param_3[0x1ec] = 0;
  *(xunknown2 *)(param_3 + 0x1ee) = 0;
  *(xunknown2 *)(param_3 + 0x1f0) = 0x3fff;
  return;
}
