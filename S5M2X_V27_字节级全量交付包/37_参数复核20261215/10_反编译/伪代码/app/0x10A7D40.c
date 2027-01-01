
xunknown8 F_10A7D40(uint4 param_1,xunknown2 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  int8 iVar3;
  xunknown4 *pxVar5;
  xunknown4 *pxVar4;
  xunknown1 xStack0000000000000000;
  xunknown4 xStack_64;
  xunknown2 xStack_60;
  xunknown2 xStack_5e;
  xunknown2 xStack_5c;
  xunknown2 xStack_5a;
  xunknown2 xStack_58;
  xunknown2 xStack_56;
  xunknown2 xStack_54;
  xunknown2 xStack_52;
  xunknown2 xStack_50;
  xunknown2 xStack_4e;
  xunknown2 xStack_4c;
  xunknown2 xStack_4a;
  xunknown2 xStack_48;
  xunknown2 xStack_46;
  xunknown2 xStack_44;
  xunknown2 xStack_42;
  xunknown2 xStack_40;
  xunknown2 xStack_3e;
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
  
  iVar1 = iRam000000011daddfc8;
  if (param_2 == (xunknown2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daddfb0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daddfb8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      pxVar4 = &xStack_64;
      do {
        pxVar5 = pxVar4 + 1;
        *pxVar4 = 0;
        pxVar4 = pxVar5;
      } while (pxVar5 != (xunknown4 *)&xStack0000000000000000);
      xStack_64._0_2_ = *param_2;
      xStack_64._2_2_ = param_2[1];
      xStack_60 = param_2[2];
      xStack_5e = param_2[3];
      xStack_5c = param_2[4];
      xStack_5a = param_2[5];
      xStack_58 = param_2[6];
      xStack_56 = param_2[7];
      xStack_54 = param_2[8];
      xStack_52 = param_2[9];
      xStack_50 = param_2[10];
      xStack_4e = param_2[0xb];
      xStack_4c = param_2[0xc];
      xStack_4a = param_2[0xd];
      xStack_48 = param_2[0xe];
      xStack_46 = param_2[0xf];
      xStack_44 = param_2[0x10];
      xStack_42 = param_2[0x11];
      xStack_40 = param_2[0x12];
      xStack_3e = param_2[0x13];
      xStack_3c = param_2[0x14];
      xStack_3a = param_2[0x15];
      xStack_38 = param_2[0x16];
      xStack_36 = param_2[0x17];
      xStack_34 = param_2[0x18];
      xStack_32 = param_2[0x19];
      xStack_30 = param_2[0x1a];
      xStack_2e = param_2[0x1b];
      xStack_2c = param_2[0x1c];
      xStack_2a = param_2[0x1d];
      xStack_28 = param_2[0x1e];
      xStack_26 = param_2[0x1f];
      xStack_24 = param_2[0x20];
      xStack_22 = param_2[0x21];
      xStack_20 = param_2[0x22];
      xStack_1e = param_2[0x23];
      xStack_1c = param_2[0x24];
      xStack_1a = param_2[0x25];
      xStack_18 = param_2[0x26];
      xStack_16 = param_2[0x27];
      xStack_14 = param_2[0x28];
      xStack_12 = param_2[0x29];
      xStack_10 = param_2[0x2a];
      xStack_e = param_2[0x2b];
      xStack_c = param_2[0x2c];
      xStack_a = param_2[0x2d];
      xStack_8 = param_2[0x2e];
      xStack_6 = param_2[0x2f];
      xStack_4 = param_2[0x30];
      iVar3 = 0;
      do {
        *(xunknown4 *)(iVar1 + ((uint8)(param_1 & 0xff) * 0x20000 + (int8)(int4)iVar3 + 0xb40) * 4) =
             (&xStack_64)[iVar3];
        iVar3 = iVar3 + 1;
      } while (iVar3 != 0x19);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daddfb0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daddfc0);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
