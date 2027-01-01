
xunknown8 F_A31E20(int2 param_1)

{
  uint4 uVar1;
  int2 iVar2;
  int8 iVar3;
  int4 iVar4;
  code *pcVar5;
  xunknown8 xVar6;
  int8 iVar7;
  uint8 uVar8;
  xunknown1 xStack_15;
  char cStack_14;
  char cStack_13;
  xunknown1 axStack_10 [16];
  
  uVar8 = (uint8)param_1;
  uVar1 = *(uint4 *)(iRam000000011d468078 + uVar8 * 0x2d0 + 8);
  func_0x00011d462a90(uVar8 & 0xffffffff,&xStack_15);
  iVar7 = iRam000000011d468080;
  if (cStack_14 != -1) {
    func_0x00011ca3a060(*(xunknown8 *)(iRam000000011d468080 + (int8)(int4)cStack_14 * 8));
    *(xunknown8 *)(iVar7 + (int8)(int4)cStack_14 * 8) = 0;
    func_0x00011ca3a0b0();
  }
  iVar7 = iRam000000011d468080;
  if (cStack_13 != -1) {
    func_0x00011ca3a060(*(xunknown8 *)(iRam000000011d468080 + (int8)(int4)cStack_13 * 8));
    *(xunknown8 *)(iVar7 + (int8)(int4)cStack_13 * 8) = 0;
    func_0x00011ca3a0b0();
  }
  *(xunknown1 *)(iRam000000011d468088 + (int4)(uVar1 & 0xff)) = 0;
  iVar3 = iRam000000011d468090;
  iVar7 = 0;
  do {
    func_0x00011ca37254(*(xunknown4 *)(iVar3 + iVar7 * 4),axStack_10);
    iVar7 = iVar7 + 1;
  } while (iVar7 != 4);
  if ((cStack_14 == -1) ||
     (iVar4 = func_0x00011ca372f4(*(xunknown4 *)(iVar3 + (int8)(int4)cStack_14 * 4)), iVar4 == 0)) {
    if ((cStack_13 == -1) ||
       (iVar4 = func_0x00011ca372f4(*(xunknown4 *)(iRam000000011d468090 + (int8)(int4)cStack_13 * 4)), iVar4 == 0)) {
      func_0x00011d40ba20(uVar8 & 0xffffffff,8);
      if ((((*puRam000000011d468098 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4680a0 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4680c8,xRam000000011d4680b0,0xe8f,xRam000000011d4680a8,
                  (int8)*(int2 *)(iRam000000011d468078 + uVar8 * 0x2d0 + 4));
      }
      return 0;
    }
    if ((*puRam000000011d468098 & 1) == 0) {
      return 4;
    }
    if ((*(uint2 *)*pxRam000000011d4680a0 >> 2 & 1) == 0) {
      return 4;
    }
    pcVar5 = (code *)func_0x00011ca368dc();
    if (pcVar5 == (code *)0x0) {
      return 4;
    }
    iVar2 = *(int2 *)(iRam000000011d468078 + uVar8 * 0x2d0 + 4);
    xVar6 = 0xe88;
  }
  else {
    if ((*puRam000000011d468098 & 1) == 0) {
      return 4;
    }
    if ((*(uint2 *)*pxRam000000011d4680a0 >> 2 & 1) == 0) {
      return 4;
    }
    pcVar5 = (code *)func_0x00011ca368dc();
    if (pcVar5 == (code *)0x0) {
      return 4;
    }
    iVar2 = *(int2 *)(iRam000000011d468078 + uVar8 * 0x2d0 + 4);
    xVar6 = 0xe81;
    cStack_13 = cStack_14;
  }
  (*pcVar5)(xRam000000011d4680c0,xVar6,xRam000000011d4680b8,xRam000000011d4680b0,xVar6,xRam000000011d4680a8,
            (int8)iVar2,(int8)cStack_13);
  return 4;
}
