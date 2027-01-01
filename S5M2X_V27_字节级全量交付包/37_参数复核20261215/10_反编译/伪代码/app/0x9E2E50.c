
int2 * F_9E2E50(int2 param_1,char param_2)

{
  uint8 uVar1;
  uint4 uVar2;
  int2 *piVar3;
  
  uVar2 = 0;
  piVar3 = piRam000000011d418ec8;
  while (*piVar3 != param_1) {
    uVar2 = uVar2 + 1;
    piVar3 = piVar3 + 0x31;
    if (uVar2 == 0x20) {
      return (int2 *)0x0;
    }
  }
  uVar1 = (uint8)uVar2;
  if (param_2 == '\0') {
    return piRam000000011d418ec8 + uVar1 * 0x31 + 1;
  }
  if (param_2 == '\x01') {
    return piRam000000011d418ec8 + uVar1 * 0x31 + 0x11;
  }
  return piRam000000011d418ec8 + uVar1 * 0x31 + 0x21;
}
