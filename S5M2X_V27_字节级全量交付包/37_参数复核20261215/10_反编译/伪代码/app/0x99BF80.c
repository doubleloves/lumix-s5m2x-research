
uint4 F_99BF80(int2 param_1,int2 param_2,int2 param_3,uint4 param_4,uint4 param_5)

{
  int4 iVar1;
  uint4 uVar2;
  int4 iVar3;
  int4 iVar4;
  int4 iVar5;
  uint4 uVar6;
  
  iVar1 = (int4)param_1;
  iVar4 = (int4)param_2;
  iVar5 = (int4)param_3;
  iVar3 = iVar4;
  uVar6 = param_4 & 0xffff;
  uVar2 = param_5 & 0xffff;
  if (iVar4 <= iVar5) {
    iVar3 = iVar5;
    iVar5 = iVar4;
    uVar6 = param_5 & 0xffff;
    uVar2 = param_4 & 0xffff;
  }
  if (iVar5 < iVar1) {
    if (iVar3 <= iVar1) {
      return uVar6;
    }
    if (iVar5 != iVar3) {
      iVar1 = (iVar1 - iVar5) * (uVar6 - uVar2);
      iVar3 = iVar3 - iVar5;
      if (iVar1 < 0) {
        iVar4 = 0;
        if (iVar3 != 0) {
          iVar4 = (iVar1 - ((iVar3 + 1) / 2 + -1)) / iVar3;
        }
      }
      else {
        iVar4 = 0;
        if (iVar3 != 0) {
          iVar4 = (iVar1 + iVar3 / 2) / iVar3;
        }
      }
      uVar2 = uVar2 + iVar4 & 0xffff;
    }
  }
  return uVar2;
}
