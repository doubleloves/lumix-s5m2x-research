
int4 * F_151940(int4 param_1)

{
  int8 iVar1;
  int4 iVar2;
  int4 *piVar3;
  
  iVar2 = 0;
  piVar3 = piRam000000011cb879b8;
  while (param_1 != *piVar3) {
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 0x49a;
    if (iVar2 == 5) {
      return (int4 *)0x0;
    }
  }
  piVar3 = piRam000000011cb879b8 + (int8)iVar2 * 0x49a;
  if (piVar3 == (int4 *)0x0) {
    return (int4 *)0x0;
  }
  iVar1 = func_0x00011cb7caf0(piVar3[1],piVar3 + 0x494);
  if (iVar1 == 0) {
    return (int4 *)0x0;
  }
  return piVar3 + 0x494;
}
