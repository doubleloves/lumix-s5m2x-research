
void F_808C80(char *param_1,xunknown4 param_2,xunknown1 *param_3,int8 param_4)

{
  xunknown1 *pxVar1;
  int4 iVar2;
  xunknown4 xVar3;
  uint1 uVar4;
  int2 iVar5;
  uint4 uVar6;
  xunknown1 xVar7;
  xunknown2 xVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  xunknown8 xVar16;
  xunknown2 *pxVar17;
  xunknown2 *pxVar18;
  uint2 uVar19;
  int4 iVar20;
  xunknown4 *pxVar21;
  xunknown8 xVar22;
  uint2 *puVar23;
  int8 iVar24;
  int8 iVar25;
  uint4 uVar26;
  uint8 uVar27;
  uint4 uVar29;
  uint4 uVar28;
  uint2 *puVar30;
  uint4 uVar31;
  uint4 uVar32;
  uint4 uVar33;
  uint4 uVar34;
  uint4 uVar35;
  uint2 uVar36;
  uint4 uVar37;
  uint8 uVar38;
  int8 unaff_x19;
  int8 unaff_x20;
  xunknown8 unaff_x21;
  char cVar39;
  xunknown8 unaff_x22;
  uint2 uVar40;
  char cVar41;
  uint2 uVar42;
  int4 iVar43;
  xunknown8 unaff_x30;
  uint4 uStack_90;
  uint4 uStack_8c;
  uint4 uStack_80;
  uint4 uStack_7c;
  uint2 *puStack_78;
  uint4 uStack_68;
  uint4 uStack_64;
  uint2 *puStack_60;
  uint2 auStack_56 [6];
  uint2 auStack_4a [6];
  uint2 uStack_3e;
  uint2 uStack_3c;
  uint2 uStack_3a;
  uint4 uStack_38;
  xunknown4 xStack_34;
  int4 iStack_8;
  int4 iStack_4;
  
  uVar14 = *(uint4 *)(param_1 + 0xab4);
  if ((uVar14 & 1) != 0) {
    *param_3 = 1;
    *(xunknown4 *)(param_3 + 4) = param_2;
    func_0x00011d24d6a0(param_1,param_3,param_4);
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar14 >> 1 & 1) != 0) {
    param_3[0x6100] = 1;
    *(xunknown4 *)(param_3 + 0x6104) = param_2;
    func_0x00011d252160(param_1,param_3 + 0x6100,param_4 + 0x50);
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar14 >> 2 & 1) != 0) {
    param_3[0x100] = 1;
    *(xunknown4 *)(param_3 + 0x104) = param_2;
    func_0x00011d24eec0(param_1,param_3 + 0x100,param_4);
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar14 >> 9 & 1) == 0) {
    return;
  }
  param_3[0x2400] = 1;
  *(xunknown4 *)(param_3 + 0x2404) = param_2;
  xVar3 = *(xunknown4 *)(param_3 + -0x100);
  *(xunknown1 *)(param_4 + 0x24) = 0;
  *(xunknown4 *)(param_3 + 0x27a0) = 0;
  *(xunknown4 *)(param_3 + 0x2798) = 0x800;
  *(xunknown4 *)(param_3 + 0x279c) = 0xfffffe00;
  *(xunknown4 *)(param_3 + 0x27a4) = 0xfffff800;
  *(xunknown4 *)(param_3 + 0x27a8) = 0x200;
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xb & 1) == 0) {
code_r0x00011d247578:
    *(xunknown1 *)(param_4 + 0x27) = 0;
    *(xunknown4 *)(param_4 + 0x48) = 0;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xc & 1) != 0) goto code_r0x00011d247808;
code_r0x00011d247588:
    *(xunknown4 *)(param_3 + 0x2b78) = 0;
    *(xunknown1 *)(param_4 + 0x28) = 0;
    *(xunknown4 *)(param_4 + 0x2c) = 0;
  }
  else {
    if (param_1[0xa71] == '\0') {
      iVar5 = *(int2 *)(iRam000000011d24a468 + 0x16dd6);
    }
    else {
      iVar5 = *(int2 *)(iRam000000011d24a468 + 0x16e0c);
    }
    if (iVar5 == 0) goto code_r0x00011d247578;
    func_0x00011d242a70(param_1,param_3 + 0x27ac,param_3 + 0x2408,param_4 + 0x48);
    *(xunknown1 *)(param_4 + 0x27) = 1;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xc & 1) == 0) goto code_r0x00011d247588;
code_r0x00011d247808:
    pxVar1 = param_3 + 0x2b68;
    func_0x00011d3c1440(*(int2 *)(param_1 + 0x222) != 0,xRam000000011d24a470,0xc0f);
    iVar5 = *(int2 *)(param_1 + 0x1fa) + -0x100;
    if (1 < (uint1)(param_1[8] - 0xfU)) {
      iVar5 = *(int2 *)(param_1 + 0x1fa);
    }
    iVar20 = (int4)iVar5;
    cVar41 = param_1[9];
    uVar14 = *(uint4 *)(param_1 + 0xa74);
    puStack_60 = (uint2 *)0x0;
    if (uVar14 == 0xc) {
      if (cVar41 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a4d0,7,iVar20,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a4b8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a4c0,7,iVar20,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a4b8,xRam000000011d24a4c8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a4a8,7,iVar20,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a4b8,xRam000000011d24a4b0,pxVar1,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    else if (uVar14 < 0xd) {
      if (uVar14 == 9) {
code_r0x00011d2499f8:
        if (cVar41 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a5f0,7,iVar20,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a5d8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a5e0,7,iVar20,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a5d8,xRam000000011d24a5e8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a5c8,7,iVar20,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a5d8,xRam000000011d24a5d0,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else if (uVar14 < 10) {
        if (uVar14 == 6) goto code_r0x00011d2499f8;
code_r0x00011d249a44:
        if (cVar41 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a650,7,iVar20,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a638,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a640,7,iVar20,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a638,xRam000000011d24a648,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a628,7,iVar20,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a638,xRam000000011d24a630,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else if (uVar14 == 10) {
        if (cVar41 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a620,7,iVar20,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a608,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a610,7,iVar20,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a608,xRam000000011d24a618,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a5f8,7,iVar20,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a608,xRam000000011d24a600,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        if (uVar14 != 0xb) goto code_r0x00011d249a44;
        if (cVar41 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a4a0,7,iVar20,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a488,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a490,7,iVar20,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a488,xRam000000011d24a498,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a478,7,iVar20,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a488,xRam000000011d24a480,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
    }
    else if (uVar14 == 0xf) {
      if (cVar41 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a560,7,iVar20,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a548,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a550,7,iVar20,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a548,xRam000000011d24a558,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a538,7,iVar20,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a548,xRam000000011d24a540,pxVar1,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    else if (uVar14 < 0x10) {
      if (uVar14 == 0xd) {
        if (cVar41 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a500,7,iVar20,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a4e8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a4f0,7,iVar20,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a4e8,xRam000000011d24a4f8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a4d8,7,iVar20,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a4e8,xRam000000011d24a4e0,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        if (uVar14 != 0xe) goto code_r0x00011d249a44;
        if (cVar41 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a530,7,iVar20,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a518,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a520,7,iVar20,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a518,xRam000000011d24a528,pxVar1,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a508,7,iVar20,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a518,xRam000000011d24a510,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
    }
    else if (uVar14 == 0x10) {
      if (cVar41 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a590,7,iVar20,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a578,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a580,7,iVar20,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a578,xRam000000011d24a588,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a568,7,iVar20,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a578,xRam000000011d24a570,pxVar1,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    else {
      if (uVar14 != 0x11) goto code_r0x00011d249a44;
      if (cVar41 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a5c0,7,iVar20,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a5a8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a5b0,7,iVar20,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a5a8,xRam000000011d24a5b8,pxVar1,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a598,7,iVar20,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a5a8,xRam000000011d24a5a0,pxVar1,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    uVar14 = xStack_34;
    puVar30 = puStack_60;
    iVar24 = iRam000000011d24a468;
    if ((uint1)(param_1[8] - 0xfU) < 2) {
      *(uint2 *)(param_3 + 0x2be4) = (uint2)*(uint1 *)(iRam000000011d24a468 + 0x125d0);
      *(uint2 *)(param_3 + 0x2be6) = (uint2)*(uint1 *)(iVar24 + 0x125d1);
      *(uint2 *)(param_3 + 0x2be8) = (uint2)*(uint1 *)(iVar24 + 0x125d2);
      *(uint2 *)(param_3 + 0x2bea) = (uint2)*(uint1 *)(iVar24 + 0x125d3);
      *(uint2 *)(param_3 + 0x2bec) = (uint2)*(uint1 *)(iVar24 + 0x125d4);
      *(uint2 *)(param_3 + 0x2bee) = (uint2)*(uint1 *)(iVar24 + 0x125d5);
      *(uint2 *)(param_3 + 0x2bf0) = (uint2)*(uint1 *)(iVar24 + 0x125d6);
      *(uint2 *)(param_3 + 0x2bf2) = (uint2)*(uint1 *)(iVar24 + 0x125d7);
      *(uint2 *)(param_3 + 0x2bf4) = (uint2)*(uint1 *)(iVar24 + 0x125d8);
      *(uint2 *)(param_3 + 0x2bf6) = (uint2)*(uint1 *)(iVar24 + 0x125d9);
      *(uint2 *)(param_3 + 0x2bf8) = (uint2)*(uint1 *)(iVar24 + 0x125da);
      *(uint2 *)(param_3 + 0x2bfa) = (uint2)*(uint1 *)(iVar24 + 0x125db);
      *(uint2 *)(param_3 + 0x2bfc) = (uint2)*(uint1 *)(iVar24 + 0x125dc);
      *(uint2 *)(param_3 + 0x2bfe) = (uint2)*(uint1 *)(iVar24 + 0x125dd);
      *(uint2 *)(param_3 + 0x2c00) = (uint2)*(uint1 *)(iVar24 + 0x125de);
      *(uint2 *)(param_3 + 0x2c02) = (uint2)*(uint1 *)(iVar24 + 0x125df);
      *(uint2 *)(param_3 + 0x2c04) = (uint2)*(uint1 *)(iVar24 + 0x125e0);
    }
    iVar25 = 0xc;
    iVar24 = 0;
    puVar23 = auStack_56;
    uVar27 = (uint8)uStack_38;
    do {
      *(int2 *)(iVar24 + (int8)puVar23) =
           (int2)(((uint8)*(uint2 *)(unaff_x20 + iVar24) * (uint8)uVar14 + uVar27 * *(uint2 *)(unaff_x19 + iVar24) +
                   0x40000000 >> 0x1f & 0xffff) * (uint8)uStack_68 + 0x8000 >> 0x10);
      *(int2 *)(iVar25 + (int8)puVar23) =
           (int2)(((uint8)*(uint2 *)(unaff_x20 + iVar25) * (uint8)uVar14 + uVar27 * *(uint2 *)(unaff_x19 + iVar25) +
                   0x40000000 >> 0x1f & 0xffff) * (uint8)uStack_68 + 0x8000 >> 0x10);
      iVar24 = iVar24 + 2;
      iVar25 = iVar25 + 2;
    } while (iVar25 != 0x18);
    uVar38 = (uint8)uStack_64;
    uStack_3a = (uint2)(((uint8)*(uint2 *)(unaff_x20 + 0x1c) * (uint8)uVar14 + uVar27 * *(uint2 *)(unaff_x19 + 0x1c) +
                         0x40000000 >> 0x1f & 0xffff) * uVar38 + 0x8000 >> 0x10);
    uStack_3e = (uint2)(((uint8)*(uint2 *)(unaff_x20 + 0x18) * (uint8)uVar14 + uVar27 * *(uint2 *)(unaff_x19 + 0x18) +
                         0x40000000 >> 0x1f & 0xffff) * uVar38 + 0x8000 >> 0x10);
    uStack_3c = (uint2)(((uint8)*(uint2 *)(unaff_x20 + 0x1a) * (uint8)uVar14 + uVar27 * *(uint2 *)(unaff_x19 + 0x1a) +
                         0x40000000 >> 0x1f & 0xffff) * uVar38 + 0x8000 >> 0x10);
    if ((param_1[0xa70] == '\0') && (param_1[0xa71] == '\0')) {
      uVar4 = param_1[0x10];
      if (param_1[9] == '\0') {
        if (uVar4 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d249954. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((int8)*(int2 *)(iRam000000011d24a660 + (uint8)(uint4)uVar4 * 2) * 4 + 0x11d249958))();
          return;
        }
        goto code_r0x00011d249238;
      }
      if (uVar4 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d249aa4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011d24a658 + (uint8)(uint4)uVar4 * 2) * 4 + 0x11d249aa8))();
        return;
      }
      uVar40 = *(uint2 *)(iRam000000011d24a468 + 0x13e68);
    }
    else {
code_r0x00011d249238:
      uVar40 = *(uint2 *)(iRam000000011d24a468 + 0x13e14);
    }
    uVar14 = uVar40 & 0xff;
    uVar27 = (uint8)(uVar40 >> 8) << 9;
    if ((uVar14 != 0x80) && (uVar27 = 0xffffffff, (uVar40 & 0xff) != 0)) {
      uVar27 = 0;
      if ((uint8)uVar14 != 0) {
        uVar27 = ((uint8)(uVar40 >> 8) * 0x10000 + (uint8)(uVar14 >> 1)) / (uint8)uVar14;
      }
    }
    do {
      *puVar23 = (uint2)(*puVar23 * uVar27 + 0x8000 >> 0x10);
      puVar23[6] = (uint2)(puVar23[6] * uVar27 + 0x8000 >> 0x10);
      puVar23 = puVar23 + 1;
    } while (auStack_4a != puVar23);
    uVar32 = (uint4)auStack_56[0];
    uVar14 = (uint4)auStack_56[1];
    uVar15 = (uint4)auStack_56[2];
    uVar35 = (uint4)auStack_56[3];
    uVar34 = (uint4)auStack_56[4];
    uVar33 = (uint4)auStack_56[5];
    if (((((uVar32 == 0) && (uVar14 == 0)) && (uVar15 == 0)) && ((uVar35 == 0 && (uVar34 == 0)))) && (uVar33 == 0)) {
      *(xunknown4 *)(param_3 + 0x2b9c) = 0;
    }
    uVar9 = 0x400;
    uVar40 = *puStack_60;
    if (((uVar40 >> 8 & 1) != 0) &&
       (uVar10 = (int4)((uint4)*(uint2 *)(param_1 + 0x21e) + (uint4)*(uint2 *)(param_1 + 0x220) + 1) >> 1,
       uVar9 = uVar10 & 0xffff, uVar10 < 0x400)) {
      uVar9 = 0x400;
    }
    if ((uVar40 & 1) == 0) {
      uVar42 = 0x400;
      uVar19 = 0x400;
      if ((uVar40 >> 4 & 1) != 0) goto code_r0x00011d248684;
code_r0x00011d249254:
      uVar36 = 0x400;
      uVar40 = 0x400;
    }
    else {
      uVar19 = *(uint2 *)(param_1 + 0x222);
      if (uVar19 < 0x400) {
        uVar19 = 0x400;
      }
      uVar42 = *(uint2 *)(param_1 + 0x21c);
      if (uVar42 < 0x400) {
        uVar42 = 0x400;
      }
      if ((uVar40 >> 4 & 1) == 0) goto code_r0x00011d249254;
code_r0x00011d248684:
      uVar40 = *(uint2 *)(param_1 + 0x222);
      if (uVar40 < 0x400) {
        uVar40 = 0x400;
      }
      uVar36 = *(uint2 *)(param_1 + 0x21c);
      if (uVar36 < 0x400) {
        uVar36 = 0x400;
      }
    }
    uVar9 = func_0x00011d241a20(uVar9,iVar20,puStack_60[1],puStack_60[2],puStack_60[3]);
    uVar9 = uVar9 & 0xffff;
    uVar10 = func_0x00011d241a20(uVar19,iVar20,puVar30[1],puVar30[2],puVar30[3]);
    uVar10 = uVar10 & 0xffff;
    uVar11 = func_0x00011d241a20(uVar42,iVar20,puVar30[1],puVar30[2],puVar30[3]);
    uVar11 = uVar11 & 0xffff;
    uVar12 = func_0x00011d241a20(uVar40,iVar20,puVar30[1],puVar30[2],puVar30[3]);
    uVar12 = uVar12 & 0xffff;
    uVar13 = func_0x00011d241a20(uVar36,iVar20,puVar30[1],puVar30[2],puVar30[3]);
    uVar13 = uVar13 & 0xffff;
    iVar20 = uVar32 * uVar9;
    if (iVar20 < 0) {
      uVar37 = iVar20 + 0x200U;
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar37 = iVar20 - 0x1ffU;
      }
      uVar37 = (int4)uVar37 >> 10;
    }
    else {
      uVar37 = iVar20 + 0x200U >> 10;
    }
    if (0x3fff < uVar37) {
      uVar37 = 0x3fff;
    }
    *(int2 *)(param_3 + 0x2c06) = (int2)uVar37;
    iVar20 = uVar32 * uVar12;
    if (iVar20 < 0) {
      uVar37 = iVar20 + 0x200U;
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar37 = iVar20 - 0x1ffU;
      }
      uVar37 = (int4)uVar37 >> 10;
    }
    else {
      uVar37 = iVar20 + 0x200U >> 10;
    }
    if (0x3fff < uVar37) {
      uVar37 = 0x3fff;
    }
    *(int2 *)(param_3 + 0x2c12) = (int2)uVar37;
    iVar20 = uVar32 * uVar13;
    uVar28 = (uint4)uStack_3a;
    uVar29 = (uint4)uStack_3a;
    uVar37 = (uint4)uStack_3e;
    uVar26 = (uint4)uStack_3e;
    uVar32 = (uint4)uStack_3c;
    if (iVar20 < 0) {
      uVar31 = iVar20 + 0x200U;
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar31 = iVar20 - 0x1ffU;
      }
      uVar31 = (int4)uVar31 >> 10;
      if (0x3fff < uVar31) {
        uVar31 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c1e) = (int2)uVar31;
      uVar31 = uVar9 * uVar14 + 0x200;
      if (-1 < (int4)(uVar9 * uVar14)) goto code_r0x00011d2487cc;
code_r0x00011d24929c:
      uVar6 = uVar9 * uVar14 - 0x1ff;
      if (-1 < (int4)uVar6) {
        uVar31 = uVar6;
      }
      uVar31 = (int4)uVar31 >> 10;
      if (0x3fff < uVar31) {
        uVar31 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c08) = (int2)uVar31;
      uVar31 = uVar12 * uVar14 + 0x200;
      if (-1 < (int4)(uVar12 * uVar14)) goto code_r0x00011d2487ec;
code_r0x00011d2492c4:
      uVar6 = uVar12 * uVar14 - 0x1ff;
      if (-1 < (int4)uVar6) {
        uVar31 = uVar6;
      }
      uVar31 = (int4)uVar31 >> 10;
      if (0x3fff < uVar31) {
        uVar31 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c14) = (int2)uVar31;
      if (-1 < (int4)(uVar13 * uVar14)) goto code_r0x00011d248808;
code_r0x00011d2492e8:
      iVar43 = uVar13 * uVar14 + -0x1ff;
      iVar20 = uVar13 * uVar14 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c20) = (int2)uVar14;
      uVar14 = uVar9 * uVar15 + 0x200;
      if (-1 < (int4)(uVar9 * uVar15)) goto code_r0x00011d24882c;
code_r0x00011d249314:
      uVar31 = uVar9 * uVar15 - 0x1ff;
      if (-1 < (int4)uVar31) {
        uVar14 = uVar31;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c0a) = (int2)uVar14;
      uVar14 = uVar12 * uVar15 + 0x200;
      if (-1 < (int4)(uVar12 * uVar15)) goto code_r0x00011d24884c;
code_r0x00011d24933c:
      uVar31 = uVar12 * uVar15 - 0x1ff;
      if (-1 < (int4)uVar31) {
        uVar14 = uVar31;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c16) = (int2)uVar14;
      if (-1 < (int4)(uVar13 * uVar15)) goto code_r0x00011d248868;
code_r0x00011d249360:
      iVar43 = uVar13 * uVar15 + -0x1ff;
      iVar20 = uVar13 * uVar15 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c22) = (int2)uVar14;
      uVar14 = uVar9 * uVar35 + 0x200;
      if (-1 < (int4)(uVar9 * uVar35)) goto code_r0x00011d24888c;
code_r0x00011d24938c:
      uVar15 = uVar9 * uVar35 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c0c) = (int2)uVar14;
      uVar14 = uVar35 * uVar10 + 0x200;
      if (-1 < (int4)(uVar35 * uVar10)) goto code_r0x00011d2488ac;
code_r0x00011d2493b4:
      uVar15 = uVar35 * uVar10 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c18) = (int2)uVar14;
      if (-1 < (int4)(uVar35 * uVar11)) goto code_r0x00011d2488c8;
code_r0x00011d2493d8:
      iVar43 = uVar35 * uVar11 + -0x1ff;
      iVar20 = uVar35 * uVar11 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c24) = (int2)uVar14;
      uVar14 = uVar9 * uVar34 + 0x200;
      if (-1 < (int4)(uVar9 * uVar34)) goto code_r0x00011d2488ec;
code_r0x00011d249404:
      uVar15 = uVar9 * uVar34 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c0e) = (int2)uVar14;
      uVar14 = uVar10 * uVar34 + 0x200;
      if (-1 < (int4)(uVar10 * uVar34)) goto code_r0x00011d24890c;
code_r0x00011d24942c:
      uVar15 = uVar10 * uVar34 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c1a) = (int2)uVar14;
      if (-1 < (int4)(uVar11 * uVar34)) goto code_r0x00011d248928;
code_r0x00011d249450:
      iVar43 = uVar11 * uVar34 + -0x1ff;
      iVar20 = uVar11 * uVar34 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c26) = (int2)uVar14;
      uVar14 = uVar9 * uVar33 + 0x200;
      if (-1 < (int4)(uVar9 * uVar33)) goto code_r0x00011d24894c;
code_r0x00011d24947c:
      uVar15 = uVar9 * uVar33 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c10) = (int2)uVar14;
      uVar14 = uVar10 * uVar33 + 0x200;
      if (-1 < (int4)(uVar10 * uVar33)) goto code_r0x00011d24896c;
code_r0x00011d2494a4:
      uVar15 = uVar10 * uVar33 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c1c) = (int2)uVar14;
      if (-1 < (int4)(uVar11 * uVar33)) goto code_r0x00011d248988;
code_r0x00011d2494c8:
      iVar43 = uVar11 * uVar33 + -0x1ff;
      iVar20 = uVar11 * uVar33 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c28) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[0];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d2489b0;
code_r0x00011d2494f8:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c54) = (int2)uVar14;
      iVar20 = uVar12 * auStack_4a[0];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d2489d0;
code_r0x00011d249520:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c66) = (int2)uVar14;
      iVar20 = uVar13 * auStack_4a[0];
      if (-1 < iVar20) goto code_r0x00011d2489ec;
code_r0x00011d249544:
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c76) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[1];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248a14;
code_r0x00011d249574:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c56) = (int2)uVar14;
      iVar20 = uVar12 * auStack_4a[1];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248a34;
code_r0x00011d24959c:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c68) = (int2)uVar14;
      iVar20 = uVar13 * auStack_4a[1];
      if (-1 < iVar20) goto code_r0x00011d248a50;
code_r0x00011d2495c0:
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c78) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[2];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248a78;
code_r0x00011d2495f0:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c58) = (int2)uVar14;
      iVar20 = uVar12 * auStack_4a[2];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248a98;
code_r0x00011d249618:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c6a) = (int2)uVar14;
      iVar20 = uVar13 * auStack_4a[2];
      if (-1 < iVar20) goto code_r0x00011d248ab4;
code_r0x00011d24963c:
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c7a) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[3];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248adc;
code_r0x00011d24966c:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c60) = (int2)uVar14;
      iVar20 = uVar10 * auStack_4a[3];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248afc;
code_r0x00011d249694:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c70) = (int2)uVar14;
      iVar20 = uVar11 * auStack_4a[3];
      if (-1 < iVar20) goto code_r0x00011d248b18;
code_r0x00011d2496b8:
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c80) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[4];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248b40;
code_r0x00011d2496e8:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c62) = (int2)uVar14;
      iVar20 = uVar10 * auStack_4a[4];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248b60;
code_r0x00011d249710:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c72) = (int2)uVar14;
      iVar20 = uVar11 * auStack_4a[4];
      if (-1 < iVar20) goto code_r0x00011d248b7c;
code_r0x00011d249734:
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c82) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[5];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248ba4;
code_r0x00011d249764:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c64) = (int2)uVar14;
      iVar20 = uVar10 * auStack_4a[5];
      uVar14 = iVar20 + 0x200;
      if (-1 < iVar20) goto code_r0x00011d248bc4;
code_r0x00011d24978c:
      if (-1 < (int4)(iVar20 - 0x1ffU)) {
        uVar14 = iVar20 - 0x1ffU;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c74) = (int2)uVar14;
      iVar20 = uVar11 * auStack_4a[5];
      if (-1 < iVar20) goto code_r0x00011d248be0;
code_r0x00011d2497b0:
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c84) = (int2)uVar14;
      uVar14 = uVar9 * uVar28 + 0x200;
      if (-1 < (int4)(uVar9 * uVar28)) goto code_r0x00011d248c04;
code_r0x00011d2497dc:
      uVar15 = uVar9 * uVar28 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c86) = (int2)uVar14;
      uVar14 = uVar12 * uVar28 + 0x200;
      if (-1 < (int4)(uVar12 * uVar28)) goto code_r0x00011d248c24;
code_r0x00011d249804:
      uVar15 = uVar12 * uVar28 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c8c) = (int2)uVar14;
      if (-1 < (int4)(uVar13 * uVar29)) goto code_r0x00011d248c40;
code_r0x00011d249828:
      iVar43 = uVar13 * uVar29 + -0x1ff;
      iVar20 = uVar13 * uVar29 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c92) = (int2)uVar14;
      uVar14 = uVar9 * uVar37 + 0x200;
      if (-1 < (int4)(uVar9 * uVar37)) goto code_r0x00011d248c64;
code_r0x00011d249854:
      uVar15 = uVar9 * uVar37 - 0x1ff;
      if (-1 < (int4)uVar15) {
        uVar14 = uVar15;
      }
      uVar14 = (int4)uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c88) = (int2)uVar14;
      if (-1 < (int4)(uVar12 * uVar37)) goto code_r0x00011d248c80;
code_r0x00011d249878:
      iVar43 = uVar12 * uVar37 + -0x1ff;
      iVar20 = uVar12 * uVar37 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c8e) = (int2)uVar14;
      if (-1 < (int4)(uVar13 * uVar26)) goto code_r0x00011d248ca0;
code_r0x00011d2498a0:
      iVar43 = uVar13 * uVar26 + -0x1ff;
      iVar20 = uVar13 * uVar26 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c94) = (int2)uVar14;
      if (-1 < (int4)(uVar9 * uVar32)) goto code_r0x00011d248cc0;
code_r0x00011d2498c8:
      iVar43 = uVar9 * uVar32 + -0x1ff;
      iVar20 = uVar9 * uVar32 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c8a) = (int2)uVar14;
      if (-1 < (int4)(uVar10 * uVar32)) goto code_r0x00011d248ce0;
code_r0x00011d2498f0:
      iVar43 = uVar10 * uVar32 + -0x1ff;
      iVar20 = uVar10 * uVar32 + 0x200;
      if (-1 < iVar43) {
        iVar20 = iVar43;
      }
      uVar14 = iVar20 >> 10;
    }
    else {
      uVar31 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar31) {
        uVar31 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c1e) = (int2)uVar31;
      uVar31 = uVar9 * uVar14 + 0x200;
      if ((int4)(uVar9 * uVar14) < 0) goto code_r0x00011d24929c;
code_r0x00011d2487cc:
      uVar31 = uVar31 >> 10;
      if (0x3fff < uVar31) {
        uVar31 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c08) = (int2)uVar31;
      uVar31 = uVar12 * uVar14 + 0x200;
      if ((int4)(uVar12 * uVar14) < 0) goto code_r0x00011d2492c4;
code_r0x00011d2487ec:
      uVar31 = uVar31 >> 10;
      if (0x3fff < uVar31) {
        uVar31 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c14) = (int2)uVar31;
      if ((int4)(uVar13 * uVar14) < 0) goto code_r0x00011d2492e8;
code_r0x00011d248808:
      uVar14 = uVar13 * uVar14 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c20) = (int2)uVar14;
      uVar14 = uVar9 * uVar15 + 0x200;
      if ((int4)(uVar9 * uVar15) < 0) goto code_r0x00011d249314;
code_r0x00011d24882c:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c0a) = (int2)uVar14;
      uVar14 = uVar12 * uVar15 + 0x200;
      if ((int4)(uVar12 * uVar15) < 0) goto code_r0x00011d24933c;
code_r0x00011d24884c:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c16) = (int2)uVar14;
      if ((int4)(uVar13 * uVar15) < 0) goto code_r0x00011d249360;
code_r0x00011d248868:
      uVar14 = uVar13 * uVar15 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c22) = (int2)uVar14;
      uVar14 = uVar9 * uVar35 + 0x200;
      if ((int4)(uVar9 * uVar35) < 0) goto code_r0x00011d24938c;
code_r0x00011d24888c:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c0c) = (int2)uVar14;
      uVar14 = uVar35 * uVar10 + 0x200;
      if ((int4)(uVar35 * uVar10) < 0) goto code_r0x00011d2493b4;
code_r0x00011d2488ac:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c18) = (int2)uVar14;
      if ((int4)(uVar35 * uVar11) < 0) goto code_r0x00011d2493d8;
code_r0x00011d2488c8:
      uVar14 = uVar35 * uVar11 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c24) = (int2)uVar14;
      uVar14 = uVar9 * uVar34 + 0x200;
      if ((int4)(uVar9 * uVar34) < 0) goto code_r0x00011d249404;
code_r0x00011d2488ec:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c0e) = (int2)uVar14;
      uVar14 = uVar10 * uVar34 + 0x200;
      if ((int4)(uVar10 * uVar34) < 0) goto code_r0x00011d24942c;
code_r0x00011d24890c:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c1a) = (int2)uVar14;
      if ((int4)(uVar11 * uVar34) < 0) goto code_r0x00011d249450;
code_r0x00011d248928:
      uVar14 = uVar11 * uVar34 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c26) = (int2)uVar14;
      uVar14 = uVar9 * uVar33 + 0x200;
      if ((int4)(uVar9 * uVar33) < 0) goto code_r0x00011d24947c;
code_r0x00011d24894c:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c10) = (int2)uVar14;
      uVar14 = uVar10 * uVar33 + 0x200;
      if ((int4)(uVar10 * uVar33) < 0) goto code_r0x00011d2494a4;
code_r0x00011d24896c:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c1c) = (int2)uVar14;
      if ((int4)(uVar11 * uVar33) < 0) goto code_r0x00011d2494c8;
code_r0x00011d248988:
      uVar14 = uVar11 * uVar33 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c28) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[0];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d2494f8;
code_r0x00011d2489b0:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c54) = (int2)uVar14;
      iVar20 = uVar12 * auStack_4a[0];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d249520;
code_r0x00011d2489d0:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c66) = (int2)uVar14;
      iVar20 = uVar13 * auStack_4a[0];
      if (iVar20 < 0) goto code_r0x00011d249544;
code_r0x00011d2489ec:
      uVar14 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c76) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[1];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d249574;
code_r0x00011d248a14:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c56) = (int2)uVar14;
      iVar20 = uVar12 * auStack_4a[1];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d24959c;
code_r0x00011d248a34:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c68) = (int2)uVar14;
      iVar20 = uVar13 * auStack_4a[1];
      if (iVar20 < 0) goto code_r0x00011d2495c0;
code_r0x00011d248a50:
      uVar14 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c78) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[2];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d2495f0;
code_r0x00011d248a78:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c58) = (int2)uVar14;
      iVar20 = uVar12 * auStack_4a[2];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d249618;
code_r0x00011d248a98:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c6a) = (int2)uVar14;
      iVar20 = uVar13 * auStack_4a[2];
      if (iVar20 < 0) goto code_r0x00011d24963c;
code_r0x00011d248ab4:
      uVar14 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c7a) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[3];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d24966c;
code_r0x00011d248adc:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c60) = (int2)uVar14;
      iVar20 = uVar10 * auStack_4a[3];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d249694;
code_r0x00011d248afc:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c70) = (int2)uVar14;
      iVar20 = uVar11 * auStack_4a[3];
      if (iVar20 < 0) goto code_r0x00011d2496b8;
code_r0x00011d248b18:
      uVar14 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c80) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[4];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d2496e8;
code_r0x00011d248b40:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c62) = (int2)uVar14;
      iVar20 = uVar10 * auStack_4a[4];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d249710;
code_r0x00011d248b60:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c72) = (int2)uVar14;
      iVar20 = uVar11 * auStack_4a[4];
      if (iVar20 < 0) goto code_r0x00011d249734;
code_r0x00011d248b7c:
      uVar14 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c82) = (int2)uVar14;
      iVar20 = uVar9 * auStack_4a[5];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d249764;
code_r0x00011d248ba4:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c64) = (int2)uVar14;
      iVar20 = uVar10 * auStack_4a[5];
      uVar14 = iVar20 + 0x200;
      if (iVar20 < 0) goto code_r0x00011d24978c;
code_r0x00011d248bc4:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c74) = (int2)uVar14;
      iVar20 = uVar11 * auStack_4a[5];
      if (iVar20 < 0) goto code_r0x00011d2497b0;
code_r0x00011d248be0:
      uVar14 = iVar20 + 0x200U >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c84) = (int2)uVar14;
      uVar14 = uVar9 * uVar28 + 0x200;
      if ((int4)(uVar9 * uVar28) < 0) goto code_r0x00011d2497dc;
code_r0x00011d248c04:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c86) = (int2)uVar14;
      uVar14 = uVar12 * uVar28 + 0x200;
      if ((int4)(uVar12 * uVar28) < 0) goto code_r0x00011d249804;
code_r0x00011d248c24:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c8c) = (int2)uVar14;
      if ((int4)(uVar13 * uVar29) < 0) goto code_r0x00011d249828;
code_r0x00011d248c40:
      uVar14 = uVar13 * uVar29 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c92) = (int2)uVar14;
      uVar14 = uVar9 * uVar37 + 0x200;
      if ((int4)(uVar9 * uVar37) < 0) goto code_r0x00011d249854;
code_r0x00011d248c64:
      uVar14 = uVar14 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c88) = (int2)uVar14;
      if ((int4)(uVar12 * uVar37) < 0) goto code_r0x00011d249878;
code_r0x00011d248c80:
      uVar14 = uVar12 * uVar37 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c8e) = (int2)uVar14;
      if ((int4)(uVar13 * uVar26) < 0) goto code_r0x00011d2498a0;
code_r0x00011d248ca0:
      uVar14 = uVar13 * uVar26 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c94) = (int2)uVar14;
      if ((int4)(uVar9 * uVar32) < 0) goto code_r0x00011d2498c8;
code_r0x00011d248cc0:
      uVar14 = uVar9 * uVar32 + 0x200 >> 10;
      if (0x3fff < uVar14) {
        uVar14 = 0x3fff;
      }
      *(int2 *)(param_3 + 0x2c8a) = (int2)uVar14;
      if ((int4)(uVar10 * uVar32) < 0) goto code_r0x00011d2498f0;
code_r0x00011d248ce0:
      uVar14 = uVar10 * uVar32 + 0x200 >> 10;
    }
    if (0x3fff < uVar14) {
      uVar14 = 0x3fff;
    }
    *(int2 *)(param_3 + 0x2c90) = (int2)uVar14;
    iVar20 = uVar11 * uVar32;
    if (iVar20 < 0) {
      iVar43 = iVar20 + 0x200;
      if (-1 < iVar20 + -0x1ff) {
        iVar43 = iVar20 + -0x1ff;
      }
      uVar14 = iVar43 >> 10;
    }
    else {
      uVar14 = iVar20 + 0x200U >> 10;
    }
    if (0x3fff < uVar14) {
      uVar14 = 0x3fff;
    }
    *(int2 *)(param_3 + 0x2c96) = (int2)uVar14;
    *(xunknown4 *)(param_3 + 0x2b7c) = 0;
    uVar14 = *(uint4 *)(param_1 + 0xab4);
    param_3[0x2b98] = 0;
    *(uint4 *)(param_3 + 0x2b80) = uVar14 >> 0xd & 1;
    *(xunknown4 *)(param_3 + 0x2b88) = 0;
    *(xunknown4 *)(param_3 + 0x2b90) = 0x92d68ca2;
    *(xunknown4 *)(param_3 + 0x2bac) = 0;
    *(xunknown4 *)(param_3 + 0x2bb0) = 0;
    *(xunknown4 *)(param_3 + 0x2bb4) = 0;
    *(xunknown4 *)(param_3 + 0x2bb8) = 0;
    *(xunknown4 *)(param_3 + 0x2bbc) = 0;
    *(xunknown4 *)(param_3 + 0x2bc0) = 0;
    *(xunknown4 *)(param_3 + 0x2b84) = 3;
    *(xunknown4 *)(param_3 + 0x2b94) = 0x8ca292d6;
    *(xunknown4 *)(param_3 + 0x2b8c) = 1;
    *(xunknown4 *)(param_3 + 0x2ba4) = 1;
    *(xunknown4 *)(param_3 + 0x2ba8) = 1;
    *(xunknown4 *)(param_3 + 0x2bc4) = 0;
    *(xunknown4 *)(param_3 + 0x2bc8) = 0;
    *(xunknown4 *)(param_3 + 0x2bcc) = 0;
    *(xunknown4 *)(param_3 + 0x2bd0) = 0;
    *(xunknown4 *)(param_3 + 0x2bd4) = 0;
    *(xunknown4 *)(param_3 + 0x2bd8) = 0;
    *(xunknown2 *)(param_3 + 0x2c2a) = 0;
    *(xunknown2 *)(param_3 + 0x2c2c) = 0;
    *(xunknown2 *)(param_3 + 0x2c2e) = 0;
    *(xunknown2 *)(param_3 + 0x2c30) = 0;
    *(xunknown2 *)(param_3 + 0x2c32) = 0;
    *(xunknown2 *)(param_3 + 0x2c34) = 0;
    *(xunknown2 *)(param_3 + 0x2c36) = 0;
    *(xunknown2 *)(param_3 + 0x2c38) = 0;
    *(xunknown2 *)(param_3 + 0x2c3a) = 0;
    *(xunknown2 *)(param_3 + 0x2c3c) = 0;
    *(xunknown2 *)(param_3 + 0x2c3e) = 0;
    *(xunknown2 *)(param_3 + 0x2c40) = 0;
    *(xunknown2 *)(param_3 + 0x2c42) = 0;
    *(xunknown2 *)(param_3 + 0x2c44) = 0;
    *(xunknown2 *)(param_3 + 0x2c46) = 0;
    *(xunknown2 *)(param_3 + 0x2c48) = 0;
    *(xunknown2 *)(param_3 + 0x2c4a) = 0;
    *(xunknown2 *)(param_3 + 0x2c4c) = 0;
    if (*(int4 *)(param_3 + 0x2b78) == 1) {
      *(xunknown1 *)(param_4 + 0x28) = 1;
      *(xunknown4 *)(param_4 + 0x2c) = 2;
    }
    else {
      *(xunknown1 *)(param_4 + 0x28) = 0;
      *(xunknown4 *)(param_4 + 0x2c) = 0;
    }
  }
  func_0x00011d23eb80(0,param_3 + 0x2718);
  *(xunknown8 *)(param_3 + 0x2740) = 0;
  if ((*(uint4 *)(param_1 + 0xab4) >> 10 & 1) == 0) {
    *(xunknown1 *)(param_4 + 0x4c) = 0;
  }
  else {
    *(xunknown8 *)(param_3 + 0x2d00) = xRam000000011d24a668;
    *(xunknown2 *)(param_3 + 0x2d0e) = 0;
    *(xunknown4 *)(param_3 + 0x2d08) = 1;
    *(xunknown2 *)(param_3 + 0x2d0c) = 0x100;
    *(xunknown8 *)(param_3 + 0x2d10) = 0xffffffffffffffff;
    *(uint4 *)(param_3 + 0x2d1c) = (uint4)(uint1)param_1[0xa8b];
    *(xunknown8 *)(param_3 + 0x2d20) = 0x40808f0432ade3da;
    *(xunknown8 *)(param_3 + 0x2d28) = 0x88b6a5d5446519fc;
    *(xunknown4 *)(param_3 + 0x2d30) = 0xffff;
    *(xunknown4 *)(param_3 + 0x2d34) = 0;
    if (param_1[0xa8c] == '\0') {
      *(xunknown8 *)(param_3 + 0x2d38) = 0;
    }
    else {
      *(xunknown8 *)(param_3 + 0x2d38) = 0x100010001000100;
    }
    *(xunknown4 *)(param_3 + 0x2d40) = 0;
    *(xunknown8 *)(param_3 + 0x2d44) = 0x10001000100010;
    *(xunknown8 *)(param_3 + 0x25c8) = 0;
    *(xunknown4 *)(param_3 + 0x25d0) = 0x40004;
    *(xunknown8 *)(param_3 + 0x25e0) = xRam000000011d24a670;
    *(xunknown4 *)(param_3 + 0x36ec) = 0x3fff0000;
    if (param_1[0xa8b] == '\0') {
      *(xunknown4 *)(param_3 + 0x36e8) = 1;
      *(xunknown4 *)(param_3 + 0x2d18) = 0;
      *(xunknown2 *)(param_3 + 0x2600) = 0x400;
      *(xunknown8 *)(param_3 + 0x36f4) = 0;
    }
    else {
      *(xunknown4 *)(param_3 + 0x36e8) = 1;
      *(xunknown4 *)(param_3 + 0x2d18) = 0;
      *(xunknown8 *)(param_3 + 0x36f4) = 0x100010001000100;
    }
    *(xunknown1 *)(param_4 + 0x4c) = 1;
  }
  param_3[0x3f00] = param_1[0xa8b];
  param_3[0x3f72] = param_1[0xa8c];
  iVar25 = iRam000000011d24a688;
  iVar24 = iRam000000011d24a678;
  if (param_1[0x29] == '\0' && *param_1 != '\0') {
    func_0x00011ca370a4(param_3 + 0x3f06,iRam000000011d24a688,0x30);
    func_0x00011ca370a4(param_3 + 0x3f36,iVar25 + 0x30,0x32);
    func_0x00011ca370a4(param_3 + 0x3f74,xRam000000011d24a690,0x11d0);
  }
  else {
    func_0x00011ca370a4(param_3 + 0x3f06,iRam000000011d24a678,0x30);
    func_0x00011ca370a4(param_3 + 0x3f36,iVar24 + 0x30,0x32);
    func_0x00011ca370a4(param_3 + 0x3f74,xRam000000011d24a680,0x11d0);
  }
  xVar7 = func_0x00011d1c4320();
  param_3[0x3f68] = xVar7;
  iVar24 = iRam000000011d24a698;
  param_3[0x3f69] = *(uint1 *)(*(int8 *)(iRam000000011d24a698 + 0xb68) + 1) >> 2 & 1;
  *(int2 *)(param_3 + 0x3f6a) = (int2)*(xunknown4 *)(iVar24 + 0xc60);
  *(int2 *)(param_3 + 0x3f6c) = (int2)*(xunknown4 *)(iVar24 + 0xc5c);
  func_0x00011cebd780(param_3 + 0x3f6e,param_3 + 0x3f70);
  func_0x00011d23eb30(param_3 + 0x2618);
  *(xunknown1 *)(param_4 + 0x31) = 0;
  if ((*(char *)(iVar24 + 0x2f47) == '\0') || ((*(uint1 *)(iVar24 + 0x2f4c) >> 4 & 1) == 0)) {
    if (*(int4 *)(param_1 + 0xa74) == 0) {
      uVar14 = *(uint4 *)(param_1 + 0xad4);
      if (uVar14 == 0xb) {
        xVar8 = 0x100;
        *(xunknown4 *)(param_3 + 0x264c) = 0;
        *(xunknown4 *)(param_3 + 0x266c) = 0xb;
        iVar20 = 0xb;
      }
      else if (uVar14 < 0xc) {
        if (uVar14 == 9) {
          iVar20 = 0xb;
          *(xunknown4 *)(param_3 + 0x264c) = 2;
          *(xunknown4 *)(param_3 + 0x266c) = 0xb;
          xVar8 = 0x40;
        }
        else {
          if (uVar14 != 10) {
code_r0x00011d2477a8:
            func_0x00011d3c1460(0,uVar14,xRam000000011d24a470,0xefa);
            goto code_r0x00011d2477c0;
          }
          iVar20 = 0xb;
          *(xunknown4 *)(param_3 + 0x264c) = 1;
          *(xunknown4 *)(param_3 + 0x266c) = 0xb;
          xVar8 = 0x80;
        }
      }
      else if (uVar14 == 0xe) {
        iVar20 = 8;
        xVar8 = 0x100;
        *(xunknown4 *)(param_3 + 0x264c) = 0;
        *(xunknown4 *)(param_3 + 0x266c) = 8;
      }
      else if (uVar14 == 0x10) {
code_r0x00011d2477c0:
        iVar20 = 0;
        xVar8 = 0x100;
        *(xunknown4 *)(param_3 + 0x264c) = 0;
        *(xunknown4 *)(param_3 + 0x266c) = 0;
      }
      else {
        if (uVar14 != 0xc) goto code_r0x00011d2477a8;
        iVar20 = 10;
        xVar8 = 0x100;
        *(xunknown4 *)(param_3 + 0x264c) = 0;
        *(xunknown4 *)(param_3 + 0x266c) = 10;
      }
      *(xunknown2 *)(param_3 + 0x2644) = xVar8;
      *(xunknown2 *)(param_3 + 0x2646) = xVar8;
      *(xunknown2 *)(param_3 + 0x2648) = xVar8;
      *(xunknown2 *)(param_3 + 0x264a) = xVar8;
      *(xunknown4 *)(param_3 + 0x2650) = 0;
      *(xunknown4 *)(param_3 + 0x2654) = 0;
      *(xunknown4 *)(param_3 + 0x2658) = 0x32ade3da;
      *(xunknown4 *)(param_3 + 0x265c) = 0x40808f04;
      *(xunknown4 *)(param_3 + 0x2660) = 0x446519fc;
      *(xunknown4 *)(param_3 + 0x2664) = 0x88b6a5d5;
      *(xunknown4 *)(param_3 + 0x2668) = 0xffff;
      *(bool *)(param_4 + 0x32) = iVar20 != 0;
    }
    else {
      func_0x00011d23eb30(param_3 + 0x2644);
      *(xunknown1 *)(param_4 + 0x32) = 0;
    }
  }
  else {
    func_0x00011cb2b6e0(param_3 + 0x2644,param_3 + 0x2646,param_3 + 0x264a);
    xVar16 = xRam000000011d24a6a0;
    *(xunknown4 *)(param_3 + 0x264c) = 0;
    uVar40 = *(uint2 *)(param_3 + 0x2644);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    *(int2 *)(param_3 + 0x2644) = (int2)((int4)(uVar14 + 2) >> 2);
    uVar40 = *(uint2 *)(param_3 + 0x2646);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    xVar8 = (xunknown2)(uVar14 + 2 >> 2);
    *(xunknown2 *)(param_3 + 0x2646) = xVar8;
    *(xunknown2 *)(param_3 + 0x2648) = xVar8;
    uVar40 = *(uint2 *)(param_3 + 0x264a);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    *(int2 *)(param_3 + 0x264a) = (int2)((int4)(uVar14 + 2) >> 2);
    *(xunknown4 *)(param_3 + 0x266c) = 0;
    *(xunknown4 *)(param_3 + 0x2650) = 0;
    *(xunknown4 *)(param_3 + 0x2654) = 0;
    *(xunknown4 *)(param_3 + 0x2658) = 0x32ade3da;
    *(xunknown4 *)(param_3 + 0x2668) = 0;
    *(xunknown4 *)(param_3 + 0x265c) = 0x40808f04;
    *(xunknown4 *)(param_3 + 0x2660) = 0x446519fc;
    *(xunknown4 *)(param_3 + 0x2664) = 0x88b6a5d5;
    *(xunknown1 *)(param_4 + 0x32) = 1;
  }
  *(xunknown2 *)(param_3 + 0x2670) = 0x80;
  param_3[0x2672] = 0;
  *(xunknown2 *)(param_3 + 0x267c) = 0xffff;
  *(xunknown2 *)(param_3 + 0x2684) = 0;
  *(xunknown4 *)(param_3 + 0x2674) = 0x1000100;
  *(xunknown4 *)(param_3 + 0x2678) = 0;
  *(xunknown4 *)(param_3 + 0x2680) = 0xfffff000;
  cVar41 = *param_1;
  param_3[0x268c] = 1;
  *(xunknown2 *)(param_3 + 0x2690) = 0x80;
  param_3[0x2692] = 0;
  *(xunknown2 *)(param_3 + 0x269c) = 0xffff;
  *(xunknown2 *)(param_3 + 0x26a4) = 0;
  *(uint4 *)(param_3 + 0x2688) = (uint4)(cVar41 != '\0');
  *(xunknown4 *)(param_3 + 0x2694) = 0x1000100;
  *(xunknown4 *)(param_3 + 0x2698) = 0;
  *(xunknown4 *)(param_3 + 0x26a0) = 0xfffff000;
  *(xunknown2 *)(param_3 + 0x268e) = 0x20;
  cVar41 = *param_1;
  param_3[0x26ac] = 1;
  *(xunknown2 *)(param_3 + 0x26ae) = 0x20;
  *(uint4 *)(param_3 + 0x26a8) = (uint4)(cVar41 != '\0');
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xe & 1) == 0) {
    *(xunknown1 *)(param_4 + 0x33) = 0;
  }
  else {
    func_0x00011d3c1440(*(int2 *)(param_1 + 0x222) != 0,xRam000000011d24a470,0xfd6);
    xVar16 = xRam000000011d24a6a0;
    *(xunknown4 *)(param_3 + 0x26b8) = 0;
    uVar40 = *(uint2 *)(param_1 + 0x222);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    *(int2 *)(param_3 + 0x26b0) = (int2)((int4)(uVar14 + 2) >> 2);
    uVar40 = *(uint2 *)(param_1 + 0x220);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    *(int2 *)(param_3 + 0x26b2) = (int2)((int4)(uVar14 + 2) >> 2);
    uVar40 = *(uint2 *)(param_1 + 0x21e);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    *(int2 *)(param_3 + 0x26b4) = (int2)((int4)(uVar14 + 2) >> 2);
    uVar40 = *(uint2 *)(param_1 + 0x21c);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar16,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar16,0xa1);
    uVar14 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar14 = 0x7ffc;
    }
    *(int2 *)(param_3 + 0x26b6) = (int2)((int4)(uVar14 + 2) >> 2);
    *(xunknown4 *)(param_3 + 0x26bc) = 0;
    *(xunknown4 *)(param_3 + 0x26c0) = 0;
    if ((*(int4 *)(param_1 + 0xa74) - 1U < 5) && (param_1[9] != '\0')) {
      uVar14 = 0;
      if (*(uint2 *)(iRam000000011d24a468 + 0x13ec6) <= *(uint2 *)(param_1 + 0x218)) {
        uVar14 = (uint4)*(uint2 *)(iRam000000011d24a468 + 0x13ec0);
      }
    }
    else {
      uVar14 = 0;
    }
    *(uint4 *)(param_3 + 0x26d8) = uVar14;
    *(xunknown4 *)(param_3 + 0x26c4) = 0x32ade3da;
    *(xunknown4 *)(param_3 + 0x26c8) = 0x40808f04;
    *(xunknown4 *)(param_3 + 0x26cc) = 0x446519fc;
    *(xunknown4 *)(param_3 + 0x26d0) = 0x88b6a5d5;
    *(uint4 *)(param_3 + 0x26d4) =
         CONCAT22(*(xunknown2 *)(iRam000000011d24a468 + 0x13ec2),*(xunknown2 *)(iRam000000011d24a468 + 0x13ec4));
    *(xunknown1 *)(param_4 + 0x33) = 1;
  }
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) == 0) {
    *(xunknown1 *)(param_4 + 0x25) = 0;
    *(xunknown1 *)(param_4 + 0x26) = 0;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) != 0) goto code_r0x00011d247c10;
code_r0x00011d2479bc:
    *(xunknown1 *)(param_4 + 0x3a) = 0;
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  else {
    *(xunknown4 *)(param_3 + 0x53e4) = 0x200;
    *(xunknown4 *)(param_3 + 0x53e8) = 0xfffffe00;
    *(xunknown1 *)(param_4 + 0x25) = 1;
    *(xunknown1 *)(param_4 + 0x26) = 1;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) == 0) goto code_r0x00011d2479bc;
code_r0x00011d247c10:
    if (((*(uint4 *)(param_1 + 0xa74) < 6 || *(uint4 *)(param_1 + 0xa74) == 8) && (param_1[0xa85] == '\0')) &&
       ((*(int2 *)(param_1 + 0x1f8) <= *(int2 *)(iRam000000011d24a468 + 0x17982) ||
        (*(int2 *)(iRam000000011d24a468 + 0x17984) <= *(int2 *)(param_1 + 0x1fa))))) {
      xVar16 = xRam000000011d24a440;
      xVar22 = xRam000000011d24a438;
    }
    else {
      xVar16 = xRam000000011d24a430;
      xVar22 = xRam000000011d24a428;
    }
    func_0x00011d242410(xVar16,xVar22,param_3 + 0x53ec);
    *(xunknown1 *)(param_4 + 0x3a) = 1;
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar14 >> 0xf & 1) == 0) {
    *(xunknown1 *)(param_4 + 0x3c) = 0;
    goto code_r0x00011d2479cc;
  }
  if (*(int4 *)(param_1 + 0xa90) == -1) {
    cVar39 = '\0';
    cVar41 = '\0';
    uVar40 = *(uint2 *)(iRam000000011d24a468 + 0xb5de);
    uVar14 = *(uint4 *)(param_1 + 0xa74);
    if ((uVar14 & 0xfffffff7) != 0) goto code_r0x00011d248310;
code_r0x00011d247c7c:
    uVar19 = uVar40 >> 2;
    if (param_1[0x29] == '\0') {
      uVar19 = uVar40;
    }
    uVar14 = uVar19 & 1;
  }
  else {
    iVar24 = func_0x00011d26c890();
    cVar41 = *(char *)(iVar24 + 0x24);
    cVar39 = *(char *)(iVar24 + 0x25);
    uVar40 = *(uint2 *)(iRam000000011d24a468 + 0xb5de);
    uVar14 = *(uint4 *)(param_1 + 0xa74);
    if ((uVar14 & 0xfffffff7) == 0) goto code_r0x00011d247c7c;
code_r0x00011d248310:
    if (((((uVar40 >> 1 & 1) != 0) && (4 < uVar14 - 1)) || ((uint2)((uint2)(uVar14 == 4) & uVar40 >> 2) != 0)) ||
       ((uVar14 = 0, (uVar40 >> 3 & 1) != 0 && (uVar14 = (uint4)(uint1)param_1[0xa85], param_1[0xa85] != 0)))) {
      uVar14 = (uint4)(1 < *(int4 *)(param_1 + 0xa78) - 1U);
    }
  }
  iVar24 = 0x11d24a000;
  uVar40 = *(uint2 *)(param_1 + 0x1d0);
  uVar19 = *(uint2 *)(param_1 + 0x1d2);
  if (cVar41 != '\0') {
    uVar40 = uVar40 >> 1;
    uVar19 = uVar19 >> 1;
  }
  uVar42 = uVar40 >> 1;
  if (cVar39 == '\0') {
    uVar42 = uVar40;
  }
  func_0x00011d23f130(uVar42,uVar19,param_3 + 0x26dc);
  xVar16 = xRam000000011d24a6a8;
  if ((uVar14 == 0) || (param_1[0x24d] == '\0')) {
    func_0x00011ca3625c(param_3 + 0x5600,0,0x908);
    iVar24 = iRam000000011d24a6b0;
    if (*(int4 *)(param_1 + 4) == 2) {
      *(xunknown1 *)(iRam000000011d24a6b0 + 0xbc2) = 0;
      *(xunknown1 *)(iVar24 + 0xbc3) = 0;
    }
    if ((*(int4 *)(param_1 + 0xa74) == 0) &&
       (pxVar18 = (xunknown2 *)func_0x00011cee1fe0(xVar3), pxVar18 != (xunknown2 *)0x0)) {
      *pxVar18 = 0;
      pxVar18[1] = 0;
      pxVar18[2] = 0;
      pxVar18[3] = 0;
      pxVar18[4] = 0;
      pxVar18[5] = 0;
      pxVar18[6] = 0;
      pxVar18[7] = 0;
      pxVar18[8] = 0;
      pxVar18[9] = 0;
      pxVar18[10] = 0;
      pxVar18[0xb] = 0;
      *(xunknown1 *)(pxVar18 + 0xc) = 0;
    }
  }
  else {
    uVar40 = *(uint2 *)(*(int8 *)(iVar24 + 0x468) + 0xb5e0);
    uVar14 = ((uint4)uVar40 * 0x10000 + 0x32) / 100;
    if (uVar40 == 100) {
      uVar14 = 0x10000;
    }
    iVar20 = *(uint2 *)(param_1 + 0x266) * uVar14 + 0x80;
    iVar43 = *(uint2 *)(param_1 + 0x266) * uVar14 + 0x17f;
    if (-1 < iVar20) {
      iVar43 = iVar20;
    }
    iVar20 = ((iVar43 >> 8) * 1000 + 0xb9a) / 0x1734;
    uStack_90 = (uint4)(uint1)param_1[0x26a];
    uStack_8c = (uint4)(uint1)param_1[0x26b];
    uVar14 = *(uint4 *)(param_1 + 0xa7c) & 0x7f;
    uVar15 = *(uint4 *)(param_1 + 0xa7c) >> 8 & 0x7f;
    if (cVar41 != '\0') {
      uVar14 = uVar14 << 1;
      uVar15 = uVar15 << 1;
    }
    uVar32 = uVar14 << 1;
    if (cVar39 == '\0') {
      uVar32 = uVar14;
    }
    if (uVar32 != 1 || uVar15 != 1) {
      uStack_90 = uStack_90 * uVar32 & 0xffff;
      uStack_8c = uStack_8c * uVar15;
    }
    uStack_80 = (uint4)(uint1)param_1[0x268];
    uStack_7c = (uint4)(uint1)param_1[0x269];
    if (param_1[0x28] == '\0') {
      uStack_80 = uStack_80 + 1;
      uStack_7c = uStack_7c + 1;
    }
    else {
      iVar20 = iVar20 * 2;
    }
    func_0x00011d3c1440(1,xRam000000011d24a6a8,0x7a);
    uStack_38 = (1 << (uint8)(5 - uStack_80 & 0x1f)) + uStack_90 * 0x400 >> (uint8)(6 - uStack_80 & 0x1f);
    func_0x00011d3c1440(1,xVar16,0x7a);
    xStack_34 = (1 << (uint8)(5 - uStack_7c & 0x1f)) + uStack_8c * 0x400 >> (uint8)(6 - uStack_7c & 0x1f);
    puVar30 = auStack_4a + 0xd;
    iVar43 = 0;
    puVar23 = (uint2 *)(param_1 + 0x24e);
    do {
      uVar40 = puVar23[4];
      iVar43 = iVar43 + (1 << (uint8)(*puVar23 & 0x1f)) * 0x10000;
      *(int4 *)puVar30 = iVar43;
      func_0x00011d3c1440(1,xVar16,0x88);
      uVar19 = puVar23[8];
      puVar23 = puVar23 + 1;
      *(int4 *)(puVar30 + 8) = (int4)((uint8)((int8)((int2)uVar40 * -0x100) * (int8)iVar20 + 0x8000) >> 0x10);
      func_0x00011d3c1440(1,xVar16,0x88);
      *(int4 *)(puVar30 + 0x10) = (int4)((uint8)((int8)((int2)uVar19 * -0x100) * (int8)iVar20 + 0x8000) >> 0x10);
      puVar30 = puVar30 + 2;
    } while (auStack_4a + 0x15 != puVar30);
    if ((*(int4 *)(param_1 + 0xa74) == 0) &&
       (pxVar18 = (xunknown2 *)func_0x00011cee1fe0(xVar3), pxVar18 != (xunknown2 *)0x0)) {
      puVar30 = auStack_4a + 0x15;
      iVar20 = 0;
      pxVar17 = pxVar18;
      puStack_78 = (uint2 *)(param_1 + 0x24e);
      do {
        xVar8 = 0x8001;
        iVar24 = (int8)*(int4 *)puVar30 * 1000 + 0x8000;
        iVar25 = iVar24 >> 0x10;
        if ((-0x7fff < iVar25) && (xVar8 = (xunknown2)((uint8)iVar24 >> 0x10), 0x7ffe < iVar25)) {
          xVar8 = 0x7fff;
        }
        pxVar17[4] = xVar8;
        xVar8 = 0x8001;
        iVar24 = (int8)*(int4 *)(puVar30 + 8) * 1000 + 0x8000;
        iVar25 = iVar24 >> 0x10;
        if ((-0x7fff < iVar25) && (xVar8 = (xunknown2)((uint8)iVar24 >> 0x10), 0x7ffe < iVar25)) {
          xVar8 = 0x7fff;
        }
        pxVar17[8] = xVar8;
        puVar30 = puVar30 + 2;
        puVar23 = puStack_78 + 1;
        iVar43 = 0;
        if ((uint1)param_1[0x26a] != 0) {
          iVar43 = (((1 << (uint8)(*puStack_78 & 0x1f)) << (uint8)(5 - (uint1)param_1[0x268] & 0x1f)) << 6) /
                   (int4)(uint4)(uint1)param_1[0x26a];
        }
        iVar2 = iVar43 * 2;
        if (param_1[0x28] == '\0') {
          iVar2 = iVar43;
        }
        iVar20 = iVar20 + iVar2;
        *pxVar17 = (int2)iVar20;
        pxVar17 = pxVar17 + 1;
        puStack_78 = puVar23;
      } while (puVar23 != (uint2 *)(param_1 + 0x256));
      *(xunknown1 *)(pxVar18 + 0xc) = 1;
    }
    iVar24 = iRam000000011d24a6b0;
    if (*(int4 *)(param_1 + 4) == 2) {
      *(xunknown1 *)(iRam000000011d24a6b0 + 0xbc0) = 1;
      *(xunknown1 *)(iVar24 + 0xbc1) = 0;
      uVar14 = uStack_80 | (uint4)(uint1)param_1[0x24d] << 0xc | uStack_7c << 4;
      *(char *)(iVar24 + 0xbc2) = (char)uVar14;
      *(char *)(iVar24 + 0xbc3) = (char)(uVar14 >> 8);
      *(xunknown1 *)(iVar24 + 0xbc4) = 0;
      *(xunknown1 *)(iVar24 + 0xbc5) = 0;
      *(char *)(iVar24 + 0xbc6) = (char)uStack_8c;
      *(uint1 *)(iVar24 + 0xbc7) = (uint1)(uStack_8c >> 8) | (uint1)uStack_90;
      *(xunknown1 *)(iVar24 + 0xbc8) = 0;
      *(xunknown1 *)(iVar24 + 0xbc9) = 0;
      uVar40 = *(uint2 *)(param_1 + 0x254);
      xVar8 = *(xunknown2 *)(param_1 + 0x252);
      uVar14 = (uint4)*(uint2 *)(param_1 + 0x24e) | (uint4)*(uint2 *)(param_1 + 0x250) << 4;
      *(char *)(iVar24 + 0xbca) = (char)uVar14;
      *(uint1 *)(iVar24 + 0xbcb) = (uint1)xVar8 | (uint1)(((uint4)uVar40 << 0xc) >> 8) | (uint1)(uVar14 >> 8);
      xVar16 = xRam000000011d24a6a8;
      func_0x00011d3c1440(1,xRam000000011d24a6a8,0x8f);
      func_0x00011d3c1440(1,xVar16,0x8f);
      *(char *)(iVar24 + 0xbcc) = (char)((int4)unaff_x21 + 0x400U >> 0xb);
      *(char *)(iVar24 + 0xbcd) = (char)((int4)((uint8)unaff_x21 >> 0x20) + 0x400 >> 0xb);
      func_0x00011d3c1440(1,xVar16,0x8f);
      func_0x00011d3c1440(1,xVar16,0x8f);
      *(char *)(iVar24 + 0xbce) = (char)((int4)unaff_x22 + 0x400U >> 0xb);
      *(char *)(iVar24 + 0xbcf) = (char)((int4)((uint8)unaff_x22 >> 0x20) + 0x400 >> 0xb);
      *(xunknown1 *)(iVar24 + 0xbd0) = 0;
      *(xunknown1 *)(iVar24 + 0xbd1) = 0;
      *(char *)(iVar24 + 0xbd2) = (char)*(xunknown2 *)(iVar24 + 0xbca);
      *(char *)(iVar24 + 0xbd3) = (char)((uint2)*(xunknown2 *)(iVar24 + 0xbca) >> 8);
      func_0x00011d3c1440(1,xVar16,0x8f);
      func_0x00011d3c1440(1,xVar16,0x8f);
      *(char *)(iVar24 + 0xbd4) = (char)((int4)unaff_x30 + 0x400U >> 0xb);
      *(char *)(iVar24 + 0xbd5) = (char)((int4)((uint8)unaff_x30 >> 0x20) + 0x400 >> 0xb);
      func_0x00011d3c1440(1,xVar16,0x8f);
      func_0x00011d3c1440(1,xVar16,0x8f);
      *(char *)(iVar24 + 0xbd6) = (char)(iStack_8 + 0x400U >> 0xb);
      *(char *)(iVar24 + 0xbd7) = (char)(iStack_4 + 0x400 >> 0xb);
    }
    func_0x00011d241aa0(*(xunknown4 *)(param_1 + 0xa7c),&uStack_38,param_3 + 0x26e0,param_3 + 0x26e2,param_3 + 0x5500,
                        cVar41,cVar39);
  }
  *(xunknown4 *)(param_3 + 0x5500) = 0x100;
  func_0x00011d5e6180(param_3 + 0x5600,0x908);
  xVar16 = func_0x00011d1fec00(param_3 + 0x5600);
  *(xunknown8 *)(param_3 + 10000) = xVar16;
  *(xunknown1 *)(param_4 + 0x3c) = 1;
code_r0x00011d2479cc:
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) == 0) {
    *(xunknown1 *)(param_4 + 0x40) = 0;
    *(xunknown4 *)(param_4 + 0x44) = 0;
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  else {
    *(xunknown4 *)(param_3 + 0x6000) = 1;
    pxVar18 = (xunknown2 *)(param_3 + 0x6008);
    *(xunknown4 *)(param_3 + 0x6004) = 0;
    do {
      *pxVar18 = 0;
      pxVar18[3] = 0x800;
      pxVar18[6] = 0xf800;
      pxVar18[9] = 0xe00;
      pxVar18[0xc] = 0xf200;
      pxVar18[0xf] = 0;
      pxVar18[0x12] = 0;
      pxVar18[0x15] = 0xffff;
      pxVar18[0x18] = 0;
      pxVar18[0x1b] = 0xffff;
      pxVar18[0x1e] = 0;
      pxVar18[0x21] = 0xffff;
      pxVar18[0x24] = 0;
      pxVar18[0x27] = 0xffff;
      pxVar18[0x2a] = 0;
      pxVar18 = pxVar18 + 1;
    } while ((xunknown2 *)(param_3 + 0x600e) != pxVar18);
    *(xunknown2 *)(param_3 + 0x6062) = 0;
    *(xunknown2 *)(param_3 + 0x6064) = 0;
    *(xunknown2 *)(param_3 + 0x6066) = 0;
    *(xunknown2 *)(param_3 + 0x6068) = 0;
    *(xunknown4 *)(param_3 + 0x606c) = 1;
    *(xunknown4 *)(param_3 + 0x6070) = 1;
    *(xunknown4 *)(param_3 + 0x26f4) = 1;
    *(xunknown4 *)(param_3 + 0x26f8) = 1;
    *(xunknown4 *)(param_3 + 0x26fc) = 0x1000100;
    *(xunknown4 *)(param_3 + 0x2700) = 0;
    *(xunknown4 *)(param_3 + 0x2704) = 0;
    *(xunknown4 *)(param_3 + 0x2708) = 0;
    *(xunknown1 *)(param_4 + 0x40) = 1;
    *(xunknown4 *)(param_4 + 0x44) = 1;
    uVar14 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar14 >> 0xf & 1) == 0) {
    *(xunknown1 *)(param_4 + 0x3b) = 0;
  }
  else {
    if (((*(uint4 *)(param_1 + 0xa74) == 8 || *(uint4 *)(param_1 + 0xa74) < 6) && (param_1[0xa85] == '\0')) &&
       ((*(int2 *)(param_1 + 0x1f8) <= *(int2 *)(iRam000000011d24a468 + 0x17982) ||
        (*(int2 *)(iRam000000011d24a468 + 0x17984) <= *(int2 *)(param_1 + 0x1fa))))) {
      xVar16 = xRam000000011d24a460;
      xVar22 = xRam000000011d24a458;
    }
    else {
      xVar16 = xRam000000011d24a450;
      xVar22 = xRam000000011d24a448;
    }
    func_0x00011d242410(xVar16,xVar22,param_3 + 0x544a);
    *(xunknown1 *)(param_4 + 0x3b) = 1;
  }
  *(xunknown1 *)(param_4 + 0x30) = 0;
  *(xunknown4 *)(param_3 + 0x5200) = 0xf0100;
  *(xunknown4 *)(param_3 + 0x5204) = 0x32ade3da;
  *(xunknown4 *)(param_3 + 21000) = 0x40808f04;
  *(xunknown4 *)(param_3 + 0x520c) = 0x446519fc;
  *(xunknown4 *)(param_3 + 0x5210) = 0x88b6a5d5;
  if (param_1[0x1f] == '\x01') {
    pxVar18 = (xunknown2 *)(*(int8 *)(iRam000000011d24a6b8 + 0x1978) + 0xc);
    pxVar17 = (xunknown2 *)(param_3 + 0x5214);
    pxVar21 = (xunknown4 *)(param_3 + 0x52d8);
    do {
      *pxVar17 = *pxVar18;
      pxVar17[0x31] = pxVar18[0x31];
      *pxVar21 = 0;
      pxVar18 = pxVar18 + 1;
      pxVar17 = pxVar17 + 1;
      pxVar21 = pxVar21 + 1;
    } while ((xunknown2 *)(param_3 + 0x5276) != pxVar17);
    *(xunknown1 *)(param_4 + 0x38) = 1;
  }
  else {
    pxVar18 = (xunknown2 *)(param_3 + 0x5214);
    pxVar21 = (xunknown4 *)(param_3 + 0x52d8);
    do {
      *pxVar18 = 0;
      pxVar18[0x31] = 0;
      *pxVar21 = 0;
      pxVar18 = pxVar18 + 1;
      pxVar21 = pxVar21 + 1;
    } while ((xunknown2 *)(param_3 + 0x5274) != pxVar18);
    *(xunknown2 *)(param_3 + 0x5274) = 0xffff;
    *(xunknown2 *)(param_3 + 0x52d6) = 0xffff;
    *(xunknown4 *)(param_3 + 0x5398) = 0x8000;
    *(xunknown1 *)(param_4 + 0x38) = 0;
  }
  *(xunknown4 *)(param_3 + 0x539c) = 0x10000;
  *(xunknown4 *)(param_3 + 0x53a0) = 0;
  *(xunknown4 *)(param_3 + 0x53a4) = 0;
  *(xunknown4 *)(param_3 + 0x53a8) = 0;
  *(xunknown4 *)(param_3 + 0x53ac) = 0;
  *(xunknown4 *)(param_3 + 0x53b0) = 0x10000;
  *(xunknown4 *)(param_3 + 0x53b4) = 0;
  *(xunknown4 *)(param_3 + 0x53b8) = 0;
  *(xunknown4 *)(param_3 + 0x53bc) = 0;
  *(xunknown4 *)(param_3 + 0x53c0) = 0;
  *(xunknown4 *)(param_3 + 0x53c4) = 0x10000;
  *(xunknown4 *)(param_3 + 0x53c8) = 0;
  *(xunknown4 *)(param_3 + 0x53cc) = 0;
  *(xunknown4 *)(param_3 + 0x53d0) = 0;
  *(xunknown4 *)(param_3 + 0x53d4) = 0;
  *(xunknown4 *)(param_3 + 0x53d8) = 0x10000;
  *(xunknown4 *)(param_3 + 0x53e0) = 0;
  *(xunknown4 *)(param_3 + 0x53dc) = 0xffff;
  *(xunknown1 *)(param_4 + 0x39) = 0;
  return;
}
