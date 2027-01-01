
xunknown8 F_10AFED0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae5fa0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dae5fa8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae5fb8 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x8004) =
           *(uint4 *)(iVar1 + 0x8004) & 0xffffffe0 | *(uint4 *)(iVar1 + 0x8004) & 0xf | (*param_2 & 1) << 4;
      *(uint4 *)(iVar1 + 0x8404) = *(uint4 *)(iVar1 + 0x8404) & 0xffffc000 | *(uint2 *)(param_2 + 0x324) & 0x3fff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae5fa0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dae5fb0);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
