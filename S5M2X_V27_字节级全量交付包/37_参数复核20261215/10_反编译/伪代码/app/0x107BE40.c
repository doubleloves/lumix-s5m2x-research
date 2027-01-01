
xunknown8 F_107BE40(uint8 param_1,uint8 *param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dab1ec8 + (param_1 & 0xff) * 0x2000;
  *(uint8 *)(iVar1 + 0x460) = *param_2 & 0xfffffffff;
  *(xunknown4 *)(iVar1 + 0x490) = 0;
  return 0;
}
