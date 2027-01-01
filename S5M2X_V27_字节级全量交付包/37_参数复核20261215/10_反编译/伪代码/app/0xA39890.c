
xunknown4 F_A39890(int2 param_1)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  xunknown4 xVar4;
  xunknown4 xVar5;
  int2 iVar6;
  uint4 *puVar7;
  int4 iVar8;
  int4 iVar9;
  uint4 uVar10;
  char *pcVar11;
  int8 iVar12;
  int8 iVar13;
  code *pcVar14;
  uint4 uVar15;
  xunknown8 xVar16;
  int8 iVar17;
  int8 iVar18;
  uint8 uVar19;
  int8 iVar20;
  int8 iVar21;
  int8 iVar22;
  
  iVar13 = iRam000000011d470cc8;
  uVar19 = (uint8)param_1;
  iVar18 = iRam000000011d470cc8 + uVar19 * 0x2d0;
  iVar21 = (int8)(int4)param_1 * 0x2d0;
  iVar6 = *(int2 *)(iVar18 + 0x52);
  iVar22 = (int8)iVar6;
  iVar12 = iRam000000011d470cc8 + iVar22 * 0x2d0;
  xVar16 = *(xunknown8 *)(iVar12 + 0x94);
  xVar3 = *(xunknown8 *)(iVar12 + 0x9c);
  iVar20 = *(int8 *)(iVar18 + 0x28);
  *(xunknown8 *)(iVar18 + 0x84) = xVar16;
  *(xunknown8 *)(iVar18 + 0x8c) = xVar3;
  *(xunknown8 *)(iVar18 + 0x94) = xVar16;
  *(xunknown8 *)(iVar18 + 0x9c) = xVar3;
  iVar9 = (int4)param_1;
  if (iVar6 == -1) {
    iVar18 = iVar21 + 0xa4 + iVar13;
    iVar13 = iVar21 + 0xe4 + iVar13;
code_r0x00011d46fa1c:
    iVar12 = (int8)(int4)iVar6 * 0x2d0 + 0xe4 + iRam000000011d470cc8;
    func_0x00011ca370a4(iVar18,iVar12,0x40);
    func_0x00011ca370a4(iVar13,iVar12,0x40);
  }
  else {
    iVar8 = *(int4 *)(iVar13 + iVar22 * 0x2d0);
    if (iVar8 != 1) {
      if (iVar8 == 5) {
        uVar10 = *(uint4 *)(iVar12 + 300) & 0xff0fffff;
        if (uVar10 != 0x2302) {
          if (uVar10 < 0x2303) {
            if ((uVar10 != 0x302) && (uVar10 != 0x1302)) goto code_r0x00011d46fbe0;
          }
          else if ((uVar10 != 0x12302) && ((uVar10 != 0x51302 && (uVar10 != 0x3302)))) {
code_r0x00011d46fbe0:
            if (((*puRam000000011d470cd0 & 1) != 0) &&
               (((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0 &&
                (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
              (*pcVar14)(xRam000000011d470d20,0x424,xRam000000011d470cf0,xRam000000011d470ce8,0x424,
                         xRam000000011d470ce0,*(xunknown4 *)(iRam000000011d470cc8 + iVar22 * 0x2d0 + 300),
                         (int8)*(int2 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 4));
            }
            pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
            if ((pcVar11 == (char *)0x0) || (*pcVar11 != '\0')) goto code_r0x00011d46fc1c;
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d00);
            iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
            xVar16 = 0x425;
            if (iVar12 == 0) goto code_r0x00011d46fc1c;
            goto code_r0x00011d4705a4;
          }
        }
        iVar13 = iRam000000011d470cc8 + uVar19 * 0x2d0;
        iVar18 = iRam000000011d470cc8 + iVar22 * 0x2d0;
        *(uint4 *)(iVar13 + 0x128) = *(uint4 *)(iVar12 + 300);
        *(xunknown1 *)(iVar13 + 0x138) = *(xunknown1 *)(iVar18 + 0x138);
      }
      else if (iVar8 == 6) {
        if ((*(uint4 *)(iVar12 + 300) & 0xff0fffff) != 0x4302) {
          if ((((*puRam000000011d470cd0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0)) &&
             (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
            (*pcVar14)(xRam000000011d470d28,0x437,xRam000000011d470cf0,xRam000000011d470ce8,0x437,xRam000000011d470ce0
                       ,*(xunknown4 *)(iVar12 + 300),(int8)*(int2 *)(iVar18 + 4));
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
          if ((pcVar11 == (char *)0x0) || (*pcVar11 != '\0')) goto code_r0x00011d46fc1c;
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d00);
          iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
          if (iVar12 == 0) goto code_r0x00011d46fc1c;
          xVar16 = 0x438;
code_r0x00011d4705a4:
          func_0x00011db383d0(iVar12,0x20,xRam000000011d470d10,xRam000000011d470d08,xVar16);
code_r0x00011d46fc1c:
          pcVar11 = (char *)func_0x00011d418e50(iVar9,2);
          if (pcVar11 == (char *)0x0) {
            return 2;
          }
          if (*pcVar11 == '\0') {
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d18,
                                *(xunknown4 *)(iRam000000011d470cc8 + iVar22 * 0x2d0 + 300));
            return 2;
          }
          return 2;
        }
        *(uint4 *)(iVar18 + 0x128) = *(uint4 *)(iVar12 + 300);
        *(xunknown1 *)(iVar18 + 0x138) = *(xunknown1 *)(iVar12 + 0x138);
      }
code_r0x00011d46f924:
      iVar18 = iRam000000011d470cc8 + iVar21 + 0xa4;
      iVar13 = iRam000000011d470cc8 + iVar21 + 0xe4;
      goto code_r0x00011d46fa1c;
    }
    iVar12 = *(int8 *)(iVar12 + 0x28);
    uVar10 = *(uint4 *)(iVar12 + 0x20) & 0xff0fffff;
    if (uVar10 != 0x2224) {
      if (uVar10 < 0x2225) {
        if (uVar10 != 0x1214) {
          if (uVar10 < 0x1215) {
            if ((uVar10 != 0x214) && (uVar10 != 0x224)) goto code_r0x00011d46fb0c;
          }
          else if ((uVar10 != 0x1224) && (uVar10 != 0x2214)) goto code_r0x00011d46fb0c;
        }
      }
      else if (uVar10 != 0x12214) {
        if (uVar10 < 0x12215) {
          if ((uVar10 != 0x4214) && (uVar10 != 0x4224)) goto code_r0x00011d46fb0c;
        }
        else if ((uVar10 != 0x51214) && ((uVar10 != 0x51224 && (uVar10 != 0x12224)))) {
code_r0x00011d46fb0c:
          if (((*puRam000000011d470cd0 & 1) != 0) &&
             (((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0 &&
              (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
            (*pcVar14)(xRam000000011d470cf8,0x3fe,xRam000000011d470cf0,xRam000000011d470ce8,0x3fe,xRam000000011d470ce0
                       ,*(xunknown4 *)(iVar12 + 0x20),(int8)*(int2 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 4));
          }
          pcVar11 = (char *)func_0x00011d418e50((int4)param_1,1);
          if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d00);
            iVar13 = func_0x00011d418e50(iVar9,0);
            if (iVar13 != 0) {
              func_0x00011db383d0(iVar13,0x20,xRam000000011d470d10,xRam000000011d470d08,0x3ff);
            }
          }
          pcVar11 = (char *)func_0x00011d418e50(iVar9,2);
          if (pcVar11 == (char *)0x0) {
            return 2;
          }
          if (*pcVar11 != '\0') {
            return 2;
          }
          xVar1 = *(xunknown4 *)(iVar12 + 0x20);
          goto code_r0x00011d46fb64;
        }
      }
    }
    iVar17 = iRam000000011d470cc8 + uVar19 * 0x2d0;
    iVar18 = iRam000000011d470cc8 + iVar21 + 0xa4;
    *(uint4 *)(iVar17 + 0x128) = *(uint4 *)(iVar12 + 0x20);
    func_0x00011ca370a4(iVar18,iVar12 + 0xac,0x40);
    iVar13 = iRam000000011d470cc8 + iVar21 + 0xe4;
    func_0x00011ca370a4(iVar13,iVar12 + 0xac,0x40);
    iVar22 = iRam000000011d470cc8;
    *(xunknown1 *)(iVar17 + 0x138) = *(xunknown1 *)(iVar12 + 0x24);
    if (*(int2 *)(iVar17 + 0x52) == -1) goto code_r0x00011d46fa1c;
    if (*(int4 *)(iVar22 + (int8)*(int2 *)(iVar17 + 0x52) * 0x2d0) != 1) goto code_r0x00011d46f924;
  }
  iVar8 = func_0x00011d4169c0(iVar9);
  if (iVar8 != 0) {
    if ((((*puRam000000011d470cd0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0)) &&
       (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
      (*pcVar14)(xRam000000011d470d30,0x453,xRam000000011d470cf0,xRam000000011d470ce8,0x453,xRam000000011d470ce0,
                 (int8)*(int2 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 4));
    }
    pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
    if (pcVar11 == (char *)0x0) {
      return 2;
    }
    if (*pcVar11 != '\0') {
      return 2;
    }
    func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d38);
    iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
    if (iVar12 == 0) {
      return 2;
    }
    func_0x00011db383d0(iVar12,0x20,xRam000000011d470d10,xRam000000011d470d08,0x454);
    return 2;
  }
  iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
  iVar6 = *(int2 *)(iVar12 + 0x5a);
  if (iVar6 == -1) goto code_r0x00011d46fc7c;
  iVar13 = (int8)iVar6 * 0x2d0;
  iVar8 = *(int4 *)(iRam000000011d470cc8 + iVar13);
  if (iVar8 == 1) {
    iVar13 = *(int8 *)(iRam000000011d470cc8 + iVar13 + 0x28);
    uVar10 = *(uint4 *)(iVar13 + 0x20);
    if (*(uint4 *)(iVar20 + 0xa0) != uVar10) {
      if ((((*puRam000000011d470cd0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0)) &&
         (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
        (*pcVar14)(xRam000000011d470d40,0x45f,xRam000000011d470cf0,xRam000000011d470ce8,0x45f,xRam000000011d470ce0,
                   (int8)*(int2 *)(iVar12 + 4),*(xunknown4 *)(iVar20 + 0xa0),*(xunknown4 *)(iVar13 + 0x20));
      }
      pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
      if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d48);
        iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
        if (iVar12 != 0) {
          func_0x00011db383d0(iVar12,0x20,xRam000000011d470d10,xRam000000011d470d08,0x460);
        }
      }
      pcVar11 = (char *)func_0x00011d418e50(iVar9,2);
      if (pcVar11 == (char *)0x0) {
        return 2;
      }
      if (*pcVar11 == '\0') {
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d50,*(xunknown4 *)(iVar20 + 0xa0),
                            *(xunknown4 *)(iVar13 + 0x20));
        return 2;
      }
      return 2;
    }
    uVar15 = uVar10 & 0xff0fffff;
    if (uVar15 != 0x2224) {
      if (uVar15 < 0x2225) {
        if (uVar15 != 0x1214) {
          if (uVar15 < 0x1215) {
            if ((uVar15 != 0x214) && (uVar15 != 0x224)) goto code_r0x00011d470988;
          }
          else if ((uVar15 != 0x1224) && (uVar15 != 0x2214)) goto code_r0x00011d470988;
        }
      }
      else if (uVar15 != 0x12214) {
        if (uVar15 < 0x12215) {
          if ((uVar15 != 0x3214) && (uVar15 != 0x3224)) goto code_r0x00011d470988;
        }
        else if ((uVar15 != 0x51214) && ((uVar15 != 0x51224 && (uVar15 != 0x12224)))) {
code_r0x00011d470988:
          if (((*puRam000000011d470cd0 & 1) != 0) &&
             (((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0 &&
              (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
            (*pcVar14)(xRam000000011d470cf8,0x47b,xRam000000011d470cf0,xRam000000011d470ce8,0x47b,xRam000000011d470ce0
                       ,*(xunknown4 *)(iVar13 + 0x20),(int8)*(int2 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 4));
          }
          pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
          if ((pcVar11 == (char *)0x0) || (*pcVar11 != '\0')) goto code_r0x00011d47063c;
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d00);
          iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
          xVar16 = 0x47c;
          goto joined_r0x00011d4709e4;
        }
      }
    }
    *(uint4 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 300) = uVar10;
    goto code_r0x00011d46fc7c;
  }
  if (iVar8 == 0xe) {
    uVar15 = *(uint4 *)(iVar20 + 0xa0);
    uVar10 = uVar15 & 0xff0fffff;
    if (uVar10 != 0x2302) {
      if (uVar10 < 0x2303) {
        if ((uVar10 != 0x302) && (uVar10 != 0x1302)) goto code_r0x00011d470600;
      }
      else if ((uVar10 != 0x12302) && ((uVar10 != 0x51302 && (uVar10 != 0x3302)))) {
code_r0x00011d470600:
        if (((*puRam000000011d470cd0 & 1) != 0) &&
           (((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0 &&
            (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
          (*pcVar14)(xRam000000011d470d58,0x491,xRam000000011d470cf0,xRam000000011d470ce8,0x491,xRam000000011d470ce0,
                     *(xunknown4 *)(iVar20 + 0xa0),(int8)*(int2 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 4));
        }
        pcVar11 = (char *)func_0x00011d418e50(iVar9,1);
        if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d60);
          iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
          xVar16 = 0x492;
joined_r0x00011d4709e4:
          if (iVar12 != 0) {
code_r0x00011d4708f4:
            func_0x00011db383d0(iVar12,0x20,xRam000000011d470d10,xRam000000011d470d08,xVar16);
          }
        }
code_r0x00011d47063c:
        pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,2);
        if (pcVar11 == (char *)0x0) {
          return 2;
        }
        if (*pcVar11 != '\0') {
          return 2;
        }
        xVar1 = *(xunknown4 *)(iVar20 + 0xa0);
code_r0x00011d46fb64:
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d18,xVar1);
        return 2;
      }
    }
  }
  else {
    if (iVar8 != 10) goto code_r0x00011d46fc7c;
    uVar15 = *(uint4 *)(iVar20 + 0xa0);
    uVar10 = uVar15 & 0xff0fffff;
    if (uVar10 != 0x12214) {
      if (uVar10 < 0x12215) {
        if ((uVar10 != 0x214) && (uVar10 != 0x224)) goto code_r0x00011d470894;
      }
      else if ((uVar10 != 0x51214) && ((uVar10 != 0x51224 && (uVar10 != 0x12224)))) {
code_r0x00011d470894:
        if (((*puRam000000011d470cd0 & 1) != 0) &&
           (((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0 &&
            (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
          (*pcVar14)(xRam000000011d470d68,0x4ad,xRam000000011d470cf0,xRam000000011d470ce8,0x4ad,xRam000000011d470ce0,
                     *(xunknown4 *)(iVar20 + 0xa0),(int8)*(int2 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 4));
        }
        pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
        if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
          func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d70);
          iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
          if (iVar12 != 0) {
            xVar16 = 0x4ae;
            goto code_r0x00011d4708f4;
          }
        }
        goto code_r0x00011d47063c;
      }
    }
  }
  *(uint4 *)(iRam000000011d470cc8 + uVar19 * 0x2d0 + 300) = uVar15;
code_r0x00011d46fc7c:
  iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
  if (*(char *)(iVar12 + 0xc) != '\x01') {
    iVar18 = (int8)(int4)*(int2 *)(iVar12 + 0x54) * 0x2d0 + 0x94;
    iVar13 = iVar18 + iRam000000011d470cc8;
    xVar5 = *(xunknown4 *)(iVar18 + iRam000000011d470cc8);
    xVar1 = *(xunknown4 *)(iVar13 + 4);
    xVar2 = *(xunknown4 *)(iVar13 + 8);
    xVar4 = *(xunknown4 *)(iVar13 + 0xc);
    iVar9 = func_0x00011d414fd0(CONCAT44(xVar1,xVar5),*(xunknown8 *)(iVar13 + 8),
                                *(xunknown8 *)(iRam000000011d470cc8 + iVar21 + 0x84),
                                *(xunknown8 *)(iRam000000011d470cc8 + iVar21 + 0x8c));
    puVar7 = puRam000000011d470cd0;
    if (iVar9 == 2) {
      uVar10 = *puRam000000011d470cd0;
      if (((uVar10 & 1) != 0) && ((*(uint2 *)*pxRam000000011d470cd8 >> 2 & 1) != 0)) {
        pcVar14 = (code *)func_0x00011ca368dc();
        if (pcVar14 != (code *)0x0) {
          (*pcVar14)(xRam000000011d470d78,0x4bd,xRam000000011d470cf0,xRam000000011d470ce8,0x4bd,xRam000000011d470ce0,
                     (int8)*(int2 *)(iVar12 + 4));
        }
        uVar10 = *puVar7;
      }
      if (((uVar10 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) != 0)) {
        pcVar14 = (code *)func_0x00011ca368dc();
        if (pcVar14 != (code *)0x0) {
          (*pcVar14)(xRam000000011d470d88,xRam000000011d470ce8,0x4be,xRam000000011d470ce0,xRam000000011d470d80,xVar5,
                     xVar1,xVar2,xVar4);
        }
        if ((((*puRam000000011d470cd0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) != 0)) &&
           (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
          iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
          (*pcVar14)(xRam000000011d470d88,xRam000000011d470ce8,0x4bf,xRam000000011d470ce0,xRam000000011d470d90,
                     *(xunknown4 *)(iVar12 + 0x84),*(xunknown4 *)(iVar12 + 0x88),*(xunknown4 *)(iVar12 + 0x8c),
                     *(xunknown4 *)(iVar12 + 0x90));
        }
      }
      pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,1);
      if ((pcVar11 != (char *)0x0) && (*pcVar11 == '\0')) {
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d470d98);
        iVar12 = func_0x00011d418e50(uVar19 & 0xffffffff,0);
        if (iVar12 != 0) {
          func_0x00011db383d0(iVar12,0x20,xRam000000011d470d10,xRam000000011d470d08,0x4c0);
        }
      }
      pcVar11 = (char *)func_0x00011d418e50(uVar19 & 0xffffffff,2);
      if (pcVar11 == (char *)0x0) {
        return 2;
      }
      if (*pcVar11 == '\0') {
        func_0x00011db383d0(pcVar11,0x20,xRam000000011d470da0,xVar2,xVar4);
        return 2;
      }
      return 2;
    }
  }
  if ((*puRam000000011d470cd0 >> 3 & 1) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar14 = (code *)func_0x00011ca368dc();
  if (pcVar14 != (code *)0x0) {
    (*pcVar14)(xRam000000011d470da8,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0);
  }
  puVar7 = puRam000000011d470cd0;
  if ((*puRam000000011d470cd0 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470db0,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown2 *)(iVar12 + 0x50),
                 (int8)*(int2 *)(iVar12 + 4),*(xunknown4 *)(iVar12 + 8),*(xunknown1 *)(iVar12 + 0xc));
    }
    if ((*puVar7 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470db8,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown1 *)(iVar12 + 0x124),
                 *(xunknown1 *)(iVar12 + 0x138),*(xunknown1 *)(iVar12 + 0x139),*(xunknown4 *)(iVar12 + 0x78),
                 *(xunknown4 *)(iVar12 + 0x130));
    }
  }
  puVar7 = puRam000000011d470cd0;
  if ((*puRam000000011d470cd0 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470dc0,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown4 *)(iVar12 + 0x128),
                 *(xunknown4 *)(iVar12 + 300),*(xunknown4 *)(iVar12 + 0x13c));
    }
    if ((*puVar7 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470d88,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,xRam000000011d470dc8,
                 *(xunknown4 *)(iVar12 + 0x84),*(xunknown4 *)(iVar12 + 0x88),*(xunknown4 *)(iVar12 + 0x8c),
                 *(xunknown4 *)(iVar12 + 0x90));
    }
  }
  puVar7 = puRam000000011d470cd0;
  if ((*puRam000000011d470cd0 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470d88,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,xRam000000011d470dd0,
                 *(xunknown4 *)(iVar12 + 0x94),*(xunknown4 *)(iVar12 + 0x98),*(xunknown4 *)(iVar12 + 0x9c),
                 *(xunknown4 *)(iVar12 + 0xa0));
    }
    if ((*puVar7 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470d88,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,xRam000000011d470dd8,
                 *(xunknown4 *)(iVar12 + 0x30),*(xunknown4 *)(iVar12 + 0x34),*(xunknown4 *)(iVar12 + 0x38),
                 *(xunknown4 *)(iVar12 + 0x3c));
    }
  }
  puVar7 = puRam000000011d470cd0;
  if ((*puRam000000011d470cd0 >> 3 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470de0,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown2 *)(iVar12 + 0xa8),
                 *(xunknown2 *)(iVar12 + 0xb8),*(xunknown2 *)(iVar12 + 200),*(xunknown2 *)(iVar12 + 0xd8),
                 *(xunknown2 *)(iVar12 + 0xac),*(xunknown2 *)(iVar12 + 0xbc),*(xunknown2 *)(iVar12 + 0xcc),
                 *(xunknown2 *)(iVar12 + 0xdc));
    }
    if ((*puVar7 & 8) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
      (*pcVar14)(xRam000000011d470de8,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown2 *)(iVar12 + 0xaa),
                 *(xunknown2 *)(iVar12 + 0xba),*(xunknown2 *)(iVar12 + 0xca),*(xunknown2 *)(iVar12 + 0xda),
                 *(xunknown2 *)(iVar12 + 0xae),*(xunknown2 *)(iVar12 + 0xbe),*(xunknown2 *)(iVar12 + 0xce),
                 *(xunknown2 *)(iVar12 + 0xde));
    }
    puVar7 = puRam000000011d470cd0;
    if ((*puRam000000011d470cd0 >> 3 & 1) != 0) {
      if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
        return 0;
      }
      pcVar14 = (code *)func_0x00011ca368dc();
      if (pcVar14 != (code *)0x0) {
        iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
        (*pcVar14)(xRam000000011d470df0,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown4 *)(iVar12 + 0xa4),
                   *(xunknown4 *)(iVar12 + 0xb4),*(xunknown4 *)(iVar12 + 0xc4),*(xunknown4 *)(iVar12 + 0xd4),
                   *(xunknown4 *)(iVar12 + 0xb0),*(xunknown4 *)(iVar12 + 0xc0),*(xunknown4 *)(iVar12 + 0xd0),
                   *(xunknown4 *)(iVar12 + 0xe0));
      }
      if ((*puVar7 & 8) == 0) {
        return 0;
      }
      if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
        return 0;
      }
      pcVar14 = (code *)func_0x00011ca368dc();
      if (pcVar14 != (code *)0x0) {
        iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
        (*pcVar14)(xRam000000011d470df8,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown2 *)(iVar12 + 0xe8),
                   *(xunknown2 *)(iVar12 + 0xf8),*(xunknown2 *)(iVar12 + 0x108),*(xunknown2 *)(iVar12 + 0x118),
                   *(xunknown2 *)(iVar12 + 0xec),*(xunknown2 *)(iVar12 + 0xfc),*(xunknown2 *)(iVar12 + 0x10c),
                   *(xunknown2 *)(iVar12 + 0x11c));
      }
    }
  }
  puVar7 = puRam000000011d470cd0;
  if ((*puRam000000011d470cd0 >> 3 & 1) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar14 = (code *)func_0x00011ca368dc();
  if (pcVar14 != (code *)0x0) {
    iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
    (*pcVar14)(xRam000000011d470de8,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown2 *)(iVar12 + 0xea),
               *(xunknown2 *)(iVar12 + 0xfa),*(xunknown2 *)(iVar12 + 0x10a),*(xunknown2 *)(iVar12 + 0x11a),
               *(xunknown2 *)(iVar12 + 0xee),*(xunknown2 *)(iVar12 + 0xfe),*(xunknown2 *)(iVar12 + 0x10e),
               *(xunknown2 *)(iVar12 + 0x11e));
  }
  if ((*puVar7 & 8) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar14 = (code *)func_0x00011ca368dc();
  if (pcVar14 != (code *)0x0) {
    iVar12 = iRam000000011d470cc8 + uVar19 * 0x2d0;
    (*pcVar14)(xRam000000011d470df0,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0,*(xunknown4 *)(iVar12 + 0xe4),
               *(xunknown4 *)(iVar12 + 0xf4),*(xunknown4 *)(iVar12 + 0x104),*(xunknown4 *)(iVar12 + 0x114),
               *(xunknown4 *)(iVar12 + 0xf0),*(xunknown4 *)(iVar12 + 0x100),*(xunknown4 *)(iVar12 + 0x110),
               *(xunknown4 *)(iVar12 + 0x120));
  }
  if ((*puRam000000011d470cd0 >> 3 & 1) == 0) {
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d470cd8 >> 3 & 1) == 0) {
    return 0;
  }
  pcVar14 = (code *)func_0x00011ca368dc();
  if (pcVar14 == (code *)0x0) {
    return 0;
  }
  (*pcVar14)(xRam000000011d470da8,xRam000000011d470ce8,0x4c6,xRam000000011d470ce0);
  return 0;
}
