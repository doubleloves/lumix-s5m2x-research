
xunknown8 F_107A6A0(uint4 param_1,xunknown2 *param_2)

{
  uint8 uVar1;
  int8 iVar2;
  code *pcVar3;
  int8 iVar4;
  xunknown4 xStack_40;
  xunknown2 xStack_3c;
  xunknown2 xStack_3a;
  xunknown2 xStack_38;
  xunknown2 xStack_36;
  xunknown2 xStack_34;
  xunknown2 xStack_32;
  xunknown2 xStack_30;
  xunknown2 xStack_2e;
  xunknown2 xStack_2c;
  xunknown2 xStack_2a;
  xunknown2 xStack_28;
  xunknown2 xStack_26;
  xunknown2 xStack_24;
  xunknown2 xStack_22;
  xunknown2 xStack_20;
  xunknown2 xStack_1e;
  xunknown2 xStack_1c;
  xunknown2 xStack_1a;
  xunknown2 xStack_18;
  xunknown2 xStack_16;
  xunknown2 xStack_14;
  xunknown2 xStack_12;
  xunknown2 xStack_10;
  xunknown2 xStack_e;
  xunknown2 xStack_c;
  xunknown2 xStack_a;
  xunknown2 xStack_8;
  xunknown2 xStack_6;
  xunknown2 xStack_4;
  xunknown2 xStack_2;
  
  iVar2 = iRam000000011dab08c0;
  if (param_2 == (xunknown2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab08a8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dab08b0);
      return 0xb000001;
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if (param_1 < 3) {
      xStack_40._0_2_ = *param_2;
      xStack_40._2_2_ = param_2[1];
      xStack_3c = param_2[2];
      xStack_3a = param_2[3];
      xStack_38 = param_2[4];
      xStack_36 = param_2[5];
      xStack_34 = param_2[6];
      xStack_32 = param_2[7];
      xStack_30 = param_2[8];
      xStack_2e = param_2[9];
      xStack_2c = param_2[10];
      xStack_2a = param_2[0xb];
      xStack_28 = param_2[0xc];
      xStack_26 = param_2[0xd];
      xStack_24 = param_2[0xe];
      xStack_22 = param_2[0xf];
      xStack_20 = param_2[0x10];
      xStack_1e = param_2[0x11];
      xStack_1c = param_2[0x12];
      xStack_1a = param_2[0x13];
      xStack_18 = param_2[0x14];
      xStack_16 = param_2[0x15];
      xStack_14 = param_2[0x16];
      xStack_12 = param_2[0x17];
      xStack_10 = param_2[0x18];
      xStack_e = param_2[0x19];
      xStack_c = param_2[0x1a];
      xStack_a = param_2[0x1b];
      xStack_8 = param_2[0x1c];
      xStack_6 = param_2[0x1d];
      xStack_4 = param_2[0x1e];
      xStack_2 = param_2[0x1f];
      uVar1 = (uint8)param_1 * 0x2000 + 0xac0 + iRam000000011dab08c0;
      if ((uVar1 & 0xf) == 0) {
        func_0x00011ca370a4(uVar1,param_2,0x40);
        return 0;
      }
      iVar4 = 0;
      do {
        *(xunknown4 *)(iVar2 + ((uint8)param_1 * 0x800 + (int8)(int4)iVar4 + 0x2b0) * 4) = (&xStack_40)[iVar4];
        iVar4 = iVar4 + 1;
      } while (iVar4 != 0x10);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab08a8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dab08b8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
