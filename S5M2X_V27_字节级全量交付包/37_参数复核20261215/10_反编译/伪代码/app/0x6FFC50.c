
void F_6FFC50(xunknown8 *param_1)

{
  uint4 uVar1;
  char cVar2;
  uint2 uVar3;
  int8 iVar4;
  xunknown8 *pxVar5;
  uint2 *puVar6;
  uint8 uVar7;
  xunknown8 xVar8;
  int4 aiStack_14 [5];
  
  pxVar5 = pxRam000000011d135da8;
  xVar8 = *param_1;
  *(xunknown2 *)(pxRam000000011d135da8 + 1) = *(xunknown2 *)(param_1 + 1);
  *(xunknown2 *)((int8)pxVar5 + 10) = *(xunknown2 *)((int8)param_1 + 10);
  puVar6 = (uint2 *)param_1[2];
  *pxVar5 = xVar8;
  uVar3 = *puVar6;
  *(uint2 *)((int8)pxVar5 + 0x1ec) = uVar3;
  *(xunknown4 *)(pxVar5 + 0x3e) = *(xunknown4 *)(param_1 + 3);
  cVar2 = *(char *)((int8)param_1 + 0x1c);
  *(char *)((int8)pxVar5 + 500) = cVar2;
  *(xunknown1 *)((int8)pxVar5 + 0x1f5) = *(xunknown1 *)((int8)param_1 + 0x1d);
  pxVar5[0x3f] = param_1[4];
  if (uVar3 != 0) {
    uVar7 = 0;
    do {
      iVar4 = uVar7 * 0x10;
      uVar1 = (int4)uVar7 + 1;
      uVar7 = (uint8)uVar1;
      *(char *)((int8)pxVar5 + 0xc) = (char)*(xunknown4 *)(param_1[2] + iVar4 + 4);
      *(xunknown2 *)((int8)pxVar5 + 0xe) = *(xunknown2 *)(param_1[2] + iVar4 + 8);
      *(xunknown2 *)(pxVar5 + 2) = *(xunknown2 *)(param_1[2] + iVar4 + 10);
      *(xunknown2 *)((int8)pxVar5 + 0x12) = *(xunknown2 *)(param_1[2] + iVar4 + 0xc);
      *(xunknown2 *)((int8)pxVar5 + 0x14) = *(xunknown2 *)(param_1[2] + iVar4 + 0xe);
      *(char *)((int8)pxVar5 + 0x16) = (char)*(xunknown2 *)(param_1[2] + iVar4 + 0x10);
      pxVar5 = (xunknown8 *)((int8)pxVar5 + 0xc);
    } while (uVar1 != uVar3);
  }
  iVar4 = iRam000000011d135db0;
  pxVar5 = pxRam000000011d135da8;
  func_0x00011ca370a4(iRam000000011d135db0,pxRam000000011d135da8,0x204);
  if ((cVar2 == '\0') && (func_0x00011d1354a0(2,aiStack_14), aiStack_14[0] != 0)) {
    *(xunknown1 *)((int8)pxVar5 + 500) = 1;
    *(xunknown1 *)(iVar4 + 500) = 1;
    *(xunknown1 *)(pxRam000000011d135da8 + 0x40) = 1;
    return;
  }
  *(xunknown1 *)(pxRam000000011d135da8 + 0x40) = 1;
  return;
}
