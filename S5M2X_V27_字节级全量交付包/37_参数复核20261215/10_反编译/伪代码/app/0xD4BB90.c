
xunknown8 F_D4BB90(xunknown4 *param_1,xunknown4 *param_2,xunknown8 *param_3)

{
  uint2 uVar1;
  int2 iVar2;
  xunknown8 *pxVar3;
  char cVar4;
  int4 iVar5;
  uint4 uVar6;
  xunknown4 xVar7;
  code *pcVar8;
  uint4 uVar9;
  uint8 uVar10;
  xunknown8 xVar11;
  xunknown8 xVar12;
  xunknown4 xVar13;
  int8 iVar14;
  xunknown4 axStack_8 [2];
  
  cVar4 = func_0x00011d829a40();
  pxVar3 = pxRam000000011d782078;
  if (cVar4 == '\0') {
    return 1;
  }
  uVar1 = *(uint2 *)*pxRam000000011d782078;
  if (((param_2 == (xunknown4 *)0x0 || param_3 == (xunknown8 *)0x0) || param_1 == (xunknown4 *)0x0) ||
     (param_3[1] == 0)) {
    if ((uVar1 & 0x1000) != 0) {
      if (((((*(uint2 *)*pxRam000000011d782080 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(axStack_8), iVar5 == 0)
           ) && ((*(uint2 *)*pxRam000000011d782078 >> 1 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d782098,axStack_8[0],xRam000000011d782090,0x6d0,xRam000000011d782088);
      }
      *(int2 *)*pxRam000000011d7820a0 = *(int2 *)*pxRam000000011d7820a0 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7820b0,0x6d0,xRam000000011d7820a8,xRam000000011d782088);
    return 4;
  }
  if (param_1[1] == 0) {
    xVar13 = 0;
    if ((uVar1 & 0x1000) != 0) {
      if ((((*(uint2 *)*pxRam000000011d782080 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(axStack_8), iVar5 == 0))
         && (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
      {
        (*pcVar8)(xRam000000011d7820c0,axStack_8[0],xRam000000011d782090,0x6d5,xRam000000011d7820b8,param_1[1]);
      }
      *(int2 *)*pxRam000000011d7820a0 = *(int2 *)*pxRam000000011d7820a0 + 1;
      xVar13 = param_1[1];
    }
    func_0x00011ca37134(0,xRam000000011d7820b0,0x6d5,xRam000000011d7820c8,xRam000000011d7820b8,xVar13);
    return 2;
  }
  if ((param_1[3] == 0) && (*(int8 *)(param_1 + 10) != *(int8 *)(param_1 + 0x10))) {
    if ((uVar1 & 0x1000) != 0) {
      if (((((*(uint2 *)*pxRam000000011d782080 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(axStack_8), iVar5 == 0)
           ) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d7820d0,axStack_8[0],xRam000000011d782090,0x6dc);
      }
      *(int2 *)*pxRam000000011d7820a0 = *(int2 *)*pxRam000000011d7820a0 + 1;
    }
    xVar11 = 0x6dc;
    xVar12 = xRam000000011d7820d8;
  }
  else {
    if ((((uVar1 & 0x1000) != 0) && ((*(uint2 *)*pxRam000000011d782080 >> 9 & 1) != 0)) &&
       ((*(int2 *)*pxRam000000011d7820e0 != 0 && (iVar5 = func_0x00011da31800(axStack_8), iVar5 == 0)))) {
      if (((*(uint2 *)*pxRam000000011d782078 >> 1 & 1) != 0) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), xVar13 = axStack_8[0], pcVar8 != (code *)0x0)) {
        xVar7 = func_0x00011ca3782c();
        (*pcVar8)(xRam000000011d7820e8,xVar13,xVar7,param_1[1]);
      }
      iVar2 = *(int2 *)*pxRam000000011d7820e0;
      if (iVar2 != -1) {
        *(int2 *)*pxRam000000011d7820e0 = iVar2 + -1;
      }
    }
    func_0x00011d761e50(param_1,0);
    pxVar3 = pxRam000000011d782078;
    uVar10 = (uint8)((uint4)param_1[1] >> 0x10) & 0xf;
    uVar6 = (uint4)param_1[1] >> 0x14 & 0xff;
    uVar9 = (uint4)uVar10;
    if (uVar6 == 4) {
      if (uVar9 < 3) {
        iVar14 = iRam000000011d782100 + uVar10 * 0x22b8;
        goto code_r0x00011d781cbc;
      }
    }
    else if (uVar6 < 5) {
      if (uVar6 == 2) {
        if (uVar9 < 5) {
          iVar14 = iRam000000011d7820f0 + uVar10 * 0x22b8;
          goto code_r0x00011d781cbc;
        }
      }
      else if ((uVar6 == 3) && (uVar9 < 3)) {
        iVar14 = iRam000000011d7820f8 + uVar10 * 0x22b8;
code_r0x00011d781cbc:
        func_0x00011ca370a4(iVar14 + 0x1c68,param_1,0x120);
        *(xunknown4 **)(iVar14 + 0x2178) = param_2;
        xVar12 = param_3[1];
        *(xunknown8 *)(iVar14 + 0x2240) = *param_3;
        *(xunknown8 *)(iVar14 + 0x2248) = xVar12;
        *param_2 = *param_1;
        param_2[1] = param_1[1];
        return 0;
      }
    }
    else if (uVar6 == 5) {
      if (uVar9 < 2) {
        iVar14 = iRam000000011d782108 + uVar10 * 0x22b8;
        goto code_r0x00011d781cbc;
      }
    }
    else if ((uVar6 == 6) && (uVar9 < 2)) {
      iVar14 = iRam000000011d782110 + uVar10 * 0x22b8;
      goto code_r0x00011d781cbc;
    }
    if ((*(uint2 *)*pxRam000000011d782078 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d782080 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(axStack_8), iVar5 == 0)
           ) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d782118,axStack_8[0],xRam000000011d782090,0x6f1);
      }
      *(int2 *)*pxRam000000011d7820a0 = *(int2 *)*pxRam000000011d7820a0 + 1;
    }
    xVar11 = 0x6f1;
    xVar12 = xRam000000011d782120;
  }
  func_0x00011ca37134(0,xRam000000011d7820b0,xVar11,xVar12);
  return 3;
}
