
uint4 * F_1D2C0(uint4 *param_1)

{
  uint4 *puVar1;
  int8 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 *puVar5;
  uint4 uVar6;
  int4 iVar7;
  xunknown8 *pxVar8;
  uint4 *puVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint8 uVar12;
  
  pxVar8 = pxRam000000011edd3348;
  if ((*piRam000000011edd3338 == 1) && (puVar9 = (uint4 *)*pxRam000000011edd3340, puVar9 != (uint4 *)0x0)) {
    if ((uint4 *)*pxRam000000011edd3348 == param_1) {
      *pxRam000000011edd3340 = 0;
      *pxVar8 = 0;
      return param_1;
    }
    if ((puVar9 < param_1) && (param_1 < (uint4 *)((int8)*piRam000000011edd3350 + (int8)puVar9))) {
      if (param_1 == (uint4 *)0x0) {
        return (uint4 *)0x0;
      }
      if (puVar9 != (uint4 *)0x0) {
        iVar7 = (int4)puVar9;
        if (((int4)param_1 != iVar7) && ((uint4)((int4)param_1 - iVar7) <= puVar9[4])) {
          puVar5 = param_1 + -2;
          uVar3 = puVar9[2];
          puVar1 = (uint4 *)((int8)puVar9 + (uint8)uVar3);
          if ((puVar5 != (uint4 *)0x0 && param_1[-2] <= puVar9[8]) &&
             (uVar6 = (int4)puVar5 - iVar7, uVar6 != 0 && uVar6 <= puVar9[4])) {
            puVar9[6] = puVar9[6] + param_1[-2] + 8;
            if (puVar1 < puVar5) {
              if (puVar5 == (uint4 *)((int8)puVar1 + (uint8)*(uint4 *)((int8)puVar9 + (uint8)uVar3) + 8)) {
                *(uint4 *)((int8)puVar9 + (uint8)uVar3) = param_1[-2] + 8 + *(uint4 *)((int8)puVar9 + (uint8)uVar3);
                return (uint4 *)0x0;
              }
              *param_1 = puVar1[2];
              puVar1[2] = uVar6;
              puVar9[2] = uVar6;
              return (uint4 *)0x0;
            }
            uVar4 = puVar1[2];
            while( true ) {
              if (uVar6 <= uVar4) {
                uVar12 = (uint8)uVar4;
                iVar2 = (int8)puVar9 + uVar12;
                uVar11 = param_1[-2];
                uVar10 = *puVar1;
                if (puVar5 == (uint4 *)((int8)puVar1 + (uint8)uVar10 + 8)) {
                  if ((int8)param_1 + (uint8)uVar11 == iVar2) {
                    if (uVar3 == uVar4) {
                      puVar9[2] = (int4)puVar1 - iVar7;
                      uVar10 = *puVar1;
                    }
                    puVar1[2] = *(uint4 *)(iVar2 + 8);
                    uVar10 = uVar10 + *(int4 *)((int8)puVar9 + uVar12) + 8;
                    *puVar1 = uVar10;
                    uVar11 = param_1[-2];
                  }
                  *puVar1 = uVar10 + uVar11 + 8;
                  return (uint4 *)0x0;
                }
                if ((int8)param_1 + (uint8)uVar11 == iVar2) {
                  if (uVar3 == uVar4) {
                    puVar9[2] = uVar6;
                    uVar11 = param_1[-2];
                  }
                  uVar3 = *(uint4 *)(iVar2 + 8);
                  if (*(uint4 *)(iVar2 + 8) == uVar4) {
                    uVar3 = uVar6;
                  }
                  *param_1 = uVar3;
                  param_1[-2] = *(int4 *)((int8)puVar9 + uVar12) + 8 + uVar11;
                }
                else {
                  *param_1 = uVar4;
                }
                puVar1[2] = uVar6;
                return (uint4 *)0x0;
              }
              if (uVar4 < 8) break;
              puVar1 = (uint4 *)((int8)puVar9 + (uint8)uVar4);
              uVar4 = puVar1[2];
            }
          }
        }
      }
      return (uint4 *)0xffffffff;
    }
  }
  return param_1;
}
