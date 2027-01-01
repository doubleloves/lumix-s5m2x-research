
void F_389010(int8 param_1)

{
  uint4 uVar1;
  uint1 uVar2;
  int4 iVar3;
  int4 iVar4;
  char cVar5;
  int8 iVar6;
  uint4 uVar7;
  int4 iVar8;
  
  iVar6 = iRam000000011cdbf368;
  uVar7 = *(uint4 *)(iRam000000011cdbf368 + 0x5c);
  iVar8 = *(int4 *)(iRam000000011cdbf368 + 0x98);
  uVar1 = *(uint4 *)(iRam000000011cdbf368 + 0xe0);
  if (*(char *)(iRam000000011cdbf368 + 0x10) == '\0') {
    *(xunknown4 *)(iRam000000011cdbf368 + 0xc) = *(xunknown4 *)(iRam000000011cdbf370 + 0x6ec);
    iVar3 = uVar7 - uVar1;
    if (uVar7 <= uVar1) {
      iVar3 = 0;
    }
    *(int4 *)(iVar6 + 0x5c) = iVar3;
  }
  else {
    *(uint4 *)(iRam000000011cdbf368 + 0x5c) = uVar1 + uVar7;
  }
  iVar6 = iRam000000011cdbf368;
  *(uint1 *)(*(int8 *)(iRam000000011cdbf370 + 0x7e8) + 1) =
       *(uint1 *)(*(int8 *)(iRam000000011cdbf370 + 0x7e8) + 1) & 0xfe;
  uVar7 = *(uint4 *)(iVar6 + 0x98);
  if (uVar7 == 4) {
    if ((*(char *)(iVar6 + 0x10) == '\0') && (*(uint4 *)(iVar6 + 0x78) < 2)) goto code_r0x00011cdbf124;
    iVar6 = iRam000000011cdbf368;
    cVar5 = func_0x00011cdbdc00(*(xunknown4 *)(iRam000000011cdbf368 + 0xb8));
    if ((cVar5 == '\0') && (*(uint4 *)(iVar6 + 0x60) < *(uint4 *)(iVar6 + 0x5c))) {
      *(uint1 *)(*(int8 *)(iRam000000011cdbf370 + 0x7e8) + 1) =
           *(uint1 *)(*(int8 *)(iRam000000011cdbf370 + 0x7e8) + 1) | 1;
      iVar8 = 0;
      goto code_r0x00011cdbf0bc;
    }
code_r0x00011cdbf098:
    if (iVar8 != 5 || uVar7 == 5) goto code_r0x00011cdbf0bc;
  }
  else {
    if (4 < uVar7) {
      if (uVar7 == 7) {
        if (*(int4 *)(iVar6 + 0x20) != 3) goto code_r0x00011cdbf124;
        cVar5 = func_0x00011d1cccf0();
        if (cVar5 == '\0') {
          iVar8 = 8;
          goto code_r0x00011cdbf0bc;
        }
        uVar7 = *(uint4 *)(iVar6 + 0x98);
      }
      else {
        if (uVar7 == 8) {
code_r0x00011cdbf124:
          *(xunknown4 *)(iRam000000011cdbf368 + 0x98) = 3;
          return;
        }
        if (uVar7 == 5) {
          if (*(char *)(iVar6 + 0x10) != '\0') goto code_r0x00011cdbf0fc;
          if (*(uint4 *)(iVar6 + 0x78) < 2) {
            if ((-1 < *(int4 *)(iVar6 + 0x8c)) &&
               ((param_1 == 0 ||
                ((*(int2 *)(param_1 + 0x88) == *(int2 *)(param_1 + 0x8a) &&
                 (*(int2 *)(param_1 + 0x8c) == *(int2 *)(param_1 + 0x8a))))))) {
              uVar2 = *(uint1 *)(iRam000000011cdbf378 + 0x5c2c);
              uVar7 = (uint4)uVar2;
              if (*(int4 *)(iRam000000011cdbf368 + 0xb8) == 1) {
                uVar7 = (int4)(uint4)uVar2 >> 1;
                if (*(char *)(param_1 + 0x93) != '\0') {
                  uVar7 = (uint4)uVar2;
                }
              }
              iVar4 = *(int4 *)(iRam000000011cdbf368 + 0xd0) - *(int4 *)(iRam000000011cdbf368 + 4);
              iVar3 = -iVar4;
              if (-1 < iVar4) {
                iVar3 = iVar4;
              }
              iVar4 = 0;
              if (*(uint2 *)(iRam000000011cdbf368 + 0xbc) != 0) {
                iVar4 = (iVar3 * 10) / (int4)(uint4)*(uint2 *)(iRam000000011cdbf368 + 0xbc);
              }
              if (iVar4 <= (int4)(uint4)*(uint1 *)(iRam000000011cdbf378 + 0x5c2d)) {
                if ((int4)uVar7 < iVar4) {
                  if (*(uint4 *)(iRam000000011cdbf368 + 0x60) / 3 <
                      (uint4)(*(int4 *)(iRam000000011cdbf370 + 0x6ec) - *piRam000000011cdbf380)) {
                    iVar8 = 1;
                  }
                }
                else {
                  *piRam000000011cdbf380 = *(int4 *)(iRam000000011cdbf370 + 0x6ec);
                }
                goto code_r0x00011cdbf0bc;
              }
            }
            iVar8 = 1;
            goto code_r0x00011cdbf0bc;
          }
          goto code_r0x00011cdbf154;
        }
      }
      goto code_r0x00011cdbf098;
    }
    if (uVar7 < 3) {
      cVar5 = func_0x00011cdbef60(param_1,iVar6);
      if (cVar5 == '\0') {
        if (*(char *)(iVar6 + 0xb4) == '\0') goto code_r0x00011cdbf124;
        iVar8 = 3;
      }
      else {
        iVar8 = 2;
        if (*(char *)(iVar6 + 0xb4) == '\0') goto code_r0x00011cdbf0bc;
      }
      *(xunknown4 *)(iRam000000011cdbf368 + 0xd4) = *(xunknown4 *)(iRam000000011cdbf370 + 0x6ec);
      goto code_r0x00011cdbf0bc;
    }
    if (*(char *)(iVar6 + 0x6c) == '\0') goto code_r0x00011cdbf098;
    if (*(char *)(iVar6 + 0x10) != '\0') {
code_r0x00011cdbf0fc:
      *(xunknown4 *)(iRam000000011cdbf368 + 0x98) = 4;
      return;
    }
    cVar5 = func_0x00011cdba1f0();
    if (cVar5 != '\0') {
code_r0x00011cdbf154:
      iVar8 = 0;
      goto code_r0x00011cdbf0bc;
    }
    iVar3 = *(int4 *)(iVar6 + 0xa4);
    if (1 < *(uint4 *)(iVar6 + 0x78)) {
      if (iVar3 == 1) goto code_r0x00011cdbf154;
code_r0x00011cdbf244:
      uVar7 = *(uint4 *)(iRam000000011cdbf368 + 0x98);
      goto code_r0x00011cdbf098;
    }
    if ((((iVar3 != 0 && 6 < iVar3 - 2U) && (iVar3 == 0 || iVar3 - 2U != 7)) || (*(int4 *)(iVar6 + 0x8c) < 0)) ||
       (*(int4 *)(iVar6 + 0x4c) < *(int4 *)(iVar6 + 0x8c))) {
      if (*(int4 *)(iRam000000011cdbf368 + 0x20) == 3) {
        iVar8 = 7;
        goto code_r0x00011cdbf0bc;
      }
      goto code_r0x00011cdbf244;
    }
    if (*(int4 *)(iRam000000011cdbf368 + 0x98) == 5) {
      iVar8 = 5;
      goto code_r0x00011cdbf0bc;
    }
  }
  iVar8 = 5;
  *piRam000000011cdbf380 = *(int4 *)(iRam000000011cdbf370 + 0x6ec);
code_r0x00011cdbf0bc:
  *(int4 *)(iRam000000011cdbf368 + 0x98) = iVar8;
  return;
}
