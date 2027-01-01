
xunknown4 F_A2D1E0(int2 param_1)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  uint4 uVar4;
  xunknown4 xVar5;
  int2 iVar6;
  int2 iVar7;
  uint4 *puVar8;
  int4 iVar9;
  uint4 uVar10;
  int8 iVar11;
  char *pcVar12;
  code *pcVar13;
  int8 iVar14;
  xunknown8 xVar15;
  uint8 uVar16;
  int8 iVar17;
  int8 iVar18;
  int8 iVar19;
  
  uVar16 = (uint8)param_1;
  iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
  iVar7 = *(int2 *)(iVar11 + 0x52);
  iVar17 = *(int8 *)(iVar11 + 0x28);
  if ((*(uint4 *)(iVar17 + 0x94) & 1) != 0) {
    *(xunknown4 *)(iVar11 + 0x78) = 0;
  }
  iVar11 = iRam000000011d4640a0;
  iVar18 = iRam000000011d4640a0 + uVar16 * 0x2d0;
  iVar14 = iRam000000011d4640a0 + (int8)iVar7 * 0x2d0;
  xVar15 = *(xunknown8 *)(iVar14 + 0x9c);
  *(xunknown8 *)(iVar18 + 0x84) = *(xunknown8 *)(iVar14 + 0x94);
  *(xunknown8 *)(iVar18 + 0x8c) = xVar15;
  iVar6 = *(int2 *)(iVar18 + 0x5a);
  if ((iVar6 != -1) && (*(int4 *)(iVar11 + (int8)(int4)iVar6 * 0x2d0) == 1)) {
    iVar19 = (int8)(int4)iVar6 * 0x2d0 + 0x30;
    iVar14 = iVar19 + iVar11;
    xVar5 = *(xunknown4 *)(iVar19 + iVar11);
    xVar1 = *(xunknown4 *)(iVar14 + 4);
    xVar2 = *(xunknown4 *)(iVar14 + 8);
    xVar3 = *(xunknown4 *)(iVar14 + 0xc);
    iVar9 = func_0x00011d414fd0(*(xunknown8 *)(iVar17 + 0x2c),*(xunknown8 *)(iVar17 + 0x34),CONCAT44(xVar1,xVar5),
                                *(xunknown8 *)(iVar14 + 8));
    puVar8 = puRam000000011d4640a8;
    if (iVar9 != 0) {
      uVar10 = *puRam000000011d4640a8;
      if (((uVar10 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 2 & 1) != 0)) {
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 != (code *)0x0) {
          (*pcVar13)(xRam000000011d4640d0,0x523,xRam000000011d4640c8,xRam000000011d4640c0,0x523,xRam000000011d4640b8,
                     (int8)*(int2 *)(iVar18 + 4));
        }
        uVar10 = *puVar8;
      }
      if (((uVar10 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) != 0)) {
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 != (code *)0x0) {
          (*pcVar13)(xRam000000011d4640e0,xRam000000011d4640c0,0x524,xRam000000011d4640b8,xRam000000011d4640d8,
                     *(xunknown4 *)(iVar17 + 0x2c),*(xunknown4 *)(iVar17 + 0x30),*(xunknown4 *)(iVar17 + 0x34),
                     *(xunknown4 *)(iVar17 + 0x38));
        }
        if ((((*puRam000000011d4640a8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d4640e0,xRam000000011d4640c0,0x525,xRam000000011d4640b8,xRam000000011d4640e8,xVar5,
                     xVar1,xVar2,xVar3);
        }
      }
      pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
      if (pcVar12 == (char *)0x0) {
        return 2;
      }
      if (*pcVar12 != '\0') {
        return 2;
      }
      func_0x00011db383d0(pcVar12,0x20,xRam000000011d4640f0);
      iVar11 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
      if (iVar11 == 0) {
        return 2;
      }
      func_0x00011db383d0(iVar11,0x20,xRam000000011d464100,xRam000000011d4640f8,0x526);
      return 2;
    }
  }
  iVar14 = iRam000000011d4640a0;
  iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
  if (((*(int2 *)(iVar11 + 0x52) == -1) ||
      (*(int4 *)(iRam000000011d4640a0 + (int8)*(int2 *)(iVar11 + 0x52) * 0x2d0) != 1)) ||
     ((*(int2 *)(iVar11 + 0x5a) == -1 ||
      (*(int4 *)(iRam000000011d4640a0 + (int8)*(int2 *)(iVar11 + 0x5a) * 0x2d0) != 1)))) {
    iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
    *(xunknown8 *)(iVar11 + 0x94) = *(xunknown8 *)(iVar11 + 0x84);
    *(xunknown8 *)(iVar11 + 0x9c) = *(xunknown8 *)(iVar11 + 0x8c);
    *(xunknown8 *)(iVar14 + uVar16 * 0x2d0 + 0x94) = 0;
  }
  else {
    xVar15 = *(xunknown8 *)(iVar17 + 0x34);
    *(xunknown8 *)(iVar11 + 0x94) = *(xunknown8 *)(iVar17 + 0x2c);
    *(xunknown8 *)(iVar11 + 0x9c) = xVar15;
    *(xunknown8 *)(iVar14 + uVar16 * 0x2d0 + 0x94) = 0;
  }
  iVar17 = iRam000000011d4640a0;
  iVar18 = (int8)(int4)param_1 * 0x2d0;
  iVar11 = iVar18 + 0xa4 + iRam000000011d4640a0;
  iVar19 = iRam000000011d4640a0 + uVar16 * 0x2d0;
  func_0x00011ca370a4(iVar11,*(int8 *)(iRam000000011d4640a0 + (int8)*(int2 *)(iVar19 + 0x52) * 0x2d0 + 0x28) + 0xac,
                      0x40);
  iVar14 = iRam000000011d4640a0;
  iVar17 = *(int8 *)(iVar17 + (int8)*(int2 *)(iVar19 + 0x52) * 0x2d0 + 0x28);
  uVar10 = *(uint4 *)(iVar17 + 0x20) & 0xff0fffff;
  if (uVar10 != 0x2224) {
    if (uVar10 < 0x2225) {
      if (uVar10 != 0x1214) {
        if (uVar10 < 0x1215) {
          if (((uVar10 != 0x224) && (uVar10 != 0x334)) && (uVar10 != 0x214)) goto code_r0x00011d463354;
        }
        else if (((uVar10 != 0x1334) && (uVar10 != 0x2214)) && (uVar10 != 0x1224)) goto code_r0x00011d463354;
      }
    }
    else if (uVar10 != 0x12334) {
      if (uVar10 < 0x12335) {
        if (((uVar10 != 0x12214) && (uVar10 != 0x12224)) && (uVar10 != 0x2334)) {
code_r0x00011d463354:
          if ((((*puRam000000011d4640a8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 2 & 1) != 0)) &&
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
            (*pcVar13)(xRam000000011d464108,0x55b,xRam000000011d4640c8,xRam000000011d4640c0,0x55b,xRam000000011d4640b8
                       ,*(xunknown4 *)(iVar17 + 0x20),(int8)*(int2 *)(iRam000000011d4640a0 + uVar16 * 0x2d0 + 4));
          }
          pcVar12 = (char *)func_0x00011d418e50((int4)param_1,1);
          if ((pcVar12 != (char *)0x0) && (*pcVar12 == '\0')) {
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d464110);
            iVar11 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
            if (iVar11 != 0) {
              func_0x00011db383d0(iVar11,0x20,xRam000000011d464100,xRam000000011d4640f8,0x55c);
            }
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,2);
          if (pcVar12 == (char *)0x0) {
            return 2;
          }
          if (*pcVar12 == '\0') {
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d464118,*(xunknown4 *)(iVar17 + 0x20));
            return 2;
          }
          return 2;
        }
      }
      else if (((uVar10 != 0x51224) && (uVar10 != 0x51334)) && (uVar10 != 0x51214)) goto code_r0x00011d463354;
    }
  }
  iVar19 = iRam000000011d4640a0 + uVar16 * 0x2d0;
  *(uint4 *)(iVar19 + 0x128) = *(uint4 *)(iVar17 + 0x20);
  if (*(int4 *)(iVar19 + 0x78) == 2) {
    *(xunknown1 *)(iVar19 + 0x138) = 1;
  }
  else {
    *(xunknown1 *)(iVar19 + 0x138) = *(xunknown1 *)(iVar14 + (int8)iVar7 * 0x2d0 + 0x138);
  }
  iVar9 = func_0x00011d4169c0(uVar16 & 0xffffffff);
  iVar17 = iRam000000011d4640a0;
  if (iVar9 != 0) {
    if ((((*puRam000000011d4640a8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 2 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d464120,0x56d,xRam000000011d4640c8,xRam000000011d4640c0,0x56d,xRam000000011d4640b8,
                 (int8)*(int2 *)(iRam000000011d4640a0 + uVar16 * 0x2d0 + 4));
    }
    pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
    if (pcVar12 == (char *)0x0) {
      return 2;
    }
    if (*pcVar12 != '\0') {
      return 2;
    }
    func_0x00011db383d0(pcVar12,0x20,xRam000000011d464128);
    iVar11 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
    if (iVar11 == 0) {
      return 2;
    }
    func_0x00011db383d0(iVar11,0x20,xRam000000011d464100,xRam000000011d4640f8,0x56e);
    return 2;
  }
  iVar14 = iRam000000011d4640a0 + uVar16 * 0x2d0;
  iVar9 = (int4)*(int2 *)(iVar14 + 0x5a);
  uVar10 = *(uint4 *)(iVar14 + 0x128);
  if (iVar9 == -1) {
    iVar18 = iVar18 + 0xe4 + iRam000000011d4640a0;
    *(uint4 *)(iVar14 + 300) = uVar10;
  }
  else {
    iVar19 = (int8)iVar9 * 0x2d0;
    if (*(int4 *)(iRam000000011d4640a0 + iVar19) == 1) {
      iVar11 = *(int8 *)(iRam000000011d4640a0 + iVar19 + 0x28);
      uVar4 = *(uint4 *)(iVar11 + 0x20);
      if ((uVar10 & 0xf0) == (uVar4 & 0xf0)) {
        if ((uVar4 & 0xf000) <= (uVar10 & 0xf000)) {
          iVar18 = iVar18 + 0xe4 + iRam000000011d4640a0;
          *(uint4 *)(iVar14 + 300) = uVar4;
          goto code_r0x00011d463e90;
        }
        if ((((*puRam000000011d4640a8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d464130,0x584,xRam000000011d4640c8,xRam000000011d4640c0,0x584,xRam000000011d4640b8,
                     *(xunknown4 *)(iVar11 + 0x20),(int8)*(int2 *)(iVar14 + 4));
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if ((pcVar12 == (char *)0x0) || (*pcVar12 != '\0')) goto code_r0x00011d4636a0;
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d464138);
        iVar17 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        if (iVar17 == 0) goto code_r0x00011d4636a0;
        xVar15 = 0x585;
      }
      else {
        if ((((*puRam000000011d4640a8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4640b0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d464130,0x57b,xRam000000011d4640c8,xRam000000011d4640c0,0x57b,xRam000000011d4640b8,
                     *(xunknown4 *)(iVar11 + 0x20),(int8)*(int2 *)(iVar14 + 4));
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if ((pcVar12 == (char *)0x0) || (*pcVar12 != '\0')) goto code_r0x00011d4636a0;
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d464138);
        iVar17 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        xVar15 = 0x57c;
        if (iVar17 == 0) goto code_r0x00011d4636a0;
      }
      func_0x00011db383d0(iVar17,0x20,xRam000000011d464100,xRam000000011d4640f8,xVar15);
code_r0x00011d4636a0:
      pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,2);
      if ((pcVar12 != (char *)0x0) && (*pcVar12 == '\0')) {
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d464140,
                            *(xunknown4 *)(iRam000000011d4640a0 + uVar16 * 0x2d0 + 0x128),
                            *(xunknown4 *)(iVar11 + 0x20));
      }
      return 2;
    }
    iVar18 = iVar18 + 0xe4 + iRam000000011d4640a0;
    *(uint4 *)(iVar14 + 300) = uVar10;
    if (*(int4 *)(iVar17 + iVar19) == 1) {
code_r0x00011d463e90:
      func_0x00011ca370a4(iVar18,*(int8 *)(iRam000000011d4640a0 + (int8)iVar9 * 0x2d0 + 0x28) + 0xac,0x40);
      goto code_r0x00011d463760;
    }
  }
  func_0x00011ca370a4(iVar18,iVar11,0x40);
code_r0x00011d463760:
  if ((*puRam000000011d4640a8 >> 3 & 1) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar13 = (code *)func_0x00011ca368dc();
  if (pcVar13 != (code *)0x0) {
    (*pcVar13)(xRam000000011d464148,xRam000000011d4640c0,0x599,xRam000000011d4640b8);
  }
  puVar8 = puRam000000011d4640a8;
  if ((*puRam000000011d4640a8 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d464150,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown2 *)(iVar11 + 0x50),
                 (int8)*(int2 *)(iVar11 + 4),*(xunknown4 *)(iVar11 + 8),*(xunknown1 *)(iVar11 + 0xc));
    }
    if ((*puVar8 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d464158,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown1 *)(iVar11 + 0x124),
                 *(xunknown1 *)(iVar11 + 0x138),*(xunknown1 *)(iVar11 + 0x139),*(xunknown4 *)(iVar11 + 0x78),
                 *(xunknown4 *)(iVar11 + 0x130));
    }
  }
  puVar8 = puRam000000011d4640a8;
  if ((*puRam000000011d4640a8 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d464160,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown4 *)(iVar11 + 0x128),
                 *(xunknown4 *)(iVar11 + 300),*(xunknown4 *)(iVar11 + 0x13c));
    }
    if ((*puVar8 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d4640e0,xRam000000011d4640c0,0x599,xRam000000011d4640b8,xRam000000011d464168,
                 *(xunknown4 *)(iVar11 + 0x84),*(xunknown4 *)(iVar11 + 0x88),*(xunknown4 *)(iVar11 + 0x8c),
                 *(xunknown4 *)(iVar11 + 0x90));
    }
  }
  puVar8 = puRam000000011d4640a8;
  if ((*puRam000000011d4640a8 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d4640e0,xRam000000011d4640c0,0x599,xRam000000011d4640b8,xRam000000011d464170,
                 *(xunknown4 *)(iVar11 + 0x94),*(xunknown4 *)(iVar11 + 0x98),*(xunknown4 *)(iVar11 + 0x9c),
                 *(xunknown4 *)(iVar11 + 0xa0));
    }
    if ((*puVar8 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d4640e0,xRam000000011d4640c0,0x599,xRam000000011d4640b8,xRam000000011d464178,
                 *(xunknown4 *)(iVar11 + 0x30),*(xunknown4 *)(iVar11 + 0x34),*(xunknown4 *)(iVar11 + 0x38),
                 *(xunknown4 *)(iVar11 + 0x3c));
    }
  }
  puVar8 = puRam000000011d4640a8;
  if ((*puRam000000011d4640a8 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d464180,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown2 *)(iVar11 + 0xa8),
                 *(xunknown2 *)(iVar11 + 0xb8),*(xunknown2 *)(iVar11 + 200),*(xunknown2 *)(iVar11 + 0xd8),
                 *(xunknown2 *)(iVar11 + 0xac),*(xunknown2 *)(iVar11 + 0xbc),*(xunknown2 *)(iVar11 + 0xcc),
                 *(xunknown2 *)(iVar11 + 0xdc));
    }
    if ((*puVar8 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d464188,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown2 *)(iVar11 + 0xaa),
                 *(xunknown2 *)(iVar11 + 0xba),*(xunknown2 *)(iVar11 + 0xca),*(xunknown2 *)(iVar11 + 0xda),
                 *(xunknown2 *)(iVar11 + 0xae),*(xunknown2 *)(iVar11 + 0xbe),*(xunknown2 *)(iVar11 + 0xce),
                 *(xunknown2 *)(iVar11 + 0xde));
    }
    puVar8 = puRam000000011d4640a8;
    if ((*puRam000000011d4640a8 >> 3 & 1) != 0) {
      if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
        return 0;
      }
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 != (code *)0x0) {
        iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
        (*pcVar13)(xRam000000011d464190,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown4 *)(iVar11 + 0xa4),
                   *(xunknown4 *)(iVar11 + 0xb4),*(xunknown4 *)(iVar11 + 0xc4),*(xunknown4 *)(iVar11 + 0xd4),
                   *(xunknown4 *)(iVar11 + 0xb0),*(xunknown4 *)(iVar11 + 0xc0),*(xunknown4 *)(iVar11 + 0xd0),
                   *(xunknown4 *)(iVar11 + 0xe0));
      }
      if ((*puVar8 & 8) == 0) {
        return 0;
      }
      if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
        return 0;
      }
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 != (code *)0x0) {
        iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
        (*pcVar13)(xRam000000011d464198,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown2 *)(iVar11 + 0xe8),
                   *(xunknown2 *)(iVar11 + 0xf8),*(xunknown2 *)(iVar11 + 0x108),*(xunknown2 *)(iVar11 + 0x118),
                   *(xunknown2 *)(iVar11 + 0xec),*(xunknown2 *)(iVar11 + 0xfc),*(xunknown2 *)(iVar11 + 0x10c),
                   *(xunknown2 *)(iVar11 + 0x11c));
      }
    }
  }
  puVar8 = puRam000000011d4640a8;
  if ((*puRam000000011d4640a8 >> 3 & 1) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar13 = (code *)func_0x00011ca368dc();
  if (pcVar13 != (code *)0x0) {
    iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
    (*pcVar13)(xRam000000011d464188,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown2 *)(iVar11 + 0xea),
               *(xunknown2 *)(iVar11 + 0xfa),*(xunknown2 *)(iVar11 + 0x10a),*(xunknown2 *)(iVar11 + 0x11a),
               *(xunknown2 *)(iVar11 + 0xee),*(xunknown2 *)(iVar11 + 0xfe),*(xunknown2 *)(iVar11 + 0x10e),
               *(xunknown2 *)(iVar11 + 0x11e));
  }
  if ((*puVar8 & 8) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar13 = (code *)func_0x00011ca368dc();
  if (pcVar13 != (code *)0x0) {
    iVar11 = iRam000000011d4640a0 + uVar16 * 0x2d0;
    (*pcVar13)(xRam000000011d464190,xRam000000011d4640c0,0x599,xRam000000011d4640b8,*(xunknown4 *)(iVar11 + 0xe4),
               *(xunknown4 *)(iVar11 + 0xf4),*(xunknown4 *)(iVar11 + 0x104),*(xunknown4 *)(iVar11 + 0x114),
               *(xunknown4 *)(iVar11 + 0xf0),*(xunknown4 *)(iVar11 + 0x100),*(xunknown4 *)(iVar11 + 0x110),
               *(xunknown4 *)(iVar11 + 0x120));
  }
  if ((*puRam000000011d4640a8 >> 3 & 1) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d4640b0 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar13 = (code *)func_0x00011ca368dc();
  if (pcVar13 == (code *)0x0) {
    return 0;
  }
  (*pcVar13)(xRam000000011d464148,xRam000000011d4640c0,0x599,xRam000000011d4640b8);
  return 0;
}
