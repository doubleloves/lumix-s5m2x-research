
xunknown8 F_147A20(int8 param_1,xunknown8 *param_2)

{
  int4 iVar1;
  int8 *piVar2;
  xunknown8 xStack_8;
  
  piVar2 = *(int8 **)(param_1 + 8);
  if ((piVar2 == (int8 *)0x0) || (*(int8 *)(param_1 + 0x10) == 0)) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a6c8,0x94);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9b8238,0x94);
    return 1;
  }
  xStack_8 = *param_2;
  iVar1 = (**(code **)(*piVar2 + 0x70))(piVar2,*(int8 *)(param_1 + 0x10),0x1000305,&xStack_8,8);
  if (iVar1 == 0) {
    return 0;
  }
  func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93a6c8,0x99);
  func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,2,0x11f9b8238,0x99);
  return 2;
}
