
xunknown8 F_16D220(int8 param_1,xunknown8 *param_2)

{
  int8 *piVar1;
  xunknown8 xVar2;
  int8 iVar3;
  code *pcVar4;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  xStack_18 = *param_2;
  xStack_10 = param_2[1];
  xStack_8 = param_2[2];
  piVar1 = (int8 *)func_0x00011f563920();
  if (piVar1 == (int8 *)0x0) {
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bc7c0,0x3de);
    return 1;
  }
  if (*(int4 *)(param_1 + 0x184) == 2) {
    iVar3 = func_0x00011f5982b0();
    if (iVar3 == 0) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9462e0,0x3e2);
      return 1;
    }
    xStack_10 = func_0x00011f5983a0();
    func_0x00011f598360(iVar3);
    pcVar4 = *(code **)(*piVar1 + 0x20);
    xVar2 = func_0x00011f571870(param_1);
  }
  else {
    pcVar4 = *(code **)(*piVar1 + 0x20);
    xVar2 = func_0x00011f571870(param_1);
  }
  if (pcVar4 == (code *)0x11f7e58a0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f945ea0,0x27);
    return 1;
  }
  xVar2 = (*pcVar4)(piVar1,xVar2,&xStack_18,0);
  return xVar2;
}
