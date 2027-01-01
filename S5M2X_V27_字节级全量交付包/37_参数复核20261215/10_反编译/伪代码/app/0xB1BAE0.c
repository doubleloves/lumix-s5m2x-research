
void F_B1BAE0(uint8 param_1)

{
  int8 iVar1;
  
  iVar1 = *piRam000000011d551b40;
  while( true ) {
    func_0x00011d56b170(iVar1 + ((param_1 & 0xffffffff) + 0x94) * 4,0xffffffff);
    if (*(int4 *)(iVar1 + 0x2a0) == 1) break;
    func_0x00011d564b10(*(xunknown8 *)(iVar1 + ((param_1 & 0xffffffff) + 2) * 8 + 8),0,0);
  }
  func_0x00011ca36d04();
  return;
}
