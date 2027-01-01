
/* WARNING: Removing unreachable block (ram,0x00011d4687b8) */
/* WARNING: Removing unreachable block (ram,0x00011d4687d0) */
/* WARNING: Removing unreachable block (ram,0x00011d4687d4) */
/* WARNING: Removing unreachable block (ram,0x00011d4689b8) */
/* WARNING: Removing unreachable block (ram,0x00011d4689bc) */
/* WARNING: Removing unreachable block (ram,0x00011d4689c4) */
/* WARNING: Removing unreachable block (ram,0x00011d4687e0) */
/* WARNING: Removing unreachable block (ram,0x00011d4687f0) */
/* WARNING: Removing unreachable block (ram,0x00011d46878c) */

xunknown8 F_A32F00(void)

{
  uint4 uVar1;
  uint1 uVar2;
  char cVar3;
  int8 iVar4;
  code *pcVar5;
  uint4 uVar6;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x23;
  
  uVar1 = **(uint4 **)(unaff_x23 + 0x370);
  iVar4 = *(int8 *)(unaff_x21 + 0x368) + unaff_x20 * 0x2d0;
  uVar2 = *(uint1 *)(iVar4 + 0x139);
  uVar6 = (uint4)*(uint1 *)(iVar4 + 0x138);
  if (*(char *)(*(int8 *)(unaff_x21 + 0x368) + unaff_x20 * 0x2d0 + 0x124) == '\x01') {
    cVar3 = '\0';
    if (uVar6 != 0) {
      cVar3 = (char)((uVar2 + 1) / uVar6);
    }
    *(uint1 *)(iVar4 + 0x139) = (char)(uVar2 + 1) - cVar3 * *(uint1 *)(iVar4 + 0x138);
  }
  else {
    iVar4 = *(int8 *)(unaff_x21 + 0x368) + unaff_x20 * 0x2d0;
    if (uVar6 < 3) {
      *(char *)(iVar4 + 0x139) = (char)*(xunknown4 *)(iVar4 + 8);
    }
    else {
      *(uint1 *)(iVar4 + 0x139) = uVar2 + 2 & 3;
    }
  }
  if ((((uVar1 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    iVar4 = *(int8 *)(unaff_x21 + 0x368) + unaff_x20 * 0x2d0;
    (*pcVar5)(xRam000000011d469420,xRam000000011d469418,0x10fa,xRam000000011d469380,uVar2,
              *(xunknown1 *)(iVar4 + 0x139),(int8)*(int2 *)(iVar4 + 4));
  }
  if ((((**(uint4 **)(unaff_x23 + 0x370) & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d469428,0x15b1,xRam000000011d4693a0,xRam000000011d469388,0x15b1,xRam000000011d469380,
              (int8)*(int2 *)(*(int8 *)(unaff_x21 + 0x368) + unaff_x20 * 0x2d0 + 4));
  }
  return 4;
}
