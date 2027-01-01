
int4 F_9D5480(int2 param_1)

{
  int4 iVar1;
  int4 iVar2;
  int8 iVar3;
  int2 iVar4;
  code *pcVar5;
  int2 *piVar6;
  int2 *piVar7;
  int4 extraout_w8;
  int4 iVar8;
  int4 extraout_w9;
  int8 extraout_x10;
  int8 extraout_x11;
  
  iVar2 = (int4)param_1;
  piVar6 = (int2 *)((int8)iVar2 * 0x2d0 + 0xe + iRam000000011d40b610);
  piVar7 = (int2 *)(iRam000000011d40b610 + 0x16 + (int8)iVar2 * 0x2d0);
  iVar8 = 0;
  do {
    if (*piVar6 != -1) {
      iVar4 = func_0x00011d3fce30();
      iVar3 = iRam000000011d40b610;
      if (iVar4 == -1) {
        if ((((*puRam000000011d40b618 & 1) == 0) || ((*(uint2 *)*pxRam000000011d40b620 >> 2 & 1) == 0)) ||
           (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
          return -1;
        }
        (*pcVar5)(xRam000000011d40b640,0x1d55,xRam000000011d40b638,xRam000000011d40b630,0x1d55,xRam000000011d40b628,
                  (int8)*(int2 *)(iRam000000011d40b610 + (int8)iVar2 * 0x2d0 + 4));
        return -1;
      }
      if (iRam000000011d40b610 + extraout_x10 + (int8)extraout_w9 * (int8)(int4)iVar4 == 0) {
        if ((*puRam000000011d40b618 & 1) == 0) {
          return -1;
        }
        if ((*(uint2 *)*pxRam000000011d40b620 >> 2 & 1) == 0) {
          return -1;
        }
        pcVar5 = (code *)func_0x00011ca368dc();
        if (pcVar5 == (code *)0x0) {
          return -1;
        }
        (*pcVar5)(xRam000000011d40b648,0x1d5a,xRam000000011d40b638,xRam000000011d40b630,0x1d5a,xRam000000011d40b628,
                  (int8)*(int2 *)(iVar3 + (int8)iVar2 * 0x2d0 + 4));
        return -1;
      }
      iVar1 = *(int4 *)(iRam000000011d40b610 + iVar4 * extraout_x11 + 0x130);
      iVar8 = extraout_w8;
      if (extraout_w8 < iVar1) {
        iVar8 = iVar1;
      }
    }
    piVar6 = piVar6 + 1;
    if (piVar6 == piVar7) {
      return iVar8;
    }
  } while( true );
}
