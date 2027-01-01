
uint4 F_982340(uint4 param_1,uint4 param_2,uint4 param_3)

{
  uint4 uVar1;
  
  uVar1 = (param_1 & 0xffff) - (param_2 & 0xffff) & 0xffff;
  if (uVar1 % 6 == 1) {
    return (param_3 & 0xffff) + (int4)(uVar1 - 1) / 3 & 0xffff;
  }
  if (uVar1 % 6 == 4) {
    return (int4)(uVar1 - 4) / 3 + (param_3 & 0xffff) + 1 & 0xffff;
  }
  return 0;
}
