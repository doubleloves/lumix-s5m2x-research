
void F_3D06C0(char param_1)

{
  xunknown4 xVar1;
  
  func_0x00011ce3f3c0(1,xRam000000011ce06720,param_1);
  xVar1 = func_0x00011ca37a4c(5);
  if (*pcRam000000011ce06728 != param_1) {
    *pcRam000000011ce06728 = param_1;
    F_3D02C0();
  }
  func_0x00011ca36c9c(5,xVar1);
  return;
}
