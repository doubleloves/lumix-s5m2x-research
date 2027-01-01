
xunknown8 F_108C320(int8 param_1,uint4 *param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  
  uVar3 = *(uint4 *)(param_1 + 0x20);
  *(uint4 *)(param_1 + 0xc) = (param_2[1] & 0x3fff) << 0x10 | *param_2 & 0x3fff;
  *(uint4 *)(param_1 + 0x10) = (param_2[3] & 0x3fff) << 0x10 | param_2[2] & 0x3fff;
  *(uint4 *)(param_1 + 0x1c) = (uint4)(uint1)param_2[4];
  uVar1 = uVar3 & 0xffffff | ((uint1)param_2[6] & 3) << 0x18;
  uVar2 = uVar3 & 0xfc000000 | uVar1 | 0x10000000;
  if (param_2[5] == 1) {
    uVar2 = uVar3 & 0xec000000 | uVar1;
  }
  *(uint4 *)(param_1 + 0x20) = uVar2;
  return 0;
}
