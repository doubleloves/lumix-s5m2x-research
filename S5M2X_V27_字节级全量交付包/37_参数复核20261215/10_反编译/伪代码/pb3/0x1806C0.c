
xunknown8 F_1806C0(int8 param_1,int8 param_2)

{
  int8 iVar1;
  uint8 uVar2;
  uint8 uVar3;
  uint8 uVar4;
  xunknown8 xVar5;
  
  uVar2 = *(uint8 *)(param_1 + 0x10);
  uVar3 = *(uint8 *)(param_1 + 0x18);
  uVar4 = *(uint8 *)(param_1 + 0x20);
  iVar1 = (uVar2 + uVar4) - uVar3;
  if (uVar3 < uVar4) {
    iVar1 = uVar4 - uVar3;
  }
  xVar5 = 2;
  if ((uVar2 + param_2) - iVar1 <= uVar2) {
    uVar3 = param_2 + uVar3;
    *(uint8 *)(param_1 + 0x18) = uVar3;
    xVar5 = 0;
    if (uVar2 + *(int8 *)(param_1 + 8) <= uVar3) {
      *(uint8 *)(param_1 + 0x18) = uVar3 - uVar2;
    }
  }
  return xVar5;
}
