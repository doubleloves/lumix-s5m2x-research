
uint1 F_5E6520(void)

{
  int8 iVar1;
  char cVar2;
  uint1 uVar3;
  int4 iVar4;
  
  if (((((*(char *)(iRam000000011d01c5d8 + 0x5c22) == '\x01') || (*(char *)(iRam000000011d01c5d8 + 0xddc) == '\x03'))
       || ((iVar4 = func_0x00011d014910(), iVar4 == 3 && (cVar2 = func_0x00011d035510(), cVar2 != '\0')))) ||
      (((iVar1 = iRam000000011d01c5d8, (*(int2 *)(iRam000000011d01c5d8 + 0x4ef8) - 0x900U & 0xfeff) == 0 ||
        ((*(uint1 *)(iRam000000011d01c5d8 + 0x58fd) >> 2 & 1) != 0)) || (cVar2 = func_0x00011d06c330(), cVar2 != '\0')
       ))) || (cVar2 = func_0x00011d06bcc0(*(xunknown1 *)(iVar1 + 0xdd0),*(uint1 *)(iVar1 + 0x58fd) >> 2 & 1),
              cVar2 != '\0')) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x00011d033ea0();
    uVar3 = uVar3 ^ 1;
  }
  return uVar3;
}
