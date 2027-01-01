
void F_5F0400(int4 param_1)

{
  char cVar1;
  char cVar2;
  uint1 uVar3;
  char cVar4;
  uint1 uVar5;
  int8 iVar6;
  int8 iVar7;
  char cVar8;
  xunknown8 xVar9;
  xunknown8 unaff_x30;
  xunknown1 axStack_c8 [128];
  
  iVar6 = iRam000000011d026470;
  *(char *)(iRam000000011d026470 + 0xfcb4) = (char)param_1;
  iVar7 = iRam000000011d026478;
  *(char *)(iRam000000011d026478 + 0x5ae8) = (char)param_1;
  func_0x00011cf94990();
  if ((param_1 == 3) && (uVar3 = *(uint1 *)(iVar6 + 0xfadc), (uVar3 >> 2 & 1) != 0)) {
    *(uint1 *)(iVar6 + 0xfadc) = uVar3 & 0xfb;
    *(uint1 *)(iVar7 + 0x5910) = *(uint1 *)(iVar7 + 0x5910) & 0xfb;
  }
  func_0x00011cff93f0(axStack_c8 + 0xc4,0,0);
  if ((((*pcRam000000011d022dd8 != (char)((uint8)unaff_x30 >> 0x20)) ||
       (pcRam000000011d022dd8[1] != (char)((uint8)unaff_x30 >> 0x28))) ||
      (pcRam000000011d022dd8[2] != (char)((uint8)unaff_x30 >> 0x30))) ||
     (pcRam000000011d022dd8[3] != (char)((uint8)unaff_x30 >> 0x38))) {
    func_0x00011d033740(axStack_c8 + 0xc4,0);
    *(int4 *)pcRam000000011d022dd8 = (int4)((uint8)unaff_x30 >> 0x20);
  }
  iVar6 = iRam000000011d022de0;
  cVar8 = *(char *)(iRam000000011d022de0 + 0x5a0e);
  cVar1 = *(char *)(iRam000000011d022de0 + 0x5ad6);
  cVar2 = *(char *)(iRam000000011d022de0 + 0x5aa7);
  uVar3 = *(uint1 *)(iRam000000011d022de0 + 0x58fe);
  cVar4 = *(char *)(iRam000000011d022de0 + 0xe0c);
  uVar5 = *(uint1 *)(iRam000000011d022de0 + 0x590a);
  F_5E8810(axStack_c8 + 0xc4,0);
  func_0x00011d01bf50();
  if (((*(char *)(iVar6 + 0x5a0e) != cVar8) || (*(char *)(iVar6 + 0x5aa7) != cVar2)) ||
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
  if ((((uVar3 & 1) != 0) && (cVar8 = func_0x00011d06c330(), cVar8 != '\0')) && (0x95 < *(uint2 *)(iVar6 + 0x5a92))) {
    func_0x00011d066d10(1,0xffffffff);
  }
  if (*(char *)(iRam000000011d022de0 + 0x5ad6) != cVar1) {
    func_0x00011d066d10(2,0xffffffff);
    func_0x00011d0b0640(7);
  }
  if (*(char *)(iRam000000011d022de0 + 0xe0c) != cVar4) {
    func_0x00011cfad140();
  }
  if ((*(char *)(iRam000000011d022de0 + 0x5e0c) == '\x01') && (cVar8 = func_0x00011d0ad930(), cVar8 != '\0')) {
    func_0x00011d0b0640(7);
  }
  func_0x00011d28f910();
  func_0x00011d01bec0();
  xVar9 = func_0x00011d06f230();
  func_0x00011cf8ceb0(xVar9,0);
  return;
}
