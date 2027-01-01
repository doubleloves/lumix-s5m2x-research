
int8 F_1FEDD0(int8 param_1)

{
  uint4 uVar1;
  int4 iVar2;
  int8 iVar3;
  xunknown8 xVar4;
  xunknown8 xStack_10;
  xunknown4 xStack_8;
  
  uVar1 = *(uint4 *)(param_1 + 0x14);
  if (uVar1 == 4) {
    iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
    if (iVar3 == 0) {
      return 0;
    }
    func_0x00011f63bfa0(iVar3,0x13,0xffffffff,1,0x2000000);
    return iVar3;
  }
  if (uVar1 < 5) {
    if (uVar1 == 1) {
      iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
      if (iVar3 == 0) {
        return 0;
      }
      func_0x00011f63bfa0(iVar3,0x32,0xffffffff,0xb0,0x2000000);
      return iVar3;
    }
    if (uVar1 == 0) {
      iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
      if (iVar3 == 0) {
        return 0;
      }
      func_0x00011f63bfa0(iVar3,*(xunknown4 *)(param_1 + 0x90),0xffffffff,1,0x2000000);
      return iVar3;
    }
    if (uVar1 == 2) {
      iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
      if (iVar3 == 0) {
        return 0;
      }
      func_0x00011f63bfa0(iVar3,0x32,0xffffffff,0x60,0x2000000);
      return iVar3;
    }
    if (uVar1 != 3) goto code_r0x00011f61505c;
code_r0x00011f614e64:
    if (*(int4 *)(param_1 + 0x1c) - 1U < 2) {
      iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
      if (iVar3 != 0) {
        func_0x00011f63bfa0(iVar3,0xc,0x10000000,1,0x2000000);
      }
    }
    else {
      iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
      if (iVar3 != 0) {
        func_0x00011f63bfa0(iVar3,0xc,0xffffffff,1,0x2000000);
      }
    }
  }
  else {
    if (uVar1 == 7) {
      func_0x00011f41611c(&xStack_10,0,0x10);
      iVar2 = func_0x00011f8b4be0(&xStack_10);
      func_0x00011f686a90(param_1,0x11f9cd9d0,xStack_10,xStack_8);
      if (iVar2 == 0) {
        iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
        if (iVar3 == 0) {
          return 0;
        }
        func_0x00011f63c110(iVar3,xStack_10,xStack_8,1,0x2000000);
        return iVar3;
      }
      xVar4 = 300;
    }
    else {
      if (uVar1 < 8) {
        if (uVar1 == 5) {
          iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
          if (iVar3 == 0) {
            return 0;
          }
          func_0x00011f63bfa0(iVar3,0x38,0xffffffff,1,0x2000000);
          return iVar3;
        }
        if (uVar1 != 6) goto code_r0x00011f61505c;
        goto code_r0x00011f614e64;
      }
      if (uVar1 != 8) {
        if (uVar1 == 9) {
          iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
          if (iVar3 == 0) {
            return 0;
          }
          func_0x00011f63bfa0(iVar3,0xa5,0x30000,0x600,0x100210);
          return iVar3;
        }
code_r0x00011f61505c:
        func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f972d10,0x140);
        return 0;
      }
      uVar1 = *(uint4 *)(param_1 + 0x20);
      if (uVar1 == 2) {
        iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
        if (iVar3 == 0) {
          return 0;
        }
        func_0x00011f63bfa0(iVar3,0xa1,0xffffffff,1,0x2000000);
        return iVar3;
      }
      if (uVar1 < 3) {
        if (uVar1 == 1) {
          if ((*(uint2 *)(param_1 + 0x24) < 0x781) && (*(uint2 *)(param_1 + 0x26) < 0x439)) {
            iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
            if (iVar3 == 0) {
              return 0;
            }
            func_0x00011f63bfa0(iVar3,0xa0,0xffffffff,1,0x2000000);
            return iVar3;
          }
          iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
          if (iVar3 == 0) {
            return 0;
          }
          func_0x00011f63bfa0(iVar3,0xb7,0xffffffff,1,0x2000000);
          return iVar3;
        }
      }
      else {
        if (uVar1 == 3) {
          iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
          if (iVar3 == 0) {
            return 0;
          }
          func_0x00011f63bfa0(iVar3,0xa2,0xffffffff,1,0x2000000);
          return iVar3;
        }
        if (uVar1 == 4) {
          iVar3 = func_0x00011f686a10(0x98,0x11ecabee8);
          if (iVar3 == 0) {
            return 0;
          }
          func_0x00011f63bfa0(iVar3,0xa3,0xffffffff,1,0x2000000);
          return iVar3;
        }
      }
      xVar4 = 0x13c;
    }
    iVar3 = 0;
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f972d10,xVar4);
  }
  return iVar3;
}
