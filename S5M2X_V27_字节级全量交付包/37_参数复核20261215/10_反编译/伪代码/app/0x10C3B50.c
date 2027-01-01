
xunknown8 F_10C3B50(int4 *param_1)

{
  int4 iVar1;
  
  if (param_1 == (int4 *)0x0) {
    return 2;
  }
  xRam0000000017284010 = 1;
  if (*param_1 == 0) {
    iVar1 = param_1[1];
  }
  else {
    xRam0000000017284010 = 0;
    if (*param_1 != 1) {
      xRam0000000017284010 = 3;
    }
    iVar1 = param_1[1];
  }
  if (iVar1 == 0) {
    xRam0000000017284014 = 1;
    iVar1 = param_1[2];
  }
  else {
    xRam0000000017284014 = 0;
    if (iVar1 != 1) {
      xRam0000000017284014 = 3;
    }
    iVar1 = param_1[2];
  }
  xRam0000000017284018 = 1;
  if ((iVar1 != 0) && (xRam0000000017284018 = 0, iVar1 != 1)) {
    xRam0000000017284018 = 3;
  }
  uRam000000001728401c = (uint4)(param_1[3] == 0);
  return 0;
}
