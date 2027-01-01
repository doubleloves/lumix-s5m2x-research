
xunknown8 F_10A7920(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  int8 iVar3;
  uint2 *puVar5;
  uint2 *puVar4;
  xunknown1 xStack0000000000000000;
  uint2 auStack_64 [4];
  uint2 uStack_5c;
  uint2 uStack_5a;
  uint2 uStack_58;
  uint2 uStack_56;
  uint2 uStack_54;
  uint2 uStack_52;
  uint2 uStack_50;
  uint2 uStack_4e;
  uint2 uStack_4c;
  uint2 uStack_4a;
  uint2 uStack_48;
  uint2 uStack_46;
  uint2 uStack_44;
  uint2 uStack_42;
  uint2 uStack_40;
  uint2 uStack_3e;
  uint2 uStack_3c;
  uint2 uStack_3a;
  uint2 uStack_38;
  uint2 uStack_36;
  uint2 uStack_34;
  uint2 uStack_32;
  uint2 uStack_30;
  uint2 uStack_2e;
  uint2 uStack_2c;
  uint2 uStack_2a;
  uint2 uStack_28;
  uint2 uStack_26;
  uint2 uStack_24;
  uint2 uStack_22;
  uint2 uStack_20;
  uint2 uStack_1e;
  uint2 uStack_1c;
  uint2 uStack_1a;
  uint2 uStack_18;
  uint2 uStack_16;
  uint2 uStack_14;
  uint2 uStack_12;
  uint2 uStack_10;
  uint2 uStack_e;
  uint2 uStack_c;
  uint2 uStack_a;
  uint2 uStack_8;
  uint2 uStack_6;
  uint2 uStack_4;
  
  iVar1 = iRam000000011daddd30;
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daddd18 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daddd20);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      puVar4 = auStack_64;
      do {
        puVar5 = puVar4 + 2;
        puVar4[0] = 0;
        puVar4[1] = 0;
        puVar4 = puVar5;
      } while (puVar5 != (uint2 *)&xStack0000000000000000);
      auStack_64[0] = auStack_64[0] & 0xfc00 | *param_2 & 0x3ff;
      auStack_64[1] = auStack_64[1] & 0xfc00 | param_2[1] & 0x3ff;
      auStack_64[2] = auStack_64[2] & 0xfc00 | param_2[2] & 0x3ff;
      auStack_64[3] = auStack_64[3] & 0xfc00 | param_2[3] & 0x3ff;
      uStack_5c = uStack_5c & 0xfc00 | param_2[4] & 0x3ff;
      uStack_5a = uStack_5a & 0xfc00 | param_2[5] & 0x3ff;
      uStack_58 = uStack_58 & 0xfc00 | param_2[6] & 0x3ff;
      uStack_56 = uStack_56 & 0xfc00 | param_2[7] & 0x3ff;
      uStack_54 = uStack_54 & 0xfc00 | param_2[8] & 0x3ff;
      uStack_52 = uStack_52 & 0xfc00 | param_2[9] & 0x3ff;
      uStack_50 = uStack_50 & 0xfc00 | param_2[10] & 0x3ff;
      uStack_4e = uStack_4e & 0xfc00 | param_2[0xb] & 0x3ff;
      uStack_4c = uStack_4c & 0xfc00 | param_2[0xc] & 0x3ff;
      uStack_4a = uStack_4a & 0xfc00 | param_2[0xd] & 0x3ff;
      uStack_48 = uStack_48 & 0xfc00 | param_2[0xe] & 0x3ff;
      uStack_46 = uStack_46 & 0xfc00 | param_2[0xf] & 0x3ff;
      uStack_44 = uStack_44 & 0xfc00 | param_2[0x10] & 0x3ff;
      uStack_42 = uStack_42 & 0xfc00 | param_2[0x11] & 0x3ff;
      uStack_40 = uStack_40 & 0xfc00 | param_2[0x12] & 0x3ff;
      uStack_3e = uStack_3e & 0xfc00 | param_2[0x13] & 0x3ff;
      uStack_3c = uStack_3c & 0xfc00 | param_2[0x14] & 0x3ff;
      uStack_3a = uStack_3a & 0xfc00 | param_2[0x15] & 0x3ff;
      uStack_38 = uStack_38 & 0xfc00 | param_2[0x16] & 0x3ff;
      uStack_36 = uStack_36 & 0xfc00 | param_2[0x17] & 0x3ff;
      uStack_34 = uStack_34 & 0xfc00 | param_2[0x18] & 0x3ff;
      uStack_32 = uStack_32 & 0xfc00 | param_2[0x19] & 0x3ff;
      uStack_30 = uStack_30 & 0xfc00 | param_2[0x1a] & 0x3ff;
      uStack_2e = uStack_2e & 0xfc00 | param_2[0x1b] & 0x3ff;
      uStack_2c = uStack_2c & 0xfc00 | param_2[0x1c] & 0x3ff;
      uStack_2a = uStack_2a & 0xfc00 | param_2[0x1d] & 0x3ff;
      uStack_28 = uStack_28 & 0xfc00 | param_2[0x1e] & 0x3ff;
      uStack_26 = uStack_26 & 0xfc00 | param_2[0x1f] & 0x3ff;
      uStack_24 = uStack_24 & 0xfc00 | param_2[0x20] & 0x3ff;
      uStack_22 = uStack_22 & 0xfc00 | param_2[0x21] & 0x3ff;
      uStack_20 = uStack_20 & 0xfc00 | param_2[0x22] & 0x3ff;
      uStack_1e = uStack_1e & 0xfc00 | param_2[0x23] & 0x3ff;
      uStack_1c = uStack_1c & 0xfc00 | param_2[0x24] & 0x3ff;
      uStack_1a = uStack_1a & 0xfc00 | param_2[0x25] & 0x3ff;
      uStack_18 = uStack_18 & 0xfc00 | param_2[0x26] & 0x3ff;
      uStack_16 = uStack_16 & 0xfc00 | param_2[0x27] & 0x3ff;
      uStack_14 = uStack_14 & 0xfc00 | param_2[0x28] & 0x3ff;
      uStack_12 = uStack_12 & 0xfc00 | param_2[0x29] & 0x3ff;
      uStack_10 = uStack_10 & 0xfc00 | param_2[0x2a] & 0x3ff;
      uStack_e = uStack_e & 0xfc00 | param_2[0x2b] & 0x3ff;
      uStack_c = uStack_c & 0xfc00 | param_2[0x2c] & 0x3ff;
      uStack_a = uStack_a & 0xfc00 | param_2[0x2d] & 0x3ff;
      uStack_8 = uStack_8 & 0xfc00 | param_2[0x2e] & 0x3ff;
      uStack_6 = uStack_6 & 0xfc00 | param_2[0x2f] & 0x3ff;
      uStack_4 = uStack_4 & 0xfc00 | param_2[0x30] & 0x3ff;
      iVar3 = 0;
      do {
        *(xunknown4 *)(iVar1 + ((uint8)(param_1 & 0xff) * 0x20000 + (int8)(int4)iVar3 + 0xb20) * 4) =
             *(xunknown4 *)(auStack_64 + iVar3 * 2);
        iVar3 = iVar3 + 1;
      } while (iVar3 != 0x19);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daddd18 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daddd28);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
