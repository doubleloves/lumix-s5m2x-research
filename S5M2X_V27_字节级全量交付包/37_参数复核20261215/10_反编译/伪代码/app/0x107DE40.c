
xunknown8 F_107DE40(uint8 param_1,uint8 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dab3ed0 + (param_1 & 0xff) * 0x2000;
  *(uint8 *)(iVar1 + 0x70) = *param_2 & 0xfffffffff;
  *(uint4 *)(iVar1 + 0x9c) = (uint4)(uint2)param_2[1];
  return 0;
}
