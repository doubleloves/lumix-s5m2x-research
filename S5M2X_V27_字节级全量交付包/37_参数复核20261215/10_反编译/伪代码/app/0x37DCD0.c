
void F_37DCD0(int8 param_1)

{
  uint1 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  int8 iVar5;
  uint4 uVar6;
  xunknown1 *pxVar7;
  
  iVar5 = iRam000000011cdb3e28;
  if (param_1 != 0) {
    if (*(int4 *)(param_1 + 0xac) != *piRam000000011cdb3e18) {
      uVar1 = *puRam000000011cdb3e20;
      uVar6 = (uint4)uVar1;
      uVar2 = uVar1 - 0x10;
      uVar4 = (uint4)uVar1;
      if ((int4)uVar2 < (int4)(uint4)uVar1) {
        while( true ) {
          pxVar7 = (xunknown1 *)(iRam000000011cdb3e28 + (int8)(int4)uVar6 * 0x96b8);
          if (*(int4 *)(param_1 + 0x6c) == *(int4 *)(pxVar7 + 4)) {
            *piRam000000011cdb3e18 = *(int4 *)(param_1 + 0xac);
            pxVar7[0x6168] = *(xunknown1 *)(param_1 + 0x1921);
            pxVar7[0x6169] = *(xunknown1 *)(param_1 + 0x1922);
            pxVar7[0x616a] = *(xunknown1 *)(param_1 + 0x1923);
            pxVar7[0x616b] = *(xunknown1 *)(param_1 + 0x1924);
            *(xunknown4 *)(pxVar7 + 0x61cc) = *(xunknown4 *)(iRam000000011cdb3e30 + 0x38);
            F_37C400(param_1,iVar5 + (int8)(int4)uVar6 * 0x96b8);
            *(xunknown4 *)(pxVar7 + 4) = *(xunknown4 *)(param_1 + 0x6c);
            func_0x00011ca370a4(pxVar7 + 0x61d0,param_1,0x3498);
            func_0x00011ca3625c(iVar5 + (int8)(int4)uVar6 * 0x96b8 + 0x9668,0,0x4c);
            *pxVar7 = 1;
            return;
          }
          uVar3 = uVar4 - 1;
          if (uVar3 == uVar2) break;
          uVar6 = uVar4 + 0xf;
          if (-1 < (int4)uVar3) {
            uVar6 = uVar3;
          }
          uVar4 = uVar3;
        }
      }
      return;
    }
  }
  return;
}
