
xunknown8 F_107B840(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab1940 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1948);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab1958 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x434) = *param_2 & 0xf | (param_2[1] & 7) << 4 | (param_2[2] & 0xf) << 8;
      *(uint4 *)(iVar1 + 0x43c) =
           (param_2[5] & 0xf) << 0x18 |
           param_2[3] & 0xf | (param_2[4] & 7) << 4 | (param_2[6] & 0xf) << 8 | (param_2[7] & 7) << 0xc |
           (uint4)param_2[8] << 0x1c;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab1940 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1950);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
