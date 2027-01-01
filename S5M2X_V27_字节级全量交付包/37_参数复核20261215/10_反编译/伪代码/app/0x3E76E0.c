
int4 F_3E76E0(uint4 param_1,uint1 param_2)

{
  uint1 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  uint1 uVar6;
  uint1 *puVar7;
  uint1 *puVar8;
  int4 iVar9;
  xunknown4 xVar10;
  
  func_0x00011ce3f3c0(2,xRam000000011ce1d780,param_1,param_2);
  xVar10 = func_0x00011ca37a4c(5);
  puVar7 = puRam000000011ce1d788;
  puRam000000011ce1d788[param_1] = param_2;
  puVar8 = puRam000000011ce1d790;
  uVar1 = puVar7[4];
  uVar2 = *puVar7;
  uVar3 = puVar7[3];
  puRam000000011ce1d790[param_1] = param_2;
  uVar4 = puVar8[1];
  uVar5 = puVar8[2];
  uVar6 = *puVar8;
  func_0x00011ca36c9c(5,xVar10);
  iVar9 = func_0x00011d5e4c10(uVar1 | uVar2 | uVar3,uVar4 | uVar5 | uVar1 | uVar6);
  if (iVar9 != 0) {
    func_0x00011ce045c0(xRam000000011ce06010,iVar9);
  }
  return iVar9;
}
