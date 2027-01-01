
void F_B4E30(char param_1,char param_2)

{
  int2 iVar1;
  int2 iVar2;
  int2 iVar3;
  int8 iVar4;
  xunknown8 xVar5;
  int8 iVar6;
  xunknown8 xVar7;
  int8 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  int4 iStack_14;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  func_0x00011ee5fab0();
  func_0x00011ee5fb10(1);
  if (param_1 == '\x01') {
    iVar4 = func_0x00011ee705a0(0xc);
    iVar1 = *(int2 *)(iVar4 + 8);
    iVar2 = *(int2 *)(iVar4 + 2);
    iVar3 = *(int2 *)(iVar4 + 4);
    uVar9 = (int4)iVar1 * (int4)iVar3;
    iVar8 = *(int8 *)(iVar4 + 0x10);
    iVar4 = *(int8 *)(iVar4 + 0x18);
    xVar5 = 0x15;
    uVar10 = uVar9;
    if (iVar8 != 0 && iVar4 != 0) {
code_r0x00011ee6aed0:
      iVar6 = func_0x00011d5be780(xVar5,(int8)iVar1,(int4)iVar3,0,&xStack_10);
      func_0x00011edb626c(xStack_10,iVar8,uVar9);
      func_0x00011edb626c(xStack_8,iVar4,uVar10);
      if (param_2 == '\x01') {
        iVar6 = func_0x00011ee9ec00(iVar6,0,0,(int4)iVar2,(int4)iVar3);
      }
      xVar5 = func_0x00011d53f9a0();
      xVar7 = func_0x00011d53f8e0(0x3059);
      func_0x00011d542ce0(xVar5,xVar7,0x3056,&iStack_14);
      func_0x00011d5d0fe0(0x1100,0x1401);
      func_0x00011d5c1380();
      func_0x00011d5c1860(0,(float4)iStack_14);
      func_0x00011d5c19c0(0x3f800000,0xbf800000);
      func_0x00011d5c1860(0);
      func_0x00011d5d0fe0(0x1103,0x1200);
      func_0x00011d5d0fe0(0x1104,0x2001);
      func_0x00011ee9eb10(iVar6);
      iVar8 = func_0x00011d5be230(iVar6);
      if (iVar6 != iVar8) {
        func_0x00011d5bdb40(iVar6);
      }
      func_0x00011d5bdb40(iVar8);
      return;
    }
  }
  else {
    iVar4 = func_0x00011ee705a0(0xd);
    iVar1 = *(int2 *)(iVar4 + 8);
    iVar2 = *(int2 *)(iVar4 + 2);
    iVar3 = *(int2 *)(iVar4 + 4);
    uVar9 = (int4)iVar1 * (int4)iVar3;
    uVar10 = uVar9 >> 1;
    iVar8 = *(int8 *)(iVar4 + 0x10);
    iVar4 = *(int8 *)(iVar4 + 0x18);
    xVar5 = 0x14;
    if (iVar8 != 0 && iVar4 != 0) goto code_r0x00011ee6aed0;
  }
  return;
}
