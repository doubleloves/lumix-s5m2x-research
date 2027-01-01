
void F_4B6B40(uint4 param_1,uint4 param_2,int8 param_3)

{
  xunknown2 xVar1;
  uint4 uVar2;
  xunknown1 xVar3;
  uint4 uVar4;
  uint4 uVar5;
  
  func_0x00011d3c1440(*(int2 *)(*(int8 *)(iRam000000011ceecc20 + 0xcb0) + 0xce) == 0x516,xRam000000011ceecc18,0x26a);
  uVar5 = (param_1 & 0xffff) * 0x3ac + 500;
  uVar4 = uVar5 / 1000;
  xVar1 = (xunknown2)uVar4;
  *(xunknown2 *)(param_3 + 0x10) = xVar1;
  *(xunknown2 *)(param_3 + 0x7c) = xVar1;
  *(xunknown2 *)(param_3 + 0x46) = xVar1;
  uVar5 = uVar5 / 1000;
  uVar2 = 0x516 - uVar5;
  xVar3 = 0;
  if (uVar2 != 0) {
    xVar3 = (xunknown1)
            (((0x515 - uVar5) + (((int4)((99 - (param_2 & 0xffff)) * 0x117 + 0x31) / 99 + 0x3ff) - uVar4) * 0x80) /
            uVar2);
  }
  *(xunknown1 *)(param_3 + 0x44) = xVar3;
  *(xunknown1 *)(param_3 + 0xb0) = xVar3;
  *(xunknown1 *)(param_3 + 0x7a) = xVar3;
  return;
}
