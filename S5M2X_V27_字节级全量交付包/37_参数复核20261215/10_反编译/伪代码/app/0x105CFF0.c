
int4 F_105CFF0(void)

{
  int8 iVar1;
  uint2 uVar2;
  int4 iVar3;
  code *pcVar4;
  uint4 *unaff_x19;
  xunknown8 *pxVar5;
  uint4 unaff_w21;
  
  if (unaff_x19[6] < 0x20 || (unaff_x19[6] & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
      return 0x6000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011da93208,0x3c7,xRam000000011da931b8);
    }
    pxVar5 = pxRam000000011da931a8;
    if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
      return 0x6000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011da93210,0x3c8,xRam000000011da931b8,unaff_x19[6]);
      uVar2 = *(uint2 *)*pxVar5;
      goto code_r0x00011da92ce8;
    }
  }
  else {
    if ((unaff_x19[7] < 2 || (unaff_x19[7] & 1) != 0) && ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) != 0)) {
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011da93218,0x3cc,xRam000000011da931b8);
      }
      if (((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) != 0) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011da93220,0x3cd,xRam000000011da931b8,unaff_x19[7]);
      }
    }
    if ((unaff_x19[8] & 1) == 0) {
      iVar3 = func_0x00011da9d290();
      if (iVar3 == 0) {
        iVar1 = iRam000000011da93240 + (uint8)unaff_w21 * 0x4000;
        *(uint4 *)(iVar1 + 0x270) = *unaff_x19 & 0xffff;
        *(uint4 *)(iVar1 + 0x208) = unaff_x19[1] & 0xffff | (unaff_x19[2] & 0x3fff) << 0x10;
        *(uint4 *)(iVar1 + 0x250) = unaff_x19[3];
        *(uint4 *)(iVar1 + 0x254) = unaff_x19[4];
        *(uint4 *)(iVar1 + 0x274) = unaff_x19[5] & 0xffff;
        *(uint4 *)(iVar1 + 0x2c0) = unaff_x19[6] & 0xffff | (unaff_x19[7] & 0x3fff) << 0x10;
        *(uint4 *)(iVar1 + 0x2c4) = unaff_x19[8] & 0xffff | (unaff_x19[9] & 0x3fff) << 0x10;
        func_0x00011da9d370(unaff_w21);
        return 0;
      }
      return iVar3;
    }
    if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
      return 0x6000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011da93228,0x3d2,xRam000000011da931b8);
    }
    pxVar5 = pxRam000000011da931a8;
    if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
      return 0x6000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011da93230,0x3d3,xRam000000011da931b8,unaff_x19[8]);
    }
  }
  uVar2 = *(uint2 *)*pxVar5;
code_r0x00011da92ce8:
  if (((uVar2 & 4) == 0) || (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
    return 0x6000001;
  }
  (*pcVar4)(xRam000000011da93238,0xfc0,xRam000000011da931b8);
  return 0x6000001;
}
