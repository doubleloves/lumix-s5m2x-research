
void F_3C6B00(int8 *param_1)

{
  xunknown4 *pxVar1;
  int8 iVar2;
  xunknown4 *pxVar3;
  uint4 uVar4;
  bool bVar5;
  char cVar6;
  xunknown4 xVar7;
  int8 iVar8;
  xunknown8 xVar9;
  int8 iVar10;
  int8 iVar11;
  int4 iVar12;
  code *pcVar13;
  xunknown8 xVar14;
  xunknown4 xStack_bb0;
  xunknown4 xStack_bac;
  int8 iStack_ba8;
  xunknown1 axStack_ba0 [4];
  xunknown2 xStack_b9c;
  xunknown2 xStack_b9a;
  xunknown2 xStack_b98;
  xunknown8 xStack_b50;
  xunknown1 axStack_b08 [8];
  xunknown1 axStack_b00 [2816];
  
  pxVar1 = (xunknown4 *)*param_1;
  iVar2 = param_1[1];
  iVar8 = func_0x00011cee22f0(*pxVar1);
  xVar9 = func_0x00011cee1e00(*pxVar1);
  iVar11 = iRam000000011cdfce80;
  *(xunknown4 *)(iRam000000011cdfce80 + 0xcc) = pxVar1[0x11d];
  uVar4 = pxVar1[0x124];
  if (uVar4 == 0xc) {
code_r0x00011cdfcb64:
    *(int2 *)(iVar11 + 0x24e) = (int2)uVar4;
    if (pxVar1[0x125] != 0) goto code_r0x00011cdfcb70;
code_r0x00011cdfcdd8:
    *(xunknown1 *)(iRam000000011cdfce80 + 0x250) = 0;
  }
  else {
    if (uVar4 < 0xd) {
      if (uVar4 == 8) goto code_r0x00011cdfcb64;
    }
    else if ((uVar4 == 0xe) || (uVar4 == 0x10)) goto code_r0x00011cdfcb64;
    *(xunknown2 *)(iRam000000011cdfce80 + 0x24e) = 10;
    if (pxVar1[0x125] == 0) goto code_r0x00011cdfcdd8;
code_r0x00011cdfcb70:
    *(xunknown1 *)(iRam000000011cdfce80 + 0x250) = 1;
  }
  iVar11 = iRam000000011cdfce80;
  xVar14 = *(xunknown8 *)(pxVar1 + 0x134);
  *(xunknown8 *)(iRam000000011cdfce80 + 0x240) = *(xunknown8 *)(pxVar1 + 0x114);
  *(xunknown8 *)(iVar11 + 0x3a8) = xVar14;
  func_0x00011ca3625c(axStack_b00,0,0xae0);
  func_0x00011ceee830(*(xunknown8 *)(pxVar1 + 2),axStack_b08);
  func_0x00011d3ca070(pxVar1 + 0x129,iVar8,xVar9,pxVar1[0x137],pxVar1[0x11b],*(xunknown1 *)(pxVar1 + 0x136),
                      pxVar1[0x134],pxVar1[0x135],pxVar1[0x11b] - 5 < 2,pxVar1[0x116],pxVar1[0x124]);
  xVar7 = 3;
  if (pxVar1[0x11b] != 1) {
    xVar7 = 1;
  }
  func_0x00011ced5c90(xVar7,pxVar1 + 4,*(xunknown1 *)(pxVar1 + 0x136),axStack_ba0);
  iVar12 = pxVar1[0x11b];
  if (iVar12 == 0) {
    iVar12 = pxVar1[0x137];
    if (iVar12 == 10 || iVar12 == 0x19) {
      uVar4 = pxVar1[1];
      if (uVar4 == 0) goto code_r0x00011cdfcc60;
    }
    else {
      cVar6 = func_0x00011cf32d60();
      if (cVar6 == '\0') {
        bVar5 = iVar12 == 4;
      }
      else {
        bVar5 = iVar12 == 5;
      }
      uVar4 = pxVar1[1];
      if (uVar4 == 0) goto code_r0x00011cdfcc60;
      iVar12 = pxVar1[0x11b];
      if (iVar12 != 0) goto code_r0x00011cdfcdec;
      if (!bVar5) goto code_r0x00011cdfcc60;
    }
    if (uVar4 == 4) {
      func_0x00011cd18c70();
    }
    else if (uVar4 < 5) {
      if (uVar4 == 2) {
        func_0x00011cd18930();
        func_0x00011cd18bf0();
      }
      else if (uVar4 == 3) {
        func_0x00011cd283b0();
      }
    }
    else if (uVar4 == 0xb) {
      func_0x00011cd1cc60(xStack_b50);
    }
    else if (uVar4 == 0xc) {
      func_0x00011cd1ef70();
    }
    else if (uVar4 == 10) {
      func_0x00011cd28150(1);
    }
  }
  else {
    if (pxVar1[1] == 0) goto code_r0x00011cdfcc60;
code_r0x00011cdfcdec:
    func_0x00011d3c1460(0,iVar12,xRam000000011cdfce88,0x45d);
  }
code_r0x00011cdfcc60:
  func_0x00011cee1da0(*pxVar1);
  iVar10 = func_0x00011cedca30();
  iVar11 = iRam000000011cdfce90;
  *(int8 *)(iRam000000011cdfce90 + 0x2f80) = iVar10 + 0x4ae4;
  *(int8 *)(iVar11 + 0x2f68) = iVar10 + 0x1744;
  *(int8 *)(iVar11 + 0x2f88) = iVar10 + 0x5ed8;
  func_0x00011ce79200(pxVar1,axStack_b08,axStack_ba0);
  func_0x00011cdfafd0(pxVar1,xStack_b50);
  if (*(int4 *)(iRam000000011cdfce80 + 0xcc) != 0) {
    xVar7 = func_0x00011cd3e610(*(int4 *)(iRam000000011cdfce80 + 0xcc),*(xunknown2 *)(pxVar1 + 0x117));
    *(xunknown4 *)(iVar8 + 0x44) = xVar7;
  }
  func_0x00011d3ca9c0(pxVar1,axStack_b08,axStack_ba0,iVar2);
  func_0x00011cee02c0(pxVar1,axStack_b08,iVar2,axStack_ba0);
  pxVar1 = (xunknown4 *)*param_1;
  pxVar3 = (xunknown4 *)param_1[1];
  iVar11 = func_0x00011cee22f0(*pxVar1);
  iVar2 = iRam000000011cdfce80;
  *pxVar3 = *pxVar1;
  *(xunknown1 *)(pxVar3 + 1) = *(xunknown1 *)(iVar11 + 0x53);
  *(xunknown1 *)((int8)pxVar3 + 5) = *(xunknown1 *)(iVar11 + 0x54);
  *(xunknown2 *)((int8)pxVar3 + 6) = xStack_b9c;
  *(xunknown2 *)(pxVar3 + 2) = xStack_b9a;
  *(xunknown2 *)((int8)pxVar3 + 10) = xStack_b98;
  *(xunknown2 *)(pxVar3 + 3) = *(xunknown2 *)(iVar11 + 0x14);
  *(xunknown2 *)((int8)pxVar3 + 0xe) = *(xunknown2 *)(iVar2 + 0x2a8);
  *(xunknown2 *)(pxVar3 + 4) = *(xunknown2 *)(iVar2 + 0x2aa);
  *(xunknown2 *)((int8)pxVar3 + 0x12) = *(xunknown2 *)(iVar2 + 0x2ac);
  func_0x00011d262820(pxVar3 + 6,*pxVar1);
  pxVar3[9] = *(xunknown4 *)(iVar2 + 0x210);
  *(xunknown2 *)(pxVar3 + 10) = *(xunknown2 *)(iVar2 + 0x214);
  pxVar3[0xb] = pxVar1[0x11c];
  iStack_ba8 = param_1[1];
  xStack_bb0 = 0;
  xStack_bac = 3;
  pcVar13 = (code *)((xunknown8 *)param_1[2])[1];
  if (pcVar13 != (code *)0x0) {
    (*pcVar13)(*(xunknown8 *)param_1[2],&xStack_bb0);
  }
  return;
}
