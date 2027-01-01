
void F_434070(xunknown1 param_1 [16],xunknown8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,
             xunknown8 param_6,xunknown8 param_7,xunknown8 param_8,uint4 *param_9)

{
  int8 iVar1;
  char *pcVar2;
  char cVar3;
  xunknown4 xVar4;
  xunknown8 extraout_d0;
  xunknown8 extraout_q0;
  xunknown1 *pxStack_1c0;
  xunknown1 *pxStack_1b8;
  xunknown1 *pxStack_1b0;
  xunknown8 xStack_1a8;
  xunknown1 axStack_180 [192];
  xunknown8 xStack_c0;
  xunknown8 xStack_b8;
  xunknown8 xStack_b0;
  xunknown8 xStack_a0;
  xunknown8 xStack_90;
  xunknown8 xStack_80;
  xunknown8 xStack_70;
  xunknown8 xStack_60;
  xunknown8 xStack_50;
  xunknown1 axStack_40 [8];
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  uint8 uStack_28;
  
  iVar1 = iRam000000011ce6a168;
  xStack_b8 = param_1._8_8_;
  xStack_c0 = param_1._0_8_;
  if (((*(int2 *)(iRam000000011ce6a168 + 0x3fe) == 0xf) && (*(int2 *)(iRam000000011ce6a168 + 0x5fe) == 0xf)) &&
     (cVar3 = func_0x00011ce680f0(), xStack_c0 = extraout_d0, xStack_b8 = extraout_q0, cVar3 != '\0')) {
    *param_9 = (uint4)*(uint2 *)(iVar1 + 0x200) << 6;
    param_9[1] = (uint4)*(uint2 *)(iVar1 + 0x220) << 6;
    param_9[2] = (uint4)*(uint2 *)(iVar1 + 0x400) << 6;
    param_9[3] = (uint4)*(uint2 *)(iVar1 + 0x420) << 6;
  }
  else {
    iVar1 = iRam000000011ce6a170;
    *param_9 = (uint4)*(uint2 *)(iRam000000011ce6a170 + 0x454) << 6;
    param_9[1] = (uint4)*(uint2 *)(iVar1 + 0x456) << 6;
    param_9[2] = (uint4)*(uint2 *)(iVar1 + 0x458) << 6;
    param_9[3] = (uint4)*(uint2 *)(iVar1 + 0x45a) << 6;
  }
  pcVar2 = pcRam000000011d130360;
  if ((*pcRam000000011ce6a178 == '\0') || ((*(uint2 *)(iRam000000011ce6a180 + 2) >> 1 & 1) == 0)) {
    return;
  }
  uStack_28 = (uint8)*param_9;
  xStack_38 = xRam000000011ce6a188;
  xStack_30 = 0x70c;
  if (*pcRam000000011d130360 != '\0') {
    pxStack_1b0 = axStack_40;
    xStack_1a8 = 0xffffff80ffffffc8;
    pxStack_1c0 = (xunknown1 *)register0x00000008;
    pxStack_1b8 = (xunknown1 *)register0x00000008;
    xStack_b0 = param_2;
    xStack_a0 = param_3;
    xStack_90 = param_4;
    xStack_80 = param_5;
    xStack_70 = param_6;
    xStack_60 = param_7;
    xStack_50 = param_8;
    xVar4 = func_0x00011ca378f4(axStack_180,0xc0,xRam000000011ce6a190,&pxStack_1c0);
    cVar3 = func_0x00011ca3770c();
    if (cVar3 == '\0') {
      func_0x00011d12e4c0();
      if (*pcVar2 == '\0') {
        func_0x00011d12e570();
      }
      else {
        func_0x00011d12f1c0(axStack_180);
        func_0x00011d12e570();
      }
      return;
    }
    if ((*pcVar2 != '\0') && (*pcRam000000011d130368 != '\0')) {
      func_0x00011d12fa20(xRam000000011d130370,axStack_180,xVar4);
      func_0x00011ca37994(*pxRam000000011d130378);
    }
  }
  return;
}
