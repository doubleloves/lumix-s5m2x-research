
xunknown8 F_107BF20(uint8 param_1,uint8 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dab1fd0 + (param_1 & 0xff) * 0x2000;
  *(uint8 *)(iVar1 + 0x470) = *param_2 & 0xfffffffff;
  *(uint4 *)(iVar1 + 0x498) = (uint4)(uint2)param_2[1];
  *(uint8 *)(iVar1 + 0x478) = param_2[2] & 0xfffffffff;
  *(uint4 *)(iVar1 + 0x4a0) = (uint4)(uint2)param_2[3];
  return 0;
}
