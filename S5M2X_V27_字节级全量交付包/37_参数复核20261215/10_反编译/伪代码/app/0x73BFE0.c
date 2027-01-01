
xunknown8 F_73BFE0(int4 *param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint2 uVar4;
  int8 iVar5;
  int8 iVar6;
  uint8 uVar7;
  uint8 uVar8;
  xunknown2 *pxVar9;
  xunknown8 xVar10;
  
  iVar6 = iRam000000011d172180;
  iVar5 = iRam000000011d172170;
  if (*pcRam000000011d172150 == '\0') {
    return 1;
  }
  if (*piRam000000011d172158 == 0) {
    uVar4 = *puRam000000011d172160;
    uVar7 = (uint8)uVar4;
    uVar2 = (uint4)uVar4 + *param_1;
    uVar3 = uVar2 & 0xffff;
    xVar10 = 0x4aa;
    if (uVar3 < 0x400) {
      pxVar9 = *(xunknown2 **)(param_1 + 2);
      if (uVar4 < uVar3) {
        do {
          uVar8 = -(uVar7 >> 0x1f) & 0xfffffffc00000000 | uVar7 << 2;
          *(xunknown2 *)(iVar5 + uVar8) = *pxVar9;
          *(xunknown2 *)(iVar5 + uVar8 + 2) = pxVar9[1];
          pxVar9 = pxVar9 + 2;
          uVar1 = (int4)uVar7 + 1;
          uVar7 = (uint8)uVar1;
        } while (uVar4 + 1 + (uVar3 + ~(uint4)uVar4 & 0xffff) != uVar1);
      }
      *puRam000000011d172160 = (uint2)uVar2;
      return 0;
    }
  }
  else {
    if (*piRam000000011d172158 != 1) {
      return 3;
    }
    uVar4 = *puRam000000011d172178;
    uVar7 = (uint8)uVar4;
    uVar2 = (uint4)uVar4 + *param_1;
    uVar3 = uVar2 & 0xffff;
    if (uVar3 < 0x400) {
      pxVar9 = *(xunknown2 **)(param_1 + 2);
      if (uVar4 < uVar3) {
        do {
          uVar8 = -(uVar7 >> 0x1f) & 0xfffffffc00000000 | uVar7 << 2;
          *(xunknown2 *)(iVar6 + uVar8) = *pxVar9;
          *(xunknown2 *)(iVar6 + uVar8 + 2) = pxVar9[1];
          pxVar9 = pxVar9 + 2;
          uVar1 = (int4)uVar7 + 1;
          uVar7 = (uint8)uVar1;
        } while (uVar1 != uVar4 + 1 + (uVar3 + ~(uint4)uVar4 & 0xffff));
      }
      *puRam000000011d172178 = (uint2)uVar2;
      return 0;
    }
    xVar10 = 0x4bd;
  }
  func_0x00011d3c1440(0,xRam000000011d172168,xVar10);
  return 3;
}
