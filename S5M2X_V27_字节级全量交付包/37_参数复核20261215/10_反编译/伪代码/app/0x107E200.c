
xunknown8 F_107E200(uint4 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  int8 iVar3;
  bool bVar4;
  uint4 uVar5;
  code *pcVar6;
  int8 iVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  int8 iVar11;
  
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if (((*(uint2 *)*pxRam000000011dab43d8 >> 3 & 1) != 0) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011dab43e0);
    }
    return 0xb000001;
  }
  iVar11 = (int8)(int4)param_1;
  if (param_1 != 0) {
    if (param_1 == 1) {
      iVar11 = 1;
      *(xunknown4 *)(iRam000000011dab43e8 + 0x2020) = 0x10301011;
      *(xunknown4 *)(iRam000000011dab43f0 + 0x28) = 0;
      uVar10 = 1;
      goto code_r0x00011dab42c8;
    }
    param_1 = 1;
  }
  *(xunknown4 *)(iRam000000011dab43e8 + iVar11 * 0x2000 + 0x20) = 0x10301011;
  iVar3 = iRam000000011dab43f0;
  *(xunknown4 *)(iRam000000011dab43f0 + 8) = 0;
  if (param_1 != 0) {
    *(xunknown4 *)(iVar3 + 0x28) = 0;
  }
  uVar10 = 0;
code_r0x00011dab42c8:
  iVar3 = iRam000000011dab43e8;
  uVar8 = uVar10;
  do {
    iVar7 = (int8)(int4)uVar8;
    iVar1 = iVar3 + iVar7 * 0x2000;
    uVar2 = *(uint4 *)(iVar1 + 0xa0);
    bVar4 = (uVar2 & 3) == 1;
    uVar9 = (uint4)bVar4;
    uVar5 = 0;
    if (bVar4) {
      uVar5 = *(uint4 *)(iVar1 + 0x168) & 1;
    }
    uVar8 = uVar8 + 1;
    *(uint4 *)(iVar3 + iVar7 * 0x2000 + 4) =
         uVar9 << 0xe | uVar9 << 9 | uVar5 << 0xc |
         (uint4)((uVar2 & 7) == 4) << 5 | 1 | (~(uVar2 >> 0x10 & 0xff) & 1) << 8;
  } while ((uVar8 & 0xff) <= param_1);
  func_0x00011ca377ec(1000);
  iVar3 = iRam000000011dab43e8;
  do {
    iVar7 = (int8)(int4)uVar10;
    iVar1 = iVar3 + iVar7 * 0x2000;
    uVar8 = *(uint4 *)(iVar1 + 0x38);
    uVar5 = uVar8;
    if ((uVar8 & 1) == 0) {
      uVar5 = uVar8 | 1;
      *(uint4 *)(iVar1 + 0x38) = uVar5;
    }
    if (((uVar8 & 0xff) >> 1 & 1) == 0) {
      uVar5 = uVar5 | 2;
      *(uint4 *)(iRam000000011dab43e8 + iVar7 * 0x2000 + 0x38) = uVar5;
    }
    if ((uVar8 >> 8 & 1) == 0) {
      *(uint4 *)(iRam000000011dab43e8 + iVar7 * 0x2000 + 0x38) = uVar5 | 0x100;
    }
    uVar10 = uVar10 + 1;
  } while ((uVar10 & 0xff) <= param_1);
  *(xunknown4 *)(iRam000000011dab43e8 + iVar11 * 0x2000 + 8) = 1;
  return 0;
}
