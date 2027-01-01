
xunknown8 F_107F3D0(uint4 param_1,uint4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  
  if (param_1 < 3) {
    iVar1 = iRam000000011dab5410 + (uint8)param_1 * 0x8000 + 0x200000;
    uVar2 = *(uint4 *)(iVar1 + 8);
    *(uint4 *)(iVar1 + 8) = uVar2 & 0xffffffe0 | uVar2 & 0xf | (param_2 & 1) << 4;
    return 0;
  }
  return 0xe000001;
}
