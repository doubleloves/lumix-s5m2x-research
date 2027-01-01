
xunknown8 F_388100(int8 param_1,int8 param_2,int8 param_3)

{
  int4 iVar1;
  uint4 uVar2;
  uint1 uVar3;
  int4 iVar4;
  int4 iVar5;
  int4 iVar6;
  uint1 *puVar7;
  char cVar8;
  
  iVar6 = func_0x00011cdaa450();
  *(int4 *)(param_3 + 0x9c) = iVar6;
  if (iVar6 != 0) {
    return 1;
  }
  uVar3 = *(uint1 *)(param_1 + 0x56);
  iVar6 = *(int4 *)(param_3 + 0xb8);
  uVar2 = *(uint4 *)(param_1 + 0x58);
  if (uVar2 == 0xf) {
    if (iVar6 == 0) {
      if ((*(uint1 *)(iRam000000011cdbe2f8 + 0x6fe) >> 4 & 1) == 0) {
code_r0x00011cdbe2b8:
        if (*(char *)(iRam000000011cdbe300 + 0xaa0) != '\b') goto code_r0x00011cdbe160;
      }
    }
    else if (2 < iVar6 - 4U) goto code_r0x00011cdbe2b8;
code_r0x00011cdbe248:
    if (uVar3 == 0) goto code_r0x00011cdbe274;
code_r0x00011cdbe24c:
    if ((*(char *)(param_1 + 0x47) != '\0') && (*(char *)(param_1 + 0x48) != '\0')) {
      return 0;
    }
    if ((uVar3 < 2) || (*(char *)(param_1 + 0x4b) == '\0')) goto code_r0x00011cdbe274;
    cVar8 = *(char *)(param_1 + 0x4c);
  }
  else {
    if ((iVar6 == 6) || (*(char *)(iRam000000011cdbe300 + 0xaa0) == '\b')) {
      if (1 < uVar2) goto code_r0x00011cdbe248;
      if (uVar3 == 0) {
        return 0;
      }
    }
    else {
code_r0x00011cdbe160:
      if (uVar3 == 0) {
        if (uVar2 < 2) {
          return 0;
        }
        goto code_r0x00011cdbe274;
      }
      puVar7 = (uint1 *)(param_1 + 0x45);
      cVar8 = '\0';
      do {
        if ((puVar7[2] != 0) && (puVar7[3] != 0)) {
          iVar6 = (uint4)puVar7[2] + (uint4)*puVar7 * 2;
          iVar4 = iVar6 + -0x29;
          iVar1 = (uint4)puVar7[3] + (uint4)puVar7[1] * 2;
          iVar5 = iVar1 + -0x13;
          if (0 < iVar4) {
            iVar4 = iVar6 + -0x28;
          }
          if (0 < iVar5) {
            iVar5 = iVar1 + -0x12;
          }
          cVar8 = cVar8 + '\x01';
          if (*(char *)(param_2 + 0x3188 + (int8)((iVar4 >> 1) + 0x14 + ((iVar5 >> 1) + 9) * 0x29)) != '\0')
          goto code_r0x00011cdbe204;
        }
        puVar7 = puVar7 + 4;
      } while ((uint1 *)(param_1 + 0x49 + (uint8)(uint1)(uVar3 - 1) * 4) != puVar7);
      if (cVar8 != '\0') {
        *(xunknown4 *)(param_3 + 0x9c) = 3;
        return 1;
      }
code_r0x00011cdbe204:
      if (1 < uVar2) goto code_r0x00011cdbe24c;
    }
    if ((*(char *)(param_1 + 0x47) == '\0') || (*(char *)(param_1 + 0x48) == '\0')) goto code_r0x00011cdbe274;
    if (uVar3 < 2) {
      return 0;
    }
    if (*(char *)(param_1 + 0x4b) == '\0') goto code_r0x00011cdbe274;
    cVar8 = *(char *)(param_1 + 0x4c);
  }
  if (cVar8 != '\0') {
    return 0;
  }
code_r0x00011cdbe274:
  *(xunknown4 *)(param_3 + 0x9c) = 4;
  return 1;
}
