
uint4 F_4353A0(uint4 param_1)

{
  xunknown8 xVar1;
  uint4 uVar2;
  uint8 uVar3;
  
  xVar1 = xRam000000011ce6b430;
  uVar3 = (uint8)param_1;
  func_0x00011d3c1460(param_1 < 0x22b8e3a,uVar3,xRam000000011ce6b430,0x2e4);
  func_0x00011d3c1460(0x56f4de < param_1,uVar3,xVar1,0x2e5);
  uVar2 = 0;
  if (uVar3 != 0) {
    uVar2 = (uint4)(((uint8)(param_1 >> 1) + 0xf42400000) / uVar3);
  }
  if (0x2cec < (uVar2 & 0xffff)) {
    uVar2 = 0x2cec;
  }
  if ((uVar2 & 0xffff) < 0x708) {
    uVar2 = 0x708;
  }
  return uVar2;
}
