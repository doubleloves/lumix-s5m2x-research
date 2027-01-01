
void F_268F0(xunknown8 param_1,xunknown8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,
            xunknown8 param_6,xunknown8 param_7,xunknown8 param_8,xunknown8 param_9,xunknown8 param_10,
            xunknown8 param_11,xunknown8 param_12,xunknown8 param_13,xunknown8 param_14,xunknown8 param_15,
            xunknown8 param_16)

{
  int4 iVar1;
  int8 iVar2;
  xunknown1 *pxStack_1a0;
  xunknown1 *pxStack_198;
  xunknown8 *pxStack_190;
  xunknown8 xStack_188;
  xunknown8 xStack_160;
  xunknown4 xStack_158;
  xunknown2 xStack_14e;
  xunknown8 xStack_148;
  xunknown4 xStack_140;
  xunknown8 xStack_128;
  xunknown8 xStack_108;
  xunknown8 xStack_e8;
  xunknown8 xStack_b0;
  xunknown8 xStack_a0;
  xunknown8 xStack_90;
  xunknown8 xStack_80;
  xunknown8 xStack_70;
  xunknown8 xStack_60;
  xunknown8 xStack_50;
  xunknown8 xStack_40;
  xunknown8 xStack_30;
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
  xStack_30 = param_11;
  xStack_28 = param_12;
  xStack_20 = param_13;
  xStack_18 = param_14;
  xStack_10 = param_15;
  xStack_8 = param_16;
  if (cRam0000000117d28f18 != '\0') {
    iVar1 = func_0x00010f959a40();
    if (iVar1 + 0xfeffffffU < 600) {
      iVar2 = (int8)(int4)(iVar1 + 0xfeffffffU) * 0x748 + 0x111f96018;
      goto code_r0x00010f94c940;
    }
    iVar1 = func_0x00010f94cb18();
    if (iVar1 < 3) {
      iVar2 = (int8)iVar1 * 0x748 + 0x111f94a40;
      goto code_r0x00010f94c940;
    }
  }
  iVar2 = iRam000000010f9e7ed8;
code_r0x00010f94c940:
  xStack_160 = param_9;
  xStack_148 = param_9;
  xStack_158 = func_0x00010f993680(param_9);
  xStack_108 = 0;
  xStack_e8 = 0;
  xStack_128 = 0x10f991fe8;
  xStack_14e = 0xffff;
  pxStack_190 = &xStack_30;
  xStack_188 = 0xffffff80ffffffd0;
  pxStack_1a0 = (xunknown1 *)register0x00000008;
  pxStack_198 = (xunknown1 *)register0x00000008;
  xStack_140 = xStack_158;
  func_0x00010f9a7d78(iVar2,&xStack_160,param_10,&pxStack_1a0);
  return;
}
