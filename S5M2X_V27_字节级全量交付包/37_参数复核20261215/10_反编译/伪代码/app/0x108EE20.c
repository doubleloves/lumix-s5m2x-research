
xunknown8 F_108EE20(int8 param_1,uint4 *param_2)

{
  uint4 *puVar1;
  int8 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  int8 iVar7;
  uint4 *puVar8;
  int8 iVar9;
  uint4 *puVar10;
  
  puVar10 = param_2 + 0x10;
  iVar9 = 0;
  *(uint4 *)(param_1 + 4) = *(uint4 *)(param_1 + 4) & 0xffffffe0 | *(uint4 *)(param_1 + 4) & 0xf | (*param_2 & 1) << 4
  ;
  *(uint4 *)(param_1 + 8) = param_2[1] & 1 | (param_2[2] & 3) << 6;
  *(uint4 *)(param_1 + 0xc) = (uint4)(uint1)param_2[3];
  *(uint4 *)(param_1 + 0xa0) =
       *(uint1 *)((int8)param_2 + 0xd) & 7 | (*(uint1 *)((int8)param_2 + 0xe) & 7) << 4 | (param_2[4] & 1) << 8;
  uVar6 = param_2[6];
  *(uint4 *)(param_1 + 0xa8) = param_2[5];
  *(uint4 *)(param_1 + 0xac) = (uint4)(uint2)uVar6;
  *(uint4 *)(param_1 + 0xb0) = param_2[7];
  *(uint4 *)(param_1 + 0xb4) = param_2[8];
  *(uint4 *)(param_1 + 0xb8) = param_2[9];
  uVar6 = param_2[0xc];
  uVar3 = param_2[0xd];
  uVar4 = param_2[0xe];
  uVar5 = param_2[0xf];
  *(uint4 *)(param_1 + 0xc0) = CONCAT22((int2)param_2[0xb],(int2)param_2[10]);
  *(uint4 *)(param_1 + 0xc4) = CONCAT22((int2)uVar3,(int2)uVar6);
  *(uint4 *)(param_1 + 200) = CONCAT22((int2)uVar5,(int2)uVar4);
  do {
    iVar7 = 0;
    puVar8 = puVar10;
    do {
      iVar2 = param_1 + (iVar9 * 6 + iVar7) * 8;
      iVar7 = iVar7 + 1;
      *(xunknown8 *)(iVar2 + 0x100) = *(xunknown8 *)puVar8;
      puVar1 = puVar8 + 0x30;
      puVar8 = puVar8 + 2;
      *(xunknown8 *)(iVar2 + 0x200) = *(xunknown8 *)puVar1;
    } while (iVar7 != 6);
    iVar9 = iVar9 + 1;
    puVar10 = puVar10 + 0xc;
  } while (iVar9 != 4);
  *(uint4 *)(param_1 + 0x400) =
       (uint1)param_2[0x70] & 3 | (param_2[0x71] & 1) << 2 | (param_2[0x72] & 1) << 3 | (param_2[0x73] & 3) << 4;
  *(uint4 *)(param_1 + 0x404) = (uint2)param_2[0x74] & 0x3fff;
  *(uint4 *)(param_1 + 0x408) = param_2[0x75] & 3;
  *(uint4 *)(param_1 + 0x40c) = (uint1)param_2[0x76] & 0x1f | (*(uint2 *)((int8)param_2 + 0x1da) & 0x1fff) << 0x10;
  *(uint4 *)(param_1 + 0x410) = (uint1)param_2[0x77] & 0x7f;
  *(uint4 *)(param_1 + 0x414) = *(uint1 *)((int8)param_2 + 0x1dd) & 3;
  return 0;
}
