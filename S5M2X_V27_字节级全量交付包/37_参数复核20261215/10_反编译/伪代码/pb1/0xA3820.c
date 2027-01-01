
int8 F_A3820(uint1 *param_1,uint2 *param_2,float4 *param_3,float4 *param_4)

{
  bool bVar1;
  uint1 *puVar2;
  int4 iVar3;
  uint1 uVar4;
  uint2 uVar5;
  xunknown8 *pxVar6;
  int8 iVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  int4 iVar12;
  int4 iVar13;
  int4 iVar14;
  int4 iVar15;
  xunknown8 xVar16;
  int4 iVar17;
  uint2 *puVar18;
  xunknown4 xVar19;
  int4 iVar20;
  int4 iVar21;
  float4 fVar22;
  int4 iStack_50;
  int4 iStack_4c;
  int4 iStack_48;
  int8 iStack_28;
  uint1 auStack_1b [11];
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  auStack_1b[2] = 0;
  auStack_1b[3] = 0;
  auStack_1b[4] = 0;
  auStack_1b[5] = 0;
  auStack_1b[6] = 0;
  auStack_1b[7] = 0;
  auStack_1b[8] = 0;
  auStack_1b[9] = 0;
  auStack_1b[10] = 0;
  xStack_10 = 0;
  xStack_8 = 0;
  iStack_28 = 0;
  auStack_1b[0] = 0x28;
  auStack_1b[1] = 0x28;
  if (*piRam000000011ee5a128 == 0) {
    return 0;
  }
  puVar2 = auStack_1b;
  if (param_1 != (uint1 *)0x0) {
    puVar2 = param_1;
  }
  xVar19 = *pxRam000000011ee5a130;
  func_0x00011edb607c(xVar19);
  uVar5 = *param_2;
  if (uVar5 == 0) {
    iVar12 = 0;
    iVar15 = 0;
  }
  else {
    iVar15 = 0;
    do {
      iVar20 = iVar15;
      iVar15 = iVar20 + 1;
    } while (param_2[iVar15] != 0);
    iVar12 = 0;
    bVar1 = 5 < (uint2)(uVar5 - 0xe);
    if ((!bVar1 && iVar15 != 1) && (bVar1 || 0 < iVar15)) {
      iVar12 = uVar5 - 0x14;
      param_2 = param_2 + 1;
      iVar15 = iVar20;
    }
  }
  uVar4 = *puVar2;
  iStack_28 = func_0x00011ee9e840(0x3f800000,0,0,3,0,0,0xfff);
  if (iStack_28 == 0) goto code_r0x00011ee5990c;
  func_0x00011d5c4510(*pxRam000000011ee5a138,0xfff);
  func_0x00011d5c4510(*pxRam000000011ee5a140,0xfff);
  pxVar6 = pxRam000000011ee5a148;
  uVar8 = func_0x00011edcd1d0(*pxRam000000011ee5a148,1,
                              (int8)(int4)((uint4)*puVar2 + (int4)((uint4)uVar4 * iVar12) / 0x12));
  uVar9 = func_0x00011edcd1d0(*pxVar6,2,puVar2[1]);
  uVar10 = func_0x00011edcd1d0(*pxVar6,0x2f,(int8)(char)puVar2[6]);
  if (puVar2[7] == 0) {
    uVar11 = func_0x00011edcd1d0(*pxVar6,0x2a,0x200e);
  }
  else {
    uVar11 = func_0x00011edcd1d0(*pxVar6,0x2a,0x200f);
  }
  uVar11 = uVar8 | uVar9 | uVar10 | uVar11;
  if (uVar11 == 1) {
    func_0x00011d3c1440(1,xRam000000011ee5a150,0x3bb);
    uVar8 = 1;
  }
  else {
    func_0x00011d3c1440((int4)uVar11 < 1,xRam000000011ee5a150,0x3bb);
    uVar8 = ~uVar11 >> 0x1f;
  }
  xVar16 = xRam000000011ee5a150;
  func_0x00011d3c1440(uVar8,xRam000000011ee5a150,0x3be);
  pxVar6 = pxRam000000011ee5a148;
  func_0x00011edcd1d0(*pxRam000000011ee5a148,0x14,0);
  func_0x00011d5d0fe0(0x1100,0x1400);
  func_0x00011d5c1380();
  iVar7 = iRam000000011ee5a158;
  if (iVar15 - 1U < 0x32) {
    iVar12 = func_0x00011edcef90(*pxVar6,param_2,iVar15,&xStack_10,0,iRam000000011ee5a158);
    puVar18 = puRam000000011ee5a120;
    if (iVar12 != 1) {
      func_0x00011d3c1440(iVar12 != -7,xVar16,0x3db);
      puVar18 = param_2;
code_r0x00011ee59e70:
      func_0x00011d3c1440(iVar12 < 1,xRam000000011ee5a150,0x3e0);
      if (-1 < iVar12) goto code_r0x00011ee59e88;
code_r0x00011ee59f60:
      if (iStack_28 != 0) {
        func_0x00011d5c4640();
      }
      xVar19 = *pxRam000000011ee5a130;
      iStack_28 = 0;
      goto code_r0x00011ee5990c;
    }
    func_0x00011ee56f00(*pxVar6,param_2,puRam000000011ee5a120,iVar15);
    iVar12 = func_0x00011edcef90(*pxVar6,puVar18,iVar15,&xStack_10,0,iVar7);
    func_0x00011d3c1440(iVar12 != -7,xVar16,0x3db);
    if (iVar12 != 1) goto code_r0x00011ee59e70;
    func_0x00011d3c1440(1,xVar16,0x3e0);
code_r0x00011ee59e88:
    iVar20 = xStack_10._4_4_;
    iVar21 = xStack_8._4_4_;
    iStack_48 = xStack_10._4_4_;
    iVar12 = *(int4 *)(iRam000000011ee5a158 + 0x1b64);
    iVar15 = func_0x00011edd1e40(*pxRam000000011ee5a148,puVar18,iVar15,&iStack_28);
    xVar16 = xRam000000011ee5a150;
    func_0x00011d3c1440(iVar15 != -7,xRam000000011ee5a150,0x406);
    if (iVar15 == 1) {
      func_0x00011d3c1440(1,xVar16,0x40b);
      func_0x00011d3c1440(1,xVar16,0x40e);
    }
    else {
      func_0x00011d3c1440(iVar15 < 1,xVar16,0x40b);
      if (iVar15 < 1) {
        func_0x00011d3c1440(iVar15 == 0,xVar16,0x40e);
        if (iVar15 != 0) goto code_r0x00011ee59f60;
      }
      else {
        func_0x00011d3c1440(1,xVar16,0x40e);
      }
    }
    iStack_4c = xStack_10._4_4_;
    iVar17 = 0;
    if (iVar21 != 0) {
      iVar17 = (((iVar20 + iVar12) - iVar21) * 1000) / iVar21;
    }
    if (iVar17 < 0) {
      iVar17 = 0;
    }
    iVar12 = 0;
    if (iVar21 != 0) {
      iVar12 = (iVar20 * -1000) / iVar21;
    }
    if (iVar12 < 0) {
      iVar12 = 0;
    }
    iVar15 = iVar17 + iVar12;
  }
  else {
    if (iVar15 < 1) {
      iVar15 = 0;
      iVar12 = 0;
      iVar17 = 0;
      iStack_4c = 0x7fffffff;
      iStack_48 = 0;
    }
    else {
      iVar21 = 0;
      iVar20 = 0;
      iStack_50 = 0;
      iStack_4c = 0x7fffffff;
      iStack_48 = 0;
      do {
        iVar14 = iVar15;
        if (0x32 < iVar15) {
          iVar14 = func_0x00011ee57090(0x32,param_2,puVar2[7]);
        }
        iVar7 = iRam000000011ee5a158;
        pxVar6 = pxRam000000011ee5a148;
        iVar12 = func_0x00011edcef90(*pxRam000000011ee5a148,param_2,iVar14,&xStack_10,0,iRam000000011ee5a158);
        if (iVar12 == 1) {
          func_0x00011ee56f00(*pxVar6,param_2,puRam000000011ee5a120,iVar14);
          iVar12 = func_0x00011edcef90(*pxVar6,puRam000000011ee5a120,iVar14,&xStack_10,0,iVar7);
          xVar16 = xRam000000011ee5a150;
          func_0x00011d3c1440(iVar12 != -7,xRam000000011ee5a150,0x431);
          if (iVar12 != 1) {
            puVar18 = puRam000000011ee5a120;
            goto code_r0x00011ee59b90;
          }
          func_0x00011d3c1440(1,xVar16,0x436);
          puVar18 = puRam000000011ee5a120;
        }
        else {
          func_0x00011d3c1440(iVar12 != -7,xRam000000011ee5a150,0x431);
          puVar18 = param_2;
code_r0x00011ee59b90:
          func_0x00011d3c1440(iVar12 < 1,xRam000000011ee5a150,0x436);
          if (iVar12 < 0) goto code_r0x00011ee59f60;
        }
        pxVar6 = pxRam000000011ee5a140;
        iVar3 = xStack_10._4_4_;
        iVar12 = 0;
        if (xStack_8._4_4_ != 0) {
          iVar12 = (xStack_10._4_4_ * -1000) / xStack_8._4_4_;
        }
        if (iVar20 < iVar12) {
          iVar20 = iVar12;
        }
        iVar17 = 0;
        if (xStack_8._4_4_ != 0) {
          iVar17 = (((xStack_10._4_4_ + *(int4 *)(iRam000000011ee5a158 + 0x1b64)) - xStack_8._4_4_) * 1000) /
                   xStack_8._4_4_;
        }
        if (iVar21 < iVar17) {
          iVar21 = iVar17;
        }
        if (iStack_50 == 0) {
          iVar13 = func_0x00011edd1e40(*pxRam000000011ee5a148,puVar18,iVar14,pxRam000000011ee5a138);
          iStack_48 = iVar3;
code_r0x00011ee59aac:
          if (puVar2[7] == 0) goto code_r0x00011ee59cb0;
code_r0x00011ee59ab4:
          xVar16 = xRam000000011ee5a150;
          func_0x00011d3c1440(iVar13 != -7,xRam000000011ee5a150,0x46a);
          if (iVar13 == 1) goto code_r0x00011ee59ce0;
code_r0x00011ee59ad4:
          func_0x00011d3c1440(iVar13 < 1,xVar16,0x46f);
          if (iVar13 < 1) {
            func_0x00011d3c1440(iVar13 == 0,xVar16,0x472);
            if (iVar13 != 0) goto code_r0x00011ee59f60;
          }
          else {
            func_0x00011d3c1440(1,xVar16,0x472);
          }
        }
        else {
          fVar22 = (float4)xStack_10._4_4_ - (float4)iStack_48;
          func_0x00011d5c4510(*pxRam000000011ee5a140,0xfff);
          iVar13 = func_0x00011edd1e40(*pxRam000000011ee5a148,puVar18,iVar14,pxVar6);
          if (puVar2[7] == 0) {
            func_0x00011d5c1860(0,fVar22);
            func_0x00011ee9ea70(*pxRam000000011ee5a138,*pxVar6);
            func_0x00011d5c1860(0,-fVar22);
            goto code_r0x00011ee59aac;
          }
          func_0x00011d5c1380();
          func_0x00011d5c1860((float4)(int4)xStack_8,0);
          func_0x00011d5c1860(0,-fVar22);
          func_0x00011ee9ea70(*pxVar6,*pxRam000000011ee5a138);
          xVar16 = *pxRam000000011ee5a138;
          *pxRam000000011ee5a138 = *pxVar6;
          *pxVar6 = xVar16;
          func_0x00011d5c1860(0,fVar22);
          iStack_48 = xStack_10._4_4_;
          if (puVar2[7] != 0) goto code_r0x00011ee59ab4;
code_r0x00011ee59cb0:
          func_0x00011d5c1860((float4)(int4)xStack_8,0);
          xVar16 = xRam000000011ee5a150;
          func_0x00011d3c1440(iVar13 != -7,xRam000000011ee5a150,0x46a);
          if (iVar13 != 1) goto code_r0x00011ee59ad4;
code_r0x00011ee59ce0:
          func_0x00011d3c1440(1,xVar16,0x46f);
          func_0x00011d3c1440(1,xVar16,0x472);
        }
        param_2 = param_2 + iVar14;
        iVar15 = iVar15 - iVar14;
        iStack_50 = iStack_50 + (int4)xStack_8;
        if (xStack_10._4_4_ < iStack_4c) {
          iStack_4c = xStack_10._4_4_;
        }
      } while (0 < iVar15);
      if (iVar17 < iVar21) {
        iVar17 = iVar21;
      }
      if (iVar12 < iVar20) {
        iVar12 = iVar20;
      }
      iVar15 = iVar12 + iVar17;
    }
    func_0x00011ee9e9b0(iStack_28,*pxRam000000011ee5a138);
  }
  fVar22 = 1.0;
  if (0 < iVar15) {
    fVar22 = 1000.0 / (float4)(iVar12 + 1000 + iVar17);
  }
  if (param_3 != (float4 *)0x0) {
    *param_3 = ((float4)puVar2[1] * 0.0) / fVar22 + (float4)(iStack_48 - iStack_4c);
  }
  if (param_4 != (float4 *)0x0) {
    *param_4 = fVar22;
  }
  xVar19 = *pxRam000000011ee5a130;
code_r0x00011ee5990c:
  func_0x00011edb629c(xVar19);
  return iStack_28;
}
