
/* WARNING: Possible PIC construction at 0x00011d02872c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d028730) */

void F_5F26C0(uint4 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  int8 iVar3;
  
  iVar2 = iRam000000011d028740;
  uVar1 = param_1 & 1;
  *(uint1 *)(iRam000000011d028740 + 0xfadc) =
       *(uint1 *)(iRam000000011d028740 + 0xfadc) & 0xf8 |
       *(uint1 *)(iRam000000011d028740 + 0xfadc) & 3 | (uint1)(uVar1 << 2);
  iVar3 = iRam000000011d028748;
  *(uint1 *)(iRam000000011d028748 + 0x5910) =
       *(uint1 *)(iRam000000011d028748 + 0x5910) & 0xf8 |
       *(uint1 *)(iRam000000011d028748 + 0x5910) & 3 | (uint1)(uVar1 << 2);
  if ((param_1 == 1) && (uVar1 = 1, *(char *)(iVar2 + 0xfcb4) == '\x03')) {
    *(xunknown1 *)(iVar2 + 0xfcb4) = 1;
    *(xunknown1 *)(iVar3 + 0x5ae8) = 1;
  }
  else {
    func_0x00011cf81d50(uVar1);
    func_0x00011d022bc0();
  }
  *(xunknown1 *)(iRam000000011cf949a8 + 0x910) = 1;
  return;
}
