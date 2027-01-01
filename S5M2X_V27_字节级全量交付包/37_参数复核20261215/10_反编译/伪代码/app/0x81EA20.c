
void F_81EA20(int8 param_1,uint4 param_2,uint4 param_3,int4 param_4,int8 param_5)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint1 uVar5;
  uint2 uVar6;
  uint4 uVar7;
  uint8 uVar8;
  uint8 uVar9;
  int8 iVar10;
  uint8 uVar11;
  xunknown8 xVar12;
  uint4 uVar13;
  uint8 uVar14;
  uint8 uVar15;
  uint8 extraout_x18;
  uint8 extraout_x18_00;
  uint8 extraout_x18_01;
  uint4 uVar16;
  uint8 uVar17;
  uint8 uVar18;
  uint8 uVar19;
  uint8 uVar20;
  uint8 uVar21;
  uint8 uStack_50;
  uint8 uStack_48;
  uint2 uStack_22;
  uint4 uStack_20;
  uint4 uStack_1c;
  uint2 *puStack_18;
  uint2 *puStack_10;
  
  param_2 = param_2 & 0xffff;
  uVar1 = param_3 & 0xff;
  iVar10 = (int8)*(int2 *)(param_1 + 0x1fa);
  uVar7 = *(uint4 *)(param_1 + 0xa74);
  if ((uVar7 & 0xfffffff7) == 0) {
    if (param_4 == 0) {
      func_0x00011d2629b0(xRam000000011d255658,7,iVar10,&uStack_20);
    }
    else {
      func_0x00011d2629b0(xRam000000011d255660,7,iVar10,&uStack_20);
    }
    uVar9 = (uint8)uStack_1c;
    uVar16 = (uint4)(*puStack_10 * uVar9 + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f) & 0xffff;
    uVar15 = puStack_10[1] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f & 0xffff;
    uVar21 = puStack_10[2] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >> 0x1f & 0xffff;
    uVar20 = puStack_10[3] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >> 0x1f & 0xffff;
    uVar17 = puStack_10[4] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f & 0xffff;
    uVar18 = puStack_10[5] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >> 0x1f & 0xffff;
    uVar19 = puStack_10[6] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[6] + 0x40000000 >> 0x1f & 0xffff;
    uVar14 = puStack_10[7] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[7] + 0x40000000 >> 0x1f & 0xffff;
    uStack_50 = puStack_10[8] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[8] + 0x40000000 >> 0x1f & 0xffff;
    uVar13 = (uint4)(puStack_10[9] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[9] + 0x40000000 >> 0x1f) & 0xffff;
    uStack_48 = puStack_10[10] * uVar9 + (uint8)uStack_20 * (uint8)puStack_18[10] + 0x40000000 >> 0x1f & 0xffff;
    uVar7 = *(uint4 *)(param_1 + 0xa74);
  }
  else if (*(char *)(param_1 + 9) == '\0') {
    if (*(char *)(param_1 + 10) == '\0') {
      func_0x00011d2629b0(xRam000000011d255650,5,iVar10,&uStack_20);
      uVar9 = (uint8)uStack_20;
      uVar16 = (uint4)((uint8)*puStack_10 * (uint8)uStack_1c + uVar9 * *puStack_18 + 0x40000000 >> 0x1f) & 0xffff;
      uVar15 = (uint8)puStack_10[1] * (uint8)uStack_1c + uVar9 * puStack_18[1] + 0x40000000 >> 0x1f & 0xffff;
      uVar21 = (uint8)puStack_10[2] * (uint8)uStack_1c + uVar9 * puStack_18[2] + 0x40000000 >> 0x1f & 0xffff;
      uVar20 = (uint8)puStack_10[3] * (uint8)uStack_1c + uVar9 * puStack_18[3] + 0x40000000 >> 0x1f & 0xffff;
      uVar17 = (uint8)puStack_10[4] * (uint8)uStack_1c + uVar9 * puStack_18[4] + 0x40000000 >> 0x1f & 0xffff;
      uVar18 = (uint8)puStack_10[5] * (uint8)uStack_1c + uVar9 * puStack_18[5] + 0x40000000 >> 0x1f & 0xffff;
      uVar19 = (uint8)puStack_10[6] * (uint8)uStack_1c + uVar9 * puStack_18[6] + 0x40000000 >> 0x1f & 0xffff;
      uVar14 = (uint8)puStack_10[7] * (uint8)uStack_1c + uVar9 * puStack_18[7] + 0x40000000 >> 0x1f & 0xffff;
      uStack_50 = (uint8)puStack_10[8] * (uint8)uStack_1c + uVar9 * puStack_18[8] + 0x40000000 >> 0x1f & 0xffff;
      uVar13 = (uint4)((uint8)puStack_10[9] * (uint8)uStack_1c + uVar9 * puStack_18[9] + 0x40000000 >> 0x1f) & 0xffff;
      uStack_48 = puStack_18[10] * uVar9 + (uint8)uStack_1c * (uint8)puStack_10[10] + 0x40000000 >> 0x1f & 0xffff;
      uVar7 = *(uint4 *)(param_1 + 0xa74);
    }
    else {
      uVar16 = (uint4)*(uint2 *)(iRam000000011d255648 + 0x138a4);
      uVar15 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138a6);
      uVar21 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138a8);
      uVar20 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138aa);
      uVar17 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138ac);
      uVar18 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138ae);
      uVar19 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138b0);
      uVar14 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138b2);
      uStack_50 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138b4);
      uVar13 = (uint4)*(uint2 *)(iRam000000011d255648 + 0x138b6);
      uStack_48 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138b8);
    }
  }
  else {
    uVar16 = (uint4)*(uint2 *)(iRam000000011d255648 + 0x1388e);
    uVar15 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x13890);
    uVar21 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x13892);
    uVar20 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x13894);
    uVar17 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x13896);
    uVar18 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x13898);
    uVar19 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x1389a);
    uVar14 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x1389c);
    uStack_50 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x1389e);
    uVar13 = (uint4)*(uint2 *)(iRam000000011d255648 + 0x138a0);
    uStack_48 = (uint8)*(uint2 *)(iRam000000011d255648 + 0x138a2);
  }
  if (uVar7 == 3) {
    uVar9 = 0x10000;
    uVar7 = 0x80;
    goto code_r0x00011d254bb0;
  }
  uVar5 = *(uint1 *)(param_1 + 0x2c);
  if (uVar5 == 7) {
    uVar11 = (uint8)(*(uint2 *)(iRam000000011d255648 + 0x17ba0) >> 8);
    uVar8 = (uint8)(*(uint2 *)(iRam000000011d255648 + 0x17ba0) & 0xff);
code_r0x00011d254d94:
    if ((int4)uVar8 == 0x80) {
code_r0x00011d25504c:
      uVar9 = uVar11 << 9;
    }
    else {
      uVar9 = 0xffffffff;
      if ((int4)uVar8 != 0) {
        uVar9 = 0;
        if (uVar8 != 0) {
          uVar9 = (uVar11 * 0x10000 + (uVar8 >> 1)) / uVar8;
        }
      }
    }
  }
  else {
    if (7 < uVar5) {
      if (uVar5 == 0xe) {
        uVar11 = (uint8)(*(uint2 *)(iRam000000011d255648 + 0x17ba2) >> 8);
        uVar8 = (uint8)(*(uint2 *)(iRam000000011d255648 + 0x17ba2) & 0xff);
      }
      else {
        if (uVar5 != 0x11) goto code_r0x00011d255054;
        uVar11 = (uint8)(*(uint2 *)(iRam000000011d255648 + 0x17ba4) >> 8);
        uVar8 = (uint8)(*(uint2 *)(iRam000000011d255648 + 0x17ba4) & 0xff);
      }
      goto code_r0x00011d254d94;
    }
    uVar11 = 0;
    if (uVar5 == 1) goto code_r0x00011d25504c;
code_r0x00011d255054:
    uVar5 = *(uint1 *)(param_1 + 0xd);
    if (*(char *)(param_1 + 9) == '\0') {
      if (uVar5 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d2550ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011d255678 + (uint8)(uint4)uVar5 * 2) * 4 + 0x11d2550f0))();
        return;
      }
      xVar12 = 0x1180;
    }
    else {
      if (uVar5 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d2553a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011d255668 + (uint8)(uint4)uVar5 * 2) * 4 + 0x11d2553a8))();
        return;
      }
      xVar12 = 0x1166;
    }
    func_0x00011d3c1460(0,uVar5,xRam000000011d255670,xVar12);
    uVar9 = 0x10000;
  }
  if (*(char *)(param_1 + 0xb) == '\x12') {
    uVar6 = *(uint2 *)(iRam000000011d255648 + 0x17ba6);
    uVar7 = uVar6 & 0xff;
    uVar11 = (uint8)(uVar6 >> 8) << 9;
    if ((uVar7 != 0x80) && (uVar11 = 0xffffffff, (uVar6 & 0xff) != 0)) {
      uVar11 = 0;
      if ((uint8)uVar7 != 0) {
        uVar11 = ((uint8)(uVar6 >> 8) * 0x10000 + (uint8)(uVar7 >> 1)) / (uint8)uVar7;
      }
    }
    uVar9 = uVar9 * uVar11 + 0x8000 >> 0x10 & 0xffffffff;
  }
  uVar21 = uVar21 * uVar9 + 0x8000 >> 0x10 & 0xffff;
  uVar20 = uVar20 * uVar9 + 0x8000 >> 0x10 & 0xffff;
  uVar17 = uVar17 * uVar9 + 0x8000 >> 0x10 & 0xffff;
  uVar18 = uVar18 * uVar9 + 0x8000 >> 0x10 & 0xffff;
  uVar19 = uVar19 * uVar9 + 0x8000 >> 0x10 & 0xffff;
  uVar7 = (uint4)(uVar9 * 0x80 + 0x8000 >> 0x10);
code_r0x00011d254bb0:
  uVar4 = uVar7 & 0xffff;
  if (uVar7 <= uVar16) {
    uVar4 = uVar16;
  }
  uStack_22 = 0;
  func_0x00011d254420(0,uVar14,uVar21,uVar20,uVar15 * uVar9 + 0x8000 >> 0x10 & 0xffff,uVar4,param_2,uVar1,&uStack_22,
                      param_5);
  func_0x00011d254420(uVar14,uStack_50,uVar20,uVar17,extraout_x18 & 0xffffffff,uVar4,param_2,uVar1,&uStack_22,param_5)
  ;
  uVar9 = (uint8)uStack_22;
  uVar7 = (uint4)extraout_x18_00;
  uVar16 = (uint4)uVar17;
  if (((uint4)uStack_22 << (uint8)(param_3 & 0x1f) & 0xffff) < uVar13) {
    uVar2 = (int4)uVar13 >> (param_3 & 0x1f) & 0xffff;
    if (param_2 <= uVar2) {
      uVar2 = param_2;
    }
    if ((uVar7 < uVar16) && (uVar7 = uVar16, uVar4 <= uVar16)) {
      uVar7 = uVar4;
    }
    if (uStack_22 < uVar2 || uStack_22 == uVar2) {
      do {
        *(char *)(param_5 + uVar9) = (char)uVar7;
        uVar16 = (int4)uVar9 + 1;
        uVar3 = uVar16 & 0xffff;
        uVar9 = (uint8)uVar3;
      } while (uVar3 <= uVar2);
      uStack_22 = (uint2)uVar16;
    }
  }
  func_0x00011d254420(uVar13,uStack_48,uVar17,uVar18,extraout_x18_00 & 0xffffffff,uVar4,param_2,uVar1,&uStack_22,
                      param_5);
  func_0x00011d254420(uStack_48,0x3ff,uVar18,uVar19,extraout_x18_01 & 0xffffffff,uVar4,param_2,uVar1,&uStack_22,
                      param_5);
  return;
}
