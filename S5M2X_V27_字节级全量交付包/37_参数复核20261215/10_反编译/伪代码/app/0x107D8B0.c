
xunknown8 F_107D8B0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab39c8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab39d0);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab39e0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0xa0) =
           *(uint4 *)(iVar1 + 0xa0) & 0xffbe0000 | *(uint4 *)(iVar1 + 0xa0) & 0xffff | (*param_2 & 1) << 0x10 |
           0x300000;
      *(uint4 *)(iVar1 + 0xdc) = param_2[1] & 1 | (param_2[2] & 3) << 4;
      *(uint4 *)(iVar1 + 0x24) = *(uint2 *)(param_2 + 4) & 0x3fff;
      if (*(uint4 **)(param_2 + 8) != (uint4 *)0x0) {
        *(uint4 *)(iVar1 + 0x14c) = **(uint4 **)(param_2 + 8) & 0x1ffff;
        *(uint4 *)(iVar1 + 0x170) = *(uint4 *)(*(int8 *)(param_2 + 8) + 4) & 0x1ffff;
      }
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab39c8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab39d8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
