
xunknown8 F_105D250(uint8 param_1,uint8 param_2,xunknown8 *param_3)

{
  int8 iVar1;
  int8 iVar2;
  code *pcVar3;
  
  iVar2 = iRam000000011da932e0;
  if (param_3 != (xunknown8 *)0x0) {
    iVar1 = (param_1 & 0xffffffff) * 0x800 + (param_2 & 0xffffffff);
    *(xunknown8 *)(iRam000000011da932e0 + (iVar1 + 0x42) * 8) = *param_3;
    *(xunknown8 *)(iVar2 + (iVar1 + 0x46) * 8) = param_3[1];
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011da932d0 >> 3 & 1) == 0) {
    return 0x6000001;
  }
  pcVar3 = (code *)func_0x00011ca368dc();
  if (pcVar3 != (code *)0x0) {
    (*pcVar3)(xRam000000011da932d8);
  }
  return 0x6000001;
}
