
xunknown8 F_73CB00(xunknown8 *param_1)

{
  int8 iVar1;
  int8 iVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  xunknown4 *pxVar6;
  xunknown8 *pxVar7;
  uint2 *puVar8;
  int8 iVar9;
  int8 iVar10;
  xunknown8 xVar11;
  char cVar12;
  xunknown4 xVar13;
  int4 iVar14;
  xunknown8 xVar15;
  
  puVar8 = puRam000000011d172ba0;
  if (*pcRam000000011d172b98 == '\0') {
    return 1;
  }
  uVar3 = *puRam000000011d172ba0;
  pxVar6 = pxRam000000011d172bb0;
  pxVar7 = pxRam000000011d172bb8;
  if ((uVar3 & 1) != 0) {
    F_73CA20(xRam000000011d172ba8);
    uVar3 = *puVar8;
    pxVar6 = pxRam000000011d172bb0;
    pxVar7 = pxRam000000011d172bb8;
  }
  pxRam000000011d172bb0 = pxVar6;
  pxRam000000011d172bb8 = pxVar7;
  if (param_1 == (xunknown8 *)0x0) {
    *pxVar6 = 0;
    *pxVar7 = pxVar6;
    pxVar7[1] = 0;
    param_1 = pxVar7;
  }
  else {
  }
  xVar15 = xRam000000011d172bc0;
  xVar13 = func_0x00011ca379fc();
  iVar9 = iRam000000011d173e38;
  puVar8 = puRam000000011d173e30;
  uVar4 = *puRam000000011d173e30;
  iVar1 = iRam000000011d173e38 + (uint8)uVar4 * 0x20;
  cVar12 = func_0x00011ca3770c();
  func_0x00011ca37034(xVar13);
  iVar10 = iRam000000011d173e40;
  uVar5 = *puVar8;
  iVar2 = iRam000000011d173e40 + (uint8)uVar5 * 0x38;
  *(uint4 *)(iRam000000011d173e40 + (uint8)uVar5 * 0x38) = (uint4)uVar3;
  *(xunknown2 *)(iVar2 + 0x2a) = 0;
  *(uint2 *)(iVar2 + 0x28) = uVar5;
  xVar11 = xRam000000011d173e48;
  *(xunknown8 *)(iVar2 + 8) = xVar15;
  *(xunknown8 **)(iVar2 + 0x30) = param_1;
  *(xunknown8 *)(iVar9 + (uint8)uVar4 * 0x20) = xVar11;
  *(xunknown4 *)(iVar1 + 8) = 1;
  *(uint8 *)(iVar1 + 0x10) = iVar10 + (uint8)uVar5 * 0x38;
  *(xunknown4 *)(iVar1 + 0x18) = 0;
  if (cVar12 == '\0') {
    iVar14 = func_0x00011ca37404(*pxRam000000011d173e50,iVar1);
  }
  else {
    iVar14 = func_0x00011ca36e64();
  }
  xVar15 = 0;
  if (iVar14 != 0) {
    func_0x00011d3c1440(0,xRam000000011d173e58,0x10d);
    xVar15 = 3;
  }
  *puRam000000011d173e30 = *puRam000000011d173e30 + 1 & 0xf;
  return xVar15;
}
