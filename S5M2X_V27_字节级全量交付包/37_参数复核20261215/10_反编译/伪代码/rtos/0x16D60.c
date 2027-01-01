
uint4 F_16D60(void)

{
  uint4 uVar1;
  xunknown8 xVar2;
  
  xVar2 = func_0x00010f93d330();
  uVar1 = (uint4)((uint8)xVar2 >> 0x10) & 0xffff | 0xffff0000;
  if (-1 < (int4)(uint4)xVar2) {
    uVar1 = (uint4)xVar2;
  }
  return uVar1;
}
