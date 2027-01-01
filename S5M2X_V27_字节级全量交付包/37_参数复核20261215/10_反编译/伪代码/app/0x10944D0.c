
xunknown8 F_10944D0(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  code *pcVar6;
  int8 iVar7;
  uint2 *puVar8;
  uint4 *puVar9;
  
  if (param_2 == (uint4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011daca548 >> 3 & 1) != 0) {
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 != (code *)0x0) {
        (*pcVar6)(xRam000000011daca550);
      }
      return 0xe000001;
    }
  }
  else if ((param_1 < 4) && (iVar2 = (uint8)param_1 * 0x200 + 0x3000 + iRam000000011daca558, iVar2 != 0)) {
    *(uint4 *)(iVar2 + 8) = *param_2 & 3 | (param_2[1] & 3) << 4 | (param_2[2] & 7) << 8;
    *(uint4 *)(iVar2 + 0xc) = (uint2)param_2[3] & 0x3ff;
    *(uint4 *)(iVar2 + 0x10) = *(uint2 *)((int8)param_2 + 0xe) & 0x3fff;
    puVar8 = (uint2 *)((int8)param_2 + 0x12);
    *(uint4 *)(iVar2 + 0xa0) = (uint4)(uint2)param_2[4];
    iVar7 = 0;
    puVar9 = param_2 + 0xe;
    do {
      uVar4 = *puVar8;
      uVar5 = puVar8[8];
      uVar3 = *puVar9;
      iVar1 = iVar2 + iVar7 * 4;
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 1;
      *(uint4 *)(iVar1 + 0x60) = uVar4 & 0x3fff;
      *(uint4 *)(iVar1 + 0x80) = uVar5 & 0x3fff;
      *(uint4 *)(iVar1 + 0x40) = uVar3 & 0xf;
      puVar9 = puVar9 + 1;
    } while (iVar7 != 8);
    uVar3 = param_2[0xd];
    *(uint4 *)(iVar2 + 0xac) = *(uint2 *)((int8)param_2 + 0x32) & 0x3fff;
    *(uint4 *)(iVar2 + 0xb0) = (uint2)uVar3 & 0x3fff;
    return 0;
  }
  return 0xe000001;
}
