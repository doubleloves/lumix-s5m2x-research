
xunknown8 F_10B1820(uint4 param_1,int4 *param_2)

{
  uint2 *puVar1;
  uint2 *puVar2;
  uint2 *puVar3;
  uint4 *puVar4;
  int4 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  int4 iVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  
  if (param_2 == (int4 *)0x0) {
    return 2;
  }
  if (param_2[1] == 1) {
    uVar12 = (uint4)*(uint1 *)(param_2 + 0x2d);
    uVar7 = (uint4)*(uint1 *)((int8)param_2 + 0xb5);
    uVar11 = (uint4)*(uint1 *)((int8)param_2 + 0xb6);
    uVar9 = (uint4)*(uint1 *)((int8)param_2 + 0xb7);
    uVar8 = param_2[0x2e];
    iVar5 = 1;
  }
  else {
    if (param_2[1] == 2) {
      uVar12 = (uint4)*(uint1 *)(param_2 + 0x2d);
      uVar7 = (uint4)*(uint1 *)((int8)param_2 + 0xb5);
      uVar11 = (uint4)*(uint1 *)((int8)param_2 + 0xb6);
      uVar9 = (uint4)*(uint1 *)((int8)param_2 + 0xb7);
      uVar6 = 1;
      iVar5 = 1;
      uVar8 = param_2[0x2e];
      iVar10 = param_2[3];
      goto joined_r0x00011dae7c38;
    }
    uVar8 = 0;
    uVar9 = 0;
    uVar11 = 0x40;
    uVar7 = 0;
    uVar12 = 0x40;
    iVar5 = 0;
  }
  uVar6 = 0;
  iVar10 = param_2[3];
joined_r0x00011dae7c38:
  uVar13 = iVar10 - 1;
  if (3 < uVar13) {
    iVar10 = 0;
  }
  else {
    iVar10 = *(int4 *)(iRam000000011dae7c70 + (uint8)uVar13 * 4);
  }
  uVar13 = (uint4)(3 >= uVar13);
  uVar14 = (uint4)(*param_2 == 2);
  if ((param_1 & 0xfffffffd) == 0) {
    *piRam000000011dae7c78 = *param_2;
    uRam0000000016303a00 = uRam0000000016303a00 & 0xfffffffe | uVar14;
    uRam0000000016303a04 = uVar13 << 0xc | iVar10 << 8 | param_2[2] & 1U;
    uRam0000000016303a08 = (*(uint2 *)((int8)param_2 + 0x46) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 4) & 0x3ff;
    uRam0000000016303a0c = *(uint2 *)(param_2 + 0x1f) & 0x3ff;
    uRam0000000016303a14 =
         iVar5 << 0x14 | uVar6 << 0xc | uVar6 << 8 | uVar6 << 4 | (uVar8 & 1) << 0x10 | (uVar8 & 1) << 0x18 | uVar6;
    uRam0000000016303a10 = (uVar7 & 0x7f) << 8 | (uVar11 & 0x7f) << 0x10 | (uVar9 & 0x7f) << 0x18 | uVar12 & 0x7f;
    uRam0000000016303a18 =
         (uint4)*(uint1 *)(param_2 + 0x2c) << 0x10 | (uint4)*(uint1 *)((int8)param_2 + 0x7a) << 8 |
         (uint4)*(uint1 *)(param_2 + 0x11);
    puVar3 = (uint2 *)((int8)param_2 + 0x12);
    puVar4 = (uint4 *)0x16303a40;
    do {
      *puVar4 = (puVar3[1] & 0xfff) << 0x10 | *puVar3 & 0xfff;
      puVar4[0x10] = (puVar3[0x1c] & 0xfff) << 0x10 | puVar3[0x1b] & 0xfff;
      puVar1 = puVar3 + 0x37;
      puVar2 = puVar3 + 0x36;
      puVar3 = puVar3 + 2;
      puVar4[0x20] = (*puVar1 & 0xfff) << 0x10 | *puVar2 & 0xfff;
      puVar4 = puVar4 + 1;
    } while (puVar4 != (uint4 *)0x16303a70);
    uRam0000000016303a70 = *(uint2 *)((int8)param_2 + 0x42) & 0xfff;
    uRam0000000016303ab0 = *(uint2 *)(param_2 + 0x1e) & 0xfff;
    uRam0000000016303af0 = *(uint2 *)((int8)param_2 + 0xae) & 0xfff;
    uRam0000000016303b00 = (*(uint2 *)((int8)param_2 + 0xbe) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x2f) & 0x3ff;
    uRam0000000016303b04 = *(uint2 *)(param_2 + 0x30) & 0x3ff;
  }
  if (1 < param_1 - 1) {
    return 0;
  }
  piRam000000011dae7c78[1] = *param_2;
  uRam0000000016383a00 = uRam0000000016383a00 & 0xfffffffe | uVar14;
  uRam0000000016383a04 = uVar13 << 0xc | iVar10 << 8 | param_2[2] & 1U;
  uRam0000000016383a08 = (*(uint2 *)((int8)param_2 + 0x46) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 4) & 0x3ff;
  uRam0000000016383a0c = *(uint2 *)(param_2 + 0x1f) & 0x3ff;
  uRam0000000016383a14 =
       uVar6 << 8 | uVar6 << 4 | iVar5 << 0x14 | uVar6 << 0xc | (uVar8 & 1) << 0x10 | (uVar8 & 1) << 0x18 | uVar6;
  uRam0000000016383a10 = (uVar7 & 0x7f) << 8 | (uVar11 & 0x7f) << 0x10 | (uVar9 & 0x7f) << 0x18 | uVar12 & 0x7f;
  uRam0000000016383a18 =
       (uint4)*(uint1 *)(param_2 + 0x2c) << 0x10 | (uint4)*(uint1 *)((int8)param_2 + 0x7a) << 8 |
       (uint4)*(uint1 *)(param_2 + 0x11);
  puVar3 = (uint2 *)((int8)param_2 + 0x12);
  puVar4 = (uint4 *)0x16383a40;
  do {
    *puVar4 = (puVar3[1] & 0xfff) << 0x10 | *puVar3 & 0xfff;
    puVar4[0x10] = (puVar3[0x1c] & 0xfff) << 0x10 | puVar3[0x1b] & 0xfff;
    puVar1 = puVar3 + 0x37;
    puVar2 = puVar3 + 0x36;
    puVar3 = puVar3 + 2;
    puVar4[0x20] = (*puVar1 & 0xfff) << 0x10 | *puVar2 & 0xfff;
    puVar4 = puVar4 + 1;
  } while (puVar4 != (uint4 *)0x16383a70);
  uRam0000000016383a70 = *(uint2 *)((int8)param_2 + 0x42) & 0xfff;
  uRam0000000016383ab0 = *(uint2 *)(param_2 + 0x1e) & 0xfff;
  uRam0000000016383af0 = *(uint2 *)((int8)param_2 + 0xae) & 0xfff;
  uRam0000000016383b00 = (*(uint2 *)((int8)param_2 + 0xbe) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x2f) & 0x3ff;
  uRam0000000016383b04 = *(uint2 *)(param_2 + 0x30) & 0x3ff;
  return 0;
}
