
void F_651C40(xunknown8 *param_1,int8 param_2)

{
  uint2 *puVar1;
  int2 iVar2;
  xunknown2 xVar3;
  xunknown2 xVar4;
  xunknown2 xVar5;
  xunknown2 xVar6;
  uint2 uVar7;
  uint2 uVar8;
  xunknown2 *pxVar9;
  int8 iVar10;
  int8 iVar11;
  uint2 *puVar12;
  char cVar13;
  uint1 uVar14;
  int4 iVar15;
  uint2 *puVar16;
  uint2 *puVar17;
  uint2 uVar18;
  xunknown4 xVar19;
  uint4 uVar20;
  xunknown8 xVar21;
  bool bVar22;
  xunknown8 xStack_18;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  
  cVar13 = func_0x00011d39ad20();
  if (cVar13 == '\0') {
    iVar2 = *(int2 *)((int8)param_1 + 0x12);
    if (iVar2 != 2) {
      if ((iVar2 == 3) || (iVar2 == 1)) {
        *pcRam000000011d088878 = '\x01';
        *pxRam000000011d088880 = 1;
        if (*(int2 *)(param_1 + 1) == 0) {
code_r0x00011d088148:
          *pcRam000000011d088888 = '\0';
          return;
        }
        if (*(int2 *)(param_1 + 1) == 2) {
          func_0x00011d3c1440(0,xRam000000011d088890,0x79d);
          goto code_r0x00011d088148;
        }
        *pcRam000000011d088888 = '\x01';
        if ((uint2)(*(int2 *)((int8)param_1 + 0x14) - 5U) < 2) {
          func_0x00011d087a50(3,param_1);
        }
        else {
          func_0x00011d087a50(8,param_1);
        }
        goto code_r0x00011d087e48;
      }
      *pcRam000000011d088888 = '\0';
      iVar2 = *(int2 *)(param_1 + 1);
      if (iVar2 == 2) goto code_r0x00011d087c98;
      goto code_r0x00011d087e60;
    }
    func_0x00011d087a50(4,param_1);
    pxVar9 = pxRam000000011d088898;
    uVar18 = *(uint2 *)(param_1 + 1);
    if ((uVar18 & 0xfffd) == 1) {
      xVar3 = *(xunknown2 *)param_1;
      *pxRam000000011d088898 = xVar3;
      xVar4 = *(xunknown2 *)((int8)param_1 + 2);
      pxVar9[1] = xVar4;
      pxVar9 = pxRam000000011d0888a0;
      *pxRam000000011d0888a0 = xVar3;
      pxVar9[1] = xVar4;
      func_0x00011d087a50(5,param_1);
      uVar18 = *(uint2 *)(param_1 + 1);
    }
    *pcRam000000011d088888 = '\0';
    if (uVar18 != 2) {
      return;
    }
  }
  else {
code_r0x00011d087e48:
    iVar2 = *(int2 *)(param_1 + 1);
    if (iVar2 != 2) {
      if (*pcRam000000011d088888 != '\0') {
        cVar13 = func_0x00011cf754b0();
        if (cVar13 != '\0') {
          return;
        }
        cVar13 = func_0x00011d02c340();
        if (((cVar13 == '\0') && (cVar13 = func_0x00011cf7dc50(), cVar13 == '\0')) ||
           (cVar13 = func_0x00011d08b060(), cVar13 != '\0')) {
          func_0x00011d0a0700();
          return;
        }
        return;
      }
code_r0x00011d087e60:
      if (iVar2 == 1) {
        *pxRam000000011d088880 = 1;
        cVar13 = func_0x00011d0879f0(0x10);
        if (cVar13 != '\0') goto code_r0x00011d087e80;
        *pcRam000000011d088878 = '\x01';
        iVar15 = func_0x00011d200520(2);
        if (iVar15 != 0) goto code_r0x00011d087e80;
        xVar3 = *(xunknown2 *)param_1;
        xVar4 = *(xunknown2 *)((int8)param_1 + 2);
        xStack_18 = *param_1;
        *puRam000000011d0888a8 = 0;
        *puRam000000011d0888b0 = 0;
        *(xunknown2 *)(iRam000000011d0888b8 + 0x2a) = *(xunknown2 *)((int8)param_1 + 0x14);
        pxVar9 = pxRam000000011d088898;
        xVar5 = *(xunknown2 *)param_1;
        *pxRam000000011d088898 = xVar5;
        xVar6 = *(xunknown2 *)((int8)param_1 + 2);
        pxVar9[1] = xVar6;
        pxVar9 = pxRam000000011d0888a0;
        *pxRam000000011d0888a0 = xVar5;
        pxVar9[1] = xVar6;
        iVar10 = iRam000000011d0888c0;
        xStack_c = 0;
        xStack_8 = 0;
        if (*(int2 *)(iRam000000011d0888c0 + 0x4d78) == 0xe) {
          *(xunknown2 *)(iRam000000011d0888c0 + 0x4d98) = xVar3;
          *(xunknown2 *)(iVar10 + 0x4d9a) = xVar4;
          goto code_r0x00011d087fe8;
        }
        cVar13 = func_0x00011ef3d650(&xStack_18,&xStack_c);
        if (cVar13 == '\x03') goto code_r0x00011d087e80;
        if (xStack_c._2_2_ == 0x113b) {
          cVar13 = '\0';
        }
        uVar20 = xStack_c & 0xffff;
        uVar14 = func_0x00011d012dd0();
        iVar11 = iRam000000011d0888c0;
        if ((uVar20 != 1 & (uVar14 ^ 1)) != 0) goto code_r0x00011d087e80;
        if (((uint4)*(uint2 *)(iVar10 + 0x4d78) == (xStack_c & 0xffff)) ||
           ((uint4)*(uint2 *)(iVar10 + 0x4dc8) == (xStack_c & 0xffff))) {
          *(xunknown2 *)(iRam000000011d0888c0 + 0x4d98) = (xunknown2)xStack_18;
          *(xunknown2 *)(iVar11 + 0x4d9a) = xStack_18._2_2_;
          if (cVar13 != '\x01') goto code_r0x00011d087fe8;
        }
        else {
          *(xunknown2 *)(iVar10 + 0x4d98) = (xunknown2)xStack_18;
          *(xunknown2 *)(iVar10 + 0x4d9a) = xStack_18._2_2_;
code_r0x00011d087fe8:
          xStack_c._2_2_ = 0;
          xStack_c = 0;
        }
        func_0x00011d08b160(xStack_c._2_2_,xStack_8);
        *puRam000000011d0888a8 = (uint2)xStack_c;
        *puRam000000011d0888b0 = xStack_c._2_2_;
        *(xunknown1 *)(iRam000000011d0888b8 + 0x28) = 0;
        puVar1 = puRam000000011d0888c8;
        *puRam000000011d0888c8 = (uint2)xStack_c;
        puVar1[1] = xStack_c._2_2_;
        puVar17 = puRam000000011d0888d8;
        puVar1 = puRam000000011d0888d0 + 0x2d;
        puVar16 = puRam000000011d0888d0;
        do {
          uVar18 = *puVar16;
          *puVar17 = uVar18;
          puVar17[1] = puVar16[1];
          puVar17[2] = puVar16[2];
          puVar17[3] = puVar16[3];
          puVar17[4] = puVar16[4];
          puVar12 = puRam000000011d0888d8;
          if (((uint2)xStack_c == uVar18) && (puVar17[1] == xStack_c._2_2_)) goto code_r0x00011d088088;
          puVar16 = puVar16 + 5;
        } while (puVar1 != puVar16);
        *puRam000000011d0888d8 = 0;
        puVar12[1] = 0;
        puVar12[2] = 0x1e;
        puVar12[3] = 0x14;
        puVar12[4] = 1;
code_r0x00011d088088:
        uVar18 = puRam000000011d0888d8[4];
        *piRam000000011d0888e0 = param_2;
        puRam000000011d0888c8[5] = uVar18;
        func_0x00011d087bf0(&xStack_18,&xStack_c);
        cVar13 = func_0x00011cf754b0();
        if (((cVar13 == '\0') &&
            (((cVar13 = func_0x00011d02c340(), cVar13 == '\0' && (cVar13 = func_0x00011cf7dc50(), cVar13 == '\0')) ||
             (cVar13 = func_0x00011d08b060(), cVar13 != '\0')))) || (xStack_c._2_2_ != 0x1001)) {
          func_0x00011d0a0700();
        }
        iVar10 = iRam000000011d0888b8;
        *(uint2 *)(iRam000000011d0888b8 + 0x20) = xStack_c._2_2_;
        *(xunknown4 *)(iVar10 + 0x24) = xStack_8;
        pxVar9 = pxRam000000011d088898;
        *(xunknown2 *)(iVar10 + 0x18) = *pxRam000000011d088898;
        *(xunknown2 *)(iVar10 + 0x1a) = pxVar9[1];
        pxVar9 = pxRam000000011d0888a0;
        *(xunknown2 *)(iVar10 + 0x1c) = *pxRam000000011d0888a0;
        *(xunknown2 *)(iVar10 + 0x1e) = pxVar9[1];
        cVar13 = func_0x00011d39ad20();
        if (cVar13 == '\0') {
          cVar13 = func_0x00011cfcce50();
          if ((cVar13 == '\0') || (iVar15 = func_0x00011d030890(), iVar15 != 1)) {
            func_0x00011ccd6b70(0,iRam000000011d0888b8);
            cVar13 = func_0x00011cf97b70();
            if (cVar13 == '\0') {
              func_0x00011cf9e140(1);
            }
          }
          else {
            cVar13 = func_0x00011d093320(iVar10);
            if (cVar13 == '\0') {
              *pcRam000000011d088878 = '\0';
            }
          }
        }
        else {
          func_0x00011d3a20c0(iVar10);
        }
        goto code_r0x00011d087e80;
      }
      if (((iVar2 != 3) || (*pcRam000000011d088878 == '\0')) ||
         ((cVar13 = func_0x00011d0879f0(0x10), cVar13 != '\0' || (iVar15 = func_0x00011d200520(2), iVar15 != 0))))
      goto code_r0x00011d087e80;
      xStack_c = 0;
      xStack_8 = 0;
      xVar3 = *(xunknown2 *)param_1;
      xVar4 = *(xunknown2 *)((int8)param_1 + 2);
      xStack_18 = *param_1;
      *(xunknown2 *)(iRam000000011d0888b8 + 0x2a) = *(xunknown2 *)((int8)param_1 + 0x14);
      iVar10 = iRam000000011d0888c0;
      if (*(int2 *)(iRam000000011d0888c0 + 0x4d78) == 0xe) {
        *(xunknown2 *)(iRam000000011d0888c0 + 0x4d98) = xVar3;
        *(xunknown2 *)(iVar10 + 0x4d9a) = xVar4;
        goto code_r0x00011d088274;
      }
      cVar13 = func_0x00011ef3d650(&xStack_18,&xStack_c);
      if (cVar13 == '\x03') goto code_r0x00011d087e80;
      if (xStack_c._2_2_ == 0x113b) {
        cVar13 = '\0';
      }
      iVar2 = (uint2)xStack_c;
      uVar14 = func_0x00011d012dd0();
      iVar11 = iRam000000011d0888c0;
      if ((iVar2 != 1 & (uVar14 ^ 1)) != 0) goto code_r0x00011d087e80;
      if ((*(uint2 *)(iVar10 + 0x4d78) == (uint2)xStack_c) || (*(uint2 *)(iVar10 + 0x4dc8) == (uint2)xStack_c)) {
        *(xunknown2 *)(iRam000000011d0888c0 + 0x4d98) = (xunknown2)xStack_18;
        *(xunknown2 *)(iVar11 + 0x4d9a) = xStack_18._2_2_;
        iVar10 = iRam000000011d0888b8;
        uVar18 = *(uint2 *)(iRam000000011d0888b8 + 0x20);
        if (cVar13 != '\x01') goto code_r0x00011d088274;
        if ((1 < xStack_c._2_2_ - 0x1011) || (uVar18 != 0)) goto code_r0x00011d088284;
        *puRam000000011d0888a8 = (uint2)xStack_c;
        *puRam000000011d0888b0 = xStack_c._2_2_;
        *(uint2 *)(iVar10 + 0x20) = xStack_c._2_2_;
        *(xunknown4 *)(iVar10 + 0x24) = xStack_8;
        xVar19 = xStack_8;
        uVar18 = xStack_c._2_2_;
      }
      else {
        *(xunknown2 *)(iVar10 + 0x4d98) = (xunknown2)xStack_18;
        *(xunknown2 *)(iVar10 + 0x4d9a) = xStack_18._2_2_;
code_r0x00011d088274:
        uVar18 = *(uint2 *)(iRam000000011d0888b8 + 0x20);
        xStack_c._2_2_ = 0;
        xStack_c = 0;
code_r0x00011d088284:
        if (uVar18 == xStack_c._2_2_) {
          xVar19 = xStack_8;
          uVar18 = xStack_c._2_2_;
        }
        else {
          xVar19 = 0;
          uVar18 = 0;
        }
      }
      func_0x00011d08b160(uVar18,xVar19);
      puVar1 = puRam000000011d0888c8;
      puRam000000011d0888c8[2] = (uint2)xStack_c;
      puVar1[3] = xStack_c._2_2_;
      puVar16 = puRam000000011d0888d8;
      uVar18 = *puVar1;
      bVar22 = false;
      if (uVar18 != 0 && (uint2)xStack_c != 0) {
        uVar7 = puVar1[1];
        bVar22 = xStack_c._2_2_ == 0 || uVar7 == 0;
        if (xStack_c._2_2_ == 0 || uVar7 == 0) {
          bVar22 = false;
        }
        else if (xStack_c._2_2_ == uVar7 && (xStack_c & 0xffff) == (uint4)uVar18) {
          if (puVar1[5] == 1) {
            uVar18 = puRam000000011d0888d8[2];
          }
          else {
            if (puVar1[5] != 2) {
              puVar1[4] = 0;
              goto code_r0x00011d0882c8;
            }
            uVar18 = puRam000000011d0888d8[3];
          }
          if ((uint8)uVar18 <= (uint8)(param_2 - *piRam000000011d0888e0)) {
            *piRam000000011d0888e0 = param_2;
            puRam000000011d0888c8[5] = 2;
            bVar22 = true;
          }
        }
        else {
          puVar1 = puRam000000011d0888d0 + 0x2d;
          puVar17 = puRam000000011d0888d0;
          do {
            uVar8 = *puVar17;
            *puVar16 = uVar8;
            puVar16[1] = puVar17[1];
            puVar16[2] = puVar17[2];
            puVar16[3] = puVar17[3];
            puVar16[4] = puVar17[4];
            puVar12 = puRam000000011d0888d8;
            if ((uVar18 == uVar8) && (puVar16[1] == uVar7)) goto code_r0x00011d088798;
            puVar17 = puVar17 + 5;
          } while (puVar17 != puVar1);
          xVar21 = *(xunknown8 *)(puRam000000011d0888d0 + 0x28);
          puRam000000011d0888d8[4] = puRam000000011d0888d0[0x2c];
          *(xunknown8 *)puVar12 = xVar21;
code_r0x00011d088798:
          uVar18 = puRam000000011d0888d8[4];
          bVar22 = false;
          *piRam000000011d0888e0 = param_2;
          puRam000000011d0888c8[5] = uVar18;
        }
      }
code_r0x00011d0882c8:
      puVar1 = puRam000000011d0888c8;
      *puRam000000011d0888c8 = (uint2)xStack_c;
      puVar1[1] = xStack_c._2_2_;
      iVar10 = iRam000000011d0888b8;
      *(bool *)(iRam000000011d0888b8 + 0x28) = bVar22;
      func_0x00011d087bf0(&xStack_18,&xStack_c);
      pxVar9 = pxRam000000011d088898;
      *(xunknown2 *)(iVar10 + 0x18) = *pxRam000000011d088898;
      *(xunknown2 *)(iVar10 + 0x1a) = pxVar9[1];
      pxVar9 = pxRam000000011d0888a0;
      *(xunknown2 *)(iVar10 + 0x1c) = *pxRam000000011d0888a0;
      *(xunknown2 *)(iVar10 + 0x1e) = pxVar9[1];
      cVar13 = func_0x00011d39ad20();
      if (cVar13 == '\0') {
        cVar13 = func_0x00011cfcce50();
        if ((cVar13 == '\0') || (iVar15 = func_0x00011d030890(), iVar15 != 1)) {
          func_0x00011ccd6b70(1,iRam000000011d0888b8);
          cVar13 = func_0x00011cf97b70();
          if (cVar13 == '\0') {
            func_0x00011cf9e140(1);
          }
        }
        else {
          func_0x00011d08fda0(iVar10);
        }
      }
      pxVar9 = pxRam000000011d0888a0;
      *pxRam000000011d0888a0 = *(xunknown2 *)param_1;
      pxVar9[1] = *(xunknown2 *)((int8)param_1 + 2);
code_r0x00011d087e80:
      func_0x00011cf9f9b0();
      func_0x00011cfa34d0();
      return;
    }
  }
code_r0x00011d087c98:
  *pcRam000000011d088888 = '\0';
  *pxRam000000011d088880 = 0;
  iVar15 = func_0x00011d200520(2);
  if (iVar15 != 0) goto code_r0x00011d087dcc;
  xStack_c = 0;
  xStack_8 = 0;
  xVar3 = *(xunknown2 *)param_1;
  xVar4 = *(xunknown2 *)((int8)param_1 + 2);
  xStack_18 = *param_1;
  *(xunknown2 *)(iRam000000011d0888b8 + 0x2a) = *(xunknown2 *)((int8)param_1 + 0x14);
  iVar10 = iRam000000011d0888c0;
  if (*(int2 *)(iRam000000011d0888c0 + 0x4d78) == 0xe) {
    *(xunknown2 *)(iRam000000011d0888c0 + 0x4d98) = xVar3;
    *(xunknown2 *)(iVar10 + 0x4d9a) = xVar4;
code_r0x00011d087d54:
    xStack_c = 0;
  }
  else {
    cVar13 = func_0x00011ef3d650(&xStack_18,&xStack_c);
    iVar2 = (uint2)xStack_c;
    if ((*(int2 *)(iVar10 + 0x4d78) != (uint2)xStack_c) && (*(int2 *)(iVar10 + 0x4dc8) != (uint2)xStack_c)) {
      *(xunknown2 *)(iVar10 + 0x4d98) = (xunknown2)xStack_18;
      *(xunknown2 *)(iVar10 + 0x4d9a) = xStack_18._2_2_;
      goto code_r0x00011d087d54;
    }
    uVar14 = func_0x00011d012dd0();
    iVar10 = iRam000000011d0888c0;
    *(xunknown2 *)(iRam000000011d0888c0 + 0x4d98) = (xunknown2)xStack_18;
    *(xunknown2 *)(iVar10 + 0x4d9a) = xStack_18._2_2_;
    if (((iVar2 != 1 & (uVar14 ^ 1)) != 0) || (cVar13 != '\x01')) goto code_r0x00011d087d54;
  }
  func_0x00011d08b160(0,0);
  iVar10 = iRam000000011d0888b8;
  *(xunknown1 *)(iRam000000011d0888b8 + 0x28) = 0;
  func_0x00011d087bf0(&xStack_18,&xStack_c);
  pxVar9 = pxRam000000011d088898;
  *(xunknown2 *)(iVar10 + 0x18) = *pxRam000000011d088898;
  *(xunknown2 *)(iVar10 + 0x1a) = pxVar9[1];
  pxVar9 = pxRam000000011d0888a0;
  *(xunknown2 *)(iVar10 + 0x1c) = *pxRam000000011d0888a0;
  *(xunknown2 *)(iVar10 + 0x1e) = pxVar9[1];
  if ((((*pcRam000000011d088878 != '\0') && (cVar13 = func_0x00011d0879f0(0x10), cVar13 == '\0')) &&
      ((uint2)xStack_c == *puRam000000011d0888a8)) &&
     ((xStack_c._2_2_ == *puRam000000011d0888b0 && (cVar13 = func_0x00011d39ad20(), cVar13 == '\0')))) {
    cVar13 = func_0x00011cfcce50();
    if ((cVar13 == '\0') || (iVar15 = func_0x00011d030890(), iVar15 != 1)) {
      func_0x00011ccd6b70(7,iRam000000011d0888b8);
    }
    else {
      func_0x00011d093930(iVar10);
    }
  }
  cVar13 = func_0x00011d39ad20();
  if (cVar13 == '\0') {
    cVar13 = func_0x00011cfcce50();
    if ((cVar13 == '\0') || (iVar15 = func_0x00011d030890(), iVar15 != 1)) {
      func_0x00011ccd6b70(2,iRam000000011d0888b8);
      cVar13 = func_0x00011cf97b70();
      if (cVar13 == '\0') {
        func_0x00011cf9e140(1);
      }
    }
    else {
      func_0x00011d08f300(iRam000000011d0888b8);
    }
  }
code_r0x00011d087dcc:
  *pcRam000000011d088878 = '\0';
  func_0x00011cf9f9b0();
  func_0x00011cfa34d0();
  return;
}
