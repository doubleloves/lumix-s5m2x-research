
uint8 F_3E7930(xunknown4 param_1)

{
  xunknown4 xVar1;
  uint1 uVar2;
  uint4 *puVar3;
  uint8 uVar4;
  code *pcVar5;
  
  func_0x00011ce3f3c0(1,xRam000000011ce1d970,param_1);
  uVar4 = func_0x00011ce23f70();
  if ((uVar4 & 0xff) != 0) {
    return uVar4;
  }
  func_0x00011ce20690();
  func_0x00011ce3f3c0(2,xRam000000011ce22788,*puRam000000011ce22780,0);
  xVar1 = *pxRam000000011ce22790;
  func_0x00011ce40f80(xVar1);
  if (*piRam000000011ce22798 == 2) {
    func_0x00011d3c1460(0,0,xRam000000011ce227a0,0x167);
  }
  puVar3 = puRam000000011ce22780;
  uVar4 = (uint8)*puRam000000011ce22780;
  uVar2 = *(uint1 *)(iRam000000011ce227a8 + uVar4 * 0x40);
  if (uVar2 == 0) {
    func_0x00011ce3f3c0(2,xRam000000011ce227b8,uVar4,0);
  }
  else {
    pcVar5 = *(code **)(iRam000000011ce227a8 + uVar4 * 0x40 + 8);
    func_0x00011ce3f3c0(2,xRam000000011ce227b0,uVar4,0);
    *puVar3 = 0;
    if (pcVar5 != (code *)0x0) {
      (*pcVar5)();
      func_0x00011ce41000(xVar1);
      return (uint8)(uint4)uVar2;
    }
  }
  func_0x00011ce41000(xVar1);
  return (uint8)uVar2;
}
