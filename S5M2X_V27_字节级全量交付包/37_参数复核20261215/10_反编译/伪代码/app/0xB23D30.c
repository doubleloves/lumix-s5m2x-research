
xunknown8 F_B23D30(int8 param_1,xunknown4 param_2,int4 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  int4 iVar3;
  xunknown8 xVar4;
  
  xVar4 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x14,0xffffffff);
  if ((int4)xVar4 < 0) {
    return xVar4;
  }
  xVar4 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x654,param_2);
  if ((int4)xVar4 < 0) {
    return xVar4;
  }
  uVar2 = param_3 + 7U >> 3 & 0xffff;
  uVar1 = uVar2 | 0x210000;
  if (*(int4 *)(param_1 + 0x98) == 0) {
    uVar1 = uVar2 | 0x10000;
  }
  xVar4 = func_0x00011d568d00(*(xunknown8 *)(param_1 + 0x10),0);
  if ((int4)xVar4 < 0) {
    return xVar4;
  }
  if (*(int4 *)(param_1 + 0x8c) == 0) {
    xVar4 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x658,uVar1);
    iVar3 = (int4)xVar4;
  }
  else {
    if (*(int4 *)(param_1 + 0x8c) != 1) goto code_r0x00011d559dcc;
    xVar4 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x3a4,uVar1);
    iVar3 = (int4)xVar4;
  }
  if (iVar3 < 0) {
    return xVar4;
  }
code_r0x00011d559dcc:
  *(int4 *)(param_1 + 0x228) = *(int4 *)(param_1 + 0x228) + 1;
  *(xunknown4 *)(param_1 + 0x22c) = param_2;
  return 0;
}
