
xunknown8 F_107BDF0(uint4 param_1,uint8 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab1eb0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1eb8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dab1ec8 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint8 *)(iVar1 + 0x460) = *param_2 & 0xfffffffff;
      *(xunknown4 *)(iVar1 + 0x490) = 0;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab1eb0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1ec0);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
