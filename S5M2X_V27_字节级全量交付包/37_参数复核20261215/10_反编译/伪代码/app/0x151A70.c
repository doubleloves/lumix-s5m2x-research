
xunknown8 F_151A70(int4 param_1,int4 *param_2)

{
  xunknown4 xVar1;
  int4 iVar2;
  int4 *piVar3;
  
  xVar1 = *pxRam000000011cb87b10;
  func_0x00011ca3665c(xVar1);
  if (param_2 != (int4 *)0x0) {
    iVar2 = 0;
    piVar3 = piRam000000011cb87b18;
    do {
      if (param_1 == *piVar3) {
        piVar3 = piRam000000011cb87b18 + (int8)iVar2 * 0x49a;
        if (piVar3 != (int4 *)0x0) {
          piVar3[0x498] = *param_2;
          *(xunknown2 *)(piVar3 + 0x499) = 1;
          func_0x00011ca36c3c(xVar1);
          return 0;
        }
        break;
      }
      iVar2 = iVar2 + 1;
      piVar3 = piVar3 + 0x49a;
    } while (iVar2 != 5);
  }
  func_0x00011ca36c3c(xVar1);
  return 0xffffffff;
}
