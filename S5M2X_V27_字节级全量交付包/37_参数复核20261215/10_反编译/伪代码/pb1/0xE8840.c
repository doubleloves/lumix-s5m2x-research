
int8 F_E8840(xunknown4 param_1,xunknown4 param_2,xunknown4 param_3,xunknown4 param_4,xunknown4 param_5,
            xunknown4 param_6,xunknown4 param_7)

{
  int4 iVar1;
  int8 iVar2;
  
  while( true ) {
    iVar2 = func_0x00011d5c4330(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
    if (iVar2 != 0) {
      return iVar2;
    }
    iVar1 = func_0x00011d58d900();
    if (iVar1 != 0x1002) break;
    iVar1 = F_A5C50(1,0);
    if (iVar1 < 1) {
      return 0;
    }
  }
  return 0;
}
