
xunknown8 F_105ECA0(uint8 param_1,int8 param_2,uint4 param_3)

{
  int8 iVar1;
  code *pcVar2;
  uint8 uVar3;
  
  iVar1 = iRam000000011da94dc0;
  if (param_2 == 0) {
    if (((*(uint2 *)*pxRam000000011da94d98 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da94da8,xRam000000011da94da0);
      return 0x6000001;
    }
  }
  else {
    if (param_3 < 0x11) {
      if (param_3 != 0) {
        uVar3 = 0;
        do {
          *(xunknown4 *)(iVar1 + ((param_1 & 0xffffffff) * 0x1000 + (uVar3 & 0xffffffff) + 0x510) * 4) =
               *(xunknown4 *)(param_2 + uVar3 * 4);
          uVar3 = uVar3 + 1;
        } while (uVar3 != (uint8)(param_3 - 1) + 1);
      }
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da94d98 >> 2 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da94db8,0x15a0,xRam000000011da94db0);
      return 0x6000001;
    }
  }
  return 0x6000001;
}
