
xunknown8 F_D0AF50(int8 param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  int8 iVar4;
  
  if (param_1 == 0) {
    return 0xd;
  }
  iVar4 = *(int8 *)(param_1 + 0x318);
  if (*(int4 *)(iVar4 + 0xb34) == 1) {
    if (*(int4 *)(iVar4 + 0x10) == 1) {
code_r0x00011d740fb8:
      *(xunknown1 *)(param_1 + 0x9dd) = 1;
      return 0;
    }
    *(xunknown1 *)(param_1 + 0x9dd) = 0;
  }
  else {
    if ((*(int4 *)(iVar4 + 0x10) == 1) && (uVar2 = *(uint4 *)(iVar4 + 0xba4), uVar2 != 0)) {
      uVar1 = *(uint4 *)(iVar4 + 0xb00) >> 1;
      if (*(char *)(param_1 + 0x9dc) == '\0') {
        uVar1 = *(uint4 *)(iVar4 + 0xb00);
      }
      uVar3 = 0;
      if (uVar2 != 0) {
        uVar3 = uVar1 / uVar2;
      }
      if (3 < uVar3) goto code_r0x00011d740fb8;
    }
    *(xunknown1 *)(param_1 + 0x9dd) = 0;
  }
  return 0;
}
