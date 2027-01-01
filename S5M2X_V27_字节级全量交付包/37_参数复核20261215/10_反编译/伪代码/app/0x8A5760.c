
void F_8A5760(xunknown8 *param_1,xunknown8 param_2)

{
  xunknown8 *pxVar1;
  xunknown8 xVar2;
  int8 iVar3;
  xunknown4 xVar4;
  uint4 uVar5;
  xunknown4 xVar6;
  xunknown8 xVar7;
  xunknown8 xVar8;
  int8 iVar9;
  int8 *piVar10;
  int8 iVar11;
  int8 iVar12;
  xunknown2 xStack_290;
  xunknown1 xStack_28e;
  uint4 uStack_28c;
  xunknown1 axStack_280 [4];
  uint4 uStack_27c;
  xunknown8 xStack_278;
  xunknown1 axStack_268 [616];
  
  pxVar1 = param_1 + 3;
  xVar4 = *(xunknown4 *)(param_1 + 2);
  xVar2 = *param_1;
  iVar3 = param_1[1];
  iVar11 = pxVar1[(uint8)*(uint4 *)(iVar3 + 4) * 4];
  func_0x00011ca3625c(axStack_268,0,0x268);
  xVar6 = *(xunknown4 *)(iVar11 + 0x18);
  xVar7 = func_0x00011d26c890(xVar6);
  iVar11 = func_0x00011d300df0(xVar6);
  xVar8 = func_0x00011d300e30(xVar6);
  func_0x00011d300d50(xVar6,&xStack_290);
  uVar5 = uStack_28c;
  iVar9 = func_0x00011d26c890(xVar4);
  func_0x00011ca370a4(iVar9,xVar7,0x5c0);
  func_0x00011ca370a4(iVar9 + 0x8a0,iVar11,0x338);
  func_0x00011ca370a4(iVar9 + 0xcd0,xVar8,0x80);
  if (*(char *)(iVar9 + 0xcd0) != '\0') {
    func_0x00011d300340(xRam000000011d2db970,4,*(xunknown8 *)(iVar9 + 0xcd8));
  }
  iVar12 = (uint8)uVar5 * 0x178;
  iVar11 = iVar11 + iVar12;
  xVar6 = func_0x00011d126110(*(int4 *)(iVar11 + 0x178) * *(int4 *)(iVar11 + 0x180));
  piVar10 = (int8 *)func_0x00011d308b90(0x14);
  xVar7 = func_0x00011d300320(xRam000000011d2db978,0,piVar10,xVar6);
  iVar11 = iVar9 + (uint8)uVar5 * 8;
  *(xunknown8 *)(iVar11 + 0x8a8) = xVar7;
  (**(code **)(*piVar10 + 8))(piVar10);
  iVar11 = *(int8 *)(iVar11 + 0x8a8);
  if (iVar11 != 0) {
    func_0x00011d3081d0(iVar11,axStack_280);
    *(xunknown8 *)(iVar9 + 0x8a0 + iVar12 + 0x30) = xStack_278;
  }
  iVar11 = pxVar1[(uint8)*(uint4 *)(iVar3 + 4) * 4 + 1];
  xStack_290 = *(xunknown2 *)(iVar11 + 6);
  xStack_28e = *(xunknown1 *)(iVar11 + 0xe);
  uStack_28c = CONCAT22(uStack_28c._2_2_,*(xunknown2 *)(iVar11 + 0x10));
  func_0x00011d3cb580(&xStack_290,axStack_268);
  func_0x00011d300d50(xVar4,axStack_280);
  iVar11 = func_0x00011d300df0(xVar4);
  F_8A4300(pxVar1,iVar3,xVar2,axStack_268,pxVar1[(uint8)*(uint4 *)(iVar3 + 4) * 4 + 1] + 8,
           pxVar1[(uint8)*(uint4 *)(iVar3 + 4) * 4 + 1],*(xunknown1 *)(param_1 + 0x43),
           *(xunknown8 *)(iVar11 + (uint8)uStack_27c * 0x178 + 0x30),param_2);
  return;
}
