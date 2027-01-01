
void F_226110(xunknown8 *param_1,xunknown8 param_2,uint4 param_3,uint4 param_4,uint4 param_5)

{
  int4 iVar1;
  uint4 uVar2;
  int4 iVar3;
  xunknown4 xVar4;
  int8 iVar5;
  xunknown8 xVar6;
  xunknown1 *pxStack_f0;
  xunknown1 *pxStack_e8;
  int8 iStack_e0;
  xunknown8 xStack_d8;
  
  func_0x00011f665e30();
  *param_1 = 0x11f9d6360;
  *(uint4 *)(param_1 + 0x12) = param_5 | 0x2000000;
  iVar5 = func_0x00011f686a10(0x58,0x11ecabee8);
  if (iVar5 != 0) {
    uVar2 = 0;
    if (param_4 != 0) {
      uVar2 = param_3 / param_4;
    }
    func_0x00011f687530(iVar5,param_2,uVar2 * param_4);
  }
  param_1[2] = iVar5;
  if (param_1[2] == 0) {
    iStack_e0 = (int8)register0x00000008 + -0x30;
    xStack_d8 = 0xffffff80ffffffd0;
    pxStack_f0 = (xunknown1 *)register0x00000008;
    pxStack_e8 = (xunknown1 *)register0x00000008;
    func_0x00011f681fe0(0xffffffff,0x11f9c3c98,&pxStack_f0);
    return;
  }
  xVar6 = func_0x00011f6879e0();
  param_1[4] = xVar6;
  xVar6 = func_0x00011f6879c0(param_1[2]);
  param_1[5] = xVar6;
  iVar1 = *(int4 *)(param_1[2] + 0x30);
  iVar3 = func_0x00011f687300(param_1[2]);
  *(int4 *)(param_1 + 6) = iVar1 - iVar3;
  xVar4 = func_0x00011f687300(param_1[2]);
  *(xunknown4 *)((int8)param_1 + 0x34) = xVar4;
  *(xunknown4 *)(param_1 + 7) = *(xunknown4 *)(param_1[2] + 0x30);
  param_1[8] = *(xunknown8 *)(param_1[2] + 0x38);
  return;
}
