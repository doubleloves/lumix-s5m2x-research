
xunknown8 F_108C290(int8 param_1,uint4 *param_2)

{
  uint4 uVar1;
  
  uVar1 = *(uint4 *)(param_1 + 8);
  if ((uVar1 & 1) != *param_2) {
    uVar1 = uVar1 & 0xfffffffe | *param_2 & 1;
    *(uint4 *)(param_1 + 8) = uVar1;
  }
  if ((uVar1 >> 4 & 1) != param_2[1]) {
    uVar1 = uVar1 & 0xffffffe0 | uVar1 & 0xf | (param_2[1] & 1) << 4;
    *(uint4 *)(param_1 + 8) = uVar1;
  }
  if ((uVar1 >> 8 & 1) != param_2[2]) {
    uVar1 = uVar1 & 0xfffffe00 | uVar1 & 0xff | (param_2[2] & 1) << 8;
    *(uint4 *)(param_1 + 8) = uVar1;
  }
  if ((uVar1 >> 0xc & 1) != param_2[3]) {
    uVar1 = uVar1 & 0xffffe000 | uVar1 & 0xfff | (param_2[3] & 1) << 0xc;
    *(uint4 *)(param_1 + 8) = uVar1;
  }
  if ((uVar1 >> 0x10 & 1) != param_2[4]) {
    *(uint4 *)(param_1 + 8) = uVar1 & 0xfffe0000 | uVar1 & 0xffff | (param_2[4] & 1) << 0x10;
  }
  return 0;
}
