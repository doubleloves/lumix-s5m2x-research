
uint4 F_982010(uint4 param_1,uint4 param_2,uint4 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  int4 iVar3;
  
  param_3 = param_3 & 0xffff;
  uVar1 = (param_1 & 0xffff) - (param_2 & 0xffff) & 0xffff;
  uVar2 = uVar1 % 6;
  if (uVar2 == 3) {
    iVar3 = uVar1 - 3;
code_r0x00011d3b8090:
    return iVar3 / 3 + param_3 + 1 & 0xffff;
  }
  if (uVar2 < 4) {
    if (uVar2 == 1) {
      return (int4)(uVar1 - 1) / 3 + (param_3 - 1) & 0xffff;
    }
    if (uVar2 != 2) {
code_r0x00011d3b80b4:
      return param_3 + uVar1 / 3 & 0xffff;
    }
    iVar3 = uVar1 - 2;
  }
  else {
    if (uVar2 != 4) {
      if (uVar2 == 5) {
        iVar3 = uVar1 - 5;
        goto code_r0x00011d3b8090;
      }
      goto code_r0x00011d3b80b4;
    }
    iVar3 = uVar1 - 4;
  }
  return param_3 + iVar3 / 3 & 0xffff;
}
