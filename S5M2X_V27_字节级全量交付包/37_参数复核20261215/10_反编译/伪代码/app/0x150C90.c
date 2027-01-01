
int4 * F_150C90(int4 param_1)

{
  int8 iVar1;
  int4 iVar2;
  int4 *piVar3;
  
  iVar2 = 0;
  piVar3 = piRam000000011cb86d00;
  while (param_1 != *piVar3) {
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 0x49a;
    if (iVar2 == 5) {
      return (int4 *)0x0;
    }
  }
  piVar3 = piRam000000011cb86d00 + (int8)iVar2 * 0x49a;
  if (piVar3 == (int4 *)0x0) {
    return (int4 *)0x0;
  }
  iVar1 = func_0x00011cb6e7a0(piVar3[1],piVar3 + 2);
  if (iVar1 == 0) {
    return (int4 *)0x0;
  }
  return piVar3 + 2;
}
