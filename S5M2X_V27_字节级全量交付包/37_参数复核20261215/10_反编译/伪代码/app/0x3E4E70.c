
void F_3E4E70(uint1 param_1,xunknown1 param_2)

{
  uint1 uVar1;
  uint4 uVar2;
  uint1 *puVar3;
  
  puVar3 = puRam000000011ce1aec0;
  func_0x00011ce3f3c0(1,xRam000000011ce1aec8,param_1,param_2,*puRam000000011ce1aec0);
  uVar1 = *puVar3;
  *(uint1 *)(iRam000000011ce17ef0 + 4) = uVar1;
  puVar3 = puRam000000011ce17ef8;
  *puRam000000011ce17ef8 = param_1;
  *pxRam000000011ce17f00 = param_2;
  if (uVar1 == 0) {
    func_0x00011ce17480();
    uVar2 = *puVar3 | 0x8000;
    F_3DFE80(0x310,uVar2);
    F_3DFE80(0x314,uVar2);
    F_3DFE80(0x318,uVar2);
    F_3DFE80(0x31c,uVar2);
    *puRam000000011ce17f08 = 0;
    return;
  }
  uVar2 = param_1 | 0x8000;
  F_3DFE80(0x310,uVar2);
  F_3DFE80(0x314,uVar2);
  F_3DFE80(0x318,uVar2);
  F_3DFE80(0x31c,uVar2);
  if (*puRam000000011ce17f08 == 0) {
    func_0x00011ce17640();
    *puRam000000011ce17f08 = (uint2)uVar1;
    return;
  }
  *puRam000000011ce17f08 = (uint2)uVar1;
  return;
}
