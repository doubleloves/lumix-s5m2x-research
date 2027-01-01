
/* WARNING: Possible PIC construction at 0x00011d026f44: Changing call to branch */

void F_5F0F10(void)

{
  char cVar1;
  char cVar2;
  uint1 uVar3;
  char cVar4;
  uint1 uVar5;
  int8 iVar6;
  char cVar7;
  xunknown8 xVar8;
  xunknown8 unaff_x19;
  xunknown8 unaff_x20;
  xunknown8 unaff_x21;
  xunknown8 unaff_x22;
  xunknown8 unaff_x23;
  xunknown8 unaff_x24;
  xunknown8 unaff_x25;
  xunknown8 unaff_x26;
  xunknown8 unaff_x27;
  xunknown8 unaff_x30;
  char acStack_14 [4];
  
  if (*(char *)(iRam000000011d026fa0 + 0xfcb4) == '\0') {
    *(xunknown1 *)(iRam000000011d026fa0 + 0xfcb4) = 1;
    *(xunknown1 *)(iRam000000011d026fa8 + 0x5ae8) = 1;
    func_0x00011cf94990();
    unaff_x30 = 0x11d026f48;
    register0x00000008 = (BADSPACEBASE *)(acStack_14 + 4);
    unaff_x19 = 0x11d026000;
  }
  else {
    func_0x00011cf83110();
    cVar7 = func_0x00011d39ad20();
    iVar6 = iRam000000011d026fa0;
    if (cVar7 == '\0') {
      *(uint1 *)(iRam000000011d026fa0 + 0xfacd) = *(uint1 *)(iRam000000011d026fa0 + 0xfacd) & 0xfe;
      *(uint1 *)(iRam000000011d026fa8 + 0x5901) = *(uint1 *)(iRam000000011d026fa8 + 0x5901) & 0xfe;
      *(uint1 *)(iVar6 + 0x10508) = *(uint1 *)(iVar6 + 0x10508) & 0xef;
    }
  }
  *(xunknown8 *)((int8)register0x00000008 + -0x60) = unaff_x19;
  *(xunknown8 *)((int8)register0x00000008 + -0x58) = unaff_x20;
  *(xunknown8 *)((int8)register0x00000008 + -0x50) = unaff_x21;
  *(xunknown8 *)((int8)register0x00000008 + -0x48) = unaff_x22;
  *(xunknown8 *)((int8)register0x00000008 + -0x40) = unaff_x23;
  *(xunknown8 *)((int8)register0x00000008 + -0x38) = unaff_x24;
  *(xunknown8 *)((int8)register0x00000008 + -0x30) = unaff_x25;
  *(xunknown8 *)((int8)register0x00000008 + -0x28) = unaff_x26;
  *(xunknown8 *)((int8)register0x00000008 + -0x20) = unaff_x27;
  *(xunknown8 *)((int8)register0x00000008 + -0x18) = unaff_x30;
  func_0x00011cff93f0((xunknown1 *)((int8)register0x00000008 + -4),0,0);
  if ((((*pcRam000000011d022dd8 != *(char *)((int8)register0x00000008 + -4)) ||
       (pcRam000000011d022dd8[1] != *(char *)((int8)register0x00000008 + -3))) ||
      (pcRam000000011d022dd8[2] != *(char *)((int8)register0x00000008 + -2))) ||
     (pcRam000000011d022dd8[3] != *(char *)((int8)register0x00000008 + -1))) {
    func_0x00011d033740((xunknown1 *)((int8)register0x00000008 + -4),0);
    *(xunknown4 *)pcRam000000011d022dd8 = *(xunknown4 *)((int8)register0x00000008 + -4);
  }
  iVar6 = iRam000000011d022de0;
  cVar7 = *(char *)(iRam000000011d022de0 + 0x5a0e);
  cVar1 = *(char *)(iRam000000011d022de0 + 0x5ad6);
  cVar2 = *(char *)(iRam000000011d022de0 + 0x5aa7);
  uVar3 = *(uint1 *)(iRam000000011d022de0 + 0x58fe);
  cVar4 = *(char *)(iRam000000011d022de0 + 0xe0c);
  uVar5 = *(uint1 *)(iRam000000011d022de0 + 0x590a);
  func_0x00011d01e810((xunknown1 *)((int8)register0x00000008 + -4),0);
  func_0x00011d01bf50();
  if (((*(char *)(iVar6 + 0x5a0e) != cVar7) || (*(char *)(iVar6 + 0x5aa7) != cVar2)) ||
     (((*(uint1 *)(iVar6 + 0x58fe) >> 2 & 1) != (uVar3 >> 2 & 1) ||
      ((*(uint1 *)(iVar6 + 0x58fe) >> 3 & 1) != (uVar3 >> 3 & 1))))) {
    func_0x00011d0ad5b0();
    func_0x00011d0b0640(7);
  }
  if ((((*(uint1 *)(iRam000000011d022de0 + 0x590a) >> 5 & 1) == (uVar5 >> 5 & 1)) ||
      ((*(uint1 *)(iRam000000011d022de0 + 0x590a) >> 5 & 1) != 0)) ||
     (*(char *)(iRam000000011d022de0 + 0x13dc) == '\0')) {
    uVar3 = *(uint1 *)(iRam000000011d022de0 + 0x5903);
    iVar6 = iRam000000011d022de0;
  }
  else {
    func_0x00011cf816c0();
    uVar3 = *(uint1 *)(iRam000000011d022de0 + 0x5903);
    iVar6 = iRam000000011d022de0;
  }
  iRam000000011d022de0 = iVar6;
  if ((((uVar3 & 1) != 0) && (cVar7 = func_0x00011d06c330(), cVar7 != '\0')) && (0x95 < *(uint2 *)(iVar6 + 0x5a92))) {
    func_0x00011d066d10(1,0xffffffff);
  }
  if (*(char *)(iRam000000011d022de0 + 0x5ad6) != cVar1) {
    func_0x00011d066d10(2,0xffffffff);
    func_0x00011d0b0640(7);
  }
  if (*(char *)(iRam000000011d022de0 + 0xe0c) != cVar4) {
    func_0x00011cfad140();
  }
  if ((*(char *)(iRam000000011d022de0 + 0x5e0c) == '\x01') && (cVar7 = func_0x00011d0ad930(), cVar7 != '\0')) {
    func_0x00011d0b0640(7);
  }
  func_0x00011d28f910();
  func_0x00011d01bec0();
  xVar8 = func_0x00011d06f230();
  func_0x00011cf8ceb0(xVar8,0);
  return;
}
