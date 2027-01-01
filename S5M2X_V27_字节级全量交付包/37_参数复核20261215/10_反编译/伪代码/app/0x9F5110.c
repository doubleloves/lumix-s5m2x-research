
xunknown8 F_9F5110(void)

{
  int8 iVar1;
  int4 iVar2;
  code *pcVar3;
  xunknown8 xVar4;
  int4 unaff_w20;
  xunknown1 xStack0000000000000078;
  xunknown8 in_stack_00000080;
  xunknown8 xStack0000000000000088;
  
  func_0x00011ca37254(*(xunknown4 *)(iRam000000011d42cae8 + (int8)unaff_w20 * 4),&xStack0000000000000078);
  if (in_stack_00000080._4_4_ == 0xf) {
    iVar2 = func_0x00011dab52f0(unaff_w20,&xStack0000000000000088);
    if (iVar2 != 0) {
      if ((*puRam000000011d42c9a0 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar3 = (code *)func_0x00011ca368dc();
      if (pcVar3 == (code *)0x0) {
        return 2;
      }
      (*pcVar3)(xRam000000011d42ca78,0x203c,xRam000000011d42c9c0,xRam000000011d42cb70,0x203c,xRam000000011d42c9b0,
                iVar2);
      return 2;
    }
    if ((xStack0000000000000088._4_4_ == 1) && ((int4)xStack0000000000000088 == 1)) {
      iVar2 = func_0x00011dab6140(unaff_w20,0);
      if (iVar2 == 0) {
        iVar1 = iRam000000011d42cb78 + (int8)unaff_w20 * 0x8000;
        *(uint4 *)(iVar1 + 0x200088) = *(uint4 *)(iVar1 + 0x200088) & 0xfffffffe;
        iVar2 = func_0x00011dab5850(unaff_w20,1,5);
        if (iVar2 == 0) {
          *(uint4 *)(iVar1 + 0x200088) = *(uint4 *)(iVar1 + 0x200088) | 1;
          return 0;
        }
        if ((*puRam000000011d42c9a0 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar3 = (code *)func_0x00011ca368dc();
        if (pcVar3 == (code *)0x0) {
          return 2;
        }
        xVar4 = 0x204b;
      }
      else {
        if ((((*puRam000000011d42c9a0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) == 0)) ||
           (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 == (code *)0x0)) {
          return 2;
        }
        xVar4 = 0x2043;
      }
      (*pcVar3)(xRam000000011d42ca78,xVar4,xRam000000011d42c9c0,xRam000000011d42cb70,xVar4,xRam000000011d42c9b0,iVar2)
      ;
      return 2;
    }
  }
  return 0;
}
