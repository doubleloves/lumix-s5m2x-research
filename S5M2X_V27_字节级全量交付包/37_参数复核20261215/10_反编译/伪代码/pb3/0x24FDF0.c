
int8 F_24FDF0(int8 param_1,uint8 param_2)

{
  int4 iVar1;
  int4 iVar2;
  int8 iVar3;
  
  if (*(int8 *)(param_1 + 0x10) == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f98a748,0x35);
    return 0;
  }
  iVar3 = *(int8 *)(*(int8 *)(param_1 + 0x10) + 0x28);
  if (iVar3 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f98f640,0xab);
    return 0;
  }
  if ((uint8)*(uint4 *)(iVar3 + 0x20) + *(uint8 *)(iVar3 + 0x18) < param_2 || param_2 < *(uint8 *)(iVar3 + 0x18)) {
    return -1;
  }
  if (iVar3 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f98f578,0x9d);
    return 0;
  }
  iVar2 = (int4)param_2 - (int4)*(uint8 *)(iVar3 + 0x10);
  iVar1 = *(uint4 *)(iVar3 + 0x20) + iVar2;
  if (*(uint8 *)(iVar3 + 0x10) <= param_2) {
    iVar1 = iVar2;
  }
  return (int8)iVar1;
}
