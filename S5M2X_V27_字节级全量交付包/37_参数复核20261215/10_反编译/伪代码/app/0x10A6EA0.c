
xunknown8 F_10A6EA0(uint4 param_1,uint1 *param_2)

{
  code *pcVar1;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadcf68 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011dadcf70);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      *(uint4 *)(iRam000000011dadcf80 + (uint8)(param_1 & 0xff) * 0x80000 + 0x2220) =
           *param_2 & 1 | (param_2[1] & 0xf) << 4 | (param_2[2] & 1) << 0xc;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadcf68 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011dadcf78);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
