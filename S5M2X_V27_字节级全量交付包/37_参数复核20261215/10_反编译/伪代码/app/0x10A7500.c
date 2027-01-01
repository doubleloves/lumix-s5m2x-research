
xunknown8 F_10A7500(uint4 param_1,uint2 *param_2)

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
  
  iVar1 = iRam000000011dadd910;
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadd8f8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd900);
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
      auStack_64[0] = auStack_64[0] & 0xc000 | *param_2 & 0x3fff;
      auStack_64[1] = auStack_64[1] & 0xc000 | param_2[1] & 0x3fff;
      auStack_64[2] = auStack_64[2] & 0xc000 | param_2[2] & 0x3fff;
      auStack_64[3] = auStack_64[3] & 0xc000 | param_2[3] & 0x3fff;
      uStack_5c = uStack_5c & 0xc000 | param_2[4] & 0x3fff;
      uStack_5a = uStack_5a & 0xc000 | param_2[5] & 0x3fff;
      uStack_58 = uStack_58 & 0xc000 | param_2[6] & 0x3fff;
      uStack_56 = uStack_56 & 0xc000 | param_2[7] & 0x3fff;
      uStack_54 = uStack_54 & 0xc000 | param_2[8] & 0x3fff;
      uStack_52 = uStack_52 & 0xc000 | param_2[9] & 0x3fff;
      uStack_50 = uStack_50 & 0xc000 | param_2[10] & 0x3fff;
      uStack_4e = uStack_4e & 0xc000 | param_2[0xb] & 0x3fff;
      uStack_4c = uStack_4c & 0xc000 | param_2[0xc] & 0x3fff;
      uStack_4a = uStack_4a & 0xc000 | param_2[0xd] & 0x3fff;
      uStack_48 = uStack_48 & 0xc000 | param_2[0xe] & 0x3fff;
      uStack_46 = uStack_46 & 0xc000 | param_2[0xf] & 0x3fff;
      uStack_44 = uStack_44 & 0xc000 | param_2[0x10] & 0x3fff;
      uStack_42 = uStack_42 & 0xc000 | param_2[0x11] & 0x3fff;
      uStack_40 = uStack_40 & 0xc000 | param_2[0x12] & 0x3fff;
      uStack_3e = uStack_3e & 0xc000 | param_2[0x13] & 0x3fff;
      uStack_3c = uStack_3c & 0xc000 | param_2[0x14] & 0x3fff;
      uStack_3a = uStack_3a & 0xc000 | param_2[0x15] & 0x3fff;
      uStack_38 = uStack_38 & 0xc000 | param_2[0x16] & 0x3fff;
      uStack_36 = uStack_36 & 0xc000 | param_2[0x17] & 0x3fff;
      uStack_34 = uStack_34 & 0xc000 | param_2[0x18] & 0x3fff;
      uStack_32 = uStack_32 & 0xc000 | param_2[0x19] & 0x3fff;
      uStack_30 = uStack_30 & 0xc000 | param_2[0x1a] & 0x3fff;
      uStack_2e = uStack_2e & 0xc000 | param_2[0x1b] & 0x3fff;
      uStack_2c = uStack_2c & 0xc000 | param_2[0x1c] & 0x3fff;
      uStack_2a = uStack_2a & 0xc000 | param_2[0x1d] & 0x3fff;
      uStack_28 = uStack_28 & 0xc000 | param_2[0x1e] & 0x3fff;
      uStack_26 = uStack_26 & 0xc000 | param_2[0x1f] & 0x3fff;
      uStack_24 = uStack_24 & 0xc000 | param_2[0x20] & 0x3fff;
      uStack_22 = uStack_22 & 0xc000 | param_2[0x21] & 0x3fff;
      uStack_20 = uStack_20 & 0xc000 | param_2[0x22] & 0x3fff;
      uStack_1e = uStack_1e & 0xc000 | param_2[0x23] & 0x3fff;
      uStack_1c = uStack_1c & 0xc000 | param_2[0x24] & 0x3fff;
      uStack_1a = uStack_1a & 0xc000 | param_2[0x25] & 0x3fff;
      uStack_18 = uStack_18 & 0xc000 | param_2[0x26] & 0x3fff;
      uStack_16 = uStack_16 & 0xc000 | param_2[0x27] & 0x3fff;
      uStack_14 = uStack_14 & 0xc000 | param_2[0x28] & 0x3fff;
      uStack_12 = uStack_12 & 0xc000 | param_2[0x29] & 0x3fff;
      uStack_10 = uStack_10 & 0xc000 | param_2[0x2a] & 0x3fff;
      uStack_e = uStack_e & 0xc000 | param_2[0x2b] & 0x3fff;
      uStack_c = uStack_c & 0xc000 | param_2[0x2c] & 0x3fff;
      uStack_a = uStack_a & 0xc000 | param_2[0x2d] & 0x3fff;
      uStack_8 = uStack_8 & 0xc000 | param_2[0x2e] & 0x3fff;
      uStack_6 = uStack_6 & 0xc000 | param_2[0x2f] & 0x3fff;
      uStack_4 = uStack_4 & 0xc000 | param_2[0x30] & 0x3fff;
      iVar3 = 0;
      do {
        *(xunknown4 *)(iVar1 + ((uint8)(param_1 & 0xff) * 0x20000 + (int8)(int4)iVar3 + 0xb00) * 4) =
             *(xunknown4 *)(auStack_64 + iVar3 * 2);
        iVar3 = iVar3 + 1;
      } while (iVar3 != 0x19);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadd8f8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd908);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
