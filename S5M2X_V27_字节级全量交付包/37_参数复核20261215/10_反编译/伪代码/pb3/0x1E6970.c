
void F_1E6970(int8 *param_1,xunknown8 param_2)

{
  int4 iVar1;
  int8 *piVar2;
  xunknown4 xStack_4;
  
  if ((param_1[5] == 0) || (piVar2 = (int8 *)param_1[6], piVar2 == (int8 *)0x0)) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96c750,0x849);
    return;
  }
  xStack_4 = 0;
  if (*(code **)(*piVar2 + 0x2d0) == (code *)0x11f7e9790) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96c300,0x90);
  }
  else {
    (**(code **)(*piVar2 + 0x2d0))(piVar2,param_2,&xStack_4);
  }
  piVar2 = (int8 *)param_1[5];
  iVar1 = 0;
  if (piVar2 != (int8 *)0x0) {
    iVar1 = (**(code **)(*piVar2 + 0x28))(piVar2,xStack_4);
  }
  *(int4 *)((int8)param_1 + 0x3c) = *(int4 *)((int8)param_1 + 0x3c) + iVar1;
  if (*(code **)(*param_1 + 0x268) != (code *)0x11f7e91c0) {
    (**(code **)(*param_1 + 0x268))(param_1);
  }
  piVar2 = (int8 *)param_1[5];
  if (piVar2 != (int8 *)0x0) {
    (**(code **)(*piVar2 + 0x50))(piVar2,xStack_4);
  }
  func_0x00011f5fc5c0(param_1);
  piVar2 = (int8 *)param_1[5];
  if (piVar2 != (int8 *)0x0) {
    (**(code **)(*piVar2 + 0x50))(piVar2,0);
  }
  return;
}
