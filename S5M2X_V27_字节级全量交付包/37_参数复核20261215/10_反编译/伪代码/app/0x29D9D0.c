
void F_29D9D0(int2 param_1,xunknown1 param_2,int2 *param_3)

{
  int2 iVar1;
  
  func_0x00011d3c1440(param_3 != (int2 *)0x0,xRam000000011ccd3a50,0x284);
  iVar1 = *param_3;
  while( true ) {
    if (iVar1 == -1) {
      return;
    }
    if (param_1 == iVar1) break;
    param_3 = param_3 + 8;
    iVar1 = *param_3;
  }
  if ((char)param_3[1] == '\0') {
    return;
  }
  *(xunknown1 *)(param_3 + 1) = param_2;
  return;
}
