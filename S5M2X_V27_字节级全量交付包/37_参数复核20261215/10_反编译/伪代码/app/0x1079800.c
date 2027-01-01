
xunknown8 F_1079800(void)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  int8 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  int8 iVar7;
  uint4 uVar8;
  uint4 unaff_w20;
  
  *(xunknown4 *)(iRam000000011daaf850 + 0x281c) = 0x12321011;
  *(xunknown4 *)(iRam000000011daaf858 + 0x38) = 0;
  func_0x00011ca377ec(1000);
  iVar4 = iRam000000011daaf850;
  uVar8 = unaff_w20;
  do {
    iVar7 = (int8)(int4)uVar8;
    iVar1 = iVar4 + iVar7 * 0x2000;
    uVar2 = *(uint4 *)(iVar1 + 0x838);
    uVar6 = uVar2;
    if ((uVar2 & 1) == 0) {
      uVar6 = uVar2 | 1;
      *(uint4 *)(iVar1 + 0x838) = uVar6;
    }
    uVar3 = uVar2 & 0xff;
    uVar5 = uVar6;
    if ((uVar3 >> 1 & 1) == 0) {
      uVar5 = uVar6 | 2;
      *(uint4 *)(iRam000000011daaf850 + iVar7 * 0x2000 + 0x838) = uVar5;
      uVar3 = uVar6 & 0xff;
    }
    uVar6 = uVar5;
    if ((uVar3 >> 3 & 1) == 0) {
      uVar6 = uVar5 | 8;
      *(uint4 *)(iRam000000011daaf850 + iVar7 * 0x2000 + 0x838) = uVar6;
      uVar3 = uVar5 & 0xff;
    }
    if ((uVar3 >> 4 & 1) == 0) {
      uVar6 = uVar6 | 0x10;
      *(uint4 *)(iRam000000011daaf850 + iVar7 * 0x2000 + 0x838) = uVar6;
    }
    uVar2 = uVar2 >> 8;
    if ((uVar2 & 1) == 0) {
      uVar6 = uVar6 | 0x100;
      *(uint4 *)(iRam000000011daaf850 + iVar7 * 0x2000 + 0x838) = uVar6;
      uVar2 = uVar6 >> 8;
    }
    if (((uVar2 & 0xff) >> 1 & 1) == 0) {
      *(uint4 *)(iRam000000011daaf850 + iVar7 * 0x2000 + 0x838) = uVar6 | 0x200;
    }
    uVar8 = uVar8 + 1;
  } while ((uVar8 & 0xff) <= unaff_w20);
  func_0x00011daae090(unaff_w20);
  func_0x00011ca377ec(1000);
  *(xunknown4 *)(iRam000000011daaf850 + 0x2808) = 1;
  return 0;
}
