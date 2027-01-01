
uint8 F_1796B0(uint4 param_1)

{
  uint1 *puVar1;
  int8 iVar2;
  int8 iVar3;
  uint8 uVar4;
  
  if ((param_1 & 0xffff) < 0x46af) {
    iVar3 = (uint8)(param_1 & 0xffff) << 3;
  }
  else {
    func_0x00011d3c1440(0,xRam000000011ef2f758,0x2b2);
    iVar3 = 0x23570;
  }
  puVar1 = puRam000000011ef2f768;
  iVar2 = func_0x00011d1fea20(*(xunknown8 *)(iRam000000011ef2f760 + (uint8)*puRam000000011ef2f768 * 8),1);
  uVar4 = *(uint8 *)(iVar2 + iVar3);
  if (0x1ffffffff < uVar4) {
    iVar3 = func_0x00011d1fea20(0x4239e2000,1);
    uVar4 = (uVar4 - *(int8 *)(iRam000000011ef2f770 + (uint8)*puVar1 * 8)) + iVar3;
  }
  return uVar4;
}
