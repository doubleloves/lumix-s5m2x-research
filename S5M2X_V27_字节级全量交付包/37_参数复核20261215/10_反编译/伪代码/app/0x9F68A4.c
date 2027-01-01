
xunknown8 F_9F68A4(void)

{
  int8 iVar1;
  int4 iVar2;
  code *pcVar3;
  int8 unaff_x19;
  xunknown4 unaff_w20;
  xunknown4 unaff_w21;
  xunknown8 xVar4;
  
  iVar1 = iRam000000011d42cb78 + unaff_x19 * 0x8000;
  *(uint4 *)(iVar1 + 0x200088) = *(uint4 *)(iVar1 + 0x200088) & 0xfffffffe;
  iVar2 = func_0x00011dab5850(unaff_w20,unaff_w21,5);
  if (iVar2 == 0) {
    xVar4 = 0;
    *(uint4 *)(iVar1 + 0x200088) = *(uint4 *)(iVar1 + 0x200088) | 1;
  }
  else if ((((*puRam000000011d42c9a0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) == 0)) ||
          (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 == (code *)0x0)) {
    xVar4 = 2;
  }
  else {
    (*pcVar3)(xRam000000011d42ca78,0x204b,xRam000000011d42c9c0,xRam000000011d42cb70,0x204b,xRam000000011d42c9b0,iVar2)
    ;
    xVar4 = 2;
  }
  return xVar4;
}
