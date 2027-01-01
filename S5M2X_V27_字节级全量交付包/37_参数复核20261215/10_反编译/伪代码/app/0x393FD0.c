
void F_393FD0(void)

{
  int4 iVar1;
  uint4 uVar2;
  int4 iVar3;
  uint1 uVar4;
  char cVar5;
  uint2 uVar6;
  int4 iVar7;
  xunknown2 xVar8;
  xunknown2 xVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  int4 iVar13;
  int2 iVar14;
  int2 iVar15;
  int8 iVar16;
  uint2 *puVar17;
  uint2 *puVar18;
  uint2 *puVar19;
  uint2 *puVar20;
  int2 *piVar21;
  int2 *piVar22;
  uint2 *puVar23;
  uint4 uVar24;
  int4 iVar25;
  uint4 uVar26;
  uint4 uVar27;
  uint4 uVar28;
  uint4 uVar29;
  uint4 uVar30;
  uint4 uVar31;
  uint4 uVar32;
  uint4 uVar33;
  xunknown8 xStack_20;
  xunknown1 axStack_18 [8];
  xunknown8 xStack_10;
  
  if (*(char *)(iRam000000011cdcaec8 + 0x106) == '\0') {
    return;
  }
  uVar4 = *(uint1 *)(iRam000000011cdcaec8 + 100);
  uVar27 = (uint4)uVar4;
  uVar6 = *(uint2 *)(iRam000000011cdcaec8 + 0x40);
  uVar10 = 0;
  if (uVar6 != 0) {
    uVar10 = ((int4)(uint4)*(uint2 *)(iRam000000011cdcaec8 + 0x30) >> (*(uint4 *)(iRam000000011cdcaec8 + 0x38) & 0x1f)
             & 0xffffU) / (uint4)uVar6;
  }
  uVar11 = 0;
  if (uVar6 != 0) {
    uVar11 = ((int4)(uint4)*(uint2 *)(iRam000000011cdcaec8 + 0x32) >> (*(uint4 *)(iRam000000011cdcaec8 + 0x38) & 0x1f)
             & 0xffffU) / (uint4)uVar6;
  }
  uVar6 = *(uint2 *)(iRam000000011cdcaec8 + 0x42);
  uVar30 = 0;
  if (uVar6 != 0) {
    uVar30 = ((int4)(uint4)*(uint2 *)(iRam000000011cdcaec8 + 0x34) >> (*(uint4 *)(iRam000000011cdcaec8 + 0x3c) & 0x1f)
             & 0xffffU) / (uint4)uVar6;
  }
  uVar12 = 0;
  if (uVar6 != 0) {
    uVar12 = ((int4)(uint4)*(uint2 *)(iRam000000011cdcaec8 + 0x36) >> (*(uint4 *)(iRam000000011cdcaec8 + 0x3c) & 0x1f)
             & 0xffffU) / (uint4)uVar6;
  }
  uVar33 = (int4)(uVar11 + uVar10 + 1) >> 1;
  uVar31 = uVar12 + uVar30 + 1 >> 1 & 0xffff;
  uVar2 = uVar11 - uVar10 & 0xffff;
  uVar32 = uVar12 - uVar30 & 0xffff;
  uVar26 = uVar2;
  if ((char)uVar4 < '\0') {
    uVar26 = ((uVar11 - uVar10 & 0x3fff) << 2) / 3;
    uVar27 = uVar4 & 0x7f;
  }
  if (*pcRam000000011cdcaed0 != -1) {
    *pcRam000000011cdcaed0 = *pcRam000000011cdcaed0 + '\x01';
  }
  uVar24 = *(uint4 *)(iRam000000011cdcaed8 + 0x2e28);
  uVar28 = *(uint4 *)(iRam000000011cdcaed8 + 0x2e74);
  xStack_10 = 0;
  if (uVar28 != 1) {
    if ((uVar28 == 0) || (uVar28 < 5)) {
      if (*pcRam000000011cdcaf18 == '\0') {
        if ((*pcRam000000011cdcaf40 == '\0') || (*puRam000000011cdcaf48 == 0 || uVar2 < *puRam000000011cdcaf48))
        goto code_r0x00011cdca3a4;
        if (*puRam000000011cdcaf50 == 0 || uVar32 < *puRam000000011cdcaf50) {
          iVar25 = 1;
        }
        else if (*puRam000000011cdcaf58 == 0) {
          iVar25 = 1;
        }
        else {
          iVar25 = 3;
          if (*puRam000000011cdcaf60 == 0) {
            iVar25 = 1;
          }
        }
      }
      else {
        *pxRam000000011cdcaf30 = 1;
code_r0x00011cdca3a4:
        iVar25 = 1;
      }
      *pcRam000000011cdcaf20 = '\0';
      *puRam000000011cdcaf28 = 0;
      *puRam000000011cdcaf70 = 0;
      *puRam000000011cdcaf78 = 0;
      *puRam000000011cdcaf80 = 0;
      *puRam000000011cdcaf88 = 0;
      *puRam000000011cdcaf08 = 0;
      uVar26 = (uint4)*puRam000000011cdcaf10;
      goto code_r0x00011cdca424;
    }
    *pcRam000000011cdcaf20 = '\0';
    *puRam000000011cdcaf28 = 0;
    *puRam000000011cdcaf70 = 0;
    *puRam000000011cdcaf78 = 0;
    *puRam000000011cdcaf80 = 0;
    *puRam000000011cdcaf88 = 0;
    *puRam000000011cdcaf08 = 0;
code_r0x00011cdca170:
    uVar26 = uVar2 / 0x28;
    uVar32 = uVar32 / 10;
    *pxRam000000011cdcafa0 = 0;
    *pcRam000000011cdcaed0 = '\0';
    uVar27 = uVar33 & 0xffff;
    goto code_r0x00011cdca19c;
  }
  if (uVar24 == 3) {
    iVar25 = 3;
    if (*pcRam000000011cdcaf18 != '\0') {
      *pxRam000000011cdcaf30 = 1;
      iVar25 = 1;
    }
    *pcRam000000011cdcaf20 = '\0';
    *puRam000000011cdcaf28 = 0;
    *puRam000000011cdcaf70 = 0;
    *puRam000000011cdcaf78 = 0;
    *puRam000000011cdcaf80 = 0;
    *puRam000000011cdcaf88 = 0;
    *puRam000000011cdcaf08 = 0;
    uVar26 = (uint4)*puRam000000011cdcaf10;
  }
  else {
    xStack_20 = *(xunknown8 *)(iRam000000011cdcaed8 + 0x2e2c);
    if (uVar24 == 2) {
      xVar8 = 0;
      if (*(uint2 *)(iRam000000011cdcaee0 + 0xb2ea) != 0) {
        xVar8 = (xunknown2)
                (((uint4)*(uint2 *)(iRam000000011cdcaee0 + 0xb2e8) * (uint4)*(uint2 *)(iRam000000011cdcaed8 + 0x2e30))
                / (uint4)*(uint2 *)(iRam000000011cdcaee0 + 0xb2ea));
      }
      xVar9 = 0;
      if (*(uint2 *)(iRam000000011cdcaee0 + 0xb2ee) != 0) {
        xVar9 = (xunknown2)
                (((uint4)*(uint2 *)(iRam000000011cdcaee0 + 0xb2ec) * (uint4)*(uint2 *)(iRam000000011cdcaed8 + 0x2e32))
                / (uint4)*(uint2 *)(iRam000000011cdcaee0 + 0xb2ee));
      }
      xStack_20 = CONCAT26(xVar9,CONCAT24(xVar8,CONCAT22(*(int2 *)(iRam000000011cdcaed8 + 0x2e2e) -
                                                         *(uint2 *)(iRam000000011cdcaed8 + 0x2e32) / 10,
                                                         (xunknown2)xStack_20)));
    }
    func_0x00011cd8ddf0(&xStack_20);
    uVar24 = 0;
    if (uVar27 != 0) {
      uVar24 = (uVar32 * 0x24) / uVar27;
    }
    func_0x00011cdc7770(xStack_20,uVar33 & 0xffff,uVar31,uVar26,uVar24,axStack_18);
    iVar14 = (int2)((uint4)(uint2)xStack_10 + (uint4)xStack_10._2_2_ + 1 >> 1);
    iVar15 = (int2)((uint4)xStack_10._4_2_ + (uint4)xStack_10._6_2_ + 1 >> 1);
    *piRam000000011cdcaee8 = iVar14 - *piRam000000011cdcaef0;
    *piRam000000011cdcaef8 = iVar15 - *piRam000000011cdcaf00;
    if (*puRam000000011cdcaf08 != 0xff) {
      *puRam000000011cdcaf08 = *puRam000000011cdcaf08 + 1;
    }
    uVar4 = *puRam000000011cdcaf10;
    uVar26 = (uint4)uVar4;
    uVar24 = *(uint4 *)(iRam000000011cdcaed8 + 0x2e28);
    if (*pcRam000000011cdcaf18 == '\0') {
      if (uVar4 < 2) {
        if (uVar24 == 2) goto code_r0x00011cdca73c;
      }
      else if (uVar4 == 2) {
        if (uVar24 < 2) goto code_r0x00011cdca73c;
      }
      else if ((uVar4 == 3) && (uVar24 < 3)) {
code_r0x00011cdca73c:
        *pcRam000000011cdcaf20 = '\0';
        *puRam000000011cdcaf28 = 0;
        *puRam000000011cdcaf08 = 0;
        goto code_r0x00011cdca788;
      }
      if (*(char *)(iRam000000011cdcaed8 + 0x2ea4) != *pcRam000000011cdcaf38) {
        *pcRam000000011cdcaf20 = '\0';
        *puRam000000011cdcaf28 = 0;
        *puRam000000011cdcaf08 = 0;
        goto code_r0x00011cdca788;
      }
      if ((((*pcRam000000011cdcaf40 == '\0') || (*puRam000000011cdcaf48 == 0 || uVar2 < *puRam000000011cdcaf48)) ||
          (*puRam000000011cdcaf50 == 0 || uVar32 < *puRam000000011cdcaf50)) ||
         (((*puRam000000011cdcaf58 == 0 || (*puRam000000011cdcaf60 == 0)) ||
          (uVar4 = *puRam000000011cdcaf68, uVar4 == 0)))) {
        *pcRam000000011cdcaf20 = '\0';
        *puRam000000011cdcaf28 = 0;
        goto code_r0x00011cdca788;
      }
      uVar6 = *puRam000000011cdcaf70;
      if ((uint4)(uint2)xStack_10 < (uint4)uVar6) {
        if (((uint4)uVar6 - (uint4)(uint2)xStack_10 & 0xffff) == 1) goto code_r0x00011cdcada8;
code_r0x00011cdcad68:
        *pcRam000000011cdcaf20 = '\0';
        *puRam000000011cdcaf28 = 0;
code_r0x00011cdcad80:
        iVar25 = 4;
      }
      else {
        if (1 < ((uint4)(uint2)xStack_10 - (uint4)uVar6 & 0xffff)) goto code_r0x00011cdcad68;
code_r0x00011cdcada8:
        uVar6 = *puRam000000011cdcaf78;
        if ((uint4)uVar6 <= (uint4)xStack_10._2_2_) {
          if (((uint4)xStack_10._2_2_ - (uint4)uVar6 & 0xffff) < 2) goto code_r0x00011cdcadec;
          goto code_r0x00011cdcad68;
        }
        if (((uint4)uVar6 - (uint4)xStack_10._2_2_ & 0xffff) != 1) goto code_r0x00011cdcad68;
code_r0x00011cdcadec:
        uVar6 = *puRam000000011cdcaf80;
        if ((uint4)uVar6 <= (uint4)xStack_10._4_2_) {
          if (((uint4)xStack_10._4_2_ - (uint4)uVar6 & 0xffff) < 2) goto code_r0x00011cdcae28;
          goto code_r0x00011cdcad68;
        }
        if (((uint4)uVar6 - (uint4)xStack_10._4_2_ & 0xffff) != 1) goto code_r0x00011cdcad68;
code_r0x00011cdcae28:
        uVar6 = *puRam000000011cdcaf88;
        if ((uint4)xStack_10._6_2_ < (uint4)uVar6) {
          if (((uint4)uVar6 - (uint4)xStack_10._6_2_ & 0xffff) == 1) goto code_r0x00011cdcae4c;
          goto code_r0x00011cdcad68;
        }
        if (1 < ((uint4)xStack_10._6_2_ - (uint4)uVar6 & 0xffff)) goto code_r0x00011cdcad68;
code_r0x00011cdcae4c:
        cVar5 = *pcRam000000011cdcaf20;
        if (((cVar5 != -1) && (*pcRam000000011cdcaf20 = cVar5 + '\x01', (uint1)(cVar5 + 1U) < 3)) ||
           ((uVar4 < 0x3c & (*puRam000000011cdcaf28 ^ 1)) == 0)) goto code_r0x00011cdcad80;
        *puRam000000011cdcaf28 = 1;
        iVar25 = 2;
      }
    }
    else {
      *pcRam000000011cdcaf20 = '\0';
      *puRam000000011cdcaf28 = 0;
      *pxRam000000011cdcaf30 = 1;
code_r0x00011cdca788:
      iVar25 = 2;
    }
    *puRam000000011cdcaf70 = (uint2)xStack_10;
    *puRam000000011cdcaf78 = xStack_10._2_2_;
    *puRam000000011cdcaf80 = xStack_10._4_2_;
    *puRam000000011cdcaf88 = xStack_10._6_2_;
    piVar21 = piRam000000011cdcaf90;
    *piRam000000011cdcaef0 = *piRam000000011cdcaf90;
    piVar22 = piRam000000011cdcaf98;
    *piRam000000011cdcaf00 = *piRam000000011cdcaf98;
    *piVar21 = iVar14;
    *piVar22 = iVar15;
  }
code_r0x00011cdca424:
  if (uVar26 != uVar24) {
    *puRam000000011cdcaf08 = 0;
  }
  if (iVar25 == 3) {
    uVar33 = (uint4)*puRam000000011cdcafa8;
    uVar31 = (uint4)*puRam000000011cdcafb0;
    uVar26 = (uint4)*puRam000000011cdcaf58;
    uVar32 = (uint4)*puRam000000011cdcaf60;
    *pxRam000000011cdcafa0 = 0;
    uVar27 = uVar33;
    goto code_r0x00011cdca19c;
  }
  if (iVar25 == 4) {
    uVar33 = (uint4)*puRam000000011cdcafa8;
    uVar31 = (uint4)*puRam000000011cdcafb0;
    iVar25 = (uint4)xStack_10._2_2_ - (uint4)(uint2)xStack_10;
    iVar7 = (uint4)xStack_10._6_2_ - (uint4)xStack_10._4_2_;
    if (uVar24 == 1) {
      if (iVar25 < iVar7) {
        uVar24 = (iVar25 + 2) / 5 & 0xffff;
        uVar26 = uVar24;
      }
      else {
        uVar24 = (iVar7 + 1) / 3 & 0xffff;
        uVar26 = uVar24;
      }
    }
    else {
      uVar24 = (iVar7 + 1) / 3 & 0xffff;
      uVar26 = (iVar25 + 2) / 5 & 0xffff;
    }
    if (uVar2 / 0x11 < uVar26) {
      uVar26 = 0;
      uVar27 = (uVar2 * uVar27) / 0x30;
      if (uVar27 != 0) {
        uVar26 = (uVar32 * 5 * (uVar2 / 0x11)) / uVar27;
      }
      if ((uVar26 / 3 & 0xffff) <= uVar24) {
        uVar24 = uVar26 / 3;
      }
      uVar24 = uVar24 & 0xffff;
      uVar26 = uVar2 / 0x11;
    }
    uVar27 = uVar32 / 7 + (uVar32 - uVar32 / 7 >> 1) >> 2;
    if ((uVar27 & 0xffff) <= uVar24) {
      uVar24 = uVar27;
    }
    uVar32 = uVar24 & 0xffff;
    *pxRam000000011cdcafa0 = 0;
    uVar27 = uVar33;
    goto code_r0x00011cdca19c;
  }
  if (iVar25 != 2) goto code_r0x00011cdca170;
  uVar29 = (uint4)(uint2)xStack_10;
  uVar24 = (uint4)xStack_10._2_2_;
  uVar33 = (int4)((uint4)(uint2)xStack_10 + (uint4)xStack_10._2_2_) >> 1;
  uVar28 = (uint4)xStack_10._4_2_;
  uVar26 = (uint4)xStack_10._6_2_;
  uVar31 = (uint4)xStack_10._4_2_ + (uint4)xStack_10._6_2_ >> 1;
  if (2 < *puRam000000011cdcaf08) {
    uVar26 = func_0x00011cdc7650();
    iVar25 = (int4)((int4)*piRam000000011cdcaee8 * (uVar26 & 0xffff)) / 100;
    if (*piRam000000011cdcaee8 < 0) {
      uVar24 = (uint4)xStack_10._2_2_;
      uVar29 = (uint4)(uint2)xStack_10;
      uVar26 = (uint4)xStack_10._6_2_;
      uVar28 = (uint4)xStack_10._4_2_;
      if ((int4)uVar33 < -(int4)(int2)iVar25) {
        uVar33 = 0;
        goto code_r0x00011cdca480;
      }
    }
    uVar26 = (uint4)xStack_10._6_2_;
    uVar24 = (uint4)xStack_10._2_2_;
    uVar28 = (uint4)xStack_10._4_2_;
    uVar29 = (uint4)(uint2)xStack_10;
    uVar33 = uVar33 + iVar25 & 0xffff;
  }
code_r0x00011cdca480:
  iVar25 = uVar24 - uVar29;
  iVar7 = uVar26 - uVar28;
  if (*(int4 *)(iRam000000011cdcaed8 + 0x2e28) == 1) {
    if (iVar25 < iVar7) {
      uVar24 = (iVar25 + 2) / 5 & 0xffff;
      uVar26 = uVar24;
    }
    else {
      uVar24 = (iVar7 + 1) / 3 & 0xffff;
      uVar26 = uVar24;
    }
  }
  else {
    uVar24 = (iVar7 + 1) / 3 & 0xffff;
    uVar26 = (iVar25 + 2) / 5 & 0xffff;
  }
  if (uVar2 / 0x11 < uVar26) {
    uVar26 = 0;
    uVar27 = (uVar2 * uVar27) / 0x30;
    if (uVar27 != 0) {
      uVar26 = (uVar32 * 5 * (uVar2 / 0x11)) / uVar27;
    }
    if ((uVar26 / 3 & 0xffff) <= uVar24) {
      uVar24 = uVar26 / 3;
    }
    uVar24 = uVar24 & 0xffff;
    uVar26 = uVar2 / 0x11;
  }
  uVar27 = uVar32 / 7 + (uVar32 - uVar32 / 7 >> 1) >> 2;
  if ((uVar27 & 0xffff) <= uVar24) {
    uVar24 = uVar27;
  }
  uVar32 = uVar24 & 0xffff;
  *pxRam000000011cdcafa0 = 1;
  *pcRam000000011cdcaf40 = '\x01';
  *pcRam000000011cdcaed0 = '\0';
  uVar27 = uVar33;
code_r0x00011cdca19c:
  *pxRam000000011cdcafb8 = (int2)uVar27;
  *pxRam000000011cdcafc0 = (int2)uVar31;
  iVar25 = (int4)(uVar26 + 1) >> 1;
  iVar7 = uVar26 * 6;
  uVar2 = iVar25 + iVar7 + uVar10;
  if (uVar33 < uVar2) {
    uVar33 = uVar10 + iVar7 + iVar25 & 0xffff;
    uVar27 = uVar33;
  }
  else if (uVar11 < iVar25 + uVar33 + iVar7) {
    uVar33 = (uVar11 + uVar26 * -6) - iVar25 & 0xffff;
    uVar27 = uVar33;
  }
  iVar3 = (int4)(uVar32 + 1) >> 1;
  iVar13 = uVar32 * 2;
  iVar1 = iVar3 + iVar13;
  uVar10 = iVar1 + uVar30 + 2;
  if (uVar31 < uVar10) {
    uVar30 = (uVar30 + 2 & 0xffff) + iVar1 & 0xffff;
  }
  else {
    uVar30 = (uVar12 - 2 & 0xffff) - iVar1 & 0xffff;
    if (uVar31 + iVar3 + iVar13 + 2 <= uVar12) {
      uVar30 = uVar31;
    }
  }
  if ((((uVar33 < uVar2) || (uVar11 < iVar25 + uVar33 + iVar7)) || (uVar30 < uVar10)) ||
     (uVar12 < iVar3 + uVar30 + iVar13 + 2)) {
    func_0x00011d3c1440(0,xRam000000011cdcafc8,0x33b);
  }
  puVar18 = puRam000000011cdcafd8;
  *puRam000000011cdcafd0 = *puRam000000011cdcafd8;
  puVar19 = puRam000000011cdcafe8;
  *puRam000000011cdcafe0 = *puRam000000011cdcafe8;
  puVar20 = puRam000000011cdcaff8;
  *puRam000000011cdcaff0 = *puRam000000011cdcaff8;
  puVar23 = puRam000000011cdcb008;
  *puRam000000011cdcb000 = *puRam000000011cdcb008;
  puVar17 = puRam000000011cdcaf48;
  *puVar18 = *puRam000000011cdcaf48;
  puVar18 = puRam000000011cdcaf50;
  *puVar19 = *puRam000000011cdcaf50;
  puVar19 = puRam000000011cdcaf58;
  *puVar20 = *puRam000000011cdcaf58;
  puVar20 = puRam000000011cdcaf60;
  *puVar23 = *puRam000000011cdcaf60;
  *puVar17 = (uint2)uVar27;
  *puVar18 = (uint2)uVar30;
  *puVar19 = (uint2)uVar26;
  *puVar20 = (uint2)uVar32;
  iVar16 = iRam000000011cdcaed8;
  *puRam000000011cdcaf10 = (uint1)*(xunknown4 *)(iRam000000011cdcaed8 + 0x2e28);
  *pcRam000000011cdcaf38 = *(char *)(iVar16 + 0x2ea4);
  *pxRam000000011cdcb010 = 0;
  *pxRam000000011cdcb018 = 1;
  func_0x00011cd8cd20();
  return;
}
