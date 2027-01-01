
/* WARNING: Possible PIC construction at 0x00011cbb6ebc: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011cbb6ec0) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7348) */
/* WARNING: Removing unreachable block (ram,0x00011cbb6ef8) */
/* WARNING: Removing unreachable block (ram,0x00011cbb705c) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7384) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7064) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7134) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7390) */
/* WARNING: Removing unreachable block (ram,0x00011cbb713c) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7140) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7148) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7068) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7378) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7070) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7078) */
/* WARNING: Removing unreachable block (ram,0x00011cbb6efc) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7360) */
/* WARNING: Removing unreachable block (ram,0x00011cbb6f04) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7114) */
/* WARNING: Removing unreachable block (ram,0x00011cbb71c8) */
/* WARNING: Removing unreachable block (ram,0x00011cbb711c) */
/* WARNING: Removing unreachable block (ram,0x00011cbb736c) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7120) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7128) */
/* WARNING: Removing unreachable block (ram,0x00011cbb6f08) */
/* WARNING: Removing unreachable block (ram,0x00011cbb71bc) */
/* WARNING: Removing unreachable block (ram,0x00011cbb6f10) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7354) */
/* WARNING: Removing unreachable block (ram,0x00011cbb6f14) */
/* WARNING: Removing unreachable block (ram,0x00011cbb7080) */

void F_204C80(void)

{
  int8 iVar1;
  xunknown2 *pxVar2;
  char cVar3;
  xunknown1 xVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  xunknown2 xVar8;
  uint4 uVar9;
  uint4 uVar10;
  xunknown8 xVar11;
  xunknown2 *pxVar12;
  uint8 uVar13;
  uint1 uVar14;
  uint1 uVar15;
  
  func_0x00011ccd80a0(xRam000000011cc3aca8,2);
  xVar11 = xRam000000011cc3acb0;
  func_0x00011cb95390(0x45);
  *puRam000000011cbb74a8 = 0x45;
  *pxRam000000011cbb74b0 = xVar11;
  iVar1 = iRam000000011cbb74b8;
  *(xunknown1 *)(iRam000000011cbb74b8 + 0x4c) = 1;
  func_0x00011cf8e790(0x45);
  func_0x00011cb8ea30(0x3034);
  *(xunknown8 *)(iVar1 + 0x4be8) = xRam000000011cbb74c0;
  *(xunknown2 *)(iVar1 + 0x4bda) = 0;
  *(xunknown2 *)(iVar1 + 0x4bdc) = 0;
  uVar5 = func_0x00011cf8f9b0();
  uVar6 = func_0x00011cf8fef0(0);
  if (uVar6 < uVar5) {
    func_0x00011cf8f8e0();
  }
  func_0x00011ccd3a60(4,xRam000000011cbb74c8);
  *(xunknown1 *)(iRam000000011cbb74b8 + 0x25a8) = 0;
  xVar11 = xRam000000011cbb74c8;
  iVar1 = iRam000000011cbb74b8;
  if (*puRam000000011cbb74a8 - 6 < 0x46) {
                    /* WARNING: Could not recover jumptable at 0x00011cbb6cec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int8)*(int2 *)(iRam000000011cbb74d0 + (uint8)(*puRam000000011cbb74a8 - 6) * 2) * 4 + 0x11cbb6cf0))();
    return;
  }
  if (*(char *)(iRam000000011cbb74b8 + 0x6236) == '\0') {
    func_0x00011ccd39d0(0,4,xRam000000011cbb74c8);
    func_0x00011ccd39d0(1,4,xVar11);
    *(xunknown1 *)(iVar1 + 0x25a7) = 0;
  }
  else {
    func_0x00011ccd39d0(0,1,xRam000000011cbb74c8);
    func_0x00011ccd39d0(1,1,xVar11);
    *(xunknown1 *)(iVar1 + 0x25a7) = 2;
  }
  func_0x00011cf90d50();
  iVar1 = iRam000000011cbb74b8;
  cVar3 = '\a';
  if (*(uint1 *)(iRam000000011cbb74b8 + 0x25a7) < 6) {
    cVar3 = ((1L << ((uint8)*(uint1 *)(iRam000000011cbb74b8 + 0x25a7) & 0x3f) & 0x33U) == 0) + '\x06';
  }
  *(char *)(iRam000000011cbb74b8 + 0x29ad) = cVar3;
  func_0x00011cf8e920(*puRam000000011cbb74a8);
  xVar11 = func_0x00011cf910a0(*(xunknown1 *)(iVar1 + 0x25a7));
  *(xunknown8 *)(iVar1 + 0x29b0) = xVar11;
  uVar5 = func_0x00011cf8f840();
  for (uVar10 = (uint4)uVar5; uVar9 = func_0x00011cf8fef0(1), (int4)uVar10 < (int4)(uVar9 & 0xffff);
      uVar10 = uVar10 + 1) {
    *(xunknown2 *)(iRam000000011cbb74b8 + ((int8)(int4)uVar10 + 0x12d0) * 2 + 0xc) = 0;
  }
  uVar6 = func_0x00011cf8f9b0();
  uVar7 = func_0x00011cf8fef0(0);
  if ((uVar6 < uVar7) &&
     ((*puRam000000011cbb74a8 != 0x13 || (uVar10 = func_0x00011cf90230(), (uVar10 & 0xff) + 10 < 0x5b)))) {
    iVar1 = iRam000000011cbb74b8;
    *(uint2 *)(iRam000000011cbb74b8 + 0x25aa) = uVar5;
    *(xunknown1 *)(iVar1 + 0x29bb) = 1;
    cVar3 = func_0x00011cf8e7d0();
    pxVar2 = pxRam000000011cbb74d8;
    pxVar12 = pxRam000000011cbb74e8;
  }
  else {
    iVar1 = iRam000000011cbb74b8;
    *(uint2 *)(iRam000000011cbb74b8 + 0x25aa) = uVar5 - 1;
    *(xunknown1 *)(iVar1 + 0x29bb) = 1;
    cVar3 = func_0x00011cf8e7d0();
    pxVar2 = pxRam000000011cbb74d8;
    pxVar12 = pxRam000000011cbb74e8;
  }
  pxRam000000011cbb74d8 = pxVar2;
  pxRam000000011cbb74e8 = pxVar12;
  if (cVar3 != '\0') {
    if ((uint1)((*(uint1 *)(iVar1 + 0x25a7) & 0xfb) - 2) < 2) {
      uVar14 = 0;
      do {
        while (uVar14 < 0x2c) {
          func_0x00011ccd39d0(*pxVar12,4,pxRam000000011cbb74e8);
          uVar14 = uVar14 + 1;
          pxVar12 = pxVar12 + 8;
          if (uVar14 == 0x40) goto code_r0x00011cbb6e68;
        }
        func_0x00011ccd39d0(*pxVar12,1,pxRam000000011cbb74e8);
        uVar14 = uVar14 + 1;
        pxVar12 = pxVar12 + 8;
      } while (uVar14 != 0x40);
    }
    else {
      uVar14 = 0x35;
      if (*(char *)(iVar1 + 0x6236) != '\0') {
        uVar14 = 0x31;
      }
      uVar15 = 0;
      do {
        if (uVar15 < uVar14) {
          func_0x00011ccd39d0(*pxVar12,4,pxRam000000011cbb74e8);
        }
        else {
          func_0x00011ccd39d0(*pxVar12,1,pxRam000000011cbb74e8);
        }
        uVar15 = uVar15 + 1;
        pxVar12 = pxVar12 + 8;
      } while (uVar15 != 0x40);
    }
code_r0x00011cbb6e68:
    uVar5 = *(uint2 *)(iRam000000011cbb74b8 + 0x4bdc);
    pxVar12 = pxRam000000011cbb74e8;
    goto code_r0x00011cbb6e78;
  }
  func_0x00011ccd39d0(0,4,pxVar2);
  func_0x00011ccd39d0(1,4,pxVar2);
  func_0x00011ccd39d0(2,4,pxVar2);
  func_0x00011ccd39d0(3,4,pxVar2);
  func_0x00011ccd39d0(4,4,pxVar2);
  func_0x00011ccd39d0(5,1,pxVar2);
  func_0x00011ccd39d0(6,1,pxVar2);
  func_0x00011ccd39d0(7,1,pxVar2);
  func_0x00011ccd39d0(8,1,pxVar2);
  func_0x00011ccd39d0(9,1,pxVar2);
  func_0x00011ccd39d0(10,1,pxVar2);
  func_0x00011ccd39d0(0xb,1,pxVar2);
  pxVar12 = pxRam000000011cbb74d8;
  uVar5 = *(uint2 *)(iVar1 + 0x4bda);
  uVar13 = (uint8)uVar5;
  if (uVar5 == 3) {
code_r0x00011cbb73a4:
    func_0x00011ccd39d0(5,4,pxRam000000011cbb74d8);
    func_0x00011ccd39d0(6,4,pxVar12);
    uVar13 = (uint8)*(uint2 *)(iRam000000011cbb74b8 + 0x4bda);
  }
  else if (uVar5 < 4) {
    if (uVar5 != 0) goto code_r0x00011cbb7158;
    func_0x00011ccd39d0(5,4,pxVar2);
    func_0x00011ccd39d0(6,4,pxVar2);
    func_0x00011ccd39d0(7,4,pxVar2);
    func_0x00011ccd39d0(8,4,pxVar2);
    func_0x00011ccd39d0(9,4,pxVar2);
    if (*(char *)(iVar1 + 0x25a7) == '\x01') {
      func_0x00011ccd39d0(10,4,pxVar2);
      uVar13 = (uint8)*(uint2 *)(iVar1 + 0x4bda);
    }
    else {
      uVar13 = (uint8)*(uint2 *)(iVar1 + 0x4bda);
    }
  }
  else if (uVar5 == 7) {
code_r0x00011cbb7158:
    func_0x00011ccd39d0(5,4,pxRam000000011cbb74d8);
    uVar13 = (uint8)*(uint2 *)(iRam000000011cbb74b8 + 0x4bda);
  }
  else if (uVar5 < 8) {
    if (uVar5 == 5) goto code_r0x00011cbb73a4;
  }
  else if (uVar5 == 9) {
    func_0x00011ccd39d0(3,1,pxVar2);
    func_0x00011ccd39d0(4,1,pxVar2);
    uVar13 = (uint8)*(uint2 *)(iVar1 + 0x4bda);
  }
  else if (uVar5 == 10) goto code_r0x00011cbb7158;
  if (*(char *)(iRam000000011cbb74e0 + uVar13 * 0x10 + 2) != '\x04') {
    xVar8 = func_0x00011ccd3900(iRam000000011cbb74e0,uVar13,1,0);
    *(xunknown2 *)(iRam000000011cbb74b8 + 0x4bda) = xVar8;
  }
  uVar5 = *(uint2 *)(iRam000000011cbb74b8 + 0x4bdc);
  pxVar12 = pxRam000000011cbb74d8;
code_r0x00011cbb6e78:
  iVar1 = iRam000000011cbb74b8;
  if (*(char *)(pxVar12 + (uint8)uVar5 * 8 + 1) != '\x04') {
    xVar8 = func_0x00011ccd3900(pxVar12,(uint8)uVar5,1,0);
    *(xunknown2 *)(iVar1 + 0x4bdc) = xVar8;
  }
  func_0x00011cf90340();
  xVar4 = func_0x00011cf8fab0();
  iVar1 = iRam000000011cbb74b8;
  *(xunknown1 *)(iRam000000011cbb74b8 + 0x29b9) = xVar4;
  *(xunknown8 *)(iVar1 + 0x4bf0) = xRam000000011cbb74c8;
  func_0x00011cbb6ad0();
  cVar3 = func_0x00011d06cad0(0);
  if (((cVar3 == '\0') && (cVar3 = func_0x00011d04cb50(), cVar3 == '\0')) ||
     ((cVar3 = func_0x00011cb8e9d0(), cVar3 == '\0' &&
      ((*(char *)(iRam000000011d035890 + 0x121b) != '\x01' && (*(char *)(iRam000000011d035890 + 0x1260) != '\x01')))))
     ) {
    *pxRam000000011d035898 = 1;
    *pxRam000000011d0358a0 = 1;
  }
  else {
    cVar3 = func_0x00011d03f870();
    if (cVar3 == '\0') {
      *pxRam000000011d035790 = 0xff;
      *pxRam000000011d035798 = 0xff;
      return;
    }
  }
  return;
}
