
void F_1004CD0(uint4 param_1,uint4 param_2,uint4 param_3,char param_4)

{
  int8 iVar1;
  int8 iVar2;
  
  if (param_1 < 0xd) {
    iVar1 = iRam000000011da3ad20 + (uint8)param_1 * 0x80;
    iVar2 = *(int8 *)(iVar1 + 0x38);
    if ((iVar2 != 0) && (param_2 < *(uint2 *)(iVar1 + 0x34) && param_3 < 0x16)) {
      if (param_4 != '\0') {
        param_3 = 0xd;
      }
      *(uint4 *)(iVar2 + (uint8)param_2 * 4) = param_3;
      return;
    }
  }
  return;
}
