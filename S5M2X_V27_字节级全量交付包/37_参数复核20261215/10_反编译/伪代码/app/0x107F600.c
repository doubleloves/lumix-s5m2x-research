
xunknown8 F_107F600(uint4 param_1,int4 *param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  code *pcVar3;
  int4 iVar4;
  
  if (param_2 == (int4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab56f8 >> 3 & 1) != 0) {
      pcVar3 = (code *)func_0x00011ca368dc();
      if (pcVar3 != (code *)0x0) {
        (*pcVar3)(xRam000000011dab5700);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 3) {
    iVar4 = 0;
    do {
      if ((*(uint4 *)(iRam000000011dab5708 + ((uint8)param_1 * 0x80 + (int8)iVar4 + 0x202a) * 0x100) & 3) != 2) {
        return 0xe000005;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 != 4);
    uVar2 = *param_2 == 1 | 2;
    if (param_2[1] != 1) {
      uVar2 = (uint4)(*param_2 == 1);
    }
    uVar1 = uVar2 | 4;
    if (param_2[2] != 1) {
      uVar1 = uVar2;
    }
    uVar2 = uVar1 | 8;
    if (param_2[3] != 1) {
      uVar2 = uVar1;
    }
    *(uint4 *)(iRam000000011dab5708 + (uint8)param_1 * 0x8000 + 0x20003c) = uVar2;
    return 0;
  }
  return 0xe000001;
}
