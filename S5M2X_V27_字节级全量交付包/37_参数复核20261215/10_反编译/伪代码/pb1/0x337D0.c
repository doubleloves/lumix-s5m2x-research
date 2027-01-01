
int4 F_337D0(int8 *param_1,xunknown2 param_2,int4 param_3)

{
  int4 iVar1;
  xunknown4 xVar2;
  int4 iVar3;
  int2 iVar4;
  int4 iVar5;
  int4 iVar6;
  int8 iVar7;
  int8 iVar8;
  int2 iStack_8;
  int2 iStack_6;
  int4 iStack_4;
  
  iStack_8 = 0;
  iStack_6 = 0;
  iVar8 = *param_1;
  if (((param_3 < 0) || (iVar8 + (int8)param_3 * 0x1a + 0x1890 == 0)) ||
     (iVar7 = iVar8 + (int8)param_3 * 0x1a, (*(uint2 *)(iVar7 + 0x1890) >> 2 & 1) == 0)) {
    iVar6 = func_0x00011ede8a30(param_1,param_2,param_3,2,(int4)param_1[3],&iStack_8,&iStack_6);
    if (iVar6 == -10000 || iVar6 == -1) {
      return 0;
    }
  }
  else {
    if (*(int2 *)(iVar7 + 0x1898) == 0 || *(int2 *)(iVar7 + 0x1898) == -10000) {
      return 0;
    }
    iStack_8 = *(int2 *)(iVar7 + 0x189c);
    iStack_6 = *(int2 *)(iVar7 + 0x189e);
  }
  iVar6 = *(int4 *)(*(int8 *)(iVar8 + 0x28) + 0x30) * 2;
  if (1 < *(int4 *)(*(int8 *)(iVar8 + 0x28) + 0x2c) - 1U) {
    iVar6 = 0;
  }
  if ((int4)param_1[3] == 0) {
    xVar2 = *(xunknown4 *)(iVar8 + 0x2bdc);
  }
  else {
    xVar2 = *(xunknown4 *)(iVar8 + 0x2be0);
  }
  func_0x00011ede8840(iVar8,param_2,param_3,0,xVar2,&iStack_4,0,0);
  if (iStack_8 < 0) {
    iVar4 = 0;
    if (iStack_4 != 0) {
      iVar4 = (int2)((((iStack_8 * iStack_4) / 1000) * 1000) / iStack_4);
    }
    iStack_6 = (iStack_8 + iStack_6) - iVar4;
  }
  iVar3 = *piRam000000011ede9970;
  iVar1 = 1 - iVar3;
  if (0 < iStack_6) {
    iVar1 = iVar3 + -1;
  }
  iVar5 = 0;
  if (iVar3 != 0) {
    iVar5 = (iVar1 + iStack_6 * iStack_4) / iVar3;
  }
  return iVar5 + *(int4 *)(iVar8 + 0x2c0c) + iVar6;
}
