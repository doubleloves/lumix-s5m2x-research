
void F_382CF0(int8 param_1)

{
  uint4 uVar1;
  int4 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  xunknown8 xVar5;
  int8 iVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  uint2 uVar10;
  int4 iVar11;
  
  cVar7 = func_0x00011d1cec70();
  cVar8 = func_0x00011d1cecc0();
  iVar6 = iRam000000011cdb8fd8;
  xVar5 = xRam000000011cdb8fd0;
  iVar2 = *(int4 *)(param_1 + 0xd0);
  func_0x00011d3c1440(*(char *)(iRam000000011cdb8fd8 + 0xaa0) != '\x01',xRam000000011cdb8fd0,0x51);
  func_0x00011d3c1440(*(char *)(iVar6 + 0xaa0) != '\x02',xVar5,0x52);
  if (((*piRam000000011cdb8fe0 - iVar2) + 3U < 7) &&
     ((cVar9 = func_0x00011cdba220(), cVar9 != '\0' || (cVar9 = func_0x00011cdba250(), cVar9 != '\0')))) {
    if (*puRam000000011cdb8fe8 != 0xffff) {
      *puRam000000011cdb8fe8 = *puRam000000011cdb8fe8 + 1;
    }
  }
  else {
    *puRam000000011cdb8fe8 = 0;
    *piRam000000011cdb8fe0 = iVar2;
  }
  *(xunknown1 *)(param_1 + 0xda) = 0;
  *(xunknown1 *)(param_1 + 0xd9) = 0;
  if (*(char *)(iRam000000011cdb8fd8 + 0xaa0) == '\b') {
    cVar9 = func_0x00011d1cd560();
    if (cVar9 != '\0') goto code_r0x00011cdb8dac;
    if (cVar7 != '\x01' && cVar8 != '\x01') goto code_r0x00011cdb8e08;
    cVar7 = func_0x00011cda9b20();
    if (cVar7 == '\0') {
code_r0x00011cdb8f88:
      cVar7 = func_0x00011cdba250();
      if ((cVar7 == '\0') || (*(int4 *)(param_1 + 0xb0) <= iVar2)) {
        cVar7 = func_0x00011cdba220();
        if ((cVar7 == '\0') || (iVar2 <= *(int4 *)(param_1 + 0xb0))) goto code_r0x00011cdb8e08;
code_r0x00011cdb8f68:
        *(xunknown1 *)(param_1 + 0xda) = 1;
        goto code_r0x00011cdb8dc4;
      }
    }
    else {
      uVar10 = func_0x00011d1cc620();
      if (uVar10 < 0x1d) {
        uVar10 = func_0x00011d1cc620();
        if (1 < uVar10) goto code_r0x00011cdb8f88;
        goto code_r0x00011cdb8f68;
      }
    }
code_r0x00011cdb8f50:
    *(xunknown1 *)(param_1 + 0xd9) = 1;
code_r0x00011cdb8f14:
    iVar11 = *(int4 *)(param_1 + 0x28);
    if (iVar11 != 3) goto code_r0x00011cdb8dd0;
  }
  else {
    if (cVar7 == '\x01' || cVar8 == '\x01') {
code_r0x00011cdb8dac:
      *(bool *)(param_1 + 0xda) = cVar7 != '\0';
      *(bool *)(param_1 + 0xd9) = cVar8 != '\0';
code_r0x00011cdb8dc4:
      iVar11 = *(int4 *)(param_1 + 0x28);
    }
    else {
code_r0x00011cdb8e08:
      uVar3 = iVar2 - *(int4 *)(param_1 + 0xac);
      uVar1 = -uVar3;
      if (-1 < (int4)uVar3) {
        uVar1 = uVar3;
      }
      uVar4 = iVar2 - *(int4 *)(param_1 + 0xa8);
      uVar3 = -uVar4;
      if (-1 < (int4)uVar4) {
        uVar3 = uVar4;
      }
      if (9 < uVar3) {
        if (uVar1 < 10) {
          *(xunknown1 *)(param_1 + 0xd9) = 1;
          if (*(char *)(param_1 + 0xda) == '\0') goto code_r0x00011cdb8f14;
        }
        else if (*(char *)(param_1 + 0xda) == '\0') {
          if (*(char *)(param_1 + 0xd9) != '\0') goto code_r0x00011cdb8f14;
          if (*puRam000000011cdb8fe8 < 10) {
            if (*(int4 *)(param_1 + 0x28) == 3) {
              return;
            }
            if (*(int4 *)(param_1 + 0x28) == 2) {
              return;
            }
            goto code_r0x00011cdb8dd8;
          }
          cVar7 = func_0x00011cdba220();
          if (cVar7 != '\0') goto code_r0x00011cdb8f68;
          cVar7 = func_0x00011cdba250();
          if (cVar7 != '\0') goto code_r0x00011cdb8f50;
        }
        goto code_r0x00011cdb8dc4;
      }
      *(xunknown1 *)(param_1 + 0xda) = 1;
      if (9 < uVar1) goto code_r0x00011cdb8dc4;
      *(xunknown1 *)(param_1 + 0xd9) = 1;
      iVar11 = *(int4 *)(param_1 + 0x28);
    }
    if (iVar11 != 3) {
code_r0x00011cdb8dd0:
      if (iVar11 != 2) {
code_r0x00011cdb8dd8:
        *(xunknown1 *)(param_1 + 0xdb) = 0;
        return;
      }
      if (*(char *)(param_1 + 0xda) == '\0') {
        return;
      }
      iVar11 = *piRam000000011cdb8fe0;
      goto joined_r0x00011cdb8e5c;
    }
    if (*(char *)(param_1 + 0xd9) == '\0') {
      return;
    }
  }
  iVar11 = *piRam000000011cdb8fe0;
joined_r0x00011cdb8e5c:
  if (iVar11 == iVar2) {
    *(xunknown1 *)(param_1 + 0xdb) = 1;
    return;
  }
  return;
}
