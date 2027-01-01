
void F_288A70(int8 param_1,int8 param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  int4 iVar4;
  int4 iVar5;
  uint2 uVar6;
  xunknown2 *pxVar7;
  xunknown2 *pxVar8;
  xunknown2 *pxVar9;
  int8 iVar10;
  
  *(int8 *)(param_1 + 8) = param_2;
  pxVar7 = (xunknown2 *)(param_2 + 8);
  pxVar9 = (xunknown2 *)(param_1 + 0x94);
  do {
    pxVar8 = pxVar7 + 1;
    *pxVar9 = *pxVar7;
    pxVar7 = pxVar8;
    pxVar9 = pxVar9 + 1;
  } while (pxVar8 != (xunknown2 *)(param_2 + 0x18));
  *(uint4 *)(param_1 + 0x10) = (uint4)*(uint2 *)(param_2 + 0x18);
  *(uint4 *)(param_1 + 0x14) = (uint4)*(uint2 *)(param_2 + 0x1a);
  *(uint4 *)(param_1 + 0x18) = (uint4)*(uint2 *)(param_2 + 0x1c);
  *(xunknown4 *)(param_1 + 0x1c) = *(xunknown4 *)(param_2 + 0x1e);
  *(xunknown4 *)(param_1 + 0x20) = *(xunknown4 *)(param_2 + 0x22);
  *(xunknown4 *)(param_1 + 0x24) = *(xunknown4 *)(param_2 + 0x26);
  *(xunknown4 *)(param_1 + 0x28) = *(xunknown4 *)(param_2 + 0x2a);
  iVar4 = *(int4 *)(param_2 + 0x2e);
  *(int4 *)(param_1 + 0x2c) = iVar4;
  *(xunknown4 *)(param_1 + 0x30) = *(xunknown4 *)(param_2 + 0x32);
  *(uint4 *)(param_1 + 0x34) = (uint4)*(uint2 *)(param_2 + 0x36);
  uVar6 = *(uint2 *)(param_2 + 0x38);
  *(uint4 *)(param_1 + 0x38) = (uint4)uVar6;
  if (*(int4 *)(param_2 + 0x4c) == 0x72747364) {
    iVar5 = *(int4 *)(param_2 + 0x50);
    *(int4 *)(param_1 + 0x840) = iVar5;
    iVar1 = param_2 + iVar5;
    if (iVar1 != 0) {
      uVar3 = (uint4)CONCAT11(*(xunknown1 *)(iVar1 + 1),*(xunknown1 *)(param_2 + iVar5));
      *(uint4 *)(param_1 + 0x848) = uVar3;
      *(int8 *)(param_1 + 0x850) = iVar1 + 2;
      *(uint8 *)(param_1 + 0x858) = iVar1 + 2 + (uint8)(uVar3 + 1) * 4;
      goto joined_r0x00011f03ec98;
    }
  }
  else {
    *(xunknown4 *)(param_1 + 0x840) = 0;
  }
  *(xunknown4 *)(param_1 + 0x848) = 0;
  *(xunknown8 *)(param_1 + 0x850) = 0;
  *(xunknown8 *)(param_1 + 0x858) = 0;
joined_r0x00011f03ec98:
  if (uVar6 == 0x101) {
    iVar10 = *(int8 *)(param_1 + 8);
    iVar2 = iVar10 + iVar4;
    iVar1 = iVar10 + (iVar4 + 4);
    *(uint4 *)(param_1 + 0x18) =
         (uint4)*(uint1 *)(iVar2 + 2) << 0x10 | (uint4)*(uint1 *)(iVar2 + 3) << 0x18 |
         (uint4)CONCAT11(*(xunknown1 *)(iVar2 + 1),*(xunknown1 *)(iVar10 + iVar4));
    *(uint4 *)(param_1 + 0x3c) =
         ((uint4)*(uint1 *)(iVar1 + 2) << 0x10 | (uint4)*(uint1 *)(iVar1 + 3) << 0x18 |
         (uint4)CONCAT11(*(xunknown1 *)(iVar1 + 1),*(xunknown1 *)(iVar2 + 4))) + iVar4;
    *(uint2 *)(param_1 + 0x40) = CONCAT11(*(xunknown1 *)(iVar10 + (iVar4 + 8) + 1),*(xunknown1 *)(iVar2 + 8));
    *(uint2 *)(param_1 + 0x42) = CONCAT11(*(xunknown1 *)(iVar10 + (iVar4 + 10) + 1),*(xunknown1 *)(iVar2 + 10));
    *(int4 *)(param_1 + 0x44) = iVar4 + 0xc;
    *(xunknown4 *)(param_1 + 0x48) = 0xffffffff;
    return;
  }
  *(xunknown2 *)(param_1 + 0x40) = 0xffff;
  if (*(int4 *)(param_1 + 0x18) == 0) {
    iVar1 = *(int8 *)(param_1 + 8) + (int8)iVar4;
    *(uint4 *)(param_1 + 0x18) =
         (uint4)*(uint1 *)(iVar1 + 2) << 0x10 | (uint4)*(uint1 *)(iVar1 + 3) << 0x18 |
         (uint4)CONCAT11(*(xunknown1 *)(iVar1 + 1),*(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)iVar4));
    *(int4 *)(param_1 + 0x3c) = iVar4 + 4;
    return;
  }
  *(int4 *)(param_1 + 0x3c) = iVar4;
  return;
}
