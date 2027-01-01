
xunknown8 F_1089AC0(int8 param_1,uint4 *param_2)

{
  uint4 uVar1;
  xunknown4 xVar2;
  
  xVar2 = 0;
  uVar1 = *(uint4 *)(param_1 + 4);
  if ((*param_2 >> 4 & 1) != 0) {
    xVar2 = 0x10;
    uVar1 = uVar1 | 0x10;
  }
  if ((param_2[1] >> 4 & 1) != 0) {
    xVar2 = 0x10;
    uVar1 = uVar1 & 0xffffffef;
  }
  *(xunknown4 *)(param_1 + 8) = xVar2;
  *(uint4 *)(param_1 + 4) = uVar1;
  return 0;
}
