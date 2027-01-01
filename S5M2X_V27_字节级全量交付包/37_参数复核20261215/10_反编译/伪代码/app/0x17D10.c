
xunknown8 F_17D10(int8 param_1,int8 param_2,xunknown4 param_3,xunknown8 param_4,xunknown8 param_5)

{
  int4 iVar1;
  int8 iVar2;
  xunknown8 xVar3;
  xunknown8 *pxVar4;
  uint4 uStack_4;
  
  if (*(int8 *)(param_1 + 0x28) != 0) goto code_r0x00011ca4dd94;
  if (param_2 == 0) {
    return 1;
  }
  iVar1 = func_0x00011ca46020(param_2,&uStack_4);
  if (iVar1 == 0) {
    iVar2 = *(int8 *)(param_1 + 0x28);
    if (uStack_4 == 2) {
      if (0x7fffffffffffffffU - iVar2 < 0x12) goto code_r0x00011ca4de9c;
      func_0x00011db6fdc8(param_1 + 0x20,0x11ec9fba0,0x12);
      *(xunknown4 *)(param_1 + 0x40) = 0;
      *(int4 *)(param_1 + 0x44) = (int4)*(xunknown8 *)(param_1 + 0x28);
      goto code_r0x00011ca4dd94;
    }
    if (uStack_4 < 3) {
      if (uStack_4 == 0) {
        if (5 < 0x7fffffffffffffffU - iVar2) {
          func_0x00011db6fdc8(param_1 + 0x20,0x11ec9fb88,6);
          *(xunknown4 *)(param_1 + 0x40) = 0;
          *(int4 *)(param_1 + 0x44) = (int4)*(xunknown8 *)(param_1 + 0x28);
          goto code_r0x00011ca4dd94;
        }
code_r0x00011ca4de9c:
        pxVar4 = (xunknown8 *)func_0x00011db45e80(0x11ec9f290);
        func_0x00011ca539c0();
        func_0x00011ca58af0(pxVar4 + 9);
        *pxVar4 = 0x11ec9fab8;
        pxVar4[9] = 0x11ec9fb28;
        return 0x11ec9fb28;
      }
      if (uStack_4 == 1) {
        if (0x7fffffffffffffffU - iVar2 < 9) goto code_r0x00011ca4de9c;
        func_0x00011db6fdc8(param_1 + 0x20,0x11ec9fb90,9);
        iVar2 = *(int8 *)(param_1 + 0x28);
      }
    }
    else {
      if (uStack_4 == 3) {
        if (0x11 < 0x7fffffffffffffffU - iVar2) {
          func_0x00011db6fdc8(param_1 + 0x20,0x11ec9fbb8,0x12);
          *(xunknown4 *)(param_1 + 0x40) = 0;
          *(int4 *)(param_1 + 0x44) = (int4)*(xunknown8 *)(param_1 + 0x28);
          goto code_r0x00011ca4dd94;
        }
        goto code_r0x00011ca4de9c;
      }
      if (uStack_4 == 4) {
        if (0x7fffffffffffffffU - iVar2 < 0x15) goto code_r0x00011ca4de9c;
        func_0x00011db6fdc8(param_1 + 0x20,0x11ec9fbd0,0x15);
        goto code_r0x00011ca4de00;
      }
    }
    *(xunknown4 *)(param_1 + 0x40) = 0;
    *(int4 *)(param_1 + 0x44) = (int4)iVar2;
  }
  else {
code_r0x00011ca4de00:
    *(xunknown4 *)(param_1 + 0x40) = 0;
    *(int4 *)(param_1 + 0x44) = (int4)*(xunknown8 *)(param_1 + 0x28);
  }
code_r0x00011ca4dd94:
  xVar3 = func_0x00011ca53a70(param_1,param_3,param_4,param_5);
  return xVar3;
}
