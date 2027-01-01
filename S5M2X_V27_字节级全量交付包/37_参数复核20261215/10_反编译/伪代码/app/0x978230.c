
xunknown8 F_978230(int4 param_1,xunknown8 *param_2)

{
  int4 iVar1;
  int4 *piVar2;
  
  iVar1 = 0;
  piVar2 = piRam000000011d3b8990;
  do {
    if (*piVar2 == param_1) {
      *param_2 = *(xunknown8 *)(piRam000000011d3b8990 + (int8)iVar1 * 4 + 2);
      return 0;
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 4;
  } while (iVar1 != 0x18);
  *param_2 = xRam000000011d3b8988;
  return 1;
}
