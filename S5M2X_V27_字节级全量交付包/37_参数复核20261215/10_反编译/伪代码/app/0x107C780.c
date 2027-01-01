
xunknown8 F_107C780(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab2858 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2860);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab2870 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x4b0) = *param_2 & 0x1ffff;
      *(uint4 *)(iVar1 + 0x4b4) = param_2[1] & 0x1ffff;
      *(uint4 *)(iVar1 + 0x4b8) = param_2[2] & 0x1ffff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab2858 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2868);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
