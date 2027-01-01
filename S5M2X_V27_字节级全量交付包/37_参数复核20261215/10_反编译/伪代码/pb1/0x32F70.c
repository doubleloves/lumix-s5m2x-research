
int4 F_32F70(int8 *param_1,uint4 param_2,xunknown4 param_3,int4 param_4,xunknown8 param_5,xunknown4 *param_6)

{
  int4 iVar1;
  int4 iVar2;
  int4 iVar3;
  int4 iVar4;
  int8 iVar5;
  int4 iStack_28;
  int4 iStack_24;
  uint4 uStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown8 xStack_10;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  param_2 = param_2 & 0xffff;
  xStack_8 = (xunknown4)((uint8)(int8)param_4 >> 1);
  xStack_1c = (xunknown4)param_1[3];
  iVar5 = *param_1;
  xStack_18 = *(xunknown4 *)(iVar5 + 0x2be0);
  uStack_20 = param_2;
  xStack_10 = param_5;
  iVar4 = func_0x00011ede8ce0(param_1,param_3,0,&uStack_20);
  if (iVar4 == 0) {
    *param_6 = xStack_4;
    func_0x00011ede8670(iVar5,param_2,param_3,&iStack_28,&iStack_24);
    iVar3 = iStack_24;
    (**(code **)(iVar5 + 0x2b10))(*(xunknown8 *)(iVar5 + 0x118),param_2,param_3,0x3ef,&iStack_24);
    iVar1 = (*piRam000000011ede90e0 * iStack_24) / 1000;
    if ((iVar1 != 0) || (iVar2 = (*piRam000000011ede90e0 * 1000 + 999) / 1000, iVar2 != iVar3 || iVar2 != iStack_28))
    {
      func_0x00011ede8910(iVar5,&uStack_20,iStack_28,iVar3,iVar1);
      return 0;
    }
  }
  else if (iVar4 == -10000) {
    *param_6 = 0;
    return 0;
  }
  return iVar4;
}
