
xunknown8 F_10A80(int8 param_1,uint1 param_2,xunknown1 *param_3)

{
  int8 iVar1;
  xunknown8 xVar2;
  int8 iVar3;
  int8 iVar4;
  int8 iVar5;
  
  if (param_3 == (xunknown1 *)0x0) {
    return 2;
  }
  iVar1 = param_1 + 0x738;
  if (*(int8 *)(param_1 + 0x740) != 0) {
    iVar3 = *(int8 *)(param_1 + 0x740);
    iVar5 = iVar1;
    do {
      while (iVar4 = iVar3, *(uint1 *)(iVar4 + 0x20) < param_2) {
        iVar3 = *(int8 *)(iVar4 + 0x18);
        if (*(int8 *)(iVar4 + 0x18) == 0) goto code_r0x00011ca46ab8;
      }
      iVar3 = *(int8 *)(iVar4 + 0x10);
      iVar5 = iVar4;
    } while (*(int8 *)(iVar4 + 0x10) != 0);
code_r0x00011ca46ab8:
    if (iVar1 != iVar5) {
      xVar2 = 2;
      if (*(uint1 *)(iVar5 + 0x20) <= param_2) {
        iVar3 = func_0x00011db43600(iVar5);
        if (iVar1 == iVar3) {
          return 7;
        }
        xVar2 = 0;
        *param_3 = *(xunknown1 *)(iVar3 + 0x20);
      }
      return xVar2;
    }
  }
  return 2;
}
