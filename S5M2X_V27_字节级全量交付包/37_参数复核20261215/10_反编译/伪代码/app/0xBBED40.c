
xunknown1  [16] F_BBED40(xunknown1 param_1 [16])

{
  xunknown8 xVar1;
  xunknown8 xVar2;
  
  xVar2 = fpsr;
  xVar1 = fpcr;
  F_BBED10();
  fpsr = xVar2;
  fpcr = xVar1;
  return param_1;
}
