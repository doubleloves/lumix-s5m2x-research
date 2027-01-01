
int4 F_A5C50(int4 param_1,uint4 param_2)

{
  uint4 uVar1;
  int4 iVar2;
  int4 iVar3;
  int8 iVar4;
  int8 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  
  iVar4 = func_0x00011d53f870();
  iVar5 = func_0x00011ee70970();
  if (iVar4 != iVar5) {
    return 0;
  }
  if ((param_2 & 0xff) == 0) {
    if (param_1 == 0) {
      return 0;
    }
    iVar3 = func_0x00011ee5b020(xRam000000011ee5bd98,param_1);
    uVar6 = 4;
    uVar7 = 8;
code_r0x00011ee5bd38:
    iVar2 = func_0x00011ee5b020(xRam000000011ee5bda0,param_1);
    iVar3 = iVar3 + iVar2;
    uVar1 = uVar7;
  }
  else {
    uVar1 = param_2 & 8;
    uVar7 = param_2 & 8;
    uVar6 = param_2 & 4;
    iVar3 = param_1;
    if ((param_2 & 1) == 0) {
      iVar3 = 0;
      if (((param_2 >> 1 & 1) != 0) && (iVar3 = param_1, param_1 != 0)) {
        iVar3 = 0;
        goto code_r0x00011ee5bd38;
      }
    }
    else {
      if (param_1 == 0) {
        if ((param_2 & 2) == 0) goto code_r0x00011ee5bcbc;
        goto joined_r0x00011ee5bd6c;
      }
      iVar3 = func_0x00011ee5b020(xRam000000011ee5bd98,param_1);
      if ((param_2 & 2) != 0) goto code_r0x00011ee5bd38;
    }
    uVar1 = param_2 & 8;
  }
joined_r0x00011ee5bd6c:
  if ((uVar1 != 0) && (param_1 != 0)) {
    iVar2 = func_0x00011ee5b020(xRam000000011ee5bda8,param_1);
    iVar3 = iVar2 + iVar3;
  }
code_r0x00011ee5bcbc:
  if ((uVar6 == 0) || (param_1 == 0)) {
    return iVar3;
  }
  iVar2 = func_0x00011ee5b020(xRam000000011ee5bdb0,param_1);
  return iVar3 + iVar2;
}
