
xunknown8 F_10A00D0(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  code *pcVar3;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dad61a0 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dad61a8);
      return 0xf000001;
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      uVar2 = param_2[2];
      iVar1 = iRam000000011dad61b0 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x48) = *param_2 & 0x7ff | (param_2[1] & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x4c) = uVar2 & 0x7ff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dad61a0 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dad61b8);
    }
  }
  return 0xf000001;
}
