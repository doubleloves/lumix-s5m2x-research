
int8 F_1764F0(int8 param_1,int4 param_2)

{
  int8 iVar1;
  
  if (param_1 == 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9506a8,0x32);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,0,0x11f9bd0d0,0x32);
  }
  else if (param_2 == 9) {
    iVar1 = func_0x00011f58b1a0(0x48,0x11ecabee8);
    if (iVar1 != 0) {
      func_0x00011f586ac0(iVar1,param_1);
      return iVar1;
    }
  }
  else if (param_2 == 10) {
    iVar1 = func_0x00011f58b1a0(0x90,0x11ecabee8);
    if (iVar1 != 0) {
      func_0x00011f587ce0(iVar1,param_1);
      return iVar1;
    }
  }
  else {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f9506a8,0x3c);
  }
  return 0;
}
