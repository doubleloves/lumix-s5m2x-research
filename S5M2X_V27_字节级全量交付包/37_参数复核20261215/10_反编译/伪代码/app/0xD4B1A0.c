
xunknown8 F_D4B1A0(xunknown8 *param_1,xunknown4 *param_2,xunknown8 *param_3)

{
  xunknown8 xVar1;
  uint2 uVar2;
  int2 iVar3;
  xunknown8 *pxVar4;
  char cVar5;
  uint4 uVar6;
  int4 iVar7;
  xunknown4 xVar8;
  uint8 uVar9;
  int8 iVar10;
  code *pcVar11;
  uint4 uVar12;
  xunknown4 xVar13;
  xunknown4 axStack_8 [2];
  
  cVar5 = func_0x00011d829a40();
  pxVar4 = pxRam000000011d781600;
  if (cVar5 == '\0') {
    return 1;
  }
  uVar2 = *(uint2 *)*pxRam000000011d781600;
  if (((param_2 == (xunknown4 *)0x0 || param_3 == (xunknown8 *)0x0) || param_1 == (xunknown8 *)0x0) ||
     (param_3[1] == 0)) {
    if ((uVar2 & 0x1000) != 0) {
      if (((((*(uint2 *)*pxRam000000011d781608 >> 1 & 1) != 0) && (iVar7 = func_0x00011da31800(axStack_8), iVar7 == 0)
           ) && ((*(uint2 *)*pxRam000000011d781600 >> 1 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d781620,axStack_8[0],xRam000000011d781618,0x65d,xRam000000011d781610);
      }
      *(int2 *)*pxRam000000011d781628 = *(int2 *)*pxRam000000011d781628 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d781638,0x65d,xRam000000011d781630,xRam000000011d781610);
    return 4;
  }
  if (*(int4 *)((int8)param_1 + 4) == 0) {
    xVar13 = 0;
    if ((uVar2 & 0x1000) != 0) {
      if ((((*(uint2 *)*pxRam000000011d781608 >> 1 & 1) != 0) && (iVar7 = func_0x00011da31800(axStack_8), iVar7 == 0))
         && (((*(uint2 *)*pxVar4 >> 1 & 1) != 0 && (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)))
         ) {
        (*pcVar11)(xRam000000011d781648,axStack_8[0],xRam000000011d781618,0x662,xRam000000011d781640,
                   *(xunknown4 *)((int8)param_1 + 4));
      }
      *(int2 *)*pxRam000000011d781628 = *(int2 *)*pxRam000000011d781628 + 1;
      xVar13 = *(xunknown4 *)((int8)param_1 + 4);
    }
    func_0x00011ca37134(0,xRam000000011d781638,0x662,xRam000000011d781650,xRam000000011d781640,xVar13);
    return 2;
  }
  if ((((uVar2 & 0x1000) != 0) && ((*(uint2 *)*pxRam000000011d781608 >> 9 & 1) != 0)) &&
     ((*(int2 *)*pxRam000000011d781658 != 0 && (iVar7 = func_0x00011da31800(axStack_8), iVar7 == 0)))) {
    if (((*(uint2 *)*pxVar4 >> 1 & 1) != 0) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), xVar13 = axStack_8[0], pcVar11 != (code *)0x0)) {
      xVar8 = func_0x00011ca3782c();
      (*pcVar11)(xRam000000011d781660,xVar13,xVar8,*(xunknown4 *)((int8)param_1 + 4));
    }
    iVar3 = *(int2 *)*pxRam000000011d781658;
    if (iVar3 != -1) {
      *(int2 *)*pxRam000000011d781658 = iVar3 + -1;
    }
  }
  func_0x00011d76ab60(param_1,0);
  pxVar4 = pxRam000000011d781600;
  uVar9 = (uint8)(*(uint4 *)((int8)param_1 + 4) >> 0x10) & 0xf;
  uVar12 = *(uint4 *)((int8)param_1 + 4) >> 0x14 & 0xff;
  uVar6 = (uint4)uVar9;
  if (uVar12 == 4) {
    if (2 < uVar6) goto code_r0x00011d781468;
    iVar10 = iRam000000011d781678 + uVar9 * 0x22b8;
    goto code_r0x00011d781370;
  }
  if (uVar12 < 5) {
    if (uVar12 == 2) {
      if (4 < uVar6) goto code_r0x00011d781468;
      iVar10 = iRam000000011d781668 + uVar9 * 0x22b8;
    }
    else {
      if ((uVar12 != 3) || (2 < uVar6)) {
code_r0x00011d781468:
        if ((*(uint2 *)*pxRam000000011d781600 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d781608 >> 1 & 1) != 0) &&
               (iVar7 = func_0x00011da31800(axStack_8), iVar7 == 0)) && ((*(uint2 *)*pxVar4 >> 1 & 1) != 0)) &&
             (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
            (*pcVar11)(xRam000000011d781690,axStack_8[0],xRam000000011d781618,0x676);
          }
          *(int2 *)*pxRam000000011d781628 = *(int2 *)*pxRam000000011d781628 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d781638,0x676,xRam000000011d781698);
        return 3;
      }
      iVar10 = iRam000000011d781670 + uVar9 * 0x22b8;
    }
  }
  else if (uVar12 == 5) {
    if (1 < uVar6) goto code_r0x00011d781468;
    iVar10 = iRam000000011d781680 + uVar9 * 0x22b8;
  }
  else {
    if ((uVar12 != 6) || (1 < uVar6)) goto code_r0x00011d781468;
    iVar10 = iRam000000011d781688 + uVar9 * 0x22b8;
  }
code_r0x00011d781370:
  xVar1 = param_1[1];
  *(xunknown8 *)(iVar10 + 5000) = *param_1;
  *(xunknown8 *)(iVar10 + 0x1390) = xVar1;
  xVar1 = param_1[3];
  *(xunknown8 *)(iVar10 + 0x1398) = param_1[2];
  *(xunknown8 *)(iVar10 + 0x13a0) = xVar1;
  xVar1 = param_1[5];
  *(xunknown8 *)(iVar10 + 0x13a8) = param_1[4];
  *(xunknown8 *)(iVar10 + 0x13b0) = xVar1;
  *(xunknown8 *)(iVar10 + 0x13b8) = param_1[6];
  *(xunknown4 *)(iVar10 + 0x13c0) = *(xunknown4 *)(param_1 + 7);
  *(xunknown4 **)(iVar10 + 0x2168) = param_2;
  xVar1 = param_3[1];
  *(xunknown8 *)(iVar10 + 0x2220) = *param_3;
  *(xunknown8 *)(iVar10 + 0x2228) = xVar1;
  *param_2 = *(xunknown4 *)param_1;
  param_2[1] = *(xunknown4 *)((int8)param_1 + 4);
  return 0;
}
