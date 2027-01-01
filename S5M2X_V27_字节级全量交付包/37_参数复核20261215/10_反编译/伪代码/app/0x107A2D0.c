
xunknown8 F_107A2D0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  xunknown4 xVar3;
  xunknown8 xStack_48;
  xunknown8 xStack_40;
  uint4 uStack_38;
  uint4 uStack_34;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  uint4 uStack_20;
  uint4 uStack_1c;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  uint4 uStack_8;
  uint4 uStack_4;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab0678 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab0680);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab0690 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0xb48) = (uint4)*param_2;
      xStack_48 = *(uint8 *)(param_2 + 2) & 0x1fff1fff1fff1fff;
      xStack_40 = *(uint8 *)(param_2 + 10) & 0x1fff1fff1fff1fff;
      uStack_38 = *(uint4 *)(param_2 + 0x12) & 0x1fff1fff;
      uStack_34 = *(uint4 *)(param_2 + 0x16) & 0x1fff1fff;
      *(xunknown4 *)(iVar1 + 0xb00) = (xunknown4)xStack_48;
      *(xunknown4 *)(iVar1 + 0xb04) = xStack_48._4_4_;
      *(xunknown4 *)(iVar1 + 0xb08) = (xunknown4)xStack_40;
      *(xunknown4 *)(iVar1 + 0xb0c) = xStack_40._4_4_;
      *(uint4 *)(iVar1 + 0xb10) = uStack_38;
      *(uint4 *)(iVar1 + 0xb14) = uStack_34;
      xStack_30 = *(uint8 *)(param_2 + 0x1a) & 0x7fff7fff7fff7fff;
      xStack_28 = *(uint8 *)(param_2 + 0x22) & 0x7fff7fff7fff7fff;
      uStack_20 = *(uint4 *)(param_2 + 0x2a) & 0x7fff7fff;
      uStack_1c = *(uint4 *)(param_2 + 0x2e) & 0x7fff7fff;
      *(xunknown4 *)(iVar1 + 0xb18) = (xunknown4)xStack_30;
      *(xunknown4 *)(iVar1 + 0xb1c) = xStack_30._4_4_;
      *(xunknown4 *)(iVar1 + 0xb20) = (xunknown4)xStack_28;
      *(xunknown4 *)(iVar1 + 0xb24) = xStack_28._4_4_;
      *(uint4 *)(iVar1 + 0xb28) = uStack_20;
      *(uint4 *)(iVar1 + 0xb2c) = uStack_1c;
      xStack_18 = *(uint8 *)(param_2 + 0x32) & 0xfff0fff0fff0fff;
      xStack_10 = *(uint8 *)(param_2 + 0x3a) & 0xfff0fff0fff0fff;
      uStack_8 = *(uint4 *)(param_2 + 0x42) & 0xfff0fff;
      uStack_4 = *(uint4 *)(param_2 + 0x46) & 0xfff0fff;
      *(xunknown4 *)(iVar1 + 0xb30) = (xunknown4)xStack_18;
      *(xunknown4 *)(iVar1 + 0xb34) = xStack_18._4_4_;
      *(xunknown4 *)(iVar1 + 0xb38) = (xunknown4)xStack_10;
      *(xunknown4 *)(iVar1 + 0xb3c) = xStack_10._4_4_;
      *(uint4 *)(iVar1 + 0xb40) = uStack_8;
      *(uint4 *)(iVar1 + 0xb44) = uStack_4;
      *(uint4 *)(iVar1 + 0xb50) = (uint4)param_2[0x4a];
      xVar3 = 0x10;
      if (param_2[0x4a] == 1) {
        xVar3 = 1;
      }
      *(xunknown4 *)(iVar1 + 0xa90) = xVar3;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab0678 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab0688);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
