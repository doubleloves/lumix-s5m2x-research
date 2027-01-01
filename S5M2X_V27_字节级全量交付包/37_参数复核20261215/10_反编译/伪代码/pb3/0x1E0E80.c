
uint4 F_1E0E80(xunknown8 param_1,uint4 *param_2,int8 param_3,uint4 param_4,char param_5)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint8 uVar4;
  uint4 auStack_8 [2];
  
  if (param_2 == (uint4 *)0x0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b5f0,0x141);
    return 0;
  }
  if ((uint4 *)(param_3 + (uint8)param_4) < param_2 + 1) {
    uVar4 = (uint8)((param_4 + (int4)param_3) - (int4)param_2);
    func_0x00011f41615c(auStack_8,param_2,uVar4);
    iVar1 = (int8)param_2 + uVar4;
    param_2 = auStack_8;
    func_0x00011f41615c((int8)param_2 + uVar4,iVar1,4 - uVar4);
  }
  uVar2 = *param_2;
  uVar3 = (uVar2 & 0xff00ff00) >> 8 | (uVar2 & 0xff00ff) << 8;
  uVar3 = uVar3 >> 0x10 | uVar3 << 0x10;
  if (param_5 != '\0') {
    uVar3 = uVar2;
  }
  return uVar3;
}
