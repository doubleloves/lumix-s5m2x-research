
xunknown8 F_1079670(uint4 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  int8 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  code *pcVar7;
  int8 iVar8;
  uint4 uVar9;
  int8 iVar10;
  uint4 uVar11;
  
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if (((*(uint2 *)*pxRam000000011daaf840 >> 3 & 1) != 0) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011daaf848);
    }
    return 0xb000001;
  }
  if (param_1 == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = 1;
    if (param_1 == 1) {
      uVar9 = 1;
      iVar10 = 1;
      *(xunknown4 *)(iRam000000011daaf850 + 0x281c) = 0x12321011;
      *(xunknown4 *)(iRam000000011daaf858 + 0x38) = 0;
      uVar11 = 1;
      goto code_r0x00011daaf710;
    }
  }
  iVar10 = (int8)(int4)param_1;
  *(xunknown4 *)(iRam000000011daaf850 + iVar10 * 0x2000 + 0x81c) = 0x12321011;
  iVar4 = iRam000000011daaf858;
  *(xunknown4 *)(iRam000000011daaf858 + 0x10) = 0;
  if (uVar11 == 0) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0;
    *(xunknown4 *)(iVar4 + 0x38) = 0;
  }
code_r0x00011daaf710:
  func_0x00011ca377ec(1000);
  iVar4 = iRam000000011daaf850;
  do {
    iVar8 = (int8)(int4)uVar9;
    iVar1 = iVar4 + iVar8 * 0x2000;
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
      *(uint4 *)(iRam000000011daaf850 + iVar8 * 0x2000 + 0x838) = uVar5;
      uVar3 = uVar6 & 0xff;
    }
    uVar6 = uVar5;
    if ((uVar3 >> 3 & 1) == 0) {
      uVar6 = uVar5 | 8;
      *(uint4 *)(iRam000000011daaf850 + iVar8 * 0x2000 + 0x838) = uVar6;
      uVar3 = uVar5 & 0xff;
    }
    if ((uVar3 >> 4 & 1) == 0) {
      uVar6 = uVar6 | 0x10;
      *(uint4 *)(iRam000000011daaf850 + iVar8 * 0x2000 + 0x838) = uVar6;
    }
    uVar2 = uVar2 >> 8;
    if ((uVar2 & 1) == 0) {
      uVar6 = uVar6 | 0x100;
      *(uint4 *)(iRam000000011daaf850 + iVar8 * 0x2000 + 0x838) = uVar6;
      uVar2 = uVar6 >> 8;
    }
    if (((uVar2 & 0xff) >> 1 & 1) == 0) {
      *(uint4 *)(iRam000000011daaf850 + iVar8 * 0x2000 + 0x838) = uVar6 | 0x200;
    }
    uVar9 = uVar9 + 1;
  } while ((uVar9 & 0xff) <= uVar11);
  func_0x00011daae090(param_1);
  func_0x00011ca377ec(1000);
  *(xunknown4 *)(iRam000000011daaf850 + iVar10 * 0x2000 + 0x808) = 1;
  return 0;
}
