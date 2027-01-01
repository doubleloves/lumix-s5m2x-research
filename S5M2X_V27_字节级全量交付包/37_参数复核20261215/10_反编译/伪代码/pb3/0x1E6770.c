
void F_1E6770(int8 *param_1)

{
  uint4 uVar1;
  char cVar2;
  uint4 uVar3;
  int8 *piVar4;
  code *pcVar5;
  xunknown4 xStack_4;
  
  piVar4 = (int8 *)param_1[5];
  if (((piVar4 == (int8 *)0x0) || (param_1[6] == 0)) || (param_1[3] == 0)) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96c718,0x818);
    return;
  }
  xStack_4 = 0;
  uVar3 = (**(code **)(*piVar4 + 0x18))(piVar4);
  uVar1 = *(uint4 *)(param_1 + 10);
  if (uVar3 < *(uint4 *)(param_1 + 10)) {
    uVar1 = uVar3;
  }
  if (uVar1 != 0) {
    func_0x00011f686a90(param_1,0x11f9c9d18,uVar1);
    uVar3 = uVar3 - uVar1;
    piVar4 = (int8 *)param_1[5];
    *(uint4 *)(param_1 + 10) = (int4)param_1[10] - uVar1;
    if (piVar4 != (int8 *)0x0) {
      (**(code **)(*piVar4 + 0x28))(piVar4,uVar1);
    }
  }
  *(uint4 *)(param_1 + 7) = (int4)param_1[7] + uVar3;
  if (*(code **)(*param_1 + 0x260) != (code *)0x11f7e91b0) {
    (**(code **)(*param_1 + 0x260))(param_1,uVar3);
  }
  pcVar5 = *(code **)(*(int8 *)param_1[6] + 0x278);
  if (pcVar5 == (code *)0x11f7e96f0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96c160,0x81);
  }
  else {
    (*pcVar5)((int8 *)param_1[6],uVar3,&xStack_4);
  }
  pcVar5 = *(code **)(*(int8 *)param_1[3] + 0x88);
  if (pcVar5 != (code *)0x11f7e9320) {
    (*pcVar5)((int8 *)param_1[3],xStack_4);
  }
  piVar4 = (int8 *)param_1[5];
  if (piVar4 != (int8 *)0x0) {
    (**(code **)(*piVar4 + 0x58))(piVar4,xStack_4);
  }
  if (((*(code **)(*(int8 *)param_1[6] + 0x80) != (code *)0x11f7e93a0) &&
      (cVar2 = (**(code **)(*(int8 *)param_1[6] + 0x80))(), cVar2 != '\0')) && ((int8 *)param_1[5] != (int8 *)0x0)) {
    (**(code **)(*(int8 *)param_1[5] + 0x68))();
  }
  func_0x00011f5fc5c0(param_1);
  piVar4 = (int8 *)param_1[5];
  if (piVar4 == (int8 *)0x0) {
    return;
  }
  (**(code **)(*piVar4 + 0x58))(piVar4,0);
  return;
}
