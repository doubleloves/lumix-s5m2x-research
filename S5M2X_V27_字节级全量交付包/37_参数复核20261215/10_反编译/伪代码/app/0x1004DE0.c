
xunknown8 F_1004DE0(int4 param_1,xunknown4 *param_2,uint4 *param_3,xunknown1 *param_4)

{
  uint4 uVar1;
  xunknown4 xVar2;
  
  uVar1 = *param_3;
  if (param_1 == 3 || param_1 == 0xc) {
    if ((uVar1 < 5) && (param_3[1] < 8 && uVar1 == 4)) {
      xVar2 = 4;
code_r0x00011da3ae34:
      *param_2 = xVar2;
      param_2[1] = *(xunknown4 *)(iRam000000011da3ae70 + (uint8)param_3[1] * 4);
      *param_4 = 1;
      return 0;
    }
  }
  else if ((uVar1 < 5) && (param_3[1] < 8 && uVar1 != 4)) {
    xVar2 = *(xunknown4 *)(iRam000000011da3ae68 + (uint8)uVar1 * 4);
    goto code_r0x00011da3ae34;
  }
  return 3;
}
