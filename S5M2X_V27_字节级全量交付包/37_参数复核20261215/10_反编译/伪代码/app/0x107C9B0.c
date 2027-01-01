
xunknown8 F_107C9B0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab2b18 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2b20);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab2b30 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x5cc) = *param_2 & 1;
      *(uint4 *)(iVar1 + 0x5d4) = (*(uint2 *)(param_2 + 2) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x5e8) = param_2[4] & 1;
      *(uint4 *)(iVar1 + 0x5f4) = (*(uint2 *)(param_2 + 6) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x608) = param_2[8] & 1;
      *(uint4 *)(iVar1 + 0x614) = (*(uint2 *)(param_2 + 10) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x628) = *param_2 & 1;
      *(uint4 *)(iVar1 + 0x634) = (*(uint2 *)(param_2 + 2) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x648) = param_2[4] & 1;
      *(uint4 *)(iVar1 + 0x654) = (*(uint2 *)(param_2 + 6) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x668) = param_2[8] & 1;
      *(uint4 *)(iVar1 + 0x674) = (*(uint2 *)(param_2 + 10) & 0xfff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab2b18 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab2b28);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
