
xunknown8 F_107F2F0(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  code *pcVar4;
  
  if (param_2 == (uint4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab53b8 >> 3 & 1) != 0) {
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011dab53c0);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 2) {
    iVar1 = iRam000000011dab53c8 + ((uint8)param_1 + 0x40) * 0x8000;
    iVar2 = iRam000000011dab53c8 + (uint8)param_1 * 0x8000;
    uVar3 = *(uint4 *)(iVar1 + 8);
    *param_2 = uVar3 & 1;
    param_2[1] = uVar3 >> 4 & 1;
    param_2[2] = uVar3 >> 0x10 & 7;
    param_2[3] = uVar3 >> 0x14 & 7;
    uVar3 = *(uint4 *)(iVar1 + 0xc);
    param_2[4] = uVar3 & 3;
    param_2[5] = uVar3 >> 8 & 3;
    uVar3 = *(uint4 *)(iVar2 + 0x200044);
    param_2[6] = uVar3 & 1;
    param_2[7] = uVar3 >> 4 & 1;
    param_2[8] = *(uint4 *)(iVar2 + 0x200088) & 1;
    return 0;
  }
  return 0xe000001;
}
