
xunknown8 F_108C950(int8 param_1,uint2 *param_2)

{
  uint2 uVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  uint2 uVar8;
  uint2 uVar9;
  uint8 uVar10;
  uint8 uVar11;
  uint8 uVar12;
  uint8 uVar13;
  uint8 uVar14;
  uint8 uVar15;
  uint8 uVar16;
  uint8 uVar17;
  uint8 uVar18;
  
  *(uint8 *)(param_1 + 0x118) =
       (uint8)*param_2 & 0xfff | ((uint8)param_2[1] & 0xfff) << 0x10 | ((uint8)param_2[2] & 0xfff) << 0x20;
  uVar1 = param_2[6];
  uVar2 = param_2[7];
  uVar10 = uRam000000011dac2a38 & 0xfe00;
  uVar3 = param_2[8];
  uVar11 = uRam000000011dac2a38 & 0xfffffe0000000000;
  uVar12 = uRam000000011dac2a38 & 0xfe000000;
  uVar4 = param_2[9];
  uVar5 = param_2[10];
  uVar13 = uRam000000011dac2a40 & 0xfe00;
  uVar6 = param_2[0xb];
  uVar14 = uRam000000011dac2a40 & 0xfffffe0000000000;
  uVar15 = uRam000000011dac2a40 & 0xfe000000;
  uVar7 = param_2[0xc];
  uVar8 = param_2[0xd];
  uVar16 = uRam000000011dac2a48 & 0xfe00;
  uVar9 = param_2[0xe];
  uVar17 = uRam000000011dac2a48 & 0xfffffe0000000000;
  uVar18 = uRam000000011dac2a48 & 0xfe000000;
  *(uint8 *)(param_1 + 0x120) =
       uRam000000011dac2a30 & 0xfffffe0000000000 |
       uRam000000011dac2a30 & 0xfe000000 |
       uRam000000011dac2a30 & 0xfe00 | (uint8)param_2[3] & 0x1ff | ((uint8)param_2[4] & 0x1ff) << 0x10 |
       ((uint8)param_2[5] & 0x1ff) << 0x20;
  *(uint8 *)(param_1 + 0x128) =
       uVar11 | uVar12 | uVar10 | (uint8)uVar1 & 0x1ff | ((uint8)uVar2 & 0x1ff) << 0x10 |
                ((uint8)uVar3 & 0x1ff) << 0x20;
  *(uint8 *)(param_1 + 0x130) =
       uVar14 | uVar15 | uVar13 | (uint8)uVar4 & 0x1ff | ((uint8)uVar5 & 0x1ff) << 0x10 |
                ((uint8)uVar6 & 0x1ff) << 0x20;
  *(uint8 *)(param_1 + 0x138) =
       uVar17 | uVar18 | uVar16 | (uint8)uVar7 & 0x1ff | ((uint8)uVar8 & 0x1ff) << 0x10 |
                ((uint8)uVar9 & 0x1ff) << 0x20;
  *(uint8 *)(param_1 + 0x140) =
       ((uint8)param_2[0xf] & 0x1ff) << 0x10 | (uint8)param_2[0x10] & 0x1ff | ((uint8)param_2[0x11] & 0x1ff) << 0x20;
  *(uint4 *)(param_1 + 0x148) = (param_2[0x12] & 0x3fff) << 0x10 | param_2[0x13] & 0x3fff;
  return 0;
}
