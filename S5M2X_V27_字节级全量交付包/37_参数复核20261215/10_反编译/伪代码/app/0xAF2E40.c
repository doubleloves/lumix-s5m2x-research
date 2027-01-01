
xunknown8 F_AF2E40(uint4 param_1,uint1 param_2)

{
  code *pcVar1;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 3) {
    if (param_2 < 8) {
      *(xunknown4 *)(iRam000000011d528f28 + ((uint8)param_1 * 0x20 + (uint8)param_2 + 2) * 0x80 + 8) = 1;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011d528f10 >> 3 & 1) != 0) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011d528f20,param_2);
      return 0x5001;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d528f10 >> 3 & 1) != 0) &&
          (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011d528f18,(uint8)param_1);
  }
  return 0x5001;
}
