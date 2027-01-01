
xunknown8 F_10786B0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daae7b8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daae7c0);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daae7d0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x838) =
           *param_2 & 1 | (param_2[1] & 1) << 1 | (param_2[2] & 1) << 3 | (param_2[3] & 1) << 4 |
           (param_2[6] & 1) << 8 | (param_2[7] & 1) << 9 | (param_2[8] & 1) << 0x10 | (param_2[9] & 1) << 0x11;
      *(uint4 *)(iVar1 + 0x83c) = param_2[4] & 1 | (param_2[5] & 1) << 1;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daae7b8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daae7c8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
