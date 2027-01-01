
xunknown8 F_109CAC0(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  code *pcVar5;
  
  if (param_2 == (uint2 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dad2b38 >> 3 & 1) != 0) {
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 != (code *)0x0) {
        (*pcVar5)(xRam000000011dad2b40);
      }
      return 0xe000001;
    }
  }
  else if ((param_1 < 3) && (iVar1 = iRam000000011dad2b48 + ((uint8)param_1 + 0x201) * 0x100, iVar1 != 0)) {
    uVar2 = param_2[1];
    uVar3 = param_2[2];
    uVar4 = param_2[3];
    *(uint4 *)(iVar1 + 8) = *param_2 & 0x7ff;
    *(uint4 *)(iVar1 + 0xc) = uVar2 & 0x1fff;
    *(uint4 *)(iVar1 + 0x10) = uVar3 & 0x7ff;
    *(uint4 *)(iVar1 + 0x14) = uVar4 & 0x1fff;
    return 0;
  }
  return 0xe000001;
}
