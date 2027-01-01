
uint8 F_434F20(uint2 param_1)

{
  uint8 uVar1;
  uint4 uVar2;
  uint2 *puVar3;
  uint4 uVar4;
  uint4 uVar5;
  
  uVar1 = 0;
  uVar2 = 0x1a;
  puVar3 = puRam000000011ce6afc8;
  uVar5 = 0x1a;
  while( true ) {
    uVar4 = uVar2 >> 1;
    if (*puVar3 < param_1) {
      uVar2 = uVar4 + 1;
      uVar1 = (uint8)uVar4;
      uVar4 = uVar5;
      if (param_1 <= **(uint2 **)(iRam000000011ce6afd0 + (uint8)uVar2 * 0x18 + 0x10)) {
        return uVar1;
      }
    }
    else {
      if (**(uint2 **)(iRam000000011ce6afd0 + (uint8)(uVar4 - 1) * 0x18 + 0x10) <= param_1) {
        return (uint8)(uVar4 - 1);
      }
      uVar2 = (int4)uVar1 + 1;
    }
    if (uVar4 <= uVar2) break;
    uVar2 = (int4)uVar1 + uVar4;
    puVar3 = *(uint2 **)(iRam000000011ce6afd0 + (uint8)(uVar2 >> 1) * 0x18 + 0x10);
    uVar5 = uVar4;
  }
  return uVar1;
}
