
xunknown8 F_1050390(uint4 param_1,uint4 param_2,uint4 param_3)

{
  code *pcVar1;
  
  if ((param_2 & 0xff) < 5) {
    if ((param_1 & 0xff) < 3) {
      *(uint4 *)(iRam000000011da86470 + (uint8)(param_1 & 0xff) * 0x1000 + 0x848) = param_2 & 7 | (param_3 & 1) << 4;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da86458 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011da86468);
      return 0x2000001;
    }
  }
  else if (((*(uint2 *)*pxRam000000011da86458 >> 3 & 1) != 0) &&
          (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011da86460);
  }
  return 0x2000001;
}
