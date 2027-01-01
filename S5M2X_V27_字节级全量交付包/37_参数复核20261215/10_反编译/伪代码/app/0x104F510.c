
xunknown8 F_104F510(uint4 param_1,int8 param_2)

{
  xunknown8 *pxVar1;
  int8 iVar2;
  int8 iVar3;
  int8 iVar4;
  xunknown4 xVar5;
  xunknown8 xVar6;
  code *pcVar7;
  xunknown8 *pxVar8;
  int4 iVar9;
  int8 iVar10;
  xunknown8 xStack_80;
  uint8 uStack_78;
  uint8 uStack_70;
  uint8 uStack_68;
  uint8 uStack_60;
  uint8 uStack_58;
  uint8 uStack_50;
  uint8 uStack_48;
  uint8 uStack_40;
  uint8 uStack_38;
  uint8 uStack_30;
  uint8 uStack_28;
  uint8 uStack_20;
  uint8 uStack_18;
  uint8 uStack_10;
  uint8 uStack_8;
  
  iVar4 = iRam000000011da85918;
  if (param_2 == 0) {
    if (((*(uint2 *)*pxRam000000011da85900 >> 3 & 1) != 0) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011da85908);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar10 = (int8)(int4)(param_1 & 0xff);
      iVar2 = iRam000000011da85918 + iVar10 * 0x1000;
      *(uint4 *)(iVar2 + 8) = *(uint1 *)(param_2 + 1) & 1 | (*(uint1 *)(param_2 + 2) & 3) << 6;
      *(uint4 *)(iVar2 + 0xc) = *(uint1 *)(param_2 + 3) & 3;
      *(uint4 *)(iVar2 + 0xa0) = *(uint1 *)(param_2 + 4) & 7 | (*(uint1 *)(param_2 + 5) & 7) << 4;
      *(uint8 *)(iVar2 + 0xa8) = (uint8)*(uint4 *)(param_2 + 6);
      xVar5 = *(xunknown4 *)(param_2 + 0x10);
      *(xunknown4 *)(iVar2 + 0xb0) = *(xunknown4 *)(param_2 + 0xc);
      *(xunknown4 *)(iVar2 + 0xb4) = xVar5;
      xVar6 = *(xunknown8 *)(param_2 + 0x14);
      iVar9 = 0;
      xStack_80._0_4_ = (xunknown4)xVar6;
      *(xunknown4 *)(iVar2 + 0xc0) = (xunknown4)xStack_80;
      xStack_80._4_4_ = (xunknown4)((uint8)xVar6 >> 0x20);
      *(xunknown4 *)(iVar2 + 0xc4) = xStack_80._4_4_;
      xStack_80 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x128),(unkint6)*(xunknown8 *)(param_2 + 0x120)) &
                         0x7000fffffffff);
      uStack_78 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x138),(unkint6)*(xunknown8 *)(param_2 + 0x130)) &
                         0x7000fffffffff);
      uStack_70 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x148),(unkint6)*(xunknown8 *)(param_2 + 0x140)) &
                         0x7000fffffffff);
      uStack_68 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x158),(unkint6)*(xunknown8 *)(param_2 + 0x150)) &
                         0x7000fffffffff);
      uStack_60 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x168),(unkint6)*(xunknown8 *)(param_2 + 0x160)) &
                         0x7000fffffffff);
      uStack_58 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x178),(unkint6)*(xunknown8 *)(param_2 + 0x170)) &
                         0x7000fffffffff);
      uStack_50 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x188),(unkint6)*(xunknown8 *)(param_2 + 0x180)) &
                         0x7000fffffffff);
      uStack_48 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x198),(unkint6)*(xunknown8 *)(param_2 + 400)) &
                         0x7000fffffffff);
      uStack_40 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x1a8),(unkint6)*(xunknown8 *)(param_2 + 0x1a0)) &
                         0x7000fffffffff);
      uStack_38 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x1b8),(unkint6)*(xunknown8 *)(param_2 + 0x1b0)) &
                         0x7000fffffffff);
      uStack_30 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x1c8),(unkint6)*(xunknown8 *)(param_2 + 0x1c0)) &
                         0x7000fffffffff);
      uStack_28 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x1d8),(unkint6)*(xunknown8 *)(param_2 + 0x1d0)) &
                         0x7000fffffffff);
      uStack_20 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x1e8),(unkint6)*(xunknown8 *)(param_2 + 0x1e0)) &
                         0x7000fffffffff);
      uStack_18 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x1f8),(unkint6)*(xunknown8 *)(param_2 + 0x1f0)) &
                         0x7000fffffffff);
      uStack_10 = (uint8)(CONCAT16(*(xunknown1 *)(param_2 + 0x208),(unkint6)*(xunknown8 *)(param_2 + 0x200)) &
                         0x7000fffffffff);
      uStack_8._0_7_ =
           CONCAT16(*(xunknown1 *)(param_2 + 0x218),(unkint6)*(xunknown8 *)(param_2 + 0x210)) & 0x7000fffffffff;
      uStack_8 = (uint8)(unkuint7)uStack_8;
      pxVar8 = &xStack_80;
      do {
        iVar2 = iVar10 * 0x80 + (int8)iVar9;
        iVar3 = iVar4 + iVar2 * 0x20;
        iVar9 = iVar9 + 1;
        *(xunknown8 *)(iVar4 + (iVar2 + 0x10) * 0x20) = *pxVar8;
        *(xunknown8 *)(iVar3 + 0x208) = pxVar8[1];
        *(xunknown8 *)(iVar3 + 0x210) = pxVar8[2];
        pxVar1 = pxVar8 + 3;
        pxVar8 = pxVar8 + 4;
        *(xunknown8 *)(iVar3 + 0x218) = *pxVar1;
      } while (iVar9 != 4);
      iVar4 = iVar4 + iVar10 * 0x1000;
      *(uint4 *)(iVar4 + 0x400) =
           (*(uint1 *)(param_2 + 0x220) & 1) << 2 | (*(uint1 *)(param_2 + 0x221) & 1) << 3 |
           (*(uint1 *)(param_2 + 0x222) & 3) << 4;
      *(uint4 *)(iVar4 + 0x40c) = *(uint4 *)(iVar4 + 0x40c) & 0xffffffe0 | *(uint2 *)(param_2 + 0x228) & 0x1f;
      *(uint4 *)(iVar4 + 0x410) = (uint4)*(uint1 *)(param_2 + 0x22c);
      *(uint4 *)(iVar4 + 0x414) = (uint4)*(uint1 *)(param_2 + 0x22d);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da85900 >> 3 & 1) != 0) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011da85910);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
