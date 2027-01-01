
xunknown8 F_108E950(int8 param_1,uint4 *param_2)

{
  uint4 uVar1;
  
  if (*param_2 == 2) {
    uVar1 = 1;
  }
  else {
    uVar1 = *param_2 & 3;
  }
  *(uint4 *)(param_1 + 0x10) = uVar1 | ((uint1)param_2[1] & 7) << 4 | (param_2[2] & 1) << 8;
  *(uint4 *)(param_1 + 0x84) = param_2[3] & 3;
  *(uint4 *)(param_1 + 8) = param_2[4] & 1;
  *(uint4 *)(param_1 + 0x80) = param_2[5];
  return 0;
}
