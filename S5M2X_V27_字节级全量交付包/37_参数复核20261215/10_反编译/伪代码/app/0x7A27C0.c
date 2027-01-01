
int8 F_7A27C0(int8 param_1)

{
  int8 iVar1;
  int4 iVar2;
  xunknown4 xVar3;
  xunknown2 xVar4;
  int8 iVar5;
  xunknown8 xVar6;
  
  xVar4 = *(xunknown2 *)(param_1 + 8);
  xVar6 = *(xunknown8 *)(param_1 + 0x10);
  *piRam000000011d1d8848 = param_1;
  xVar3 = *(xunknown4 *)(param_1 + 4);
  func_0x00011d1b6c90();
  iVar5 = iRam000000011d1d8850;
  *(xunknown1 *)(iRam000000011d1d8850 + 4) = 4;
  *(xunknown2 *)(iVar5 + 6) = xVar4;
  *(xunknown8 *)(iVar5 + 8) = xVar6;
  F_77A9A0(xVar3,xVar4,xVar6);
  *(xunknown8 *)(iVar5 + 0x40) = *(xunknown8 *)(param_1 + 0x20);
  iVar5 = *(int8 *)(param_1 + 0x18);
  if (iVar5 == 0) {
    return 0;
  }
  if (iVar5 != 0) {
    iVar2 = *(int4 *)(iRam000000011d1b2c50 + 0x70);
    if (4 < iVar2) {
      return 0;
    }
    iVar1 = iRam000000011d1b2c50 + (int8)iVar2 * 8;
    *(int4 *)(iRam000000011d1b2c50 + 0x70) = iVar2 + 1;
    *(int8 *)(iVar1 + 0x48) = iVar5;
  }
  return iVar5;
}
