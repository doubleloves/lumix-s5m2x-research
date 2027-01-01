
/* WARNING: Possible PIC construction at 0x00011ce72970: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011ce729f8: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ce72974) */
/* WARNING: Removing unreachable block (ram,0x00011ce7297c) */
/* WARNING: Removing unreachable block (ram,0x00011ce72984) */
/* WARNING: Removing unreachable block (ram,0x00011ce729fc) */

void F_43C7D0(xunknown1 param_1 [16],xunknown8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,
             xunknown8 param_6,xunknown8 param_7,xunknown8 param_8,xunknown2 *param_9,xunknown8 param_10,
             char *param_11,xunknown2 *param_12,int8 param_13,xunknown8 param_14,xunknown8 param_15,xunknown8 param_16
             )

{
  uint2 uVar1;
  char *pcVar2;
  char cVar3;
  xunknown2 xVar4;
  xunknown4 xVar5;
  xunknown8 xVar6;
  xunknown2 *pxVar7;
  xunknown1 *pxStack_1f0;
  xunknown1 *pxStack_1e8;
  xunknown1 *pxStack_1e0;
  xunknown8 xStack_1d8;
  xunknown1 *pxStack_1d0;
  xunknown1 *pxStack_1c8;
  xunknown1 *pxStack_1c0;
  xunknown8 xStack_1b8;
  xunknown1 axStack_1b0 [192];
  xunknown1 axStack_f0 [16];
  xunknown8 xStack_e0;
  xunknown8 xStack_d0;
  xunknown8 xStack_c0;
  xunknown8 xStack_b0;
  xunknown8 xStack_a0;
  xunknown8 xStack_90;
  xunknown8 xStack_80;
  xunknown1 axStack_70 [8];
  xunknown8 xStack_68;
  xunknown8 xStack_60;
  uint8 uStack_58;
  uint8 uStack_50;
  xunknown2 *pxStack_48;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  
  func_0x00011ce71e80(param_9 + 0x25a,param_10,param_12,param_13);
  if ((*pcRam000000011ce72a00 != '\0') && ((*(uint2 *)(iRam000000011ce72a08 + 2) >> 3 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce72a18,xRam000000011ce72a10,0x9fc,*param_12,param_12[1]);
  }
  axStack_f0 = func_0x00011ce766a0(param_9 + 0x25e,param_12,param_12 + 2,param_12 + 9,(int8)param_12 + 0x13,
                                   param_13 + 0x1674);
  if ((*pcRam000000011ce72a00 == '\0') || ((*(uint2 *)(iRam000000011ce72a08 + 2) >> 3 & 1) == 0)) {
    *(xunknown2 *)(param_13 + 6) = *param_12;
    *(xunknown2 *)(param_13 + 8) = param_12[1];
    func_0x00011ce6b960(param_12,param_9 + 0x230,param_13 + 10,param_13 + 0xc);
    *(xunknown2 *)(param_13 + 0x14) = *param_9;
    *(xunknown2 *)(param_13 + 0x16) = param_9[1];
    xVar4 = func_0x00011ce795c0(param_12[1]);
    param_12[5] = xVar4;
    if (*(int4 *)(param_9 + 0x262) - 0xdU < 4) {
      param_12[6] = param_9[0x24e];
    }
    else {
      xVar4 = func_0x00011ce6b440(param_12[1]);
      param_12[6] = xVar4;
    }
    param_12[7] = (*param_11 != '\0') + 1;
    xVar4 = 0;
    if (*(int4 *)(param_9 + 0x262) - 1U < 0xc) {
      xVar4 = *(xunknown2 *)(iRam000000011ce72a28 + (uint8)(*(int4 *)(param_9 + 0x262) - 1U) * 2);
    }
    param_12[8] = xVar4;
    pxVar7 = param_12 + 0xb;
    axStack_f0 = func_0x00011ce6be00(param_12,param_9 + 0x26c,*(xunknown1 *)(param_12 + 9),
                                     *(xunknown1 *)((int8)param_12 + 0x13),param_12 + 10);
    *(xunknown2 *)(param_13 + 0x10) = param_12[10];
    *(xunknown2 *)(param_13 + 0x12) = param_12[0xb];
    if ((*pcRam000000011ce72a00 == '\0') || ((*(uint2 *)(iRam000000011ce72a08 + 2) >> 3 & 1) == 0)) {
      return;
    }
    uStack_50 = (uint8)(int2)param_12[0xb];
    uVar1 = param_12[10];
    xStack_60 = 0xa3d;
    xVar6 = xRam000000011ce72a30;
  }
  else {
    pxVar7 = (xunknown2 *)(uint8)(uint2)param_12[4];
    uStack_50 = (uint8)(uint2)param_12[3];
    uVar1 = param_12[2];
    xStack_60 = 0xa02;
    xVar6 = xRam000000011ce72a20;
  }
  pcVar2 = pcRam000000011d130360;
  uStack_58 = (uint8)uVar1;
  if (*pcRam000000011d130360 != '\0') {
    pxStack_1f0 = axStack_70 + 0x40;
    pxStack_1e0 = axStack_70;
    xStack_1b8 = 0xffffff80ffffffc8;
    xStack_1d8 = 0xffffff80ffffffc8;
    pxStack_1e8 = pxStack_1f0;
    pxStack_1d0 = pxStack_1f0;
    pxStack_1c8 = pxStack_1f0;
    pxStack_1c0 = pxStack_1e0;
    xStack_e0 = param_2;
    xStack_d0 = param_3;
    xStack_c0 = param_4;
    xStack_b0 = param_5;
    xStack_a0 = param_6;
    xStack_90 = param_7;
    xStack_80 = param_8;
    xStack_68 = xRam000000011ce72a10;
    pxStack_48 = pxVar7;
    xStack_40 = param_15;
    xStack_38 = param_16;
    xVar5 = func_0x00011ca378f4(axStack_1b0,0xc0,xVar6,&pxStack_1f0);
    cVar3 = func_0x00011ca3770c();
    if (cVar3 == '\0') {
      func_0x00011d12e4c0();
      if (*pcVar2 == '\0') {
        func_0x00011d12e570();
      }
      else {
        func_0x00011d12f1c0(axStack_1b0);
        func_0x00011d12e570();
      }
      return;
    }
    if ((*pcVar2 != '\0') && (*pcRam000000011d130368 != '\0')) {
      func_0x00011d12fa20(xRam000000011d130370,axStack_1b0,xVar5);
      func_0x00011ca37994(*pxRam000000011d130378);
    }
  }
  return;
}
