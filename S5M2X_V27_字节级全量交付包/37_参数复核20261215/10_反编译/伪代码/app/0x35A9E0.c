
void F_35A9E0(void)

{
  int2 iVar1;
  int2 iVar2;
  int2 iVar3;
  uint2 uVar4;
  int2 iVar5;
  int2 iVar6;
  int8 iVar7;
  int4 iVar8;
  int4 unaff_w20;
  int8 unaff_x27;
  int4 unaff_w28;
  int4 in_stack_000000a0;
  
  iVar7 = iRam000000011cd99fe8;
  iVar3 = *(int2 *)(iRam000000011cd99fe8 + 0x340);
  uVar4 = *(uint2 *)(iRam000000011cd99fe8 + 0x342);
  iVar2 = ~uVar4 + iVar3 * 2;
  *(int2 *)(iRam000000011cd99fe8 + 0xae4) = iVar2;
  iVar6 = iVar3 + -1;
  *(int2 *)(iVar7 + 0xae6) = iVar6;
  iVar1 = uVar4 + 1;
  *(int2 *)(iVar7 + 0xeb0) = iVar1;
  *(xunknown4 *)(iVar7 + 0xae8) = 0;
  *(xunknown4 *)(iVar7 + 0xeb4) = 0;
  *(xunknown8 *)(iVar7 + 0x34c) = *(xunknown8 *)(iVar7 + 0x340);
  iVar5 = (uVar4 * 2 - iVar3) + 1;
  *(int2 *)(iVar7 + 0xeb2) = iVar5;
  if (iVar2 < unaff_w20) {
    *(int2 *)(iVar7 + 0xae4) = (int2)unaff_w20;
  }
  else if (unaff_w28 + -5 < (int4)iVar2) {
    *(int2 *)(iVar7 + 0xae4) = (int2)(unaff_w28 + -5);
  }
  iVar8 = unaff_w20 + 1;
  if ((iVar6 < iVar8) || (iVar8 = unaff_w28 + -4, iVar8 < iVar6)) {
    *(int2 *)(iRam000000011cd99fe8 + 0xae6) = (int2)iVar8;
  }
  iVar8 = unaff_w20 + 2;
  if ((iVar3 < iVar8) || (iVar8 = unaff_w28 + -3, iVar8 < iVar3)) {
    *(int2 *)(iRam000000011cd99fe8 + 0x34c) = (int2)iVar8;
  }
  iVar8 = unaff_w20 + 3;
  if (((int2)uVar4 < iVar8) || (iVar8 = unaff_w28 + -2, iVar8 < (int2)uVar4)) {
    *(int2 *)(iRam000000011cd99fe8 + 0x34e) = (int2)iVar8;
  }
  iVar8 = unaff_w20 + 4;
  if ((iVar1 < iVar8) || (iVar8 = unaff_w28 + -1, iVar8 < iVar1)) {
    *(int2 *)(iRam000000011cd99fe8 + 0xeb0) = (int2)iVar8;
  }
  if ((int4)iVar5 < unaff_w20 + 5) {
    *(int2 *)(iRam000000011cd99fe8 + 0xeb2) = (int2)(unaff_w20 + 5);
  }
  else if (unaff_w28 < iVar5) {
    *(int2 *)(iRam000000011cd99fe8 + 0xeb2) = (int2)unaff_w28;
  }
  if (*(int4 *)(*(int8 *)(unaff_x27 + 0xe50) + 0xdc) != in_stack_000000a0) {
    *pxRam000000011cd99ff0 = 0;
  }
  return;
}
