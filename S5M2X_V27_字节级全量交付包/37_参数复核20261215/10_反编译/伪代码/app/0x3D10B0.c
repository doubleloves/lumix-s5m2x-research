
bool F_3D10B0(void)

{
  uint4 uVar1;
  int4 iVar2;
  
  iVar2 = func_0x00011ce22640();
  if (iVar2 == 1) {
    uVar1 = *puRam000000011ce07108;
  }
  else {
    uVar1 = *puRam000000011ce07110;
  }
  return uVar1 < 0x12 && (1L << ((uint8)uVar1 & 0x3f) & 0x3cf00U) != 0;
}
