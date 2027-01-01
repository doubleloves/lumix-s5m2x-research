
xunknown8 F_A68A60(int2 param_1)

{
  int2 iVar1;
  uint4 uVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int8 iVar6;
  uint8 uVar7;
  
  iVar6 = iRam000000011d49ecf0;
  uVar7 = (uint8)param_1;
  iVar5 = iRam000000011d49ecf8 + uVar7 * 0x2d0;
  uVar2 = (uint4)*(int2 *)(iRam000000011d49ecf0 + (uint8)*(uint2 *)(iVar5 + 0x50) * 0x2e0 + 0x2b0);
  if ((uVar2 == 0xffffffff) || (*(uint2 *)(iVar5 + 0x48) == uVar2)) {
    iVar6 = iRam000000011d49ecf8 + uVar7 * 0x2d0;
    iVar1 = *(int2 *)(iVar6 + 0x52);
    if ((iVar1 == -1) ||
       ((iVar5 = (int8)iVar1 * 0x2d0, *(int4 *)(iRam000000011d49ecf8 + iVar5) != 1 ||
        (*(char *)(iRam000000011d49ecf8 + iVar5 + 0xc) == '\0')))) {
      iVar3 = func_0x00011d40fa50(uVar7 & 0xffffffff);
      if (iVar3 != 0) {
        if ((((*puRam000000011d49ed00 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49ed08 >> 2 & 1) != 0)) &&
           (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          (*pcVar4)(xRam000000011d49ed38,0xe00,xRam000000011d49ed30,xRam000000011d49ed18,0xe00,xRam000000011d49ed10,
                    (int8)*(int2 *)(iRam000000011d49ecf8 + uVar7 * 0x2d0 + 4));
        }
        return 4;
      }
      iVar3 = F_A67D80(uVar7 & 0xffffffff);
      if (iVar3 != 0) {
        if ((*puRam000000011d49ed00 & 1) == 0) {
          return 4;
        }
        if ((*(uint2 *)*pxRam000000011d49ed08 >> 2 & 1) == 0) {
          return 4;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 == (code *)0x0) {
          return 4;
        }
        (*pcVar4)(xRam000000011d49ed40,0xe0d,xRam000000011d49ed30,xRam000000011d49ed18,0xe0d,xRam000000011d49ed10,
                  (int8)*(int2 *)(iRam000000011d49ecf8 + uVar7 * 0x2d0 + 4));
        return 4;
      }
    }
    else if ((((*puRam000000011d49ed00 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49ed08 >> 3 & 1) != 0)) &&
            (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d49ed28,xRam000000011d49ed18,0xdf9,xRam000000011d49ed10,(int8)*(int2 *)(iVar6 + 4));
      return 0;
    }
  }
  else if ((((*puRam000000011d49ed00 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49ed08 >> 3 & 1) != 0)) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d49ed20,xRam000000011d49ed18,0xdf2,xRam000000011d49ed10,(int8)*(int2 *)(iVar5 + 4),
              *(xunknown2 *)(iVar5 + 0x48),(int8)*(int2 *)(iVar6 + (uint8)*(uint2 *)(iVar5 + 0x50) * 0x2e0 + 0x2b0),
              *(xunknown4 *)(iVar5 + 0x130),*(xunknown4 *)(iVar5 + 0x134));
  }
  return 0;
}
