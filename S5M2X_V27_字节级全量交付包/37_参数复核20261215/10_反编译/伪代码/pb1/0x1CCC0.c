
uint4 * F_1CCC0(int8 param_1,uint4 param_2,int4 param_3)

{
  int8 iVar1;
  uint4 uVar2;
  int4 iVar3;
  uint4 *puVar4;
  uint4 uVar5;
  uint4 *puVar6;
  uint4 *puVar7;
  uint4 *puVar8;
  uint4 uVar9;
  uint8 uVar10;
  int4 iVar11;
  
  iVar11 = 0;
  uVar2 = param_2 + 7 & 0xfffffff8;
  if (param_2 < *(uint4 *)(param_1 + 0xc)) {
    uVar2 = *(uint4 *)(param_1 + 0xc);
  }
  uVar10 = (uint8)*(uint4 *)(param_1 + 8);
  do {
    puVar4 = (uint4 *)(param_1 + uVar10);
    do {
      uVar5 = puVar4[2];
      if (uVar5 == 0 || param_1 == 0) {
        return (uint4 *)0x0;
      }
      if (*(uint4 *)(param_1 + 0x10) < uVar5) {
        return (uint4 *)0x0;
      }
      puVar6 = (uint4 *)(param_1 + (uint8)uVar5);
      if (puVar6 == (uint4 *)0x0) {
        return (uint4 *)0x0;
      }
      uVar9 = *(uint4 *)(param_1 + (uint8)uVar5);
      if (uVar2 <= uVar9) {
        if ((uint8)*(uint4 *)(param_1 + 0xc) + 8 + (uint8)uVar2 < (uint8)uVar9) {
          iVar1 = (uint8)uVar2 + 8;
          puVar7 = (uint4 *)((int8)puVar6 + iVar1);
          *(uint4 *)((int8)puVar6 + iVar1) = (uVar9 - uVar2) + -8;
          if (puVar4 == puVar6) {
            puVar4 = puVar7;
          }
          else {
            puVar7[2] = puVar6[2];
          }
          uVar9 = (int4)puVar7 - (int4)param_1;
          puVar4[2] = uVar9;
          *puVar6 = uVar2;
          uVar5 = uVar2;
          if (puVar6 == (uint4 *)(param_1 + (uint8)*(uint4 *)(param_1 + 8))) {
            *(uint4 *)(param_1 + 8) = uVar9;
            uVar5 = *puVar6;
          }
        }
        else {
          if ((uint4)uVar10 == uVar5) break;
          puVar4[2] = puVar6[2];
          uVar5 = *puVar6;
        }
        *(uint4 *)(param_1 + 0x14) = *(int4 *)(param_1 + 0x14) + 8 + uVar5;
        puVar6 = puVar6 + 2;
        puVar4 = puVar6;
        *(uint4 *)(param_1 + 0x1c) = *(int4 *)(param_1 + 0x1c) + param_2;
        if (param_3 == 0) {
          return puVar6;
        }
        uVar5 = -(int4)puVar6 & 3;
        if (uVar2 < uVar5) {
          uVar5 = uVar2;
        }
        if (uVar5 == 0) {
          uVar9 = 4;
          if (uVar2 < 4) goto code_r0x00011edd3410;
          goto code_r0x00011edd33c0;
        }
        puVar7 = (uint4 *)((int8)puVar6 + (uint8)(uVar5 - 1) + 1);
        puVar8 = puVar6;
        do {
          puVar6 = (uint4 *)((int8)puVar8 + 1);
          *(xunknown1 *)puVar8 = 0;
          puVar8 = puVar6;
        } while (puVar7 != puVar6);
        uVar9 = uVar5 + 4;
        if (uVar2 < uVar5 + 4) {
code_r0x00011edd3410:
          puVar7 = puVar6;
          uVar9 = uVar5;
        }
        else {
code_r0x00011edd33c0:
          while( true ) {
            puVar7 = puVar6 + 1;
            *puVar6 = 0;
            if (uVar2 < uVar9 + 4) break;
            puVar6 = puVar7;
            uVar9 = uVar9 + 4;
          }
        }
        if (uVar9 < uVar2) {
          puVar6 = puVar7;
          do {
            puVar8 = (uint4 *)((int8)puVar6 + 1);
            *(xunknown1 *)puVar6 = 0;
            puVar6 = puVar8;
          } while ((uint4 *)((int8)puVar7 + (uint8)((uVar2 - 1) - uVar9) + 1) != puVar8);
        }
        return puVar4;
      }
      puVar4 = puVar6;
    } while ((uint4)uVar10 != uVar5);
    if (iVar11 != -1) {
      if ((*(code **)(param_1 + 0x28) == (code *)0x0) || (2 < *(int4 *)(param_1 + 0x38))) {
        return (uint4 *)0x0;
      }
      *(int4 *)(param_1 + 0x38) = *(int4 *)(param_1 + 0x38) + 1;
      iVar3 = (**(code **)(param_1 + 0x28))(param_1,*(xunknown8 *)(param_1 + 0x30));
      *(int4 *)(param_1 + 0x38) = *(int4 *)(param_1 + 0x38) + -1;
      if (iVar3 == 0) {
        return (uint4 *)0x0;
      }
      uVar10 = (uint8)*(uint4 *)(param_1 + 8);
    }
    iVar11 = iVar11 + 1;
  } while( true );
}
