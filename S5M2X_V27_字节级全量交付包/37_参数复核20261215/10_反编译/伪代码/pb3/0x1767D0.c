
xunknown8 F_1767D0(int8 param_1,uint8 param_2)

{
  int8 iVar1;
  
  iVar1 = *(int8 *)(param_1 + 0x28);
  if ((param_2 < *(uint8 *)(iVar1 + 8)) || (*(uint8 *)(iVar1 + 8) + *(int8 *)(iVar1 + 0x10) <= param_2)) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f952598,0x4c);
    return 2;
  }
  *(uint8 *)(iVar1 + 0x18) = param_2;
  return 0;
}
