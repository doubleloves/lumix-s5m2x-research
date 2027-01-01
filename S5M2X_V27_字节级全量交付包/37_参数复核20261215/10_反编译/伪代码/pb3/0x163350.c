
xunknown4 F_163350(int8 param_1,xunknown8 param_2,int8 param_3,int8 param_4)

{
  uint4 uVar1;
  char cVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  xunknown8 xVar5;
  int8 iVar6;
  uint4 uVar7;
  int8 *piVar8;
  xunknown1 axStack_20 [4];
  xunknown1 axStack_1c [4];
  xunknown1 axStack_18 [4];
  xunknown1 axStack_14 [4];
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  if (*(int8 *)(param_1 + 400) == 0) {
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bb508,0x7e);
    return 1;
  }
  func_0x00011f41611c(&xStack_10,0,0x10);
  if (*(int4 *)(param_1 + 0x198) != 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,0x86);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,3,0x11f9bb508,0x87);
    return 3;
  }
  xVar3 = func_0x00011f593030(*(xunknown8 *)(param_1 + 400),1);
  cVar2 = func_0x00011f56eec0();
  if (cVar2 != '\0') {
    xVar5 = 0x8b;
code_r0x00011f579690:
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,xVar5);
    return xVar3;
  }
  *(xunknown4 *)(param_1 + 0x1d0) = *(xunknown4 *)(param_3 + 4);
  *(xunknown4 *)(param_1 + 0x1d4) = *(xunknown4 *)(param_3 + 0x20);
  *(xunknown1 *)(param_1 + 0x1fa) = *(xunknown1 *)(param_3 + 0x20c);
  *(xunknown8 *)(param_1 + 0x200) = *(xunknown8 *)(param_4 + 8);
  if (*(int4 *)(param_3 + 8) == 3) {
    xVar3 = func_0x00011f5749d0(param_1,param_3,param_4);
    cVar2 = func_0x00011f56eec0();
    if (cVar2 != '\0') {
      xVar5 = 0x97;
      goto code_r0x00011f579690;
    }
    *(xunknown8 *)(param_1 + 0x1e8) = xRam000000011f9e1ba0;
  }
  else {
    *(xunknown8 *)(param_1 + 0x1e8) = xRam000000011f9e10d8;
  }
  xVar3 = func_0x00011f575540(param_1,0x11f573de0,0);
  cVar2 = func_0x00011f56eec0();
  if (cVar2 != '\0') {
    xVar5 = 0xa2;
    goto code_r0x00011f579690;
  }
  xVar3 = 1;
  if (*(int4 *)(param_1 + 0x1e8) == 1) {
    xVar3 = 3;
  }
  func_0x00011f5963a0(param_1 + 0x1a0,xVar3);
  func_0x00011f5aafa0(param_1 + 0x1b0);
  func_0x00011f5aaf60(param_1 + 0x1b0,1);
  xVar5 = func_0x00011f571870(param_1);
  xVar3 = 3;
  if (*(char *)(param_1 + 0x1fa) != '\0') {
    xVar3 = 1;
  }
  iVar6 = func_0x00011f54f2d0(xVar5,xVar3);
  *(int8 *)(param_1 + 0x188) = iVar6;
  if (iVar6 == 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,0xaa);
    func_0x00011f5792d0(param_1,param_2,1);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bb508,0xaa);
    return 1;
  }
  xVar3 = func_0x00011f54f470(iVar6,&xStack_10);
  cVar2 = func_0x00011f56eec0();
  if (cVar2 != '\0') {
    xVar5 = 0xae;
code_r0x00011f579768:
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,xVar5);
    func_0x00011f5792d0(param_1,param_2,xVar3);
    return xVar3;
  }
  xVar3 = func_0x00011f54fc80(*(xunknown8 *)(param_1 + 0x188),param_3);
  cVar2 = func_0x00011f56eec0();
  if (cVar2 != '\0') {
    xVar5 = 0xb2;
    goto code_r0x00011f579768;
  }
  xVar3 = func_0x00011f54f5c0(*(xunknown8 *)(param_1 + 0x188));
  xVar5 = func_0x00011f571870(param_1);
  iVar6 = func_0x00011ca3a8d0(0x70,0x11ecabee8);
  if (iVar6 == 0) {
    *(xunknown8 *)(param_1 + 0x160) = 0;
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,0xb8);
    func_0x00011f5792d0(param_1,param_2,1);
    xVar5 = 0xb8;
code_r0x00011f57983c:
    xVar4 = 1;
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bb508,xVar5);
  }
  else {
    func_0x00011f58f720(iVar6,xVar5,0);
    *(int8 *)(param_1 + 0x160) = iVar6;
    xVar4 = func_0x00011f58ed80(iVar6,*(xunknown8 *)(param_3 + 0x48),*(xunknown8 *)(param_3 + 0x50));
    cVar2 = func_0x00011f56eec0();
    if (cVar2 == '\0') {
      iVar6 = func_0x00011f58fa50(*(xunknown8 *)(param_1 + 0x160),param_3,param_4);
      *(int8 *)(param_1 + 0x180) = iVar6;
      if (iVar6 == 0) {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,0xc0);
        func_0x00011f5792d0(param_1,param_2,1);
        xVar5 = 0xc0;
        goto code_r0x00011f57983c;
      }
      if (*(int4 *)(param_1 + 0x1ec) != 0) {
        piVar8 = (int8 *)(param_1 + 0x168);
        uVar7 = 0;
        do {
          uVar1 = uVar7 + 1;
          iVar6 = func_0x00011f58f750(*(xunknown8 *)(param_1 + 0x160),param_3 + 0x20,*(xunknown4 *)(param_3 + 8),
                                      *(xunknown1 *)(param_1 + 0x1fa),*(xunknown1 *)(param_1 + 0x1f7),xStack_10,xVar3,
                                      uVar7,*(xunknown4 *)(param_1 + 0x1d0));
          *piVar8 = iVar6;
          if (iVar6 == 0) {
            func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,0xc4);
            func_0x00011f5792d0(param_1,param_2,1);
            xVar5 = 0xc4;
            goto code_r0x00011f57983c;
          }
          piVar8 = piVar8 + 1;
          uVar7 = uVar1;
        } while (uVar1 < *(uint4 *)(param_1 + 0x1ec));
      }
      xVar5 = *(xunknown8 *)(param_1 + 0x160);
      if (*(char *)(param_1 + 0x1fa) == '\0') {
        iVar6 = func_0x00011f58f920(xVar5,param_3 + 0x208,xStack_8);
        *(int8 *)(param_1 + 0x178) = iVar6;
        if (iVar6 == 0) {
          func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,200);
          func_0x00011f5792d0(param_1,param_2,1);
          xVar5 = 200;
          goto code_r0x00011f57983c;
        }
        xVar5 = *(xunknown8 *)(param_1 + 0x160);
      }
      xVar4 = func_0x00011f58fb80(xVar5,param_3);
      cVar2 = func_0x00011f56eec0();
      if (cVar2 != '\0') {
        xVar5 = 0xcc;
        goto code_r0x00011f5798a0;
      }
      if (*(int4 *)(param_1 + 0x1e8) == 1) {
        func_0x00011f41611c(axStack_20,0,8);
        func_0x00011f41611c(axStack_18,0,8);
        if (*(int4 *)(param_1 + 0x1ec) != 0) {
          xVar4 = func_0x00011f5a1b80(*(xunknown8 *)(param_1 + 0x168),axStack_20,axStack_18);
          cVar2 = func_0x00011f56eec0();
          if (cVar2 != '\0') {
code_r0x00011f579b5c:
            xVar5 = 0xd7;
            goto code_r0x00011f5798a0;
          }
          if (1 < *(uint4 *)(param_1 + 0x1ec)) {
            xVar4 = func_0x00011f5a1b80(*(xunknown8 *)(param_1 + 0x170),axStack_1c,axStack_14);
            cVar2 = func_0x00011f56eec0();
            if (cVar2 != '\0') goto code_r0x00011f579b5c;
          }
        }
        xVar4 = func_0x00011f59a8c0(*(xunknown8 *)(param_1 + 0x180),axStack_20,axStack_18);
        cVar2 = func_0x00011f56eec0();
        if (cVar2 != '\0') {
          xVar5 = 0xdc;
          goto code_r0x00011f5798a0;
        }
      }
      if (*(char *)(param_1 + 0x1fa) == '\0') {
        xVar4 = func_0x00011f55bff0(*(xunknown8 *)(param_1 + 0x178),*(xunknown8 *)(*(int8 *)(param_1 + 0x180) + 0x30),
                                    *(xunknown4 *)(*(int8 *)(param_1 + 0x180) + 0x38),0);
        cVar2 = func_0x00011f56eec0();
        if (cVar2 != '\0') {
          xVar5 = 0xe4;
          goto code_r0x00011f5798a0;
        }
      }
      *(xunknown4 *)(param_1 + 0x198) = 1;
      func_0x00011f571880(param_1,param_2);
      xVar4 = func_0x00011f58f120(*(xunknown8 *)(param_1 + 0x160));
      cVar2 = func_0x00011f56eec0();
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 0x1f7) == '\0') {
          return xVar4;
        }
        if (*(char *)(param_1 + 0x1fa) == '\0') {
          func_0x00011f55fe10(param_3);
          return xVar4;
        }
        return xVar4;
      }
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,0xef);
      param_2 = 0;
    }
    else {
      xVar5 = 0xbc;
code_r0x00011f5798a0:
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9418c8,xVar5);
    }
    func_0x00011f5792d0(param_1,param_2,xVar4);
  }
  return xVar4;
}
