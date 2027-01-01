
void F_8114F0(char *param_1,int8 param_2,xunknown1 *param_3)

{
  int4 iVar1;
  xunknown4 xVar2;
  uint1 uVar3;
  int2 iVar4;
  uint4 uVar5;
  xunknown1 xVar6;
  xunknown2 xVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  xunknown8 xVar15;
  xunknown2 *pxVar16;
  xunknown2 *pxVar17;
  uint2 uVar18;
  int4 iVar19;
  xunknown4 *pxVar20;
  xunknown8 xVar21;
  uint2 *puVar22;
  int8 iVar23;
  int8 iVar24;
  uint4 uVar25;
  uint8 uVar26;
  uint4 uVar28;
  uint4 uVar27;
  int4 *piVar29;
  uint4 uVar30;
  uint4 uVar31;
  uint4 uVar32;
  uint4 uVar33;
  uint4 uVar34;
  uint2 uVar35;
  uint4 uVar36;
  uint8 uVar37;
  char cVar38;
  int8 *piVar39;
  uint2 uVar40;
  uint2 *puVar41;
  char cVar42;
  uint2 uVar43;
  int4 iVar44;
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
  uint4 uStack_34;
  int8 iStack_30;
  int8 iStack_28;
  xunknown8 xStack_20;
  int4 iStack_18;
  int4 iStack_14;
  int4 aiStack_10 [4];
  
  xVar2 = *(xunknown4 *)(param_2 + -0x2500);
  *param_3 = 0;
  *(xunknown4 *)(param_2 + 0x3a0) = 0;
  *(xunknown4 *)(param_2 + 0x398) = 0x800;
  *(xunknown4 *)(param_2 + 0x39c) = 0xfffffe00;
  *(xunknown4 *)(param_2 + 0x3a4) = 0xfffff800;
  *(xunknown4 *)(param_2 + 0x3a8) = 0x200;
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xb & 1) == 0) {
code_r0x00011d247578:
    param_3[3] = 0;
    *(xunknown4 *)(param_3 + 0x24) = 0;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xc & 1) != 0) goto code_r0x00011d247808;
code_r0x00011d247588:
    *(xunknown4 *)(param_2 + 0x778) = 0;
    param_3[4] = 0;
    *(xunknown4 *)(param_3 + 8) = 0;
  }
  else {
    if (param_1[0xa71] == '\0') {
      iVar4 = *(int2 *)(iRam000000011d24a468 + 0x16dd6);
    }
    else {
      iVar4 = *(int2 *)(iRam000000011d24a468 + 0x16e0c);
    }
    if (iVar4 == 0) goto code_r0x00011d247578;
    func_0x00011d242a70(param_1,param_2 + 0x3ac,param_2 + 8,param_3 + 0x24);
    param_3[3] = 1;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xc & 1) == 0) goto code_r0x00011d247588;
code_r0x00011d247808:
    iVar23 = param_2 + 0x768;
    func_0x00011d3c1440(*(int2 *)(param_1 + 0x222) != 0,xRam000000011d24a470,0xc0f);
    iVar4 = *(int2 *)(param_1 + 0x1fa) + -0x100;
    if (1 < (uint1)(param_1[8] - 0xfU)) {
      iVar4 = *(int2 *)(param_1 + 0x1fa);
    }
    iVar19 = (int4)iVar4;
    cVar42 = param_1[9];
    uVar13 = *(uint4 *)(param_1 + 0xa74);
    puStack_60 = (uint2 *)0x0;
    if (uVar13 == 0xc) {
      if (cVar42 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a4d0,7,iVar19,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a4b8,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a4c0,7,iVar19,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a4b8,xRam000000011d24a4c8,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a4a8,7,iVar19,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a4b8,xRam000000011d24a4b0,iVar23,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    else if (uVar13 < 0xd) {
      if (uVar13 == 9) {
code_r0x00011d2499f8:
        if (cVar42 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a5f0,7,iVar19,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a5d8,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a5e0,7,iVar19,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a5d8,xRam000000011d24a5e8,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a5c8,7,iVar19,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a5d8,xRam000000011d24a5d0,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else if (uVar13 < 10) {
        if (uVar13 == 6) goto code_r0x00011d2499f8;
code_r0x00011d249a44:
        if (cVar42 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a650,7,iVar19,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a638,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a640,7,iVar19,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a638,xRam000000011d24a648,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a628,7,iVar19,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a638,xRam000000011d24a630,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else if (uVar13 == 10) {
        if (cVar42 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a620,7,iVar19,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a608,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a610,7,iVar19,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a608,xRam000000011d24a618,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a5f8,7,iVar19,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a608,xRam000000011d24a600,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        if (uVar13 != 0xb) goto code_r0x00011d249a44;
        if (cVar42 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a4a0,7,iVar19,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a488,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a490,7,iVar19,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a488,xRam000000011d24a498,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a478,7,iVar19,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a488,xRam000000011d24a480,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
    }
    else if (uVar13 == 0xf) {
      if (cVar42 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a560,7,iVar19,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a548,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a550,7,iVar19,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a548,xRam000000011d24a558,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a538,7,iVar19,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a548,xRam000000011d24a540,iVar23,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    else if (uVar13 < 0x10) {
      if (uVar13 == 0xd) {
        if (cVar42 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a500,7,iVar19,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a4e8,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a4f0,7,iVar19,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a4e8,xRam000000011d24a4f8,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a4d8,7,iVar19,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a4e8,xRam000000011d24a4e0,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        if (uVar13 != 0xe) goto code_r0x00011d249a44;
        if (cVar42 == '\0') {
          if (param_1[10] == '\0') {
            func_0x00011d2629b0(xRam000000011d24a530,7,iVar19,&uStack_38);
            func_0x00011d23ed70(xRam000000011d24a518,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
          else {
            func_0x00011d2629b0(xRam000000011d24a520,7,iVar19,&uStack_38);
            func_0x00011d23efd0(xRam000000011d24a518,xRam000000011d24a528,iVar23,&puStack_60,&uStack_68,&uStack_64);
          }
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a508,7,iVar19,&uStack_38);
          func_0x00011d23ee70(xRam000000011d24a518,xRam000000011d24a510,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
    }
    else if (uVar13 == 0x10) {
      if (cVar42 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a590,7,iVar19,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a578,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a580,7,iVar19,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a578,xRam000000011d24a588,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a568,7,iVar19,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a578,xRam000000011d24a570,iVar23,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    else {
      if (uVar13 != 0x11) goto code_r0x00011d249a44;
      if (cVar42 == '\0') {
        if (param_1[10] == '\0') {
          func_0x00011d2629b0(xRam000000011d24a5c0,7,iVar19,&uStack_38);
          func_0x00011d23ed70(xRam000000011d24a5a8,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
        else {
          func_0x00011d2629b0(xRam000000011d24a5b0,7,iVar19,&uStack_38);
          func_0x00011d23efd0(xRam000000011d24a5a8,xRam000000011d24a5b8,iVar23,&puStack_60,&uStack_68,&uStack_64);
        }
      }
      else {
        func_0x00011d2629b0(xRam000000011d24a598,7,iVar19,&uStack_38);
        func_0x00011d23ee70(xRam000000011d24a5a8,xRam000000011d24a5a0,iVar23,&puStack_60,&uStack_68,&uStack_64);
      }
    }
    uVar13 = uStack_34;
    puVar41 = puStack_60;
    iVar23 = iRam000000011d24a468;
    if ((uint1)(param_1[8] - 0xfU) < 2) {
      *(uint2 *)(param_2 + 0x7e4) = (uint2)*(uint1 *)(iRam000000011d24a468 + 0x125d0);
      *(uint2 *)(param_2 + 0x7e6) = (uint2)*(uint1 *)(iVar23 + 0x125d1);
      *(uint2 *)(param_2 + 0x7e8) = (uint2)*(uint1 *)(iVar23 + 0x125d2);
      *(uint2 *)(param_2 + 0x7ea) = (uint2)*(uint1 *)(iVar23 + 0x125d3);
      *(uint2 *)(param_2 + 0x7ec) = (uint2)*(uint1 *)(iVar23 + 0x125d4);
      *(uint2 *)(param_2 + 0x7ee) = (uint2)*(uint1 *)(iVar23 + 0x125d5);
      *(uint2 *)(param_2 + 0x7f0) = (uint2)*(uint1 *)(iVar23 + 0x125d6);
      *(uint2 *)(param_2 + 0x7f2) = (uint2)*(uint1 *)(iVar23 + 0x125d7);
      *(uint2 *)(param_2 + 0x7f4) = (uint2)*(uint1 *)(iVar23 + 0x125d8);
      *(uint2 *)(param_2 + 0x7f6) = (uint2)*(uint1 *)(iVar23 + 0x125d9);
      *(uint2 *)(param_2 + 0x7f8) = (uint2)*(uint1 *)(iVar23 + 0x125da);
      *(uint2 *)(param_2 + 0x7fa) = (uint2)*(uint1 *)(iVar23 + 0x125db);
      *(uint2 *)(param_2 + 0x7fc) = (uint2)*(uint1 *)(iVar23 + 0x125dc);
      *(uint2 *)(param_2 + 0x7fe) = (uint2)*(uint1 *)(iVar23 + 0x125dd);
      *(uint2 *)(param_2 + 0x800) = (uint2)*(uint1 *)(iVar23 + 0x125de);
      *(uint2 *)(param_2 + 0x802) = (uint2)*(uint1 *)(iVar23 + 0x125df);
      *(uint2 *)(param_2 + 0x804) = (uint2)*(uint1 *)(iVar23 + 0x125e0);
    }
    iVar24 = 0xc;
    iVar23 = 0;
    puVar22 = auStack_56;
    uVar26 = (uint8)uStack_38;
    do {
      *(int2 *)(iVar23 + (int8)puVar22) =
           (int2)(((uint8)*(uint2 *)(iStack_28 + iVar23) * (uint8)uVar13 + uVar26 * *(uint2 *)(iStack_30 + iVar23) +
                   0x40000000 >> 0x1f & 0xffff) * (uint8)uStack_68 + 0x8000 >> 0x10);
      *(int2 *)(iVar24 + (int8)puVar22) =
           (int2)(((uint8)*(uint2 *)(iStack_28 + iVar24) * (uint8)uVar13 + uVar26 * *(uint2 *)(iStack_30 + iVar24) +
                   0x40000000 >> 0x1f & 0xffff) * (uint8)uStack_68 + 0x8000 >> 0x10);
      iVar23 = iVar23 + 2;
      iVar24 = iVar24 + 2;
    } while (iVar24 != 0x18);
    uVar37 = (uint8)uStack_64;
    uStack_3a = (uint2)(((uint8)*(uint2 *)(iStack_28 + 0x1c) * (uint8)uVar13 + uVar26 * *(uint2 *)(iStack_30 + 0x1c) +
                         0x40000000 >> 0x1f & 0xffff) * uVar37 + 0x8000 >> 0x10);
    uStack_3e = (uint2)(((uint8)*(uint2 *)(iStack_28 + 0x18) * (uint8)uVar13 + uVar26 * *(uint2 *)(iStack_30 + 0x18) +
                         0x40000000 >> 0x1f & 0xffff) * uVar37 + 0x8000 >> 0x10);
    uStack_3c = (uint2)(((uint8)*(uint2 *)(iStack_28 + 0x1a) * (uint8)uVar13 + uVar26 * *(uint2 *)(iStack_30 + 0x1a) +
                         0x40000000 >> 0x1f & 0xffff) * uVar37 + 0x8000 >> 0x10);
    if ((param_1[0xa70] == '\0') && (param_1[0xa71] == '\0')) {
      uVar3 = param_1[0x10];
      if (param_1[9] == '\0') {
        if (uVar3 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d249954. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((int8)*(int2 *)(iRam000000011d24a660 + (uint8)(uint4)uVar3 * 2) * 4 + 0x11d249958))();
          return;
        }
        goto code_r0x00011d249238;
      }
      if (uVar3 < 0x15) {
                    /* WARNING: Could not recover jumptable at 0x00011d249aa4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011d24a658 + (uint8)(uint4)uVar3 * 2) * 4 + 0x11d249aa8))();
        return;
      }
      uVar40 = *(uint2 *)(iRam000000011d24a468 + 0x13e68);
    }
    else {
code_r0x00011d249238:
      uVar40 = *(uint2 *)(iRam000000011d24a468 + 0x13e14);
    }
    uVar13 = uVar40 & 0xff;
    uVar26 = (uint8)(uVar40 >> 8) << 9;
    if ((uVar13 != 0x80) && (uVar26 = 0xffffffff, (uVar40 & 0xff) != 0)) {
      uVar26 = 0;
      if ((uint8)uVar13 != 0) {
        uVar26 = ((uint8)(uVar40 >> 8) * 0x10000 + (uint8)(uVar13 >> 1)) / (uint8)uVar13;
      }
    }
    do {
      *puVar22 = (uint2)(*puVar22 * uVar26 + 0x8000 >> 0x10);
      puVar22[6] = (uint2)(puVar22[6] * uVar26 + 0x8000 >> 0x10);
      puVar22 = puVar22 + 1;
    } while (auStack_4a != puVar22);
    uVar31 = (uint4)auStack_56[0];
    uVar13 = (uint4)auStack_56[1];
    uVar14 = (uint4)auStack_56[2];
    uVar34 = (uint4)auStack_56[3];
    uVar33 = (uint4)auStack_56[4];
    uVar32 = (uint4)auStack_56[5];
    if (((((uVar31 == 0) && (uVar13 == 0)) && (uVar14 == 0)) && ((uVar34 == 0 && (uVar33 == 0)))) && (uVar32 == 0)) {
      *(xunknown4 *)(param_2 + 0x79c) = 0;
    }
    uVar8 = 0x400;
    uVar40 = *puStack_60;
    if (((uVar40 >> 8 & 1) != 0) &&
       (uVar9 = (int4)((uint4)*(uint2 *)(param_1 + 0x21e) + (uint4)*(uint2 *)(param_1 + 0x220) + 1) >> 1,
       uVar8 = uVar9 & 0xffff, uVar9 < 0x400)) {
      uVar8 = 0x400;
    }
    if ((uVar40 & 1) == 0) {
      uVar43 = 0x400;
      uVar18 = 0x400;
      if ((uVar40 >> 4 & 1) != 0) goto code_r0x00011d248684;
code_r0x00011d249254:
      uVar35 = 0x400;
      uVar40 = 0x400;
    }
    else {
      uVar18 = *(uint2 *)(param_1 + 0x222);
      if (uVar18 < 0x400) {
        uVar18 = 0x400;
      }
      uVar43 = *(uint2 *)(param_1 + 0x21c);
      if (uVar43 < 0x400) {
        uVar43 = 0x400;
      }
      if ((uVar40 >> 4 & 1) == 0) goto code_r0x00011d249254;
code_r0x00011d248684:
      uVar40 = *(uint2 *)(param_1 + 0x222);
      if (uVar40 < 0x400) {
        uVar40 = 0x400;
      }
      uVar35 = *(uint2 *)(param_1 + 0x21c);
      if (uVar35 < 0x400) {
        uVar35 = 0x400;
      }
    }
    uVar8 = func_0x00011d241a20(uVar8,iVar19,puStack_60[1],puStack_60[2],puStack_60[3]);
    uVar8 = uVar8 & 0xffff;
    uVar9 = func_0x00011d241a20(uVar18,iVar19,puVar41[1],puVar41[2],puVar41[3]);
    uVar9 = uVar9 & 0xffff;
    uVar10 = func_0x00011d241a20(uVar43,iVar19,puVar41[1],puVar41[2],puVar41[3]);
    uVar10 = uVar10 & 0xffff;
    uVar11 = func_0x00011d241a20(uVar40,iVar19,puVar41[1],puVar41[2],puVar41[3]);
    uVar11 = uVar11 & 0xffff;
    uVar12 = func_0x00011d241a20(uVar35,iVar19,puVar41[1],puVar41[2],puVar41[3]);
    uVar12 = uVar12 & 0xffff;
    iVar19 = uVar31 * uVar8;
    if (iVar19 < 0) {
      uVar36 = iVar19 + 0x200U;
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar36 = iVar19 - 0x1ffU;
      }
      uVar36 = (int4)uVar36 >> 10;
    }
    else {
      uVar36 = iVar19 + 0x200U >> 10;
    }
    if (0x3fff < uVar36) {
      uVar36 = 0x3fff;
    }
    *(int2 *)(param_2 + 0x806) = (int2)uVar36;
    iVar19 = uVar31 * uVar11;
    if (iVar19 < 0) {
      uVar36 = iVar19 + 0x200U;
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar36 = iVar19 - 0x1ffU;
      }
      uVar36 = (int4)uVar36 >> 10;
    }
    else {
      uVar36 = iVar19 + 0x200U >> 10;
    }
    if (0x3fff < uVar36) {
      uVar36 = 0x3fff;
    }
    *(int2 *)(param_2 + 0x812) = (int2)uVar36;
    iVar19 = uVar31 * uVar12;
    uVar27 = (uint4)uStack_3a;
    uVar28 = (uint4)uStack_3a;
    uVar25 = (uint4)uStack_3e;
    uVar36 = (uint4)uStack_3e;
    uVar31 = (uint4)uStack_3c;
    if (iVar19 < 0) {
      uVar30 = iVar19 + 0x200U;
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar30 = iVar19 - 0x1ffU;
      }
      uVar30 = (int4)uVar30 >> 10;
      if (0x3fff < uVar30) {
        uVar30 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x81e) = (int2)uVar30;
      uVar30 = uVar8 * uVar13 + 0x200;
      if (-1 < (int4)(uVar8 * uVar13)) goto code_r0x00011d2487cc;
code_r0x00011d24929c:
      uVar5 = uVar8 * uVar13 - 0x1ff;
      if (-1 < (int4)uVar5) {
        uVar30 = uVar5;
      }
      uVar30 = (int4)uVar30 >> 10;
      if (0x3fff < uVar30) {
        uVar30 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x808) = (int2)uVar30;
      uVar30 = uVar11 * uVar13 + 0x200;
      if (-1 < (int4)(uVar11 * uVar13)) goto code_r0x00011d2487ec;
code_r0x00011d2492c4:
      uVar5 = uVar11 * uVar13 - 0x1ff;
      if (-1 < (int4)uVar5) {
        uVar30 = uVar5;
      }
      uVar30 = (int4)uVar30 >> 10;
      if (0x3fff < uVar30) {
        uVar30 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x814) = (int2)uVar30;
      if (-1 < (int4)(uVar12 * uVar13)) goto code_r0x00011d248808;
code_r0x00011d2492e8:
      iVar44 = uVar12 * uVar13 + -0x1ff;
      iVar19 = uVar12 * uVar13 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x820) = (int2)uVar13;
      uVar13 = uVar8 * uVar14 + 0x200;
      if (-1 < (int4)(uVar8 * uVar14)) goto code_r0x00011d24882c;
code_r0x00011d249314:
      uVar30 = uVar8 * uVar14 - 0x1ff;
      if (-1 < (int4)uVar30) {
        uVar13 = uVar30;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x80a) = (int2)uVar13;
      uVar13 = uVar11 * uVar14 + 0x200;
      if (-1 < (int4)(uVar11 * uVar14)) goto code_r0x00011d24884c;
code_r0x00011d24933c:
      uVar30 = uVar11 * uVar14 - 0x1ff;
      if (-1 < (int4)uVar30) {
        uVar13 = uVar30;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x816) = (int2)uVar13;
      if (-1 < (int4)(uVar12 * uVar14)) goto code_r0x00011d248868;
code_r0x00011d249360:
      iVar44 = uVar12 * uVar14 + -0x1ff;
      iVar19 = uVar12 * uVar14 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x822) = (int2)uVar13;
      uVar13 = uVar8 * uVar34 + 0x200;
      if (-1 < (int4)(uVar8 * uVar34)) goto code_r0x00011d24888c;
code_r0x00011d24938c:
      uVar14 = uVar8 * uVar34 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x80c) = (int2)uVar13;
      uVar13 = uVar34 * uVar9 + 0x200;
      if (-1 < (int4)(uVar34 * uVar9)) goto code_r0x00011d2488ac;
code_r0x00011d2493b4:
      uVar14 = uVar34 * uVar9 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x818) = (int2)uVar13;
      if (-1 < (int4)(uVar34 * uVar10)) goto code_r0x00011d2488c8;
code_r0x00011d2493d8:
      iVar44 = uVar34 * uVar10 + -0x1ff;
      iVar19 = uVar34 * uVar10 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x824) = (int2)uVar13;
      uVar13 = uVar8 * uVar33 + 0x200;
      if (-1 < (int4)(uVar8 * uVar33)) goto code_r0x00011d2488ec;
code_r0x00011d249404:
      uVar14 = uVar8 * uVar33 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x80e) = (int2)uVar13;
      uVar13 = uVar9 * uVar33 + 0x200;
      if (-1 < (int4)(uVar9 * uVar33)) goto code_r0x00011d24890c;
code_r0x00011d24942c:
      uVar14 = uVar9 * uVar33 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x81a) = (int2)uVar13;
      if (-1 < (int4)(uVar10 * uVar33)) goto code_r0x00011d248928;
code_r0x00011d249450:
      iVar44 = uVar10 * uVar33 + -0x1ff;
      iVar19 = uVar10 * uVar33 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x826) = (int2)uVar13;
      uVar13 = uVar8 * uVar32 + 0x200;
      if (-1 < (int4)(uVar8 * uVar32)) goto code_r0x00011d24894c;
code_r0x00011d24947c:
      uVar14 = uVar8 * uVar32 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x810) = (int2)uVar13;
      uVar13 = uVar9 * uVar32 + 0x200;
      if (-1 < (int4)(uVar9 * uVar32)) goto code_r0x00011d24896c;
code_r0x00011d2494a4:
      uVar14 = uVar9 * uVar32 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x81c) = (int2)uVar13;
      if (-1 < (int4)(uVar10 * uVar32)) goto code_r0x00011d248988;
code_r0x00011d2494c8:
      iVar44 = uVar10 * uVar32 + -0x1ff;
      iVar19 = uVar10 * uVar32 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x828) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[0];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d2489b0;
code_r0x00011d2494f8:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x854) = (int2)uVar13;
      iVar19 = uVar11 * auStack_4a[0];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d2489d0;
code_r0x00011d249520:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x866) = (int2)uVar13;
      iVar19 = uVar12 * auStack_4a[0];
      if (-1 < iVar19) goto code_r0x00011d2489ec;
code_r0x00011d249544:
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x876) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[1];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248a14;
code_r0x00011d249574:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x856) = (int2)uVar13;
      iVar19 = uVar11 * auStack_4a[1];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248a34;
code_r0x00011d24959c:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x868) = (int2)uVar13;
      iVar19 = uVar12 * auStack_4a[1];
      if (-1 < iVar19) goto code_r0x00011d248a50;
code_r0x00011d2495c0:
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x878) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[2];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248a78;
code_r0x00011d2495f0:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x858) = (int2)uVar13;
      iVar19 = uVar11 * auStack_4a[2];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248a98;
code_r0x00011d249618:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x86a) = (int2)uVar13;
      iVar19 = uVar12 * auStack_4a[2];
      if (-1 < iVar19) goto code_r0x00011d248ab4;
code_r0x00011d24963c:
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x87a) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[3];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248adc;
code_r0x00011d24966c:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x860) = (int2)uVar13;
      iVar19 = uVar9 * auStack_4a[3];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248afc;
code_r0x00011d249694:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x870) = (int2)uVar13;
      iVar19 = uVar10 * auStack_4a[3];
      if (-1 < iVar19) goto code_r0x00011d248b18;
code_r0x00011d2496b8:
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x880) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[4];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248b40;
code_r0x00011d2496e8:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x862) = (int2)uVar13;
      iVar19 = uVar9 * auStack_4a[4];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248b60;
code_r0x00011d249710:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x872) = (int2)uVar13;
      iVar19 = uVar10 * auStack_4a[4];
      if (-1 < iVar19) goto code_r0x00011d248b7c;
code_r0x00011d249734:
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x882) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[5];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248ba4;
code_r0x00011d249764:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x864) = (int2)uVar13;
      iVar19 = uVar9 * auStack_4a[5];
      uVar13 = iVar19 + 0x200;
      if (-1 < iVar19) goto code_r0x00011d248bc4;
code_r0x00011d24978c:
      if (-1 < (int4)(iVar19 - 0x1ffU)) {
        uVar13 = iVar19 - 0x1ffU;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x874) = (int2)uVar13;
      iVar19 = uVar10 * auStack_4a[5];
      if (-1 < iVar19) goto code_r0x00011d248be0;
code_r0x00011d2497b0:
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x884) = (int2)uVar13;
      uVar13 = uVar8 * uVar27 + 0x200;
      if (-1 < (int4)(uVar8 * uVar27)) goto code_r0x00011d248c04;
code_r0x00011d2497dc:
      uVar14 = uVar8 * uVar27 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x886) = (int2)uVar13;
      uVar13 = uVar11 * uVar27 + 0x200;
      if (-1 < (int4)(uVar11 * uVar27)) goto code_r0x00011d248c24;
code_r0x00011d249804:
      uVar14 = uVar11 * uVar27 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x88c) = (int2)uVar13;
      if (-1 < (int4)(uVar12 * uVar28)) goto code_r0x00011d248c40;
code_r0x00011d249828:
      iVar44 = uVar12 * uVar28 + -0x1ff;
      iVar19 = uVar12 * uVar28 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x892) = (int2)uVar13;
      uVar13 = uVar8 * uVar25 + 0x200;
      if (-1 < (int4)(uVar8 * uVar25)) goto code_r0x00011d248c64;
code_r0x00011d249854:
      uVar14 = uVar8 * uVar25 - 0x1ff;
      if (-1 < (int4)uVar14) {
        uVar13 = uVar14;
      }
      uVar13 = (int4)uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x888) = (int2)uVar13;
      if (-1 < (int4)(uVar11 * uVar25)) goto code_r0x00011d248c80;
code_r0x00011d249878:
      iVar44 = uVar11 * uVar25 + -0x1ff;
      iVar19 = uVar11 * uVar25 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x88e) = (int2)uVar13;
      if (-1 < (int4)(uVar12 * uVar36)) goto code_r0x00011d248ca0;
code_r0x00011d2498a0:
      iVar44 = uVar12 * uVar36 + -0x1ff;
      iVar19 = uVar12 * uVar36 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x894) = (int2)uVar13;
      if (-1 < (int4)(uVar8 * uVar31)) goto code_r0x00011d248cc0;
code_r0x00011d2498c8:
      iVar44 = uVar8 * uVar31 + -0x1ff;
      iVar19 = uVar8 * uVar31 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x88a) = (int2)uVar13;
      if (-1 < (int4)(uVar9 * uVar31)) goto code_r0x00011d248ce0;
code_r0x00011d2498f0:
      iVar44 = uVar9 * uVar31 + -0x1ff;
      iVar19 = uVar9 * uVar31 + 0x200;
      if (-1 < iVar44) {
        iVar19 = iVar44;
      }
      uVar13 = iVar19 >> 10;
    }
    else {
      uVar30 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar30) {
        uVar30 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x81e) = (int2)uVar30;
      uVar30 = uVar8 * uVar13 + 0x200;
      if ((int4)(uVar8 * uVar13) < 0) goto code_r0x00011d24929c;
code_r0x00011d2487cc:
      uVar30 = uVar30 >> 10;
      if (0x3fff < uVar30) {
        uVar30 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x808) = (int2)uVar30;
      uVar30 = uVar11 * uVar13 + 0x200;
      if ((int4)(uVar11 * uVar13) < 0) goto code_r0x00011d2492c4;
code_r0x00011d2487ec:
      uVar30 = uVar30 >> 10;
      if (0x3fff < uVar30) {
        uVar30 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x814) = (int2)uVar30;
      if ((int4)(uVar12 * uVar13) < 0) goto code_r0x00011d2492e8;
code_r0x00011d248808:
      uVar13 = uVar12 * uVar13 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x820) = (int2)uVar13;
      uVar13 = uVar8 * uVar14 + 0x200;
      if ((int4)(uVar8 * uVar14) < 0) goto code_r0x00011d249314;
code_r0x00011d24882c:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x80a) = (int2)uVar13;
      uVar13 = uVar11 * uVar14 + 0x200;
      if ((int4)(uVar11 * uVar14) < 0) goto code_r0x00011d24933c;
code_r0x00011d24884c:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x816) = (int2)uVar13;
      if ((int4)(uVar12 * uVar14) < 0) goto code_r0x00011d249360;
code_r0x00011d248868:
      uVar13 = uVar12 * uVar14 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x822) = (int2)uVar13;
      uVar13 = uVar8 * uVar34 + 0x200;
      if ((int4)(uVar8 * uVar34) < 0) goto code_r0x00011d24938c;
code_r0x00011d24888c:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x80c) = (int2)uVar13;
      uVar13 = uVar34 * uVar9 + 0x200;
      if ((int4)(uVar34 * uVar9) < 0) goto code_r0x00011d2493b4;
code_r0x00011d2488ac:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x818) = (int2)uVar13;
      if ((int4)(uVar34 * uVar10) < 0) goto code_r0x00011d2493d8;
code_r0x00011d2488c8:
      uVar13 = uVar34 * uVar10 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x824) = (int2)uVar13;
      uVar13 = uVar8 * uVar33 + 0x200;
      if ((int4)(uVar8 * uVar33) < 0) goto code_r0x00011d249404;
code_r0x00011d2488ec:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x80e) = (int2)uVar13;
      uVar13 = uVar9 * uVar33 + 0x200;
      if ((int4)(uVar9 * uVar33) < 0) goto code_r0x00011d24942c;
code_r0x00011d24890c:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x81a) = (int2)uVar13;
      if ((int4)(uVar10 * uVar33) < 0) goto code_r0x00011d249450;
code_r0x00011d248928:
      uVar13 = uVar10 * uVar33 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x826) = (int2)uVar13;
      uVar13 = uVar8 * uVar32 + 0x200;
      if ((int4)(uVar8 * uVar32) < 0) goto code_r0x00011d24947c;
code_r0x00011d24894c:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x810) = (int2)uVar13;
      uVar13 = uVar9 * uVar32 + 0x200;
      if ((int4)(uVar9 * uVar32) < 0) goto code_r0x00011d2494a4;
code_r0x00011d24896c:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x81c) = (int2)uVar13;
      if ((int4)(uVar10 * uVar32) < 0) goto code_r0x00011d2494c8;
code_r0x00011d248988:
      uVar13 = uVar10 * uVar32 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x828) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[0];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d2494f8;
code_r0x00011d2489b0:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x854) = (int2)uVar13;
      iVar19 = uVar11 * auStack_4a[0];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d249520;
code_r0x00011d2489d0:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x866) = (int2)uVar13;
      iVar19 = uVar12 * auStack_4a[0];
      if (iVar19 < 0) goto code_r0x00011d249544;
code_r0x00011d2489ec:
      uVar13 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x876) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[1];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d249574;
code_r0x00011d248a14:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x856) = (int2)uVar13;
      iVar19 = uVar11 * auStack_4a[1];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d24959c;
code_r0x00011d248a34:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x868) = (int2)uVar13;
      iVar19 = uVar12 * auStack_4a[1];
      if (iVar19 < 0) goto code_r0x00011d2495c0;
code_r0x00011d248a50:
      uVar13 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x878) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[2];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d2495f0;
code_r0x00011d248a78:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x858) = (int2)uVar13;
      iVar19 = uVar11 * auStack_4a[2];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d249618;
code_r0x00011d248a98:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x86a) = (int2)uVar13;
      iVar19 = uVar12 * auStack_4a[2];
      if (iVar19 < 0) goto code_r0x00011d24963c;
code_r0x00011d248ab4:
      uVar13 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x87a) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[3];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d24966c;
code_r0x00011d248adc:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x860) = (int2)uVar13;
      iVar19 = uVar9 * auStack_4a[3];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d249694;
code_r0x00011d248afc:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x870) = (int2)uVar13;
      iVar19 = uVar10 * auStack_4a[3];
      if (iVar19 < 0) goto code_r0x00011d2496b8;
code_r0x00011d248b18:
      uVar13 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x880) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[4];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d2496e8;
code_r0x00011d248b40:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x862) = (int2)uVar13;
      iVar19 = uVar9 * auStack_4a[4];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d249710;
code_r0x00011d248b60:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x872) = (int2)uVar13;
      iVar19 = uVar10 * auStack_4a[4];
      if (iVar19 < 0) goto code_r0x00011d249734;
code_r0x00011d248b7c:
      uVar13 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x882) = (int2)uVar13;
      iVar19 = uVar8 * auStack_4a[5];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d249764;
code_r0x00011d248ba4:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x864) = (int2)uVar13;
      iVar19 = uVar9 * auStack_4a[5];
      uVar13 = iVar19 + 0x200;
      if (iVar19 < 0) goto code_r0x00011d24978c;
code_r0x00011d248bc4:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x874) = (int2)uVar13;
      iVar19 = uVar10 * auStack_4a[5];
      if (iVar19 < 0) goto code_r0x00011d2497b0;
code_r0x00011d248be0:
      uVar13 = iVar19 + 0x200U >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x884) = (int2)uVar13;
      uVar13 = uVar8 * uVar27 + 0x200;
      if ((int4)(uVar8 * uVar27) < 0) goto code_r0x00011d2497dc;
code_r0x00011d248c04:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x886) = (int2)uVar13;
      uVar13 = uVar11 * uVar27 + 0x200;
      if ((int4)(uVar11 * uVar27) < 0) goto code_r0x00011d249804;
code_r0x00011d248c24:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x88c) = (int2)uVar13;
      if ((int4)(uVar12 * uVar28) < 0) goto code_r0x00011d249828;
code_r0x00011d248c40:
      uVar13 = uVar12 * uVar28 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x892) = (int2)uVar13;
      uVar13 = uVar8 * uVar25 + 0x200;
      if ((int4)(uVar8 * uVar25) < 0) goto code_r0x00011d249854;
code_r0x00011d248c64:
      uVar13 = uVar13 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x888) = (int2)uVar13;
      if ((int4)(uVar11 * uVar25) < 0) goto code_r0x00011d249878;
code_r0x00011d248c80:
      uVar13 = uVar11 * uVar25 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x88e) = (int2)uVar13;
      if ((int4)(uVar12 * uVar36) < 0) goto code_r0x00011d2498a0;
code_r0x00011d248ca0:
      uVar13 = uVar12 * uVar36 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x894) = (int2)uVar13;
      if ((int4)(uVar8 * uVar31) < 0) goto code_r0x00011d2498c8;
code_r0x00011d248cc0:
      uVar13 = uVar8 * uVar31 + 0x200 >> 10;
      if (0x3fff < uVar13) {
        uVar13 = 0x3fff;
      }
      *(int2 *)(param_2 + 0x88a) = (int2)uVar13;
      if ((int4)(uVar9 * uVar31) < 0) goto code_r0x00011d2498f0;
code_r0x00011d248ce0:
      uVar13 = uVar9 * uVar31 + 0x200 >> 10;
    }
    if (0x3fff < uVar13) {
      uVar13 = 0x3fff;
    }
    *(int2 *)(param_2 + 0x890) = (int2)uVar13;
    iVar19 = uVar10 * uVar31;
    if (iVar19 < 0) {
      iVar44 = iVar19 + 0x200;
      if (-1 < iVar19 + -0x1ff) {
        iVar44 = iVar19 + -0x1ff;
      }
      uVar13 = iVar44 >> 10;
    }
    else {
      uVar13 = iVar19 + 0x200U >> 10;
    }
    if (0x3fff < uVar13) {
      uVar13 = 0x3fff;
    }
    *(int2 *)(param_2 + 0x896) = (int2)uVar13;
    *(xunknown4 *)(param_2 + 0x77c) = 0;
    uVar13 = *(uint4 *)(param_1 + 0xab4);
    *(xunknown1 *)(param_2 + 0x798) = 0;
    *(uint4 *)(param_2 + 0x780) = uVar13 >> 0xd & 1;
    *(xunknown4 *)(param_2 + 0x788) = 0;
    *(xunknown4 *)(param_2 + 0x790) = 0x92d68ca2;
    *(xunknown4 *)(param_2 + 0x7ac) = 0;
    *(xunknown4 *)(param_2 + 0x7b0) = 0;
    *(xunknown4 *)(param_2 + 0x7b4) = 0;
    *(xunknown4 *)(param_2 + 0x7b8) = 0;
    *(xunknown4 *)(param_2 + 0x7bc) = 0;
    *(xunknown4 *)(param_2 + 0x7c0) = 0;
    *(xunknown4 *)(param_2 + 0x784) = 3;
    *(xunknown4 *)(param_2 + 0x794) = 0x8ca292d6;
    *(xunknown4 *)(param_2 + 0x78c) = 1;
    *(xunknown4 *)(param_2 + 0x7a4) = 1;
    *(xunknown4 *)(param_2 + 0x7a8) = 1;
    *(xunknown4 *)(param_2 + 0x7c4) = 0;
    *(xunknown4 *)(param_2 + 0x7c8) = 0;
    *(xunknown4 *)(param_2 + 0x7cc) = 0;
    *(xunknown4 *)(param_2 + 2000) = 0;
    *(xunknown4 *)(param_2 + 0x7d4) = 0;
    *(xunknown4 *)(param_2 + 0x7d8) = 0;
    *(xunknown2 *)(param_2 + 0x82a) = 0;
    *(xunknown2 *)(param_2 + 0x82c) = 0;
    *(xunknown2 *)(param_2 + 0x82e) = 0;
    *(xunknown2 *)(param_2 + 0x830) = 0;
    *(xunknown2 *)(param_2 + 0x832) = 0;
    *(xunknown2 *)(param_2 + 0x834) = 0;
    *(xunknown2 *)(param_2 + 0x836) = 0;
    *(xunknown2 *)(param_2 + 0x838) = 0;
    *(xunknown2 *)(param_2 + 0x83a) = 0;
    *(xunknown2 *)(param_2 + 0x83c) = 0;
    *(xunknown2 *)(param_2 + 0x83e) = 0;
    *(xunknown2 *)(param_2 + 0x840) = 0;
    *(xunknown2 *)(param_2 + 0x842) = 0;
    *(xunknown2 *)(param_2 + 0x844) = 0;
    *(xunknown2 *)(param_2 + 0x846) = 0;
    *(xunknown2 *)(param_2 + 0x848) = 0;
    *(xunknown2 *)(param_2 + 0x84a) = 0;
    *(xunknown2 *)(param_2 + 0x84c) = 0;
    if (*(int4 *)(param_2 + 0x778) == 1) {
      param_3[4] = 1;
      *(xunknown4 *)(param_3 + 8) = 2;
    }
    else {
      param_3[4] = 0;
      *(xunknown4 *)(param_3 + 8) = 0;
    }
  }
  F_808B80(0,param_2 + 0x318);
  *(xunknown8 *)(param_2 + 0x340) = 0;
  if ((*(uint4 *)(param_1 + 0xab4) >> 10 & 1) == 0) {
    param_3[0x28] = 0;
  }
  else {
    *(xunknown8 *)(param_2 + 0x900) = xRam000000011d24a668;
    *(xunknown2 *)(param_2 + 0x90e) = 0;
    *(xunknown4 *)(param_2 + 0x908) = 1;
    *(xunknown2 *)(param_2 + 0x90c) = 0x100;
    *(xunknown8 *)(param_2 + 0x910) = 0xffffffffffffffff;
    *(uint4 *)(param_2 + 0x91c) = (uint4)(uint1)param_1[0xa8b];
    *(xunknown8 *)(param_2 + 0x920) = 0x40808f0432ade3da;
    *(xunknown8 *)(param_2 + 0x928) = 0x88b6a5d5446519fc;
    *(xunknown4 *)(param_2 + 0x930) = 0xffff;
    *(xunknown4 *)(param_2 + 0x934) = 0;
    if (param_1[0xa8c] == '\0') {
      *(xunknown8 *)(param_2 + 0x938) = 0;
    }
    else {
      *(xunknown8 *)(param_2 + 0x938) = 0x100010001000100;
    }
    *(xunknown4 *)(param_2 + 0x940) = 0;
    *(xunknown8 *)(param_2 + 0x944) = 0x10001000100010;
    *(xunknown8 *)(param_2 + 0x1c8) = 0;
    *(xunknown4 *)(param_2 + 0x1d0) = 0x40004;
    *(xunknown8 *)(param_2 + 0x1e0) = xRam000000011d24a670;
    *(xunknown4 *)(param_2 + 0x12ec) = 0x3fff0000;
    if (param_1[0xa8b] == '\0') {
      *(xunknown4 *)(param_2 + 0x12e8) = 1;
      *(xunknown4 *)(param_2 + 0x918) = 0;
      *(xunknown2 *)(param_2 + 0x200) = 0x400;
      *(xunknown8 *)(param_2 + 0x12f4) = 0;
    }
    else {
      *(xunknown4 *)(param_2 + 0x12e8) = 1;
      *(xunknown4 *)(param_2 + 0x918) = 0;
      *(xunknown8 *)(param_2 + 0x12f4) = 0x100010001000100;
    }
    param_3[0x28] = 1;
  }
  *(char *)(param_2 + 0x1b00) = param_1[0xa8b];
  *(char *)(param_2 + 0x1b72) = param_1[0xa8c];
  iVar24 = iRam000000011d24a688;
  iVar23 = iRam000000011d24a678;
  if (param_1[0x29] == '\0' && *param_1 != '\0') {
    func_0x00011ca370a4(param_2 + 0x1b06,iRam000000011d24a688,0x30);
    func_0x00011ca370a4(param_2 + 0x1b36,iVar24 + 0x30,0x32);
    func_0x00011ca370a4(param_2 + 0x1b74,xRam000000011d24a690,0x11d0);
  }
  else {
    func_0x00011ca370a4(param_2 + 0x1b06,iRam000000011d24a678,0x30);
    func_0x00011ca370a4(param_2 + 0x1b36,iVar23 + 0x30,0x32);
    func_0x00011ca370a4(param_2 + 0x1b74,xRam000000011d24a680,0x11d0);
  }
  xVar6 = func_0x00011d1c4320();
  *(xunknown1 *)(param_2 + 0x1b68) = xVar6;
  iVar23 = iRam000000011d24a698;
  *(uint1 *)(param_2 + 0x1b69) = *(uint1 *)(*(int8 *)(iRam000000011d24a698 + 0xb68) + 1) >> 2 & 1;
  *(int2 *)(param_2 + 0x1b6a) = (int2)*(xunknown4 *)(iVar23 + 0xc60);
  *(int2 *)(param_2 + 0x1b6c) = (int2)*(xunknown4 *)(iVar23 + 0xc5c);
  func_0x00011cebd780(param_2 + 0x1b6e,param_2 + 0x1b70);
  func_0x00011d23eb30(param_2 + 0x218);
  param_3[0xd] = 0;
  if ((*(char *)(iVar23 + 0x2f47) == '\0') || ((*(uint1 *)(iVar23 + 0x2f4c) >> 4 & 1) == 0)) {
    if (*(int4 *)(param_1 + 0xa74) == 0) {
      uVar13 = *(uint4 *)(param_1 + 0xad4);
      if (uVar13 == 0xb) {
        xVar7 = 0x100;
        *(xunknown4 *)(param_2 + 0x24c) = 0;
        *(xunknown4 *)(param_2 + 0x26c) = 0xb;
        iVar19 = 0xb;
      }
      else if (uVar13 < 0xc) {
        if (uVar13 == 9) {
          iVar19 = 0xb;
          *(xunknown4 *)(param_2 + 0x24c) = 2;
          *(xunknown4 *)(param_2 + 0x26c) = 0xb;
          xVar7 = 0x40;
        }
        else {
          if (uVar13 != 10) {
code_r0x00011d2477a8:
            func_0x00011d3c1460(0,uVar13,xRam000000011d24a470,0xefa);
            goto code_r0x00011d2477c0;
          }
          iVar19 = 0xb;
          *(xunknown4 *)(param_2 + 0x24c) = 1;
          *(xunknown4 *)(param_2 + 0x26c) = 0xb;
          xVar7 = 0x80;
        }
      }
      else if (uVar13 == 0xe) {
        iVar19 = 8;
        xVar7 = 0x100;
        *(xunknown4 *)(param_2 + 0x24c) = 0;
        *(xunknown4 *)(param_2 + 0x26c) = 8;
      }
      else if (uVar13 == 0x10) {
code_r0x00011d2477c0:
        iVar19 = 0;
        xVar7 = 0x100;
        *(xunknown4 *)(param_2 + 0x24c) = 0;
        *(xunknown4 *)(param_2 + 0x26c) = 0;
      }
      else {
        if (uVar13 != 0xc) goto code_r0x00011d2477a8;
        iVar19 = 10;
        xVar7 = 0x100;
        *(xunknown4 *)(param_2 + 0x24c) = 0;
        *(xunknown4 *)(param_2 + 0x26c) = 10;
      }
      *(xunknown2 *)(param_2 + 0x244) = xVar7;
      *(xunknown2 *)(param_2 + 0x246) = xVar7;
      *(xunknown2 *)(param_2 + 0x248) = xVar7;
      *(xunknown2 *)(param_2 + 0x24a) = xVar7;
      *(xunknown4 *)(param_2 + 0x250) = 0;
      *(xunknown4 *)(param_2 + 0x254) = 0;
      *(xunknown4 *)(param_2 + 600) = 0x32ade3da;
      *(xunknown4 *)(param_2 + 0x25c) = 0x40808f04;
      *(xunknown4 *)(param_2 + 0x260) = 0x446519fc;
      *(xunknown4 *)(param_2 + 0x264) = 0x88b6a5d5;
      *(xunknown4 *)(param_2 + 0x268) = 0xffff;
      param_3[0xe] = iVar19 != 0;
    }
    else {
      func_0x00011d23eb30(param_2 + 0x244);
      param_3[0xe] = 0;
    }
  }
  else {
    func_0x00011cb2b6e0(param_2 + 0x244,param_2 + 0x246,param_2 + 0x24a);
    xVar15 = xRam000000011d24a6a0;
    *(xunknown4 *)(param_2 + 0x24c) = 0;
    uVar40 = *(uint2 *)(param_2 + 0x244);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    *(int2 *)(param_2 + 0x244) = (int2)((int4)(uVar13 + 2) >> 2);
    uVar40 = *(uint2 *)(param_2 + 0x246);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    xVar7 = (xunknown2)(uVar13 + 2 >> 2);
    *(xunknown2 *)(param_2 + 0x246) = xVar7;
    *(xunknown2 *)(param_2 + 0x248) = xVar7;
    uVar40 = *(uint2 *)(param_2 + 0x24a);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    *(int2 *)(param_2 + 0x24a) = (int2)((int4)(uVar13 + 2) >> 2);
    *(xunknown4 *)(param_2 + 0x26c) = 0;
    *(xunknown4 *)(param_2 + 0x250) = 0;
    *(xunknown4 *)(param_2 + 0x254) = 0;
    *(xunknown4 *)(param_2 + 600) = 0x32ade3da;
    *(xunknown4 *)(param_2 + 0x268) = 0;
    *(xunknown4 *)(param_2 + 0x25c) = 0x40808f04;
    *(xunknown4 *)(param_2 + 0x260) = 0x446519fc;
    *(xunknown4 *)(param_2 + 0x264) = 0x88b6a5d5;
    param_3[0xe] = 1;
  }
  *(xunknown2 *)(param_2 + 0x270) = 0x80;
  *(xunknown1 *)(param_2 + 0x272) = 0;
  *(xunknown2 *)(param_2 + 0x27c) = 0xffff;
  *(xunknown2 *)(param_2 + 0x284) = 0;
  *(xunknown4 *)(param_2 + 0x274) = 0x1000100;
  *(xunknown4 *)(param_2 + 0x278) = 0;
  *(xunknown4 *)(param_2 + 0x280) = 0xfffff000;
  cVar42 = *param_1;
  *(xunknown1 *)(param_2 + 0x28c) = 1;
  *(xunknown2 *)(param_2 + 0x290) = 0x80;
  *(xunknown1 *)(param_2 + 0x292) = 0;
  *(xunknown2 *)(param_2 + 0x29c) = 0xffff;
  *(xunknown2 *)(param_2 + 0x2a4) = 0;
  *(uint4 *)(param_2 + 0x288) = (uint4)(cVar42 != '\0');
  *(xunknown4 *)(param_2 + 0x294) = 0x1000100;
  *(xunknown4 *)(param_2 + 0x298) = 0;
  *(xunknown4 *)(param_2 + 0x2a0) = 0xfffff000;
  *(xunknown2 *)(param_2 + 0x28e) = 0x20;
  cVar42 = *param_1;
  *(xunknown1 *)(param_2 + 0x2ac) = 1;
  *(xunknown2 *)(param_2 + 0x2ae) = 0x20;
  *(uint4 *)(param_2 + 0x2a8) = (uint4)(cVar42 != '\0');
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xe & 1) == 0) {
    param_3[0xf] = 0;
  }
  else {
    func_0x00011d3c1440(*(int2 *)(param_1 + 0x222) != 0,xRam000000011d24a470,0xfd6);
    xVar15 = xRam000000011d24a6a0;
    *(xunknown4 *)(param_2 + 0x2b8) = 0;
    uVar40 = *(uint2 *)(param_1 + 0x222);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    *(int2 *)(param_2 + 0x2b0) = (int2)((int4)(uVar13 + 2) >> 2);
    uVar40 = *(uint2 *)(param_1 + 0x220);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    *(int2 *)(param_2 + 0x2b2) = (int2)((int4)(uVar13 + 2) >> 2);
    uVar40 = *(uint2 *)(param_1 + 0x21e);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    *(int2 *)(param_2 + 0x2b4) = (int2)((int4)(uVar13 + 2) >> 2);
    uVar40 = *(uint2 *)(param_1 + 0x21c);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0x9f);
    func_0x00011d3c1460(1,unaff_x30,xVar15,0xa0);
    func_0x00011d3c1460(0x8001 < (uint2)(uVar40 + 0x8003),unaff_x30,xVar15,0xa1);
    uVar13 = (uint4)uVar40;
    if (0x7ffc < uVar40) {
      uVar13 = 0x7ffc;
    }
    *(int2 *)(param_2 + 0x2b6) = (int2)((int4)(uVar13 + 2) >> 2);
    *(xunknown4 *)(param_2 + 700) = 0;
    *(xunknown4 *)(param_2 + 0x2c0) = 0;
    if ((*(int4 *)(param_1 + 0xa74) - 1U < 5) && (param_1[9] != '\0')) {
      uVar13 = 0;
      if (*(uint2 *)(iRam000000011d24a468 + 0x13ec6) <= *(uint2 *)(param_1 + 0x218)) {
        uVar13 = (uint4)*(uint2 *)(iRam000000011d24a468 + 0x13ec0);
      }
    }
    else {
      uVar13 = 0;
    }
    *(uint4 *)(param_2 + 0x2d8) = uVar13;
    *(xunknown4 *)(param_2 + 0x2c4) = 0x32ade3da;
    *(xunknown4 *)(param_2 + 0x2c8) = 0x40808f04;
    *(xunknown4 *)(param_2 + 0x2cc) = 0x446519fc;
    *(xunknown4 *)(param_2 + 0x2d0) = 0x88b6a5d5;
    *(uint4 *)(param_2 + 0x2d4) =
         CONCAT22(*(xunknown2 *)(iRam000000011d24a468 + 0x13ec2),*(xunknown2 *)(iRam000000011d24a468 + 0x13ec4));
    param_3[0xf] = 1;
  }
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) == 0) {
    param_3[1] = 0;
    param_3[2] = 0;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) != 0) goto code_r0x00011d247c10;
code_r0x00011d2479bc:
    param_3[0x16] = 0;
    uVar13 = *(uint4 *)(param_1 + 0xab4);
  }
  else {
    *(xunknown4 *)(param_2 + 0x2fe4) = 0x200;
    *(xunknown4 *)(param_2 + 0x2fe8) = 0xfffffe00;
    param_3[1] = 1;
    param_3[2] = 1;
    if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) == 0) goto code_r0x00011d2479bc;
code_r0x00011d247c10:
    if (((*(uint4 *)(param_1 + 0xa74) < 6 || *(uint4 *)(param_1 + 0xa74) == 8) && (param_1[0xa85] == '\0')) &&
       ((*(int2 *)(param_1 + 0x1f8) <= *(int2 *)(iRam000000011d24a468 + 0x17982) ||
        (*(int2 *)(iRam000000011d24a468 + 0x17984) <= *(int2 *)(param_1 + 0x1fa))))) {
      xVar15 = xRam000000011d24a440;
      xVar21 = xRam000000011d24a438;
    }
    else {
      xVar15 = xRam000000011d24a430;
      xVar21 = xRam000000011d24a428;
    }
    func_0x00011d242410(xVar15,xVar21,param_2 + 0x2fec);
    param_3[0x16] = 1;
    uVar13 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar13 >> 0xf & 1) == 0) {
    param_3[0x18] = 0;
    goto code_r0x00011d2479cc;
  }
  if (*(int4 *)(param_1 + 0xa90) == -1) {
    cVar38 = '\0';
    cVar42 = '\0';
    uVar40 = *(uint2 *)(iRam000000011d24a468 + 0xb5de);
    uVar13 = *(uint4 *)(param_1 + 0xa74);
    if ((uVar13 & 0xfffffff7) != 0) goto code_r0x00011d248310;
code_r0x00011d247c7c:
    uVar18 = uVar40 >> 2;
    if (param_1[0x29] == '\0') {
      uVar18 = uVar40;
    }
    uVar13 = uVar18 & 1;
  }
  else {
    iVar23 = func_0x00011d26c890();
    cVar42 = *(char *)(iVar23 + 0x24);
    cVar38 = *(char *)(iVar23 + 0x25);
    uVar40 = *(uint2 *)(iRam000000011d24a468 + 0xb5de);
    uVar13 = *(uint4 *)(param_1 + 0xa74);
    if ((uVar13 & 0xfffffff7) == 0) goto code_r0x00011d247c7c;
code_r0x00011d248310:
    if (((((uVar40 >> 1 & 1) != 0) && (4 < uVar13 - 1)) || ((uint2)((uint2)(uVar13 == 4) & uVar40 >> 2) != 0)) ||
       ((uVar13 = 0, (uVar40 >> 3 & 1) != 0 && (uVar13 = (uint4)(uint1)param_1[0xa85], param_1[0xa85] != 0)))) {
      uVar13 = (uint4)(1 < *(int4 *)(param_1 + 0xa78) - 1U);
    }
  }
  iVar23 = 0x11d24a000;
  uVar40 = *(uint2 *)(param_1 + 0x1d0);
  uVar18 = *(uint2 *)(param_1 + 0x1d2);
  if (cVar42 != '\0') {
    uVar40 = uVar40 >> 1;
    uVar18 = uVar18 >> 1;
  }
  uVar43 = uVar40 >> 1;
  if (cVar38 == '\0') {
    uVar43 = uVar40;
  }
  func_0x00011d23f130(uVar43,uVar18,param_2 + 0x2dc);
  xVar15 = xRam000000011d24a6a8;
  if ((uVar13 == 0) || (param_1[0x24d] == '\0')) {
    func_0x00011ca3625c(param_2 + 0x3200,0,0x908);
    iVar23 = iRam000000011d24a6b0;
    if (*(int4 *)(param_1 + 4) == 2) {
      *(xunknown1 *)(iRam000000011d24a6b0 + 0xbc2) = 0;
      *(xunknown1 *)(iVar23 + 0xbc3) = 0;
    }
    if ((*(int4 *)(param_1 + 0xa74) == 0) &&
       (pxVar17 = (xunknown2 *)func_0x00011cee1fe0(xVar2), pxVar17 != (xunknown2 *)0x0)) {
      *pxVar17 = 0;
      pxVar17[1] = 0;
      pxVar17[2] = 0;
      pxVar17[3] = 0;
      pxVar17[4] = 0;
      pxVar17[5] = 0;
      pxVar17[6] = 0;
      pxVar17[7] = 0;
      pxVar17[8] = 0;
      pxVar17[9] = 0;
      pxVar17[10] = 0;
      pxVar17[0xb] = 0;
      *(xunknown1 *)(pxVar17 + 0xc) = 0;
    }
  }
  else {
    uVar40 = *(uint2 *)(*(int8 *)(iVar23 + 0x468) + 0xb5e0);
    uVar13 = ((uint4)uVar40 * 0x10000 + 0x32) / 100;
    if (uVar40 == 100) {
      uVar13 = 0x10000;
    }
    iVar19 = *(uint2 *)(param_1 + 0x266) * uVar13 + 0x80;
    iVar44 = *(uint2 *)(param_1 + 0x266) * uVar13 + 0x17f;
    if (-1 < iVar19) {
      iVar44 = iVar19;
    }
    iVar19 = ((iVar44 >> 8) * 1000 + 0xb9a) / 0x1734;
    uStack_90 = (uint4)(uint1)param_1[0x26a];
    uStack_8c = (uint4)(uint1)param_1[0x26b];
    uVar13 = *(uint4 *)(param_1 + 0xa7c) & 0x7f;
    uVar14 = *(uint4 *)(param_1 + 0xa7c) >> 8 & 0x7f;
    if (cVar42 != '\0') {
      uVar13 = uVar13 << 1;
      uVar14 = uVar14 << 1;
    }
    uVar31 = uVar13 << 1;
    if (cVar38 == '\0') {
      uVar31 = uVar13;
    }
    if (uVar31 != 1 || uVar14 != 1) {
      uStack_90 = uStack_90 * uVar31 & 0xffff;
      uStack_8c = uStack_8c * uVar14;
    }
    uStack_80 = (uint4)(uint1)param_1[0x268];
    uStack_7c = (uint4)(uint1)param_1[0x269];
    if (param_1[0x28] == '\0') {
      uStack_80 = uStack_80 + 1;
      uStack_7c = uStack_7c + 1;
    }
    else {
      iVar19 = iVar19 * 2;
    }
    func_0x00011d3c1440(1,xRam000000011d24a6a8,0x7a);
    uStack_38 = (1 << (uint8)(5 - uStack_80 & 0x1f)) + uStack_90 * 0x400 >> (uint8)(6 - uStack_80 & 0x1f);
    func_0x00011d3c1440(1,xVar15,0x7a);
    uStack_34 = (1 << (uint8)(5 - uStack_7c & 0x1f)) + uStack_8c * 0x400 >> (uint8)(6 - uStack_7c & 0x1f);
    piVar39 = &iStack_30;
    iVar44 = 0;
    puVar41 = (uint2 *)(param_1 + 0x24e);
    do {
      uVar40 = puVar41[4];
      iVar44 = iVar44 + (1 << (uint8)(*puVar41 & 0x1f)) * 0x10000;
      *(int4 *)piVar39 = iVar44;
      func_0x00011d3c1440(1,xVar15,0x88);
      uVar18 = puVar41[8];
      puVar41 = puVar41 + 1;
      *(int4 *)(piVar39 + 2) = (int4)((uint8)((int8)((int2)uVar40 * -0x100) * (int8)iVar19 + 0x8000) >> 0x10);
      func_0x00011d3c1440(1,xVar15,0x88);
      *(int4 *)(piVar39 + 4) = (int4)((uint8)((int8)((int2)uVar18 * -0x100) * (int8)iVar19 + 0x8000) >> 0x10);
      piVar39 = (int8 *)((int8)piVar39 + 4);
    } while (&xStack_20 != piVar39);
    if ((*(int4 *)(param_1 + 0xa74) == 0) &&
       (pxVar17 = (xunknown2 *)func_0x00011cee1fe0(xVar2), pxVar17 != (xunknown2 *)0x0)) {
      piVar29 = (int4 *)&xStack_20;
      iVar19 = 0;
      pxVar16 = pxVar17;
      puStack_78 = (uint2 *)(param_1 + 0x24e);
      do {
        xVar7 = 0x8001;
        iVar23 = (int8)*piVar29 * 1000 + 0x8000;
        iVar24 = iVar23 >> 0x10;
        if ((-0x7fff < iVar24) && (xVar7 = (xunknown2)((uint8)iVar23 >> 0x10), 0x7ffe < iVar24)) {
          xVar7 = 0x7fff;
        }
        pxVar16[4] = xVar7;
        xVar7 = 0x8001;
        iVar23 = (int8)piVar29[4] * 1000 + 0x8000;
        iVar24 = iVar23 >> 0x10;
        if ((-0x7fff < iVar24) && (xVar7 = (xunknown2)((uint8)iVar23 >> 0x10), 0x7ffe < iVar24)) {
          xVar7 = 0x7fff;
        }
        pxVar16[8] = xVar7;
        piVar29 = piVar29 + 1;
        puVar41 = puStack_78 + 1;
        iVar44 = 0;
        if ((uint1)param_1[0x26a] != 0) {
          iVar44 = (((1 << (uint8)(*puStack_78 & 0x1f)) << (uint8)(5 - (uint1)param_1[0x268] & 0x1f)) << 6) /
                   (int4)(uint4)(uint1)param_1[0x26a];
        }
        iVar1 = iVar44 * 2;
        if (param_1[0x28] == '\0') {
          iVar1 = iVar44;
        }
        iVar19 = iVar19 + iVar1;
        *pxVar16 = (int2)iVar19;
        pxVar16 = pxVar16 + 1;
        puStack_78 = puVar41;
      } while (puVar41 != (uint2 *)(param_1 + 0x256));
      *(xunknown1 *)(pxVar17 + 0xc) = 1;
    }
    iVar23 = iRam000000011d24a6b0;
    if (*(int4 *)(param_1 + 4) == 2) {
      *(xunknown1 *)(iRam000000011d24a6b0 + 0xbc0) = 1;
      *(xunknown1 *)(iVar23 + 0xbc1) = 0;
      uVar13 = uStack_80 | (uint4)(uint1)param_1[0x24d] << 0xc | uStack_7c << 4;
      *(char *)(iVar23 + 0xbc2) = (char)uVar13;
      *(char *)(iVar23 + 0xbc3) = (char)(uVar13 >> 8);
      *(xunknown1 *)(iVar23 + 0xbc4) = 0;
      *(xunknown1 *)(iVar23 + 0xbc5) = 0;
      *(char *)(iVar23 + 0xbc6) = (char)uStack_8c;
      *(uint1 *)(iVar23 + 0xbc7) = (uint1)(uStack_8c >> 8) | (uint1)uStack_90;
      *(xunknown1 *)(iVar23 + 0xbc8) = 0;
      *(xunknown1 *)(iVar23 + 0xbc9) = 0;
      uVar40 = *(uint2 *)(param_1 + 0x254);
      xVar7 = *(xunknown2 *)(param_1 + 0x252);
      uVar13 = (uint4)*(uint2 *)(param_1 + 0x24e) | (uint4)*(uint2 *)(param_1 + 0x250) << 4;
      *(char *)(iVar23 + 0xbca) = (char)uVar13;
      *(uint1 *)(iVar23 + 0xbcb) = (uint1)xVar7 | (uint1)(((uint4)uVar40 << 0xc) >> 8) | (uint1)(uVar13 >> 8);
      xVar15 = xRam000000011d24a6a8;
      func_0x00011d3c1440(1,xRam000000011d24a6a8,0x8f);
      func_0x00011d3c1440(1,xVar15,0x8f);
      *(char *)(iVar23 + 0xbcc) = (char)((int4)xStack_20 + 0x400U >> 0xb);
      *(char *)(iVar23 + 0xbcd) = (char)(xStack_20._4_4_ + 0x400 >> 0xb);
      func_0x00011d3c1440(1,xVar15,0x8f);
      func_0x00011d3c1440(1,xVar15,0x8f);
      *(char *)(iVar23 + 0xbce) = (char)(iStack_18 + 0x400U >> 0xb);
      *(char *)(iVar23 + 0xbcf) = (char)(iStack_14 + 0x400 >> 0xb);
      *(xunknown1 *)(iVar23 + 0xbd0) = 0;
      *(xunknown1 *)(iVar23 + 0xbd1) = 0;
      *(char *)(iVar23 + 0xbd2) = (char)*(xunknown2 *)(iVar23 + 0xbca);
      *(char *)(iVar23 + 0xbd3) = (char)((uint2)*(xunknown2 *)(iVar23 + 0xbca) >> 8);
      func_0x00011d3c1440(1,xVar15,0x8f);
      func_0x00011d3c1440(1,xVar15,0x8f);
      *(char *)(iVar23 + 0xbd4) = (char)(aiStack_10[0] + 0x400U >> 0xb);
      *(char *)(iVar23 + 0xbd5) = (char)(aiStack_10[1] + 0x400 >> 0xb);
      func_0x00011d3c1440(1,xVar15,0x8f);
      func_0x00011d3c1440(1,xVar15,0x8f);
      *(char *)(iVar23 + 0xbd6) = (char)(aiStack_10[2] + 0x400U >> 0xb);
      *(char *)(iVar23 + 0xbd7) = (char)(aiStack_10[3] + 0x400 >> 0xb);
    }
    func_0x00011d241aa0(*(xunknown4 *)(param_1 + 0xa7c),&uStack_38,param_2 + 0x2e0,param_2 + 0x2e2,param_2 + 0x3100,
                        cVar42,cVar38);
  }
  *(xunknown4 *)(param_2 + 0x3100) = 0x100;
  func_0x00011d5e6180(param_2 + 0x3200,0x908);
  xVar15 = func_0x00011d1fec00(param_2 + 0x3200);
  *(xunknown8 *)(param_2 + 0x310) = xVar15;
  param_3[0x18] = 1;
code_r0x00011d2479cc:
  if ((*(uint4 *)(param_1 + 0xab4) >> 0xf & 1) == 0) {
    param_3[0x1c] = 0;
    *(xunknown4 *)(param_3 + 0x20) = 0;
    uVar13 = *(uint4 *)(param_1 + 0xab4);
  }
  else {
    *(xunknown4 *)(param_2 + 0x3c00) = 1;
    pxVar17 = (xunknown2 *)(param_2 + 0x3c08);
    *(xunknown4 *)(param_2 + 0x3c04) = 0;
    do {
      *pxVar17 = 0;
      pxVar17[3] = 0x800;
      pxVar17[6] = 0xf800;
      pxVar17[9] = 0xe00;
      pxVar17[0xc] = 0xf200;
      pxVar17[0xf] = 0;
      pxVar17[0x12] = 0;
      pxVar17[0x15] = 0xffff;
      pxVar17[0x18] = 0;
      pxVar17[0x1b] = 0xffff;
      pxVar17[0x1e] = 0;
      pxVar17[0x21] = 0xffff;
      pxVar17[0x24] = 0;
      pxVar17[0x27] = 0xffff;
      pxVar17[0x2a] = 0;
      pxVar17 = pxVar17 + 1;
    } while ((xunknown2 *)(param_2 + 0x3c0e) != pxVar17);
    *(xunknown2 *)(param_2 + 0x3c62) = 0;
    *(xunknown2 *)(param_2 + 0x3c64) = 0;
    *(xunknown2 *)(param_2 + 0x3c66) = 0;
    *(xunknown2 *)(param_2 + 0x3c68) = 0;
    *(xunknown4 *)(param_2 + 0x3c6c) = 1;
    *(xunknown4 *)(param_2 + 0x3c70) = 1;
    *(xunknown4 *)(param_2 + 0x2f4) = 1;
    *(xunknown4 *)(param_2 + 0x2f8) = 1;
    *(xunknown4 *)(param_2 + 0x2fc) = 0x1000100;
    *(xunknown4 *)(param_2 + 0x300) = 0;
    *(xunknown4 *)(param_2 + 0x304) = 0;
    *(xunknown4 *)(param_2 + 0x308) = 0;
    param_3[0x1c] = 1;
    *(xunknown4 *)(param_3 + 0x20) = 1;
    uVar13 = *(uint4 *)(param_1 + 0xab4);
  }
  if ((uVar13 >> 0xf & 1) == 0) {
    param_3[0x17] = 0;
  }
  else {
    if (((*(uint4 *)(param_1 + 0xa74) == 8 || *(uint4 *)(param_1 + 0xa74) < 6) && (param_1[0xa85] == '\0')) &&
       ((*(int2 *)(param_1 + 0x1f8) <= *(int2 *)(iRam000000011d24a468 + 0x17982) ||
        (*(int2 *)(iRam000000011d24a468 + 0x17984) <= *(int2 *)(param_1 + 0x1fa))))) {
      xVar15 = xRam000000011d24a460;
      xVar21 = xRam000000011d24a458;
    }
    else {
      xVar15 = xRam000000011d24a450;
      xVar21 = xRam000000011d24a448;
    }
    func_0x00011d242410(xVar15,xVar21,param_2 + 0x304a);
    param_3[0x17] = 1;
  }
  param_3[0xc] = 0;
  *(xunknown4 *)(param_2 + 0x2e00) = 0xf0100;
  *(xunknown4 *)(param_2 + 0x2e04) = 0x32ade3da;
  *(xunknown4 *)(param_2 + 0x2e08) = 0x40808f04;
  *(xunknown4 *)(param_2 + 0x2e0c) = 0x446519fc;
  *(xunknown4 *)(param_2 + 0x2e10) = 0x88b6a5d5;
  if (param_1[0x1f] == '\x01') {
    pxVar17 = (xunknown2 *)(*(int8 *)(iRam000000011d24a6b8 + 0x1978) + 0xc);
    pxVar16 = (xunknown2 *)(param_2 + 0x2e14);
    pxVar20 = (xunknown4 *)(param_2 + 0x2ed8);
    do {
      *pxVar16 = *pxVar17;
      pxVar16[0x31] = pxVar17[0x31];
      *pxVar20 = 0;
      pxVar17 = pxVar17 + 1;
      pxVar16 = pxVar16 + 1;
      pxVar20 = pxVar20 + 1;
    } while ((xunknown2 *)(param_2 + 0x2e76) != pxVar16);
    param_3[0x14] = 1;
  }
  else {
    pxVar17 = (xunknown2 *)(param_2 + 0x2e14);
    pxVar20 = (xunknown4 *)(param_2 + 0x2ed8);
    do {
      *pxVar17 = 0;
      pxVar17[0x31] = 0;
      *pxVar20 = 0;
      pxVar17 = pxVar17 + 1;
      pxVar20 = pxVar20 + 1;
    } while ((xunknown2 *)(param_2 + 0x2e74) != pxVar17);
    *(xunknown2 *)(param_2 + 0x2e74) = 0xffff;
    *(xunknown2 *)(param_2 + 0x2ed6) = 0xffff;
    *(xunknown4 *)(param_2 + 0x2f98) = 0x8000;
    param_3[0x14] = 0;
  }
  *(xunknown4 *)(param_2 + 0x2f9c) = 0x10000;
  *(xunknown4 *)(param_2 + 0x2fa0) = 0;
  *(xunknown4 *)(param_2 + 0x2fa4) = 0;
  *(xunknown4 *)(param_2 + 0x2fa8) = 0;
  *(xunknown4 *)(param_2 + 0x2fac) = 0;
  *(xunknown4 *)(param_2 + 0x2fb0) = 0x10000;
  *(xunknown4 *)(param_2 + 0x2fb4) = 0;
  *(xunknown4 *)(param_2 + 0x2fb8) = 0;
  *(xunknown4 *)(param_2 + 0x2fbc) = 0;
  *(xunknown4 *)(param_2 + 0x2fc0) = 0;
  *(xunknown4 *)(param_2 + 0x2fc4) = 0x10000;
  *(xunknown4 *)(param_2 + 0x2fc8) = 0;
  *(xunknown4 *)(param_2 + 0x2fcc) = 0;
  *(xunknown4 *)(param_2 + 0x2fd0) = 0;
  *(xunknown4 *)(param_2 + 0x2fd4) = 0;
  *(xunknown4 *)(param_2 + 0x2fd8) = 0x10000;
  *(xunknown4 *)(param_2 + 0x2fe0) = 0;
  *(xunknown4 *)(param_2 + 0x2fdc) = 0xffff;
  param_3[0x15] = 0;
  return;
}
