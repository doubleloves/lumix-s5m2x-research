
uint4 F_F77F0(int8 param_1)

{
  xunknown4 xVar1;
  uint4 uVar2;
  uint4 uVar3;
  int8 iVar4;
  
  iVar4 = iRam000000011cb2d8d8;
  if ((param_1 == 0) || (*(int4 *)(iRam000000011cb2d8d8 + 0x17e4) == 0)) {
    return 0;
  }
  xVar1 = *pxRam000000011cb2d8e0;
  func_0x00011ca3656c(xVar1);
  uVar2 = *(uint4 *)(iVar4 + 0x17e4);
  uVar3 = uVar2;
  if ((uVar2 & 1) != 0) {
    func_0x00011cb87c60(param_1,iVar4,0x518);
    uVar3 = *(uint4 *)(iVar4 + 0x17e4);
  }
  if ((uVar3 >> 1 & 1) != 0) {
    func_0x00011cb87c60(param_1 + 0x518,xRam000000011cb2d8e8,0x40);
    uVar3 = *(uint4 *)(iRam000000011cb2d8d8 + 0x17e4);
  }
  if ((uVar3 >> 2 & 1) != 0) {
    func_0x00011cb87c60(param_1 + 0x558,xRam000000011cb2d8f0,0x9a0);
  }
  *(xunknown4 *)(iRam000000011cb2d8d8 + 0x17e4) = 0;
  func_0x00011ca369ac(xVar1);
  return uVar2;
}
