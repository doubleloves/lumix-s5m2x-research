
int4 F_288FB0(int8 param_1,xunknown4 param_2,int4 param_3,int8 param_4,xunknown2 *param_5,int2 *param_6)

{
  uint4 uVar1;
  int4 iVar2;
  xunknown2 xStack_8;
  int2 iStack_6;
  xunknown1 axStack_4 [2];
  int2 iStack_2;
  
  if (param_1 == 0) {
    return -1;
  }
  if ((param_4 != 0) && (*(int8 *)(param_1 + 8) != param_4)) {
    func_0x00011f03ea70(param_1,param_4);
  }
  uVar1 = 0;
  if (param_3 != 0) {
    iVar2 = func_0x00011edd37b0(param_2,0);
    uVar1 = (uint4)(iVar2 == 0);
  }
  *(uint4 *)(param_1 + 4) = uVar1;
  if (param_5 != (xunknown2 *)0x0) {
    *param_5 = 0;
  }
  if (param_6 != (int2 *)0x0) {
    *param_6 = 0;
  }
  iVar2 = func_0x00011f03dcb0(param_1,param_2,&xStack_8,&iStack_6,axStack_4,&iStack_2);
  if (iVar2 == 0) {
    iVar2 = -10000;
  }
  else {
    if (*(int4 *)(param_1 + 4) == 0) {
      if (param_5 != (xunknown2 *)0x0) {
        *param_5 = xStack_8;
      }
      iVar2 = (int4)iStack_6;
      if (param_6 != (int2 *)0x0) {
        *param_6 = iStack_6;
      }
    }
    else {
      iVar2 = (int4)iStack_2;
    }
    iVar2 = (int4)(int2)((iVar2 * *piRam000000011f03f0b8 + 999) / 1000);
  }
  return iVar2;
}
