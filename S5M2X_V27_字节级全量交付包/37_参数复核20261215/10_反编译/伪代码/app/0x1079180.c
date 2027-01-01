
xunknown8 F_1079180(uint8 param_1,xunknown8 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011daaf210 + (param_1 & 0xff) * 0x2000;
  *(xunknown8 *)(iVar1 + 0x870) = *param_2;
  *(uint4 *)(iVar1 + 0x8c0) = (uint4)*(uint2 *)(param_2 + 2);
  *(xunknown8 *)(iVar1 + 0x878) = param_2[1];
  *(uint4 *)(iVar1 + 0x8c8) = (uint4)*(uint2 *)((int8)param_2 + 0x12);
  return 0;
}
