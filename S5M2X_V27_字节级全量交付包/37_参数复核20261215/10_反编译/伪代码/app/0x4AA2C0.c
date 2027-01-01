
void F_4AA2C0(xunknown4 *param_1,int8 param_2,xunknown8 param_3,int8 param_4)

{
  xunknown4 xVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  int2 iVar5;
  int8 iVar6;
  int8 iVar7;
  int8 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  int8 iVar12;
  int4 iVar13;
  uint2 uStack_6;
  uint2 uStack_4;
  uint2 uStack_2;
  
  xVar1 = *param_1;
  iVar12 = *(int8 *)(param_1 + 2);
  iVar5 = func_0x00011cd2ecf0(iVar12);
  if (iVar5 == 0x55) {
    iVar13 = 0x32d;
  }
  else {
    if (iVar5 < 0x56) {
      iVar13 = 0x400;
      if (iVar5 == 0) goto code_r0x00011cee0314;
    }
    else {
      iVar13 = 0x285;
      if ((iVar5 == 0xab) || (iVar13 = 0x200, iVar5 == 0x100)) goto code_r0x00011cee0314;
    }
    func_0x00011d3c1460(0,(int8)iVar5,xRam000000011cee0568,0x1ca4);
    iVar13 = 0x400;
  }
code_r0x00011cee0314:
  func_0x00011cee1e00(xVar1);
  iVar6 = func_0x00011cee22f0(xVar1);
  iVar7 = func_0x00011cee1d40(xVar1);
  iVar8 = func_0x00011cee1da0(xVar1);
  *(xunknown4 *)(iVar7 + 0x98) = *(xunknown4 *)(iVar6 + 0x44);
  *(xunknown2 *)(iVar7 + 0xba) = *(xunknown2 *)(param_4 + 0x10);
  *(int2 *)(iVar7 + 200) = (int2)*(xunknown4 *)(param_2 + 8);
  *(int2 *)(iVar7 + 0xca) = (int2)*(char *)(param_4 + 0x12);
  *(int2 *)(iVar7 + 0xcc) = (int2)*(char *)(param_4 + 0x13);
  iVar5 = *(int2 *)(param_4 + 0xe);
  if (iVar5 == 1) {
    *(xunknown2 *)(iVar7 + 0xe8) = 1;
  }
  else {
    if (iVar5 != 2) {
      iVar5 = 0;
    }
    *(int2 *)(iVar7 + 0xe8) = iVar5;
  }
  *(xunknown2 *)(iVar7 + 0x10c) = *(xunknown2 *)(param_4 + 0xc);
  func_0x00011cedd7d0(param_2,param_2 + 1,iVar12,1,*(xunknown1 *)(iVar6 + 0x48),iVar7 + 0x10e);
  *(xunknown2 *)(iVar7 + 0x1d2) = *(xunknown2 *)(param_4 + 4);
  *(xunknown2 *)(iVar7 + 0x1d4) = *(xunknown2 *)(param_4 + 6);
  *(xunknown2 *)(iVar7 + 0x1d6) = *(xunknown2 *)(param_4 + 8);
  func_0x00011cedd440(iVar7 + 0x9a4,iVar7 + 0x9a6,*(xunknown1 *)(iVar12 + 0xbf));
  func_0x00011cedd5f0(iVar7 + 0x9d8,iVar12);
  func_0x00011cedd690(iVar7 + 0x9f4,*(xunknown1 *)(param_2 + 0xaec));
  func_0x00011cb3f900();
  F_4A01C0(xVar1,iVar12);
  *(xunknown4 *)(iVar8 + 0x24) = *(xunknown4 *)(iVar7 + 0xac);
  uStack_6 = *(uint2 *)(param_4 + 4);
  uStack_2 = *(uint2 *)(param_4 + 8);
  uStack_4 = *(uint2 *)(param_4 + 6);
  func_0x00011ce79730(*(xunknown1 *)(iVar12 + 0xb5),*(xunknown1 *)(iVar12 + 9),&uStack_6,&uStack_4,&uStack_2);
  *(uint2 *)(iVar8 + 0x28) = uStack_6 >> 2;
  *(uint2 *)(iVar8 + 0x2c) = uStack_2 >> 2;
  *(uint2 *)(iVar8 + 0x2a) = uStack_4 >> 2;
  *(xunknown2 *)(iVar8 + 0x34) = *(xunknown2 *)(param_4 + 10);
  func_0x00011d3d0d90(xVar1);
  *(xunknown2 *)(iVar8 + 0x2e) = 0x100;
  *(xunknown2 *)(iVar8 + 0x30) = 0x100;
  *(xunknown2 *)(iVar8 + 0x32) = 0x100;
  func_0x00011ca370a4(*(xunknown8 *)(iVar8 + 8),xRam000000011cee0570,0x80);
  iVar12 = *(int8 *)(iVar8 + 8);
  uVar2 = *(uint2 *)(iVar12 + 0x58);
  uVar3 = *(uint2 *)(iVar12 + 0x68);
  uVar4 = *(uint2 *)(iVar12 + 0x78);
  *(xunknown2 *)(iVar12 + 0x58) = 0x200;
  *(xunknown2 *)(*(int8 *)(iVar8 + 8) + 0x68) = 0x200;
  *(xunknown2 *)(*(int8 *)(iVar8 + 8) + 0x78) = 0x200;
  if (iVar13 != 0x400) {
    iVar12 = *(int8 *)(iVar8 + 8);
    uVar9 = (uint4)uVar2 + (((uint4)*(uint2 *)(iVar12 + 8) - (uint4)uVar2) * iVar13 >> 10);
    uVar10 = (uint4)uVar3 + (((uint4)*(uint2 *)(iVar12 + 0x18) - (uint4)uVar3) * iVar13 >> 10);
    uVar11 = (uint4)uVar4 + (((uint4)*(uint2 *)(iVar12 + 0x28) - (uint4)uVar4) * iVar13 >> 10);
    if (0xffff < uVar9) {
      uVar9 = 0xffff;
    }
    *(int2 *)(iVar12 + 8) = (int2)uVar9;
    if (0xffff < uVar10) {
      uVar10 = 0xffff;
    }
    if (0xffff < uVar11) {
      uVar11 = 0xffff;
    }
    *(int2 *)(*(int8 *)(iVar8 + 8) + 0x18) = (int2)uVar10;
    *(int2 *)(*(int8 *)(iVar8 + 8) + 0x28) = (int2)uVar11;
  }
  return;
}
