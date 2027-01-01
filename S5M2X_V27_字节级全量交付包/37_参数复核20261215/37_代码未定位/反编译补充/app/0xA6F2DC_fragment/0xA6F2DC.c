
xunknown8 F_A6F2DC(void)

{
  code *pcVar1;
  int8 unaff_x26;
  int8 unaff_x27;
  
  if ((((*puRam000000011d4a7658 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7660 >> 3 & 1) != 0)) &&
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011d4a7878,xRam000000011d4a7870,0xc80,xRam000000011d4a7668,
              (int8)*(int2 *)(*(int8 *)(unaff_x26 + 0x650) + unaff_x27 * 0x2d0 + 4));
  }
  return 0;
}
