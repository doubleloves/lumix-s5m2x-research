
xunknown8 F_176680(int8 param_1,int8 param_2,int8 param_3)

{
  int8 iVar1;
  xunknown8 xVar2;
  
  *(xunknown4 *)(param_1 + 0x44) = *(xunknown4 *)(param_3 + 0x14);
  iVar1 = func_0x00011f58b1a0(0x28,0x11ecabee8);
  if (iVar1 == 0) {
    *(xunknown8 *)(param_1 + 0x28) = 0;
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9506f0,0x62);
    return 1;
  }
  func_0x00011f596530(iVar1,*(xunknown8 *)(param_3 + 8),*(xunknown4 *)(param_3 + 0x10));
  *(int8 *)(param_1 + 0x28) = iVar1;
  iVar1 = func_0x00011f58b1a0(0x28,0x11ecabee8);
  if (iVar1 == 0) {
    xVar2 = 0x69;
    *(xunknown8 *)(param_1 + 0x30) = 0;
  }
  else {
    func_0x00011f596530(iVar1,*(xunknown8 *)(param_2 + 0x20),*(xunknown8 *)(param_2 + 0x28));
    *(int8 *)(param_1 + 0x30) = iVar1;
    iVar1 = func_0x00011f58b1a0(0x28,0x11ecabee8);
    if (iVar1 != 0) {
      func_0x00011f596530(iVar1,*(xunknown8 *)(param_2 + 0x30),*(xunknown8 *)(param_2 + 0x38));
      *(int8 *)(param_1 + 0x38) = iVar1;
      return 0;
    }
    xVar2 = 0x70;
    *(xunknown8 *)(param_1 + 0x38) = 0;
  }
  func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9506f0,xVar2);
  return 1;
}
