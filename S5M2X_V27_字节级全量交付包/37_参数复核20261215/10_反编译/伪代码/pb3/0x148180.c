
xunknown8 F_148180(xunknown8 param_1,int4 *param_2,xunknown4 *param_3,xunknown4 *param_4)

{
  char cVar1;
  xunknown4 xVar2;
  int4 iVar3;
  xunknown8 xVar4;
  xunknown1 axStack_10 [8];
  xunknown1 xStack_8;
  
  if (param_4 == (xunknown4 *)0x0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a800,0x197);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,2,0x11f9b8238,0x197);
    return 2;
  }
  xVar2 = func_0x00011f561260(*param_2);
  *param_4 = xVar2;
  xVar2 = func_0x00011f5612f0(*param_2,*(xunknown1 *)((int8)param_2 + 0x23));
  param_4[1] = xVar2;
  xVar2 = func_0x00011f560d10(param_2[6]);
  param_4[2] = xVar2;
  cVar1 = func_0x00011f8b3ed0(1,param_4 + 3);
  if (cVar1 == '\0') {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a800,0x19c);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9b8238,0x19d);
    xVar4 = 1;
  }
  else {
    xVar2 = func_0x00011f560f30(param_2[4]);
    param_4[4] = xVar2;
    xVar2 = func_0x00011f561480(param_2[3]);
    param_4[5] = xVar2;
    if (param_2[7] == 4) {
      param_4[7] = 0;
    }
    else {
      if (param_2[7] != 5) {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a800,0x1a5);
        return 2;
      }
      param_4[7] = 1;
    }
    func_0x00011f41611c(axStack_10,0,0xc);
    xVar4 = func_0x00011f5853a0(*param_3);
    cVar1 = func_0x00011f8b4c10(xVar4,axStack_10);
    if (cVar1 != '\0') {
      iVar3 = param_2[5];
      if (((iVar3 != 0x18) && (iVar3 != 0x20)) && (iVar3 != 0x10)) {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a800,0x1b3);
        iVar3 = 0xff;
      }
      param_4[6] = iVar3;
      xVar2 = 1;
      param_4[8] = param_3[1];
      if (*param_2 == 4) {
        xVar2 = param_3[2];
      }
      param_4[9] = xVar2;
      *(xunknown1 *)(param_4 + 10) = *(xunknown1 *)((int8)param_2 + 0x22);
      *(xunknown1 *)((int8)param_4 + 0x29) = xStack_8;
      *(xunknown1 *)((int8)param_4 + 0x2a) = *(xunknown1 *)((int8)param_2 + 0x21);
      return 0;
    }
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a800,0x1ab);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,6,0x11f9b8238,0x1ab);
    xVar4 = 6;
  }
  return xVar4;
}
