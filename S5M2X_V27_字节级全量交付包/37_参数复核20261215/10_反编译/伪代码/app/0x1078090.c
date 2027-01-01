
void F_1078090(uint1 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  int8 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 iVar8;
  uint4 uVar9;
  
  iVar4 = iRam000000011daae1a0;
  uVar9 = 0;
  uVar5 = (uint4)param_1;
  if (param_1 != 0) {
    if (uVar5 != 1) {
      uVar5 = 0;
    }
    uVar9 = 1;
  }
  do {
    iVar8 = (int8)(int4)uVar5;
    iVar1 = iVar4 + iVar8 * 0x2000;
    uVar3 = *(uint4 *)(iVar1 + 0x8d4);
    uVar2 = (uint4)((uVar3 & 3) == 1) << 4 | 1;
    if ((uVar3 & 3) == 1) {
      uVar6 = 0x4011;
      if ((*(uint4 *)(iVar1 + 0x8d8) & 7) < 3) {
        uVar6 = uVar2;
      }
      uVar7 = *(uint4 *)(iRam000000011daae1a0 + iVar8 * 0x2000 + 0x8f8) & 1;
    }
    else {
      uVar7 = 0;
      uVar6 = uVar2;
    }
    uVar2 = (uVar3 & 0xff) >> 2;
    uVar2 = uVar6 & 0xffffe000 | uVar7 << 0xc | uVar6 & 0x1fff | (uVar2 & 1) << 5 | ((uVar2 ^ 1) & 1) << 0xb;
    if ((uVar3 >> 0x10 & 1) == 0) {
      iVar1 = iRam000000011daae1a0 + iVar8 * 0x2000;
      uVar6 = uVar2 | 0x2000;
      if ((*(uint4 *)(iVar1 + 0xbe0) & 1) == 0) {
        uVar6 = uVar2;
      }
      uVar7 = (uint4)(1 < (*(uint4 *)(iVar1 + 0xbe8) & 7));
    }
    else {
      uVar7 = 0;
      uVar6 = uVar2;
    }
    uVar5 = uVar5 + 1;
    *(uint4 *)(iVar4 + iVar8 * 0x2000 + 0x804) = uVar6 | uVar7 << 0xf | (uint4)((uVar3 >> 0x10 & 3) == 1) << 0x14;
  } while ((uVar5 & 0xff) <= uVar9);
  return;
}
