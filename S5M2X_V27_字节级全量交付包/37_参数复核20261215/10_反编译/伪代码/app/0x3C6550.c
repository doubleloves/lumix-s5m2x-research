
void F_3C6550(xunknown8 *param_1)

{
  int4 iVar1;
  uint4 uVar2;
  xunknown1 xVar3;
  xunknown1 xVar4;
  uint4 *puVar5;
  int8 iVar6;
  char cVar7;
  int8 iVar8;
  xunknown8 xVar9;
  int4 *piVar10;
  xunknown8 xStack_20;
  xunknown1 axStack_18 [2];
  xunknown8 xStack_16;
  xunknown8 xStack_c;
  
  iVar6 = iRam000000011cdfc8c8;
  puVar5 = puRam000000011cdfc8c0;
  piVar10 = (int4 *)*param_1;
  xVar3 = *(xunknown1 *)((int8)piVar10 + 0x30e);
  xVar4 = *(xunknown1 *)((int8)piVar10 + 0x312);
  *puRam000000011cdfc8c0 = *puRam000000011cdfc8c0 + 1;
  iVar1 = piVar10[0xe];
  *(xunknown1 *)(iVar6 + 0x22b) = xVar3;
  *(xunknown1 *)(iVar6 + 0x22c) = *(xunknown1 *)((int8)piVar10 + 0x30f);
  *(char *)(iVar6 + 0x22d) = (char)piVar10[0xc4];
  *(xunknown1 *)(iVar6 + 0x22e) = *(xunknown1 *)((int8)piVar10 + 0x311);
  *(xunknown1 *)(iVar6 + 0x22f) = xVar4;
  *(int4 *)(iVar6 + 0x1e0) = iVar1;
  func_0x00011cd35510(piVar10 + 0x1e);
  *(int2 *)(iVar6 + 0x3a0) = (int2)piVar10[0x4ea];
  *(xunknown2 *)(iVar6 + 0x3a2) = *(xunknown2 *)((int8)piVar10 + 0x13aa);
  iVar8 = *(int8 *)(piVar10 + 0xc6);
  *(xunknown1 *)(iVar6 + 0x38) = *(xunknown1 *)(iVar8 + 0x2dc);
  *(xunknown1 *)(iVar6 + 0x39) = *(xunknown1 *)(iVar8 + 0x2dd);
  *(xunknown1 *)(iVar6 + 0x3a) = *(xunknown1 *)(iRam000000011cdfc8d0 + 0x1696);
  func_0x00011d3ca710(piVar10);
  func_0x00011d274e00(piVar10 + 0x3e2,&xStack_20);
  iVar8 = iRam000000011cdfc8c8;
  if ((((char)piVar10[0x4e7] == '\x01') && (*piVar10 == 0)) &&
     (((uVar2 = *puRam000000011cdfc8d8, uVar2 == 0 ||
       ((((uint4)piVar10[0xe] < 0x78 || (*(uint2 *)(iRam000000011cdfc8e0 + 0x3820) + uVar2 < *puVar5)) ||
        (*(int4 *)(iVar6 + 0x24) == 1 || *puVar5 <= uVar2)))) || (*pcRam000000011cdfc8e8 == '\x01')))) {
    axStack_18[0] = (xunknown1)piVar10[0x4e2];
    xStack_16 = *(xunknown8 *)((int8)piVar10 + 0x138a);
    xStack_c = *(xunknown8 *)(piVar10 + 0x4e5);
    func_0x00011ced5a10(0,piVar10 + 0x3d6,xStack_20,*(xunknown2 *)((int8)piVar10 + 0x139e),(int2)piVar10[0x4e8],
                        axStack_18);
    *(xunknown1 *)(iRam000000011cdfc8c8 + 0x356) = 0;
    func_0x00011d2768a0();
    xVar9 = 1;
    *puRam000000011cdfc8d8 = *puRam000000011cdfc8c0;
  }
  else {
    *(char *)(iRam000000011cdfc8c8 + 0x355) = (char)piVar10[0x4e7];
    *(xunknown1 *)(iVar8 + 0x356) = 1;
    xVar9 = 0;
  }
  if (*(int2 *)(iRam000000011cdfc8f0 + 0x1800) != 0) {
    func_0x00011d130240(xRam000000011cdfc900,xRam000000011cdfc8f8,*puRam000000011cdfc8c0,xVar9,*puRam000000011cdfc8d8,
                        (char)piVar10[0x4e7],piVar10[0xe]);
  }
  func_0x00011d36c100(piVar10);
  func_0x00011d36c1e0();
  iVar6 = iRam000000011cdfc8c8;
  func_0x00011cd2c4b0(0,piVar10 + 0x5e,iRam000000011cdfc8c8 + 0x3c);
  func_0x00011d274e00(piVar10 + 0x66,iVar6 + 0x238);
  func_0x00011d2833e0(iVar6 + 0x240);
  func_0x00011cdff1e0(piVar10);
  func_0x00011d359610(piVar10);
  func_0x00011cdff380(piVar10);
  func_0x00011cee0d20(piVar10);
  func_0x00011ceec470(piVar10);
  func_0x00011cdfd280((char)piVar10[0x3ac]);
  func_0x00011cdf83f0(piVar10);
  func_0x00011cd2e060(piVar10);
  func_0x00011cdf88b0(piVar10);
  func_0x00011cdfc260(param_1,0);
  func_0x00011cdf8fc0(piVar10);
  func_0x00011cd2e1f0(piVar10);
  func_0x00011cdf9340(param_1);
  func_0x00011cdfc260(param_1,1);
  func_0x00011cdf99a0(piVar10);
  func_0x00011ce79030(piVar10);
  func_0x00011cdf9b60();
  func_0x00011cdfae50(piVar10);
  func_0x00011cdfaf50(piVar10);
  func_0x00011cdfaef0();
  func_0x00011d3c9f10(piVar10,xStack_20);
  func_0x00011cdfe930(*param_1);
  func_0x00011cee4c00(piVar10);
  cVar7 = func_0x00011cdf97b0(piVar10);
  if (cVar7 != '\0') {
    func_0x00011cd2e350(piVar10);
    func_0x00011d375a60();
    func_0x00011cd2a010(piVar10,1);
  }
  if ((char)piVar10[9] != '\0') {
    func_0x00011cee0f50(piVar10);
  }
  func_0x00011cee24f0(piVar10);
  func_0x00011cee8be0(piVar10);
  func_0x00011cdfe9b0(piVar10);
  func_0x00011cee15b0(*(xunknown2 *)((int8)piVar10 + 10));
  func_0x00011cdfc260(param_1,2);
  func_0x00011cf04ad0();
  return;
}
