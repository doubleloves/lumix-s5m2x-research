
xunknown8 F_107B960(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab1a50 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1a58);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab1a68 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x444) =
           *param_2 & 1 | (param_2[1] & 1) << 8 | (param_2[2] & 1) << 9 | (param_2[3] & 1) << 0x10 |
           (param_2[4] & 1) << 0x11;
      *(uint4 *)(iVar1 + 0x430) = param_2[5] & 1 | (param_2[6] & 1) << 1;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab1a50 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1a60);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
