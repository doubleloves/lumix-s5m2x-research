
char * F_7582E0(char *param_1,char param_2)

{
  char cVar1;
  uint2 uVar2;
  int4 iVar3;
  
  if (param_1 == (char *)0x0) {
    func_0x00011d3c1440(0,xRam000000011d18e388,0x226);
  }
  else {
    iVar3 = 100;
    do {
      if (*param_1 != -1) {
        return (char *)0x0;
      }
      cVar1 = param_1[1];
      if (cVar1 == param_2) {
        return param_1 + 2;
      }
      if (cVar1 == '\0' || (uint1)(cVar1 + 0x27U) < 2) {
        return (char *)0x0;
      }
      uVar2 = F_758220(param_1 + 2,0x4d4d);
      param_1 = param_1 + 2 + uVar2;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return (char *)0x0;
}
