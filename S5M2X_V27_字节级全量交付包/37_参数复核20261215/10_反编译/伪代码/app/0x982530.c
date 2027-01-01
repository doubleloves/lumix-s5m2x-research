
uint4 F_982530(uint8 param_1,xunknown2 param_2,xunknown4 param_3,int8 *param_4)

{
  int4 iVar1;
  xunknown4 xVar2;
  int8 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  int8 iVar6;
  int8 iVar7;
  int8 iVar8;
  uint8 uVar9;
  int4 *piStack_e0;
  uint4 uStack_d8;
  uint4 uStack_d4;
  xunknown1 axStack_d0 [208];
  
  uVar9 = param_1 & 0xffffffff;
  uVar4 = func_0x00011d3ae230(param_1,&piStack_e0);
  uVar5 = func_0x00011d3ae200(uVar9,param_2,param_3,0,axStack_d0);
  func_0x00011d3ae260(piStack_e0,axStack_d0,&uStack_d8);
  iVar8 = iRam000000011d3b88f8;
  iVar6 = uVar9 * 0x40;
  iVar7 = iRam000000011d3b88f8 + iVar6;
  *(xunknown4 *)(iVar7 + 0xc) = 4;
  *(xunknown4 *)(iVar7 + 0x1c) = 4;
  *(xunknown4 *)(iVar7 + 0x2c) = 4;
  *(xunknown4 *)(iVar7 + 0x3c) = 4;
  iVar3 = iRam000000011d3b88f8;
  if ((uStack_d8 & 1) == 0) {
    iVar1 = *piStack_e0;
    if ((uStack_d4 & 1) == 0) {
      if (iVar1 == 1) {
        *(xunknown8 *)(iVar8 + iVar6) = xRam000000011d3b8910;
        iVar8 = 0;
        *(xunknown4 *)(iVar7 + 8) = 1;
        iVar7 = 0;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 0) {
        *(xunknown8 *)(iVar8 + iVar6) = xRam000000011d3b8918;
        iVar8 = 0;
        *(xunknown4 *)(iVar7 + 8) = 3;
        iVar7 = 0;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 2) {
        *(xunknown8 *)(iVar8 + iVar6) = xRam000000011d3b8900;
        iVar8 = 0;
        *(xunknown4 *)(iVar7 + 8) = 0;
        iVar7 = 0;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 3) {
        *(xunknown8 *)(iVar8 + iVar6) = xRam000000011d3b8908;
        iVar8 = 0;
        *(xunknown4 *)(iVar7 + 8) = 2;
        iVar7 = 0;
        goto code_r0x00011d3b8600;
      }
      iVar7 = 0;
      iVar8 = 0;
    }
    else {
      if (iVar1 == 1) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x20) = xRam000000011d3b8900;
        *(xunknown4 *)(iVar7 + 0x28) = 0;
        iVar7 = 2;
        iVar8 = 2;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 0) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x20) = xRam000000011d3b8908;
        *(xunknown4 *)(iVar7 + 0x28) = 2;
        iVar7 = 2;
        iVar8 = 2;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 2) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x20) = xRam000000011d3b8910;
        *(xunknown4 *)(iVar7 + 0x28) = 1;
        iVar7 = 2;
        iVar8 = 2;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 3) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x20) = xRam000000011d3b8918;
        *(xunknown4 *)(iVar7 + 0x28) = 3;
        iVar7 = 2;
        iVar8 = 2;
        goto code_r0x00011d3b8600;
      }
      iVar7 = 2;
      iVar8 = 2;
    }
  }
  else {
    iVar1 = *piStack_e0;
    if ((uStack_d4 & 1) == 0) {
      if (iVar1 == 1) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x10) = xRam000000011d3b8918;
        *(xunknown4 *)(iVar7 + 0x18) = 3;
        iVar7 = 1;
        iVar8 = 1;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 0) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x10) = xRam000000011d3b8910;
        *(xunknown4 *)(iVar7 + 0x18) = 1;
        iVar7 = 1;
        iVar8 = 1;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 2) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x10) = xRam000000011d3b8908;
        *(xunknown4 *)(iVar7 + 0x18) = 2;
        iVar7 = 1;
        iVar8 = 1;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 3) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x10) = xRam000000011d3b8900;
        *(xunknown4 *)(iVar7 + 0x18) = 0;
        iVar7 = 1;
        iVar8 = 1;
        goto code_r0x00011d3b8600;
      }
      iVar7 = 1;
      iVar8 = 1;
    }
    else {
      if (iVar1 == 1) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x30) = xRam000000011d3b8908;
        *(xunknown4 *)(iVar7 + 0x38) = 2;
        iVar7 = 3;
        iVar8 = 3;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 0) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x30) = xRam000000011d3b8900;
        *(xunknown4 *)(iVar7 + 0x38) = 0;
        iVar7 = 3;
        iVar8 = 3;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 2) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x30) = xRam000000011d3b8918;
        *(xunknown4 *)(iVar7 + 0x38) = 3;
        iVar7 = 3;
        iVar8 = 3;
        goto code_r0x00011d3b8600;
      }
      if (iVar1 == 3) {
        *(xunknown8 *)(iVar8 + iVar6 + 0x30) = xRam000000011d3b8910;
        *(xunknown4 *)(iVar7 + 0x38) = 1;
        iVar7 = 3;
        iVar8 = 3;
        goto code_r0x00011d3b8600;
      }
      iVar7 = 3;
      iVar8 = 3;
    }
  }
  iVar6 = (iVar8 + uVar9 * 4) * 0x10;
  *(xunknown8 *)(iRam000000011d3b88f8 + iVar6) = xRam000000011d3b8920;
  *(xunknown4 *)(iVar3 + iVar6 + 8) = 4;
code_r0x00011d3b8600:
  iVar3 = iRam000000011d3b8928;
  iVar8 = iRam000000011d3b88f8 + (uVar9 * 4 + iVar8) * 0x10;
  *param_4 = iRam000000011d3b88f8 + (uVar9 * 4 + iVar7) * 0x10;
  xVar2 = *(xunknown4 *)(iVar8 + 4);
  *(char *)(iVar3 + 0x55a) = (char)xVar2;
  *(uint1 *)(iVar3 + 0x55b) = (uint1)((uint4)xVar2 >> 8) | *(uint1 *)(iVar3 + 0x55b);
  return uVar4 | uVar5;
}
