
xunknown8 F_107CC20(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab2cd8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2ce0);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab2cf0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x6b0) = *(uint4 *)(iVar1 + 0x6b0) & 0xfffffffe | *param_2 & 1;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab2cd8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2ce8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
