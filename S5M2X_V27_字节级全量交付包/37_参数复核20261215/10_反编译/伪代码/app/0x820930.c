
void F_820930(char *param_1,xunknown2 *param_2,int8 param_3)

{
  int2 iVar1;
  xunknown2 xVar2;
  uint2 uVar3;
  uint2 uVar4;
  xunknown2 xVar5;
  xunknown2 xVar6;
  xunknown2 xVar7;
  uint8 uVar8;
  uint8 uVar9;
  uint8 uVar10;
  uint8 uVar11;
  uint8 uVar12;
  uint8 uVar13;
  xunknown1 xVar14;
  xunknown2 xVar15;
  uint2 uVar16;
  uint4 uVar17;
  uint1 *puVar18;
  uint8 uVar19;
  uint8 uVar20;
  uint8 uVar21;
  uint8 uVar22;
  xunknown2 *pxVar23;
  uint2 *puVar24;
  int8 iVar25;
  uint8 uVar26;
  uint4 uVar27;
  int8 iVar28;
  uint8 uVar29;
  uint4 uVar30;
  int4 iVar31;
  xunknown8 xVar32;
  uint8 uVar33;
  uint8 uVar34;
  uint4 uVar35;
  uint2 uVar36;
  xunknown4 xVar37;
  xunknown2 xVar38;
  int4 iVar39;
  xunknown8 xVar40;
  xunknown2 *pxVar41;
  uint2 *puVar42;
  int2 *piVar43;
  uint2 *puVar44;
  xunknown2 xVar45;
  xunknown2 *pxVar46;
  uint2 *puVar47;
  uint4 *puStack_a0;
  int2 *piStack_98;
  xunknown2 *pxStack_90;
  int2 *piStack_88;
  uint4 uStack_80;
  xunknown2 xStack_78;
  uint4 uStack_70;
  uint4 uStack_58;
  uint4 uStack_50;
  uint1 uStack_22;
  xunknown1 xStack_21;
  uint4 uStack_20;
  uint4 uStack_1c;
  uint2 *puStack_18;
  uint2 *puStack_10;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[6] = 0;
  param_2[3] = 0;
  param_2[7] = 0;
  param_2[4] = 0;
  param_2[8] = 0;
  param_2[5] = 0;
  param_2[9] = 0;
  param_2[10] = 0;
  param_2[0xb] = 0;
  param_2[0xc] = 0;
  *(xunknown1 *)(param_2 + 0xd) = 0;
  F_81FE60(param_1,param_2 + 0xe);
  iVar28 = (int8)*(int2 *)(param_1 + 0x1fa);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (param_1[0x28] == '\0') {
      iVar39 = (int4)*(int2 *)(iRam000000011d259cf8 + 0x14938);
      goto code_r0x00011d256b9c;
    }
    iVar39 = (int4)*(int2 *)(iRam000000011d259cf8 + 0x14998);
    iVar1 = *(int2 *)(iRam000000011d259cf8 + 0x137d4);
    if (iVar1 == 1) goto code_r0x00011d2569d8;
code_r0x00011d256bb0:
    if ((iVar1 != 2) && (param_1[0x17] != '\0')) {
      iVar39 = (int4)*(int2 *)(param_1 + 0x1f6);
    }
  }
  else {
    if (*(uint4 *)(param_1 + 0xa74) - 1 < 5) {
      iVar39 = (int4)*(int2 *)(iRam000000011d259cf8 + 0x137fe);
    }
    else {
      iVar39 = (int4)*(int2 *)(iRam000000011d259cf8 + 0x137e4);
    }
code_r0x00011d256b9c:
    iVar1 = *(int2 *)(iRam000000011d259cf8 + 0x137d4);
    if (iVar1 != 1) goto code_r0x00011d256bb0;
code_r0x00011d2569d8:
    iVar39 = (int4)*(int2 *)(param_1 + 0x1f6);
  }
  xVar14 = 1;
  if (param_1[0xa71] != '\0') {
    xVar14 = *(xunknown1 *)(iRam000000011d259cf8 + 0x14944);
  }
  *(xunknown1 *)(param_2 + 0x23c) = xVar14;
  *(xunknown1 *)(param_2 + 0x23d) = 1;
  *(xunknown1 *)((int8)param_2 + 0x479) = 0;
  iVar25 = iRam000000011d259cf8;
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (param_1[0x28] == '\0') {
      *(char *)((int8)param_2 + 0x47b) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x1492a);
      param_2[0x23e] = *(xunknown2 *)(iVar25 + 0x1492c);
      param_2[0x23f] = *(xunknown2 *)(iVar25 + 0x1492e);
      param_2[0x240] = *(xunknown2 *)(iVar25 + 0x14930);
      param_2[0x241] = *(xunknown2 *)(iVar25 + 0x14932);
      param_2[0x242] = *(xunknown2 *)(iVar25 + 0x14934);
      param_2[0x243] = *(xunknown2 *)(iVar25 + 0x14936);
      param_2[599] = *(xunknown2 *)(iVar25 + 0x14940);
      param_2[0x25e] = *(xunknown2 *)(iVar25 + 0x14942);
      func_0x00011d2629b0(xRam000000011d259d18,3,iVar28,&uStack_20);
    }
    else {
      *(char *)((int8)param_2 + 0x47b) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x1498a);
      param_2[0x23e] = *(xunknown2 *)(iVar25 + 0x1498c);
      param_2[0x23f] = *(xunknown2 *)(iVar25 + 0x1498e);
      param_2[0x240] = *(xunknown2 *)(iVar25 + 0x14990);
      param_2[0x241] = *(xunknown2 *)(iVar25 + 0x14992);
      param_2[0x242] = *(xunknown2 *)(iVar25 + 0x14994);
      param_2[0x243] = *(xunknown2 *)(iVar25 + 0x14996);
      param_2[599] = *(xunknown2 *)(iVar25 + 0x149a0);
      param_2[0x25e] = *(xunknown2 *)(iVar25 + 0x149a2);
      func_0x00011d2629b0(xRam000000011d259d10,3,iVar28,&uStack_20);
    }
  }
  else if (*(uint4 *)(param_1 + 0xa74) - 1 < 5) {
    *(char *)((int8)param_2 + 0x47b) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x137f0);
    param_2[0x23e] = *(xunknown2 *)(iVar25 + 0x137f2);
    param_2[0x23f] = *(xunknown2 *)(iVar25 + 0x137f4);
    param_2[0x240] = *(xunknown2 *)(iVar25 + 0x137f6);
    param_2[0x241] = *(xunknown2 *)(iVar25 + 0x137f8);
    param_2[0x242] = *(xunknown2 *)(iVar25 + 0x137fa);
    param_2[0x243] = *(xunknown2 *)(iVar25 + 0x137fc);
    param_2[599] = *(xunknown2 *)(iVar25 + 0x13806);
    param_2[0x25e] = *(xunknown2 *)(iVar25 + 0x13808);
    func_0x00011d2629b0(xRam000000011d259d08,3,iVar28,&uStack_20);
  }
  else {
    *(char *)((int8)param_2 + 0x47b) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x137d6);
    param_2[0x23e] = *(xunknown2 *)(iVar25 + 0x137d8);
    param_2[0x23f] = *(xunknown2 *)(iVar25 + 0x137da);
    param_2[0x240] = *(xunknown2 *)(iVar25 + 0x137dc);
    param_2[0x241] = *(xunknown2 *)(iVar25 + 0x137de);
    param_2[0x242] = *(xunknown2 *)(iVar25 + 0x137e0);
    param_2[0x243] = *(xunknown2 *)(iVar25 + 0x137e2);
    param_2[599] = *(xunknown2 *)(iVar25 + 0x137ec);
    param_2[0x25e] = *(xunknown2 *)(iVar25 + 0x137ee);
    func_0x00011d2629b0(xRam000000011d259d00,3,iVar28,&uStack_20);
  }
  puStack_a0 = &uStack_20;
  param_2[600] = param_2[599];
  param_2[0x259] = param_2[599];
  param_2[0x25a] = 0;
  *(xunknown1 *)(param_2 + 0x25b) = 0;
  param_2[0x25c] = 0;
  param_2[0x25d] = 0;
  param_2[0x25f] = param_2[0x25e];
  param_2[0x260] = param_2[0x25e];
  param_2[0x261] = 0;
  *(xunknown1 *)(param_2 + 0x262) = 0;
  param_2[0x263] = 0;
  param_2[0x264] = 0;
  uVar26 = (uint8)uStack_1c;
  param_2[0x244] = (int2)(*puStack_10 * uVar26 + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f);
  param_2[0x24d] = (int2)(puStack_10[1] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (param_1[0x28] == '\0') {
      uVar36 = *(uint2 *)(iRam000000011d259cf8 + 0x1493a);
      if ((int4)(uint4)uVar36 < iVar39) {
        uVar16 = *(uint2 *)(iRam000000011d259cf8 + 0x1493c);
        uVar29 = puStack_10[4] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f & 0xffff;
        if (iVar39 <= (int4)(uint4)uVar16) goto code_r0x00011d258c90;
        xVar14 = func_0x00011cf04910(uVar16,*(xunknown2 *)(iRam000000011d259cf8 + 0x1493e),uVar29,
                                     puStack_10[5] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >>
                                     0x1f & 0xffff,iVar39);
        *(xunknown1 *)(param_2 + 0x256) = xVar14;
      }
      else {
        xVar14 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011d259cf8 + 0x14938),uVar36,
                                     puStack_10[2] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >>
                                     0x1f & 0xffff,
                                     puStack_10[3] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >>
                                     0x1f & 0xffff,iVar39);
        *(xunknown1 *)(param_2 + 0x256) = xVar14;
      }
    }
    else {
      uVar36 = *(uint2 *)(iRam000000011d259cf8 + 0x1499a);
      if ((int4)(uint4)uVar36 < iVar39) {
        uVar16 = *(uint2 *)(iRam000000011d259cf8 + 0x1499c);
        uVar29 = puStack_10[4] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f & 0xffff;
        if (iVar39 <= (int4)(uint4)uVar16) goto code_r0x00011d258c90;
        xVar14 = func_0x00011cf04910(uVar16,*(xunknown2 *)(iRam000000011d259cf8 + 0x1499e),uVar29,
                                     puStack_10[5] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >>
                                     0x1f & 0xffff,iVar39);
        *(xunknown1 *)(param_2 + 0x256) = xVar14;
      }
      else {
        xVar14 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011d259cf8 + 0x14998),uVar36,
                                     puStack_10[2] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >>
                                     0x1f & 0xffff,
                                     puStack_10[3] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >>
                                     0x1f & 0xffff,iVar39);
        *(xunknown1 *)(param_2 + 0x256) = xVar14;
      }
    }
  }
  else if (*(uint4 *)(param_1 + 0xa74) - 1 < 5) {
    uVar36 = *(uint2 *)(iRam000000011d259cf8 + 0x13800);
    if ((int4)(uint4)uVar36 < iVar39) {
      uVar16 = *(uint2 *)(iRam000000011d259cf8 + 0x13802);
      uVar29 = puStack_10[4] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f & 0xffff;
      if (iVar39 <= (int4)(uint4)uVar16) goto code_r0x00011d258c90;
      xVar14 = func_0x00011cf04910(uVar16,*(xunknown2 *)(iRam000000011d259cf8 + 0x13804),uVar29,
                                   puStack_10[5] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >>
                                   0x1f & 0xffff,iVar39);
      *(xunknown1 *)(param_2 + 0x256) = xVar14;
    }
    else {
      xVar14 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011d259cf8 + 0x137fe),uVar36,
                                   puStack_10[2] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >>
                                   0x1f & 0xffff,
                                   puStack_10[3] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >>
                                   0x1f & 0xffff,iVar39);
      *(xunknown1 *)(param_2 + 0x256) = xVar14;
    }
  }
  else {
    uVar36 = *(uint2 *)(iRam000000011d259cf8 + 0x137e6);
    if ((int4)(uint4)uVar36 < iVar39) {
      uVar16 = *(uint2 *)(iRam000000011d259cf8 + 0x137e8);
      uVar29 = puStack_10[4] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f & 0xffff;
      if ((int4)(uint4)uVar16 < iVar39) {
        xVar14 = func_0x00011cf04910(uVar16,*(xunknown2 *)(iRam000000011d259cf8 + 0x137ea),uVar29,
                                     puStack_10[5] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >>
                                     0x1f & 0xffff,iVar39);
        *(xunknown1 *)(param_2 + 0x256) = xVar14;
      }
      else {
code_r0x00011d258c90:
        xVar14 = func_0x00011cf04910(uVar36,uVar16,
                                     puStack_10[3] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >>
                                     0x1f & 0xffff,uVar29,iVar39);
        *(xunknown1 *)(param_2 + 0x256) = xVar14;
      }
    }
    else {
      xVar14 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011d259cf8 + 0x137e4),uVar36,
                                   puStack_10[2] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >>
                                   0x1f & 0xffff,
                                   puStack_10[3] * uVar26 + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >>
                                   0x1f & 0xffff,iVar39);
      *(xunknown1 *)(param_2 + 0x256) = xVar14;
    }
  }
  xVar15 = param_2[0x244];
  param_2[0x245] = xVar15;
  param_2[0x246] = xVar15;
  param_2[0x247] = xVar15;
  *(xunknown1 *)(param_2 + 0x248) = 0;
  *(xunknown1 *)((int8)param_2 + 0x491) = 0;
  *(xunknown1 *)(param_2 + 0x249) = 0;
  *(xunknown1 *)((int8)param_2 + 0x493) = 0;
  param_2[0x24a] = 0;
  param_2[0x24b] = 0;
  param_2[0x24c] = 0;
  xVar15 = param_2[0x24d];
  param_2[0x24e] = xVar15;
  param_2[0x24f] = xVar15;
  param_2[0x250] = xVar15;
  param_2[0x253] = 0;
  param_2[0x254] = 0;
  param_2[0x255] = 0;
  if (*param_1 == '\0') {
    *(xunknown1 *)(param_3 + 4) = 1;
    param_2[0x367] = 0x100;
    iVar28 = 0x80;
    xVar40 = 3;
    xVar37 = 0x80;
  }
  else {
    *(xunknown1 *)(param_3 + 4) = 0;
    param_2[0x367] = 0x200;
    iVar28 = 0x100;
    xVar40 = 2;
    xVar37 = 0x100;
  }
  func_0x00011d254610(param_1[9],param_1[10],param_1[0x28],*(xunknown4 *)(param_1 + 0xa74),xVar37,xVar40,0,
                      (int8)param_2 + 0x4cb);
  func_0x00011d254610(param_1[9],param_1[10],param_1[0x28],*(xunknown4 *)(param_1 + 0xa74),xVar37,xVar40,1,
                      (int8)param_2 + 0x4cb + iVar28);
  if (*param_1 == '\0') {
    *(xunknown1 *)(param_3 + 6) = 1;
    param_2[0x469] = 0x80;
    xVar32 = 3;
    xVar40 = 0x40;
  }
  else {
    *(xunknown1 *)(param_3 + 6) = 0;
    param_2[0x469] = 0x100;
    xVar32 = 2;
    xVar40 = 0x80;
  }
  func_0x00011d254160(param_1[9],param_1[10],*(xunknown2 *)(param_1 + 0x1fa),*(xunknown4 *)(param_1 + 0xa74),xVar40,
                      xVar32,1,param_2 + 0x368);
  iVar39 = (int4)*(int2 *)(param_1 + 0x1fa);
  *(xunknown1 *)((int8)param_2 + 0x8d5) = 0;
  iVar28 = iRam000000011d259cf8;
  uVar17 = *(uint4 *)(param_1 + 0xa74);
  if ((uVar17 & 0xfffffff7) == 0) {
    if (param_1[0xa71] == '\0') {
      xVar14 = *(xunknown1 *)(iRam000000011d259cf8 + 0x148ba);
    }
    else {
      xVar14 = *(xunknown1 *)(iRam000000011d259cf8 + 0x148fc);
    }
    *(xunknown1 *)(param_2 + 0x46a) = xVar14;
    iVar28 = iRam000000011d259cf8;
    *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x148bc);
    param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x148c6);
    param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x148c8);
    param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x148ca);
    param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x148cc);
    param_2[0x470] = *(xunknown2 *)(iVar28 + 0x148ce);
    param_2[0x471] = *(xunknown2 *)(iVar28 + 0x148d0);
    param_2[0x472] = *(xunknown2 *)(iVar28 + 0x148d2);
    param_2[0x473] = *(xunknown2 *)(iVar28 + 0x148d4);
    param_2[0x474] = *(xunknown2 *)(iVar28 + 0x148d6);
    param_2[0x475] = *(xunknown2 *)(iVar28 + 0x148d8);
    param_2[0x489] = *(xunknown2 *)(iVar28 + 0x148da);
    param_2[0x48a] = *(xunknown2 *)(iVar28 + 0x148dc);
    param_2[0x48b] = *(xunknown2 *)(iVar28 + 0x148de);
    xVar15 = *(xunknown2 *)(iVar28 + 0x148e0);
    param_2[0x48e] = *(xunknown2 *)(iVar28 + 0x148e2);
    param_2[0x48f] = *(xunknown2 *)(iVar28 + 0x148e4);
    xVar38 = *(xunknown2 *)(iVar28 + 0x148e6);
    param_2[0x490] = *(xunknown2 *)(iVar28 + 0x148e8);
    param_2[0x491] = *(xunknown2 *)(iVar28 + 0x148ea);
    param_2[0x492] = *(xunknown2 *)(iVar28 + 0x148ec);
    xVar2 = *(xunknown2 *)(iVar28 + 0x148ee);
    param_2[0x495] = *(xunknown2 *)(iVar28 + 0x148f0);
    param_2[0x496] = *(xunknown2 *)(iVar28 + 0x148f2);
    xVar45 = *(xunknown2 *)(iVar28 + 0x148f4);
    func_0x00011d2629b0(xRam000000011d259d58,7,iVar39,puStack_a0);
  }
  else if (uVar17 < 0xb) {
    if (uVar17 < 9) {
      if (uVar17 == 5) {
        *(char *)(param_2 + 0x46a) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x136dc);
        *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iVar28 + 0x136de);
        param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x136e4);
        param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x136e6);
        param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x136e8);
        param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x136ea);
        param_2[0x470] = *(xunknown2 *)(iVar28 + 0x136ec);
        param_2[0x471] = *(xunknown2 *)(iVar28 + 0x136ee);
        param_2[0x472] = *(xunknown2 *)(iVar28 + 0x136f0);
        param_2[0x473] = *(xunknown2 *)(iVar28 + 0x136f2);
        param_2[0x474] = *(xunknown2 *)(iVar28 + 0x136f4);
        param_2[0x475] = *(xunknown2 *)(iVar28 + 0x136f6);
        xVar2 = *(xunknown2 *)(iVar28 + 0x136fe);
        param_2[0x489] = xVar2;
        xVar45 = *(xunknown2 *)(iVar28 + 0x13700);
        param_2[0x48a] = xVar45;
        xVar5 = *(xunknown2 *)(iVar28 + 0x13702);
        param_2[0x48b] = xVar5;
        xVar15 = *(xunknown2 *)(iVar28 + 0x13704);
        xVar6 = *(xunknown2 *)(iVar28 + 0x13706);
        param_2[0x48e] = xVar6;
        xVar7 = *(xunknown2 *)(iVar28 + 0x13708);
        param_2[0x48f] = xVar7;
        xVar38 = *(xunknown2 *)(iVar28 + 0x1370a);
        param_2[0x490] = xVar2;
        param_2[0x491] = xVar45;
        param_2[0x492] = xVar5;
        param_2[0x495] = xVar6;
        param_2[0x496] = xVar7;
        param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x136f8);
        param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x136fa);
        param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x136fc);
        func_0x00011d2629b0(xRam000000011d259d48,5,iVar39,puStack_a0);
        xVar45 = xVar38;
        xVar2 = xVar15;
      }
      else {
        if (uVar17 < 6) {
          if (uVar17 - 2 < 2) {
            if (uVar17 == 3) {
              xVar14 = (xunknown1)*(xunknown2 *)(iRam000000011d259cf8 + 0x1376e);
            }
            else {
              xVar14 = (xunknown1)*(xunknown2 *)(iRam000000011d259cf8 + 0x1373a);
            }
            *(xunknown1 *)(param_2 + 0x46a) = xVar14;
            iVar28 = iRam000000011d259cf8;
            *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x1373c);
            param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x13742);
            param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x13744);
            param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x13746);
            param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x13748);
            param_2[0x470] = *(xunknown2 *)(iVar28 + 0x1374a);
            param_2[0x471] = *(xunknown2 *)(iVar28 + 0x1374c);
            param_2[0x472] = *(xunknown2 *)(iVar28 + 0x1374e);
            param_2[0x473] = *(xunknown2 *)(iVar28 + 0x13750);
            param_2[0x474] = *(xunknown2 *)(iVar28 + 0x13752);
            param_2[0x475] = *(xunknown2 *)(iVar28 + 0x13754);
            xVar2 = *(xunknown2 *)(iVar28 + 0x1375c);
            param_2[0x489] = xVar2;
            xVar45 = *(xunknown2 *)(iVar28 + 0x1375e);
            param_2[0x48a] = xVar45;
            xVar5 = *(xunknown2 *)(iVar28 + 0x13760);
            param_2[0x48b] = xVar5;
            xVar15 = *(xunknown2 *)(iVar28 + 0x13762);
            xVar6 = *(xunknown2 *)(iVar28 + 0x13764);
            param_2[0x48e] = xVar6;
            xVar7 = *(xunknown2 *)(iVar28 + 0x13766);
            param_2[0x48f] = xVar7;
            xVar38 = *(xunknown2 *)(iVar28 + 0x13768);
            param_2[0x490] = xVar2;
            param_2[0x491] = xVar45;
            param_2[0x492] = xVar5;
            param_2[0x495] = xVar6;
            param_2[0x496] = xVar7;
            param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x13756);
            param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x13758);
            param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x1375a);
            func_0x00011d2629b0(xRam000000011d259d40,5,iVar39,puStack_a0);
            xVar45 = xVar38;
            xVar2 = xVar15;
            goto code_r0x00011d256ff8;
          }
        }
        else if (uVar17 == 6) goto code_r0x00011d2598a4;
code_r0x00011d2596d8:
        *(char *)(param_2 + 0x46a) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x1367e);
        *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iVar28 + 0x13680);
        param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x13686);
        param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x13688);
        param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x1368a);
        param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x1368c);
        param_2[0x470] = *(xunknown2 *)(iVar28 + 0x1368e);
        param_2[0x471] = *(xunknown2 *)(iVar28 + 0x13690);
        param_2[0x472] = *(xunknown2 *)(iVar28 + 0x13692);
        param_2[0x473] = *(xunknown2 *)(iVar28 + 0x13694);
        param_2[0x474] = *(xunknown2 *)(iVar28 + 0x13696);
        param_2[0x475] = *(xunknown2 *)(iVar28 + 0x13698);
        xVar2 = *(xunknown2 *)(iVar28 + 0x136a0);
        param_2[0x489] = xVar2;
        xVar45 = *(xunknown2 *)(iVar28 + 0x136a2);
        param_2[0x48a] = xVar45;
        xVar5 = *(xunknown2 *)(iVar28 + 0x136a4);
        param_2[0x48b] = xVar5;
        xVar15 = *(xunknown2 *)(iVar28 + 0x136a6);
        xVar6 = *(xunknown2 *)(iVar28 + 0x136a8);
        param_2[0x48e] = xVar6;
        xVar7 = *(xunknown2 *)(iVar28 + 0x136aa);
        param_2[0x48f] = xVar7;
        xVar38 = *(xunknown2 *)(iVar28 + 0x136ac);
        param_2[0x490] = xVar2;
        param_2[0x491] = xVar45;
        param_2[0x492] = xVar5;
        param_2[0x495] = xVar6;
        param_2[0x496] = xVar7;
        param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x1369a);
        param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x1369c);
        param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x1369e);
        func_0x00011d2629b0(xRam000000011d259d50,5,iVar39,puStack_a0);
        xVar45 = xVar38;
        xVar2 = xVar15;
      }
    }
    else {
code_r0x00011d2598a4:
      *(char *)(param_2 + 0x46a) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x134ee);
      *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iVar28 + 0x134f0);
      param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x134f6);
      param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x134f8);
      param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x134fa);
      param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x134fc);
      param_2[0x470] = *(xunknown2 *)(iVar28 + 0x134fe);
      param_2[0x471] = *(xunknown2 *)(iVar28 + 0x13500);
      param_2[0x472] = *(xunknown2 *)(iVar28 + 0x13502);
      param_2[0x473] = *(xunknown2 *)(iVar28 + 0x13504);
      param_2[0x474] = *(xunknown2 *)(iVar28 + 0x13506);
      param_2[0x475] = *(xunknown2 *)(iVar28 + 0x13508);
      xVar2 = *(xunknown2 *)(iVar28 + 0x13510);
      param_2[0x489] = xVar2;
      xVar45 = *(xunknown2 *)(iVar28 + 0x13512);
      param_2[0x48a] = xVar45;
      xVar5 = *(xunknown2 *)(iVar28 + 0x13514);
      param_2[0x48b] = xVar5;
      xVar15 = *(xunknown2 *)(iVar28 + 0x13516);
      xVar6 = *(xunknown2 *)(iVar28 + 0x13518);
      param_2[0x48e] = xVar6;
      xVar7 = *(xunknown2 *)(iVar28 + 0x1351a);
      param_2[0x48f] = xVar7;
      xVar38 = *(xunknown2 *)(iVar28 + 0x1351c);
      param_2[0x490] = xVar2;
      param_2[0x491] = xVar45;
      param_2[0x492] = xVar5;
      param_2[0x495] = xVar6;
      param_2[0x496] = xVar7;
      param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x1350a);
      param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x1350c);
      param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x1350e);
      func_0x00011d2629b0(xRam000000011d259d38,5,iVar39,puStack_a0);
      xVar45 = xVar38;
      xVar2 = xVar15;
    }
  }
  else if (uVar17 < 0x10) {
    if (uVar17 < 0xd) {
      *(char *)(param_2 + 0x46a) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x1354c);
      *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iVar28 + 0x1354e);
      if (*(int4 *)(param_1 + 0xa74) == 0xc) {
        param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x1358a);
        param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x1358c);
        param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x1358e);
        param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x13590);
        param_2[0x470] = *(xunknown2 *)(iVar28 + 0x13592);
        param_2[0x471] = *(xunknown2 *)(iVar28 + 0x13594);
      }
      else {
        param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x13554);
        param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x13556);
        param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x13558);
        param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x1355a);
        param_2[0x470] = *(xunknown2 *)(iVar28 + 0x1355c);
        param_2[0x471] = *(xunknown2 *)(iVar28 + 0x1355e);
      }
      iVar28 = iRam000000011d259cf8;
      param_2[0x472] = *(xunknown2 *)(iRam000000011d259cf8 + 0x13560);
      param_2[0x473] = *(xunknown2 *)(iVar28 + 0x13562);
      param_2[0x474] = *(xunknown2 *)(iVar28 + 0x13564);
      param_2[0x475] = *(xunknown2 *)(iVar28 + 0x13566);
      xVar2 = *(xunknown2 *)(iVar28 + 0x1356e);
      param_2[0x489] = xVar2;
      xVar45 = *(xunknown2 *)(iVar28 + 0x13570);
      param_2[0x48a] = xVar45;
      xVar5 = *(xunknown2 *)(iVar28 + 0x13572);
      param_2[0x48b] = xVar5;
      xVar15 = *(xunknown2 *)(iVar28 + 0x13574);
      xVar6 = *(xunknown2 *)(iVar28 + 0x13576);
      param_2[0x48e] = xVar6;
      xVar7 = *(xunknown2 *)(iVar28 + 0x13578);
      param_2[0x48f] = xVar7;
      xVar38 = *(xunknown2 *)(iVar28 + 0x1357a);
      param_2[0x490] = xVar2;
      param_2[0x491] = xVar45;
      param_2[0x492] = xVar5;
      param_2[0x495] = xVar6;
      param_2[0x496] = xVar7;
      param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x13568);
      param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x1356a);
      param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x1356c);
      func_0x00011d2629b0(xRam000000011d259d20,5,iVar39,puStack_a0);
      xVar45 = xVar38;
      xVar2 = xVar15;
    }
    else {
      *(char *)(param_2 + 0x46a) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x135c2);
      *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iVar28 + 0x135c4);
      param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x135ca);
      param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x135cc);
      param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x135ce);
      param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x135d0);
      param_2[0x470] = *(xunknown2 *)(iVar28 + 0x135d2);
      param_2[0x471] = *(xunknown2 *)(iVar28 + 0x135d4);
      param_2[0x472] = *(xunknown2 *)(iVar28 + 0x135d6);
      param_2[0x473] = *(xunknown2 *)(iVar28 + 0x135d8);
      param_2[0x474] = *(xunknown2 *)(iVar28 + 0x135da);
      param_2[0x475] = *(xunknown2 *)(iVar28 + 0x135dc);
      xVar2 = *(xunknown2 *)(iVar28 + 0x135e4);
      param_2[0x489] = xVar2;
      xVar45 = *(xunknown2 *)(iVar28 + 0x135e6);
      param_2[0x48a] = xVar45;
      xVar5 = *(xunknown2 *)(iVar28 + 0x135e8);
      param_2[0x48b] = xVar5;
      xVar15 = *(xunknown2 *)(iVar28 + 0x135ea);
      xVar6 = *(xunknown2 *)(iVar28 + 0x135ec);
      param_2[0x48e] = xVar6;
      xVar7 = *(xunknown2 *)(iVar28 + 0x135ee);
      param_2[0x48f] = xVar7;
      xVar38 = *(xunknown2 *)(iVar28 + 0x135f0);
      param_2[0x490] = xVar2;
      param_2[0x491] = xVar45;
      param_2[0x492] = xVar5;
      param_2[0x495] = xVar6;
      param_2[0x496] = xVar7;
      param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x135de);
      param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x135e0);
      param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x135e2);
      func_0x00011d2629b0(xRam000000011d259d28,5,iVar39,puStack_a0);
      xVar45 = xVar38;
      xVar2 = xVar15;
    }
  }
  else {
    if (0x11 < uVar17) goto code_r0x00011d2596d8;
    *(char *)(param_2 + 0x46a) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13620);
    *(char *)(param_2 + 0x46b) = (char)*(xunknown2 *)(iVar28 + 0x13622);
    param_2[0x46c] = *(xunknown2 *)(iVar28 + 0x13628);
    param_2[0x46d] = *(xunknown2 *)(iVar28 + 0x1362a);
    param_2[0x46e] = *(xunknown2 *)(iVar28 + 0x1362c);
    param_2[0x46f] = *(xunknown2 *)(iVar28 + 0x1362e);
    param_2[0x470] = *(xunknown2 *)(iVar28 + 0x13630);
    param_2[0x471] = *(xunknown2 *)(iVar28 + 0x13632);
    param_2[0x472] = *(xunknown2 *)(iVar28 + 0x13634);
    param_2[0x473] = *(xunknown2 *)(iVar28 + 0x13636);
    param_2[0x474] = *(xunknown2 *)(iVar28 + 0x13638);
    param_2[0x475] = *(xunknown2 *)(iVar28 + 0x1363a);
    xVar2 = *(xunknown2 *)(iVar28 + 0x13642);
    param_2[0x489] = xVar2;
    xVar45 = *(xunknown2 *)(iVar28 + 0x13644);
    param_2[0x48a] = xVar45;
    xVar5 = *(xunknown2 *)(iVar28 + 0x13646);
    param_2[0x48b] = xVar5;
    xVar15 = *(xunknown2 *)(iVar28 + 0x13648);
    xVar6 = *(xunknown2 *)(iVar28 + 0x1364a);
    param_2[0x48e] = xVar6;
    xVar7 = *(xunknown2 *)(iVar28 + 0x1364c);
    param_2[0x48f] = xVar7;
    xVar38 = *(xunknown2 *)(iVar28 + 0x1364e);
    param_2[0x490] = xVar2;
    param_2[0x491] = xVar45;
    param_2[0x492] = xVar5;
    param_2[0x495] = xVar6;
    param_2[0x496] = xVar7;
    param_2[0x47c] = *(xunknown2 *)(iVar28 + 0x1363c);
    param_2[0x47d] = *(xunknown2 *)(iVar28 + 0x1363e);
    param_2[0x47e] = *(xunknown2 *)(iVar28 + 0x13640);
    func_0x00011d2629b0(xRam000000011d259d30,5,iVar39,puStack_a0);
    xVar45 = xVar38;
    xVar2 = xVar15;
  }
code_r0x00011d256ff8:
  func_0x00011d255680(*(xunknown4 *)(param_1 + 0xa74),puStack_a0,&uStack_22,&xStack_21,param_2 + 0x476,param_2 + 0x47c
                      ,param_2 + 0x47a,param_2 + 0x47f,param_2 + 0x485,param_2 + 0x483);
  func_0x00011d253aa0(param_2 + 0x489,xVar15,param_2 + 0x48e,xVar38,param_2 + 0x48c);
  func_0x00011d253aa0(param_2 + 0x490,xVar2,param_2 + 0x495,xVar45,param_2 + 0x493);
  uVar17 = *(uint4 *)(param_1 + 0xa74);
  if (uVar17 == 0xc) {
    func_0x00011d2629b0(xRam000000011d259d60,5,iVar39,puStack_a0);
    uVar26 = (uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f;
    uVar29 = uVar26 & 0xff;
    uStack_22 = (uint1)uVar26;
    xStack_21 = (xunknown1)
                ((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >>
                0x1f);
    uVar17 = *(uint4 *)(param_1 + 0xa74);
  }
  else if (uVar17 == 3) {
    func_0x00011d2629b0(xRam000000011d259d68,5,iVar39,puStack_a0);
    uVar26 = (uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f;
    uVar29 = uVar26 & 0xff;
    uStack_22 = (uint1)uVar26;
    xStack_21 = (xunknown1)
                ((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >>
                0x1f);
    uVar17 = *(uint4 *)(param_1 + 0xa74);
  }
  else {
    uVar29 = (uint8)uStack_22;
  }
  if (((uVar17 & 0xfffffff7) == 0) || (*(uint4 *)(param_1 + 0xae4) < 100)) {
    *(char *)(param_2 + 0x488) = (char)uVar29;
    if (*param_1 == '\0') goto code_r0x00011d257098;
code_r0x00011d258340:
    *(xunknown1 *)(param_3 + 8) = 0;
    param_2[0x599] = 0x200;
    iVar28 = 0x100;
    xVar40 = 2;
    xVar37 = 0x100;
  }
  else {
    xVar14 = func_0x00011cf04910(100,*(xunknown4 *)(param_1 + 0xae8),uVar29,xStack_21);
    *(xunknown1 *)(param_2 + 0x488) = xVar14;
    if (*param_1 != '\0') goto code_r0x00011d258340;
code_r0x00011d257098:
    *(xunknown1 *)(param_3 + 8) = 1;
    param_2[0x599] = 0x100;
    iVar28 = 0x80;
    xVar40 = 3;
    xVar37 = 0x80;
  }
  F_81EA20(param_1,xVar37,xVar40,0,(int8)param_2 + 0x92f);
  F_81EA20(param_1,xVar37,xVar40,1,(int8)param_2 + 0x92f + iVar28);
  if (*param_1 == '\0') {
    *(xunknown1 *)(param_3 + 10) = 1;
    param_2[0x69b] = 0x80;
    xVar32 = 3;
    xVar40 = 0x40;
  }
  else {
    *(xunknown1 *)(param_3 + 10) = 0;
    param_2[0x69b] = 0x100;
    xVar32 = 2;
    xVar40 = 0x80;
  }
  func_0x00011d254160(param_1[9],param_1[10],*(xunknown2 *)(param_1 + 0x1fa),*(xunknown4 *)(param_1 + 0xa74),xVar40,
                      xVar32,2,param_2 + 0x59a);
  iVar28 = (int8)*(int2 *)(param_1 + 0x1fa);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d259d70,9,iVar28,puStack_a0);
    iVar28 = iRam000000011d259cf8;
    if (param_1[0xa71] == '\0') {
      *(char *)(param_2 + 0x69c) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x175c2);
      *(char *)((int8)param_2 + 0xd39) = (char)*(xunknown2 *)(iVar28 + 0x175c4);
    }
    else {
      *(char *)(param_2 + 0x69c) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x175c6);
      *(char *)((int8)param_2 + 0xd39) = (char)*(xunknown2 *)(iVar28 + 0x175c8);
    }
  }
  else if (param_1[9] == '\0') {
    func_0x00011d2629b0(xRam000000011d259d80,7,iVar28,puStack_a0);
    iVar28 = iRam000000011d259cf8;
    if ((*(int4 *)(param_1 + 0xa74) - 1U < 5) && (param_1[10] == '\0')) {
      *(char *)(param_2 + 0x69c) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13b34);
      *(char *)((int8)param_2 + 0xd39) = (char)*(xunknown2 *)(iVar28 + 0x13b36);
    }
    else {
      *(char *)(param_2 + 0x69c) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13b2c);
      *(char *)((int8)param_2 + 0xd39) = (char)*(xunknown2 *)(iVar28 + 0x13b2e);
    }
  }
  else {
    func_0x00011d2629b0(xRam000000011d259d78,7,iVar28,puStack_a0);
    iVar28 = iRam000000011d259cf8;
    *(char *)(param_2 + 0x69c) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13b30);
    *(char *)((int8)param_2 + 0xd39) = (char)*(xunknown2 *)(iVar28 + 0x13b32);
  }
  param_2[0x69d] =
       (int2)((uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f);
  param_2[0x69e] =
       (int2)((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f);
  *(char *)(param_2 + 0x69f) =
       (char)((uint8)puStack_10[2] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >> 0x1f);
  *(char *)((int8)param_2 + 0xd3f) =
       (char)((uint8)puStack_10[3] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >> 0x1f);
  param_2[0x6a0] =
       (int2)((uint8)puStack_10[4] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f);
  param_2[0x6a1] =
       (int2)((uint8)puStack_10[5] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >> 0x1f);
  *(char *)(param_2 + 0x6a2) =
       (char)((uint8)puStack_10[6] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[6] + 0x40000000 >> 0x1f);
  *(char *)((int8)param_2 + 0xd45) =
       (char)((uint8)puStack_10[7] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[7] + 0x40000000 >> 0x1f);
  iVar28 = (int8)*(int2 *)(param_1 + 0x1fa);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d259d88,7,iVar28,puStack_a0);
    iVar28 = iRam000000011d259cf8;
    *(char *)(param_2 + 0x6be) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x145b2);
    *(char *)(param_2 + 0x6d1) = (char)*(xunknown2 *)(iVar28 + 0x145b6);
    *(char *)((int8)param_2 + 0xda3) = (char)*(xunknown2 *)(iVar28 + 0x145b8);
    *(char *)(param_2 + 0x6c8) = (char)*(xunknown2 *)(iVar28 + 0x145ba);
    *(char *)((int8)param_2 + 0xd91) = (char)*(xunknown2 *)(iVar28 + 0x145bc);
    *(char *)(param_2 + 0x6c9) = (char)*(xunknown2 *)(iVar28 + 0x145be);
    *(char *)((int8)param_2 + 0xd93) = (char)*(xunknown2 *)(iVar28 + 0x145c0);
    *(char *)(param_2 + 0x6ca) = (char)*(xunknown2 *)(iVar28 + 0x145c2);
    param_2[0x6cb] = *(xunknown2 *)(iVar28 + 0x145c4);
    param_2[0x6cc] = *(xunknown2 *)(iVar28 + 0x145c6);
    param_2[0x6cd] = *(xunknown2 *)(iVar28 + 0x145c8);
    param_2[0x6ce] = *(xunknown2 *)(iVar28 + 0x145ca);
    param_2[0x6cf] = *(xunknown2 *)(iVar28 + 0x145cc);
    param_2[0x6d0] = *(xunknown2 *)(iVar28 + 0x145ce);
    *(uint4 *)(param_2 + 0x6c0) = (uint4)*(uint2 *)(iVar28 + 0x145d0);
    *(uint4 *)(param_2 + 0x6c4) = (uint4)*(uint2 *)(iVar28 + 0x145d2);
    *(uint4 *)(param_2 + 0x6c6) = *(uint2 *)(iVar28 + 0x145d4) + 1;
    *(char *)(param_2 + 0x6d4) = (char)*(xunknown2 *)(iVar28 + 0x145d6);
    *(char *)((int8)param_2 + 0xda9) = (char)*(xunknown2 *)(iVar28 + 0x145d8);
    *(char *)(param_2 + 0x6d5) = (char)*(xunknown2 *)(iVar28 + 0x145da);
    *(char *)((int8)param_2 + 0xdab) = (char)*(xunknown2 *)(iVar28 + 0x145dc);
    *(char *)(param_2 + 0x6d6) = (char)*(xunknown2 *)(iVar28 + 0x145de);
    *(char *)((int8)param_2 + 0xdad) = (char)*(xunknown2 *)(iVar28 + 0x145e0);
    *(char *)(param_2 + 0x6d7) = (char)*(xunknown2 *)(iVar28 + 0x145e2);
    *(char *)(param_2 + 0x6da) = (char)*(xunknown2 *)(iVar28 + 0x145e4);
    *(char *)((int8)param_2 + 0xdb5) = (char)*(xunknown2 *)(iVar28 + 0x145e6);
    *(char *)(param_2 + 0x6db) = (char)*(xunknown2 *)(iVar28 + 0x145e8);
    *(char *)((int8)param_2 + 0xdb7) = (char)*(xunknown2 *)(iVar28 + 0x145ea);
    *(char *)(param_2 + 0x6dc) = (char)*(xunknown2 *)(iVar28 + 0x145ec);
    *(char *)((int8)param_2 + 0xdb9) = (char)*(xunknown2 *)(iVar28 + 0x145ee);
    *(char *)(param_2 + 0x6dd) = (char)*(xunknown2 *)(iVar28 + 0x145f0);
    *(char *)(param_2 + 0x6e0) = (char)*(xunknown2 *)(iVar28 + 0x145f2);
    *(char *)((int8)param_2 + 0xdc1) = (char)*(xunknown2 *)(iVar28 + 0x145f4);
    *(char *)(param_2 + 0x6e1) = (char)*(xunknown2 *)(iVar28 + 0x145f6);
    *(char *)((int8)param_2 + 0xdc3) = (char)*(xunknown2 *)(iVar28 + 0x145f8);
    *(char *)(param_2 + 0x6e2) = (char)*(xunknown2 *)(iVar28 + 0x145fa);
    *(char *)((int8)param_2 + 0xdc5) = (char)*(xunknown2 *)(iVar28 + 0x145fc);
    *(char *)(param_2 + 0x6e3) = (char)*(xunknown2 *)(iVar28 + 0x145fe);
    *(uint4 *)(param_2 + 0x6f2) = (uint4)*(uint2 *)(iVar28 + 0x14606);
    *(char *)((int8)param_2 + 0xdef) = (char)*(xunknown2 *)(iVar28 + 0x14614);
    *(char *)((int8)param_2 + 0xdf7) = (char)*(xunknown2 *)(iVar28 + 0x14622);
    *(char *)((int8)param_2 + 0xdff) = (char)*(xunknown2 *)(iVar28 + 0x14630);
    if (param_1[0xa71] == '\0') {
      *(uint4 *)(param_2 + 0x6d2) = (uint4)*(uint2 *)(iVar28 + 0x14600);
      *(uint4 *)(param_2 + 0x6d8) = (uint4)*(uint2 *)(iVar28 + 0x14602);
      *(uint4 *)(param_2 + 0x6de) = (uint4)*(uint2 *)(iVar28 + 0x14604);
      *(uint4 *)(param_2 + 0x6e4) = (uint4)*(uint2 *)(iVar28 + 0x14632);
      *(uint4 *)(param_2 + 0x6e6) = (uint4)*(uint2 *)(iVar28 + 0x14634);
      uVar36 = *(uint2 *)(iVar28 + 0x14636);
    }
    else {
      *(uint4 *)(param_2 + 0x6d2) = (uint4)*(uint2 *)(iVar28 + 0x14638);
      *(uint4 *)(param_2 + 0x6d8) = (uint4)*(uint2 *)(iVar28 + 0x1463a);
      *(uint4 *)(param_2 + 0x6de) = (uint4)*(uint2 *)(iVar28 + 0x1463c);
      *(uint4 *)(param_2 + 0x6e4) = (uint4)*(uint2 *)(iVar28 + 0x1463e);
      *(uint4 *)(param_2 + 0x6e6) = (uint4)*(uint2 *)(iVar28 + 0x14640);
      uVar36 = *(uint2 *)(iVar28 + 0x14642);
    }
    *(uint4 *)(param_2 + 0x6e8) = (uint4)uVar36;
    piStack_88 = piRam000000011d259c78;
    pxStack_90 = pxRam000000011d259c80;
    piStack_98 = piRam000000011d259c88;
    puVar24 = puRam000000011d259cb0;
    iVar28 = iRam000000011d259ca8;
    pxVar41 = pxRam000000011d259c90;
    piVar43 = piRam000000011d259c98;
    pxVar46 = pxRam000000011d259ca0;
  }
  else {
    if (param_1[9] == '\0') {
      func_0x00011d2629b0(xRam000000011d259d98,7,iVar28,puStack_a0);
      iVar28 = iRam000000011d259cf8;
      if ((*(int4 *)(param_1 + 0xa74) - 1U < 5) && (param_1[10] == '\0')) {
        if (*(int4 *)(param_1 + 0xa74) == 3) {
          *(uint4 *)(param_2 + 0x6d2) = (uint4)*(uint2 *)(iRam000000011d259cf8 + 0x12f32);
          *(uint4 *)(param_2 + 0x6d8) = (uint4)*(uint2 *)(iVar28 + 0x12f34);
          *(uint4 *)(param_2 + 0x6de) = (uint4)*(uint2 *)(iVar28 + 0x12f36);
        }
        else {
          *(uint4 *)(param_2 + 0x6d2) = (uint4)*(uint2 *)(iRam000000011d259cf8 + 0x12f2c);
          *(uint4 *)(param_2 + 0x6d8) = (uint4)*(uint2 *)(iVar28 + 0x12f2e);
          *(uint4 *)(param_2 + 0x6de) = (uint4)*(uint2 *)(iVar28 + 0x12f30);
        }
      }
      else {
        *(uint4 *)(param_2 + 0x6d2) = (uint4)*(uint2 *)(iRam000000011d259cf8 + 0x12eee);
        *(uint4 *)(param_2 + 0x6d8) = (uint4)*(uint2 *)(iVar28 + 0x12ef0);
        *(uint4 *)(param_2 + 0x6de) = (uint4)*(uint2 *)(iVar28 + 0x12ef2);
      }
    }
    else {
      func_0x00011d2629b0(xRam000000011d259d90,7,iVar28,puStack_a0);
      iVar28 = iRam000000011d259cf8;
      *(uint4 *)(param_2 + 0x6d2) = (uint4)*(uint2 *)(iRam000000011d259cf8 + 0x12f26);
      *(uint4 *)(param_2 + 0x6d8) = (uint4)*(uint2 *)(iVar28 + 0x12f28);
      *(uint4 *)(param_2 + 0x6de) = (uint4)*(uint2 *)(iVar28 + 0x12f2a);
    }
    iVar28 = iRam000000011d259cf8;
    *(char *)(param_2 + 0x6be) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x12ea0);
    *(char *)(param_2 + 0x6d1) = (char)*(xunknown2 *)(iVar28 + 0x12ea4);
    *(char *)((int8)param_2 + 0xda3) = (char)*(xunknown2 *)(iVar28 + 0x12ea6);
    *(char *)(param_2 + 0x6c8) = (char)*(xunknown2 *)(iVar28 + 0x12ea8);
    *(char *)((int8)param_2 + 0xd91) = (char)*(xunknown2 *)(iVar28 + 0x12eaa);
    *(char *)(param_2 + 0x6c9) = (char)*(xunknown2 *)(iVar28 + 0x12eac);
    *(char *)((int8)param_2 + 0xd93) = (char)*(xunknown2 *)(iVar28 + 0x12eae);
    *(char *)(param_2 + 0x6ca) = (char)*(xunknown2 *)(iVar28 + 0x12eb0);
    param_2[0x6cb] = *(xunknown2 *)(iVar28 + 0x12eb2);
    param_2[0x6cc] = *(xunknown2 *)(iVar28 + 0x12eb4);
    param_2[0x6cd] = *(xunknown2 *)(iVar28 + 0x12eb6);
    param_2[0x6ce] = *(xunknown2 *)(iVar28 + 0x12eb8);
    param_2[0x6cf] = *(xunknown2 *)(iVar28 + 0x12eba);
    param_2[0x6d0] = *(xunknown2 *)(iVar28 + 0x12ebc);
    *(uint4 *)(param_2 + 0x6c0) = (uint4)*(uint2 *)(iVar28 + 0x12ebe);
    *(uint4 *)(param_2 + 0x6c4) = (uint4)*(uint2 *)(iVar28 + 0x12ec0);
    *(uint4 *)(param_2 + 0x6c6) = *(uint2 *)(iVar28 + 0x12ec2) + 1;
    *(char *)(param_2 + 0x6d4) = (char)*(xunknown2 *)(iVar28 + 0x12ec4);
    *(char *)((int8)param_2 + 0xda9) = (char)*(xunknown2 *)(iVar28 + 0x12ec6);
    *(char *)(param_2 + 0x6d5) = (char)*(xunknown2 *)(iVar28 + 0x12ec8);
    *(char *)((int8)param_2 + 0xdab) = (char)*(xunknown2 *)(iVar28 + 0x12eca);
    *(char *)(param_2 + 0x6d6) = (char)*(xunknown2 *)(iVar28 + 0x12ecc);
    *(char *)((int8)param_2 + 0xdad) = (char)*(xunknown2 *)(iVar28 + 0x12ece);
    *(char *)(param_2 + 0x6d7) = (char)*(xunknown2 *)(iVar28 + 0x12ed0);
    *(char *)(param_2 + 0x6da) = (char)*(xunknown2 *)(iVar28 + 0x12ed2);
    *(char *)((int8)param_2 + 0xdb5) = (char)*(xunknown2 *)(iVar28 + 0x12ed4);
    *(char *)(param_2 + 0x6db) = (char)*(xunknown2 *)(iVar28 + 0x12ed6);
    *(char *)((int8)param_2 + 0xdb7) = (char)*(xunknown2 *)(iVar28 + 0x12ed8);
    *(char *)(param_2 + 0x6dc) = (char)*(xunknown2 *)(iVar28 + 0x12eda);
    *(char *)((int8)param_2 + 0xdb9) = (char)*(xunknown2 *)(iVar28 + 0x12edc);
    *(char *)(param_2 + 0x6dd) = (char)*(xunknown2 *)(iVar28 + 0x12ede);
    *(char *)(param_2 + 0x6e0) = (char)*(xunknown2 *)(iVar28 + 0x12ee0);
    *(char *)((int8)param_2 + 0xdc1) = (char)*(xunknown2 *)(iVar28 + 0x12ee2);
    *(char *)(param_2 + 0x6e1) = (char)*(xunknown2 *)(iVar28 + 0x12ee4);
    *(char *)((int8)param_2 + 0xdc3) = (char)*(xunknown2 *)(iVar28 + 0x12ee6);
    *(char *)(param_2 + 0x6e2) = (char)*(xunknown2 *)(iVar28 + 0x12ee8);
    *(char *)((int8)param_2 + 0xdc5) = (char)*(xunknown2 *)(iVar28 + 0x12eea);
    *(char *)(param_2 + 0x6e3) = (char)*(xunknown2 *)(iVar28 + 0x12eec);
    *(uint4 *)(param_2 + 0x6f2) = (uint4)*(uint2 *)(iVar28 + 0x12ef4);
    *(char *)((int8)param_2 + 0xdef) = (char)*(xunknown2 *)(iVar28 + 0x12f02);
    *(char *)((int8)param_2 + 0xdf7) = (char)*(xunknown2 *)(iVar28 + 0x12f10);
    *(char *)((int8)param_2 + 0xdff) = (char)*(xunknown2 *)(iVar28 + 0x12f1e);
    *(uint4 *)(param_2 + 0x6e4) = (uint4)*(uint2 *)(iVar28 + 0x12f20);
    *(uint4 *)(param_2 + 0x6e6) = (uint4)*(uint2 *)(iVar28 + 0x12f22);
    *(uint4 *)(param_2 + 0x6e8) = (uint4)*(uint2 *)(iVar28 + 0x12f24);
    piStack_88 = piRam000000011d259c38;
    pxStack_90 = pxRam000000011d259c40;
    piStack_98 = piRam000000011d259c48;
    puVar24 = puRam000000011d259c70;
    iVar28 = iRam000000011d259c68;
    pxVar41 = pxRam000000011d259c50;
    piVar43 = piRam000000011d259c58;
    pxVar46 = pxRam000000011d259c60;
  }
  uVar27 = uStack_1c;
  uVar17 = uStack_20;
  puVar18 = (uint1 *)(param_2 + 0x6a4);
  do {
    *puVar18 = (uint1)*puVar24 & 0xf;
    puVar18[1] = (uint1)(*puVar24 >> 4) & 0xf;
    puVar18[2] = *(uint1 *)((int8)puVar24 + 1) & 0xf;
    puVar18[3] = (uint1)(*puVar24 >> 0xc);
    puVar18 = puVar18 + 4;
    puVar24 = puVar24 + 1;
  } while (puVar18 != (uint1 *)(param_2 + 0x6ae));
  iVar25 = 0;
  do {
    *puVar18 = (uint1)*(xunknown2 *)(iVar28 + iVar25 * 2) & 0xf;
    puVar18[1] = (uint1)(*(uint2 *)(iVar28 + iVar25 * 2) >> 4) & 0xf;
    puVar18[2] = (uint1)((uint2)*(xunknown2 *)(iVar28 + iVar25 * 2) >> 8) & 0xf;
    puVar18[3] = (uint1)((uint2)*(xunknown2 *)(iVar28 + iVar25 * 2) >> 0xc);
    iVar25 = iVar25 + 1;
    puVar18 = puVar18 + 4;
  } while (iVar25 != 4);
  uVar26 = (uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f;
  uVar34 = uVar26 & 0xffff;
  uVar29 = (uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f;
  uVar35 = (uint4)uVar29 & 0xffff;
  uVar36 = puStack_18[2];
  uVar16 = puStack_10[2];
  uVar8 = (uint8)puStack_10[3] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >> 0x1f;
  uVar33 = uVar8 & 0xffff;
  uVar9 = (uint8)puStack_10[4] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f;
  uVar30 = (uint4)uVar9 & 0xffff;
  uStack_58 = (uint4)((uint8)puStack_10[5] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000
                     >> 0x1f) & 0xffff;
  param_2[0x6bd] =
       (int2)((uint8)puStack_10[6] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[6] + 0x40000000 >> 0x1f);
  param_2[0x6c2] =
       (int2)((uint8)puStack_10[7] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[7] + 0x40000000 >> 0x1f);
  uVar10 = (uint8)puStack_10[8] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[8] + 0x40000000 >> 0x1f;
  uVar19 = uVar10 & 0xffff;
  uVar11 = (uint8)puStack_10[9] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[9] + 0x40000000 >> 0x1f;
  uVar20 = uVar11 & 0xffff;
  uVar3 = puStack_18[10];
  uVar4 = puStack_10[10];
  uVar12 = (uint8)puStack_10[0xb] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xb] + 0x40000000 >> 0x1f;
  uVar21 = uVar12 & 0xffff;
  uVar13 = (uint8)puStack_10[0xc] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xc] + 0x40000000 >> 0x1f;
  uVar22 = uVar13 & 0xffff;
  uStack_50 = (uint4)((uint8)puStack_10[0xd] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xd] +
                      0x40000000 >> 0x1f) & 0xffff;
  param_2[0x6f1] =
       (int2)((uint8)puStack_10[0xe] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xe] + 0x40000000 >>
             0x1f);
  param_2[0x6b6] = (int2)uVar26;
  param_2[0x6b8] = (int2)uVar8;
  param_2[0x6b7] = (int2)uVar29;
  param_2[0x6b9] = (int2)uVar9;
  xVar40 = 0;
  if ((uint4)uVar33 != 0) {
    xVar40 = func_0x00011d253650(0,uVar34,0,uVar33);
  }
  xVar15 = func_0x00011d252bb0(xVar40,0,10);
  param_2[0x6ba] = xVar15;
  xVar40 = 0;
  if ((uint4)uVar33 != uVar30) {
    xVar40 = func_0x00011d253650(uVar34,uVar35,uVar33,uVar30);
  }
  xVar15 = func_0x00011d252bb0(xVar40,0,10);
  param_2[0x6bb] = xVar15;
  xVar40 = 0;
  if (uVar30 != uStack_58) {
    xVar40 = func_0x00011d253650(uVar35,(uint8)uVar16 * (uint8)uVar27 + (uint8)uVar17 * (uint8)uVar36 + 0x40000000 >>
                                        0x1f & 0xffff);
  }
  xVar15 = func_0x00011d252bb0(xVar40,0,10);
  param_2[0x6bc] = xVar15;
  uStack_70 = (uint4)uVar21;
  param_2[0x6ea] = (int2)uVar10;
  param_2[0x6ec] = (int2)uVar12;
  xStack_78 = (xunknown2)uVar11;
  param_2[0x6eb] = xStack_78;
  uStack_80._0_2_ = (xunknown2)uVar13;
  param_2[0x6ed] = (xunknown2)uStack_80;
  xVar40 = 0;
  if (uStack_70 != 0) {
    xVar40 = func_0x00011d253650(0,uVar19,0,uVar21);
  }
  xVar15 = func_0x00011d252bb0(xVar40,0,10);
  param_2[0x6ee] = xVar15;
  xVar40 = 0;
  uStack_80 = (uint4)uVar22;
  if (uStack_70 != uStack_80) {
    xVar40 = func_0x00011d253650(uVar19,uVar20,uVar21,uVar22);
  }
  xVar15 = func_0x00011d252bb0(xVar40,0,10);
  param_2[0x6ef] = xVar15;
  xVar40 = 0;
  if (uStack_80 != uStack_50) {
    xVar40 = func_0x00011d253650(uVar20,(uint8)uVar4 * (uint8)uVar27 + (uint8)uVar17 * (uint8)uVar3 + 0x40000000 >>
                                        0x1f & 0xffff);
  }
  xVar15 = func_0x00011d252bb0(xVar40,0,10);
  param_2[0x6f0] = xVar15;
  pxVar23 = param_2 + 0x6f4;
  iVar28 = 0;
  while( true ) {
    *(char *)pxVar23 = (char)pxVar46[iVar28];
    *(char *)(pxVar23 + 1) = (char)piVar43[iVar28];
    *(char *)(pxVar23 + 4) = (char)pxVar41[iVar28];
    *(char *)(pxVar23 + 5) = (char)piStack_98[iVar28];
    *(char *)(pxVar23 + 8) = (char)pxStack_90[iVar28];
    *(char *)(pxVar23 + 9) = (char)piStack_88[iVar28];
    pxVar23 = (xunknown2 *)((int8)pxVar23 + 1);
    if (iVar28 != 0) break;
    iVar28 = 1;
  }
  xVar40 = 0;
  if (*piVar43 != 0) {
    xVar40 = func_0x00011d253650(0,*pxVar46,0);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)(param_2 + 0x6f6) = xVar14;
  xVar40 = 0;
  if (*piVar43 != piVar43[1]) {
    xVar40 = func_0x00011d253650(*pxVar46,pxVar46[1]);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)((int8)param_2 + 0xded) = xVar14;
  xVar40 = 0;
  if (piVar43[1] != piVar43[2]) {
    xVar40 = func_0x00011d253650(pxVar46[1],pxVar46[2]);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)(param_2 + 0x6f7) = xVar14;
  xVar40 = 0;
  if (*piStack_98 != 0) {
    xVar40 = func_0x00011d253650(0,*pxVar41,0);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)(param_2 + 0x6fa) = xVar14;
  xVar40 = 0;
  if (*piStack_98 != piStack_98[1]) {
    xVar40 = func_0x00011d253650(*pxVar41,pxVar41[1]);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)((int8)param_2 + 0xdf5) = xVar14;
  xVar40 = 0;
  if (piStack_98[1] != piStack_98[2]) {
    xVar40 = func_0x00011d253650(pxVar41[1],pxVar41[2]);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)(param_2 + 0x6fb) = xVar14;
  xVar40 = 0;
  if (*piStack_88 != 0) {
    xVar40 = func_0x00011d253650(0,*pxStack_90,0);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)(param_2 + 0x6fe) = xVar14;
  xVar40 = 0;
  if (*piStack_88 != piStack_88[1]) {
    xVar40 = func_0x00011d253650(*pxStack_90,pxStack_90[1]);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)((int8)param_2 + 0xdfd) = xVar14;
  xVar40 = 0;
  if (piStack_88[1] != piStack_88[2]) {
    xVar40 = func_0x00011d253650(pxStack_90[1],pxStack_90[2]);
  }
  xVar14 = func_0x00011d252bb0(xVar40,1,4);
  *(xunknown1 *)(param_2 + 0x6ff) = xVar14;
  *(xunknown1 *)(param_2 + 0x700) = 1;
  iVar25 = func_0x00011ca3625c(param_2 + 0x702,0,0x34);
  iVar28 = iRam000000011d259cf8;
  uVar17 = *(uint4 *)(param_1 + 0xa74);
  if ((uVar17 & 0xfffffff7) == 0) {
    *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x148f6);
    *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x148f8);
  }
  else if (uVar17 < 0xb) {
    if (uVar17 < 9) {
      if (uVar17 == 5) {
        *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x1370c);
        *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x1370c);
      }
      else {
        if (uVar17 < 6) {
          if (uVar17 - 2 < 2) {
            *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x1376a);
            *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x1376a);
            goto code_r0x00011d257ac0;
          }
        }
        else if (uVar17 == 6) goto code_r0x00011d259594;
code_r0x00011d2595b0:
        *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x136ae);
        *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x136ae);
      }
    }
    else {
code_r0x00011d259594:
      *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x1351e);
      *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x1351e);
    }
  }
  else if (uVar17 < 0x10) {
    if (uVar17 < 0xd) {
      *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x1357c);
      *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x1357c);
    }
    else {
      *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x135f2);
      *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x135f2);
    }
  }
  else {
    if (0x11 < uVar17) goto code_r0x00011d2595b0;
    *(xunknown2 *)(iVar25 + 0x20) = *(xunknown2 *)(iRam000000011d259cf8 + 0x13650);
    *(xunknown2 *)(iVar25 + 0x22) = *(xunknown2 *)(iVar28 + 0x13650);
  }
code_r0x00011d257ac0:
  iVar28 = iRam000000011d259cf8;
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    param_2[0x71c] = *(xunknown2 *)(iRam000000011d259cf8 + 0x175e0);
    param_2[0x71f] = *(xunknown2 *)(iVar28 + 0x175e2);
    param_2[0x722] = *(xunknown2 *)(iVar28 + 0x175e4);
    param_2[0x725] = *(xunknown2 *)(iVar28 + 0x175e6);
    param_2[0x71d] = *(xunknown2 *)(iVar28 + 0x175e8);
    param_2[0x720] = *(xunknown2 *)(iVar28 + 0x175ea);
    param_2[0x723] = *(xunknown2 *)(iVar28 + 0x175ec);
    param_2[0x726] = *(xunknown2 *)(iVar28 + 0x175ee);
    if (param_1[0xa71] == '\0') {
      *(char *)(param_2 + 0x728) = (char)*(xunknown2 *)(iVar28 + 0x175f0);
      *(char *)((int8)param_2 + 0xe51) = (char)*(xunknown2 *)(iVar28 + 0x175f2);
    }
    else {
      *(char *)(param_2 + 0x728) = (char)*(xunknown2 *)(iVar28 + 0x1762e);
      *(char *)((int8)param_2 + 0xe51) = (char)*(xunknown2 *)(iVar28 + 0x17630);
    }
    iVar28 = iRam000000011d259cf8;
    uVar36 = *(uint2 *)(iRam000000011d259cf8 + 0x175f6);
    param_2[0x72a] = uVar36;
    param_2[0x72b] = *(xunknown2 *)(iVar28 + 0x17610);
    uVar16 = *(uint2 *)(iVar28 + 0x175fe);
    param_2[0x736] = uVar16;
    param_2[0x739] = *(xunknown2 *)(iVar28 + 0x17600);
    param_2[0x73c] = *(xunknown2 *)(iVar28 + 0x17602);
    param_2[0x73d] = *(xunknown2 *)(iVar28 + 0x17604);
    param_2[0x73e] = *(xunknown2 *)(iVar28 + 0x17606);
    param_2[0x737] = *(xunknown2 *)(iVar28 + 0x17618);
    param_2[0x73a] = *(xunknown2 *)(iVar28 + 0x1761a);
    param_2[0x73f] = *(xunknown2 *)(iVar28 + 0x1761c);
    param_2[0x740] = *(xunknown2 *)(iVar28 + 0x1761e);
    param_2[0x741] = *(xunknown2 *)(iVar28 + 0x17620);
    *(char *)((int8)param_2 + 0xe53) = (char)*(xunknown2 *)(iVar28 + 0x175f4);
    param_2[0x751] = *(xunknown2 *)(iVar28 + 0x1762a);
    param_2[0x752] = *(xunknown2 *)(iVar28 + 0x1762c);
    puVar24 = puRam000000011d259cd8;
    puVar42 = puRam000000011d259ce0;
    puVar44 = puRam000000011d259ce8;
    puVar47 = puRam000000011d259cf0;
  }
  else {
    if (param_1[9] == '\0') {
      if (param_1[10] == '\0' && *(uint4 *)(param_1 + 0xa74) - 1 < 5) {
        *(char *)(param_2 + 0x728) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13b92);
        *(char *)((int8)param_2 + 0xe51) = (char)*(xunknown2 *)(iVar28 + 0x13b94);
      }
      else {
        *(char *)(param_2 + 0x728) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13b50);
        *(char *)((int8)param_2 + 0xe51) = (char)*(xunknown2 *)(iVar28 + 0x13b52);
      }
    }
    else {
      *(char *)(param_2 + 0x728) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13b8e);
      *(char *)((int8)param_2 + 0xe51) = (char)*(xunknown2 *)(iVar28 + 0x13b90);
    }
    iVar28 = iRam000000011d259cf8;
    param_2[0x71c] = *(xunknown2 *)(iRam000000011d259cf8 + 0x13b40);
    param_2[0x71f] = *(xunknown2 *)(iVar28 + 0x13b42);
    param_2[0x722] = *(xunknown2 *)(iVar28 + 0x13b44);
    param_2[0x725] = *(xunknown2 *)(iVar28 + 0x13b46);
    param_2[0x71d] = *(xunknown2 *)(iVar28 + 0x13b48);
    param_2[0x720] = *(xunknown2 *)(iVar28 + 0x13b4a);
    param_2[0x723] = *(xunknown2 *)(iVar28 + 0x13b4c);
    param_2[0x726] = *(xunknown2 *)(iVar28 + 0x13b4e);
    uVar36 = *(uint2 *)(iVar28 + 0x13b56);
    param_2[0x72a] = uVar36;
    param_2[0x72b] = *(xunknown2 *)(iVar28 + 0x13b70);
    uVar16 = *(uint2 *)(iVar28 + 0x13b5e);
    param_2[0x736] = uVar16;
    param_2[0x739] = *(xunknown2 *)(iVar28 + 0x13b60);
    param_2[0x73c] = *(xunknown2 *)(iVar28 + 0x13b62);
    param_2[0x73d] = *(xunknown2 *)(iVar28 + 0x13b64);
    param_2[0x73e] = *(xunknown2 *)(iVar28 + 0x13b66);
    param_2[0x737] = *(xunknown2 *)(iVar28 + 0x13b78);
    param_2[0x73a] = *(xunknown2 *)(iVar28 + 0x13b7a);
    param_2[0x73f] = *(xunknown2 *)(iVar28 + 0x13b7c);
    param_2[0x740] = *(xunknown2 *)(iVar28 + 0x13b7e);
    param_2[0x741] = *(xunknown2 *)(iVar28 + 0x13b80);
    *(char *)((int8)param_2 + 0xe53) = (char)*(xunknown2 *)(iVar28 + 0x13b54);
    param_2[0x751] = *(xunknown2 *)(iVar28 + 0x13b8a);
    param_2[0x752] = *(xunknown2 *)(iVar28 + 0x13b8c);
    puVar24 = puRam000000011d259cb8;
    puVar42 = puRam000000011d259cc0;
    puVar44 = puRam000000011d259cc8;
    puVar47 = puRam000000011d259cd0;
  }
  param_2[0x733] = puVar47[1];
  param_2[0x734] = puVar44[1];
  param_2[0x74b] = *puVar42;
  param_2[0x74c] = puVar42[2];
  param_2[0x74d] = *puVar24;
  param_2[0x74e] = puVar24[2];
  if ((uint4)uVar16 == (uint4)uVar36) {
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar15 = 0;
code_r0x00011d257cc4:
    param_2[0x72d] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x72a];
    uVar17 = (uint4)(uint2)param_2[0x739];
    if (param_2[0x72a] != param_2[0x739]) goto code_r0x00011d257cd8;
code_r0x00011d258ae4:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar15 = 0;
code_r0x00011d257d88:
    param_2[0x72e] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x737];
    uVar17 = (uint4)(uint2)param_2[0x72b];
    if (param_2[0x737] != param_2[0x72b]) goto code_r0x00011d257d9c;
code_r0x00011d258934:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    param_2[0x72f] = 0;
    uVar17 = (uint4)(uint2)param_2[0x73a];
    uVar27 = (uint4)(uint2)param_2[0x72b];
    if (uVar27 == uVar17) goto code_r0x00011d25898c;
code_r0x00011d257e60:
    if ((uint4)puVar44[1] == (uint4)puVar44[2]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d258be8:
      func_0x00011d3c1460(1);
      xVar15 = 0xfff;
    }
    else {
      uVar17 = uVar17 - uVar27;
      iVar39 = (uint4)puVar44[2] - (uint4)puVar44[1];
      if (iVar39 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)-iVar39;
        if ((int8)uVar26 < 0) {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(uVar29 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(((uint4)-iVar39 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((int8)(uVar26 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((uVar26 + (int8)(iVar39 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar31 == 0x7fffffff) goto code_r0x00011d258be8;
      func_0x00011d3c1460(iVar31 < 0x3ffc01);
      xVar15 = 0xf000;
      if (-0x400000 < iVar31) {
        if (0x3ffc00 < iVar31) {
          iVar31 = 0x3ffc00;
        }
        xVar15 = (xunknown2)(((uint8)(iVar31 + 0x200) << 0x26) >> 0x30);
      }
    }
    param_2[0x730] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x73c];
    uVar17 = (uint4)(uint2)param_2[0x73d];
    if (param_2[0x73c] != param_2[0x73d]) goto code_r0x00011d257f14;
code_r0x00011d2589e4:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    param_2[0x745] = 0;
    uVar17 = (uint4)(uint2)param_2[0x73e];
    uVar27 = (uint4)(uint2)param_2[0x73d];
    if (uVar27 == uVar17) goto code_r0x00011d258a3c;
code_r0x00011d257fd0:
    if ((uint4)puVar42[2] * 0x400 == (uint4)puVar42[3] * 0x400) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar17 = uVar17 - uVar27;
      uVar27 = (uint4)puVar42[3] * 0x400 + (uint4)puVar42[2] * -0x400;
      if ((int4)uVar27 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)(int4)-uVar27;
        if ((int8)uVar26 < 0) {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)(uVar29 - (int8)(int4)((1 - uVar27 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)((-uVar27 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)(int4)uVar27;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((int8)(uVar26 - (int8)(int4)((uVar27 >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((uVar26 + (int8)((int4)uVar27 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar39 != 0x7fffffff) {
        func_0x00011d3c1460(iVar39 < 0x1fe01);
        xVar15 = 0xff00;
        if (-0x20000 < iVar39) {
          if (0x1fe00 < iVar39) {
            iVar39 = 0x1fe00;
          }
          xVar15 = (xunknown2)(((uint8)(iVar39 + 0x100) << 0x27) >> 0x30);
        }
        goto code_r0x00011d258074;
      }
    }
    func_0x00011d3c1460(1);
    param_2[0x746] = 0xff;
    uVar17 = (uint4)(uint2)param_2[0x740];
    uVar27 = (uint4)(uint2)param_2[0x73f];
    if (uVar27 == uVar17) goto code_r0x00011d258894;
code_r0x00011d258088:
    if ((uint4)*puVar24 * 0x400 != (uint4)puVar24[1] * 0x400) {
      uVar17 = uVar17 - uVar27;
      uVar27 = (uint4)puVar24[1] * 0x400 + (uint4)*puVar24 * -0x400;
      if ((int4)uVar27 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)(int4)-uVar27;
        if ((int8)uVar26 < 0) {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)(uVar29 - (int8)(int4)((1 - uVar27 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)((-uVar27 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)(int4)uVar27;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((int8)(uVar26 - (int8)(int4)((uVar27 >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((uVar26 + (int8)((int4)uVar27 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar39 == 0x7fffffff) goto code_r0x00011d2587c8;
      func_0x00011d3c1460(iVar39 < 0x1fe01);
      xVar15 = 0xff00;
      if (-0x20000 < iVar39) {
        if (0x1fe00 < iVar39) {
          iVar39 = 0x1fe00;
        }
        xVar15 = (xunknown2)(((uint8)(iVar39 + 0x100) << 0x27) >> 0x30);
      }
      goto code_r0x00011d25812c;
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
code_r0x00011d2587c8:
    func_0x00011d3c1460(1);
    param_2[0x747] = 0xff;
    uVar17 = (uint4)(uint2)param_2[0x741];
    uVar27 = (uint4)(uint2)param_2[0x740];
    if (uVar27 == uVar17) goto code_r0x00011d2587f4;
code_r0x00011d258140:
    if ((uint4)puVar24[2] * 0x400 == (uint4)puVar24[3] * 0x400) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar17 = uVar17 - uVar27;
      uVar27 = (uint4)puVar24[3] * 0x400 + (uint4)puVar24[2] * -0x400;
      if ((int4)uVar27 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)(int4)-uVar27;
        if ((int8)uVar26 < 0) {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)(uVar29 - (int8)(int4)((1 - uVar27 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)((-uVar27 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)(int4)uVar27;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((int8)(uVar26 - (int8)(int4)((uVar27 >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((uVar26 + (int8)((int4)uVar27 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar39 != 0x7fffffff) {
        func_0x00011d3c1460(iVar39 < 0x1fe01);
        xVar15 = 0xff00;
        if (-0x20000 < iVar39) {
          if (0x1fe00 < iVar39) {
            iVar39 = 0x1fe00;
          }
          xVar15 = (xunknown2)(((uint8)(iVar39 + 0x100) << 0x27) >> 0x30);
        }
        goto code_r0x00011d2581e4;
      }
    }
    func_0x00011d3c1460(1);
    param_2[0x748] = 0xff;
    *(xunknown1 *)(param_2 + 0x729) = 0;
    iVar1 = *(int2 *)(param_1 + 0x1fa);
    uVar17 = *(uint4 *)(param_1 + 0xa74);
  }
  else {
    if ((uint4)*puVar47 == (uint4)puVar47[1]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
    }
    else {
      uVar17 = (uint4)uVar36 - (uint4)uVar16;
      iVar39 = (uint4)puVar47[1] - (uint4)*puVar47;
      if (iVar39 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)-iVar39;
        if ((int8)uVar26 < 0) {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(uVar29 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(((uint4)-iVar39 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((int8)(uVar26 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((uVar26 + (int8)(iVar39 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar31 != 0x7fffffff) {
        func_0x00011d3c1460(iVar31 < 0x3ffc01);
        xVar15 = 0xf000;
        if (-0x400000 < iVar31) {
          if (0x3ffc00 < iVar31) {
            iVar31 = 0x3ffc00;
          }
          xVar15 = (xunknown2)(((uint8)(iVar31 + 0x200) << 0x26) >> 0x30);
        }
        goto code_r0x00011d257cc4;
      }
    }
    func_0x00011d3c1460(1);
    param_2[0x72d] = 0xfff;
    uVar17 = (uint4)(uint2)param_2[0x739];
    uVar27 = (uint4)(uint2)param_2[0x72a];
    if (uVar27 == uVar17) goto code_r0x00011d258ae4;
code_r0x00011d257cd8:
    if ((uint4)puVar47[1] != (uint4)puVar47[2]) {
      uVar17 = uVar17 - uVar27;
      iVar39 = (uint4)puVar47[2] - (uint4)puVar47[1];
      if (iVar39 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)-iVar39;
        if ((int8)uVar26 < 0) {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(uVar29 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(((uint4)-iVar39 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((int8)(uVar26 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((uVar26 + (int8)(iVar39 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar31 == 0x7fffffff) goto code_r0x00011d258908;
      func_0x00011d3c1460(iVar31 < 0x3ffc01);
      xVar15 = 0xf000;
      if (-0x400000 < iVar31) {
        if (0x3ffc00 < iVar31) {
          iVar31 = 0x3ffc00;
        }
        xVar15 = (xunknown2)(((uint8)(iVar31 + 0x200) << 0x26) >> 0x30);
      }
      goto code_r0x00011d257d88;
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
code_r0x00011d258908:
    func_0x00011d3c1460(1);
    param_2[0x72e] = 0xfff;
    uVar17 = (uint4)(uint2)param_2[0x72b];
    uVar27 = (uint4)(uint2)param_2[0x737];
    if (uVar27 == uVar17) goto code_r0x00011d258934;
code_r0x00011d257d9c:
    if ((uint4)*puVar44 == (uint4)puVar44[1]) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d258ba0:
      func_0x00011d3c1460(1);
      xVar15 = 0xfff;
    }
    else {
      uVar17 = uVar17 - uVar27;
      iVar39 = (uint4)puVar44[1] - (uint4)*puVar44;
      if (iVar39 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)-iVar39;
        if ((int8)uVar26 < 0) {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(uVar29 - (int8)(int4)((1U - iVar39 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar31 = 0;
          if (iVar28 != 0) {
            iVar31 = (int4)((int8)(((uint4)-iVar39 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)iVar39;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((int8)(uVar26 - (int8)(int4)((iVar39 + 1U >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar31 = 0;
          if (uVar29 != 0) {
            iVar31 = (int4)((uVar26 + (int8)(iVar39 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar31 == 0x7fffffff) goto code_r0x00011d258ba0;
      func_0x00011d3c1460(iVar31 < 0x3ffc01);
      xVar15 = 0xf000;
      if (-0x400000 < iVar31) {
        if (0x3ffc00 < iVar31) {
          iVar31 = 0x3ffc00;
        }
        xVar15 = (xunknown2)(((uint8)(iVar31 + 0x200) << 0x26) >> 0x30);
      }
    }
    param_2[0x72f] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x72b];
    uVar17 = (uint4)(uint2)param_2[0x73a];
    if (param_2[0x72b] != param_2[0x73a]) goto code_r0x00011d257e60;
code_r0x00011d25898c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    param_2[0x730] = 0;
    uVar17 = (uint4)(uint2)param_2[0x73d];
    uVar27 = (uint4)(uint2)param_2[0x73c];
    if (uVar27 == uVar17) goto code_r0x00011d2589e4;
code_r0x00011d257f14:
    if ((uint4)*puVar42 * 0x400 == (uint4)puVar42[1] * 0x400) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d258b58:
      func_0x00011d3c1460(1);
      xVar15 = 0xff;
    }
    else {
      uVar17 = uVar17 - uVar27;
      uVar27 = (uint4)puVar42[1] * 0x400 + (uint4)*puVar42 * -0x400;
      if ((int4)uVar27 < 1) {
        uVar26 = -(uint8)(-uVar17 >> 0x1f);
        uVar29 = uVar26 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar28 = (int8)(int4)-uVar27;
        if ((int8)uVar26 < 0) {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)(uVar29 - (int8)(int4)((1 - uVar27 >> 1) - 1)) / iVar28);
          }
        }
        else {
          iVar39 = 0;
          if (iVar28 != 0) {
            iVar39 = (int4)((int8)((-uVar27 >> 1) + uVar29) / iVar28);
          }
        }
      }
      else {
        uVar26 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar29 = (uint8)(int4)uVar27;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((int8)(uVar26 - (int8)(int4)((uVar27 >> 1) - 1)) / (int8)uVar29);
          }
        }
        else {
          iVar39 = 0;
          if (uVar29 != 0) {
            iVar39 = (int4)((uVar26 + (int8)((int4)uVar27 >> 1)) / uVar29);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar39 == 0x7fffffff) goto code_r0x00011d258b58;
      func_0x00011d3c1460(iVar39 < 0x1fe01);
      xVar15 = 0xff00;
      if (-0x20000 < iVar39) {
        if (0x1fe00 < iVar39) {
          iVar39 = 0x1fe00;
        }
        xVar15 = (xunknown2)(((uint8)(iVar39 + 0x100) << 0x27) >> 0x30);
      }
    }
    param_2[0x745] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x73d];
    uVar17 = (uint4)(uint2)param_2[0x73e];
    if (param_2[0x73d] != param_2[0x73e]) goto code_r0x00011d257fd0;
code_r0x00011d258a3c:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar15 = 0;
code_r0x00011d258074:
    param_2[0x746] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x73f];
    uVar17 = (uint4)(uint2)param_2[0x740];
    if (param_2[0x73f] != param_2[0x740]) goto code_r0x00011d258088;
code_r0x00011d258894:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar15 = 0;
code_r0x00011d25812c:
    param_2[0x747] = xVar15;
    uVar27 = (uint4)(uint2)param_2[0x740];
    uVar17 = (uint4)(uint2)param_2[0x741];
    if (param_2[0x740] != param_2[0x741]) goto code_r0x00011d258140;
code_r0x00011d2587f4:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    xVar15 = 0;
code_r0x00011d2581e4:
    param_2[0x748] = xVar15;
    *(xunknown1 *)(param_2 + 0x729) = 0;
    iVar1 = *(int2 *)(param_1 + 0x1fa);
    uVar17 = *(uint4 *)(param_1 + 0xa74);
  }
  iVar28 = (int8)iVar1;
  if ((uVar17 & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d259da8,7,iVar28,puStack_a0);
    *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x14882);
    goto code_r0x00011d258248;
  }
  if (uVar17 < 0xb) {
    if (8 < uVar17) {
code_r0x00011d259310:
      func_0x00011d2629b0(xRam000000011d259dc8,5,iVar28,puStack_a0);
      *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x134c2);
      goto code_r0x00011d258248;
    }
    if (uVar17 == 5) {
      func_0x00011d2629b0(xRam000000011d259dd8,5,iVar28,puStack_a0);
      *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x136b0);
      goto code_r0x00011d258248;
    }
    if (uVar17 < 6) {
      if (uVar17 - 2 < 2) {
        func_0x00011d2629b0(xRam000000011d259dd0,5,iVar28,puStack_a0);
        *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x1370e);
        goto code_r0x00011d258248;
      }
    }
    else if (uVar17 == 6) goto code_r0x00011d259310;
  }
  else {
    if (uVar17 < 0x10) {
      if (uVar17 < 0xd) {
        func_0x00011d2629b0(xRam000000011d259db0,5,iVar28,puStack_a0);
        *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13520);
      }
      else {
        func_0x00011d2629b0(xRam000000011d259db8,5,iVar28,puStack_a0);
        *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13596);
      }
      goto code_r0x00011d258248;
    }
    if (uVar17 < 0x12) {
      func_0x00011d2629b0(xRam000000011d259dc0,5,iVar28,puStack_a0);
      *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x135f4);
      goto code_r0x00011d258248;
    }
  }
  func_0x00011d2629b0(xRam000000011d259de0,5,iVar28,puStack_a0);
  *(char *)(param_2 + 0x753) = (char)*(xunknown2 *)(iRam000000011d259cf8 + 0x13652);
code_r0x00011d258248:
  param_2[0x754] =
       (int2)((uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f);
  *(char *)(param_2 + 0x755) =
       (char)((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f);
  return;
}
