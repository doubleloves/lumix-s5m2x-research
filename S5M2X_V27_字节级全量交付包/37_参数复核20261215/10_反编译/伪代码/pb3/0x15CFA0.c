
xunknown4 F_15CFA0(int8 param_1)

{
  char cVar1;
  xunknown4 xVar2;
  
  if (*(int8 *)(param_1 + 0x168) == 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93ffe8,0x357);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bb158,0x358);
    return 1;
  }
  xVar2 = 8;
  if (*(int4 *)(param_1 + 0x188) != 5) {
    xVar2 = 0xd;
  }
  *(xunknown4 *)(param_1 + 0x188) = xVar2;
  func_0x00011f54f3d0(*(xunknown8 *)(param_1 + 0x170));
  xVar2 = func_0x00011f5918b0(*(xunknown8 *)(param_1 + 0x168));
  cVar1 = func_0x00011f56eec0();
  if (cVar1 != '\0') {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93ffe8,0x367);
    return xVar2;
  }
  cVar1 = func_0x00011f56eec0(xVar2);
  if (cVar1 != '\0') {
    *(xunknown4 *)(param_1 + 0x188) = 9;
    func_0x00011f562e30(param_1 + 0x10,xVar2);
  }
  return xVar2;
}
