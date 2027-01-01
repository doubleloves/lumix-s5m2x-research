
/* WARNING: Possible PIC construction at 0x00011cc38ba4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011cc3878c) */

uint8 F_203D60(void)

{
  xunknown1 xVar1;
  char cVar2;
  char cVar3;
  uint1 uVar4;
  char cVar5;
  uint1 uVar6;
  uint2 uVar7;
  int8 iVar8;
  int8 iVar9;
  xunknown1 *pxVar10;
  xunknown1 xVar11;
  char cVar12;
  xunknown2 xVar13;
  xunknown8 xVar14;
  uint8 uVar15;
  int8 unaff_x19;
  xunknown8 unaff_x20;
  xunknown8 unaff_x21;
  xunknown8 unaff_x22;
  xunknown8 unaff_x30;
  xunknown1 axStack_18 [8];
  
  iVar9 = iRam000000011cc39e08;
  iVar8 = iRam000000011cc38bf8;
  pxVar10 = axStack_18 + 8;
  if (*(char *)(iRam000000011cc39e08 + 0x4be2) == '\x02') {
    uVar7 = *(uint2 *)(iRam000000011cc38bf8 + 0x4bda);
    if (uVar7 == 0x1df) {
      func_0x00011ccd7ff0(*(xunknown1 *)(iRam000000011cc38bf8 + 0x63b9));
      goto code_r0x00011d035800;
    }
    if (uVar7 < 0x1e0) {
      if (uVar7 == 0x1de) {
        func_0x00011ccd7ff0(*(xunknown1 *)(iRam000000011cc38bf8 + 0x63a6));
      }
      goto code_r0x00011d035800;
    }
    if (uVar7 == 0x1f5) {
      func_0x00011ccd7ff0(*(xunknown1 *)(iRam000000011cc38bf8 + 0x63a5));
      goto code_r0x00011d035800;
    }
    if (uVar7 != 0x1f9) goto code_r0x00011d035800;
    func_0x00011ccd80a0(xRam000000011cc38c00,2);
    unaff_x19 = iVar8 + 0x6000;
    xVar1 = *(xunknown1 *)(iVar8 + 0x6998);
    unaff_x30 = 0x11cc38ba8;
    xVar14 = xRam000000011cc38c08;
  }
  else {
    uVar7 = *(uint2 *)(iRam000000011cc39e08 + 0x4bda);
    if (uVar7 == 0x1df) {
      xVar1 = (xunknown1)*(xunknown2 *)(iRam000000011cc39e08 + 0x4bdc);
      *(xunknown1 *)(iRam000000011d024348 + 0x10585) = xVar1;
      *(xunknown1 *)(iRam000000011d024350 + 0x63b9) = xVar1;
      func_0x00011cff93f0(axStack_18 + 0x14,0,0);
      if ((((*pcRam000000011d022dd8 != (char)((uint8)unaff_x30 >> 0x20)) ||
           (pcRam000000011d022dd8[1] != (char)((uint8)unaff_x30 >> 0x28))) ||
          (pcRam000000011d022dd8[2] != (char)((uint8)unaff_x30 >> 0x30))) ||
         (pcRam000000011d022dd8[3] != (char)((uint8)unaff_x30 >> 0x38))) {
        func_0x00011d033740(axStack_18 + 0x14,0);
        *(int4 *)pcRam000000011d022dd8 = (int4)((uint8)unaff_x30 >> 0x20);
      }
      iVar8 = iRam000000011d022de0;
      cVar12 = *(char *)(iRam000000011d022de0 + 0x5a0e);
      cVar2 = *(char *)(iRam000000011d022de0 + 0x5ad6);
      cVar3 = *(char *)(iRam000000011d022de0 + 0x5aa7);
      uVar4 = *(uint1 *)(iRam000000011d022de0 + 0x58fe);
      cVar5 = *(char *)(iRam000000011d022de0 + 0xe0c);
      uVar6 = *(uint1 *)(iRam000000011d022de0 + 0x590a);
      func_0x00011d01e810(axStack_18 + 0x14,0);
      func_0x00011d01bf50();
      if (((*(char *)(iVar8 + 0x5a0e) != cVar12) || (*(char *)(iVar8 + 0x5aa7) != cVar3)) ||
         (((*(uint1 *)(iVar8 + 0x58fe) >> 2 & 1) != (uVar4 >> 2 & 1) ||
          ((*(uint1 *)(iVar8 + 0x58fe) >> 3 & 1) != (uVar4 >> 3 & 1))))) {
        func_0x00011d0ad5b0();
        func_0x00011d0b0640(7);
      }
      if ((((*(uint1 *)(iRam000000011d022de0 + 0x590a) >> 5 & 1) == (uVar6 >> 5 & 1)) ||
          ((*(uint1 *)(iRam000000011d022de0 + 0x590a) >> 5 & 1) != 0)) ||
         (*(char *)(iRam000000011d022de0 + 0x13dc) == '\0')) {
        uVar4 = *(uint1 *)(iRam000000011d022de0 + 0x5903);
        iVar8 = iRam000000011d022de0;
      }
      else {
        func_0x00011cf816c0();
        uVar4 = *(uint1 *)(iRam000000011d022de0 + 0x5903);
        iVar8 = iRam000000011d022de0;
      }
      iRam000000011d022de0 = iVar8;
      if ((((uVar4 & 1) != 0) && (cVar12 = func_0x00011d06c330(), cVar12 != '\0')) &&
         (0x95 < *(uint2 *)(iVar8 + 0x5a92))) {
        func_0x00011d066d10(1,0xffffffff);
      }
      if (*(char *)(iRam000000011d022de0 + 0x5ad6) != cVar2) {
        func_0x00011d066d10(2,0xffffffff);
        func_0x00011d0b0640(7);
      }
      if (*(char *)(iRam000000011d022de0 + 0xe0c) != cVar5) {
        func_0x00011cfad140();
      }
      if ((*(char *)(iRam000000011d022de0 + 0x5e0c) == '\x01') && (cVar12 = func_0x00011d0ad930(), cVar12 != '\0')) {
        func_0x00011d0b0640(7);
      }
      func_0x00011d28f910();
      func_0x00011d01bec0();
      xVar14 = func_0x00011d06f230();
      uVar15 = func_0x00011cf8ceb0(xVar14,0);
      return uVar15;
    }
    if (uVar7 < 0x1e0) {
      if (uVar7 != 0x1de) {
        return iRam000000011cc39e08 + 0x4000;
      }
      xVar1 = (xunknown1)*(xunknown2 *)(iRam000000011cc39e08 + 0x4bdc);
      *(xunknown1 *)(iRam000000011d002708 + 0x10572) = xVar1;
      iVar8 = iRam000000011d002710;
      *(xunknown1 *)(iRam000000011d002710 + 0x63a6) = xVar1;
      uVar15 = func_0x00011cf9b040();
      if ((uVar15 & 0xff) == 0) {
        return uVar15;
      }
      return (uint8)*(uint1 *)(iVar8 + 0x63a6);
    }
    if (uVar7 == 0x1f5) {
      uVar7 = *(uint2 *)(iRam000000011cc39e08 + 0x4bdc);
      xVar1 = (xunknown1)uVar7;
      *(xunknown1 *)(iRam000000011d0025f8 + 0x10571) = xVar1;
      *(xunknown1 *)(iRam000000011d002600 + 0x63a5) = xVar1;
      return (uint8)(uVar7 & 0xff);
    }
    if (uVar7 != 0x1f9) {
      return iRam000000011cc39e08 + 0x4000;
    }
    func_0x00011ccd80a0(xRam000000011cc39e10,2);
    xVar1 = *(xunknown1 *)(iVar9 + 0x6998);
    pxVar10 = (xunknown1 *)register0x00000008;
    xVar14 = xRam000000011cc39e18;
  }
  *(int8 *)(pxVar10 + -0x30) = unaff_x19;
  *(xunknown8 *)(pxVar10 + -0x28) = unaff_x20;
  *(xunknown8 *)(pxVar10 + -0x20) = unaff_x21;
  *(xunknown8 *)(pxVar10 + -0x18) = unaff_x22;
  *(xunknown8 *)(pxVar10 + -0x10) = unaff_x30;
  func_0x00011cb95390(0x1e);
  xVar11 = func_0x00011cfbaa70();
  *pxRam000000011cc387a0 = xVar11;
  func_0x00011ccd7e40(0x5e,xVar1,xVar14);
  func_0x00011cb8f5d0(1);
  func_0x00011ccd6500(0x5c,1);
  *pxRam000000011cc387a8 = 0;
  func_0x00011d08a170();
  xVar14 = xRam000000011cc387b0;
  func_0x00011d08b100(0xc9,xRam000000011cc387b0);
  iVar8 = iRam000000011cc387b8;
  func_0x00011ccd3db0(xVar14,0x1011,*(xunknown8 *)(iRam000000011cc387b8 + 0x4be8));
  func_0x00011ccd3db0(xVar14,0x1012,*(xunknown8 *)(iVar8 + 0x4be8));
  func_0x00011cc37c80(0x5e,1);
  iVar8 = iRam000000011cc387b8;
  xVar13 = func_0x00011ccd38b0(*(xunknown8 *)(iRam000000011cc387b8 + 0x4be8),
                               *(xunknown2 *)(iRam000000011cc387b8 + 0x4bda));
  *(xunknown2 *)(iVar8 + 0x4bda) = xVar13;
  unaff_x30 = *(xunknown8 *)(pxVar10 + -0x10);
  register0x00000008 = (BADSPACEBASE *)pxVar10;
code_r0x00011d035800:
  *(xunknown8 *)((int8)register0x00000008 + -0x10) = unaff_x30;
  cVar12 = func_0x00011d06cad0(0);
  if (((cVar12 == '\0') && (cVar12 = func_0x00011d04cb50(), cVar12 == '\0')) ||
     ((cVar12 = func_0x00011cb8e9d0(), cVar12 == '\0' &&
      ((*(char *)(iRam000000011d035890 + 0x121b) != '\x01' && (*(char *)(iRam000000011d035890 + 0x1260) != '\x01')))))
     ) {
    uVar15 = 1;
    *pxRam000000011d035898 = 1;
    *pxRam000000011d0358a0 = 1;
  }
  else {
    uVar15 = func_0x00011d03f870();
    if ((uVar15 & 0xff) == 0) {
      *pxRam000000011d035790 = 0xff;
      *pxRam000000011d035798 = 0xff;
      return 0xff;
    }
  }
  return uVar15;
}
