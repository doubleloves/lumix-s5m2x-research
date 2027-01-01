
xunknown8 F_73CA20(int4 *param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint2 uVar4;
  int8 iVar5;
  uint8 uVar6;
  uint8 uVar7;
  xunknown2 *pxVar8;
  
  iVar5 = iRam000000011d172af8;
  if (*pcRam000000011d172ae0 == '\0') {
    return 1;
  }
  uVar4 = *puRam000000011d172ae8;
  uVar6 = (uint8)uVar4;
  uVar2 = (uint4)uVar4 + *param_1;
  uVar3 = uVar2 & 0xffff;
  if (0x3ff < uVar3) {
    func_0x00011d3c1440(0,xRam000000011d172af0,0x527);
    return 3;
  }
  pxVar8 = *(xunknown2 **)(param_1 + 2);
  if (uVar4 < uVar3) {
    do {
      uVar7 = -(uVar6 >> 0x1f) & 0xfffffffc00000000 | uVar6 << 2;
      *(xunknown2 *)(iVar5 + uVar7) = *pxVar8;
      *(xunknown2 *)(iVar5 + uVar7 + 2) = pxVar8[1];
      pxVar8 = pxVar8 + 2;
      uVar1 = (int4)uVar6 + 1;
      uVar6 = (uint8)uVar1;
    } while (uVar1 != uVar4 + 1 + (uVar3 + ~(uint4)uVar4 & 0xffff));
  }
  *puRam000000011d172ae8 = (uint2)uVar2;
  return 0;
}
