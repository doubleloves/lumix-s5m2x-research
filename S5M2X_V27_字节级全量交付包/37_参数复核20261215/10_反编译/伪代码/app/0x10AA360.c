
xunknown8 F_10AA360(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae0480 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dae0488);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae0498 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x3100) = *param_2 & 1 | (param_2[1] & 1) << 4;
      *(uint4 *)(iVar1 + 0x3104) = *(uint2 *)(param_2 + 2) & 0x3ff | (*(uint2 *)(param_2 + 4) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3108) = param_2[6] & 0xf | (param_2[7] & 0xf) << 4;
      *(uint4 *)(iVar1 + 0x310c) = *(uint2 *)(param_2 + 8) & 0x3ff | (*(uint2 *)(param_2 + 10) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3110) = param_2[0xc] & 0xf | (param_2[0xd] & 0xf) << 4;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae0480 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dae0490);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
