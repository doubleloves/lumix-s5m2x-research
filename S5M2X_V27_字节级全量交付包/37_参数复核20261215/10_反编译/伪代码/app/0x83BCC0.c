
xunknown8 F_83BCC0(int4 param_1,uint8 param_2)

{
  int4 iVar1;
  int4 iVar2;
  int8 iVar3;
  int4 *piVar4;
  int4 *piVar5;
  
  iVar3 = (param_2 & 0xffffffff) * 0x10;
  iVar1 = *(int4 *)(iRam000000011d271d20 + iVar3 + 8);
  if (iVar1 == 0) {
    return 0;
  }
  piVar4 = *(int4 **)(iRam000000011d271d20 + iVar3);
  if (param_1 != *piVar4) {
    piVar4 = piVar4 + 6;
    piVar5 = piVar4;
    do {
      if (piVar5 == piVar4 + (uint8)(iVar1 - 1) * 6) {
        return 0;
      }
      iVar2 = *piVar5;
      piVar5 = piVar5 + 6;
    } while (iVar2 != param_1);
  }
  return 1;
}
