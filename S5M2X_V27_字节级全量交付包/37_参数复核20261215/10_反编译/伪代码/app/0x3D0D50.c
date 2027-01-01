
void F_3D0D50(char param_1)

{
  char cVar1;
  int4 iVar2;
  xunknown4 axStack_28 [2];
  
  if ((*pcRam000000011ce06df0 == param_1) && (*pcRam000000011ce06df8 == '\0')) {
    return;
  }
  func_0x00011ce3f3c0(1,xRam000000011ce06e00,param_1);
  *pcRam000000011ce06df8 = '\0';
  *pcRam000000011ce06df0 = param_1;
  func_0x00011ce14370(param_1);
  iVar2 = func_0x00011ce22640();
  if ((iVar2 != 0) || (cVar1 = func_0x00011ce1cbf0(), cVar1 != '\0')) {
    func_0x00011ce06b80();
  }
  axStack_28[0] = 2;
  func_0x00011ce09a10(0,axStack_28);
  return;
}
