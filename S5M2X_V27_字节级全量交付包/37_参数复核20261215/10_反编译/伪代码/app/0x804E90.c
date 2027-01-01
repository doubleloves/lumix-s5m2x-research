
/* WARNING: Possible PIC construction at 0x00011d23b048: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d23b04c) */

xunknown1  [16] F_804E90(int8 param_1,uint1 *param_2,xunknown8 param_3,uint4 *param_4)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown1 axVar3 [16];
  uint1 uVar4;
  char cVar5;
  int4 iVar6;
  int4 iVar7;
  uint4 *puVar8;
  xunknown1 axVar9 [16];
  xunknown1 axVar10 [16];
  
  iVar7 = *(int4 *)(param_1 + 8);
  uVar1 = *(uint4 *)(param_2 + -0x6470);
  uVar2 = *(uint4 *)(param_2 + 4);
  if (iVar7 == 0) {
    uVar4 = func_0x00011d239110(uVar1,uVar2,param_1);
    iVar7 = 0;
code_r0x00011d23aef4:
    puVar8 = param_4 + 4;
    if ((uVar4 & *param_2) == 0) goto code_r0x00011d23af00;
code_r0x00011d23afa8:
    if ((((uint2)param_2[8] == *(uint2 *)((int8)puVar8 + 2)) && (*(int2 *)(param_2 + 10) == (int2)puVar8[1])) &&
       (*(int2 *)(param_2 + 0xc) == *(int2 *)((int8)puVar8 + 6))) {
      uVar4 = func_0x00011d239100(param_1);
      param_2[0x21] = uVar4;
      if (uVar4 != 0) goto code_r0x00011d23afc4;
      goto code_r0x00011d23af08;
    }
    param_2[0x21] = 1;
code_r0x00011d23afc4:
    param_2[0x20] = (uint1)*puVar8 ^ 1;
    *(uint2 *)((int8)puVar8 + 2) = (uint2)param_2[8];
    *(xunknown2 *)(puVar8 + 1) = *(xunknown2 *)(param_2 + 10);
    *(xunknown2 *)((int8)puVar8 + 6) = *(xunknown2 *)(param_2 + 0xc);
    *(uint1 *)puVar8 = param_2[0x20];
    uVar4 = param_2[0x20];
  }
  else {
    if (iVar7 != 1) {
      if (iVar7 != 2) goto code_r0x00011d3c1440;
      uVar4 = func_0x00011d239110(uVar1,uVar2,param_1);
      goto code_r0x00011d23aef4;
    }
    uVar4 = func_0x00011d239110(uVar1,uVar2,param_1);
    puVar8 = param_4 + 6;
    if ((uVar4 & *param_2) != 0) goto code_r0x00011d23afa8;
code_r0x00011d23af00:
    param_2[0x21] = 0;
code_r0x00011d23af08:
    uVar4 = (uint1)*puVar8;
    param_2[0x20] = uVar4;
  }
  param_2[0x22] = uVar4;
  if (iVar7 == 2) {
    *(int2 *)(param_4 + 6) = (int2)*puVar8;
    *(xunknown2 *)((int8)param_4 + 0x1a) = *(xunknown2 *)((int8)puVar8 + 2);
    *(int2 *)(param_4 + 7) = (int2)puVar8[1];
    *(xunknown2 *)((int8)param_4 + 0x1e) = *(xunknown2 *)((int8)puVar8 + 6);
  }
  func_0x00011ca370a4(param_3,param_2 + 0x10,0x28);
  cVar5 = func_0x00011d239100(param_1);
  if (cVar5 != '\0') {
    iVar6 = func_0x00011dab2780(iVar7,param_2 + 0x38);
    if (iVar6 != 0) {
      func_0x00011d3c1440(0,uRam000000011d23b0d0,0x90f);
    }
    iVar7 = func_0x00011dab29b0(iVar7,param_2 + 0x44);
    if (iVar7 != 0) {
code_r0x00011d3c1440:
      axVar3._8_8_ = 0;
      axVar3._0_8_ = uRam000000011d23b0d0;
      return axVar3 << 0x40;
    }
  }
  axVar10._4_4_ = 0;
  axVar10._0_4_ = uVar1;
  if (*(uint4 *)(param_1 + 8) == 2) {
    *param_4 = uVar1;
    param_4[1] = uVar2;
    param_4[2] = uVar1;
    param_4[3] = uVar2;
    axVar10._8_4_ = uVar2;
    axVar10._12_4_ = 0;
    return axVar10;
  }
  param_4[(uint8)*(uint4 *)(param_1 + 8) * 2] = uVar1;
  axVar9._0_8_ = CONCAT44(0,*(uint4 *)(param_1 + 8));
  param_4[axVar9._0_8_ * 2 + 1] = uVar2;
  axVar9._8_4_ = uVar2;
  axVar9._12_4_ = 0;
  return axVar9;
}
