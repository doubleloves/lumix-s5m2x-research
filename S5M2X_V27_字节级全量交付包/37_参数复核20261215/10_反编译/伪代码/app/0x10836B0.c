
void F_10836B0(uint8 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  
  param_1 = param_1 & 0xff;
  iVar2 = iRam000000011dab9750 + param_1 * 0x8000;
  uVar1 = *(uint4 *)(iVar2 + 0x200024) & 0x1100 & *(uint4 *)(iVar2 + 0x200020) & 0x1100;
  *(uint4 *)(iVar2 + 0x200024) = uVar1;
  iVar2 = iRam000000011dab9758 + param_1 * 0x10;
  if (*(int8 *)(iVar2 + 8) != 0) {
    **(uint4 **)(iVar2 + 8) = uVar1;
  }
  iVar2 = param_1 * 0x10;
  if (*(int8 *)(iRam000000011dab9758 + iVar2) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011dab9740. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iRam000000011dab9758 + iVar2))(*(xunknown8 *)(iRam000000011dab9758 + iVar2 + 8));
  return;
}
