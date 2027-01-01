
void F_1004D30(uint4 param_1,uint4 param_2)

{
  int8 iVar1;
  
  if (param_1 < 0xd) {
    iVar1 = iRam000000011da3ad78 + (uint8)param_1 * 0x80;
    if ((*(int8 *)(iVar1 + 0x38) != 0) && (param_2 < *(uint2 *)(iVar1 + 0x34))) {
      if (*(code **)(iVar1 + 0x60) != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00011da3ad70. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(iVar1 + 0x60))(param_1,*(xunknown4 *)(*(int8 *)(iVar1 + 0x38) + (uint8)param_2 * 4));
        return;
      }
    }
  }
  return;
}
