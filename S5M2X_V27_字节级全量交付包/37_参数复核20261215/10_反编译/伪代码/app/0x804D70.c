
/* WARNING: Possible PIC construction at 0x00011d23ae58: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d23ae5c) */

xunknown1  [16] F_804D70(int8 param_1,int8 param_2,xunknown8 param_3,uint4 *param_4)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown1 axVar3 [16];
  char cVar4;
  int4 iVar5;
  xunknown4 xVar6;
  xunknown1 axVar7 [16];
  xunknown1 axVar8 [16];
  
  iVar5 = *(int4 *)(param_1 + 8);
  if (iVar5 == 0) {
    xVar6 = 0;
  }
  else if (iVar5 == 1) {
    xVar6 = 1;
  }
  else {
    xVar6 = 2;
    if (iVar5 != 2) goto code_r0x00011d3c1440;
  }
  uVar1 = *(uint4 *)(param_2 + -0x6438);
  uVar2 = *(uint4 *)(param_2 + 4);
  func_0x00011ca370a4(param_3,param_2 + 8,0x28);
  cVar4 = func_0x00011d239100(param_1);
  if ((cVar4 == '\0') || (iVar5 = func_0x00011dab39f0(xVar6,param_2 + 0x30), iVar5 == 0)) {
    func_0x00011d239110(uVar1,uVar2,param_1,param_4);
    axVar8._4_4_ = 0;
    axVar8._0_4_ = uVar1;
    if (*(uint4 *)(param_1 + 8) == 2) {
      *param_4 = uVar1;
      param_4[1] = uVar2;
      param_4[2] = uVar1;
      param_4[3] = uVar2;
      axVar8._8_4_ = uVar2;
      axVar8._12_4_ = 0;
      return axVar8;
    }
    param_4[(uint8)*(uint4 *)(param_1 + 8) * 2] = uVar1;
    axVar7._0_8_ = CONCAT44(0,*(uint4 *)(param_1 + 8));
    param_4[axVar7._0_8_ * 2 + 1] = uVar2;
    axVar7._8_4_ = uVar2;
    axVar7._12_4_ = 0;
    return axVar7;
  }
code_r0x00011d3c1440:
  axVar3._8_8_ = 0;
  axVar3._0_8_ = uRam000000011d23ae80;
  return axVar3 << 0x40;
}
