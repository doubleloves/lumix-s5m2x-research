
xunknown4 F_83CCF0(int8 param_1)

{
  uint4 uVar1;
  
  uVar1 = 0;
  if (param_1 != 0) {
    uVar1 = *(uint4 *)(param_1 + 0x1c);
  }
  return *(xunknown4 *)(iRam000000011d272d10 + (uint8)uVar1 * 4);
}
