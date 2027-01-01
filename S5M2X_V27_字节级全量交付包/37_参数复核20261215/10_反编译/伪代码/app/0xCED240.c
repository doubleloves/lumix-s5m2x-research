
void F_CED240(int8 param_1,uint4 param_2,uint4 param_3,int8 param_4,int8 param_5,char param_6)

{
  int4 iVar1;
  int8 iVar2;
  int4 *piVar3;
  
  param_3 = param_3 & 0xffff;
  if (param_6 == '\0') {
    if (param_3 == 0) {
      return;
    }
  }
  else {
    param_3 = param_3 + 1 & 0xffff;
  }
  iVar1 = (param_2 & 0xffff) * 2;
  param_4 = param_4 + (int8)iVar1 * 0x14;
  piVar3 = (int4 *)(param_5 + (int8)iVar1 * 0x10 + 8);
  iVar2 = 0;
  do {
    func_0x00011dacc170(iVar1 + (int4)iVar2,param_4);
    if (*piVar3 == 0) {
      *(xunknown1 *)(param_1 + iVar1 + iVar2) = 0;
    }
    iVar2 = iVar2 + 1;
    param_4 = param_4 + 0x14;
    piVar3 = piVar3 + 4;
  } while (iVar2 != (uint8)(param_3 - 1) + 1);
  return;
}
