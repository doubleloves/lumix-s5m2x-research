
xunknown8 F_A66CE0(uint2 param_1)

{
  uint4 uVar1;
  int2 iVar2;
  int8 iVar3;
  int4 iVar4;
  code *pcVar5;
  xunknown8 xVar6;
  int8 iVar7;
  xunknown1 xStack_37a;
  xunknown1 xStack_379;
  xunknown1 xStack_378;
  xunknown1 xStack_377;
  xunknown8 xStack_370;
  xunknown1 axStack_368 [13];
  xunknown1 xStack_35b;
  xunknown2 xStack_350;
  xunknown1 xStack_34e;
  xunknown1 axStack_340 [816];
  xunknown8 xStack_10;
  uint4 uStack_8;
  
  iVar3 = iRam000000011d49cf98;
  iVar7 = iRam000000011d49cf98 + (int8)(int2)param_1 * 0x2d0;
  uVar1 = *(uint4 *)(iVar7 + 8);
  func_0x00011ca370a4(axStack_340,xRam000000011d49cfa0,0x340);
  xStack_10 = *(xunknown8 *)(iRam000000011d49cfa8 + (uint8)uVar1 * 8);
  uVar1 = uVar1 & 0xff;
  uStack_8 = (uint4)param_1;
  iVar4 = func_0x00011dae5fc0(uVar1,axStack_340);
  if (iVar4 == 0) {
    xStack_377 = 0;
    xStack_370 = 0;
    iVar4 = func_0x00011dadcc70(uVar1,&xStack_378);
    if (iVar4 == 0) {
      xStack_350 = 0;
      xStack_34e = 0;
      xStack_35b = 0;
      iVar4 = func_0x00011dad40e0(uVar1,axStack_368);
      if (iVar4 == 0) {
        iVar2 = *(int2 *)(iVar7 + 0x52);
        if (iVar2 != -1) {
          iVar4 = *(int4 *)(iVar3 + (int8)iVar2 * 0x2d0);
          if (iVar4 == 5) {
            xStack_37a = 0;
          }
          else {
            if (iVar4 != 9) goto code_r0x00011d49cf1c;
            xStack_37a = 1;
          }
          xStack_379 = 1;
          iVar4 = func_0x00011dad4e10(uVar1,&xStack_37a);
          if (iVar4 != 0) {
            if ((*puRam000000011d49cfb0 & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d49cfb8 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar5 = (code *)func_0x00011ca368dc();
            if (pcVar5 == (code *)0x0) {
              return 2;
            }
            xVar6 = 0xc73;
            goto code_r0x00011d49cd90;
          }
        }
code_r0x00011d49cf1c:
        if ((((*puRam000000011d49cfb0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49cfb8 >> 3 & 1) == 0)) ||
           (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
          return 0;
        }
        (*pcVar5)(xRam000000011d49cfe0,xRam000000011d49cfc8,0xc76,xRam000000011d49cfc0,
                  (int8)*(int2 *)(iRam000000011d49cf98 + (int8)(int2)param_1 * 0x2d0 + 4));
        return 0;
      }
      if ((*puRam000000011d49cfb0 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d49cfb8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 == (code *)0x0) {
        return 2;
      }
      xVar6 = 0xc68;
    }
    else {
      if ((*puRam000000011d49cfb0 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d49cfb8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 == (code *)0x0) {
        return 2;
      }
      xVar6 = 0xc60;
    }
  }
  else {
    if ((*puRam000000011d49cfb0 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d49cfb8 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar5 = (code *)func_0x00011ca368dc();
    if (pcVar5 == (code *)0x0) {
      return 2;
    }
    xVar6 = 0xc5a;
  }
code_r0x00011d49cd90:
  (*pcVar5)(xRam000000011d49cfd8,xVar6,xRam000000011d49cfd0,xRam000000011d49cfc8,xVar6,xRam000000011d49cfc0,iVar4);
  return 2;
}
