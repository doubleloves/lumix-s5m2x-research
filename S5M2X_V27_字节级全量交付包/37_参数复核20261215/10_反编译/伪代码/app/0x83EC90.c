
xunknown8 F_83EC90(xunknown8 param_1,xunknown8 *param_2)

{
  int4 iVar1;
  int4 iVar2;
  int4 *piVar3;
  
  iVar1 = F_83CCF0();
  iVar2 = 0;
  piVar3 = piRam000000011d3b8990;
  do {
    if (*piVar3 == iVar1) {
      *param_2 = *(xunknown8 *)(piRam000000011d3b8990 + (int8)iVar2 * 4 + 2);
      return 0;
    }
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 4;
  } while (iVar2 != 0x18);
  *param_2 = xRam000000011d3b8988;
  return 1;
}
