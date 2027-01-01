
void F_101D5E0(int4 *param_1,xunknown4 *param_2,xunknown4 *param_3)

{
  int4 iVar1;
  xunknown4 xVar2;
  
  iVar1 = *param_1;
  if (param_1[1] == 0) {
    if (iVar1 == 1) {
      xVar2 = 7;
      goto code_r0x00011da53600;
    }
    if (iVar1 == 0) {
      xVar2 = 4;
      goto code_r0x00011da53600;
    }
  }
  else {
    if (iVar1 == 1) {
      xVar2 = 3;
      goto code_r0x00011da53600;
    }
    if (iVar1 == 0) {
      xVar2 = 0;
      goto code_r0x00011da53600;
    }
  }
  if (iVar1 != 2) {
    *param_2 = 0;
    *param_3 = 0;
    return;
  }
  xVar2 = 1;
code_r0x00011da53600:
  *param_2 = xVar2;
  *param_3 = 0;
  return;
}
