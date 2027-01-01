
xunknown8 F_108DDE0(int8 param_1,xunknown4 *param_2)

{
  uint4 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  uint2 uVar8;
  
  uVar2 = *(uint1 *)(param_2 + 1);
  uVar1 = *(uint4 *)(param_1 + 0x104);
  uVar3 = *(uint1 *)((int8)param_2 + 5);
  uVar4 = *(uint1 *)((int8)param_2 + 6);
  uVar5 = *(uint2 *)(param_2 + 2);
  uVar6 = *(uint2 *)((int8)param_2 + 10);
  uVar7 = *(uint2 *)(param_2 + 3);
  uVar8 = *(uint2 *)((int8)param_2 + 0xe);
  *(xunknown4 *)(param_1 + 0x100) = *param_2;
  *(uint4 *)(param_1 + 0x104) =
       uVar1 & 0xff800000 |
       uVar1 & 0x8000 | uVar1 & 0x80 | uVar1 & 0xf | (uVar2 & 7) << 4 | (uVar3 & 0x7f) << 8 | (uVar4 & 0x7f) << 0x10;
  *(uint4 *)(param_1 + 0x10c) = uVar5 & 0x3ff | (uVar6 & 0x3ff) << 0x10;
  *(uint4 *)(param_1 + 0x110) = uVar7 & 0x3ff | (uint4)((((uint8)uVar8 & 0x3ff) << 0x30) >> 0x20);
  return 0;
}
