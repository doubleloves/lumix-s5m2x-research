
void F_7A7BB0(void)

{
  uint1 uVar1;
  uint2 uVar2;
  int8 iVar3;
  int4 iVar4;
  int8 iVar5;
  int8 iVar6;
  
  iVar6 = iRam000000011d1ddd28;
  *(xunknown2 *)(iRam000000011d1ddd30 + 0x7c) = *(xunknown2 *)(*(int8 *)(iRam000000011d1ddd28 + 0x10) + 4);
  iVar4 = F_7A0410();
  *piRam000000011d1ddd38 = iVar4;
  if (iVar4 == 0) {
    iVar6 = *(int8 *)(iVar6 + 0x10);
    *pxRam000000011d1ddd40 = 0;
    *(uint1 *)(iVar6 + 0x44) = *(uint1 *)(iVar6 + 0x44) & 0xef;
  }
  else if ((*(uint1 *)(*(int8 *)(iVar6 + 0x10) + 0x44) >> 5 & 1) == 0) {
    *pxRam000000011d1ddd40 = 0;
  }
  else {
    *pxRam000000011d1ddd40 = 1;
  }
  uVar2 = *(uint2 *)(iRam000000011d1ddd48 + 0xac20);
  if ((uVar2 >> 2 & 1) != 0) {
    *pxRam000000011d1ddd40 = 1;
  }
  if ((uVar2 >> 1 & 1) != 0) {
    *pxRam000000011d1ddd40 = 0;
  }
  func_0x00011d1b6d70();
  if (*(int2 *)(iRam000000011d1ddd30 + 0x7c) == 0x2004) {
    func_0x00011cb3ba30();
  }
  iVar6 = iRam000000011d1ddd50;
  *(xunknown2 *)(*(int8 *)(iRam000000011d1ddd50 + 0xb60) + 2) = 0;
  if (*piRam000000011d1ddd38 == 0) {
    iVar6 = *(int8 *)(iVar6 + 0xb60);
    *(uint1 *)(iVar6 + 2) = *(uint1 *)(iVar6 + 2) | 8;
    iVar5 = *(int8 *)(iRam000000011d1ddd28 + 0x10);
  }
  else {
    iVar5 = *(int8 *)(iRam000000011d1ddd28 + 0x10);
    *(xunknown1 *)(iVar5 + 0x128) = *(xunknown1 *)(iRam000000011d1ddd30 + 900);
    *(xunknown2 *)(iVar6 + 0xbb4) = *(xunknown2 *)(iVar5 + 0x10a);
  }
  iVar3 = iRam000000011d1ddd50;
  *(uint1 *)(*(int8 *)(iRam000000011d1ddd50 + 0xb60) + 2) =
       *(uint1 *)(*(int8 *)(iRam000000011d1ddd50 + 0xb60) + 2) & 0xfe | *(uint1 *)(iVar5 + 0x44) >> 4 & 1;
  iVar6 = iRam000000011d1ddd28;
  uVar1 = *(uint1 *)(*(int8 *)(iVar3 + 0xb60) + 2);
  *(uint1 *)(*(int8 *)(iVar3 + 0xb60) + 2) =
       uVar1 & 0xfc | uVar1 & 1 | (*(uint1 *)(*(int8 *)(iRam000000011d1ddd28 + 0x10) + 0x45) >> 1 & 1) << 1;
  if ((*(uint1 *)(*(int8 *)(iVar6 + 0x10) + 0x47) >> 6 & 1) == 0) {
    *(xunknown4 *)(*(int8 *)(iVar6 + 0x10) + 0x120) = 0;
  }
  return;
}
