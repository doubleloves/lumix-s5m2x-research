
void F_379730(int8 param_1,int4 *param_2)

{
  int8 iVar1;
  char cVar2;
  xunknown4 xVar3;
  
  if (*(int8 *)(param_2 + 2) == 0) {
    return;
  }
  if (*param_2 == 0) {
    func_0x00011cdb3c50(*(int8 *)(param_2 + 2),param_1);
    xVar3 = func_0x00011ca37a4c(0xb);
    iVar1 = iRam000000011cdaf7f0;
    *(int8 *)(iRam000000011cdaf7f0 + 8) = param_1;
    func_0x00011ca36c9c(0xb,xVar3);
    func_0x00011cdc0620();
    if (*(int8 *)(iVar1 + 8) != 0) {
      if (*(char *)(*(int8 *)(iVar1 + 8) + 0x92) == '\0') {
        func_0x00011cdbf390(5);
        func_0x00011cdc0670();
      }
      else {
        cVar2 = func_0x00011cdc0020(5);
        if (cVar2 != '\0') {
          *(uint1 *)(iRam000000011cdaf7f8 + 0x706) = *(uint1 *)(iRam000000011cdaf7f8 + 0x706) | 0x10;
        }
      }
    }
  }
  if (*(code **)(param_1 + 0xa0) == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011cdaf760. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_1 + 0xa0))(*(xunknown8 *)(param_1 + 0x98));
  return;
}
