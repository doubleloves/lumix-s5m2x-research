
xunknown8 F_107F710(uint4 param_1,int4 *param_2)

{
  code *pcVar1;
  uint4 uVar2;
  int4 iVar3;
  uint4 uVar4;
  
  if (param_2 == (int4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab5838 >> 3 & 1) == 0) {
      return 0xe000001;
    }
    pcVar1 = (code *)func_0x00011ca368dc();
    if (pcVar1 != (code *)0x0) {
      (*pcVar1)(xRam000000011dab5840);
    }
    return 0xe000001;
  }
  if (2 < param_1) {
    return 0xe000001;
  }
  iVar3 = 0;
  do {
    if ((*(uint4 *)(iRam000000011dab5848 + ((uint8)param_1 * 0x80 + (int8)iVar3 + 0x202a) * 0x100) & 3) != 2) {
      return 0xe000005;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 4);
  iVar3 = 0;
  uVar2 = (uint4)(*param_2 == 1);
  uVar4 = uVar2;
  if (param_2[1] == 1) {
    uVar4 = uVar2 | 2;
    uVar2 = 1;
  }
  if (param_2[2] == 1) {
    uVar4 = uVar4 | 4;
    if (param_2[3] == 1) goto code_r0x00011dab581c;
  }
  else if (param_2[3] == 1) {
code_r0x00011dab581c:
    uVar4 = uVar4 | 8;
  }
  else if (uVar2 == 0) goto code_r0x00011dab57a8;
  iVar3 = uVar4 << 0x10;
code_r0x00011dab57a8:
  *(int4 *)(iRam000000011dab5848 + (uint8)param_1 * 0x8000 + 0x200040) = iVar3;
  return 0;
}
