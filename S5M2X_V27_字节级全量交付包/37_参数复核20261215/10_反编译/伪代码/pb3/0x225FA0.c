
void F_225FA0(xunknown8 *param_1,xunknown4 param_2,uint8 param_3,uint8 param_4,uint4 param_5)

{
  uint8 uVar1;
  int4 iVar2;
  xunknown8 xVar3;
  xunknown8 xVar4;
  int8 iVar5;
  xunknown8 xStack_10;
  uint8 uStack_8;
  
  param_4 = param_4 & 0xffffffff;
  param_3 = param_3 & 0xffffffff;
  func_0x00011f665e30();
  *param_1 = 0x11f9d6360;
  *(uint4 *)(param_1 + 0x12) = param_5 | 0x2000000;
  iVar2 = func_0x00011f7fd800(param_2,&xStack_10,&uStack_8);
  if (iVar2 != 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f97b2b0,0x11);
    xVar3 = func_0x00011f61c840(param_2);
    xVar4 = func_0x00011f61c810(iVar2);
    func_0x00011f686ab0(param_1,0x11f9d6430,xVar3,param_2,xVar4);
    return;
  }
  xVar3 = func_0x00011f61c840(param_2);
  xVar4 = func_0x00011f61c810(0);
  func_0x00011f686a90(param_1,0x11f9d63f8,xVar3,xVar4,xStack_10,uStack_8);
  if (param_3 < uStack_8) {
    func_0x00011f686a90(param_1,0x11f9d6458,uStack_8,param_3);
    uStack_8 = param_3;
  }
  xStack_10 = func_0x00011f67b7c0(xStack_10);
  uVar1 = 0;
  if (param_4 != 0) {
    uVar1 = uStack_8 / param_4;
  }
  uStack_8 = uVar1 * param_4;
  iVar5 = func_0x00011f686a10(0x58,0x11ecabee8);
  if (iVar5 != 0) {
    func_0x00011f687530(iVar5,xStack_10,uStack_8 & 0xffffffff);
  }
  param_1[2] = iVar5;
  func_0x00011f665e80(param_1);
  return;
}
