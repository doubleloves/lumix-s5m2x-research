
/* WARNING: Removing unreachable block (ram,0x00011d17f304) */
/* WARNING: Removing unreachable block (ram,0x00011d17f310) */
/* WARNING: Removing unreachable block (ram,0x00011d17f324) */
/* WARNING: Removing unreachable block (ram,0x00011d17f3f8) */
/* WARNING: Removing unreachable block (ram,0x00011d17f338) */
/* WARNING: Removing unreachable block (ram,0x00011d17f344) */

xunknown8 F_749360(void)

{
  xunknown1 *pxVar1;
  int4 iVar2;
  int8 unaff_x20;
  xunknown4 unaff_w21;
  int4 unaff_w22;
  xunknown8 xVar3;
  uint8 in_stack_00000030;
  
  iVar2 = func_0x00011ca369ac(unaff_w21);
  xVar3 = *(xunknown8 *)(unaff_x20 + 0x430);
  func_0x00011d3c1460(iVar2 == 0,(int8)iVar2,xVar3,0x5bd);
  pxVar1 = pxRam000000011d17f448;
  if (unaff_w22 == 0) {
    pxRam000000011d17f448[2] = in_stack_00000030._4_1_ & 1;
    pxVar1[1] = (in_stack_00000030 & 0x400000000) == 0;
  }
  else {
    pxRam000000011d17f448[2] = 0;
    pxVar1[1] = 0;
    func_0x00011d3c1450(0,xRam000000011d17f450,xVar3,0x5dc);
  }
  *pxRam000000011d17f448 = 0;
  func_0x00011d3c1450(0,xRam000000011d17f458,*(xunknown8 *)(unaff_x20 + 0x430),0x5f4);
  return 1;
}
