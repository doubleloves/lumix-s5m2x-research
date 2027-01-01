
xunknown8 F_107C880(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab2988 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2990);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab29a0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x4bc) = *param_2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x4c0) = param_2[1] & 0x7ff;
      *(uint4 *)(iVar1 + 0x4c4) = param_2[2] & 0x7ff;
      *(uint4 *)(iVar1 + 0x4c8) = (uint4)param_2[3];
      *(uint4 *)(iVar1 + 0x4cc) = (uint4)param_2[4];
      *(uint4 *)(iVar1 + 0x4d0) = (uint4)param_2[5];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab2988 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2998);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
