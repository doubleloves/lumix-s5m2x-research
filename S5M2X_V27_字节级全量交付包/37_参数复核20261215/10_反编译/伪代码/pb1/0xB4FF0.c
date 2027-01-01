
void F_B4FF0(char param_1)

{
  xunknown8 xVar1;
  xunknown4 xVar2;
  int8 iVar3;
  int4 iVar4;
  xunknown1 axStack_10 [16];
  
  func_0x00011d12f2d0(xRam000000011ee6b188);
  xVar1 = xRam000000011ee6b190;
  iVar4 = 0;
  do {
    func_0x00011d12f2d0(xVar1,iVar4);
    if (param_1 == '\x01') {
      iVar3 = func_0x00011d5be780(0x15,0x60,0x60,0,axStack_10);
      func_0x00011d5be350();
      xVar2 = func_0x00011d58d900();
      func_0x00011d12f2d0(xRam000000011ee6b1a8,iVar3,xVar2);
      if (iVar3 != 0) {
        func_0x00011d5bdb40(iVar3);
        xVar2 = func_0x00011d58d900();
        func_0x00011d12f2d0(xRam000000011ee6b1a0,xVar2);
      }
    }
    else if (param_1 == '\x02') {
      iVar3 = func_0x00011d5c4330(0x3f800000,0,0,3,0,0,0xfff);
      xVar2 = func_0x00011d58d900();
      func_0x00011d12f2d0(xRam000000011ee6b1b0,iVar3,xVar2);
      func_0x00011d5c5240(iVar3,2);
      if (iVar3 != 0) {
        func_0x00011d5c4640(iVar3);
        xVar2 = func_0x00011d58d900();
        func_0x00011d12f2d0(xRam000000011ee6b1b8,xVar2);
      }
    }
    else {
      iVar3 = func_0x00011d5bd790(2,0x60,0x60,1);
      func_0x00011d5be350();
      xVar2 = func_0x00011d58d900();
      func_0x00011d12f2d0(xRam000000011ee6b198,iVar3,xVar2);
      if (iVar3 != 0) {
        func_0x00011d5bdb40(iVar3);
        xVar2 = func_0x00011d58d900();
        func_0x00011d12f2d0(xRam000000011ee6b1a0,xVar2);
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 != 0x100);
  func_0x00011d12f2d0(xRam000000011ee6b1c0);
  return;
}
