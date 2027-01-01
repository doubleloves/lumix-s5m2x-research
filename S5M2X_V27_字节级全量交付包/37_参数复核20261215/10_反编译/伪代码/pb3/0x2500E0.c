
void F_2500E0(int8 param_1)

{
  int4 iVar1;
  int4 iVar2;
  xunknown4 xVar3;
  xunknown8 xVar4;
  int8 *piVar5;
  xunknown8 in_x4;
  xunknown1 *pxStack_f0;
  xunknown1 *pxStack_e8;
  xunknown8 *pxStack_e0;
  xunknown8 xStack_d8;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  
  piVar5 = *(int8 **)(param_1 + 0x10);
  if (piVar5 == (int8 *)0x0) {
    xStack_28 = 0x3c;
    xStack_30 = 0x11f98a8c0;
  }
  else {
    (**(code **)(*piVar5 + 0x18))(piVar5);
    if (*(int8 *)(param_1 + 0x10) != 0) {
      xVar4 = func_0x00011f6879e0();
      *(xunknown8 *)(param_1 + 0x20) = xVar4;
      xVar4 = func_0x00011f6879c0(*(xunknown8 *)(param_1 + 0x10));
      *(xunknown8 *)(param_1 + 0x28) = xVar4;
      iVar1 = *(int4 *)(*(int8 *)(param_1 + 0x10) + 0x30);
      iVar2 = func_0x00011f687300(*(int8 *)(param_1 + 0x10));
      *(int4 *)(param_1 + 0x30) = iVar1 - iVar2;
      xVar3 = func_0x00011f687300(*(xunknown8 *)(param_1 + 0x10));
      *(xunknown4 *)(param_1 + 0x34) = xVar3;
      *(xunknown4 *)(param_1 + 0x38) = *(xunknown4 *)(*(int8 *)(param_1 + 0x10) + 0x30);
      *(xunknown8 *)(param_1 + 0x40) = *(xunknown8 *)(*(int8 *)(param_1 + 0x10) + 0x38);
      return;
    }
    xStack_28 = 0x5b;
    xStack_30 = 0x11f98a790;
  }
  pxStack_e0 = &xStack_30;
  xStack_d8 = 0xffffff80ffffffd0;
  pxStack_f0 = (xunknown1 *)register0x00000008;
  pxStack_e8 = (xunknown1 *)register0x00000008;
  xStack_20 = in_x4;
  func_0x00011f681fe0(0xffffffff,0x11f9c3c98,&pxStack_f0);
  return;
}
