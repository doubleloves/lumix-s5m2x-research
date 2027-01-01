
xunknown8 F_11023D0(xunknown8 param_1,xunknown8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,
                   xunknown8 param_6,xunknown8 param_7,xunknown8 param_8,xunknown1 *param_9,uint8 param_10,
                   xunknown8 param_11,xunknown8 param_12,xunknown8 param_13,xunknown8 param_14,xunknown8 param_15,
                   xunknown8 param_16)

{
  int4 iVar1;
  xunknown8 xVar2;
  xunknown4 *pxVar3;
  xunknown1 *pxStack_1a0;
  xunknown1 *pxStack_198;
  xunknown1 *pxStack_190;
  xunknown8 xStack_188;
  xunknown1 *pxStack_160;
  int4 iStack_154;
  xunknown2 xStack_150;
  xunknown2 xStack_14e;
  xunknown1 *pxStack_148;
  int4 iStack_140;
  xunknown8 xStack_b0;
  xunknown8 xStack_a0;
  xunknown8 xStack_90;
  xunknown8 xStack_80;
  xunknown8 xStack_70;
  xunknown8 xStack_60;
  xunknown8 xStack_50;
  xunknown8 xStack_40;
  xunknown1 axStack_30 [8];
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  xStack_b0 = param_1;
  xStack_a0 = param_2;
  xStack_90 = param_3;
  xStack_80 = param_4;
  xStack_70 = param_5;
  xStack_60 = param_6;
  xStack_50 = param_7;
  xStack_40 = param_8;
  xStack_28 = param_12;
  xStack_20 = param_13;
  xStack_18 = param_14;
  xStack_10 = param_15;
  xStack_8 = param_16;
  if (cRam0000000117d28f18 != '\0') {
    iVar1 = func_0x00011ca3782c();
    if (iVar1 + 0xfeffffffU < 600) {
      pxVar3 = (xunknown4 *)((int8)(int4)(iVar1 + 0xfeffffffU) * 0x748 + 0x111f96018);
      goto code_r0x00011db38428;
    }
    iVar1 = func_0x00011ca37a9c();
    if (iVar1 < 3) {
      pxVar3 = (xunknown4 *)((int8)iVar1 * 0x748 + 0x111f94a40);
      goto code_r0x00011db38428;
    }
  }
  pxVar3 = pxRam000000010f9e7ed8;
code_r0x00011db38428:
  if (param_10 < 0x80000000) {
    xStack_150 = 0x208;
    pxStack_1a0 = (xunknown1 *)register0x00000008;
    pxStack_198 = (xunknown1 *)register0x00000008;
    pxStack_160 = param_9;
    pxStack_148 = param_9;
    if (param_10 != 0) {
      iStack_154 = (int4)param_10 + -1;
      xStack_14e = 0xffff;
      pxStack_190 = axStack_30;
      xStack_188 = 0xffffff80ffffffd8;
      iStack_140 = iStack_154;
      xVar2 = func_0x00011ca364fc(pxVar3,&pxStack_160,param_11,&pxStack_1a0);
      if ((int4)xVar2 < -1) {
        *pxVar3 = 0x8b;
      }
      *pxStack_160 = 0;
      return xVar2;
    }
    xStack_14e = 0xffff;
    iStack_154 = 0;
    iStack_140 = 0;
    pxStack_190 = axStack_30;
    xStack_188 = 0xffffff80ffffffd8;
    xVar2 = func_0x00011ca364fc(pxVar3,&pxStack_160,param_11,&pxStack_1a0);
    if ((int4)xVar2 < -1) {
      *pxVar3 = 0x8b;
    }
  }
  else {
    *pxVar3 = 0x8b;
    xVar2 = 0xffffffff;
  }
  return xVar2;
}
