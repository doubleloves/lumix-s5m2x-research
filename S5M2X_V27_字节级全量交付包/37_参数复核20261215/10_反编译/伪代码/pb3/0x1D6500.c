
xunknown8 F_1D6500(int8 *param_1,int8 param_2,int8 param_3)

{
  int4 iVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  code *pcVar4;
  xunknown1 axStack_468 [8];
  xunknown8 xStack_460;
  xunknown4 xStack_458;
  uint4 uStack_454;
  xunknown4 xStack_450;
  xunknown4 xStack_44c;
  xunknown4 xStack_448;
  xunknown8 xStack_440;
  int8 *piStack_438;
  xunknown1 axStack_430 [48];
  xunknown1 axStack_400 [8];
  xunknown1 axStack_3f8 [1016];
  
  func_0x00011f41611c(&xStack_450,0,0x450);
  func_0x00011f41611c(axStack_468,0,0x18);
  xStack_450 = 8;
  if ((char)param_1[10] == '\0') {
    xStack_450 = 1;
  }
  xStack_44c = 6;
  xStack_448 = 1;
  xStack_440 = 0x11f5ec940;
  piStack_438 = param_1;
  func_0x00011f5ec160(param_1,axStack_430,param_2 + 0x1d8);
  iVar1 = func_0x00011f7fd800(0xa4,axStack_400,axStack_3f8);
  if (iVar1 != 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9698e8,0x47);
    return 1;
  }
  axStack_468[0] = func_0x00011f7fd7d0(*(xunknown8 *)(param_3 + 0x28));
  xStack_458 = *(xunknown4 *)(param_3 + 0x20);
  xStack_460 = *(xunknown8 *)(param_3 + 0x28);
  uStack_454 = *(uint4 *)(param_2 + 0x1e4) / 0x50;
  xVar2 = 0x10200;
  pcVar4 = *(code **)*param_1;
  if (pcVar4 != (code *)0x11f7e85f0) {
    xVar2 = (*pcVar4)(param_1,pcVar4,0x10200);
  }
  func_0x00011f66eb30(&xStack_450,axStack_468,xVar2);
  iVar1 = func_0x00011f589610(param_1 + 9,&xStack_450,axStack_468);
  xVar3 = func_0x00011f66e9b0();
  func_0x00011f686a90(param_1,0x11f9c5fd0,xVar3,param_1[9]);
  if (iVar1 != 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9698e8,0x55);
    return 1;
  }
  iVar1 = func_0x00011f5898d0(param_1[9],*(xunknown8 *)(param_3 + 0x10));
  func_0x00011f686a90(param_1,0x11f9c6e00,*(xunknown8 *)(param_3 + 0x10),iVar1);
  if (iVar1 == 0) {
    iVar1 = func_0x00011f589860(param_1[9],*(xunknown8 *)(param_3 + 8));
    func_0x00011f686a90(param_1,0x11f9c6e18,*(xunknown8 *)(param_3 + 8),iVar1);
    if (iVar1 == 0) {
      return 0;
    }
    xVar3 = 0x66;
  }
  else {
    xVar3 = 0x5d;
  }
  func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9698e8,xVar3);
  (**(code **)(*param_1 + 0x30))(param_1);
  return 1;
}
