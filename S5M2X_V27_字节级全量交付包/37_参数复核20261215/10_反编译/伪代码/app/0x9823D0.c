
xunknown8 F_9823D0(uint4 param_1,int2 param_2,int4 param_3,xunknown2 *param_4)

{
  xunknown2 xVar1;
  uint4 uVar2;
  uint8 uVar3;
  uint4 uVar4;
  int8 iVar5;
  
  uVar3 = 0;
  if (param_3 == 1) {
    uVar4 = 0x12;
    iVar5 = 0;
    do {
      uVar2 = (uint4)uVar3;
      xVar1 = (xunknown2)uVar3;
      if ((param_1 == uVar4) && (*(int2 *)(iRam000000011d3b84c0 + iVar5 * 0x18 + 4) == param_2)) break;
      if (uVar4 == 0x18) goto code_r0x00011d3b84a8;
      uVar3 = (uint8)(uVar2 + 1) & 0xffff;
      uVar2 = (uint4)uVar3;
      iVar5 = (int8)(int4)uVar2;
      uVar4 = *(uint4 *)(iRam000000011d3b84c0 + uVar3 * 0x18);
    } while (uVar4 < 0x19);
  }
  else {
    uVar4 = 0;
    uVar3 = 0;
    do {
      uVar2 = (uint4)uVar3;
      xVar1 = (xunknown2)uVar3;
      if ((param_1 == uVar4) && (*(int2 *)(iRam000000011d3b84b8 + uVar3 * 0x10 + 4) == param_2)) break;
      if (uVar4 == 0x18) {
code_r0x00011d3b84a8:
        *param_4 = xVar1;
        return 1;
      }
      uVar2 = uVar2 + 1 & 0xffff;
      uVar3 = (uint8)uVar2;
      uVar4 = *(uint4 *)(iRam000000011d3b84b8 + uVar3 * 0x10);
    } while (uVar4 < 0x19);
  }
  *param_4 = (int2)uVar2;
  return 0;
}
