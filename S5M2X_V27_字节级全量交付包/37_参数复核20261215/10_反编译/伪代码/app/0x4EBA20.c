
void F_4EBA20(char param_1,xunknown1 param_2,int8 param_3,xunknown4 param_4,xunknown1 *param_5)

{
  uint2 uVar1;
  int8 iVar2;
  uint2 *puVar3;
  xunknown1 xVar4;
  char cVar5;
  uint2 uVar6;
  int4 iVar7;
  xunknown4 xVar8;
  
  iVar7 = func_0x00011d27ad30(param_3);
  if (iVar7 == 0xc) {
    uVar6 = func_0x00011d211b20();
  }
  else {
    uVar6 = *(uint2 *)(iRam000000011cf21d88 + 2);
  }
  *(xunknown4 *)(param_5 + 8) = param_4;
  *(int4 *)(param_5 + 0x28) = iVar7;
  param_5[0x30] = *(xunknown1 *)(param_3 + 0x72);
  param_5[0x31] = *(xunknown1 *)(param_3 + 0x304);
  param_5[0x32] = *(xunknown1 *)(param_3 + 0x12a);
  *(int8 *)(param_5 + 0x10) = param_3 + 0xd8;
  *(int8 *)(param_5 + 0x18) = param_3 + 0xa8;
  *(int8 *)(param_5 + 0x20) = param_3 + 0x78;
  *(xunknown4 *)(param_5 + 4) = *(xunknown4 *)(param_3 + 0x7c);
  *(xunknown4 *)(param_5 + 0x2c) = *(xunknown4 *)(param_3 + 0x108);
  *(int8 *)(param_5 + 0x68) = param_3 + 0x260;
  *(int8 *)(param_5 + 0x70) = param_3 + 0x270;
  *(int8 *)(param_5 + 0x78) = param_3 + 0x280;
  *(int8 *)(param_5 + 0x80) = param_3 + 0x2b0;
  *(int8 *)(param_5 + 0x88) = param_3 + 0x2c0;
  *(int8 *)(param_5 + 0x90) = param_3 + 0x2d0;
  *(int8 *)(param_5 + 0x98) = param_3 + 0x2e0;
  xVar4 = func_0x00011d27ca20();
  param_5[0x5e] = xVar4;
  iVar2 = iRam000000011cf21d88;
  param_5[0x5f] = (*(uint4 *)(iRam000000011cf21d88 + 0x128) & 0xffff00) != 0;
  param_5[0x60] = 0;
  func_0x00011d3763a0(param_5 + 0xa0);
  *(uint4 *)(param_5 + 0x40) = (uint4)*(uint1 *)(iVar2 + 0xc0);
  xVar8 = func_0x00011d2c1190(uVar6);
  *(xunknown4 *)(param_5 + 0x44) = xVar8;
  xVar4 = func_0x00011d279fe0(param_3);
  *param_5 = xVar4;
  xVar8 = func_0x00011cf186a0();
  *(xunknown4 *)(param_5 + 0x58) = xVar8;
  *(xunknown4 *)(param_5 + 0x34) = *(xunknown4 *)(param_3 + 0x118);
  *(xunknown2 *)(param_5 + 0x5c) = *(xunknown2 *)(param_3 + 0x13e);
  cVar5 = func_0x00011d371820();
  if (((cVar5 == '\0') || (cVar5 = func_0x00011d3765e0(), cVar5 == '\0')) ||
     (cVar5 = func_0x00011d388960(), cVar5 == '\0')) {
    xVar4 = 0;
  }
  else {
    xVar4 = *(xunknown1 *)(param_3 + 0x140);
  }
  param_5[0x61] = xVar4;
  cVar5 = func_0x00011d371820();
  xVar4 = 0;
  if (cVar5 != '\0') {
    xVar4 = *(xunknown1 *)(param_3 + 0x141);
  }
  param_5[0x62] = xVar4;
  xVar4 = func_0x00011d27a260();
  param_5[0x38] = xVar4;
  xVar4 = func_0x00011d388450();
  param_5[100] = xVar4;
  xVar4 = func_0x00011d27e3d0(2);
  param_5[0x65] = xVar4;
  *(xunknown4 *)(param_5 + 0x48) = *(xunknown4 *)(param_3 + 0x11c);
  *(xunknown2 *)(param_5 + 0x4c) = *(xunknown2 *)(param_3 + 0x120);
  *(xunknown2 *)(param_5 + 0x4e) = *(xunknown2 *)(param_3 + 0x122);
  *(xunknown2 *)(param_5 + 0x50) = *(xunknown2 *)(param_3 + 0x136);
  *(xunknown2 *)(param_5 + 0x52) = *(xunknown2 *)(param_3 + 0x138);
  *(xunknown2 *)(param_5 + 0x54) = *(xunknown2 *)(param_3 + 0x13a);
  *(xunknown2 *)(param_5 + 0x56) = *(xunknown2 *)(param_3 + 0x13c);
  param_5[0x39] = *(xunknown1 *)(param_3 + 0x132);
  cVar5 = func_0x00011d388830();
  puVar3 = puRam000000011cf21d90;
  if (cVar5 == '\0') {
    if (param_1 == '\0') {
      *puRam000000011cf21d90 = 0;
    }
    param_5[0x3a] = 0;
  }
  else {
    uVar1 = *puRam000000011cf21d90;
    if (uVar1 < 5) {
      param_5[0x3a] = 0;
      if (param_1 == '\0') {
        *puVar3 = uVar1 + 1;
      }
    }
    else {
      param_5[0x3a] = 1;
    }
  }
  param_5[0x3b] = *(xunknown1 *)(param_3 + 0x133);
  param_5[0x3c] = 0;
  param_5[0x3d] = *(int2 *)(param_3 + 0x10e) != *(int2 *)(param_3 + 0x110);
  xVar4 = func_0x00011d2c1320();
  param_5[99] = xVar4;
  uVar6 = uVar6 & 0xf00;
  if (uVar6 == 0x400) {
    xVar8 = 4;
    goto code_r0x00011cf21c60;
  }
  if (uVar6 < 0x401) {
    xVar8 = 2;
    if (((uVar6 == 0x200) || (xVar8 = 3, uVar6 == 0x300)) || (xVar8 = 1, uVar6 == 0x100)) goto code_r0x00011cf21c60;
  }
  else {
    xVar8 = 8;
    if (uVar6 == 0x800) goto code_r0x00011cf21c60;
    if (uVar6 < 0x801) {
      xVar8 = 7;
      if (uVar6 != 0x700) {
        xVar8 = 0;
      }
      goto code_r0x00011cf21c60;
    }
    xVar8 = 6;
    if ((uVar6 == 0x900) || (xVar8 = 5, uVar6 == 0xa00)) goto code_r0x00011cf21c60;
  }
  xVar8 = 0;
code_r0x00011cf21c60:
  param_5[0xb0] = param_2;
  iVar2 = iRam000000011cf21d88;
  uVar6 = *(uint2 *)(iRam000000011cf21d88 + 6);
  *(xunknown4 *)(param_5 + 0xac) = xVar8;
  *(uint4 *)(param_5 + 0xb4) = (uint4)uVar6;
  param_5[0xb8] = *(int4 *)(iVar2 + 0x100) != 0;
  *(uint4 *)(param_5 + 0xbc) = (uint4)*(uint2 *)(iVar2 + 2);
  param_5[0xc0] = *(xunknown1 *)(iVar2 + 0x128);
  cVar5 = func_0x00011d27cb60();
  if (cVar5 == '\0') {
    param_5[0xc4] = 0;
    *(xunknown4 *)(param_5 + 200) = 0;
    return;
  }
  param_5[0xc4] = *(xunknown1 *)(iVar2 + 0xe4);
  xVar8 = func_0x00011d27cb20(*(xunknown4 *)(iVar2 + 0xe8));
  *(xunknown4 *)(param_5 + 200) = xVar8;
  return;
}
