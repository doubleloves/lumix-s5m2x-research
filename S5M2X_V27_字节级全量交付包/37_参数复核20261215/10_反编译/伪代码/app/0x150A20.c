
int4 F_150A20(uint4 param_1,int4 *param_2)

{
  int4 iVar1;
  uint4 uVar2;
  uint8 uVar3;
  int4 iVar4;
  uint8 uVar5;
  int4 *piVar6;
  
  piVar6 = param_2 + 2;
  uVar2 = param_2[2];
  if (uVar2 == 0) {
    uVar2 = 0;
  }
  else {
    uVar5 = 1;
    if (uVar2 < param_1) {
      do {
        uVar2 = (int4)uVar5 + 1;
        uVar5 = (uint8)uVar2;
        uVar3 = -(uint8)(uVar2 >> 0x1f) & 0xfffffff800000000 | uVar5 << 3;
        piVar6 = (int4 *)((int8)param_2 + uVar3);
        uVar2 = *(uint4 *)((int8)param_2 + uVar3);
        if (uVar2 == 0) break;
      } while (uVar2 < param_1);
      param_2 = (int4 *)((int8)param_2 + (uVar3 - 8));
    }
  }
  iVar1 = uVar2 - *param_2;
  iVar4 = 0;
  if (iVar1 != 0) {
    iVar4 = 0;
    if (iVar1 != 0) {
      iVar4 = (int4)((param_1 - *param_2) * piVar6[1] + (uVar2 - param_1) * param_2[1]) / iVar1;
    }
  }
  return iVar4;
}
