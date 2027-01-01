
void F_10CC780(void)

{
  int4 iVar1;
  
  if (*(int4 *)(iRam000000011db027f8 + 0x1000) == 0) {
    iVar1 = *(int4 *)(iRam000000011db027f8 + 0x1004);
  }
  else {
    *(int4 *)(iRam000000011db027f8 + 0x1000) = *(int4 *)(iRam000000011db027f8 + 0x1000);
    func_0x00011db066f0();
    iVar1 = *(int4 *)(iRam000000011db027f8 + 0x1004);
  }
  if (iVar1 != 0) {
    *(int4 *)(iRam000000011db027f8 + 0x1004) = iVar1;
    func_0x00011db06720();
  }
  if (*(int4 *)(iRam000000011db027f8 + 0x1010) != 0) {
    *(int4 *)(iRam000000011db027f8 + 0x1010) = *(int4 *)(iRam000000011db027f8 + 0x1010);
  }
  if (*(int4 *)(iRam000000011db027f8 + 0x1018) != 0) {
    *(int4 *)(iRam000000011db027f8 + 0x1018) = *(int4 *)(iRam000000011db027f8 + 0x1018);
  }
  if (*(int4 *)(iRam000000011db027f8 + 0x101c) != 0) {
    *(int4 *)(iRam000000011db027f8 + 0x101c) = *(int4 *)(iRam000000011db027f8 + 0x101c);
  }
  return;
}
