
xunknown8 F_1089280(int8 param_1,uint4 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  int8 iVar5;
  uint2 *puVar6;
  uint4 *puVar7;
  
  *(uint4 *)(param_1 + 8) = *param_2 & 3 | (param_2[1] & 3) << 4 | (param_2[2] & 7) << 8;
  *(uint4 *)(param_1 + 0xc) = (uint2)param_2[3] & 0x3ff;
  *(uint4 *)(param_1 + 0x10) = *(uint2 *)((int8)param_2 + 0xe) & 0x3fff;
  puVar6 = (uint2 *)((int8)param_2 + 0x12);
  *(uint4 *)(param_1 + 0xa0) = (uint4)(uint2)param_2[4];
  iVar5 = 0;
  puVar7 = param_2 + 0xe;
  do {
    uVar3 = *puVar6;
    uVar4 = puVar6[8];
    uVar2 = *puVar7;
    iVar1 = param_1 + iVar5 * 4;
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 1;
    *(uint4 *)(iVar1 + 0x60) = uVar3 & 0x3fff;
    *(uint4 *)(iVar1 + 0x80) = uVar4 & 0x3fff;
    *(uint4 *)(iVar1 + 0x40) = uVar2 & 0xf;
    puVar7 = puVar7 + 1;
  } while (iVar5 != 8);
  uVar2 = param_2[0xd];
  *(uint4 *)(param_1 + 0xac) = *(uint2 *)((int8)param_2 + 0x32) & 0x3fff;
  *(uint4 *)(param_1 + 0xb0) = (uint2)uVar2 & 0x3fff;
  return 0;
}
