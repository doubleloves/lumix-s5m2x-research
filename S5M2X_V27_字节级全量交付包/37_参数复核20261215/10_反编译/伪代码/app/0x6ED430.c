
void F_6ED430(xunknown4 param_1,xunknown1 param_2)

{
  *pxRam000000011d123468 = param_1;
  if ((*(uint2 *)(iRam000000011d123470 + 0x19a02) & 0xf) == 0) {
    *pxRam000000011d123478 = param_2;
  }
  return;
}
