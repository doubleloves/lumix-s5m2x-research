
/* WARNING: Possible PIC construction at 0x00011ce0de54: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011ce0de8c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011ce0dec4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ce0de90) */
/* WARNING: Removing unreachable block (ram,0x00011ce0de58) */
/* WARNING: Removing unreachable block (ram,0x00011ce0dec8) */

xunknown8 F_3D7E20(xunknown8 param_1,xunknown8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,
                  xunknown8 param_6,xunknown8 param_7,xunknown8 param_8,uint1 *param_9)

{
  int8 *piVar1;
  int4 iVar2;
  int4 iVar3;
  int8 *piVar4;
  xunknown8 in_x4;
  xunknown8 in_x5;
  xunknown8 in_x6;
  xunknown8 in_x7;
  xunknown8 xVar5;
  xunknown1 *pxStack_1e0;
  xunknown1 *pxStack_1d8;
  xunknown1 *pxStack_1d0;
  xunknown8 xStack_1c8;
  xunknown1 *pxStack_1c0;
  xunknown1 *pxStack_1b8;
  xunknown1 *pxStack_1b0;
  xunknown8 xStack_1a8;
  xunknown1 axStack_1a0 [192];
  xunknown8 xStack_e0;
  xunknown8 xStack_d0;
  xunknown8 xStack_c0;
  xunknown8 xStack_b0;
  xunknown8 xStack_a0;
  xunknown8 xStack_90;
  xunknown8 xStack_80;
  xunknown8 xStack_70;
  xunknown1 axStack_60 [8];
  xunknown8 xStack_58;
  uint8 uStack_50;
  xunknown8 xStack_48;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  
  piVar1 = piRam000000011d12f5d0;
  uStack_50 = (uint8)(*param_9 >> 6) & 1;
  xStack_58 = xRam000000011ce0df10;
  xStack_48 = xRam000000011ce0df08;
  if (*pcRam000000011d12f5c8 == '\0') {
    xVar5 = 0xfffffffa;
  }
  else if (*piRam000000011d12f5d0 == 0) {
    xVar5 = 0xfffffffa;
  }
  else {
    pxStack_1e0 = axStack_60 + 0x40;
    pxStack_1d0 = axStack_60;
    xStack_1a8 = 0xffffff80ffffffc8;
    xStack_1c8 = 0xffffff80ffffffc8;
    pxStack_1d8 = pxStack_1e0;
    pxStack_1c0 = pxStack_1e0;
    pxStack_1b8 = pxStack_1e0;
    pxStack_1b0 = pxStack_1d0;
    xStack_e0 = param_1;
    xStack_d0 = param_2;
    xStack_c0 = param_3;
    xStack_b0 = param_4;
    xStack_a0 = param_5;
    xStack_90 = param_6;
    xStack_80 = param_7;
    xStack_70 = param_8;
    xStack_40 = in_x4;
    xStack_38 = in_x5;
    xStack_30 = in_x6;
    xStack_28 = in_x7;
    iVar2 = func_0x00011ca378f4(axStack_1a0,0xbe,xRam000000011ce0df18,&pxStack_1e0);
    axStack_1a0[iVar2] = 0xd;
    axStack_1a0[iVar2 + 1] = 10;
    iVar2 = iVar2 + 2;
    axStack_1a0[iVar2] = 0;
    func_0x00011d12e4c0();
    func_0x00011d12ed40(1);
    piVar4 = (int8 *)*piVar1;
    iVar3 = (**(code **)(*piVar4 + 0x10))(piVar4,axStack_1a0,iVar2);
    xVar5 = 0xffffff9a;
    if (iVar2 == iVar3) {
      xVar5 = 0;
      (**(code **)(*(int8 *)*piVar1 + 0x20))();
    }
    func_0x00011d12e570();
  }
  return xVar5;
}
