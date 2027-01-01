
xunknown8 F_107A100(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab01c8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab01d0);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab01e0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x9fc) = (*param_2 & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0xa3c) = (*param_2 & 0x1fff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab01c8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab01d8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
