
/* WARNING: Removing unreachable block (ram,0x00011edd2df8) */
/* WARNING: Removing unreachable block (ram,0x00011edd3380) */
/* WARNING: Removing unreachable block (ram,0x00011edd3388) */
/* WARNING: Removing unreachable block (ram,0x00011edd33a0) */
/* WARNING: Removing unreachable block (ram,0x00011edd33ac) */
/* WARNING: Removing unreachable block (ram,0x00011edd33b8) */
/* WARNING: Removing unreachable block (ram,0x00011edd33fc) */
/* WARNING: Removing unreachable block (ram,0x00011edd3410) */
/* WARNING: Removing unreachable block (ram,0x00011edd33c0) */
/* WARNING: Removing unreachable block (ram,0x00011edd33d0) */
/* WARNING: Removing unreachable block (ram,0x00011edd33d8) */
/* WARNING: Removing unreachable block (ram,0x00011edd33ec) */
/* WARNING: Removing unreachable block (ram,0x00011edd33f8) */
/* WARNING: Removing unreachable block (ram,0x00011edd33bc) */

uint4 * F_1D200(uint4 param_1)

{
  uint4 *puVar1;
  int8 iVar2;
  uint4 *puVar3;
  uint4 uVar4;
  int8 *piVar5;
  int4 iVar6;
  int8 iVar7;
  uint4 *puVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint8 uVar11;
  int4 iVar12;
  
  piVar5 = piRam000000011edd3298;
  if (*piRam000000011edd3290 != 1) {
    return (uint4 *)0x0;
  }
  iVar7 = *piRam000000011edd3298;
  if (iVar7 == 0) {
    iVar7 = func_0x00011edd2c00(xRam000000011edd32a8,*pxRam000000011edd32a0,1,0x200);
    *piVar5 = iVar7;
    puVar8 = (uint4 *)F_1CCC0(iVar7,param_1,0);
    *pxRam000000011edd32b0 = puVar8;
    return puVar8;
  }
  iVar12 = 0;
  uVar9 = param_1 + 7 & 0xfffffff8;
  if (param_1 < *(uint4 *)(iVar7 + 0xc)) {
    uVar9 = *(uint4 *)(iVar7 + 0xc);
  }
  uVar11 = (uint8)*(uint4 *)(iVar7 + 8);
  do {
    puVar8 = (uint4 *)(iVar7 + uVar11);
    do {
      uVar10 = puVar8[2];
      if (uVar10 == 0 || iVar7 == 0) {
        return (uint4 *)0x0;
      }
      if (*(uint4 *)(iVar7 + 0x10) < uVar10) {
        return (uint4 *)0x0;
      }
      puVar1 = (uint4 *)(iVar7 + (uint8)uVar10);
      if (puVar1 == (uint4 *)0x0) {
        return (uint4 *)0x0;
      }
      uVar4 = *(uint4 *)(iVar7 + (uint8)uVar10);
      if (uVar9 <= uVar4) {
        if ((uint8)*(uint4 *)(iVar7 + 0xc) + 8 + (uint8)uVar9 < (uint8)uVar4) {
          iVar2 = (uint8)uVar9 + 8;
          puVar3 = (uint4 *)((int8)puVar1 + iVar2);
          *(uint4 *)((int8)puVar1 + iVar2) = (uVar4 - uVar9) + -8;
          if (puVar8 == puVar1) {
            puVar8 = puVar3;
          }
          else {
            puVar3[2] = puVar1[2];
          }
          uVar10 = (int4)puVar3 - (int4)iVar7;
          puVar8[2] = uVar10;
          *puVar1 = uVar9;
          if (puVar1 == (uint4 *)(iVar7 + (uint8)*(uint4 *)(iVar7 + 8))) {
            *(uint4 *)(iVar7 + 8) = uVar10;
            uVar9 = *puVar1;
          }
        }
        else {
          if ((uint4)uVar11 == uVar10) break;
          puVar8[2] = puVar1[2];
          uVar9 = *puVar1;
        }
        *(uint4 *)(iVar7 + 0x14) = *(int4 *)(iVar7 + 0x14) + 8 + uVar9;
        *(uint4 *)(iVar7 + 0x1c) = *(int4 *)(iVar7 + 0x1c) + param_1;
        return puVar1 + 2;
      }
      puVar8 = puVar1;
    } while ((uint4)uVar11 != uVar10);
    if (iVar12 != -1) {
      if ((*(code **)(iVar7 + 0x28) == (code *)0x0) || (2 < *(int4 *)(iVar7 + 0x38))) {
        return (uint4 *)0x0;
      }
      *(int4 *)(iVar7 + 0x38) = *(int4 *)(iVar7 + 0x38) + 1;
      iVar6 = (**(code **)(iVar7 + 0x28))(iVar7,*(xunknown8 *)(iVar7 + 0x30));
      *(int4 *)(iVar7 + 0x38) = *(int4 *)(iVar7 + 0x38) + -1;
      if (iVar6 == 0) {
        return (uint4 *)0x0;
      }
      uVar11 = (uint8)*(uint4 *)(iVar7 + 8);
    }
    iVar12 = iVar12 + 1;
  } while( true );
}
