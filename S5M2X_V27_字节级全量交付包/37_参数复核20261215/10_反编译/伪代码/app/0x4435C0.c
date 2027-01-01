
xunknown2 F_4435C0(uint2 param_1)

{
  xunknown2 xVar1;
  int4 iVar2;
  uint8 uVar3;
  xunknown2 *pxVar4;
  xunknown2 xVar5;
  xunknown2 *pxVar6;
  
  if (param_1 < 0x6b0) {
    iVar2 = 1;
  }
  else if (param_1 < *(uint2 *)(iRam000000011ce796d0 + 0x32e)) {
    iVar2 = 2;
  }
  else if (param_1 < *(uint2 *)(iRam000000011ce796d0 + 0x33e)) {
    iVar2 = 3;
  }
  else if (param_1 < *(uint2 *)(iRam000000011ce796d0 + 0x34a)) {
    iVar2 = 4;
  }
  else {
    if (*(uint2 *)(iRam000000011ce796d0 + 0x36a) <= param_1) {
      xVar5 = 0x56b;
      xVar1 = 0x350;
      pxVar4 = (xunknown2 *)(iRam000000011ce796d0 + 0x36a);
      pxVar6 = (xunknown2 *)(iRam000000011ce796d0 + 0x34a);
      goto code_r0x00011ce79618;
    }
    iVar2 = 5;
  }
  uVar3 = -(uint8)(iVar2 - 1U >> 0x1f) & 0xfffffff000000000 | (uint8)(iVar2 - 1U) << 4;
  pxVar6 = *(xunknown2 **)(iRam000000011ce796d8 + uVar3);
  pxVar4 = *(xunknown2 **)(iRam000000011ce796d8 + uVar3 + 0x10);
  xVar1 = *(xunknown2 *)(iRam000000011ce796d8 + uVar3 + 8);
  xVar5 = *(xunknown2 *)(iRam000000011ce796d8 + uVar3 + 0x10 + 8);
code_r0x00011ce79618:
  xVar1 = func_0x00011cf04910(*pxVar6,*pxVar4,xVar1,xVar5);
  if ((*pcRam000000011ce796e0 == '\0') || ((*(uint2 *)(iRam000000011ce796e8 + 2) & 1) == 0)) {
    return xVar1;
  }
  func_0x00011d130240(xRam000000011ce796f8,xRam000000011ce796f0,0x39b,xVar1);
  return xVar1;
}
