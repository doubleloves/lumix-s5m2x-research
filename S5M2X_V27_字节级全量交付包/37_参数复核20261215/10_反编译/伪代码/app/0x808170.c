
int4 F_808170(char param_1,xunknown8 param_2,xunknown4 param_3,int4 param_4,xunknown4 *param_5)

{
  float4 fVar1;
  xunknown2 xVar2;
  int4 iVar3;
  uint1 *puVar4;
  uint1 *puVar5;
  int8 iVar6;
  uint8 uVar7;
  int4 iVar8;
  uint8 uVar9;
  int4 iVar10;
  uint8 uVar11;
  int4 iVar12;
  float4 fVar13;
  float4 fVar14;
  float4 fVar15;
  float4 fVar16;
  float4 fVar17;
  xunknown4 xStack_38;
  float4 fStack_34;
  float4 fStack_30;
  float4 fStack_2c;
  xunknown8 xStack_28;
  xunknown4 xStack_20;
  float4 fStack_1c;
  float4 fStack_18;
  float4 fStack_14;
  float4 fStack_10;
  float4 fStack_c;
  float4 fStack_8;
  xunknown4 xStack_4;
  
  if (0x28 < (uint1)(param_1 - 1U)) {
    func_0x00011d3c1460(0,param_1,xRam000000011d23e530,0x455);
    return 1;
  }
  if (param_4 == 0) {
    iVar3 = func_0x00011d23daf0(param_1);
    *param_5 = 0x2e;
    return iVar3;
  }
  xStack_38 = param_3;
  xStack_28 = param_2;
  iVar3 = F_806BD0(&xStack_28,&xStack_38,&xStack_20);
  if (iVar3 != 0) {
    return iVar3;
  }
  puVar4 = (uint1 *)func_0x00011d23c0a0(param_1,(xunknown1)xStack_20,0,xStack_4);
  if (puVar4 == (uint1 *)0x0) {
    return 1;
  }
  iVar3 = func_0x00011d23d570(xStack_20,&xStack_28,&xStack_38,puVar4);
  if (iVar3 == 0) {
    if (((((fStack_1c == 0.0) && (fStack_18 == 0.0)) && (fStack_14 == 0.0)) &&
        ((fStack_10 == 1.0 && (fStack_c == 1.0)))) && (fStack_8 == 1.0)) {
      puVar5 = puVar4;
    }
    else {
      puVar5 = (uint1 *)func_0x00011d23c0a0(*puVar4,0x21,puVar4[2],xStack_4);
      fVar1 = fRam000000011d23e538;
      if (puVar5 == (uint1 *)0x0) {
        if ((*(int2 *)puVar4 != 0x2100) && (*puVar4 < 0x2a)) {
          func_0x00011d23d780(puVar4);
        }
        return 1;
      }
      iVar3 = 0;
      uVar9 = 0;
      do {
        iVar8 = 0;
        fVar17 = (float4)iVar3 * 0.03125 - fStack_14;
        fVar13 = fStack_8 - fStack_14;
        uVar7 = uVar9;
        do {
          iVar12 = 0;
          fVar16 = (float4)iVar8 * 0.03125 - fStack_18;
          fVar14 = fStack_c - fStack_18;
          uVar11 = uVar7;
          do {
            fStack_34 = ((float4)iVar12 * 0.03125 - fStack_1c) / (fStack_10 - fStack_1c);
            fStack_30 = fVar16 / fVar14;
            fStack_2c = fVar17 / fVar13;
            func_0x00011d23c400(&fStack_34,&fStack_30,&fStack_2c,puVar4);
            xVar2 = 0;
            fVar15 = fStack_34 * fVar1;
            if ((0.0 < fVar15) && (xVar2 = (xunknown2)(int4)fVar15, fVar1 <= fVar15)) {
              xVar2 = 0xffff;
            }
            *(xunknown2 *)(puVar5 + uVar11 * 2 + 0x14) = xVar2;
            xVar2 = 0;
            fVar15 = fStack_30 * fVar1;
            if ((0.0 < fVar15) && (xVar2 = (xunknown2)(int4)fVar15, fVar1 <= fVar15)) {
              xVar2 = 0xffff;
            }
            iVar10 = (int4)uVar11;
            *(xunknown2 *)(puVar5 + (uint8)(iVar10 + 1) * 2 + 0x14) = xVar2;
            xVar2 = 0;
            fVar15 = fStack_2c * fVar1;
            if ((0.0 < fVar15) && (xVar2 = (xunknown2)(int4)fVar15, fVar1 <= fVar15)) {
              xVar2 = 0xffff;
            }
            *(xunknown2 *)(puVar5 + (uint8)(iVar10 + 2) * 2 + 0x14) = xVar2;
            uVar11 = (uint8)(iVar10 + 3);
            iVar12 = iVar12 + 1;
          } while (iVar12 != 0x21);
          uVar7 = (uint8)((int4)uVar7 + 99);
          iVar8 = iVar8 + 1;
        } while (iVar8 != 0x21);
        iVar8 = (int4)uVar9;
        uVar9 = (uint8)(iVar8 + 0xcc3);
        iVar3 = iVar3 + 1;
      } while (iVar8 != 0x19860);
      if ((*(int2 *)puVar4 != 0x2100) && (*puVar4 < 0x2a)) {
        func_0x00011d23d780(puVar4);
      }
    }
    iVar6 = func_0x00011d23dac0(puVar5);
    if (iVar6 == 0) {
      return 1;
    }
    iVar3 = func_0x00011d23d7a0();
    if ((iVar3 == 0) && (param_5 != (xunknown4 *)0x0)) {
      *param_5 = xStack_4;
    }
  }
  else {
    if (*(int2 *)puVar4 == 0x2100) {
      return iVar3;
    }
    if (0x29 < *puVar4) {
      return iVar3;
    }
    func_0x00011d23d780(puVar4);
  }
  return iVar3;
}
