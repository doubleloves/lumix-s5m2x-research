
xunknown8 F_16D080(xunknown8 param_1,xunknown8 param_2)

{
  int8 *piVar1;
  xunknown8 xVar2;
  code *UNRECOVERED_JUMPTABLE;
  
  piVar1 = (int8 *)func_0x00011f563920();
  if (piVar1 == (int8 *)0x0) {
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bc7c0,0x3c8);
    return 1;
  }
  UNRECOVERED_JUMPTABLE = *(code **)(*piVar1 + 0x18);
  xVar2 = func_0x00011f571870(param_1);
  if (UNRECOVERED_JUMPTABLE == (code *)0x11f7e5860) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f945e40,0x26);
    return 1;
  }
                    /* WARNING: Could not recover jumptable at 0x00011f583150. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  xVar2 = (*UNRECOVERED_JUMPTABLE)(piVar1,xVar2,param_2,0);
  return xVar2;
}
