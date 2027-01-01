
uint1 F_38A020(int4 param_1)

{
  int8 iVar1;
  char cVar2;
  uint1 uVar3;
  int8 iVar4;
  xunknown8 xVar5;
  xunknown4 xVar6;
  
  iVar1 = iRam000000011cdc0100;
  xVar5 = *pxRam000000011cdc00f0;
  xVar6 = 0;
  if (param_1 - 1U < 6) {
    xVar6 = *(xunknown4 *)(iRam000000011cdc00f8 + (uint8)(param_1 - 1U) * 4);
  }
  *(int4 *)(iRam000000011cdc0100 + 0xb8) = param_1;
  iVar4 = F_37DE40(xVar5);
  *(int8 *)(iVar1 + 0xc0) = iVar4;
  if ((iVar4 == 0) || (cVar2 = func_0x00011cdaa6a0(), cVar2 != '\0')) {
    return 0;
  }
  if (*(int4 *)(iVar1 + 0xb8) == 5) {
    uVar3 = F_388100(xRam000000011cdc0108,xVar5,iRam000000011cdc0100);
  }
  else {
    func_0x00011cdac8d0(xVar6);
    uVar3 = F_388100(xRam000000011cdc0108,xVar5,iRam000000011cdc0100);
  }
  return uVar3 ^ 1;
}
