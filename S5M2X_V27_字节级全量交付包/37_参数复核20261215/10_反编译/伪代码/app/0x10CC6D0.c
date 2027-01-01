
xunknown8 F_10CC6D0(xunknown4 *param_1)

{
  if (param_1 == (xunknown4 *)0x0) {
    return 2;
  }
  *param_1 = *pxRam000000011db02748;
  param_1[1] = *pxRam000000011db02750;
  param_1[2] = *pxRam000000011db02758;
  param_1[3] = *pxRam000000011db02760;
  param_1[4] = *pxRam000000011db02768;
  param_1[5] = *pxRam000000011db02770;
  return 0;
}
