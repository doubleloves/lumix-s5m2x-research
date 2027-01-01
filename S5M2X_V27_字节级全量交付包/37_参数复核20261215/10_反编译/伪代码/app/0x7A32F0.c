
bool F_7A32F0(int4 param_1,char param_2,uint4 param_3,int4 param_4,xunknown8 param_5,xunknown8 param_6)

{
  bool bVar1;
  int4 iVar2;
  int4 *piVar3;
  
  iVar2 = *piRam000000011d1d93b8;
  piVar3 = piRam000000011d1d93b8;
  do {
    if (iVar2 == 0xffff) {
      func_0x00011d3c1440(0,xRam000000011d1d93c0,0x3b6);
code_r0x00011d1d934c:
      func_0x00011d1d53d0(param_6);
      return false;
    }
    if (param_1 == iVar2) {
      if ((param_2 != '\0' && param_3 < 0xffffff) && (bVar1 = param_4 - 1U < 0xc800, piVar3 != (int4 *)0x0 && bVar1))
      {
        piVar3[1] = param_3;
        piVar3[2] = param_4;
        *(xunknown8 *)(piVar3 + 4) = param_5;
        *(xunknown8 *)(piVar3 + 8) = param_6;
        F_7A27C0(piVar3);
        return piVar3 != (int4 *)0x0 && bVar1;
      }
      goto code_r0x00011d1d934c;
    }
    piVar3 = piVar3 + 10;
    iVar2 = *piVar3;
  } while( true );
}
