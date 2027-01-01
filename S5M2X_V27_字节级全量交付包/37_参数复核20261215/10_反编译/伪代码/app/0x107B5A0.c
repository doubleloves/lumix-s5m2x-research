
xunknown8 F_107B5A0(uint4 param_1)

{
  uint4 uVar1;
  code *pcVar2;
  uint4 uVar3;
  int8 iVar4;
  uint4 uVar5;
  
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011dab16a0 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar2 = (code *)func_0x00011ca368dc();
    if (pcVar2 != (code *)0x0) {
      (*pcVar2)(xRam000000011dab16a8);
    }
    return 0xb000001;
  }
  if (param_1 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
    if (param_1 == 1) {
      iVar4 = 1;
      uVar3 = 1;
      uVar5 = 1;
      goto code_r0x00011dab1604;
    }
  }
  iVar4 = 0;
  uVar3 = 0;
code_r0x00011dab1604:
  uVar1 = *(uint4 *)(iRam000000011dab16b0 + iVar4 * 0x2000 + 0x408);
  while( true ) {
    if ((uVar1 & 3) == 3) {
      return 0xb000005;
    }
    uVar3 = uVar3 + 1;
    if (uVar5 < (uVar3 & 0xff)) break;
    uVar1 = *(uint4 *)(iRam000000011dab16b0 + (-(uint8)(uVar3 >> 0x1f) & 0xffffe00000000000 | (uint8)uVar3 << 0xd) +
                      0x408);
  }
  *(xunknown4 *)(iRam000000011dab16b0 + (uint8)param_1 * 0x2000 + 0x400) = 1;
  return 0;
}
