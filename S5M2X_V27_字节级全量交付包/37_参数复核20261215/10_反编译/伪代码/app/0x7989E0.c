
/* WARNING: Possible PIC construction at 0x00011d1cea94: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d1ceab8: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d1cea98) */
/* WARNING: Removing unreachable block (ram,0x00011d1ceaa0) */
/* WARNING: Removing unreachable block (ram,0x00011d1ceabc) */
/* WARNING: Removing unreachable block (ram,0x00011d1ceac4) */

uint8 F_7989E0(uint8 param_1,xunknown8 param_2,uint8 param_3,uint8 param_4)

{
  uint4 uVar1;
  uint4 uVar2;
  char cVar3;
  int4 iVar4;
  uint4 uVar5;
  int4 iVar6;
  uint8 unaff_x19;
  uint8 uVar7;
  uint8 uVar8;
  xunknown8 unaff_x30;
  xunknown1 axStack_a0 [128];
  
  uVar5 = (uint4)*(uint1 *)(iRam000000011d1ceae8 + 0x15fe);
  if (*(uint1 *)(iRam000000011d1ceae8 + 0x15fe) != 0) {
    uVar7 = param_1 & 0xffffffff;
    iVar4 = func_0x00011d1ce8d0();
    if (iVar4 == 0) {
code_r0x00011d1cea08:
      return (uint8)*(uint2 *)(iRam000000011d1ceaf8 + uVar7 * 2);
    }
    uVar1 = *(uint4 *)(iRam000000011d1ceaf0 + 0x22c);
    uVar8 = (uint8)*(uint4 *)(iRam000000011d1ceaf0 + 0x230);
    if ((int4)uVar1 < (int4)*(uint4 *)(iRam000000011d1ceaf0 + 0x230)) {
      uVar2 = *(uint4 *)(iRam000000011d1ceaf0 + 0x234);
      uVar5 = *(uint4 *)(iRam000000011d1ceaf0 + 0x240);
      param_3 = (uint8)uVar1;
    }
    else {
      uVar2 = *(uint4 *)(iRam000000011d1ceaf0 + 0x23c);
      uVar5 = *(uint4 *)(iRam000000011d1ceaf0 + 0x238);
      param_3 = uVar8;
      uVar8 = (uint8)uVar1;
    }
    param_4 = (uint8)uVar2;
    iVar6 = (int4)param_1;
    if (iVar6 == 1) {
      param_1 = uVar7;
      if (iVar4 - 2U < 2) {
        return param_3;
      }
    }
    else if (iVar6 == 0) {
      unaff_x30 = 0x11d1ceabc;
      register0x00000008 = (BADSPACEBASE *)(axStack_a0 + 0x80);
      param_1 = 0;
      unaff_x19 = uVar7;
    }
    else if (iVar6 == 10) {
      if (iVar4 == 1) {
        return uVar8;
      }
      param_1 = uVar7;
      if (iVar4 == 3) {
        return uVar8;
      }
    }
    else {
      if (iVar6 != 0xb) goto code_r0x00011d1cea08;
      unaff_x30 = 0x11d1cea98;
      register0x00000008 = (BADSPACEBASE *)(axStack_a0 + 0x80);
      param_1 = param_1 & 0xffffffff;
      unaff_x19 = uVar7;
    }
  }
  *(uint8 *)((int8)register0x00000008 + -0x10) = unaff_x19;
  *(xunknown8 *)((int8)register0x00000008 + -8) = unaff_x30;
  uVar7 = param_1 & 0xffffffff;
  cVar3 = func_0x00011d1e9490(param_1,uVar5,param_3,param_4);
  if (cVar3 == '\0') {
    if (*piRam000000011d1cdd10 == 0) {
      return (uint8)*(uint4 *)(iRam000000011d1cdd18 + uVar7 * 4);
    }
    return (uint8)*(uint2 *)(iRam000000011d1cdd20 + uVar7 * 2);
  }
  if ((uint4)param_1 < 0xc) {
    return (uint8)*(uint4 *)(iRam000000011d1cdd08 + uVar7 * 4);
  }
  return 0;
}
