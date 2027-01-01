
xunknown8 F_10888B0(int8 param_1,xunknown4 *param_2)

{
  uint4 *puVar1;
  uint4 *puVar2;
  uint4 *puVar3;
  uint4 *puVar4;
  uint4 *puVar5;
  uint4 uVar6;
  uint4 *puVar7;
  int4 iVar8;
  int8 iVar9;
  
  puVar7 = param_2 + 1;
  iVar9 = 0;
  *(xunknown4 *)(param_1 + 0x28) = *param_2;
  do {
    uVar6 = *puVar7;
    puVar1 = puVar7 + 1;
    puVar2 = puVar7 + 2;
    puVar3 = puVar7 + 3;
    puVar4 = puVar7 + 4;
    puVar5 = puVar7 + 5;
    iVar8 = (int4)iVar9;
    iVar9 = iVar9 + 1;
    puVar7 = puVar7 + 6;
    *(uint4 *)(param_1 + (int8)iVar8 * 4 + 0x2c) =
         (uVar6 & 1) << 0xc | ((uint1)*puVar1 & 0x3f) << 0x10 | (*puVar2 & 1) << 0x18 | (*puVar3 & 7) << 8 |
         (*puVar4 & 7) << 4 | *puVar5 & 7;
  } while (iVar9 != 4);
  *(uint4 *)(param_1 + 0x3c) =
       (param_2[0x19] & 1) << 0xc | (*(uint1 *)(param_2 + 0x1a) & 0x3f) << 0x10 | (param_2[0x1b] & 1) << 0x18 |
       (param_2[0x1c] & 7) << 8 | (param_2[0x1d] & 7) << 4 | param_2[0x1e] & 7;
  *(uint4 *)(param_1 + 0x4c) =
       (param_2[0x1f] & 3) << 0xe | (*(uint1 *)(param_2 + 0x20) & 0xf) << 8 |
       (*(uint1 *)((int8)param_2 + 0x81) & 0xf) << 4 | param_2[0x21] & 1;
  return 0;
}
