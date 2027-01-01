
xunknown8 F_1086B20(int8 *param_1)

{
  int8 *piVar1;
  int8 iVar2;
  xunknown8 xVar3;
  code *pcVar4;
  
  piVar1 = piRam000000011dabcc28;
  if (param_1 == (int8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dabcc08 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dabcc10);
      return 0xe000001;
    }
  }
  else {
    if (*param_1 != 0) {
      iVar2 = param_1[1];
      if (iVar2 == 0) {
        if ((*(uint2 *)*pxRam000000011dabcc08 >> 3 & 1) == 0) {
          return 0xe000001;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 == (code *)0x0) {
          return 0xe000001;
        }
        (*pcVar4)(xRam000000011dabcc20);
        xVar3 = 0xe000001;
      }
      else {
        *piRam000000011dabcc28 = *param_1;
        piVar1[1] = iVar2;
        xVar3 = 0;
      }
      return xVar3;
    }
    if (((*(uint2 *)*pxRam000000011dabcc08 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dabcc18);
    }
  }
  return 0xe000001;
}
