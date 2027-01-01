
xunknown8 F_1CDD50(int8 *param_1,int8 param_2,xunknown8 param_3)

{
  char cVar1;
  xunknown4 xVar2;
  int4 iVar3;
  int8 *piVar4;
  xunknown8 xVar5;
  xunknown8 xVar6;
  xunknown8 xVar7;
  xunknown4 xVar8;
  int8 iVar9;
  code *pcVar10;
  xunknown1 axStack_468 [8];
  int8 iStack_460;
  uint4 uStack_458;
  xunknown4 xStack_450;
  xunknown4 xStack_44c;
  
  func_0x00011f686a90(param_1,0x11f9c5440);
  iVar9 = *(int8 *)(param_2 + 0x70);
  if (iVar9 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9677c0,0x4b);
    *(xunknown4 *)(param_1 + 6) = 0x18;
    return 1;
  }
  piVar4 = (int8 *)func_0x00011f5f23e0();
  if (piVar4 == (int8 *)0x0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9677c0,0x53);
    *(xunknown4 *)(param_1 + 6) = 0x18;
    return 1;
  }
  pcVar10 = *(code **)(*piVar4 + 0x18);
  if (*(code **)(*param_1 + 0x108) == (code *)0x11f7e8060) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f966d80,0x5d);
    xVar2 = 0x1e;
  }
  else {
    xVar2 = (**(code **)(*param_1 + 0x108))(param_1,*(xunknown4 *)(iVar9 + 400));
  }
  xVar8 = 0;
  if (*(char *)(param_2 + 8) != '\0') {
    xVar8 = *(xunknown4 *)(iVar9 + 600);
  }
  (*pcVar10)(piVar4,3,xVar2,xVar8,0x1e,0);
  *(xunknown1 *)(param_1 + 0x14) = 0;
  xVar2 = func_0x00011f5d30a0(*(xunknown4 *)(iVar9 + 0x170),iVar9 + 0x1b4);
  *(xunknown4 *)(param_1 + 0x17) = xVar2;
  cVar1 = func_0x00011f5e3c60(param_1,iVar9);
  if (cVar1 == '\0') {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9677c0,0x60);
    *(xunknown4 *)(param_1 + 6) = 0x18;
    return 1;
  }
  func_0x00011f41611c(&xStack_450,0,0x450);
  func_0x00011f41611c(axStack_468,0,0x18);
  func_0x00011f5e24d0(param_1,&xStack_450,param_2);
  (**(code **)(*param_1 + 200))(param_1,axStack_468,param_3);
  iVar3 = func_0x00011f589610(param_1 + 0x13,&xStack_450,axStack_468);
  xVar5 = func_0x00011f66e9c0(xStack_450);
  xVar6 = func_0x00011f66e9d0(xStack_44c);
  xVar7 = func_0x00011f66e9b0(iVar3);
  func_0x00011f686a90(param_1,0x11f9c5460,xVar5,xVar6,iStack_460,iStack_460 + (uint8)uStack_458,uStack_458,xVar7,
                      param_1[0x13]);
  if (iVar3 == 0) {
    return 0;
  }
  func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9677c0,0x70);
  *(xunknown4 *)(param_1 + 6) = 0xf;
  *(int4 *)(param_1 + 7) = iVar3;
  return 1;
}
