
xunknown4 F_2E640(uint8 param_1,xunknown1 param_2,xunknown8 param_3,xunknown8 param_4,int4 param_5,xunknown4 param_6,
                 xunknown8 param_7)

{
  int4 iVar1;
  xunknown4 xVar2;
  
  iVar1 = (int4)param_1;
  xVar2 = 1;
  if ((iVar1 < 0x5d && param_5 < 3) && (*(int8 *)(iRam000000010f9546f8 + (int8)iVar1 * 8) != 0)) {
    xVar2 = (**(code **)(iRam000000010f9546f8 + (int8)iVar1 * 8))(param_1,param_2);
  }
  if (*piRam000000010f954700 != 0) {
    (*(code *)*piRam000000010f954700)(param_1 & 0xffffffff,param_2,param_3,param_4,param_5,param_6,param_7);
  }
  return xVar2;
}
