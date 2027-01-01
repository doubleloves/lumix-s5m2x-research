
xunknown8 F_10A0590(uint4 param_1,unkuint3 *param_2)

{
  code *pcVar1;
  
  if (param_2 == (unkuint3 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dad6658 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011dad6660);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      *(uint4 *)(iRam000000011dad6670 + (uint8)(param_1 & 0xff) * 0x80000 + 0xd8) = (uint4)*param_2;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dad6658 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011dad6668);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
