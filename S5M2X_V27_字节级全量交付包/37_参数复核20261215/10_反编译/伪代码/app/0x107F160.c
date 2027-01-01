
xunknown8 F_107F160(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  code *pcVar4;
  
  if (param_2 == 0) {
    if ((*(uint2 *)*pxRam000000011dab5208 >> 3 & 1) != 0) {
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011dab5210);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 3) {
    iVar1 = iRam000000011dab5218 + ((uint8)param_1 + 0x40) * 0x8000;
    iVar2 = iRam000000011dab5218 + (uint8)param_1 * 0x8000;
    uVar3 = *(uint4 *)(iVar1 + 8);
    *(uint4 *)(iVar1 + 8) =
         uVar3 & 0xff800000 |
         uVar3 & 0x80000 |
         uVar3 & 0xffe0 | uVar3 & 0xf | (*(uint4 *)(param_2 + 4) & 1) << 4 | (*(uint4 *)(param_2 + 8) & 7) << 0x10 |
         (*(uint4 *)(param_2 + 0xc) & 7) << 0x14;
    *(xunknown4 *)(iVar2 + 0x200088) = *(xunknown4 *)(param_2 + 0x20);
    return 0;
  }
  return 0xe000001;
}
