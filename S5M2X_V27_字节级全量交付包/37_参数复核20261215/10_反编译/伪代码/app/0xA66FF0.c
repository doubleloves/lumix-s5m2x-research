
xunknown8 F_A66FF0(int2 param_1,char param_2)

{
  uint4 uVar1;
  int4 iVar2;
  code *pcVar3;
  xunknown8 xVar4;
  int8 iVar5;
  unkbyte6 *pVar6;
  int8 iVar7;
  xunknown2 xStack_25;
  xunknown2 xStack_23;
  xunknown2 xStack_21;
  xunknown8 xStack_1f;
  xunknown1 xStack_17;
  xunknown1 xStack_16;
  xunknown2 xStack_15;
  xunknown2 xStack_13;
  xunknown1 xStack_11;
  xunknown1 axStack_10 [12];
  int4 iStack_4;
  
  iVar7 = (int8)param_1;
  iVar5 = iRam000000011d49d2c8 + iVar7 * 0x2d0;
  if ((*(uint4 *)(iVar5 + 0x24) & 1) == 0) {
    uVar1 = *(uint4 *)(iVar5 + 8);
    pVar6 = *(unkbyte6 **)(iVar5 + 0x28);
    if (param_2 == '\0') {
      func_0x00011ca37254(*(xunknown4 *)(iRam000000011d49d2d0 + (uint8)uVar1 * 4),axStack_10);
      if (iStack_4 != 0xf) {
        if ((*puRam000000011d49d2d8 >> 2 & 1) == 0) {
          return 0;
        }
        if ((*(uint2 *)*pxRam000000011d49d2e0 >> 3 & 1) == 0) {
          return 0;
        }
        pcVar3 = (code *)func_0x00011ca368dc();
        if (pcVar3 == (code *)0x0) {
          return 0;
        }
        (*pcVar3)(xRam000000011d49d2f8,xRam000000011d49d2f0,0xcae,xRam000000011d49d2e8,(int8)*(int2 *)(iVar5 + 4),
                  iStack_4);
        return 0;
      }
      xStack_13 = 0;
      xStack_11 = 0;
      xStack_1f = 0;
      xStack_17 = 0;
      xStack_16 = 0;
      xStack_15 = 0;
    }
    else {
      xStack_1f = CONCAT17(*(xunknown1 *)((int8)pVar6 + 7),CONCAT16(1,*pVar6));
      xStack_17 = *(xunknown1 *)(pVar6 + 1);
      xStack_16 = *(xunknown1 *)((int8)pVar6 + 9);
      xStack_15 = 0x101;
      xStack_13 = 0x101;
      xStack_11 = *(xunknown1 *)((int8)pVar6 + 0xe);
    }
    uVar1 = uVar1 & 0xff;
    iVar2 = func_0x00011dad3370(uVar1,&xStack_1f);
    if (iVar2 != 0) {
      if ((*puRam000000011d49d2d8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d49d2e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar3 = (code *)func_0x00011ca368dc();
      if (pcVar3 == (code *)0x0) {
        return 2;
      }
      xVar4 = 0xcdb;
code_r0x00011d49d0e4:
      (*pcVar3)(xRam000000011d49d308,xVar4,xRam000000011d49d300,xRam000000011d49d2f0,xVar4,xRam000000011d49d2e8,iVar2)
      ;
      return 2;
    }
    if (*(int4 *)(iRam000000011d49d2c8 + iVar7 * 0x2d0 + 0x78) != 0) {
      if (param_2 == '\0') {
        xStack_21 = 0;
        xStack_25 = 0;
        xStack_23 = 0;
      }
      else {
        xStack_25 = (xunknown2)*(xunknown4 *)((int8)pVar6 + 0x16);
        xStack_23 = (xunknown2)*(xunknown4 *)(pVar6 + 3);
        xStack_21 = (xunknown2)((uint4)*(xunknown4 *)(pVar6 + 3) >> 0x10);
      }
      iVar2 = func_0x00011dae5db0(uVar1,&xStack_25);
      if (iVar2 != 0) {
        if ((*puRam000000011d49d2d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d49d2e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar3 = (code *)func_0x00011ca368dc();
        if (pcVar3 == (code *)0x0) {
          return 2;
        }
        xVar4 = 0xceb;
        goto code_r0x00011d49d0e4;
      }
    }
  }
  if ((((*puRam000000011d49d2d8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49d2e0 >> 3 & 1) != 0)) &&
     (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d49d310,xRam000000011d49d2f0,0xcf2,xRam000000011d49d2e8,
              (int8)*(int2 *)(iRam000000011d49d2c8 + iVar7 * 0x2d0 + 4),param_2);
  }
  return 0;
}
