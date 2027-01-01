
void F_43D0B0(int8 param_1)

{
  uint4 uVar1;
  int4 iVar2;
  uint1 uVar3;
  xunknown2 xVar4;
  int4 *piVar5;
  char *pcVar6;
  int8 *piVar7;
  bool bVar8;
  bool bVar9;
  char cVar10;
  int4 iVar11;
  int4 iVar12;
  int8 iVar13;
  xunknown8 xVar14;
  int8 iVar15;
  uint4 uVar16;
  xunknown8 xVar17;
  int2 iVar18;
  int2 iVar19;
  int4 iVar20;
  int8 iVar21;
  xunknown1 xStack_5b9;
  xunknown8 xStack_5b8;
  xunknown2 xStack_5b0;
  xunknown2 xStack_5ae;
  uint4 uStack_5ac;
  xunknown4 xStack_5a8;
  xunknown4 xStack_5a4;
  xunknown4 xStack_5a0;
  xunknown4 xStack_59c;
  xunknown4 xStack_598;
  xunknown2 xStack_594;
  xunknown2 xStack_590;
  xunknown2 xStack_58e;
  xunknown4 xStack_58c;
  xunknown4 xStack_588;
  xunknown4 xStack_584;
  xunknown4 xStack_580;
  xunknown1 axStack_4fc [12];
  int2 iStack_4f0;
  int2 iStack_4ee;
  xunknown1 xStack_4ec;
  xunknown1 xStack_4eb;
  uint4 uStack_4e8;
  xunknown1 xStack_4e4;
  xunknown4 xStack_4e0;
  xunknown4 xStack_4dc;
  xunknown4 xStack_4d8;
  xunknown4 xStack_4d4;
  xunknown1 xStack_4d0;
  xunknown8 xStack_4c8;
  xunknown8 xStack_4c0;
  xunknown8 xStack_4b8;
  xunknown8 xStack_4b0;
  int2 iStack_4a8;
  xunknown1 xStack_4a6;
  xunknown2 xStack_4a4;
  xunknown2 xStack_4a2;
  xunknown2 xStack_4a0;
  xunknown1 axStack_498 [1008];
  int2 iStack_a8;
  xunknown4 xStack_a4;
  xunknown4 xStack_a0;
  xunknown4 xStack_9c;
  xunknown4 xStack_98;
  int4 iStack_94;
  xunknown8 xStack_90;
  int4 iStack_88;
  int2 iStack_84;
  xunknown4 xStack_80;
  xunknown4 xStack_7c;
  xunknown4 xStack_78;
  xunknown4 xStack_74;
  xunknown8 xStack_70;
  int4 iStack_68;
  xunknown4 xStack_64;
  xunknown4 xStack_60;
  xunknown4 xStack_5c;
  xunknown4 xStack_58;
  xunknown2 xStack_54;
  xunknown2 xStack_52;
  xunknown2 xStack_50;
  xunknown4 xStack_4c;
  xunknown4 xStack_48;
  xunknown4 xStack_44;
  xunknown4 xStack_40;
  uint2 uStack_3c;
  int4 iStack_38;
  xunknown1 xStack_34;
  xunknown1 xStack_33;
  xunknown1 xStack_32;
  xunknown1 xStack_31;
  xunknown4 xStack_30;
  int4 iStack_2c;
  uint4 uStack_28;
  uint4 uStack_24;
  uint4 uStack_20;
  xunknown1 xStack_1c;
  xunknown1 xStack_1b;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  int4 iStack_8;
  
  iVar13 = func_0x00011cee1e60(*(xunknown2 *)(param_1 + 10));
  iVar21 = *(int8 *)(param_1 + 0x318);
  func_0x00011ca3625c(&iStack_4f0,0,0x4f0);
  iVar15 = iRam000000011ce74300;
  if (*(char *)(param_1 + 0x139c) == '\x01') {
    iVar18 = *(int2 *)(iRam000000011ce74300 + 0xa8);
    iVar19 = *(int2 *)(iRam000000011ce74300 + 0xaa);
    if (*(char *)(iVar13 + 0x13) == '\0') {
      iVar18 = iVar18 + 0x300;
      iVar19 = iVar19 + 0x300;
    }
  }
  else {
    iVar18 = (int2)piRam000000011ce74308[4];
    iVar19 = *(int2 *)((int8)piRam000000011ce74308 + 0x12);
  }
  uVar3 = *(uint1 *)(param_1 + 800);
  xStack_5a8 = 0;
  xStack_5b0 = CONCAT11(*(xunknown1 *)(iVar13 + 0x23),*(xunknown1 *)(iVar21 + 0x143));
  xStack_5ae = CONCAT11(*(uint1 *)(iRam000000011ce74310 + 0x10) >> 1,*(xunknown1 *)(iRam000000011ce74300 + 0x222));
  uStack_5ac = (uint4)*(uint1 *)(iRam000000011ce74300 + 0x223);
  xStack_58c = 0;
  xStack_588 = 0;
  xStack_584 = 0;
  xStack_580 = 0;
  func_0x00011ce72340(&xStack_5b0,&xStack_588,&xStack_584);
  xVar14 = func_0x00011ce72750(iVar21 + 9);
  iVar12 = (int4)xVar14;
  iVar11 = func_0x00011ce72550(xVar14,&xStack_5b0,uVar3,*(xunknown1 *)(iVar15 + 0x3bd));
  func_0x00011d272180(param_1 + 0xf88);
  func_0x00011ce6aa10(*(xunknown2 *)(iVar15 + 0xe0),iVar15 + 0xea,&xStack_5a4);
  iVar13 = iRam000000011ce74318;
  func_0x00011ce76ee0(*(xunknown1 *)(iRam000000011ce74318 + 0x2f47),*(xunknown1 *)(iRam000000011ce74318 + 0x2f39),
                      *(xunknown2 *)(iVar15 + 0xba),0,&xStack_5b9);
  iVar15 = *(int8 *)(param_1 + 0x318);
  cVar10 = func_0x00011d272180(param_1 + 0xf88);
  if (*(int4 *)(iVar13 + 0xd3c) - 3U < 2 || *(int4 *)(iVar13 + 0xd3c) == 1) {
    if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce74338,xRam000000011ce74330,0x5ac);
      iVar20 = 2;
      goto code_r0x00011ce73228;
    }
code_r0x00011ce73224:
    iVar20 = 2;
  }
  else {
    if (0x78 < *(uint4 *)(param_1 + 0x38)) {
      if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74340,xRam000000011ce74330,0x5b2);
        iVar20 = 2;
        goto code_r0x00011ce73228;
      }
      goto code_r0x00011ce73224;
    }
    if (*(char *)(param_1 + 0x1b) != '\0') {
      if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74348,xRam000000011ce74330,0x5c7);
      }
      goto code_r0x00011ce73224;
    }
    if (*(int4 *)(param_1 + 0xf6c) == 1) {
      if (*(char *)(param_1 + 0x27) != '\0') goto code_r0x00011ce739f0;
      if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74350,xRam000000011ce74330,0x5dc);
        iVar20 = 2;
        goto code_r0x00011ce73228;
      }
      goto code_r0x00011ce73224;
    }
    if (*(int4 *)(param_1 + 0xf6c) == 2) {
      if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74358,xRam000000011ce74330,0x5e1);
        iVar20 = 2;
        goto code_r0x00011ce73228;
      }
      goto code_r0x00011ce73224;
    }
code_r0x00011ce739f0:
    if (*(char *)(iVar15 + 0x2d5) == '\x01') {
      if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74360,xRam000000011ce74330,0x5f3);
      }
      iVar20 = 7;
      if (piRam000000011ce74308[7] == 0) {
        iVar20 = 7;
      }
      else {
code_r0x00011ce73a60:
        piRam000000011ce74308[7] = 0;
      }
    }
    else {
      bVar8 = *(char *)(param_1 + 800) == '4';
      bVar9 = *(char *)(param_1 + 800) == 'I';
      if ((0x10 < iVar11 - 9U) || ((bVar9 || bVar8 && ((char)piRam000000011ce74308[2] != '\0')))) {
        if (((*(uint1 *)(iRam000000011ce74300 + 0x1b0) & 1) == 0) ||
           (*(char *)((int8)piRam000000011ce74308 + 9) == '\0')) {
          if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
            func_0x00011d130240(xRam000000011ce74370,xRam000000011ce74330,0x600);
          }
          iVar2 = piRam000000011ce74308[7];
joined_r0x00011ce73df0:
          if (iVar2 != 0) {
            iVar20 = 0;
            if (iVar2 == 2) {
              piRam000000011ce74308[7] = 3;
            }
            goto code_r0x00011ce73228;
          }
        }
        else {
          if (*(int4 *)(param_1 + 0x2c) == 3) {
            if (piRam000000011ce74308[3] == *(int4 *)(param_1 + 0xfa4)) {
              if (*(char *)(param_1 + 0x139c) == '\0') {
                if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0))
                goto code_r0x00011ce73224;
                func_0x00011d130240(xRam000000011ce74380,xRam000000011ce74330,0x60e);
                iVar20 = 2;
                goto code_r0x00011ce73228;
              }
              goto code_r0x00011ce73d5c;
            }
            if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
              xVar17 = 0x608;
              xVar14 = xRam000000011ce74378;
              goto code_r0x00011ce73fb4;
            }
code_r0x00011ce73d8c:
            iVar2 = piRam000000011ce74308[7];
            goto joined_r0x00011ce73df0;
          }
code_r0x00011ce73d5c:
          if ((bool)(char)piRam000000011ce74308[2] != (bVar9 || bVar8)) {
            if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
              xVar17 = 0x624;
              xVar14 = xRam000000011ce74388;
code_r0x00011ce73fb4:
              func_0x00011d130240(xVar14,xRam000000011ce74330,xVar17);
            }
            goto code_r0x00011ce73d8c;
          }
          if ((!bVar9 && !bVar8) && piRam000000011ce74308[1] != iVar11) {
            if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
              xVar17 = 0x62b;
              xVar14 = xRam000000011ce74390;
              goto code_r0x00011ce73fb4;
            }
            goto code_r0x00011ce73d8c;
          }
          if (iVar12 != *piRam000000011ce74308) {
            if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
              xVar17 = 0x630;
              xVar14 = xRam000000011ce74398;
              goto code_r0x00011ce73fb4;
            }
            goto code_r0x00011ce73d8c;
          }
          if (*(char *)(iVar15 + 0x1d4) != '\0') {
            if (*(char *)(iVar15 + 0x1d7) == '\x03' || *(char *)(iVar15 + 0x2d5) == '\x02') {
              if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0))
              goto code_r0x00011ce73224;
              func_0x00011d130240(xRam000000011ce743a0,xRam000000011ce74330,0x637);
              iVar20 = 2;
            }
            else {
              if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
                func_0x00011d130240(xRam000000011ce743a8,xRam000000011ce74330,0x63b);
              }
code_r0x00011ce741d4:
              iVar20 = 6;
            }
            goto code_r0x00011ce73228;
          }
          if (cVar10 == '\0') {
            if (*(int4 *)(param_1 + 4) == 5) {
              iVar20 = 5;
              if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
                func_0x00011d130240(xRam000000011ce743c8,xRam000000011ce74330,0x656);
              }
            }
            else if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0)) {
              iVar20 = 4;
            }
            else {
              func_0x00011d130240(xRam000000011ce743d0,xRam000000011ce74330,0x65a);
              iVar20 = 4;
            }
            goto code_r0x00011ce73228;
          }
          if ((*(int4 *)(param_1 + 0x2c) != 3) || (piRam000000011ce74308[7] != 0)) {
            cVar10 = func_0x00011d371a70(*(xunknown1 *)(iVar15 + 0xcc));
            if ((cVar10 == '\0') || (*(char *)(iVar15 + 0x2d5) == '\x02')) {
              if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0))
              goto code_r0x00011ce73224;
              func_0x00011d130240(xRam000000011ce743c0,xRam000000011ce74330,0x64f);
              iVar20 = 2;
            }
            else {
              if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0))
              goto code_r0x00011ce741d4;
              func_0x00011d130240(xRam000000011ce743b8,xRam000000011ce74330,0x64a);
              iVar20 = 6;
            }
            goto code_r0x00011ce73228;
          }
          if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
            xVar17 = 0x645;
            xVar14 = xRam000000011ce743b0;
            goto code_r0x00011ce73fb4;
          }
        }
        iVar20 = 0;
        piRam000000011ce74308[7] = 1;
      }
      else {
        if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
          func_0x00011d130240(xRam000000011ce74368,xRam000000011ce74330,0x5fa);
        }
        iVar20 = 1;
        if (piRam000000011ce74308[7] != 0) goto code_r0x00011ce73a60;
        iVar20 = 1;
      }
    }
  }
code_r0x00011ce73228:
  func_0x00011ce6bc20(&xStack_5b8);
  xStack_4ec = uVar3 == 0x34 || uVar3 == 0x49;
  xStack_4eb = *(xunknown1 *)(param_1 + 0x2f2);
  if ((*(uint1 *)(iRam000000011ce74300 + 0x1b0) & 1) == 0) {
    uStack_4e8 = (uint4)*(uint2 *)(iRam000000011ce743d8 + 0x2700);
  }
  else {
    uStack_4e8 = *(uint4 *)(iRam000000011ce74300 + 0x8c);
  }
  xStack_4e4 = *(xunknown1 *)(param_1 + 0xd8);
  xStack_4e0 = xStack_5a4;
  xStack_4dc = xStack_5a0;
  xStack_4d8 = xStack_59c;
  xStack_4d4 = xStack_598;
  xStack_4d0 = xStack_5b9;
  xStack_4a4 = *(xunknown2 *)(iRam000000011ce74300 + 0x372);
  xStack_4a2 = *(xunknown2 *)(iRam000000011ce74300 + 0x374);
  xStack_4c8 = *(xunknown8 *)(iRam000000011ce74300 + 0x310);
  xStack_4c0 = *(xunknown8 *)(iRam000000011ce74300 + 0x318);
  xStack_4b8 = *(xunknown8 *)(iRam000000011ce74300 + 800);
  xStack_4b0 = *(xunknown8 *)(iRam000000011ce74300 + 0x328);
  xStack_4a0 = *(xunknown2 *)(iRam000000011ce74300 + 0x376);
  iStack_4f0 = iVar18;
  iStack_4ee = iVar19;
  iStack_4a8 = iVar18;
  xStack_4a6 = xStack_4eb;
  func_0x00011ca370a4(axStack_498,param_1 + 0xfc8,0x3b8);
  xStack_a4 = xStack_58c;
  xStack_a0 = xStack_588;
  xStack_9c = xStack_584;
  xStack_98 = xStack_580;
  xStack_90 = xStack_5b8;
  xStack_80 = xStack_58c;
  xStack_7c = xStack_588;
  xStack_78 = xStack_584;
  xStack_74 = xStack_580;
  xStack_70 = xStack_5b8;
  xStack_64 = xStack_5a4;
  xStack_60 = xStack_5a0;
  xStack_5c = xStack_59c;
  xStack_58 = xStack_598;
  xStack_54 = *(xunknown2 *)(iVar21 + 0xe);
  xStack_52 = *(xunknown2 *)(iVar21 + 0x28e);
  xStack_50 = *(xunknown2 *)(iVar21 + 0x290);
  uStack_3c = (uint2)*(xunknown4 *)(param_1 + 0x38);
  xStack_4c = xStack_58c;
  xStack_48 = xStack_588;
  xStack_44 = xStack_584;
  xStack_40 = xStack_580;
  xStack_34 = (xunknown1)*(xunknown2 *)(iVar21 + 10);
  xStack_33 = (xunknown1)*(xunknown2 *)(iVar21 + 0xc);
  xStack_32 = (xunknown1)*(xunknown2 *)(iVar21 + 0x134);
  xStack_31 = *(xunknown1 *)(iVar21 + 0x137);
  xStack_30 = 0;
  uStack_28 = (uint4)uVar3;
  xStack_1c = 0;
  uStack_24 = (uint4)*(uint1 *)(iVar21 + 0xbf);
  xStack_18 = xStack_5a4;
  xStack_14 = xStack_5a0;
  xStack_10 = xStack_59c;
  uStack_20 = (uint4)*(uint1 *)(param_1 + 0xe0c);
  xStack_1b = xStack_5b9;
  xStack_c = xStack_598;
  iStack_a8 = iVar18;
  iStack_94 = iVar11;
  iStack_88 = iVar11;
  iStack_84 = iVar18;
  iStack_68 = iVar11;
  iStack_38 = iVar20;
  iStack_2c = iVar12;
  iStack_8 = iVar11;
  if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce743e8,xRam000000011ce743e0,0xb4c,iVar20,piRam000000011ce74308[5]);
  }
  piVar7 = piRam000000011ce743f8;
  piVar5 = piRam000000011ce74308;
  uStack_5ac = uStack_5ac & 0xffff0000;
  xStack_5b0 = *(xunknown2 *)(iRam000000011ce743d8 + 0x32c);
  xStack_5ae = *(xunknown2 *)(iRam000000011ce743d8 + 0x32e);
  iVar12 = piRam000000011ce74308[7];
  if (iVar12 - 2U < 2) {
    iVar12 = func_0x00011ce6e3b0(*piRam000000011ce743f8,&xStack_5b0,iRam000000011ce743f0);
    if (iVar12 != 0) {
      if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0)) {
        iVar12 = piRam000000011ce74308[7];
      }
      else {
        func_0x00011d130240(xRam000000011ce74408,xRam000000011ce743e0,0xb61,iVar12);
        iVar12 = piVar5[7];
      }
      goto code_r0x00011ce7342c;
    }
    iVar15 = *piRam000000011ce74400;
    *piRam000000011ce74400 = *piVar7;
    iVar12 = piVar5[7];
    *piVar7 = iVar15;
    iStack_38 = 0;
    if (iVar12 == 2) {
      piVar5[7] = 0;
      goto code_r0x00011ce73440;
    }
    piVar5[7] = 1;
code_r0x00011ce73788:
    if (*(char *)(param_1 + 0x139c) == '\x01') {
      iVar12 = func_0x00011ce6e0b0(&iStack_4f0,*(xunknown8 *)(iRam000000011ce74300 + 0x348));
      if (iVar12 == 0) {
        piRam000000011ce74308[7] = 2;
      }
      else if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74408,xRam000000011ce743e0,0xb75,iVar12);
      }
    }
    else if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce74410,xRam000000011ce743e0,0xb79);
    }
    iStack_38 = 2;
    uVar16 = piRam000000011ce74308[5];
code_r0x00011ce737b4:
    piVar7 = piRam000000011ce743f8;
    if (uVar16 - 1 < 0x3332) {
      uVar1 = 0;
      if (uStack_3c != 0) {
        uVar1 = (uStack_3c + 0xffff) / (uint4)uStack_3c;
      }
      piRam000000011ce74308[5] = uVar1 + uVar16;
code_r0x00011ce73884:
      if (iStack_38 == 1) goto code_r0x00011ce73800;
    }
    else {
      if (*(char *)(param_1 + 0x139c) == '\x01') {
        func_0x00011ce79750(&iStack_4f0,&iStack_4a8,*piRam000000011ce743f8,axStack_4fc,xRam000000011ce74418);
        iVar15 = *piRam000000011ce74400;
        *piRam000000011ce74400 = *piVar7;
        piVar5 = piRam000000011ce74308;
        *piVar7 = iVar15;
        uVar16 = 0;
        if (uStack_3c != 0) {
          uVar16 = (uStack_3c + 0xffff) / (uint4)uStack_3c;
        }
        piVar5[5] = uVar16;
        goto code_r0x00011ce73884;
      }
      if ((*pcRam000000011ce74320 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74410,xRam000000011ce743e0,0xb99);
        goto code_r0x00011ce73884;
      }
      if (iStack_38 != 1) goto code_r0x00011ce73490;
code_r0x00011ce73800:
      F_43CC20(&iStack_4f0,0,&xStack_5b0,iRam000000011ce743f0);
    }
    cVar10 = *pcRam000000011ce74320;
code_r0x00011ce73450:
    if (cVar10 == '\0') goto code_r0x00011ce73490;
  }
  else {
code_r0x00011ce7342c:
    piVar7 = piRam000000011ce743f8;
    pcVar6 = pcRam000000011ce74320;
    piVar5 = piRam000000011ce74308;
    if (iVar12 == 1) goto code_r0x00011ce73788;
    if (iStack_38 == 0) {
code_r0x00011ce73440:
      piRam000000011ce74308[5] = 0;
      cVar10 = *pcRam000000011ce74320;
      goto code_r0x00011ce73450;
    }
    uVar16 = piRam000000011ce74308[5];
    if (iStack_38 - 1U < 3 || iStack_38 == 7) goto code_r0x00011ce737b4;
    if (uVar16 != 0) {
      if (uVar16 < 0x3333) {
        iStack_38 = 3;
        uVar1 = 0;
        if (uStack_3c != 0) {
          uVar1 = (uStack_3c + 0xffff) / (uint4)uStack_3c;
        }
        piRam000000011ce74308[5] = uVar1 + uVar16;
        cVar10 = *pcVar6;
      }
      else {
        iVar12 = func_0x00011ce6e3b0(*piRam000000011ce743f8,&xStack_5b0,iRam000000011ce743f0);
        pcVar6 = pcRam000000011ce74320;
        if (iVar12 == 0) {
          iVar15 = *piRam000000011ce74400;
          *piRam000000011ce74400 = *piVar7;
          cVar10 = *(char *)(param_1 + 0x139c);
          *piVar7 = iVar15;
          if (cVar10 == '\x01') {
            iVar12 = func_0x00011ce6e0b0(&iStack_4f0,*(xunknown8 *)(iRam000000011ce74300 + 0x348));
            if (iVar12 == 0) {
              uVar16 = 0;
              if (uStack_3c != 0) {
                uVar16 = (uStack_3c + 0xffff) / (uint4)uStack_3c;
              }
              piVar5[5] = uVar16;
              cVar10 = *pcRam000000011ce74320;
            }
            else {
              cVar10 = *pcRam000000011ce74320;
              piVar5[5] = 0;
              if ((cVar10 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0))
              goto code_r0x00011ce73490;
              func_0x00011d130240(xRam000000011ce74408,xRam000000011ce743e0,0xbc5,iVar12);
              cVar10 = *pcRam000000011ce74320;
            }
          }
          else {
            piVar5[5] = 0;
            pcVar6 = pcRam000000011ce74320;
            if ((*pcRam000000011ce74320 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0))
            goto code_r0x00011ce73490;
            func_0x00011d130240(xRam000000011ce74410,xRam000000011ce743e0,0xbcb);
            cVar10 = *pcVar6;
          }
        }
        else {
          cVar10 = *pcRam000000011ce74320;
          if (iVar12 == -0xc) {
            iStack_38 = 3;
            if ((cVar10 == '\0') || ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0)) goto code_r0x00011ce73490;
            func_0x00011d130240(xRam000000011ce74408,xRam000000011ce743e0,0xbd0,0xfffffff4);
            cVar10 = *pcVar6;
          }
          else {
            piVar5[5] = 0;
          }
        }
      }
      goto code_r0x00011ce73450;
    }
    if (*(char *)(param_1 + 0x139c) == '\x01') {
      iVar12 = func_0x00011ce6e0b0(&iStack_4f0,*(xunknown8 *)(iRam000000011ce74300 + 0x348));
      pcVar6 = pcRam000000011ce74320;
      if (iVar12 == 0) {
        uVar16 = 0;
        if (uStack_3c != 0) {
          uVar16 = (uStack_3c + 0xffff) / (uint4)uStack_3c;
        }
        piVar5[5] = uVar16;
        cVar10 = *pcRam000000011ce74320;
      }
      else {
        if (*pcRam000000011ce74320 == '\0') goto code_r0x00011ce73d28;
        if ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) == 0) goto code_r0x00011ce7394c;
        func_0x00011d130240(xRam000000011ce74408,xRam000000011ce743e0,0xbaf,iVar12);
        cVar10 = *pcVar6;
      }
code_r0x00011ce73c30:
      iStack_38 = 3;
      goto code_r0x00011ce73450;
    }
    if (*pcRam000000011ce74320 == '\0') {
code_r0x00011ce73d28:
      iStack_38 = 3;
      goto code_r0x00011ce73490;
    }
    if ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0) {
      func_0x00011d130240(xRam000000011ce74410,xRam000000011ce743e0,0xbb4);
      cVar10 = *pcVar6;
      goto code_r0x00011ce73c30;
    }
code_r0x00011ce7394c:
    iStack_38 = 3;
  }
  if ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0) {
    func_0x00011d130240(xRam000000011ce74420,xRam000000011ce743e0,0xbdd,iStack_38,xStack_5b0,xStack_5ae,
                        piRam000000011ce74308[5]);
  }
code_r0x00011ce73490:
  iVar18 = *(int2 *)(iRam000000011ce743d8 + 0x406);
  if ((*(int4 *)(param_1 + 0x2c) == 3) && (iStack_38 == 2)) {
    *(xunknown1 *)(iRam000000011ce74300 + 0x216) = 0;
    piVar5 = piRam000000011ce74308;
    if (iVar18 == 1) {
      uVar1 = *(uint4 *)(param_1 + 0x38);
      uVar16 = 0;
      if (uVar1 != 0) {
        uVar16 = (uVar1 + 0xffff) / uVar1;
      }
      uVar16 = uVar16 + piRam000000011ce74308[6];
      cVar10 = *pcRam000000011ce74320;
      piRam000000011ce74308[6] = uVar16;
      if ((cVar10 != '\0') && ((*(uint2 *)(iRam000000011ce74328 + 2) >> 3 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce74430,xRam000000011ce74428,0xac6,*(xunknown4 *)(param_1 + 0x2c),0);
        uVar16 = piVar5[6];
      }
      if (0x1ffff < uVar16) {
        *(xunknown1 *)(iRam000000011ce74300 + 0x216) = 1;
        func_0x00011d3c1460(0,(uint4)*(uint1 *)(param_1 + 0x139c) << 0x10 | *(int4 *)(param_1 + 0xf6c) << 8,
                            xRam000000011ce74438,0xad1);
      }
    }
  }
  else {
    *(xunknown1 *)(iRam000000011ce74300 + 0x216) = 1;
    if (iVar18 == 1) {
      piRam000000011ce74308[6] = 0;
    }
  }
  iVar13 = iRam000000011ce743f0;
  F_43C7D0(&iStack_4f0,&xStack_5b0,*piRam000000011ce74400 + 0x26e,&xStack_5a4,iRam000000011ce743f0);
  iVar15 = iRam000000011ce74300;
  *(xunknown2 *)(iRam000000011ce74300 + 0x1ea) = (xunknown2)xStack_5a4;
  *(xunknown2 *)(iVar15 + 0x1ec) = xStack_5a4._2_2_;
  *(xunknown2 *)(iVar15 + 0x1e8) = (xunknown2)xStack_59c;
  *(xunknown2 *)(iVar15 + 0x1fc) = (xunknown2)xStack_59c;
  *(xunknown2 *)(iVar15 + 0x1fe) = 0;
  *(xunknown2 *)(iVar15 + 0x200) = 0;
  *(xunknown2 *)(iVar15 + 0x202) = 0x1fff;
  *(xunknown2 *)(iVar15 + 500) = (xunknown2)xStack_598;
  *(xunknown2 *)(iVar15 + 0x1f0) = xStack_598._2_2_;
  *(xunknown2 *)(iVar15 + 0x1f2) = xStack_594;
  *(xunknown2 *)(iVar15 + 0x218) = xStack_590;
  *(xunknown2 *)(iVar15 + 0x21a) = xStack_58e;
  iVar21 = iRam000000011ce74440;
  *(int2 *)(iVar15 + 0x1f8) = (int2)xStack_5a0;
  *(xunknown4 *)(iVar15 + 0x1e4) = xStack_5a0;
  *(xunknown2 *)(iVar15 + 0x1fa) = *(xunknown2 *)(iVar15 + 0x1e6);
  xVar4 = *(xunknown2 *)(iVar13 + 6);
  *(char *)(iVar21 + 0x84e) = (char)xVar4;
  *(char *)(iVar21 + 0x84f) = (char)((uint2)xVar4 >> 8);
  xVar4 = *(xunknown2 *)(iVar13 + 8);
  *(char *)(iVar21 + 0x850) = (char)xVar4;
  *(char *)(iVar21 + 0x851) = (char)((uint2)xVar4 >> 8);
  xVar4 = *(xunknown2 *)(iVar13 + 10);
  *(char *)(iVar21 + 0x856) = (char)xVar4;
  *(char *)(iVar21 + 0x857) = (char)((uint2)xVar4 >> 8);
  iVar12 = *(int4 *)(iVar13 + 0xc);
  if (0x3fffc0 < iVar12) {
    iVar12 = 0x3fffc0;
  }
  iVar12 = iVar12 + 0x20 >> 6;
  *(char *)(iVar21 + 0x8e2) = (char)iVar12;
  *(char *)(iVar21 + 0x8e3) = (char)((uint4)iVar12 >> 8);
  xVar4 = *(xunknown2 *)(iVar13 + 0x10);
  *(char *)(iVar21 + 0x80c) = (char)xVar4;
  *(char *)(iVar21 + 0x80d) = (char)((uint2)xVar4 >> 8);
  xVar4 = *(xunknown2 *)(iVar13 + 0x12);
  *(char *)(iVar21 + 0x80e) = (char)xVar4;
  *(char *)(iVar21 + 0x80f) = (char)((uint2)xVar4 >> 8);
  func_0x00011ce7af30(xRam000000011ce74418);
  func_0x00011ce714b0(xRam000000011ce74448);
  func_0x00011ce77180(xRam000000011ce74450);
  piVar5 = piRam000000011ce74308;
  iVar12 = *(int4 *)(param_1 + 0xfa4);
  *piRam000000011ce74308 = iStack_2c;
  piVar5[3] = iVar12;
  piVar5[1] = iStack_88;
  *(bool *)(piVar5 + 2) = uStack_28 == 0x34 || uStack_28 == 0x49;
  *(uint1 *)((int8)piVar5 + 9) = *(uint1 *)(iVar15 + 0x1b0) & 1;
  *(int2 *)(piVar5 + 4) = iStack_4f0;
  *(int2 *)((int8)piVar5 + 0x12) = iStack_4ee;
  return;
}
