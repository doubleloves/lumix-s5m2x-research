
xunknown4 F_274020(int8 param_1,int8 *param_2)

{
  int8 *piVar1;
  int8 iVar2;
  
  if (*(char *)(param_1 + 0x472) == '\0') {
    piVar1 = (int8 *)func_0x00011f688d20();
    if (param_2 != (int8 *)0x0 && piVar1 != (int8 *)0x0) {
      (**(code **)(*piVar1 + 0x20))();
      while( true ) {
        if (piVar1[3] == 0) {
          func_0x00011f688310(piVar1);
          return 0;
        }
        iVar2 = (**(code **)(*piVar1 + 0x18))();
        if (iVar2 == 0) break;
        if ((*param_2 == *(int8 *)(iVar2 + 0x60)) && ((uint8)*(uint4 *)(iVar2 + 0x98) == param_2[2])) {
          func_0x00011f688310(piVar1);
          return 1;
        }
      }
      func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f98fde0,0x45f);
      func_0x00011f688310(piVar1);
      return 0;
    }
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f98fde0,0x45b);
    if (piVar1 != (int8 *)0x0) {
      func_0x00011f688310(piVar1);
      return 0;
    }
  }
  return 0;
}
