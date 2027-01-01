
xunknown8 F_A2CB90(int2 param_1,int4 param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint1 uVar4;
  uint2 uVar5;
  int4 iVar6;
  code *pcVar7;
  int8 iVar8;
  int8 iVar9;
  uint4 uVar10;
  uint4 uVar11;
  int8 iVar12;
  
  iVar6 = (int4)param_1;
  if (param_2 == 0) {
    iVar9 = (int8)iVar6 * 0x2d0 + 0x50;
  }
  else {
    iVar9 = (int8)iVar6 * 0x2d0 + 400;
  }
  iVar9 = iVar9 + iRam000000011d462e70;
  iVar12 = iRam000000011d462e70 + (int8)iVar6 * 0x2d0;
  uVar2 = *puRam000000011d462e78;
  uVar3 = *(uint4 *)(*(int8 *)(iRam000000011d462e70 + (int8)*(int2 *)(iVar9 + 2) * 0x2d0 + 0x28) + 0x20);
  uVar1 = uVar3 & 0xf000;
  uVar3 = uVar3 & 0xf0000;
  iVar8 = *(int8 *)(iVar12 + 0x28);
  if (*(char *)(iVar12 + 0xc) == '\x01') {
    uVar10 = 0xc0;
    if (uVar1 != 0x1000 || uVar3 == 0) {
      uVar10 = 0x100;
    }
    goto code_r0x00011d462cc4;
  }
  uVar5 = *(uint2 *)(iVar8 + 0x20);
  uVar10 = (uint4)uVar5;
  uVar4 = *(uint1 *)(iVar8 + 0x22);
  if ((uVar5 - 8 & 0xffff) < 0xf9) {
    uVar11 = (uint4)uVar4;
    if (uVar1 == 0x1000 && uVar3 != 0) {
      uVar11 = uVar11 + (uint4)uVar4 * 2;
      uVar1 = 0;
      if (uVar11 != 0) {
        uVar1 = uVar5 / uVar11;
      }
      if (uVar10 == uVar1 * uVar11) goto code_r0x00011d462cc4;
      if ((((uVar2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462e80 >> 2 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d462ea8,0x5d8,xRam000000011d462e98,xRam000000011d462e90,0x5d8,xRam000000011d462e88,
                  uVar10,uVar4,(int4)*(int2 *)(iVar12 + 4));
      }
    }
    else {
      uVar1 = 0;
      if (uVar11 != 0) {
        uVar1 = uVar10 / uVar11;
      }
      if ((uVar10 - uVar1 * uVar11 & 0xffff) == 0) {
code_r0x00011d462cc4:
        *(uint4 *)(iVar9 + 0xec) = uVar10;
        *(uint4 *)(iVar8 + 0x28) = uVar10;
        if ((((uVar2 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462e80 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d462eb8,xRam000000011d462e90,0x5e7,xRam000000011d462e88,*(xunknown4 *)(iVar9 + 0xec),
                    *(xunknown4 *)(iVar9 + 0xec),(int8)*(int2 *)(iRam000000011d462e70 + (int8)iVar6 * 0x2d0 + 4));
        }
        return 0;
      }
      if ((((uVar2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462e80 >> 2 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d462eb0,0x5df,xRam000000011d462e98,xRam000000011d462e90,0x5df,xRam000000011d462e88,
                  uVar5,uVar4,(int4)*(int2 *)(iVar12 + 4));
      }
    }
  }
  else if ((((uVar2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462e80 >> 2 & 1) != 0)) &&
          (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d462ea0,0x5d0,xRam000000011d462e98,xRam000000011d462e90,0x5d0,xRam000000011d462e88,uVar5,
              (int8)*(int2 *)(iVar12 + 4));
    return 2;
  }
  return 2;
}
