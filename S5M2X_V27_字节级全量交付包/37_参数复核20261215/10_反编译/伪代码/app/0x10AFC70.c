
xunknown8 F_10AFC70(uint4 param_1,uint4 param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if ((param_1 & 0xff) < 2) {
    iVar1 = iRam000000011dae5d00 + (uint8)(param_1 & 0xff) * 0x80000;
    *(uint4 *)(iVar1 + 0x18) = *(uint4 *)(iVar1 + 0x18) & 0xfffffffe | param_2 & 1;
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011dae5cf0 >> 3 & 1) == 0) {
    return 0xf000001;
  }
  pcVar2 = (code *)func_0x00011ca368dc();
  if (pcVar2 != (code *)0x0) {
    (*pcVar2)(xRam000000011dae5cf8);
  }
  return 0xf000001;
}
