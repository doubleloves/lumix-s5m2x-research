
xunknown8 F_107F220(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  code *pcVar5;
  
  if (param_2 == (uint4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab52d8 >> 3 & 1) != 0) {
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 != (code *)0x0) {
        (*pcVar5)(xRam000000011dab52e0);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 3) {
    iVar1 = iRam000000011dab52e8 + ((uint8)param_1 + 0x40) * 0x8000;
    iVar2 = iRam000000011dab52e8 + (uint8)param_1 * 0x8000;
    *(uint4 *)(iVar1 + 8) = *(uint4 *)(iVar1 + 8) & 0xfffffffe | *param_2 & 1;
    uVar3 = param_2[6];
    uVar4 = param_2[7];
    *(uint4 *)(iVar1 + 0xc) = param_2[4] & 3 | (param_2[5] & 3) << 8;
    *(uint4 *)(iVar2 + 0x200044) = uVar3 & 1 | (uVar4 & 1) << 4;
    return 0;
  }
  return 0xe000001;
}
