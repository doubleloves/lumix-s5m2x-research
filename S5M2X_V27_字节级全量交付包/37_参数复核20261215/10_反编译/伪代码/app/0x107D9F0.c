
xunknown8 F_107D9F0(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab3ab8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab3ac0);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab3ad0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x14c) = *param_2 & 0x1ffff;
      *(uint4 *)(iVar1 + 0x170) = param_2[1] & 0x1ffff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab3ab8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab3ac8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
