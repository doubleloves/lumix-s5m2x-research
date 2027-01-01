
void F_1082F40(uint8 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  int8 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  int8 iVar13;
  uint8 uVar14;
  xunknown8 *pxVar15;
  uint4 auStack_8c [20];
  xunknown8 xStack_3c;
  xunknown8 xStack_34;
  xunknown8 xStack_2c;
  xunknown8 xStack_24;
  xunknown8 xStack_1c;
  xunknown8 xStack_14;
  xunknown8 xStack_c;
  uint4 uStack_4;
  
  iVar3 = iRam000000011dab91e0;
  param_1 = param_1 & 0xff;
  auStack_8c[0] = 0;
  auStack_8c[1] = 0;
  auStack_8c[2] = 0;
  auStack_8c[3] = 0;
  auStack_8c[4] = 0;
  auStack_8c[5] = 0;
  auStack_8c[6] = 0;
  auStack_8c[7] = 0;
  auStack_8c[8] = 0;
  auStack_8c[9] = 0;
  auStack_8c[10] = 0;
  auStack_8c[0xb] = 0;
  auStack_8c[0xc] = 0;
  auStack_8c[0xd] = 0;
  auStack_8c[0xe] = 0;
  auStack_8c[0xf] = 0;
  auStack_8c[0x10] = 0;
  auStack_8c[0x11] = 0;
  auStack_8c[0x12] = 0;
  auStack_8c[0x13] = 0;
  xStack_34 = 0;
  xStack_2c = 0;
  xStack_24 = 0;
  xStack_1c = 0;
  xStack_14 = 0;
  iVar13 = iRam000000011dab91e0 + param_1 * 0x8000;
  xStack_c = 0;
  uStack_4 = 0;
  uVar4 = *(uint4 *)(iVar13 + 0x101110);
  uVar5 = *(uint4 *)(iVar13 + 0x10110c);
  uVar6 = *(uint4 *)(iVar13 + 0x101910);
  uVar7 = *(uint4 *)(iVar13 + 0x10190c);
  uVar14 = 0;
  do {
    iVar13 = iRam000000011dab91e0 + (param_1 * 0x80 + uVar14) * 0x100;
    uVar1 = (int4)uVar14 + 1;
    auStack_8c[uVar14] = *(uint4 *)(iVar13 + 0x104814);
    auStack_8c[uVar14 + 10] = *(uint4 *)(iVar13 + 0x104810);
    uVar14 = (uint8)uVar1;
  } while (uVar1 != 10);
  iVar13 = iRam000000011dab91e0 + param_1 * 0x8000;
  uVar1 = *(uint4 *)(iVar13 + 0x103e20);
  uVar8 = *(uint4 *)(iVar13 + 0x103e1c);
  uVar9 = *(uint4 *)(iVar13 + 0x103f20);
  uVar10 = *(uint4 *)(iVar13 + 0x103f1c);
  uVar11 = *(uint4 *)(iVar13 + 0x107814);
  uVar12 = *(uint4 *)(iVar13 + 0x107810);
  uVar4 = uVar4 & uVar5;
  uVar6 = uVar6 & uVar7;
  xStack_3c = CONCAT44(uVar6,uVar4);
  uVar14 = 0;
  do {
    *(uint4 *)((int8)&xStack_34 + uVar14 * 4) = auStack_8c[uVar14] & auStack_8c[uVar14 + 10];
    uVar5 = (int4)uVar14 + 1;
    uVar14 = (uint8)uVar5;
  } while (uVar5 != 10);
  uVar1 = uVar1 & uVar8;
  uVar9 = uVar9 & uVar10;
  xStack_c = CONCAT44(uVar9,uVar1);
  uStack_4 = uVar11 & uVar12;
  iVar13 = iRam000000011dab91e0 + param_1 * 0x8000;
  *(uint4 *)(iVar13 + 0x101110) = uVar4;
  *(uint4 *)(iVar13 + 0x101910) = uVar6;
  uVar14 = 0;
  do {
    iVar13 = uVar14 * 4;
    iVar2 = param_1 * 0x80 + uVar14;
    uVar4 = (int4)uVar14 + 1;
    uVar14 = (uint8)uVar4;
    *(xunknown4 *)(iVar3 + iVar2 * 0x100 + 0x104814) = *(xunknown4 *)((int8)&xStack_34 + iVar13);
  } while (uVar4 != 10);
  iVar3 = iVar3 + param_1 * 0x8000;
  *(uint4 *)(iVar3 + 0x103e20) = uVar1;
  *(uint4 *)(iVar3 + 0x103f20) = uVar9;
  *(uint4 *)(iVar3 + 0x107814) = uStack_4;
  iVar13 = iRam000000011dab91e8 + param_1 * 0x10;
  if (*(int8 *)(iVar13 + 8) != 0) {
    pxVar15 = *(xunknown8 **)(iVar13 + 8);
    *pxVar15 = xStack_3c;
    pxVar15[1] = xStack_34;
    pxVar15[2] = xStack_2c;
    pxVar15[3] = xStack_24;
    pxVar15[4] = xStack_1c;
    pxVar15[5] = xStack_14;
    pxVar15[6] = xStack_c;
    *(uint4 *)(pxVar15 + 7) = uStack_4;
  }
  iVar13 = param_1 * 0x10;
  if (*(int8 *)(iRam000000011dab91e8 + iVar13) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011dab91d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iRam000000011dab91e8 + iVar13))(*(xunknown8 *)(iRam000000011dab91e8 + iVar13 + 8));
  return;
}
