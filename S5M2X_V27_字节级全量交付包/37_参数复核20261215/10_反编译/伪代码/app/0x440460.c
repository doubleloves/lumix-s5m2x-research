
/* WARNING: Possible PIC construction at 0x00011ce7652c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011ce765b4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ce76530) */
/* WARNING: Removing unreachable block (ram,0x00011ce76538) */
/* WARNING: Removing unreachable block (ram,0x00011ce765b8) */
/* WARNING: Removing unreachable block (ram,0x00011ce765c0) */

void F_440460(int2 *param_1,uint4 *param_2)

{
  xunknown1 *pxVar1;
  xunknown4 xVar2;
  uint8 uVar3;
  uint8 uVar4;
  xunknown4 xVar5;
  int8 iVar6;
  int8 iVar7;
  int8 iVar8;
  int8 iVar9;
  int2 iVar10;
  int2 *unaff_x19;
  uint4 *unaff_x20;
  xunknown8 unaff_x21;
  xunknown8 unaff_x22;
  xunknown8 unaff_x23;
  xunknown8 unaff_x24;
  xunknown8 unaff_x25;
  xunknown8 unaff_x26;
  xunknown8 unaff_x30;
  xunknown1 axStack_a0 [128];
  
  pxVar1 = axStack_a0 + 0x80;
  func_0x00011d3c1440(param_2 != (uint4 *)0x0,xRam000000011ce765c8,0x14a);
  if (param_1 == (int2 *)0x0) {
    return;
  }
  iVar10 = *param_1;
  if (iVar10 == 0) {
    if (param_1[1] == 0) {
      iVar10 = param_1[2];
    }
    else {
      func_0x00011ce76380(0x32,100,(uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc04) << 6,
                          (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc14) << 6,
                          (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc06) << 6,
                          (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc16) << 6,param_1[1],param_2);
      iVar10 = param_1[2];
    }
    if (iVar10 == 0) {
      iVar10 = param_1[3];
      if (iVar10 == 0) {
        return;
      }
      iVar9 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc1e) << 6;
      iVar8 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc0e) << 6;
      iVar7 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc1c) << 6;
      iVar6 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc0c) << 6;
      xVar5 = 0x9c4;
      xVar2 = 0x465;
      pxVar1 = (xunknown1 *)register0x00000008;
      param_1 = unaff_x19;
    }
    else {
      iVar9 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc1a) << 6;
      iVar8 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc0a) << 6;
      iVar7 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc18) << 6;
      iVar6 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc08) << 6;
      xVar5 = 0x9c4;
      xVar2 = 0x465;
      unaff_x30 = 0x11ce76530;
      pxVar1 = axStack_a0 + 0x80;
      unaff_x20 = param_2;
    }
  }
  else {
    iVar9 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc12) << 6;
    iVar8 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc02) << 6;
    iVar7 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc10) << 6;
    iVar6 = (uint8)*(uint2 *)(iRam000000011ce765d0 + 0xc00) << 6;
    xVar5 = 100;
    xVar2 = 0x32;
    unaff_x30 = 0x11ce765b8;
    unaff_x20 = param_2;
  }
  *(int2 **)(pxVar1 + -0x50) = param_1;
  *(uint4 **)(pxVar1 + -0x48) = unaff_x20;
  *(xunknown8 *)(pxVar1 + -0x40) = unaff_x21;
  *(xunknown8 *)(pxVar1 + -0x38) = unaff_x22;
  *(xunknown8 *)(pxVar1 + -0x30) = unaff_x23;
  *(xunknown8 *)(pxVar1 + -0x28) = unaff_x24;
  *(xunknown8 *)(pxVar1 + -0x20) = unaff_x25;
  *(xunknown8 *)(pxVar1 + -0x18) = unaff_x26;
  *(xunknown8 *)(pxVar1 + -0x10) = unaff_x30;
  func_0x00011d3c1440(param_2 != (uint4 *)0x0,xRam000000011ce76450,0x12f,iVar7,iVar8,iVar9);
  uVar3 = func_0x00011ce6b0c0(0,xVar2,xVar2,xVar5,0x10000,iVar6,iVar7,iVar10);
  uVar4 = func_0x00011ce6b0c0(0,xVar2,xVar2,xVar5,0x10000,iVar8,iVar9,iVar10);
  *param_2 = (uint4)((uint8)*param_2 * (uVar3 & 0xffffffff) + 0x8000 >> 0x10);
  param_2[1] = (uint4)((uVar4 & 0xffffffff) * (uint8)param_2[1] + 0x8000 >> 0x10);
  return;
}
