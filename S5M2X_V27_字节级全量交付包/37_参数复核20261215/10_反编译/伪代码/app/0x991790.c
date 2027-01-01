
int4 F_991790(char param_1,char param_2,uint2 *param_3,uint1 param_4,int8 param_5)

{
  int8 iVar1;
  int4 iVar2;
  uint2 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  char cVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  char cVar10;
  char cVar11;
  uint4 uVar12;
  uint8 uVar13;
  uint1 uVar14;
  
  iVar1 = param_5 + 0x20;
  iVar2 = *(int4 *)(param_5 + 4);
  uVar5 = func_0x00011d271fb0(iVar1);
  cVar6 = func_0x00011d271fd0(iVar1);
  cVar7 = func_0x00011d271f10(iVar1);
  func_0x00011d271f30(iVar1);
  cVar8 = func_0x00011d271f70(iVar1);
  cVar9 = func_0x00011d271eb0(iVar1);
  cVar10 = func_0x00011d271e90(iVar1);
  cVar11 = func_0x00011d271e50(iVar1);
  uVar3 = *param_3;
  if (param_4 < 0xd) {
    if (param_4 < 9) {
      uVar4 = 3 < param_4;
    }
    else {
      uVar4 = 2;
    }
  }
  else if (param_4 < 0x12) {
    uVar4 = 4;
    if (param_4 < 0xe) {
      uVar4 = 3;
    }
  }
  else {
    uVar4 = 5;
    if (param_4 != 0x12) {
      uVar4 = 5;
      F_98B440(0,xRam000000011d3c7a70,0x29e9);
    }
  }
  uVar14 = 0;
  if ((((0x1e < uVar3) && (uVar14 = 1, 0x3c < uVar3)) && (uVar14 = 2, 0x78 < uVar3)) && (uVar14 = 3, 0xb4 < uVar3)) {
    uVar14 = (300 < uVar3) + 4;
  }
  if (param_1 == '\v') {
    uVar13 = 0;
    if (param_2 == '\0') goto code_r0x00011d3c7924;
  }
  else {
    uVar13 = 5;
    if (cVar7 != '\0') goto code_r0x00011d3c7924;
    if (cVar9 == '\0' && cVar10 == '\0') {
      if ((cVar8 != '\0') || (cVar6 == '\0' && (iVar2 == 0xd & (uVar5 ^ 1)) == 1)) {
        if (cVar11 == '\0') {
          if (param_2 == '\0') {
            uVar13 = 0;
            if (uVar4 != 0) {
              uVar13 = (uint8)((uVar4 != 1) + 1);
            }
          }
          else {
            uVar13 = 4;
            if (param_2 == '\x01') {
              uVar13 = (uint8)((1 < uVar4) + 5);
            }
          }
        }
        else if (param_2 == '\0') {
          uVar13 = 0;
          if (uVar14 != 0) {
            uVar13 = (uint8)((uVar14 != 1) + 1);
          }
        }
        else {
          uVar13 = 4;
          if (param_2 == '\x01') {
            uVar13 = (uint8)((1 < uVar14) + 5);
          }
        }
        goto code_r0x00011d3c7924;
      }
      if (cVar11 == '\0') {
        if (param_2 == '\0') {
          uVar13 = 7;
          if (((uVar4 != 0) && (uVar13 = 8, uVar4 != 1)) && ((uVar13 = 9, uVar4 != 2 && (uVar13 = 10, uVar4 != 3)))) {
            uVar13 = (uint8)((uVar4 != 4) + 0xb);
          }
          goto code_r0x00011d3c7924;
        }
        uVar12 = (uint4)(1 < uVar4);
        if (param_2 != '\x01') {
          uVar13 = (uint8)(uVar12 + 0xd);
          goto code_r0x00011d3c7924;
        }
      }
      else {
        uVar13 = 9;
        if ((param_2 == '\0') || (uVar13 = 0xe, param_2 != '\x01')) goto code_r0x00011d3c7924;
        uVar12 = (uint4)(1 < uVar14);
      }
      uVar13 = (uint8)(uVar12 + 0xf);
      goto code_r0x00011d3c7924;
    }
  }
  uVar13 = (uint8)((param_2 == '\x01') + 4);
code_r0x00011d3c7924:
  iVar2 = *(int4 *)(iRam000000011d3c7a78 + uVar13 * 4);
  F_98B440(iVar2 != 0x12,xRam000000011d3c7a70,0xa67);
  return iVar2;
}
