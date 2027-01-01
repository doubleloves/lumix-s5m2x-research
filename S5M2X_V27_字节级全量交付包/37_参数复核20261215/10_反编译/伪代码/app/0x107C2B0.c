
xunknown8 F_107C2B0(uint4 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  int8 iVar3;
  int8 iVar4;
  code *pcVar5;
  uint4 uVar6;
  uint8 uVar7;
  int8 iVar8;
  uint8 uVar9;
  uint8 uVar10;
  int8 iVar11;
  
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if (((*(uint2 *)*pxRam000000011dab24d8 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dab24e0);
    }
    return 0xb000001;
  }
  iVar11 = (int8)(int4)param_1;
  if (param_1 != 0) {
    if (param_1 == 1) {
      uVar10 = 1;
      iVar11 = 1;
      *(xunknown4 *)(iRam000000011dab24e8 + 0x2428) = 0x12311001;
      *(xunknown4 *)(iRam000000011dab24f0 + 0x28) = 0;
      goto code_r0x00011dab238c;
    }
    param_1 = 1;
  }
  *(xunknown4 *)(iRam000000011dab24e8 + iVar11 * 0x2000 + 0x428) = 0x12311001;
  iVar2 = iRam000000011dab24f0;
  *(xunknown4 *)(iRam000000011dab24f0 + 8) = 0;
  if (param_1 != 0) {
    *(xunknown4 *)(iVar2 + 0x28) = 0;
  }
  uVar10 = 0;
code_r0x00011dab238c:
  iVar2 = iRam000000011dab24e8;
  uVar7 = uVar10;
  do {
    iVar8 = iVar2 + (-(uVar7 >> 0x1f) & 0xffffe00000000000 | uVar7 << 0xd);
    uVar1 = (int4)uVar7 + 1;
    uVar7 = (uint8)uVar1;
    *(uint4 *)(iVar8 + 0x404) =
         (*(uint4 *)(iVar8 + 0x4ac) >> 0x11 & 1 ^ 1) << 5 | 0x11 | (*(uint4 *)(iVar8 + 0x4ac) & 1) << 7;
  } while ((uVar1 & 0xff) <= param_1);
  func_0x00011ca377ec(1000);
  iVar8 = iRam000000011dab24e8;
  iVar2 = iRam000000011dab24e8 + iVar11 * 0x2000;
  uVar7 = uVar10;
  do {
    uVar9 = -(uVar7 >> 0x1f) & 0xffffe00000000000 | uVar7 << 0xd;
    iVar3 = iVar8 + uVar9;
    *(xunknown4 *)(iVar2 + 0x41c) = 1;
    *(xunknown4 *)(iVar2 + 0x418) = 1;
    uVar1 = *(uint4 *)(iVar3 + 0x418);
    iVar4 = iRam000000011dab24e8;
    while ((iRam000000011dab24e8 = iVar4, (uVar1 & 1) != 0 && ((*(uint4 *)(iVar3 + 0x428) >> 0x10 & 1) == 0))) {
      func_0x00011ca377ec(1000);
      iVar3 = iRam000000011dab24e8 + uVar9;
      uVar1 = *(uint4 *)(iVar3 + 0x418);
      iVar4 = iRam000000011dab24e8;
    }
    uVar1 = (int4)uVar7 + 1;
    uVar7 = (uint8)uVar1;
    *(xunknown4 *)(iVar4 + iVar11 * 0x2000 + 0x41c) = 0;
  } while ((uVar1 & 0xff) <= param_1);
  do {
    iVar8 = (int8)(int4)uVar10;
    iVar2 = iVar4 + iVar8 * 0x2000;
    uVar1 = *(uint4 *)(iVar2 + 0x444);
    uVar6 = uVar1;
    if ((uVar1 & 1) == 0) {
      uVar6 = uVar1 | 1;
      *(uint4 *)(iVar2 + 0x444) = uVar6;
    }
    uVar1 = uVar1 >> 8;
    if ((uVar1 & 1) == 0) {
      uVar6 = uVar6 | 0x100;
      *(uint4 *)(iRam000000011dab24e8 + iVar8 * 0x2000 + 0x444) = uVar6;
      uVar1 = uVar6 >> 8;
    }
    if (((uVar1 & 0xff) >> 1 & 1) == 0) {
      *(uint4 *)(iRam000000011dab24e8 + iVar8 * 0x2000 + 0x444) = uVar6 | 0x200;
    }
    uVar1 = (int4)uVar10 + 1;
    uVar10 = (uint8)uVar1;
  } while ((uVar1 & 0xff) <= param_1);
  *(xunknown4 *)(iRam000000011dab24e8 + iVar11 * 0x2000 + 0x408) = 1;
  return 0;
}
