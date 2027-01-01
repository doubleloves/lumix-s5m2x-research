
xunknown8 F_108ECB0(int8 param_1,xunknown4 *param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  
  uVar1 = param_2[1];
  uVar2 = param_2[2];
  *(xunknown4 *)(param_1 + 0x80) = *param_2;
  *(uint4 *)(param_1 + 0x88) = uVar1 & 0xffffff;
  *(uint4 *)(param_1 + 0x84) = uVar2 & 0x3fff;
  return 0;
}
