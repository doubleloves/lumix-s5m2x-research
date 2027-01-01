
void F_83B440(xunknown8 param_1,xunknown8 *param_2)

{
  xunknown1 xVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[4] = 0;
  param_2[5] = 0;
  xVar2 = func_0x00011d2712d0();
  *(xunknown4 *)param_2 = xVar2;
  xVar2 = F_83B280(param_1);
  *(xunknown4 *)((int8)param_2 + 0x1c) = xVar2;
  xVar2 = func_0x00011d271220(param_1);
  *(xunknown4 *)(param_2 + 4) = xVar2;
  xVar1 = func_0x00011d271380(param_1);
  *(xunknown1 *)((int8)param_2 + 0x24) = xVar1;
  xVar3 = func_0x00011d271320(param_1);
  param_2[5] = xVar3;
  return;
}
