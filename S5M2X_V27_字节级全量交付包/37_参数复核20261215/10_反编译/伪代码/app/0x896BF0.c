
uint4 F_896BF0(int4 param_1)

{
  xunknown4 xVar1;
  uint4 uVar2;
  
  if (param_1 == 0) {
    xVar1 = *pxRam000000011d2cccb8;
    func_0x00011ca3656c(xVar1);
    uVar2 = *puRam000000011d2cccc0;
    *puRam000000011d2cccc0 = uVar2 + 1 & 0x1f;
    func_0x00011ca369ac(xVar1);
    return uVar2;
  }
  if (param_1 == 1) {
    xVar1 = *pxRam000000011d2cccb8;
    func_0x00011ca3656c(xVar1);
    uVar2 = *puRam000000011d2cccc8;
    *puRam000000011d2cccc8 = (uVar2 + 1) % 0x24 + 0x20;
    func_0x00011ca369ac(xVar1);
    return uVar2;
  }
  return 0;
}
