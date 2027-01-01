
uint4 F_A6EF30(void)

{
  int4 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  code *pcVar5;
  uint4 uVar6;
  uint8 unaff_x19;
  int8 unaff_x26;
  uint8 unaff_x27;
  xunknown4 unaff_w28;
  
  uVar6 = 0;
  iVar1 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d4a77f8 + (unaff_x19 & 0xffffffff) * 4),0xffffffff);
  if (iVar1 != 0) {
    if ((((*puRam000000011d4a7658 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7660 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d4a7800,0x267,xRam000000011d4a7678,xRam000000011d4a7670,0x267,xRam000000011d4a7668,
                unaff_x27 & 0xffffffff,0x14);
    }
    uVar6 = 1;
  }
  uVar2 = func_0x00011d49cff0(unaff_w28,0);
  uVar3 = func_0x00011d49d320(unaff_w28,2);
  uVar4 = func_0x00011d49d710(unaff_w28,2);
  uVar6 = uVar4 | uVar3 | uVar2 | uVar6;
  if (*(int4 *)(*(int8 *)(unaff_x26 + 0x650) + unaff_x27 * 0x2d0 + 0x7c) == 7) {
    uVar2 = func_0x00011d49c300(unaff_w28);
    uVar6 = uVar6 | uVar2;
  }
  uVar3 = func_0x00011d49c4d0(unaff_w28,0);
  uVar2 = func_0x00011d49ed50(unaff_w28);
  uVar2 = uVar3 | uVar6 | uVar2;
  func_0x00011d40ba20(unaff_w28,0);
  iVar1 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d4a77f8 + (unaff_x19 & 0xffffffff) * 4));
  if (iVar1 != 0) {
    if ((((*puRam000000011d4a7658 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7660 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d4a7868,0x28b,xRam000000011d4a7678,xRam000000011d4a7670,0x28b,xRam000000011d4a7668,
                unaff_w28,0x14);
    }
    uVar2 = uVar2 | 1;
  }
  return uVar2;
}
