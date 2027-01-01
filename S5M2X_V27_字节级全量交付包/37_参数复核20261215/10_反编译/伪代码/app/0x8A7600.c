
void F_8A7600(uint4 param_1,xunknown4 param_2,int4 param_3,int8 param_4,uint4 *param_5,xunknown8 *param_6,
             xunknown4 *param_7)

{
  uint4 uVar1;
  char cVar2;
  int8 iVar3;
  
  iVar3 = param_4 + (uint8)*param_5 * 0x20;
  if (*(char *)(iVar3 + 0x14) != '\0' || *(int4 *)(iVar3 + 0x18) != param_3) {
    cVar2 = F_8A75B0(iVar3);
    if (cVar2 != '\0') {
      func_0x00011d2dd420(param_2,param_3,iVar3);
    }
    iVar3 = param_4 + (uint8)*param_5 * 0x20;
  }
  *param_6 = *(xunknown8 *)(iVar3 + 8);
  *param_7 = *(xunknown4 *)(param_4 + (uint8)*param_5 * 0x20 + 0x10);
  uVar1 = 0;
  if (param_1 != 0) {
    uVar1 = (*param_5 + 1) / param_1;
  }
  *param_5 = (*param_5 + 1) - uVar1 * param_1;
  return;
}
