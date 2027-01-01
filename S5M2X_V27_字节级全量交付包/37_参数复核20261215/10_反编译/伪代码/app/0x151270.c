
int4 * F_151270(int4 param_1)

{
  int4 *piVar1;
  uint4 uVar2;
  int8 iVar3;
  int4 iVar4;
  uint4 uVar5;
  int4 *piVar6;
  xunknown1 axStack_80 [128];
  
  iVar4 = 0;
  piVar6 = piRam000000011cb87388;
  while (param_1 != *piVar6) {
    iVar4 = iVar4 + 1;
    piVar6 = piVar6 + 0x49a;
    if (iVar4 == 5) {
      return (int4 *)0x0;
    }
  }
  piVar6 = piRam000000011cb87388 + (int8)iVar4 * 0x49a;
  if (piVar6 == (int4 *)0x0) {
    return (int4 *)0x0;
  }
  piVar1 = piVar6 + 0x474;
  iVar3 = F_141050(piVar6[1],piVar1);
  if (iVar3 == 0) {
    return (int4 *)0x0;
  }
  iVar3 = F_141050(piVar6[1],axStack_80);
  if (iVar3 == 0) {
    return (int4 *)0x0;
  }
  uVar2 = piVar6[1];
  if (0x1fff < uVar2) {
    return piVar1;
  }
  if (*(int4 *)(iVar3 + 0x48) != 1) {
    return piVar1;
  }
  if (((uVar2 & 0xffffffdf) - 0x58 < 2 || (uVar2 == 0x87 || uVar2 == 0x88)) || *(int4 *)(iVar3 + 0x14) == 1) {
    return piVar1;
  }
  uVar5 = (uint4)(((uint8)(uint4)(*(int4 *)(iVar3 + 0x5c) * 96000000) * (uint8)(uint4)piVar6[0x497]) / 100);
  uVar2 = *(uint4 *)(iVar3 + 0x4c);
  if (uVar5 <= *(uint4 *)(iVar3 + 0x4c)) {
    uVar2 = uVar5;
  }
  piVar6[0x487] = uVar2;
  iVar4 = 0;
  if ((uint8)*(uint4 *)(iVar3 + 0x4c) != 0) {
    iVar4 = (int4)(((uint8)uVar2 * (uint8)*(uint4 *)(iVar3 + 0x18)) / (uint8)*(uint4 *)(iVar3 + 0x4c));
  }
  piVar6[0x47a] = iVar4;
  return piVar1;
}
