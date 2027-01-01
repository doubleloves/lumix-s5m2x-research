
void F_8CDEC0(uint4 param_1,xunknown8 param_2,xunknown8 param_3,xunknown4 *param_4,xunknown1 param_5,
             xunknown1 *param_6)

{
  uint2 uVar1;
  int8 iVar2;
  char cVar3;
  xunknown1 xVar4;
  
  iVar2 = iRam000000011d304080;
  if (param_6 == (xunknown1 *)0x0 || param_4 == (xunknown4 *)0x0) {
    return;
  }
  if ((*(uint2 *)(iRam000000011d304080 + 0x188da) >> 1 & 1) != 0) {
    *param_6 = 0;
    param_6[1] = 0;
    return;
  }
  cVar3 = func_0x00011d388740();
  if (cVar3 != '\0') goto code_r0x00011d303f80;
  if (param_1 == 8) {
code_r0x00011d304054:
    *param_6 = 0;
    if ((*(uint2 *)(iRam000000011d304080 + 0x188da) >> 0xb & 1) != 0) {
      param_6[1] = 0;
      goto code_r0x00011d303f88;
    }
  }
  else {
    if (param_1 < 9) {
      if (param_1 == 3) goto code_r0x00011d304010;
      if (param_1 < 3) {
        if (param_1 == 0) {
          xVar4 = func_0x00011cd15c30(0);
          *param_6 = xVar4;
          uVar1 = *(uint2 *)(iVar2 + 0x188da);
          goto joined_r0x00011d303f68;
        }
        if (param_1 == 2) goto code_r0x00011d304054;
      }
      else if (4 < param_1) goto code_r0x00011d304004;
code_r0x00011d303f80:
      *param_6 = 0;
      param_6[1] = 0;
      goto code_r0x00011d303f88;
    }
    if (param_1 == 0x10) goto code_r0x00011d304054;
    if (param_1 < 0x11) {
      if (param_1 != 0xe) {
        if (param_1 == 0xf) {
code_r0x00011d304004:
          cVar3 = func_0x00011cf32d40();
          if (cVar3 == '\0') goto code_r0x00011d304010;
        }
        goto code_r0x00011d303f80;
      }
    }
    else if (param_1 != 0x15) {
      if (param_1 != 0x16) {
        if (param_1 == 0x12) goto code_r0x00011d304004;
        goto code_r0x00011d303f80;
      }
      goto code_r0x00011d304054;
    }
code_r0x00011d304010:
    xVar4 = func_0x00011cd15c30(1);
    *param_6 = xVar4;
    uVar1 = *(uint2 *)(iRam000000011d304080 + 0x188da);
joined_r0x00011d303f68:
    if ((uVar1 >> 0xb & 1) != 0) {
      param_6[1] = 0;
      goto code_r0x00011d303f88;
    }
  }
  cVar3 = func_0x00011d36c730();
  xVar4 = 0;
  if (cVar3 == '\0') {
    xVar4 = param_5;
  }
  param_6[1] = xVar4;
code_r0x00011d303f88:
  *(xunknown4 *)(param_6 + 4) = 0;
  *(xunknown4 *)(param_6 + 8) = 0;
  *(xunknown4 *)(param_6 + 0xc) = 0;
  *(xunknown4 *)(param_6 + 0x10) = 0;
  *(xunknown4 *)(param_6 + 0x14) = *param_4;
  *(xunknown4 *)(param_6 + 0x18) = param_4[1];
  *(xunknown4 *)(param_6 + 0x1c) = param_4[2];
  *(xunknown4 *)(param_6 + 0x20) = param_4[3];
  *(xunknown4 *)(param_6 + 0x24) = param_4[4];
  *(xunknown4 *)(param_6 + 0x28) = param_4[9];
  *(xunknown4 *)(param_6 + 0x2c) = param_4[10];
  return;
}
