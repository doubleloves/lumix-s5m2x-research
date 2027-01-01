
int4 F_150AA0(int4 param_1)

{
  xunknown4 xVar1;
  int4 iVar2;
  int4 *piVar3;
  int4 iVar4;
  int4 *piVar5;
  int4 iVar6;
  int4 *piVar7;
  
  xVar1 = *pxRam000000011cb86bc8;
  func_0x00011ca3665c(xVar1);
  piVar3 = piRam000000011cb86bd8;
  piVar5 = piRam000000011cb86bd0;
  iVar4 = 0;
  piVar7 = piRam000000011cb86bd0;
  do {
    if (*piVar7 == 0) {
      iVar6 = *piRam000000011cb86bd8;
      piRam000000011cb86bd0[(int8)iVar4 * 0x49a] = iVar6;
      *piVar3 = iVar6 + 1;
      if (iVar6 + 1 == 0x7fffffff) {
        iVar6 = 0x7ffffffe;
        *piVar3 = 1;
      }
      else if (iVar6 == -2) break;
      piVar7 = piRam000000011cb86be0;
      iVar4 = 0;
      goto code_r0x00011cb86b4c;
    }
    iVar4 = iVar4 + 1;
    piVar7 = piVar7 + 0x49a;
  } while (iVar4 != 5);
  func_0x00011ca36c3c(xVar1);
  return -2;
  while( true ) {
    iVar4 = iVar4 + 1;
    piVar5 = piVar5 + 0x49a;
    if (iVar4 == 5) break;
code_r0x00011cb86b4c:
    iVar2 = *piVar5;
    if (iVar2 == iVar6) {
      piVar5 = piRam000000011cb86bd0 + (int8)iVar4 * 0x49a;
      if (piVar5 != (int4 *)0x0) {
        *(xunknown2 *)(piVar5 + 0x499) = 0;
        iVar4 = *piVar7;
        piVar5[1] = param_1;
        piVar5[0x497] = iVar4;
        func_0x00011ca36c3c(xVar1);
        return iVar2;
      }
      break;
    }
  }
  func_0x00011ca36c3c(xVar1);
  return -1;
}
