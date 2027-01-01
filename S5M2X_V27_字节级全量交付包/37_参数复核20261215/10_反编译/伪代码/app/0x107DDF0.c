
xunknown8 F_107DDF0(uint4 param_1,uint8 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab3eb8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab3ec0);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dab3ed0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint8 *)(iVar1 + 0x70) = *param_2 & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x9c) = (uint4)(uint2)param_2[1];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab3eb8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab3ec8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
