
bool F_38AA80(void)

{
  uint2 uVar1;
  int8 iVar2;
  int8 iVar3;
  uint2 uVar4;
  
  iVar3 = iRam000000011cdc0b60;
  iVar2 = iRam000000011cdc0b48;
  if (*(int4 *)(iRam000000011cdc0b48 + 0x6f0) != 2) {
    return true;
  }
  uVar4 = *(uint2 *)(iRam000000011cdc0b50 + 0x5c22);
  func_0x00011d3c1440(*(int8 *)(iRam000000011cdc0b60 + 0xc0) != 0,xRam000000011cdc0b58,0xcf7);
  if (*(int8 *)(iVar3 + 0xc0) == 0) {
    uVar1 = *(uint2 *)(iVar2 + 0x726);
  }
  else {
    uVar1 = *(uint2 *)(*(int8 *)(iVar3 + 0xc0) + 0x6278);
  }
  if (*(uint2 *)(iRam000000011cdc0b50 + 0x5c22) < uVar1) {
    uVar4 = func_0x00011cd8cac0(*(uint2 *)(iRam000000011cdc0b68 + 0x144a) + 0x100);
  }
  return uVar1 <= uVar4;
}
