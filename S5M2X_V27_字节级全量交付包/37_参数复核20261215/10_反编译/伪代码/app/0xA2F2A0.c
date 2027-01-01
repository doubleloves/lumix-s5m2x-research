
xunknown8 F_A2F2A0(int2 param_1)

{
  uint4 uVar1;
  uint2 uVar2;
  char cVar3;
  int2 iVar4;
  xunknown4 xVar5;
  int4 iVar6;
  uint4 uVar7;
  code *pcVar8;
  int8 iVar9;
  int8 iVar10;
  uint8 uVar11;
  xunknown4 *pxVar12;
  int8 iVar13;
  uint2 *puVar14;
  int8 iVar15;
  int8 iVar16;
  uint4 uVar17;
  uint4 uVar18;
  int8 iVar19;
  int8 iVar20;
  int8 iVar21;
  xunknown8 *pxVar22;
  xunknown8 *pxVar23;
  char cStack_e5;
  char cStack_e4;
  char cStack_e3;
  uint4 auStack_e0 [4];
  xunknown8 axStack_d0 [2];
  xunknown4 axStack_c0 [12];
  xunknown8 xStack_90;
  xunknown8 xStack_88;
  xunknown8 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown8 axStack_60 [12];
  
  iVar6 = (int4)param_1;
  uVar7 = 1;
  xStack_90 = 0;
  xStack_88 = 0;
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_70 = 0;
  xStack_68 = 0;
  auStack_e0[0] = 0;
  auStack_e0[1] = 1;
  auStack_e0[2] = 0;
  auStack_e0[3] = 0;
  axStack_d0[0] = 0;
  axStack_d0[1] = 0;
  if (iVar6 < 0) {
    if ((((*puRam000000011d465b98 & 1) != 0) && ((*(uint2 *)*pxRam000000011d465ba0 >> 2 & 1) != 0)) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011d465bc0,0xa55,xRam000000011d465bb8,xRam000000011d465bb0,0xa55,xRam000000011d465ba8,iVar6)
      ;
    }
    return 2;
  }
  iVar9 = (int8)iVar6;
  iVar10 = iRam000000011d465bc8 + iVar9 * 0x2d0;
  iVar13 = *(int8 *)(iVar10 + 0x28);
  uVar1 = *(uint4 *)(iVar10 + 8);
  func_0x00011d462a90(iVar6,&cStack_e5);
  uVar17 = (uint4)(cStack_e4 != -1);
  if (cStack_e3 == -1) {
    if (cStack_e4 == -1) {
      iVar6 = func_0x00011ca3667c(*(xunknown4 *)(iRam000000011d465c18 + (int8)cStack_e5 * 4),0);
      if (iVar6 != 0) goto code_r0x00011d465894;
      uVar7 = *puRam000000011d465b98;
      goto code_r0x00011d4658e8;
    }
  }
  else {
    uVar18 = (uint4)(cStack_e4 != -1);
    uVar17 = uVar18 + 1;
    auStack_e0[(int4)uVar18] = uVar7;
  }
  pxVar12 = axStack_c0;
  pxVar23 = &xStack_90;
  pxVar22 = axStack_60;
  iVar10 = 0;
  iVar20 = iVar9 * 0x2d0;
  iVar21 = ((uint8)uVar1 & 0xff) * 3;
  iVar19 = iVar9 * 0x2d;
  do {
    func_0x00011ca3625c(pxVar12,0,0x18);
    iVar15 = iRam000000011d465bc8 + iVar20;
    uVar1 = auStack_e0[iVar10];
    uVar7 = *(uint4 *)(iVar15 + 0x128);
    iVar16 = iRam000000011d465bc8;
    xVar5 = func_0x00011d462a00(uVar7,uVar1);
    *pxVar12 = xVar5;
    puVar14 = *(uint2 **)(iVar16 + (int8)*(int2 *)(iVar15 + 0x52) * 0x2d0 + 0x28);
    pxVar12[1] = (uint4)*puVar14;
    pxVar12[2] = (uint4)puVar14[1];
    if ((uVar1 == 1) && ((uVar7 & 0xf0) == 0x10)) {
      pxVar12[2] = (uint4)(puVar14[1] >> 1);
    }
    pxVar12[3] = (uint4)puVar14[2];
    iVar15 = iVar21 + (uint8)uVar1;
    *(xunknown8 *)(pxVar12 + 4) = *(xunknown8 *)(iRam000000011d465bd0 + iVar15 * 8);
    axStack_d0[iVar10] = *(xunknown8 *)(iRam000000011d465bd8 + iVar15 * 8);
    func_0x00011ca3625c(pxVar23,0,0x18);
    *(xunknown4 *)pxVar23 = *pxVar12;
    uVar11 = (uint8)*(uint1 *)(iRam000000011d465bc8 + iVar20 + 0x139);
    uVar2 = *(uint2 *)(iRam000000011d465bc8 + (iVar19 + uVar11) * 0x10 + 0xe8);
    *(uint4 *)((int8)pxVar23 + 4) = (uint4)uVar2;
    if (((*(uint4 *)(iRam000000011d465bc8 + iVar20 + 0x128) & 0xff000) == 0x12000) &&
       (uVar7 = uVar2 & 0x1f, uVar7 == 0xc || uVar7 == 0x16)) {
      *(uint4 *)((int8)pxVar23 + 4) = uVar2 + 2;
    }
    uVar2 = *(uint2 *)(iRam000000011d465bc8 + (iVar19 + uVar11) * 0x10 + 0xea);
    *(uint4 *)(pxVar23 + 1) = (uint4)uVar2;
    if ((uVar1 == 1) && ((*(uint4 *)(iRam000000011d465bc8 + iVar20 + 300) & 0xf0) == 0x10)) {
      *(uint4 *)(pxVar23 + 1) = (uint4)(uVar2 >> 1);
    }
    pxVar23[2] = 0;
    iVar4 = *(int2 *)(iRam000000011d465bc8 + iVar20 + 0x5a);
    if ((iVar4 == -1) || (iVar15 = (int8)iVar4 * 0x2d0, *(int4 *)(iRam000000011d465bc8 + iVar15) != 1)) {
      *(uint4 *)((int8)pxVar23 + 0xc) =
           *(int4 *)(iRam000000011d465bc8 + (iVar19 + uVar11) * 0x10 + 0xe4) + 0xfU & 0xfffffff0;
    }
    else {
      *(uint4 *)((int8)pxVar23 + 0xc) = (uint4)*(uint2 *)(*(int8 *)(iRam000000011d465bc8 + iVar15 + 0x28) + 4);
      pxVar23[2] = *(xunknown8 *)(iRam000000011d465c30 + (iVar21 + (uint8)uVar1) * 8);
    }
    iVar10 = iVar10 + 1;
    pxVar12 = pxVar12 + 6;
    *pxVar22 = pxVar23;
    pxVar22[1] = 0;
    pxVar22[2] = 0;
    pxVar22[3] = 0;
    pxVar22[4] = 0;
    pxVar22[5] = 0;
    pxVar23 = pxVar23 + 3;
    pxVar22 = pxVar22 + 6;
  } while (((uint4)iVar10 & 0xff) < uVar17);
  uVar7 = *(uint2 *)(iVar13 + 0x68) & 0xfff;
  iVar6 = *(int4 *)(iRam000000011d465bc8 + iVar9 * 0x2d0);
  iVar10 = 0;
  do {
    auStack_e0[iVar10 + 2] = uVar7;
    if (((iVar6 - 0xbU < 2) && (auStack_e0[iVar10] == 1)) &&
       (uVar1 = *(uint4 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 0x128) & 0xf0, uVar1 != 0x30)) {
      uVar18 = uVar7 | 0x30000;
      if (uVar1 != 0x10) {
        uVar18 = uVar7 | 0x10000;
      }
      auStack_e0[iVar10 + 2] = uVar18;
    }
    iVar10 = iVar10 + 1;
  } while (((uint4)iVar10 & 0xff) < uVar17);
  iVar6 = func_0x00011ca3667c(*(xunknown4 *)(iRam000000011d465c18 + (int8)cStack_e5 * 4),0);
  if (iVar6 != 0) {
code_r0x00011d465894:
    if (iVar6 == -0x32) {
      return 0;
    }
    if ((((*puRam000000011d465b98 & 1) != 0) && ((*(uint2 *)*pxRam000000011d465ba0 >> 2 & 1) != 0)) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011d465be0,0xade,xRam000000011d465bb8,xRam000000011d465bb0,0xade,xRam000000011d465ba8,
                (int8)*(int2 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 4),iVar6);
    }
    return 1;
  }
  iVar21 = 0;
  iVar10 = 0;
  uVar7 = *puRam000000011d465b98;
  do {
    if (auStack_e0[iVar10] == 0) {
      if ((((uVar7 & 8) != 0) && ((*(uint2 *)*pxRam000000011d465ba0 >> 3 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d465be8,xRam000000011d465bb0,0xae7,xRam000000011d465ba8,
                  (int8)*(int2 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 4),(int8)cStack_e4);
      }
      cVar3 = cStack_e4;
    }
    else {
      if ((((uVar7 & 8) != 0) && ((*(uint2 *)*pxRam000000011d465ba0 >> 3 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d465be8,xRam000000011d465bb0,0xaeb,xRam000000011d465ba8,
                  (int8)*(int2 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 4),(int8)cStack_e3);
      }
      cVar3 = cStack_e3;
    }
    iVar6 = func_0x00011ca39c10(*(xunknown8 *)(iRam000000011d465bf0 + (int8)cVar3 * 8),auStack_e0[iVar10 + 2],
                                (int8)axStack_c0 + iVar21,*(xunknown4 *)(iVar13 + 0x90),axStack_d0[iVar10],
                                (int8)axStack_60 + iVar21 * 2);
    uVar7 = *puRam000000011d465b98;
    if ((uVar7 >> 3 & 1) != 0) {
      if ((*(uint2 *)*pxRam000000011d465ba0 >> 3 & 1) != 0) {
        pcVar8 = (code *)func_0x00011ca368dc();
        if (pcVar8 != (code *)0x0) {
          (*pcVar8)(xRam000000011d465bf8,xRam000000011d465bb0,0xaef,xRam000000011d465ba8,auStack_e0[iVar10 + 2],
                    *(xunknown4 *)(iVar13 + 0x90));
        }
        uVar7 = *puRam000000011d465b98;
        if ((uVar7 >> 3 & 1) == 0) goto code_r0x00011d46566c;
        if ((*(uint2 *)*pxRam000000011d465ba0 >> 3 & 1) != 0) {
          pcVar8 = (code *)func_0x00011ca368dc();
          if (pcVar8 != (code *)0x0) {
            (*pcVar8)(xRam000000011d465c00,xRam000000011d465bb0,0xaf0,xRam000000011d465ba8,
                      *(xunknown4 *)((int8)axStack_c0 + iVar21),*(xunknown4 *)((int8)axStack_c0 + iVar21 + 4),
                      *(xunknown4 *)((int8)axStack_c0 + iVar21 + 8),*(xunknown4 *)((int8)axStack_c0 + iVar21 + 0xc));
          }
          uVar7 = *puRam000000011d465b98;
          if ((uVar7 & 8) == 0) goto code_r0x00011d46566c;
          if (((*(uint2 *)*pxRam000000011d465ba0 >> 3 & 1) != 0) &&
             (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
            pxVar12 = *(xunknown4 **)((int8)axStack_60 + iVar21 * 2);
            (*pcVar8)(xRam000000011d465c08,xRam000000011d465bb0,0xaf1,xRam000000011d465ba8,*pxVar12,pxVar12[1],
                      pxVar12[2],pxVar12[3]);
          }
        }
      }
      uVar7 = *puRam000000011d465b98;
    }
code_r0x00011d46566c:
    if (iVar6 != 1) {
      if ((((uVar7 & 1) != 0) && ((*(uint2 *)*pxRam000000011d465ba0 >> 2 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d465c10,0xaf4,xRam000000011d465bb8,xRam000000011d465bb0,0xaf4,xRam000000011d465ba8,
                  (int8)*(int2 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 4),iVar6,(int4)iVar10);
      }
      iVar6 = func_0x00011ca372f4(*(xunknown4 *)(iRam000000011d465c18 + (int8)cStack_e5 * 4));
      if (iVar6 == 0) {
        return 1;
      }
      if ((*puRam000000011d465b98 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d465ba0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar8 = (code *)func_0x00011ca368dc();
      if (pcVar8 == (code *)0x0) {
        return 1;
      }
      (*pcVar8)(xRam000000011d465c20,0xaf9,xRam000000011d465bb8,xRam000000011d465bb0,0xaf9,xRam000000011d465ba8,
                (int8)*(int2 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 4),iVar6);
      return 1;
    }
    iVar10 = iVar10 + 1;
    iVar21 = iVar21 + 0x18;
  } while (((uint4)iVar10 & 0xff) < uVar17);
code_r0x00011d4658e8:
  if ((((uVar7 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d465ba0 >> 3 & 1) != 0)) &&
     (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
    (*pcVar8)(xRam000000011d465c28,xRam000000011d465bb0,0xb01,xRam000000011d465ba8,
              (int8)*(int2 *)(iRam000000011d465bc8 + iVar9 * 0x2d0 + 4));
  }
  return 0;
}
