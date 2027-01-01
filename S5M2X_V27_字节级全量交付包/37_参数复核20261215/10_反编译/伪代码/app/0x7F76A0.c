
void F_7F76A0(int8 param_1,int8 param_2)

{
  uint4 uVar1;
  char cVar2;
  uint1 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  int2 iVar6;
  xunknown2 xVar7;
  int2 iVar8;
  int8 iVar9;
  xunknown2 xVar10;
  uint4 uVar11;
  uint8 uVar12;
  uint2 *puVar13;
  uint8 uVar14;
  xunknown1 *pxVar15;
  int8 iVar16;
  uint2 *puVar17;
  xunknown2 *pxVar18;
  uint4 uVar19;
  uint8 uVar20;
  uint4 uVar21;
  int4 iVar22;
  int4 iVar23;
  uint4 uStack_40;
  uint4 uStack_3c;
  int8 iStack_38;
  int8 iStack_30;
  uint8 uStack_20;
  uint2 *puStack_18;
  uint2 *puStack_10;
  xunknown8 xStack_8;
  
  iVar8 = *(int2 *)(param_1 + 0x1fa) + -0x100;
  if (1 < (uint1)(*(char *)(param_1 + 8) - 0xfU)) {
    iVar8 = *(int2 *)(param_1 + 0x1fa);
  }
  iVar23 = (int4)iVar8;
  cVar2 = *(char *)(param_1 + 9);
  uVar1 = *(uint4 *)(param_1 + 0xa74);
  if (uVar1 == 0xc) {
    if (cVar2 == '\0') {
      if (*(char *)(param_1 + 10) == '\0') {
        uStack_20 = 0;
        puStack_18 = (uint2 *)0x0;
        puStack_10 = (uint2 *)0x0;
        xStack_8 = 0;
        func_0x00011d2629b0(xRam000000011d230618,7,iVar23,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfbfe);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfc00);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfc01);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfc02);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfc03);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfc04);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfc05);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfc06);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230638;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
      else {
        func_0x00011d2629b0(xRam000000011d230628,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230618,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11b72);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11b74);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11b75);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11b76);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11b77);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11b78);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11b79);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11b7a);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230630;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d230610,7,iVar23,&uStack_20);
      func_0x00011d262b60(xRam000000011d230618,7,&uStack_20,&uStack_40);
      iVar16 = iRam000000011d2305e8;
      *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10bb2);
      *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10bb4);
      *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10bb5);
      *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10bb6);
      *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10bb7);
      *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10bb8);
      *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10bb9);
      *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10bba);
      pxVar15 = (xunknown1 *)(param_2 + 0x9b);
      pxVar18 = pxRam000000011d230620;
      do {
        *pxVar15 = (char)*pxVar18;
        pxVar15[5] = (char)*pxVar18;
        pxVar15[10] = (char)*pxVar18;
        pxVar15 = pxVar15 + 1;
        pxVar18 = pxVar18 + 1;
      } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
    }
  }
  else if (uVar1 < 0xd) {
    if (uVar1 == 9) {
code_r0x00011d22e924:
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 10) == '\0') {
          uStack_20 = 0;
          puStack_18 = (uint2 *)0x0;
          puStack_10 = (uint2 *)0x0;
          xStack_8 = 0;
          func_0x00011d2629b0(xRam000000011d230738,7,iVar23,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfb4e);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfb50);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfb51);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfb52);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfb53);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfb54);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfb55);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfb56);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230758;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
        else {
          func_0x00011d2629b0(xRam000000011d230748,7,iVar23,&uStack_20);
          func_0x00011d262b60(xRam000000011d230738,7,&uStack_20,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11ace);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11ad0);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11ad1);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11ad2);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11ad3);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11ad4);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11ad5);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11ad6);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230750;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d230730,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230738,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10b0e);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10b10);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10b11);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10b12);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10b13);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10b14);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10b15);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10b16);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230740;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else if (uVar1 < 10) {
      if (uVar1 == 6) goto code_r0x00011d22e924;
code_r0x00011d22e864:
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 10) == '\0') {
          uStack_20 = 0;
          puStack_18 = (uint2 *)0x0;
          puStack_10 = (uint2 *)0x0;
          xStack_8 = 0;
          func_0x00011d2629b0(xRam000000011d230798,7,iVar23,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfd2a);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfd2c);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfd2d);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfd2e);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfd2f);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfd30);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfd31);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfd32);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d2307b8;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
        else {
          func_0x00011d2629b0(xRam000000011d2307a8,7,iVar23,&uStack_20);
          func_0x00011d262b60(xRam000000011d230798,7,&uStack_20,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11c9e);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11ca0);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11ca1);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11ca2);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11ca3);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11ca4);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11ca5);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11ca6);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d2307b0;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while (pxVar15 != (xunknown1 *)(param_2 + 0x9f));
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d230790,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230798,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10cde);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10ce0);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10ce1);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10ce2);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10ce3);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10ce4);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10ce5);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10ce6);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d2307a0;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while (pxVar15 != (xunknown1 *)(param_2 + 0x9f));
      }
    }
    else if (uVar1 == 10) {
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 10) == '\0') {
          uStack_20 = 0;
          puStack_18 = (uint2 *)0x0;
          puStack_10 = (uint2 *)0x0;
          xStack_8 = 0;
          func_0x00011d2629b0(xRam000000011d230768,7,iVar23,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfb9a);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfb9c);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfb9d);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfb9e);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfb9f);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfba0);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfba1);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfba2);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230788;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
        else {
          func_0x00011d2629b0(xRam000000011d230778,7,iVar23,&uStack_20);
          func_0x00011d262b60(xRam000000011d230768,7,&uStack_20,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11b0e);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11b10);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11b11);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11b12);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11b13);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11b14);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11b15);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11b16);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230780;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d230760,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230768,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10b4e);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10b50);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10b51);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10b52);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10b53);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10b54);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10b55);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10b56);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230770;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else {
      if (uVar1 != 0xb) goto code_r0x00011d22e864;
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 10) == '\0') {
          uStack_20 = 0;
          puStack_18 = (uint2 *)0x0;
          puStack_10 = (uint2 *)0x0;
          xStack_8 = 0;
          func_0x00011d2629b0(xRam000000011d2305e0,7,iVar23,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfbcc);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfbce);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfbcf);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfbd0);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfbd1);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfbd2);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfbd3);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfbd4);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230608;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
        else {
          func_0x00011d2629b0(xRam000000011d2305f8,7,iVar23,&uStack_20);
          func_0x00011d262b60(xRam000000011d2305e0,7,&uStack_20,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11b40);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11b42);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11b43);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11b44);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11b45);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11b46);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11b47);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11b48);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230600;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d2305d8,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d2305e0,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10b80);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10b82);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10b83);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10b84);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10b85);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10b86);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10b87);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10b88);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d2305f0;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
  }
  else if (uVar1 == 0xf) {
    if (cVar2 == '\0') {
      if (*(char *)(param_1 + 10) == '\0') {
        uStack_20 = 0;
        puStack_18 = (uint2 *)0x0;
        puStack_10 = (uint2 *)0x0;
        xStack_8 = 0;
        func_0x00011d2629b0(xRam000000011d2306a8,7,iVar23,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfc94);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfc96);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfc97);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfc98);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfc99);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfc9a);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfc9b);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfc9c);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d2306c8;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
      else {
        func_0x00011d2629b0(xRam000000011d2306b8,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d2306a8,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11c08);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11c0a);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11c0b);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11c0c);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11c0d);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11c0e);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11c0f);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11c10);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d2306c0;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d2306a0,7,iVar23,&uStack_20);
      func_0x00011d262b60(xRam000000011d2306a8,7,&uStack_20,&uStack_40);
      iVar16 = iRam000000011d2305e8;
      *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10c48);
      *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10c4a);
      *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10c4b);
      *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10c4c);
      *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10c4d);
      *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10c4e);
      *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10c4f);
      *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10c50);
      pxVar15 = (xunknown1 *)(param_2 + 0x9b);
      pxVar18 = pxRam000000011d2306b0;
      do {
        *pxVar15 = (char)*pxVar18;
        pxVar15[5] = (char)*pxVar18;
        pxVar15[10] = (char)*pxVar18;
        pxVar15 = pxVar15 + 1;
        pxVar18 = pxVar18 + 1;
      } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
    }
  }
  else if (uVar1 < 0x10) {
    if (uVar1 == 0xd) {
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 10) == '\0') {
          uStack_20 = 0;
          puStack_18 = (uint2 *)0x0;
          puStack_10 = (uint2 *)0x0;
          xStack_8 = 0;
          func_0x00011d2629b0(xRam000000011d230648,7,iVar23,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfc30);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfc32);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfc33);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfc34);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfc35);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfc36);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfc37);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfc38);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230668;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
        else {
          func_0x00011d2629b0(xRam000000011d230658,7,iVar23,&uStack_20);
          func_0x00011d262b60(xRam000000011d230648,7,&uStack_20,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11ba4);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11ba6);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11ba7);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11ba8);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11ba9);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11baa);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11bab);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11bac);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230660;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d230640,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230648,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10be4);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10be6);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10be7);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10be8);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10be9);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10bea);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10beb);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10bec);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230650;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else {
      if (uVar1 != 0xe) goto code_r0x00011d22e864;
      if (cVar2 == '\0') {
        if (*(char *)(param_1 + 10) == '\0') {
          uStack_20 = 0;
          puStack_18 = (uint2 *)0x0;
          puStack_10 = (uint2 *)0x0;
          xStack_8 = 0;
          func_0x00011d2629b0(xRam000000011d230678,7,iVar23,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfc62);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfc64);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfc65);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfc66);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfc67);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfc68);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfc69);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfc6a);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230698;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
        else {
          func_0x00011d2629b0(xRam000000011d230688,7,iVar23,&uStack_20);
          func_0x00011d262b60(xRam000000011d230678,7,&uStack_20,&uStack_40);
          iVar16 = iRam000000011d2305e8;
          *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11bd6);
          *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11bd8);
          *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11bd9);
          *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11bda);
          *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11bdb);
          *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11bdc);
          *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11bdd);
          *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11bde);
          pxVar15 = (xunknown1 *)(param_2 + 0x9b);
          pxVar18 = pxRam000000011d230690;
          do {
            *pxVar15 = (char)*pxVar18;
            pxVar15[5] = (char)*pxVar18;
            pxVar15[10] = (char)*pxVar18;
            pxVar15 = pxVar15 + 1;
            pxVar18 = pxVar18 + 1;
          } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d230670,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230678,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10c16);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10c18);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10c19);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10c1a);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10c1b);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10c1c);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10c1d);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10c1e);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230680;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
  }
  else if (uVar1 == 0x10) {
    if (cVar2 == '\0') {
      if (*(char *)(param_1 + 10) == '\0') {
        uStack_20 = 0;
        puStack_18 = (uint2 *)0x0;
        puStack_10 = (uint2 *)0x0;
        xStack_8 = 0;
        func_0x00011d2629b0(xRam000000011d2306d8,7,iVar23,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfcc6);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfcc8);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfcc9);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfcca);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfccb);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfccc);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfccd);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfcce);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d2306f8;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
      else {
        func_0x00011d2629b0(xRam000000011d2306e8,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d2306d8,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11c3a);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11c3c);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11c3d);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11c3e);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11c3f);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11c40);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11c41);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11c42);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d2306f0;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d2306d0,7,iVar23,&uStack_20);
      func_0x00011d262b60(xRam000000011d2306d8,7,&uStack_20,&uStack_40);
      iVar16 = iRam000000011d2305e8;
      *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10c7a);
      *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10c7c);
      *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10c7d);
      *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10c7e);
      *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10c7f);
      *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10c80);
      *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10c81);
      *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10c82);
      pxVar15 = (xunknown1 *)(param_2 + 0x9b);
      pxVar18 = pxRam000000011d2306e0;
      do {
        *pxVar15 = (char)*pxVar18;
        pxVar15[5] = (char)*pxVar18;
        pxVar15[10] = (char)*pxVar18;
        pxVar15 = pxVar15 + 1;
        pxVar18 = pxVar18 + 1;
      } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
    }
  }
  else {
    if (uVar1 != 0x11) goto code_r0x00011d22e864;
    if (cVar2 == '\0') {
      if (*(char *)(param_1 + 10) == '\0') {
        uStack_20 = 0;
        puStack_18 = (uint2 *)0x0;
        puStack_10 = (uint2 *)0x0;
        xStack_8 = 0;
        func_0x00011d2629b0(xRam000000011d230708,7,iVar23,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfcf8);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0xfcfa);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0xfcfb);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0xfcfc);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0xfcfd);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0xfcfe);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0xfcff);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0xfd00);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230728;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
      else {
        func_0x00011d2629b0(xRam000000011d230718,7,iVar23,&uStack_20);
        func_0x00011d262b60(xRam000000011d230708,7,&uStack_20,&uStack_40);
        iVar16 = iRam000000011d2305e8;
        *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11c6c);
        *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x11c6e);
        *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x11c6f);
        *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x11c70);
        *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x11c71);
        *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x11c72);
        *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x11c73);
        *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x11c74);
        pxVar15 = (xunknown1 *)(param_2 + 0x9b);
        pxVar18 = pxRam000000011d230720;
        do {
          *pxVar15 = (char)*pxVar18;
          pxVar15[5] = (char)*pxVar18;
          pxVar15[10] = (char)*pxVar18;
          pxVar15 = pxVar15 + 1;
          pxVar18 = pxVar18 + 1;
        } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d230700,7,iVar23,&uStack_20);
      func_0x00011d262b60(xRam000000011d230708,7,&uStack_20,&uStack_40);
      iVar16 = iRam000000011d2305e8;
      *(char *)(param_2 + 0x36) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10cac);
      *(xunknown1 *)(param_2 + 0x3e) = *(xunknown1 *)(iVar16 + 0x10cae);
      *(xunknown1 *)(param_2 + 0x3f) = *(xunknown1 *)(iVar16 + 0x10caf);
      *(xunknown1 *)(param_2 + 0x40) = *(xunknown1 *)(iVar16 + 0x10cb0);
      *(xunknown1 *)(param_2 + 0x41) = *(xunknown1 *)(iVar16 + 0x10cb1);
      *(xunknown1 *)(param_2 + 0x4f) = *(xunknown1 *)(iVar16 + 0x10cb2);
      *(xunknown1 *)(param_2 + 0x50) = *(xunknown1 *)(iVar16 + 0x10cb3);
      *(xunknown1 *)(param_2 + 0x51) = *(xunknown1 *)(iVar16 + 0x10cb4);
      pxVar15 = (xunknown1 *)(param_2 + 0x9b);
      pxVar18 = pxRam000000011d230710;
      do {
        *pxVar15 = (char)*pxVar18;
        pxVar15[5] = (char)*pxVar18;
        pxVar15[10] = (char)*pxVar18;
        pxVar15 = pxVar15 + 1;
        pxVar18 = pxVar18 + 1;
      } while ((xunknown1 *)(param_2 + 0x9f) != pxVar15);
    }
  }
  iVar16 = 0;
  uVar20 = (uint8)uStack_40;
  uVar12 = (uint8)uStack_3c;
  do {
    *(char *)(param_2 + iVar16 + 0x32) =
         (char)(*(uint2 *)(iStack_30 + iVar16 * 2) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + iVar16 * 2) + 0x40000000
               >> 0x1f);
    iVar16 = iVar16 + 1;
  } while (iVar16 != 4);
  if ((*(uint4 *)(param_1 + 8) & 0xffff00) == 0) {
    *(char *)(param_2 + 0x37) =
         (char)(*(uint2 *)(iStack_30 + 8) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 8) + 0x40000000 >> 0x1f);
    *(char *)(param_2 + 0x38) =
         (char)(*(uint2 *)(iStack_30 + 10) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 10) + 0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x3a) =
         (int2)(*(uint2 *)(iStack_30 + 0xe) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 0xe) + 0x40000000 >> 0x1f);
    uVar1 = (uint4)(*(uint2 *)(iStack_30 + 0xc) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 0xc) + 0x40000000 >> 0x1f)
            & 0xff;
    iVar8 = (int2)(*(uint2 *)(iStack_30 + 0x10) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 0x10) + 0x40000000 >> 0x1f)
    ;
    *(char *)(param_2 + 0x42) =
         (char)(*(uint2 *)(iStack_30 + 0x12) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 0x12) + 0x40000000 >> 0x1f);
    uVar21 = (uint4)(*(uint2 *)(iStack_30 + 0x14) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 0x14) + 0x40000000 >>
                    0x1f) & 0xff;
    *(char *)(param_2 + 0x52) =
         (char)(*(uint2 *)(iStack_30 + 0x16) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + 0x16) + 0x40000000 >> 0x1f);
    iVar16 = 0x18;
    do {
      *(int2 *)(param_2 + iVar16 + 0x50) =
           (int2)(*(uint2 *)(iStack_30 + iVar16) * uVar12 + uVar20 * *(uint2 *)(iStack_38 + iVar16) + 0x40000000 >>
                 0x1f);
      iVar16 = iVar16 + 2;
    } while (iVar16 != 0x20);
  }
  else {
    uVar20 = uStack_20 & 0xffffffff;
    uVar12 = uStack_20 >> 0x20;
    *(char *)(param_2 + 0x37) = (char)(*puStack_10 * uVar12 + uVar20 * *puStack_18 + 0x40000000 >> 0x1f);
    *(char *)(param_2 + 0x38) = (char)(puStack_10[1] * uVar12 + uVar20 * puStack_18[1] + 0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x3a) = (int2)(puStack_10[3] * uVar12 + uVar20 * puStack_18[3] + 0x40000000 >> 0x1f);
    uVar1 = (uint4)(puStack_10[2] * uVar12 + uVar20 * puStack_18[2] + 0x40000000 >> 0x1f);
    iVar8 = (int2)(puStack_10[4] * uVar12 + uVar20 * puStack_18[4] + 0x40000000 >> 0x1f);
    *(char *)(param_2 + 0x42) = (char)(puStack_10[5] * uVar12 + uVar20 * puStack_18[5] + 0x40000000 >> 0x1f);
    uVar21 = (uint4)(puStack_10[6] * uVar12 + uVar20 * puStack_18[6] + 0x40000000 >> 0x1f);
    *(char *)(param_2 + 0x52) = (char)(puStack_10[7] * uVar12 + uVar20 * puStack_18[7] + 0x40000000 >> 0x1f);
    iVar16 = 0x10;
    do {
      *(int2 *)(param_2 + iVar16 + 0x58) =
           (int2)(*(uint2 *)((int8)puStack_10 + iVar16) * uVar12 + uVar20 * *(uint2 *)((int8)puStack_18 + iVar16) +
                  0x40000000 >> 0x1f);
      iVar16 = iVar16 + 2;
    } while (iVar16 != 0x18);
  }
  uVar21 = uVar21 & 0xff;
  if ((*(char *)(param_1 + 0xa70) == '\0') && (*(char *)(param_1 + 0xa71) == '\0')) {
    uVar3 = *(uint1 *)(param_1 + 0x10);
    if (*(char *)(param_1 + 9) == '\0') {
      if (uVar3 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d22f8f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011d2307c8 + (uint8)(uint4)uVar3 * 2) * 4 + 0x11d22f8f4))();
        return;
      }
      goto code_r0x00011d22f04c;
    }
    if (uVar3 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d22fb5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d2307c0 + (uint8)(uint4)uVar3 * 2) * 4 + 0x11d22fb60))();
      return;
    }
    uVar4 = *(uint2 *)(iRam000000011d2305e8 + 0x13e92);
  }
  else {
code_r0x00011d22f04c:
    uVar4 = *(uint2 *)(iRam000000011d2305e8 + 0x13e3e);
  }
  uVar11 = uVar4 & 0xff;
  uVar20 = (uint8)(uVar4 >> 8) << 9;
  if ((uVar11 != 0x80) && (uVar20 = 0xffffffff, (uVar4 & 0xff) != 0)) {
    uVar20 = 0;
    if ((uint8)uVar11 != 0) {
      uVar20 = ((uint8)(uVar4 >> 8) * 0x10000 + (uint8)(uVar11 >> 1)) / (uint8)uVar11;
    }
  }
  puVar13 = (uint2 *)(param_2 + 0x68);
  do {
    uVar12 = *puVar13 * uVar20 + 0x8000 >> 0x10;
    if (0x7fe < uVar12) {
      uVar12 = 0x7ff;
    }
    puVar17 = puVar13 + 1;
    *puVar13 = (uint2)uVar12;
    puVar13 = puVar17;
  } while (puVar17 != (uint2 *)(param_2 + 0x70));
  uVar4 = *(uint2 *)(param_2 + 0x6e);
  *(uint2 *)(param_2 + 0x70) = uVar4;
  puVar13 = (uint2 *)(param_2 + 0x5e);
  do {
    *puVar13 = puVar13[5];
    puVar13[10] = puVar13[5];
    puVar13 = puVar13 + 1;
  } while (puVar13 != (uint2 *)(param_2 + 0x68));
  if (*(char *)(param_1 + 9) == '\0') {
    if (*(char *)(param_1 + 10) == '\0') {
      *(char *)(param_2 + 0xe) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfb1c);
    }
    else {
      *(char *)(param_2 + 0xe) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x11acc);
    }
  }
  else {
    *(char *)(param_2 + 0xe) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0x10b0c);
  }
  iVar9 = iRam000000011d2305e8;
  *(char *)(param_2 + 0x54) = (char)*(xunknown2 *)(iRam000000011d2305e8 + 0xfb58);
  *(char *)(param_2 + 0x2f) = (char)*(xunknown2 *)(iVar9 + 0xfb48);
  *(char *)(param_2 + 0x30) = (char)*(xunknown2 *)(iVar9 + 0xfb4a);
  *(char *)(param_2 + 0x31) = (char)*(xunknown2 *)(iVar9 + 0xfb4c);
  iVar16 = 0;
  do {
    *(xunknown2 *)(param_2 + iVar16 + 0x10) = *(xunknown2 *)(iVar16 + 0xfb1e + iVar9);
    iVar16 = iVar16 + 2;
  } while (iVar16 != 0x12);
  *(char *)(param_2 + 0x22) = (char)*(xunknown2 *)(iVar9 + 0xfb30);
  *(char *)(param_2 + 0x28) = (char)*(xunknown2 *)(iVar9 + 0xfb36);
  *(char *)(param_2 + 0x25) = (char)*(xunknown2 *)(iVar9 + 0xfb3c);
  *(char *)(param_2 + 0x2b) = (char)*(xunknown2 *)(iVar9 + 0xfb42);
  *(xunknown2 *)(param_2 + 0x56) = *(xunknown2 *)(iVar9 + 0xfb5a);
  *(char *)(param_2 + 0x23) = (char)*(xunknown2 *)(iVar9 + 0xfb32);
  *(char *)(param_2 + 0x29) = (char)*(xunknown2 *)(iVar9 + 0xfb38);
  *(char *)(param_2 + 0x26) = (char)*(xunknown2 *)(iVar9 + 0xfb3e);
  *(char *)(param_2 + 0x2c) = (char)*(xunknown2 *)(iVar9 + 0xfb44);
  *(xunknown2 *)(param_2 + 0x58) = *(xunknown2 *)(iVar9 + 0xfb5c);
  *(char *)(param_2 + 0x24) = (char)*(xunknown2 *)(iVar9 + 0xfb34);
  *(char *)(param_2 + 0x2a) = (char)*(xunknown2 *)(iVar9 + 0xfb3a);
  *(char *)(param_2 + 0x27) = (char)*(xunknown2 *)(iVar9 + 0xfb40);
  *(char *)(param_2 + 0x2d) = (char)*(xunknown2 *)(iVar9 + 0xfb46);
  *(xunknown2 *)(param_2 + 0x5a) = *(xunknown2 *)(iVar9 + 0xfb5e);
  *(char *)(param_2 + 0x5c) = (char)*(xunknown2 *)(iVar9 + 0xfb60);
  *(char *)(param_2 + 0x5d) = (char)*(xunknown2 *)(iVar9 + 0xfb62);
  if ((uint4)*(uint1 *)(param_2 + 0x3e) == (uint4)*(uint1 *)(param_2 + 0x3f)) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
  }
  else {
    uVar3 = *(uint1 *)(param_2 + 0x4f);
    uVar20 = (uint8)uVar3;
    if (uVar3 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar11 = (uint4)*(uint1 *)(param_2 + 0x3f) - (uint4)*(uint1 *)(param_2 + 0x3e);
      uVar12 = -(uint8)(uVar11 >> 0x1f);
      uVar14 = uVar12 & 0xffff000000000000 | (uint8)uVar11 << 0x10;
      if ((int8)uVar12 < 0) {
        uVar11 = 0;
        if (uVar20 != 0) {
          uVar11 = (uint4)((int8)(uVar14 - (int8)(((int4)(uVar3 + 1) >> 1) + -1)) / (int8)uVar20);
        }
      }
      else {
        uVar11 = 0;
        if (uVar20 != 0) {
          uVar11 = (uint4)(((uVar3 >> 1) + uVar14) / uVar20);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar11 >> 0x1f);
      if (uVar11 != 0x7fffffff) {
        func_0x00011d3c1460((int4)(uVar11 + 0x800) >> 0xc < 0x1000);
        if ((int4)uVar11 < 1) {
          xVar10 = 0;
        }
        else {
          if (0xfff000 < (int4)uVar11) {
            uVar11 = 0xfff000;
          }
          xVar10 = (xunknown2)(uVar11 + 0x800 >> 0xc);
        }
        goto code_r0x00011d22db9c;
      }
    }
    func_0x00011d3c1460(1);
    xVar10 = 0xfff;
  }
code_r0x00011d22db9c:
  *(xunknown2 *)(param_2 + 0x44) = xVar10;
  if ((uint4)*(uint1 *)(param_2 + 0x3f) == (uint4)*(uint1 *)(param_2 + 0x40)) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
code_r0x00011d22dc74:
    *(xunknown2 *)(param_2 + 0x46) = xVar10;
    uVar19 = (uint4)*(uint1 *)(param_2 + 0x40);
    uVar11 = (uint4)*(uint1 *)(param_2 + 0x41);
    if (*(uint1 *)(param_2 + 0x40) == *(uint1 *)(param_2 + 0x41)) goto code_r0x00011d22f704;
code_r0x00011d22dc88:
    if ((uint4)*(uint1 *)(param_2 + 0x50) == (uint4)*(uint1 *)(param_2 + 0x51)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar11 = uVar11 - uVar19;
      iVar23 = (uint4)*(uint1 *)(param_2 + 0x51) - (uint4)*(uint1 *)(param_2 + 0x50);
      if (iVar23 < 1) {
        uVar20 = -(uint8)(-uVar11 >> 0x1f);
        uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar11 << 0x10;
        iVar16 = (int8)-iVar23;
        if ((int8)uVar20 < 0) {
          uVar11 = 0;
          if (iVar16 != 0) {
            uVar11 = (uint4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
          }
        }
        else {
          uVar11 = 0;
          if (iVar16 != 0) {
            uVar11 = (uint4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
          }
        }
      }
      else {
        uVar20 = -(uint8)(uVar11 >> 0x1f) & 0xffff000000000000 | (uint8)uVar11 << 0x10;
        uVar12 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar11 >> 0x1f) < 0) {
          uVar11 = 0;
          if (uVar12 != 0) {
            uVar11 = (uint4)((int8)(uVar20 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar12);
          }
        }
        else {
          uVar11 = 0;
          if (uVar12 != 0) {
            uVar11 = (uint4)((uVar20 + (int8)(iVar23 >> 1)) / uVar12);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar11 >> 0x1f);
      if (uVar11 != 0x7fffffff) {
        func_0x00011d3c1460((int4)(uVar11 + 0x800) >> 0xc < 0x1000);
        if ((int4)uVar11 < 1) {
          xVar10 = 0;
        }
        else {
          if (0xfff000 < (int4)uVar11) {
            uVar11 = 0xfff000;
          }
          xVar10 = (xunknown2)(uVar11 + 0x800 >> 0xc);
        }
        goto code_r0x00011d22dd4c;
      }
    }
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x48) = 0xfff;
    uVar11 = (uint4)*(uint1 *)(param_2 + 0x42);
    uVar19 = (uint4)*(uint1 *)(param_2 + 0x41);
    if (uVar19 != uVar11) goto code_r0x00011d22dd60;
code_r0x00011d22f63c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
code_r0x00011d22de24:
    *(xunknown2 *)(param_2 + 0x4a) = xVar10;
    uVar11 = (uint4)*(uint1 *)(param_2 + 0x42);
    if (*(uint1 *)(param_2 + 0x42) == uVar21) goto code_r0x00011d22f574;
code_r0x00011d22de34:
    uVar3 = *(uint1 *)(param_2 + 0x52);
    if (uVar3 == 0xff) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      iVar23 = 0xff - (uint4)uVar3;
      uVar20 = -(uint8)(uVar21 - uVar11 >> 0x1f);
      uVar12 = uVar20 & 0xffff000000000000 | (uint8)(uVar21 - uVar11) << 0x10;
      uVar14 = (uint8)iVar23;
      if ((int8)uVar20 < 0) {
        uVar21 = 0;
        if (uVar14 != 0) {
          uVar21 = (uint4)((int8)(uVar12 - (int8)(((int4)(0x100 - (uint4)uVar3) >> 1) + -1)) / (int8)uVar14);
        }
      }
      else {
        uVar21 = 0;
        if (uVar14 != 0) {
          uVar21 = (uint4)((uVar12 + (int8)(iVar23 >> 1)) / uVar14);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar21 >> 0x1f);
      if (uVar21 != 0x7fffffff) {
        func_0x00011d3c1460((int4)(uVar21 + 0x800) >> 0xc < 0x1000);
        if ((int4)uVar21 < 1) {
          xVar10 = 0;
        }
        else {
          if (0xfff000 < (int4)uVar21) {
            uVar21 = 0xfff000;
          }
          xVar10 = (xunknown2)(uVar21 + 0x800 >> 0xc);
        }
        goto code_r0x00011d22def0;
      }
    }
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x4c) = 0xfff;
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x6a);
    uVar11 = (uint4)*(uint2 *)(param_2 + 0x68);
    if (uVar11 != uVar21) goto code_r0x00011d22df04;
code_r0x00011d22f464:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x7c) = 0;
    *(xunknown2 *)(param_2 + 0x86) = 0;
    *(xunknown2 *)(param_2 + 0x90) = 0;
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x6c);
    uVar11 = (uint4)*(uint2 *)(param_2 + 0x6a);
    if (uVar11 != uVar21) goto code_r0x00011d22dfa8;
code_r0x00011d22f4c4:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
  }
  else {
    if ((uint4)*(uint1 *)(param_2 + 0x4f) == (uint4)*(uint1 *)(param_2 + 0x50)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar11 = (uint4)*(uint1 *)(param_2 + 0x40) - (uint4)*(uint1 *)(param_2 + 0x3f);
      iVar23 = (uint4)*(uint1 *)(param_2 + 0x50) - (uint4)*(uint1 *)(param_2 + 0x4f);
      if (iVar23 < 1) {
        uVar20 = -(uint8)(-uVar11 >> 0x1f);
        uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar11 << 0x10;
        iVar16 = (int8)-iVar23;
        if ((int8)uVar20 < 0) {
          uVar11 = 0;
          if (iVar16 != 0) {
            uVar11 = (uint4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
          }
        }
        else {
          uVar11 = 0;
          if (iVar16 != 0) {
            uVar11 = (uint4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
          }
        }
      }
      else {
        uVar20 = -(uint8)(uVar11 >> 0x1f) & 0xffff000000000000 | (uint8)uVar11 << 0x10;
        uVar12 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar11 >> 0x1f) < 0) {
          uVar11 = 0;
          if (uVar12 != 0) {
            uVar11 = (uint4)((int8)(uVar20 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar12);
          }
        }
        else {
          uVar11 = 0;
          if (uVar12 != 0) {
            uVar11 = (uint4)((uVar20 + (int8)(iVar23 >> 1)) / uVar12);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar11 >> 0x1f);
      if (uVar11 != 0x7fffffff) {
        func_0x00011d3c1460((int4)(uVar11 + 0x800) >> 0xc < 0x1000);
        if ((int4)uVar11 < 1) {
          xVar10 = 0;
        }
        else {
          if (0xfff000 < (int4)uVar11) {
            uVar11 = 0xfff000;
          }
          xVar10 = (xunknown2)(uVar11 + 0x800 >> 0xc);
        }
        goto code_r0x00011d22dc74;
      }
    }
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x46) = 0xfff;
    uVar11 = (uint4)*(uint1 *)(param_2 + 0x41);
    uVar19 = (uint4)*(uint1 *)(param_2 + 0x40);
    if (uVar19 != uVar11) goto code_r0x00011d22dc88;
code_r0x00011d22f704:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
code_r0x00011d22dd4c:
    *(xunknown2 *)(param_2 + 0x48) = xVar10;
    uVar19 = (uint4)*(uint1 *)(param_2 + 0x41);
    uVar11 = (uint4)*(uint1 *)(param_2 + 0x42);
    if (*(uint1 *)(param_2 + 0x41) == *(uint1 *)(param_2 + 0x42)) goto code_r0x00011d22f63c;
code_r0x00011d22dd60:
    if ((uint4)*(uint1 *)(param_2 + 0x51) == (uint4)*(uint1 *)(param_2 + 0x52)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar11 = uVar11 - uVar19;
      iVar23 = (uint4)*(uint1 *)(param_2 + 0x52) - (uint4)*(uint1 *)(param_2 + 0x51);
      if (iVar23 < 1) {
        uVar20 = -(uint8)(-uVar11 >> 0x1f);
        uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar11 << 0x10;
        iVar16 = (int8)-iVar23;
        if ((int8)uVar20 < 0) {
          uVar11 = 0;
          if (iVar16 != 0) {
            uVar11 = (uint4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
          }
        }
        else {
          uVar11 = 0;
          if (iVar16 != 0) {
            uVar11 = (uint4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
          }
        }
      }
      else {
        uVar20 = -(uint8)(uVar11 >> 0x1f) & 0xffff000000000000 | (uint8)uVar11 << 0x10;
        uVar12 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar11 >> 0x1f) < 0) {
          uVar11 = 0;
          if (uVar12 != 0) {
            uVar11 = (uint4)((int8)(uVar20 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar12);
          }
        }
        else {
          uVar11 = 0;
          if (uVar12 != 0) {
            uVar11 = (uint4)((uVar20 + (int8)(iVar23 >> 1)) / uVar12);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(~uVar11 >> 0x1f);
      if (uVar11 != 0x7fffffff) {
        func_0x00011d3c1460((int4)(uVar11 + 0x800) >> 0xc < 0x1000);
        if ((int4)uVar11 < 1) {
          xVar10 = 0;
        }
        else {
          if (0xfff000 < (int4)uVar11) {
            uVar11 = 0xfff000;
          }
          xVar10 = (xunknown2)(uVar11 + 0x800 >> 0xc);
        }
        goto code_r0x00011d22de24;
      }
    }
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x4a) = 0xfff;
    uVar11 = (uint4)*(uint1 *)(param_2 + 0x42);
    if (uVar11 != uVar21) goto code_r0x00011d22de34;
code_r0x00011d22f574:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar10 = 0;
code_r0x00011d22def0:
    *(xunknown2 *)(param_2 + 0x4c) = xVar10;
    uVar11 = (uint4)*(uint2 *)(param_2 + 0x68);
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x6a);
    if (*(uint2 *)(param_2 + 0x68) == *(uint2 *)(param_2 + 0x6a)) goto code_r0x00011d22f464;
code_r0x00011d22df04:
    uVar3 = *(uint1 *)(param_2 + 0xa0);
    uVar20 = (uint8)uVar3;
    if (uVar3 == 0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d22f8a8:
      func_0x00011d3c1460(1);
      xVar10 = 0xfff;
    }
    else {
      uVar12 = -(uint8)(uVar21 - uVar11 >> 0x1f);
      uVar14 = uVar12 & 0xffff000000000000 | (uint8)(uVar21 - uVar11) << 0x10;
      if ((int8)uVar12 < 0) {
        iVar23 = 0;
        if (uVar20 != 0) {
          iVar23 = (int4)((int8)(uVar14 - (int8)(((int4)(uVar3 + 1) >> 1) + -1)) / (int8)uVar20);
        }
      }
      else {
        iVar23 = 0;
        if (uVar20 != 0) {
          iVar23 = (int4)(((uVar3 >> 1) + uVar14) / uVar20);
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar23 == 0x7fffffff) goto code_r0x00011d22f8a8;
      func_0x00011d3c1460(iVar23 < 0x1ffe01);
      xVar10 = 0xf000;
      if (-0x200000 < iVar23) {
        if (0x1ffe00 < iVar23) {
          iVar23 = 0x1ffe00;
        }
        xVar10 = (xunknown2)(((uint8)(iVar23 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0x7c) = xVar10;
    *(xunknown2 *)(param_2 + 0x86) = xVar10;
    *(xunknown2 *)(param_2 + 0x90) = xVar10;
    uVar11 = (uint4)*(uint2 *)(param_2 + 0x6a);
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x6c);
    if (*(uint2 *)(param_2 + 0x6a) == *(uint2 *)(param_2 + 0x6c)) goto code_r0x00011d22f4c4;
code_r0x00011d22dfa8:
    if ((uint4)*(uint1 *)(param_2 + 0xa0) == (uint4)*(uint1 *)(param_2 + 0xa1)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d22f394:
      func_0x00011d3c1460(1);
      xVar10 = 0xfff;
    }
    else {
      uVar21 = uVar21 - uVar11;
      iVar23 = (uint4)*(uint1 *)(param_2 + 0xa1) - (uint4)*(uint1 *)(param_2 + 0xa0);
      if (iVar23 < 1) {
        uVar20 = -(uint8)(-uVar21 >> 0x1f);
        uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar21 << 0x10;
        iVar16 = (int8)-iVar23;
        if ((int8)uVar20 < 0) {
          iVar22 = 0;
          if (iVar16 != 0) {
            iVar22 = (int4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
          }
        }
        else {
          iVar22 = 0;
          if (iVar16 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
          }
        }
      }
      else {
        uVar20 = -(uint8)(uVar21 >> 0x1f) & 0xffff000000000000 | (uint8)uVar21 << 0x10;
        uVar12 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar21 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar12 != 0) {
            iVar22 = (int4)((int8)(uVar20 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar12);
          }
        }
        else {
          iVar22 = 0;
          if (uVar12 != 0) {
            iVar22 = (int4)((uVar20 + (int8)(iVar23 >> 1)) / uVar12);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d22f394;
      func_0x00011d3c1460(iVar22 < 0x1ffe01);
      xVar10 = 0xf000;
      if (-0x200000 < iVar22) {
        if (0x1ffe00 < iVar22) {
          iVar22 = 0x1ffe00;
        }
        xVar10 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
      }
    }
  }
  *(xunknown2 *)(param_2 + 0x7e) = xVar10;
  *(xunknown2 *)(param_2 + 0x88) = xVar10;
  *(xunknown2 *)(param_2 + 0x92) = xVar10;
  uVar3 = *(uint1 *)(param_2 + 0xa2);
  uVar5 = *(uint2 *)(param_2 + 0x6c);
  if ((uint4)uVar5 == (uint4)*(uint2 *)(param_2 + 0x6e)) {
code_r0x00011d22f05c:
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x78);
    *(xunknown2 *)(param_2 + 0x80) = 0;
    *(xunknown2 *)(param_2 + 0x8a) = 0;
    *(xunknown2 *)(param_2 + 0x94) = 0;
    uVar11 = (uint4)*(uint2 *)(param_2 + 0x7a);
    if (uVar21 != uVar11) goto code_r0x00011d22e0e0;
code_r0x00011d22f07c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x82) = 0;
    *(xunknown2 *)(param_2 + 0x8c) = 0;
    *(xunknown2 *)(param_2 + 0x96) = 0;
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x70);
    if (uVar21 == uVar4) goto code_r0x00011d22f0d8;
  }
  else {
    if ((uint4)*(uint1 *)(param_2 + 0xa1) == (uint4)uVar3) goto code_r0x00011d22f05c;
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x6e) - (uint4)uVar5;
    iVar23 = (uint4)uVar3 - (uint4)*(uint1 *)(param_2 + 0xa1);
    if (iVar23 < 1) {
      uVar20 = -(uint8)(-uVar21 >> 0x1f);
      uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar21 << 0x10;
      iVar16 = (int8)-iVar23;
      if ((int8)uVar20 < 0) {
        iVar22 = 0;
        if (iVar16 != 0) {
          iVar22 = (int4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
        }
      }
      else {
        iVar22 = 0;
        if (iVar16 != 0) {
          iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
        }
      }
    }
    else {
      uVar12 = -(uint8)(uVar21 >> 0x1f) & 0xffff000000000000 | (uint8)uVar21 << 0x10;
      uVar20 = (uint8)iVar23;
      if ((int8)-(uint8)(uVar21 >> 0x1f) < 0) {
        iVar22 = 0;
        if (uVar20 != 0) {
          iVar22 = (int4)((int8)(uVar12 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar20);
        }
      }
      else {
        iVar22 = 0;
        if (uVar20 != 0) {
          iVar22 = (int4)((uVar12 + (int8)(iVar23 >> 1)) / uVar20);
        }
      }
    }
    iVar22 = iVar22 + 0x100 >> 9;
    if (iVar22 < 0x1000) {
      xVar10 = (xunknown2)iVar22;
      uVar21 = (uint4)*(uint2 *)(param_2 + 0x78);
    }
    else {
      xVar10 = 0xfff;
      uVar11 = (uint4)uVar5 + (iVar23 * 0xfff + 0x40 >> 7);
      uVar21 = uVar11 & 0xffff;
      xVar7 = (xunknown2)uVar11;
      *(xunknown2 *)(param_2 + 100) = xVar7;
      *(xunknown2 *)(param_2 + 0x6e) = xVar7;
      *(xunknown2 *)(param_2 + 0x78) = xVar7;
    }
    *(xunknown2 *)(param_2 + 0x80) = xVar10;
    *(xunknown2 *)(param_2 + 0x8a) = xVar10;
    *(xunknown2 *)(param_2 + 0x94) = xVar10;
    uVar11 = (uint4)*(uint2 *)(param_2 + 0x7a);
    if (uVar21 == *(uint2 *)(param_2 + 0x7a)) goto code_r0x00011d22f07c;
code_r0x00011d22e0e0:
    if ((uint4)uVar3 == (uint4)*(uint1 *)(param_2 + 0xa3)) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d22f3dc:
      func_0x00011d3c1460(1);
      xVar10 = 0xfff;
    }
    else {
      uVar11 = uVar11 - uVar21;
      iVar23 = (uint4)*(uint1 *)(param_2 + 0xa3) - (uint4)uVar3;
      if (iVar23 < 1) {
        uVar20 = -(uint8)(-uVar11 >> 0x1f);
        uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar11 << 0x10;
        iVar16 = (int8)-iVar23;
        if ((int8)uVar20 < 0) {
          iVar22 = 0;
          if (iVar16 != 0) {
            iVar22 = (int4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
          }
        }
        else {
          iVar22 = 0;
          if (iVar16 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
          }
        }
      }
      else {
        uVar20 = -(uint8)(uVar11 >> 0x1f) & 0xffff000000000000 | (uint8)uVar11 << 0x10;
        uVar12 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar11 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar12 != 0) {
            iVar22 = (int4)((int8)(uVar20 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar12);
          }
        }
        else {
          iVar22 = 0;
          if (uVar12 != 0) {
            iVar22 = (int4)((uVar20 + (int8)(iVar23 >> 1)) / uVar12);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d22f3dc;
      func_0x00011d3c1460(iVar22 < 0x1ffe01);
      xVar10 = 0xf000;
      if (-0x200000 < iVar22) {
        if (0x1ffe00 < iVar22) {
          iVar22 = 0x1ffe00;
        }
        xVar10 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0x82) = xVar10;
    *(xunknown2 *)(param_2 + 0x8c) = xVar10;
    *(xunknown2 *)(param_2 + 0x96) = xVar10;
    uVar21 = (uint4)*(uint2 *)(param_2 + 0x70);
    if ((uint4)*(uint2 *)(param_2 + 0x70) == (uint4)uVar4) {
code_r0x00011d22f0d8:
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      *(xunknown2 *)(param_2 + 0x84) = 0;
      *(xunknown2 *)(param_2 + 0x8e) = 0;
      *(xunknown2 *)(param_2 + 0x98) = 0;
      iVar6 = *(int2 *)(param_2 + 0x3a);
      goto joined_r0x00011d22f130;
    }
  }
  uVar3 = *(uint1 *)(param_2 + 0xa3);
  if (uVar3 == 0xff) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
code_r0x00011d22f34c:
    func_0x00011d3c1460(1);
    xVar10 = 0xfff;
  }
  else {
    iVar23 = 0xff - (uint4)uVar3;
    uVar21 = uVar4 - uVar21;
    uVar20 = -(uint8)(uVar21 >> 0x1f);
    uVar12 = uVar20 & 0xffff000000000000 | (uint8)uVar21 << 0x10;
    uVar14 = (uint8)iVar23;
    if ((int8)uVar20 < 0) {
      iVar22 = 0;
      if (uVar14 != 0) {
        iVar22 = (int4)((int8)(uVar12 - (int8)(((int4)(0x100 - (uint4)uVar3) >> 1) + -1)) / (int8)uVar14);
      }
    }
    else {
      iVar22 = 0;
      if (uVar14 != 0) {
        iVar22 = (int4)((uVar12 + (int8)(iVar23 >> 1)) / uVar14);
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar22 == 0x7fffffff) goto code_r0x00011d22f34c;
    func_0x00011d3c1460(iVar22 < 0x1ffe01);
    xVar10 = 0xf000;
    if (-0x200000 < iVar22) {
      if (0x1ffe00 < iVar22) {
        iVar22 = 0x1ffe00;
      }
      xVar10 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
    }
  }
  *(xunknown2 *)(param_2 + 0x84) = xVar10;
  *(xunknown2 *)(param_2 + 0x8e) = xVar10;
  *(xunknown2 *)(param_2 + 0x98) = xVar10;
  iVar6 = *(int2 *)(param_2 + 0x3a);
joined_r0x00011d22f130:
  if ((int4)iVar6 == (int4)iVar8) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x3c) = 0;
    return;
  }
  if ((uint4)*(uint1 *)(param_2 + 0x38) == (uVar1 & 0xff)) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
  }
  else {
    uVar21 = (int4)iVar8 - (int4)iVar6;
    iVar23 = (uVar1 & 0xff) - (uint4)*(uint1 *)(param_2 + 0x38);
    if (iVar23 < 1) {
      uVar20 = -(uint8)(-uVar21 >> 0x1f);
      uVar12 = uVar20 & 0xffff000000000000 | (uint8)-uVar21 << 0x10;
      iVar16 = (int8)-iVar23;
      if ((int8)uVar20 < 0) {
        iVar22 = 0;
        if (iVar16 != 0) {
          iVar22 = (int4)((int8)(uVar12 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar16);
        }
      }
      else {
        iVar22 = 0;
        if (iVar16 != 0) {
          iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar12) / iVar16);
        }
      }
    }
    else {
      uVar12 = -(uint8)(uVar21 >> 0x1f) & 0xffff000000000000 | (uint8)uVar21 << 0x10;
      uVar20 = (uint8)iVar23;
      if ((int8)-(uint8)(uVar21 >> 0x1f) < 0) {
        iVar22 = 0;
        if (uVar20 != 0) {
          iVar22 = (int4)((int8)(uVar12 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar20);
        }
      }
      else {
        iVar22 = 0;
        if (uVar20 != 0) {
          iVar22 = (int4)((uVar12 + (int8)(iVar23 >> 1)) / uVar20);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    if (iVar22 != 0x7fffffff) {
      func_0x00011d3c1460(iVar22 < 0xfff01);
      xVar10 = 0xf000;
      if (-0x100000 < iVar22) {
        if (0xfff00 < iVar22) {
          iVar22 = 0xfff00;
        }
        xVar10 = (xunknown2)((uint4)(iVar22 + 0x80) >> 8);
      }
      *(xunknown2 *)(param_2 + 0x3c) = xVar10;
      return;
    }
  }
  func_0x00011d3c1460(1);
  *(xunknown2 *)(param_2 + 0x3c) = 0xfff;
  return;
}
