
/* WARNING: Possible PIC construction at 0x00011ce16bcc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011ce165fc: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ce16bd0) */
/* WARNING: Removing unreachable block (ram,0x00011ce16600) */

void F_3D0600(uint4 param_1,uint4 param_2)

{
  xunknown8 xVar1;
  xunknown8 xVar2;
  uint2 uVar3;
  uint2 *puVar4;
  int8 iVar5;
  int4 iVar6;
  uint8 uVar7;
  xunknown8 unaff_x19;
  uint8 unaff_x20;
  uint4 uVar8;
  uint8 unaff_x21;
  xunknown8 unaff_x30;
  xunknown1 axStack_a0 [128];
  
  uVar3 = *puRam000000011ce16c48;
  if (param_1 < 7) {
    *(uint4 *)(iRam000000011ce16c50 + 0x18) = param_1;
  }
  else {
    func_0x00011d3c1460(0,param_1,xRam000000011ce16c58,0x4f2);
  }
  if (param_2 < 7) {
    *(uint4 *)(iRam000000011ce16c50 + 0x1c) = param_2;
  }
  else {
    func_0x00011d3c1460(0,param_2,xRam000000011ce16c58,0x501);
  }
  if (*(char *)(iRam000000011ce16c50 + 0x24) == '\0') {
    func_0x00011ce16170(*(xunknown4 *)(iRam000000011ce16c50 + 0x18),*(xunknown4 *)(iRam000000011ce16c50 + 0x1c));
    uVar8 = (uint4)uVar3;
    if (uVar8 == 0x300) {
      return;
    }
  }
  else {
    uVar8 = 0x300;
    unaff_x30 = 0x11ce16bd0;
    register0x00000008 = (BADSPACEBASE *)(axStack_a0 + 0x80);
    unaff_x19 = 0x11ce16000;
    unaff_x20 = (uint8)param_2;
    unaff_x21 = (uint8)uVar3;
  }
  iVar5 = iRam000000011ce16b68;
  puVar4 = puRam000000011ce16b60;
  *(xunknown8 *)((int8)register0x00000008 + -0x20) = unaff_x19;
  *(uint8 *)((int8)register0x00000008 + -0x18) = unaff_x20;
  *(uint8 *)((int8)register0x00000008 + -0x10) = unaff_x21;
  *(xunknown8 *)((int8)register0x00000008 + -8) = unaff_x30;
  func_0x00011ce3f3c0(2,xRam000000011ce16b78,xRam000000011ce16b70,uVar8,*(xunknown2 *)(iRam000000011ce16b68 + 0x10),
                      *puRam000000011ce16b60);
  *(int2 *)(iVar5 + 0x10) = (int2)uVar8;
  if (*puVar4 == uVar8) {
    return;
  }
  uVar7 = (uint8)uVar8;
  xVar1 = *(xunknown8 *)((int8)register0x00000008 + -0x10);
  xVar2 = *(xunknown8 *)((int8)register0x00000008 + -0x18);
  *(xunknown8 *)((int8)register0x00000008 + -0x10) = *(xunknown8 *)((int8)register0x00000008 + -0x20);
  *(xunknown8 *)((int8)register0x00000008 + -8) = *(xunknown8 *)((int8)register0x00000008 + -8);
  *pxRam000000011ce16610 = (int2)uVar8;
  *(uint8 *)((int8)register0x00000008 + -0x70) = uVar7;
  *(xunknown8 *)((int8)register0x00000008 + -0x68) = xVar2;
  *(xunknown8 *)((int8)register0x00000008 + -0x60) = xVar1;
  *(xunknown8 *)((int8)register0x00000008 + -0x58) = 0x11ce16600;
  func_0x00011d17e460();
  iVar6 = func_0x00011d17e540(0x411,uVar7);
  func_0x00011d17e4d0();
  if (iVar6 != 0) {
    func_0x00011ca377fc((xunknown1 *)((int8)register0x00000008 + -0x50),xRam000000011ce15ef0,0x411,uVar7,iVar6);
    func_0x00011d3c1450(0,(xunknown1 *)((int8)register0x00000008 + -0x50),xRam000000011ce15ef8,0x260);
  }
  return;
}
