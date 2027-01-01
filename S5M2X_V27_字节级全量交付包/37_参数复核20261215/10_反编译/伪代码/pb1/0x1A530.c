
xunknown8 F_1A530(int8 param_1,int8 param_2,int4 param_3,xunknown8 param_4,xunknown4 *param_5,xunknown8 param_6,
                 xunknown4 *param_7)

{
  xunknown2 xVar1;
  char cVar2;
  xunknown8 xVar3;
  
  xVar1 = *(xunknown2 *)(*(int8 *)(param_2 + 8) + (int8)param_3 * 2);
  if ((*(int8 *)(param_1 + 0x1df8) == 0) ||
     (cVar2 = F_19DF0(param_1,xVar1,param_4,param_5,param_6,param_7), cVar2 == '\0')) {
    xVar3 = F_1A2C0(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
    if ((int4)xVar3 < 0) {
      return xVar3;
    }
    if (*(int8 *)(param_1 + 0x1df8) != 0) {
      F_19EE0(param_1,xVar1,*param_5,*param_7);
    }
  }
  return 0;
}
