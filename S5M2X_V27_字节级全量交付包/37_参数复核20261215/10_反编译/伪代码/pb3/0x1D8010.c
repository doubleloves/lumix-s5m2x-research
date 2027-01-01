
xunknown8 F_1D8010(int8 *param_1,xunknown8 param_2,int8 param_3)

{
  int4 iVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  code *pcVar4;
  xunknown8 xStack_478;
  xunknown8 xStack_470;
  xunknown1 axStack_468 [8];
  xunknown8 xStack_460;
  xunknown4 xStack_458;
  xunknown4 xStack_454;
  xunknown4 xStack_450;
  xunknown4 xStack_44c;
  xunknown8 xStack_440;
  int8 *piStack_438;
  xunknown8 xStack_430;
  xunknown8 xStack_428;
  
  func_0x00011f41611c(&xStack_450,0,0x450);
  func_0x00011f41611c(axStack_468,0,0x18);
  xStack_44c = *(xunknown4 *)((int8)param_1 + 0x54);
  xStack_440 = 0x11f5ee540;
  xStack_450 = 8;
  if ((char)param_1[10] == '\0') {
    xStack_450 = 1;
  }
  piStack_438 = param_1;
  iVar1 = func_0x00011f7fd800(0x31,&xStack_478,&xStack_470);
  if (iVar1 != 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f969c68,0x45);
    return 1;
  }
  xStack_478 = func_0x00011f67b7c0(xStack_478);
  xStack_428 = xStack_470;
  xStack_430 = xStack_478;
  axStack_468[0] = func_0x00011f7fd7d0(*(xunknown8 *)(param_3 + 0x28));
  xStack_458 = *(xunknown4 *)(param_3 + 0x20);
  xStack_460 = *(xunknown8 *)(param_3 + 0x28);
  xStack_454 = 0;
  xVar2 = 0x10200;
  pcVar4 = *(code **)*param_1;
  if (pcVar4 != (code *)0x11f7e87b0) {
    xVar2 = (*pcVar4)(param_1,pcVar4,0x10200);
  }
  func_0x00011f66eb30(&xStack_450,axStack_468,xVar2);
  iVar1 = func_0x00011f589610(param_1 + 9,&xStack_450,axStack_468);
  xVar3 = func_0x00011f66e9b0();
  func_0x00011f686a90(param_1,0x11f9c5fd0,xVar3,param_1[9]);
  if (iVar1 != 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f969c68,0x56);
    return 1;
  }
  iVar1 = func_0x00011f5898d0(param_1[9],*(xunknown8 *)(param_3 + 0x10));
  func_0x00011f686a90(param_1,0x11f9c6f80,*(xunknown8 *)(param_3 + 0x10),iVar1);
  if (iVar1 == 0) {
    iVar1 = func_0x00011f589860(param_1[9],*(xunknown8 *)(param_3 + 8));
    func_0x00011f686a90(param_1,0x11f9c6f98,*(xunknown8 *)(param_3 + 8),iVar1);
    if (iVar1 == 0) {
      return 0;
    }
    xVar3 = 0x67;
  }
  else {
    xVar3 = 0x5e;
  }
  func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f969c68,xVar3);
  (**(code **)(*param_1 + 0x30))(param_1);
  return 1;
}
