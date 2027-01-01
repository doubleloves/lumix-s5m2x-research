
xunknown8 F_1079090(uint8 param_1,xunknown8 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011daaf120 + (param_1 & 0xff) * 0x2000;
  *(xunknown8 *)(iVar1 + 0x860) = *param_2;
  *(xunknown8 *)(iVar1 + 0x868) = param_2[1];
  *(uint4 *)(iVar1 + 0x8b8) = *(uint4 *)(iVar1 + 0x8b8) & 0xffffccff;
  return 0;
}
