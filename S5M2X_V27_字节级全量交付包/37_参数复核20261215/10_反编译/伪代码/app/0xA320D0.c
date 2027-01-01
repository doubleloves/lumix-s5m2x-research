
xunknown8 F_A320D0(uint4 param_1,uint4 param_2)

{
  uint1 uVar1;
  int2 iVar2;
  uint1 uVar3;
  bool bVar4;
  int4 iVar5;
  uint4 uVar6;
  code *pcVar7;
  char *pcVar8;
  uint1 uVar9;
  int8 iVar10;
  uint8 uVar11;
  uint8 uVar12;
  
  uVar11 = (uint8)param_1;
  iVar2 = *(int2 *)(iRam000000011d4685d8 + uVar11 * 6);
  uVar12 = (uint8)iVar2;
  iVar10 = iRam000000011d4685e0 + uVar12 * 0x2d0;
  pcVar8 = *(char **)(iVar10 + 0x28);
  if ((param_2 & 1) == 0) {
    uVar9 = 0;
joined_r0x00011d4681e4:
    if ((param_2 >> 1 & 1) == 0) goto code_r0x00011d468254;
  }
  else {
    if ((((*puRam000000011d4685e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4685f0 >> 3 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d468608,xRam000000011d468600,0x15e6,xRam000000011d4685f8,(int8)*(int2 *)(iVar10 + 4),
                uVar11);
    }
    *(xunknown1 *)(iRam000000011d4685d8 + uVar11 * 6 + 4) = 0;
    iVar5 = F_A30170(uVar12 & 0xffffffff,uVar11,0);
    if (iVar5 != 0) {
      if ((((*puRam000000011d4685e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4685f0 >> 2 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d468618,0x15ef,xRam000000011d468610,xRam000000011d468600,0x15ef,xRam000000011d4685f8,
                  (int8)*(int2 *)(iRam000000011d4685e0 + uVar12 * 0x2d0 + 4),uVar11);
      }
      return 4;
    }
    if ((iVar2 == -1) || (*(int4 *)(iRam000000011d4685e0 + uVar12 * 0x2d0) != 0xb)) {
      iVar5 = func_0x00011d417a80(uVar12 & 0xffffffff);
      if ((iVar5 != 0) &&
         ((((*puRam000000011d4685e8 & 1) != 0 && ((*(uint2 *)*pxRam000000011d4685f0 >> 2 & 1) != 0)) &&
          (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d468620,0x1604,xRam000000011d468610,xRam000000011d468600,0x1604,xRam000000011d4685f8,
                  uVar11);
      }
code_r0x00011d468448:
      uVar9 = 1;
      goto joined_r0x00011d4681e4;
    }
    if ((((param_1 & 0xfffffffd) != 1) || (iVar5 = func_0x00011d417a80((int4)iVar2), iVar5 == 0)) ||
       (((*puRam000000011d4685e8 & 1) == 0 ||
        (((*(uint2 *)*pxRam000000011d4685f0 >> 2 & 1) == 0 ||
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)))))) goto code_r0x00011d468448;
    (*pcVar7)(xRam000000011d468620,0x15fd,xRam000000011d468610,xRam000000011d468600,0x15fd,xRam000000011d4685f8,
              param_1);
    uVar9 = 1;
    if ((param_2 >> 1 & 1) == 0) goto code_r0x00011d468254;
    uVar9 = 1;
  }
  if ((((*puRam000000011d4685e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4685f0 >> 3 & 1) != 0)) &&
     (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d468628,xRam000000011d468600,0x160b,xRam000000011d4685f8,
              (int8)*(int2 *)(iRam000000011d4685e0 + uVar12 * 0x2d0 + 4),uVar11);
  }
  uVar9 = uVar9 | 2;
code_r0x00011d468254:
  bVar4 = false;
  uVar6 = param_2 & 4;
  if ((param_2 >> 2 & 1) != 0) {
    uVar6 = func_0x00011ca3a050(*(xunknown8 *)(iRam000000011d468630 + uVar11 * 8));
    bVar4 = uVar6 != 0;
    if ((((*puRam000000011d4685e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4685f0 >> 2 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d468638,0x1614,xRam000000011d468610,xRam000000011d468600,0x1614,xRam000000011d4685f8,
                (int8)*(int2 *)(iRam000000011d4685e0 + uVar12 * 0x2d0 + 4),uVar11,uVar6);
    }
  }
  if ((param_2 >> 3 & 1) != 0) {
    if ((((*puRam000000011d4685e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4685f0 >> 3 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d468640,xRam000000011d468600,0x1619,xRam000000011d4685f8,
                (int8)*(int2 *)(iRam000000011d4685e0 + uVar12 * 0x2d0 + 4),uVar11);
    }
    uVar9 = uVar9 | 8;
  }
  if ((param_2 >> 4 & 1) != 0) {
    if ((((*puRam000000011d4685e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4685f0 >> 3 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d468648,xRam000000011d468600,0x164b,xRam000000011d4685f8,
                (int8)*(int2 *)(iRam000000011d4685e0 + uVar12 * 0x2d0 + 4),uVar11);
    }
    uVar9 = uVar9 | 0x10;
  }
  uVar3 = (pcVar8[3] != '\0') << 3;
  uVar1 = uVar3 | 0x10;
  if (pcVar8[4] == '\0') {
    uVar1 = uVar3;
  }
  if (((*pcVar8 != '\0' | (pcVar8[1] != '\0') << 1 | uVar1) & uVar9) == 0) {
    if (pcVar8[2] == '\0' || !bVar4) {
      return 0;
    }
  }
  else {
    func_0x00011d40b260(uVar12 & 0xffffffff,0x17,uVar9);
    if (pcVar8[2] == '\0' || !bVar4) {
      return 0;
    }
  }
  func_0x00011d40b260(uVar12 & 0xffffffff,0x18,uVar6);
  return 0;
}
