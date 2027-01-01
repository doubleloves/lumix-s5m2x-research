
xunknown8 F_97CF90(xunknown8 param_1,int4 *param_2,xunknown4 param_3)

{
  int4 iVar1;
  int4 iVar2;
  xunknown8 xVar3;
  xunknown8 xVar4;
  xunknown1 xVar5;
  xunknown1 xVar6;
  uint2 uVar7;
  int8 iVar8;
  xunknown8 *pxVar9;
  uint2 *puVar10;
  bool bVar11;
  char cVar12;
  xunknown4 xVar13;
  xunknown8 xVar14;
  uint2 uVar15;
  int8 in_x6;
  xunknown8 xVar16;
  uint2 uVar17;
  uint2 uVar18;
  uint2 uVar19;
  xunknown1 axStack_e4 [76];
  xunknown1 axStack_98 [8];
  int4 iStack_90;
  int4 iStack_88;
  int4 iStack_84;
  int2 iStack_80;
  xunknown4 xStack_5c;
  int4 iStack_3c;
  char cStack_24;
  
  if ((*(uint2 *)(iRam000000011d3b3528 + 0x4a6a) >> 2 & 1) != 0) {
    return 0;
  }
  xVar5 = *(xunknown1 *)((int8)param_2 + 9);
  xVar6 = *(xunknown1 *)((int8)param_2 + 10);
  iVar1 = *param_2;
  iVar2 = param_2[1];
  if (*pcRam000000011d3b3530 == '\0') {
    cVar12 = func_0x00011d3b20e0();
    if (cVar12 != '\0') {
      func_0x00011d3b4040();
    }
  }
  else {
    func_0x00011d3b0af0();
  }
  F_97C4C0(in_x6,iVar1,iVar2,xVar5,xVar6,*(xunknown1 *)((int8)param_2 + 0xb),*(xunknown1 *)((int8)param_2 + 0x39),
           *(xunknown2 *)((int8)param_2 + 0x3a),(char)param_2[0xf],param_3);
  func_0x00011ca370a4(axStack_98,xRam000000011d3b3538,0x98);
  xVar13 = *(xunknown4 *)(in_x6 + 0x88);
  xVar14 = *(xunknown8 *)(in_x6 + 0x80);
  xVar3 = *(xunknown8 *)(in_x6 + 0x90);
  xVar4 = *(xunknown8 *)(in_x6 + 0x98);
  xVar16 = *(xunknown8 *)(in_x6 + 0xa0);
  func_0x00011ca370a4(axStack_e4,in_x6 + 0x30,0x4c);
  pxVar9 = pxRam000000011d3b3540;
  *pxRam000000011d3b3540 = xVar14;
  *(xunknown4 *)(pxVar9 + 1) = xVar13;
  pxVar9[2] = xVar3;
  pxVar9[3] = xVar4;
  pxVar9[4] = xVar16;
  func_0x00011ca370a4(xRam000000011d3b3548,axStack_e4,0x4c);
  xVar13 = F_97C220(iVar1,iVar2,xVar5,xVar6);
  if (*pcRam000000011d3b3550 == '\0') {
    if (iStack_90 == 0x10) goto code_r0x00011d3b3224;
code_r0x00011d3b30c4:
    *puRam000000011d3b3558 = 0;
    *puRam000000011d3b3560 = 0;
    *puRam000000011d3b3568 = 0;
    *puRam000000011d3b3570 = 0;
    *puRam000000011d3b3578 = 0;
    *puRam000000011d3b3580 = 0;
    *piRam000000011d3b3588 = 0xffff;
    *piRam000000011d3b3590 = 0;
    *piRam000000011d3b3598 = 0;
    pxVar9 = pxRam000000011d3b35a0;
    *pxRam000000011d3b35a0 = 0;
    *(xunknown4 *)(pxVar9 + 1) = 0;
code_r0x00011d3b3144:
    *puRam000000011d3b35b0 = 0;
    bVar11 = false;
  }
  else {
    if (iStack_90 != 0x10) goto code_r0x00011d3b30c4;
    *pcRam000000011d3b3550 = '\0';
code_r0x00011d3b3224:
    if ((iStack_84 == *piRam000000011d3b3588) && (*piRam000000011d3b35a8 == iStack_80)) {
      if (*puRam000000011d3b3558 < 10000) {
        *puRam000000011d3b3558 = *puRam000000011d3b3558 + 1;
      }
      if ((*puRam000000011d3b3560 < 10000) && (iStack_88 == 1)) {
        *puRam000000011d3b3560 = *puRam000000011d3b3560 + 1;
      }
      if ((*puRam000000011d3b3568 < 10000) && (*piRam000000011d3b3590 == 1)) {
        *puRam000000011d3b3568 = *puRam000000011d3b3568 + 1;
      }
      *piRam000000011d3b3590 = iStack_88;
    }
    else {
      *puRam000000011d3b3558 = 0;
      *puRam000000011d3b3560 = 0;
      *puRam000000011d3b3568 = 0;
      *piRam000000011d3b3588 = iStack_84;
      *piRam000000011d3b35a8 = iStack_80;
      *piRam000000011d3b3590 = 0;
    }
    if (*puRam000000011d3b3570 < 10000) {
      *puRam000000011d3b3570 = *puRam000000011d3b3570 + 1;
    }
    if ((*puRam000000011d3b3578 < 10000) && (*piRam000000011d3b3598 == 1)) {
      *puRam000000011d3b3578 = *puRam000000011d3b3578 + 1;
    }
    if (cStack_24 == '\0') {
      uVar15 = *puRam000000011d3b3580;
      if ((uVar15 < 10000) && (*piRam000000011d3b3598 == 1)) {
        uVar7 = uVar15 + 1;
        uVar15 = uVar15 + 1;
        *puRam000000011d3b3580 = uVar7;
      }
    }
    else {
      *puRam000000011d3b3580 = 0;
      uVar15 = 0;
    }
    puVar10 = puRam000000011d3b3578;
    uVar7 = *puRam000000011d3b3558;
    uVar17 = *puRam000000011d3b3560;
    uVar18 = *puRam000000011d3b3568;
    uVar19 = *puRam000000011d3b3570;
    *piRam000000011d3b3598 = iStack_88;
    pxVar9 = pxRam000000011d3b35a0;
    *(uint2 *)(pxRam000000011d3b35a0 + 1) = *puVar10;
    *(uint2 *)((int8)pxVar9 + 10) = uVar15;
    *pxVar9 = CONCAT26(uVar19,CONCAT24(uVar18,CONCAT22(uVar17,uVar7)));
    if (iStack_90 != 0x10) goto code_r0x00011d3b3144;
    if (*puRam000000011d3b35b0 < *(uint2 *)(iRam000000011d3b3528 + 0x4a18)) {
      *puRam000000011d3b35b0 = *puRam000000011d3b35b0 + 1;
      bVar11 = false;
    }
    else {
      bVar11 = false;
      if (*(uint2 *)(iRam000000011d3b3528 + 0x4a1a) <= uVar7) {
        bVar11 = iStack_3c == 0;
      }
    }
  }
  *(bool *)xRam000000011d3b35b8 = bVar11;
  *pxRam000000011d3b35c0 = xStack_5c;
  func_0x00011d3b0a20(0);
  func_0x00011d3b0ba0(axStack_98);
  F_97B350(axStack_98);
  func_0x00011d3b1060(axStack_98);
  iVar8 = iRam000000011d3b3528;
  uVar15 = *(uint2 *)(iRam000000011d3b3528 + 0x4a6a);
  if ((uVar15 & 1) == 0) {
    if (4 < iVar1 + 0xe0000000U) goto joined_r0x00011d3b33e4;
    func_0x00011d3b1850(axStack_98);
    func_0x00011d3b1630(axStack_98);
    func_0x00011d3b1df0(axStack_98);
    func_0x00011d3b4e50(axStack_98);
    func_0x00011d3b4190(axStack_98);
    func_0x00011d3b2010(axStack_98);
    uVar15 = *(uint2 *)(iVar8 + 0x4a6a);
  }
  else {
    func_0x00011d3b1850(axStack_98);
    func_0x00011d3b1630(axStack_98);
    uVar15 = *(uint2 *)(iVar8 + 0x4a6a);
  }
  if ((uVar15 & 1) != 0) {
    func_0x00011d3b1df0(axStack_98);
    func_0x00011d3b4190(axStack_98);
    uVar15 = *(uint2 *)(iRam000000011d3b3528 + 0x4a6a);
  }
joined_r0x00011d3b33e4:
  if ((uVar15 >> 4 & 1) == 0) {
    uVar15 = *(uint2 *)(iRam000000011d3b3528 + 0x4be0);
  }
  else {
    func_0x00011d3b1fe0();
    uVar15 = *(uint2 *)(iRam000000011d3b3528 + 0x4be0);
  }
  if ((uVar15 >> 7 & 1) != 0) {
    func_0x00011d130240(xRam000000011d3b35c8,xVar6,xVar5,iVar1,xVar13);
  }
  func_0x00011d3b0a40(0);
  *pcRam000000011d3b3530 = *pcRam000000011d3b3530 + '\x01';
  return 0;
}
