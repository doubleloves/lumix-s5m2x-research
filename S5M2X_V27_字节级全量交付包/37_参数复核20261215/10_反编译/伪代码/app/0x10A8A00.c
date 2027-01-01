
xunknown8 F_10A8A00(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadead0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadead8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dadeae8 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x2f40) = *(uint4 *)(iVar1 + 0x2f40) & 0xfffffffe | *param_2 & 1;
      *(uint4 *)(iVar1 + 0x2f44) = *(uint2 *)(param_2 + 2) & 0xfff | (param_2[4] & 0x7f) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadead0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadeae0);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
