
uint1 F_379680(void)

{
  uint1 uVar1;
  
  uVar1 = 0;
  if (*(int4 *)(iRam000000011cdaf6c0 + 0x175c) - 1U < 2) {
    uVar1 = *(uint1 *)(iRam000000011cdaf6c0 + 0xd18) ^ 1;
  }
  if (*(char *)(iRam000000011cdaf6c8 + 0x23a) != '\0') {
    uVar1 = 1;
  }
  return uVar1;
}
