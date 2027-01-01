
xunknown8 F_135540(int8 param_1)

{
  char cVar1;
  int8 iVar2;
  xunknown8 xVar3;
  
  iVar2 = func_0x00011f555440();
  xVar3 = 3;
  if (iVar2 != 0) {
    func_0x00011f556830();
    cVar1 = func_0x00011f56ef10(*(xunknown4 *)(param_1 + 0x738));
    xVar3 = 0;
    if (cVar1 != '\0') {
      xVar3 = func_0x00011f556860();
      if (*(int4 *)(param_1 + 0x888) == 0) {
        func_0x00011f55a070(xVar3,*(xunknown8 *)(param_1 + 8),0);
      }
      *(xunknown4 *)(param_1 + 0x888) = 2;
      return 0;
    }
  }
  return xVar3;
}
