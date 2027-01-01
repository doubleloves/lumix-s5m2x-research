
uint4 F_A6F380(void)

{
  int4 iVar1;
  int4 iVar2;
  char cVar3;
  uint4 uVar4;
  uint4 uVar5;
  int8 iVar6;
  code *pcVar7;
  int8 unaff_x26;
  int8 unaff_x27;
  xunknown4 unaff_w28;
  xunknown8 xStack00000000000000a8;
  
  iVar6 = *(int8 *)(unaff_x26 + 0x650) + unaff_x27 * 0x2d0;
  iVar1 = *(int4 *)(iVar6 + 0x134);
  iVar2 = *(int4 *)(iVar6 + 0x130);
  if ((iVar1 == iVar2) || (iVar2 == 0 && 0 < iVar1)) {
    uVar4 = func_0x00011d497c60(unaff_w28,(int8)&xStack00000000000000a8 + 7);
    if (xStack00000000000000a8._7_1_ != '\0') {
      uVar5 = func_0x00011d49f790(unaff_w28);
      uVar4 = uVar4 | uVar5;
      iVar6 = *(int8 *)(unaff_x26 + 0x650) + unaff_x27 * 0x2d0;
      cVar3 = func_0x00011d415610(*(xunknown2 *)(iVar6 + 0x50));
      if ((((cVar3 == '\0') && ((*puRam000000011d4a7658 >> 2 & 1) != 0)) &&
          ((*(uint2 *)*pxRam000000011d4a7660 >> 3 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d4a77c8,xRam000000011d4a77c0,0xc91,xRam000000011d4a7668,(int8)*(int2 *)(iVar6 + 4));
      }
    }
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}
