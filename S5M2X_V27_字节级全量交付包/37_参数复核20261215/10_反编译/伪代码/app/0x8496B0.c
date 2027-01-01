
uint8 F_8496B0(void)

{
  uint4 uVar1;
  uint1 uVar2;
  uint8 uVar3;
  
  uVar2 = func_0x00011d27f5e0();
  if ((uVar2 != 0) && (uVar3 = func_0x00011d2768c0(0xc), (uVar3 & 0xff) != 0)) {
    return uVar3;
  }
  func_0x00011d26dde0(1);
  uVar1 = (uint4)(uVar2 & *(int4 *)(iRam000000011d26d998 + 4) == 0);
  uVar3 = (uint8)uVar1;
  if (uVar1 != 0) {
    func_0x00011d26d680();
    return uVar3 & 0xffffffff;
  }
  uVar1 = (uint4)(*(int4 *)(iRam000000011d26d998 + 4) != 0) & (uVar2 ^ 1);
  if (uVar1 != 0) {
    *(xunknown4 *)(iRam000000011d26d998 + 4) = 0;
  }
  return (uint8)uVar1;
}
