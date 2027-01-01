
xunknown8 F_CFA320(int8 param_1)

{
  xunknown8 *pxVar1;
  xunknown4 xVar2;
  char cVar3;
  int4 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  int4 iVar7;
  xunknown8 xVar8;
  code *pcVar9;
  int8 iVar10;
  int8 extraout_x14;
  int8 extraout_x14_00;
  uint8 uVar11;
  uint8 extraout_x15;
  uint8 extraout_x15_00;
  uint8 extraout_x18;
  uint8 extraout_x18_00;
  uint8 uVar12;
  uint4 uVar13;
  xunknown1 xVar14;
  bool bVar15;
  xunknown4 xStack_5c;
  uint4 uStack_58;
  xunknown4 xStack_54;
  xunknown4 axStack_50 [3];
  xunknown8 xStack_44;
  uint2 uStack_3c;
  uint2 uStack_3a;
  xunknown8 xStack_34;
  xunknown4 xStack_2c;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown1 axStack_18 [24];
  
  xStack_5c = 0;
  uStack_58 = 0;
  if (param_1 == 0) {
    return 0xd;
  }
  iVar10 = *(int8 *)(param_1 + 0x318);
  if (*(int4 *)(iVar10 + 0x10) == 1) {
    xStack_28 = *(xunknown8 *)(iVar10 + 0xaf8);
    xStack_20 = *(xunknown8 *)(iVar10 + 0xb00);
    xStack_44 = *(xunknown8 *)(iVar10 + 0xba4);
    func_0x00011d72fca0(*(xunknown4 *)(iVar10 + 0xbd8),&xStack_28,&xStack_44,&uStack_3c);
    iVar7 = (uint4)uStack_3c + (uint4)uStack_3a + *(int4 *)(*(int8 *)(param_1 + 0x318) + 0xb00);
    xStack_54 = 0x4001;
  }
  else {
    if (*(int4 *)(iVar10 + 0x10) == 4) {
      xStack_2c = *(xunknown4 *)(iVar10 + 0x1a8);
      iVar7 = *(int4 *)(iVar10 + 0x1e0);
      xStack_34 = *(xunknown8 *)(iVar10 + 0x1a0);
      xVar8 = func_0x00011d72f590(xStack_34,xStack_2c,*(xunknown4 *)(iVar10 + 0x1f0),&xStack_54);
      iVar4 = (int4)xVar8;
    }
    else {
      iVar7 = *(int4 *)(iVar10 + 0x184);
      xVar8 = func_0x00011d72f3f0(*(xunknown8 *)(iVar10 + 0x28),*(xunknown8 *)(iVar10 + 0x30),
                                  *(xunknown4 *)(iVar10 + 0x198),&xStack_54);
      iVar4 = (int4)xVar8;
    }
    if (iVar4 != 0) {
      return xVar8;
    }
  }
  iVar4 = func_0x00011d40bdc0(xStack_54,axStack_18,1);
  if (iVar4 != 0) {
    return 0xd;
  }
  func_0x00011d72ea90(param_1,&xStack_5c,&uStack_58);
  xVar2 = xStack_5c;
  iVar10 = *(int8 *)(param_1 + 0x318);
  if (*(int4 *)(iVar10 + 0x10) == 1) {
    iVar4 = *(int4 *)(param_1 + 0x10);
    if (*(uint4 *)(iVar10 + 0xb38) == 0) {
      uVar5 = 0;
      uVar13 = 1;
      if (iVar4 == 2) goto code_r0x00011d730518;
      do {
        if (uVar13 == 3) goto code_r0x00011d730508;
        uVar6 = func_0x00011d72e940(uVar13,axStack_18,iVar7,xStack_5c,uStack_58);
        cVar3 = func_0x00011d72efa0(extraout_x14_00 + 0xb48,*(xunknown2 *)(extraout_x14_00 + 0xb5c),uVar6);
        iVar4 = *(int4 *)(param_1 + 0x10);
        uVar5 = uVar13;
        if (cVar3 == '\0') {
          iVar10 = *(int8 *)(param_1 + 0x318);
        }
        else {
          iVar10 = *(int8 *)(param_1 + 0x318);
          if ((iVar4 == 0) && (*(char *)(iVar10 + 0xc74) == '\0')) {
            if (uVar6 < 0x1519) goto code_r0x00011d730604;
          }
          else if (uVar6 < 0x125d) goto code_r0x00011d730604;
        }
        do {
          if (uVar13 == 4) {
            uVar13 = 5;
            goto code_r0x00011d730604;
          }
code_r0x00011d730508:
          uVar13 = uVar13 + 1 & 0xff;
          if (iVar4 != 2) break;
code_r0x00011d730518:
        } while ((uVar13 & 1) != 0);
      } while( true );
    }
    uVar13 = *(uint4 *)(iVar10 + 0xb38) & 0xff;
    uVar5 = uVar13;
code_r0x00011d730604:
    pxVar1 = pxRam000000011d730758;
    if (iVar4 != 2 && uVar5 != 1) {
      uVar13 = 1;
    }
    bVar15 = iVar4 != 2 && uVar5 != 1;
    uVar6 = (uVar5 & 0x7f) << 1;
    if (*(char *)(iVar10 + 0xb46) == '\0') {
      uVar6 = uVar5;
    }
    xVar14 = (xunknown1)uVar6;
    if (4 < uVar6) {
      if ((*(uint2 *)*pxRam000000011d730758 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d730760 >> 1 & 1) != 0) &&
             (iVar7 = func_0x00011da31800(axStack_50), iVar7 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
           (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
          (*pcVar9)(xRam000000011d730770,axStack_50[0],xRam000000011d730768,0x3f8,uVar6);
        }
        *(int2 *)*pxRam000000011d730778 = *(int2 *)*pxRam000000011d730778 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d730788,0x3f8,xRam000000011d730780,uVar6);
      goto code_r0x00011d73040c;
    }
  }
  else {
    uVar13 = 1;
    uVar11 = (uint8)*(uint4 *)(param_1 + 0x10);
    uVar12 = (uint8)uStack_58;
    do {
      if ((int4)uVar11 == 2) {
        if ((uVar13 & 1) == 0) {
          uVar5 = func_0x00011d72e940(uVar13,axStack_18,iVar7,xVar2,uVar12 & 0xffffffff);
          uVar11 = extraout_x15_00;
          uVar12 = extraout_x18_00;
          goto code_r0x00011d73053c;
        }
      }
      else {
        uVar5 = func_0x00011d72e940(uVar13,axStack_18,iVar7,xVar2,uVar12 & 0xffffffff);
        uVar11 = extraout_x15;
        uVar12 = extraout_x18;
        if (((int4)extraout_x15 == 0) && (*(char *)(extraout_x14 + 0xc74) == '\0')) {
          if (uVar5 < 0x1519) break;
        }
        else {
code_r0x00011d73053c:
          if (uVar5 < 0x125d) break;
        }
      }
      uVar13 = uVar13 + 1 & 0xff;
    } while (uVar13 != 5);
    bVar15 = false;
    xVar14 = 0;
  }
  *(xunknown1 *)(param_1 + 0xb) = xVar14;
code_r0x00011d73040c:
  pxVar1 = pxRam000000011d730758;
  if (uVar13 < 5) {
    *(char *)(param_1 + 10) = (char)uVar13;
  }
  else {
    if ((*(uint2 *)*pxRam000000011d730758 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d730760 >> 1 & 1) != 0) && (iVar7 = func_0x00011da31800(axStack_50), iVar7 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0))
               )) {
        (*pcVar9)(xRam000000011d730790,axStack_50[0],xRam000000011d730768,0x3fe,uVar13);
      }
      *(int2 *)*pxRam000000011d730778 = *(int2 *)*pxRam000000011d730778 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d730788,0x3fe,xRam000000011d730798,uVar13);
  }
  *(bool *)(param_1 + 0x9dc) = bVar15;
  *(xunknown1 *)(param_1 + 0xc) = 0;
  return 0;
}
