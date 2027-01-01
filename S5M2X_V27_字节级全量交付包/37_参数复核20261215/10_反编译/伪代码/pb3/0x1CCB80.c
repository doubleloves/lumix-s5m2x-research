
xunknown8 F_1CCB80(int8 param_1,xunknown8 param_2)

{
  char cVar1;
  int4 iVar2;
  xunknown8 xVar3;
  xunknown8 xVar4;
  xunknown8 xVar5;
  xunknown4 xStack_b0;
  xunknown1 xStack_ac;
  xunknown4 xStack_a0;
  xunknown4 xStack_98;
  xunknown4 xStack_8c;
  
  cVar1 = func_0x00011f5e08f0();
  if (cVar1 != '\0') {
    func_0x00011f5e0940(param_1,param_2);
    return 0;
  }
  func_0x00011f41611c(&xStack_b0,0,0xb0);
  func_0x00011f5e27a0(param_1,&xStack_b0,param_2,3);
  iVar2 = func_0x00011f589d10(*(xunknown8 *)(param_1 + 0x98),&xStack_b0);
  xVar5 = *(xunknown8 *)(param_1 + 0x98);
  xVar3 = func_0x00011f66eac0(xStack_8c);
  xVar4 = func_0x00011f66e9b0(iVar2);
  func_0x00011f686a90(param_1,0x11f9c51a0,xVar5,xStack_b0,xStack_ac,xStack_a0,xStack_98,xVar3,xVar4);
  if (iVar2 == 0) {
    *(char *)(param_1 + 0x2a) = *(char *)(param_1 + 0x2a) + '\x01';
    func_0x00011f686a90(param_1,0x11f9c5140);
    return 0;
  }
  func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9674c0,0x139);
  *(xunknown4 *)(param_1 + 0x30) = 0xf;
  *(int4 *)(param_1 + 0x38) = iVar2;
  return 1;
}
