
xunknown8 F_A34430(int2 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  int4 iVar3;
  int8 iVar4;
  code *pcVar5;
  int8 iVar6;
  uint8 uVar7;
  
  iVar1 = iRam000000011d46a788;
  uVar7 = (uint8)param_1;
  iVar6 = iRam000000011d46a750 + uVar7 * 0x2d0;
  if (*(char *)(iRam000000011d46a750 + (int8)*(int2 *)(iVar6 + 0x52) * 0x2d0 + 0xc) == '\x01') {
    if ((((*puRam000000011d46a758 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46a760 >> 3 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d46a778,xRam000000011d46a770,0xc30,xRam000000011d46a768,(int8)*(int2 *)(iVar6 + 4));
    }
  }
  else if (((*(int2 *)(iVar6 + 0x5a) == -1) ||
           (iVar4 = (int8)*(int2 *)(iVar6 + 0x5a) * 0x2d0, *(int4 *)(iRam000000011d46a750 + iVar4) != 1)) ||
          (*(char *)(iRam000000011d46a750 + iVar4 + 0xc) != '\x01')) {
    iVar6 = iRam000000011d46a750 + uVar7 * 0x2d0;
    uVar2 = (uint4)*(int2 *)(iRam000000011d46a788 + (uint8)*(uint2 *)(iVar6 + 0x50) * 0x2e0 + 0x2b0);
    if ((uVar2 == 0xffffffff) || (*(uint2 *)(iVar6 + 0x48) == uVar2)) {
      iVar3 = func_0x00011d40fa50(uVar7 & 0xffffffff);
      if (iVar3 != 0) {
        if ((((*puRam000000011d46a758 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46a760 >> 3 & 1) != 0)) &&
           (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
          (*pcVar5)(xRam000000011d46a798,xRam000000011d46a770,0xc45,xRam000000011d46a768,
                    (int8)*(int2 *)(iRam000000011d46a750 + uVar7 * 0x2d0 + 4));
        }
        return 4;
      }
      iVar3 = F_A32720(uVar7 & 0xffffffff);
      if (iVar3 != 0) {
        if ((*puRam000000011d46a758 & 1) == 0) {
          return 4;
        }
        if ((*(uint2 *)*pxRam000000011d46a760 >> 2 & 1) == 0) {
          return 4;
        }
        pcVar5 = (code *)func_0x00011ca368dc();
        if (pcVar5 == (code *)0x0) {
          return 4;
        }
        (*pcVar5)(xRam000000011d46a7a8,0xc51,xRam000000011d46a7a0,xRam000000011d46a770,0xc51,xRam000000011d46a768,
                  (int8)*(int2 *)(iRam000000011d46a750 + uVar7 * 0x2d0 + 4));
        return 4;
      }
    }
    else if ((((*puRam000000011d46a758 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46a760 >> 3 & 1) != 0)) &&
            (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d46a790,xRam000000011d46a770,0xc3e,xRam000000011d46a768,(int8)*(int2 *)(iVar6 + 4),
                *(xunknown2 *)(iVar6 + 0x48),(int8)*(int2 *)(iVar1 + (uint8)*(uint2 *)(iVar6 + 0x50) * 0x2e0 + 0x2b0),
                *(xunknown4 *)(iVar6 + 0x130),*(xunknown4 *)(iVar6 + 0x134));
      return 0;
    }
  }
  else if ((((*puRam000000011d46a758 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46a760 >> 3 & 1) != 0)) &&
          (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d46a780,xRam000000011d46a770,0xc37,xRam000000011d46a768,(int8)*(int2 *)(iVar6 + 4));
    return 0;
  }
  return 0;
}
