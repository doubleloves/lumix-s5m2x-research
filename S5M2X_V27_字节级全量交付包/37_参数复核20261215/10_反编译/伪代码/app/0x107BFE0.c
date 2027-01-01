
xunknown8 F_107BFE0(uint4 param_1)

{
  int8 iVar1;
  code *pcVar2;
  
  if ((param_1 & 0xff) < 3) {
    iVar1 = iRam000000011dab2070 + (uint8)(param_1 & 0xff) * 0x2000;
    *(uint4 *)(iVar1 + 0x4ac) = *(uint4 *)(iVar1 + 0x4ac) & 0xfffffffe;
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011dab2060 >> 3 & 1) == 0) {
    return 0xb000001;
  }
  pcVar2 = (code *)func_0x00011ca368dc();
  if (pcVar2 != (code *)0x0) {
    (*pcVar2)(xRam000000011dab2068);
  }
  return 0xb000001;
}
