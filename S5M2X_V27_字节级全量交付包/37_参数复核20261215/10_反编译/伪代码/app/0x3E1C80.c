
void F_3E1C80(int4 param_1)

{
  uint1 uVar1;
  char cVar2;
  uint2 *puVar3;
  int8 iVar4;
  int8 iVar5;
  xunknown4 *pxVar6;
  uint2 uVar7;
  int4 iVar8;
  xunknown1 axStack_40 [32];
  
  pxVar6 = pxRam000000011ce17dc0;
  func_0x00011ce3f3c0(2,xRam000000011ce17dd0,xRam000000011ce17dc8,param_1,pxRam000000011ce17dc0[5]);
  if (pxVar6[5] != param_1) {
    if (1 < param_1 - 2U) {
      func_0x00011d3c1460(0,param_1,xRam000000011ce17dd8,0x4a9);
      param_1 = 2;
    }
    pxVar6 = pxRam000000011ce17dc0;
    pxRam000000011ce17dc0[5] = param_1;
    func_0x00011ce17480();
    F_3DFE80(0x429,0x300);
    F_3E05E0(0x300);
    *pxRam000000011ce17de0 = 0;
    *pxRam000000011ce17de8 = 0;
    F_3DFE80(0x400,0);
    F_3DFF00(param_1);
    func_0x00011ce143b0(param_1);
    F_3E1120();
    if (*(char *)((int8)pxVar6 + 0x21) == '\0') {
      if (*(char *)((int8)pxVar6 + 0x22) != '\0') {
        F_3E19E0(*pxVar6,*(xunknown1 *)(pxVar6 + 1),*(xunknown1 *)(pxVar6 + 8));
      }
      cVar2 = *(char *)((int8)pxRam000000011ce17dc0 + 0x23);
    }
    else {
      F_3E1820(*(xunknown1 *)(pxVar6 + 1),*(xunknown1 *)(pxVar6 + 8));
      cVar2 = *(char *)((int8)pxRam000000011ce17dc0 + 0x23);
    }
    if (cVar2 != '\0') {
      F_3E0620(*(xunknown1 *)((int8)pxRam000000011ce17dc0 + 0xd),*(xunknown1 *)(pxRam000000011ce17dc0 + 3));
    }
    if (*(char *)(pxRam000000011ce17dc0 + 9) != '\0') {
      *pxRam000000011ce16db0 = 1;
      if (*pcRam000000011ce16db8 == '\0') {
        F_3DFE80(0x400,3);
        F_3DFE80(0x409,0x22);
        uVar1 = *(uint1 *)(iRam000000011ce16dc0 + 0xe);
      }
      else {
        F_3DFE80(0x400,0x83);
        F_3DFE80(0x409,0x22);
        uVar1 = *(uint1 *)(iRam000000011ce16dc0 + 0xe);
      }
      if (uVar1 < 0x10) {
        *(uint1 *)(iRam000000011ce16d10 + 0xe) = uVar1;
      }
      else {
        func_0x00011d3c1460(0,uVar1,xRam000000011ce16d18,0x657);
      }
      iVar5 = iRam000000011ce16d10;
      if (*(char *)(iRam000000011ce16d10 + 0x24) == '\0') {
        return;
      }
      iVar8 = func_0x00011ce22390();
      iVar4 = iRam000000011ce16b68;
      puVar3 = puRam000000011ce16b60;
      if (iVar8 == 3) {
        uVar7 = *(uint1 *)(iRam000000011ce16d20 + 0x1ac12) | 0x200;
      }
      else if (*(uint1 *)(iVar5 + 0xe) == 3) {
        uVar7 = *(uint1 *)(iRam000000011ce16d20 + 0x1ac13) | 0x200;
      }
      else {
        uVar7 = *(uint2 *)(iRam000000011ce16d28 + (uint8)*(uint1 *)(iVar5 + 0xe) * 2);
      }
      func_0x00011ce3f3c0(2,xRam000000011ce16b78,xRam000000011ce16b70,uVar7,
                          *(xunknown2 *)(iRam000000011ce16b68 + 0x10),*puRam000000011ce16b60);
      *(uint2 *)(iVar4 + 0x10) = uVar7;
      if (*puVar3 == uVar7) {
        return;
      }
      *pxRam000000011ce16610 = uVar7;
      F_3DFE80(0x411,uVar7);
      func_0x00011d17e460();
      iVar8 = func_0x00011d17e540(0x415,uVar7);
      func_0x00011d17e4d0();
      if (iVar8 != 0) {
        func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,0x415,uVar7,iVar8);
        func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
      }
      return;
    }
  }
  return;
}
