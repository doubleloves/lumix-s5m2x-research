
xunknown4 F_BB5E80(uint4 param_1,uint8 param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  int4 iVar5;
  xunknown4 xVar6;
  uint8 uVar7;
  uint4 uVar8;
  xunknown1 axStack_38 [4];
  char cStack_34;
  xunknown1 axStack_30 [16];
  uint8 uStack_20;
  
  uVar4 = func_0x00011ca3773c();
  iVar1 = iRam000000011d5ebf70;
  uVar3 = 1 << (uint8)(param_1 & 0x1f);
  uVar8 = (uint4)(param_2 & 0xff);
  if (uVar8 == (uVar4 & 0xff)) {
    iVar2 = (uint8)(param_1 >> 5) + 0x20;
    *(uint4 *)(iRam000000011d5ebf70 + iVar2 * 4) = *(uint4 *)(iRam000000011d5ebf70 + iVar2 * 4) | uVar3;
    uVar7 = func_0x00011ca3773c();
    *(uint8 *)(iVar1 + ((uint8)param_1 + 0xc00) * 8) = uVar7 & 0xff;
    return 0;
  }
  iVar1 = (uint8)(param_1 >> 5) + 0x20;
  *(uint4 *)(iRam000000011d5ebf70 + iVar1 * 4) = *(uint4 *)(iRam000000011d5ebf70 + iVar1 * 4) & (uVar3 ^ 0xffffffff);
  iVar5 = func_0x00011d606380((uint8)param_1,axStack_38);
  if (iVar5 != 0 || (3 < uVar8 || cStack_34 != '\0')) {
    return 3;
  }
  uStack_20 = (uint8)*(uint4 *)(iRam000000011d5ebf78 + (param_2 & 0xff) * 4);
  iVar5 = func_0x00011ca368fc(param_1,axStack_30);
  xVar6 = 0;
  if (iVar5 != 0) {
    xVar6 = 9;
  }
  return xVar6;
}
