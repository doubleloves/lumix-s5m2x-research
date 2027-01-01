
xunknown8 F_32CE0(int8 *param_1,int4 param_2,int4 *param_3,xunknown4 *param_4)

{
  xunknown8 xVar1;
  int8 iVar2;
  int8 iVar3;
  int4 iVar4;
  int8 iVar5;
  int8 iVar6;
  
  iVar5 = *param_1;
  iVar6 = *(int8 *)(iVar5 + 0x38);
  if (((param_2 < 0) || (iVar5 + (int8)param_2 * 0x1a + 0x1890 == 0)) ||
     (iVar2 = iVar5 + (int8)param_2 * 0x1a, (*(uint2 *)(iVar2 + 0x1890) & 1) == 0)) {
    iVar4 = func_0x00011f03efb0(param_1[1],*param_4,param_4[1],param_1[2],0,0);
    if (iVar4 == -10000 || iVar4 == -1) {
      if (*(int4 *)(iVar5 + 0x40) < 1) {
        xVar1 = func_0x00011f03ed80(param_1[1],param_4,0);
        iVar4 = 0;
      }
      else {
        iVar4 = func_0x00011f03efb0(param_1[1],*param_4,param_4[1],*(xunknown8 *)(iVar6 + 0x40),0,0);
        xVar1 = func_0x00011f03ed80(param_1[1],param_4,*(xunknown8 *)(iVar6 + 0x40));
      }
    }
    else {
      xVar1 = func_0x00011f03ed80(param_1[1],param_4,param_1[2]);
    }
    if (param_3 == (int4 *)0x0) {
      return xVar1;
    }
    *param_3 = iVar4;
    return xVar1;
  }
  param_4[7] = 0;
  if (*(char *)(iVar2 + 0x1892) == '\0') {
    iVar4 = -10000;
    xVar1 = 0xffffd8f0;
    goto code_r0x00011ede8d5c;
  }
  if (*(char *)(iVar2 + 0x1893) == '\x01') {
    iVar5 = param_1[1];
    iVar3 = param_1[2];
    if ((*(uint2 *)(iVar2 + 0x1890) >> 2 & 1) == 0) {
      iVar4 = func_0x00011f03efb0(iVar5,*param_4,param_4[1],iVar3,0,0);
      iVar5 = param_1[1];
      iVar3 = param_1[2];
    }
    else {
code_r0x00011ede8e54:
      iVar4 = (int4)*(int2 *)(iVar2 + 0x1898);
    }
  }
  else {
    iVar4 = -10000;
    xVar1 = 0xffffd8f0;
    if (*(char *)(iVar2 + 0x1893) != '\x02') goto code_r0x00011ede8d5c;
    iVar5 = param_1[1];
    iVar3 = *(int8 *)(iVar6 + 0x40);
    if ((*(uint2 *)(iVar2 + 0x1890) >> 2 & 1) != 0) goto code_r0x00011ede8e54;
    iVar4 = func_0x00011f03efb0(iVar5,*param_4,param_4[1],iVar3,0,0);
    iVar5 = param_1[1];
    iVar3 = *(int8 *)(iVar6 + 0x40);
  }
  xVar1 = func_0x00011f03ed80(iVar5,param_4,iVar3);
code_r0x00011ede8d5c:
  if (param_3 == (int4 *)0x0) {
    return xVar1;
  }
  *param_3 = iVar4;
  return xVar1;
}
