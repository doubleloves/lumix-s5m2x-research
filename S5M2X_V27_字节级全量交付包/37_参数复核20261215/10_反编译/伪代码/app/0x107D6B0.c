
xunknown8 F_107D6B0(uint4 param_1,uint1 *param_2)

{
  code *pcVar1;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab3780 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011dab3788);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      *(uint4 *)(iRam000000011dab3798 + (uint8)(param_1 & 0xff) * 0x2000 + 0x38) =
           *param_2 & 1 | (param_2[1] & 1) << 1 | (param_2[2] & 1) << 8 | (param_2[3] & 1) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab3780 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011dab3790);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
