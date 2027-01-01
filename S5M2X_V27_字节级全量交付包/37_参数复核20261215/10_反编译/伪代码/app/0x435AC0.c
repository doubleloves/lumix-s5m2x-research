
void F_435AC0(xunknown2 *param_1,xunknown4 *param_2,int4 *param_3)

{
  xunknown8 xVar1;
  int4 iVar2;
  
  xVar1 = xRam000000011ce6bb78;
  func_0x00011d3c1440(param_1 != (xunknown2 *)0x0,xRam000000011ce6bb78,0x364);
  func_0x00011d3c1440(param_2 != (xunknown4 *)0x0,xVar1,0x365);
  func_0x00011d3c1440(param_3 != (int4 *)0x0,xVar1,0x366);
  iVar2 = func_0x00011cf04a10(0x840,0x6b0,param_2[2],*param_2,*param_1);
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  *param_3 = iVar2;
  iVar2 = func_0x00011cf04a10(0x840,0x6b0,param_2[3],param_2[1],param_1[1]);
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  param_3[1] = iVar2;
  return;
}
