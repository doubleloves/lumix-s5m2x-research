
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A27600(uint2 param_1)

{
  int4 iVar1;
  int4 iVar2;
  int2 iVar3;
  int2 iVar4;
  int2 iVar5;
  char cVar6;
  uint4 uVar7;
  int4 iVar8;
  uint4 uVar9;
  int4 iVar10;
  uint4 uVar11;
  uint4 uVar12;
  code *pcVar13;
  int4 iVar14;
  int8 iVar15;
  int8 iVar16;
  int4 iVar17;
  xunknown8 xVar18;
  int4 iVar19;
  int8 iVar20;
  int8 iVar21;
  int8 iVar22;
  uint4 uVar23;
  uint4 *puVar24;
  uint8 uVar25;
  int4 iStack_8;
  uint4 uStack_4;
  
  iVar10 = (int4)(int2)param_1;
  if ((((*puRam000000011d45ea48 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) &&
     (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
    iVar20 = iRam000000011d45ea58 + (int8)iVar10 * 0x2d0;
    (*pcVar13)(xRam000000011d45ea70,xRam000000011d45ea68,0xbbd,xRam000000011d45ea60,*(xunknown4 *)(iVar20 + 0x7c),
               *(xunknown4 *)(iVar20 + 0x130),*(xunknown4 *)(iVar20 + 0x134));
  }
  iVar22 = (int8)iVar10;
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  if (1 < *(int4 *)(iVar20 + 0x7c) - 4U) {
    return 0;
  }
  if (*(int4 *)(iVar20 + 0x134) != *(int4 *)(iVar20 + 0x130)) goto code_r0x00011d45d684;
  uVar7 = func_0x00011d45b950(iVar10);
  puVar24 = puRam000000011d45ea48;
  uVar9 = *puRam000000011d45ea48;
  if (((uVar9 >> 0xf & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) {
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      (*pcVar13)(xRam000000011d45ea80,xRam000000011d45ea78,0x520,xRam000000011d45ea60,*(xunknown4 *)(iVar20 + 0x24),
                 (int8)*(int2 *)(iVar20 + 4));
    }
    uVar9 = *puVar24;
  }
  uVar9 = uVar9 & 8;
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  if ((*(uint4 *)(iVar20 + 0x24) >> 1 & 1) == 0) {
    if (((uVar9 != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d45ea88,xRam000000011d45ea78,0x524,xRam000000011d45ea60,(int8)*(int2 *)(iVar20 + 4));
    }
    puVar24 = puRam000000011d45ea90;
    iVar20 = iRam000000011d45ea58;
    iVar15 = iRam000000011d45ea58 + iVar22 * 0x2d0;
    iVar21 = *(int8 *)(iVar15 + 0x28);
    puRam000000011d45ea90[0xe] = *(uint4 *)(iVar21 + 0x2c);
    puVar24[0x15] = *(uint4 *)(iVar21 + 0x34);
    *(xunknown1 *)(puVar24 + 0x16) = *(xunknown1 *)(iVar21 + 0x38);
    *(xunknown1 *)((int8)puVar24 + 0x59) = *(xunknown1 *)(iVar21 + 0x39);
    *(xunknown1 *)((int8)puVar24 + 0x5a) = *(xunknown1 *)(iVar21 + 0x3a);
    puVar24[0x1c] = *(uint4 *)(iVar21 + 0x44);
    *(xunknown1 *)(puVar24 + 0x1d) = *(xunknown1 *)(iVar21 + 0x48);
    *(xunknown1 *)((int8)puVar24 + 0x75) = *(xunknown1 *)(iVar21 + 0x49);
    *(xunknown1 *)((int8)puVar24 + 0x76) = *(xunknown1 *)(iVar21 + 0x4a);
    puVar24[0x22] = *(uint4 *)(iVar21 + 0x54);
    puVar24[0x23] = *(uint4 *)(iVar21 + 0x58);
    puVar24[0x24] = *(uint4 *)(iVar21 + 0x5c);
    puVar24[0x25] = *(uint4 *)(iVar21 + 0x60);
    puVar24[0x26] = *(uint4 *)(iVar21 + 100);
    puVar24[0x27] = *(uint4 *)(iVar21 + 0x68);
    iVar3 = *(int2 *)(iVar15 + 0x5a);
    if ((iVar3 != -1) && (*(int4 *)(iVar20 + (int8)(int4)iVar3 * 0x2d0) == 1)) {
      puVar24[0x28] = *(uint4 *)(iVar21 + 0x6c);
      *(xunknown1 *)(puVar24 + 0x29) = *(xunknown1 *)(iVar21 + 0x70);
      *(xunknown1 *)((int8)puVar24 + 0xa5) = *(xunknown1 *)(iVar21 + 0x71);
      *(xunknown1 *)((int8)puVar24 + 0xa6) = *(xunknown1 *)(iVar21 + 0x72);
    }
    puVar24 = puRam000000011d45ea90;
    *(xunknown1 *)((int8)puRam000000011d45ea90 + 0x5b) = *(xunknown1 *)(iVar21 + 0x3b);
    *(xunknown1 *)(puVar24 + 0x17) = *(xunknown1 *)(iVar21 + 0x3c);
    *(xunknown1 *)((int8)puVar24 + 0x5d) = *(xunknown1 *)(iVar21 + 0x3d);
    *(xunknown2 *)((int8)puVar24 + 0x5e) = *(xunknown2 *)(iVar21 + 0x3e);
    *(xunknown1 *)((int8)puVar24 + 0x77) = *(xunknown1 *)(iVar21 + 0x4b);
    *(xunknown1 *)(puVar24 + 0x1e) = *(xunknown1 *)(iVar21 + 0x4c);
    *(xunknown1 *)((int8)puVar24 + 0x79) = *(xunknown1 *)(iVar21 + 0x4d);
    *(xunknown2 *)((int8)puVar24 + 0x7a) = *(xunknown2 *)(iVar21 + 0x4e);
    puVar24[0x12] = *(uint4 *)(iVar21 + 0x30);
    puVar24[0x19] = *(uint4 *)(iVar21 + 0x40);
    puVar24[0x1f] = *(uint4 *)(iVar21 + 0x50);
    puVar24[0x2a] = *(uint4 *)(iVar21 + 0x74);
    puVar24[0x2f] = *(uint4 *)(iVar21 + 0x78);
    puVar24[0x30] = *(uint4 *)(iVar21 + 0x7c);
    *(xunknown2 *)(puVar24 + 0x31) = *(xunknown2 *)(iVar21 + 0x80);
    *(xunknown1 *)((int8)puVar24 + 0xc6) = *(xunknown1 *)(iVar21 + 0x82);
    *(xunknown1 *)((int8)puVar24 + 199) = *(xunknown1 *)(iVar21 + 0x83);
    *(xunknown1 *)(puVar24 + 0x32) = *(xunknown1 *)(iVar21 + 0x84);
    iVar20 = iRam000000011d45ea58;
    iVar15 = iRam000000011d45ea58 + iVar22 * 0x2d0;
    puVar24[0x33] = *(uint4 *)(iVar21 + 0x88);
    puVar24[0x38] = *(uint4 *)(iVar21 + 0x8c);
    puVar24[0x39] = *(uint4 *)(iVar21 + 0x90);
    *(xunknown2 *)(puVar24 + 0x3a) = *(xunknown2 *)(iVar21 + 0x94);
    *(xunknown1 *)((int8)puVar24 + 0xea) = *(xunknown1 *)(iVar21 + 0x96);
    *(xunknown1 *)((int8)puVar24 + 0xeb) = *(xunknown1 *)(iVar21 + 0x97);
    *(xunknown1 *)(puVar24 + 0x3b) = *(xunknown1 *)(iVar21 + 0x98);
    uVar9 = *(uint4 *)(iVar15 + 0x8c);
    *puVar24 = uVar9;
    puVar24[1] = *(uint4 *)(iVar15 + 0x90);
    iVar4 = *(int2 *)(iVar15 + 0x52);
    iVar8 = (int4)iVar4;
    if ((iVar4 == -1) || (iVar16 = (int8)(int4)iVar4, *(int4 *)(iVar20 + iVar16 * 0x2d0) != 1)) {
      puRam000000011d45ea90[0x11] = 1;
      iVar5 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x54);
      iVar17 = (int4)iVar5;
      if (iVar5 != -1) goto code_r0x00011d45d9cc;
      iVar16 = (int8)iVar8;
      if (iVar8 != -1) goto code_r0x00011d45e08c;
code_r0x00011d45da0c:
      puRam000000011d45ea90[0x18] = 1;
    }
    else {
      puVar24[0x11] = 0;
      iVar17 = (int4)*(int2 *)(iVar15 + 0x54);
      if (iVar17 == -1) {
code_r0x00011d45e08c:
        iVar14 = *(int4 *)(iRam000000011d45ea58 + iVar16 * 0x2d0);
joined_r0x00011d45da08:
        if (iVar14 != 3) goto code_r0x00011d45da0c;
      }
      else {
code_r0x00011d45d9cc:
        iVar14 = *(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0);
        if ((iVar14 != 1) && ((iVar8 == -1 || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar8 * 0x2d0) != 3))))
        goto joined_r0x00011d45da08;
      }
      puRam000000011d45ea90[0x18] = 0;
    }
    iVar14 = (int4)iVar4;
    if (iVar14 == -1) {
      if (iVar17 != -1) {
code_r0x00011d45e3b4:
        if (*(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0) == 5) goto code_r0x00011d45e0b0;
        if (iVar14 != -1) goto code_r0x00011d45da44;
code_r0x00011d45da6c:
        if (*(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0) - 3U < 2) {
          puRam000000011d45ea90[2] = 3;
        }
      }
    }
    else if (*(int4 *)(iRam000000011d45ea58 + (int8)iVar14 * 0x2d0) == 5) {
code_r0x00011d45e0b0:
      puRam000000011d45ea90[2] = 0;
    }
    else {
      if (iVar17 != -1) goto code_r0x00011d45e3b4;
code_r0x00011d45da44:
      if (*(int4 *)(iRam000000011d45ea58 + (int8)iVar14 * 0x2d0) - 3U < 2) {
        puRam000000011d45ea90[2] = 2;
      }
      else if (iVar17 != -1) goto code_r0x00011d45da6c;
    }
    puVar24 = puRam000000011d45ea90;
    puRam000000011d45ea90[3] = *(uint4 *)(iVar21 + 4);
    puVar24[4] = *(uint4 *)(iVar21 + 8);
    puVar24[5] = *(uint4 *)(iVar21 + 0xc);
    *(xunknown1 *)(puVar24 + 6) = *(xunknown1 *)(iVar21 + 0x10);
    *(xunknown1 *)((int8)puVar24 + 0x1a) = *(xunknown1 *)(iVar21 + 0x12);
    *(xunknown1 *)((int8)puVar24 + 0x19) = *(xunknown1 *)(iVar21 + 0x11);
    *(xunknown1 *)((int8)puVar24 + 0x1b) = *(xunknown1 *)(iVar21 + 0x13);
    *(xunknown1 *)((int8)puVar24 + 0x1d) = *(xunknown1 *)(iVar21 + 0x15);
    *(xunknown1 *)(puVar24 + 7) = *(xunknown1 *)(iVar21 + 0x14);
    *(xunknown1 *)((int8)puVar24 + 0x1e) = *(xunknown1 *)(iVar21 + 0x16);
    *(xunknown1 *)(puVar24 + 8) = *(xunknown1 *)(iVar21 + 0x18);
    *(xunknown1 *)((int8)puVar24 + 0x1f) = *(xunknown1 *)(iVar21 + 0x17);
    *(xunknown1 *)((int8)puVar24 + 0x21) = *(xunknown1 *)(iVar21 + 0x19);
    *(xunknown1 *)((int8)puVar24 + 0x23) = *(xunknown1 *)(iVar21 + 0x1b);
    *(xunknown1 *)((int8)puVar24 + 0x22) = *(xunknown1 *)(iVar21 + 0x1a);
    *(xunknown1 *)(puVar24 + 9) = *(xunknown1 *)(iVar21 + 0x1c);
    *(xunknown1 *)((int8)puVar24 + 0x26) = *(xunknown1 *)(iVar21 + 0x1e);
    *(xunknown1 *)((int8)puVar24 + 0x25) = *(xunknown1 *)(iVar21 + 0x1d);
    *(xunknown1 *)((int8)puVar24 + 0x27) = *(xunknown1 *)(iVar21 + 0x1f);
    *(xunknown1 *)((int8)puVar24 + 0x29) = *(xunknown1 *)(iVar21 + 0x21);
    *(xunknown1 *)(puVar24 + 10) = *(xunknown1 *)(iVar21 + 0x20);
    puVar24 = puRam000000011d45ea90;
    iVar19 = (int4)iVar3;
    if (iVar14 == -1) {
      if (iVar17 != -1) {
        iVar2 = *(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0);
        if (iVar2 != 5) goto joined_r0x00011d45e418;
        goto code_r0x00011d45db84;
      }
code_r0x00011d45e424:
      iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x5c);
      if (((iVar3 != -1) && (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) == 7)) ||
         ((iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x5e), iVar3 != -1 &&
          (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) == 9)))) goto code_r0x00011d45db84;
      if (((iVar14 == -1) || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar14 * 0x2d0) != 1 || iVar17 == -1)) ||
         (*(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0) != 1 || iVar19 == -1)) goto code_r0x00011d45db8c;
      if (*(int4 *)(iRam000000011d45ea58 + (int8)iVar19 * 0x2d0) != 1) {
        *(xunknown1 *)(puRam000000011d45ea90 + 0xc) = *(xunknown1 *)(iVar21 + 0x24);
        *(xunknown1 *)((int8)puVar24 + 0x31) = *(xunknown1 *)(iVar21 + 0x25);
        goto code_r0x00011d45dbac;
      }
      if (uVar9 < 0x1519) {
        puRam000000011d45ea90[0xb] = 0;
      }
      else {
        puRam000000011d45ea90[0xb] = 1;
      }
      puVar24 = puRam000000011d45ea90;
      *(xunknown1 *)(puRam000000011d45ea90 + 0xc) = *(xunknown1 *)(iVar21 + 0x24);
      *(xunknown1 *)((int8)puVar24 + 0x31) = *(xunknown1 *)(iVar21 + 0x25);
code_r0x00011d45e290:
      puVar24 = puRam000000011d45ea90;
      *(xunknown1 *)((int8)puRam000000011d45ea90 + 0x32) = *(xunknown1 *)(iVar21 + 0x26);
      *(xunknown1 *)((int8)puVar24 + 0x33) = *(xunknown1 *)(iVar21 + 0x27);
      *(xunknown1 *)(puVar24 + 0xd) = *(xunknown1 *)(iVar21 + 0x28);
      *(xunknown1 *)(puVar24 + 0xf) = 0;
      if (*(char *)(iRam000000011d45ea58 + (int8)iVar19 * 0x2d0 + 0xc) != '\x01') {
        *(xunknown1 *)(puVar24 + 0xf) = 1;
      }
    }
    else {
      iVar1 = *(int4 *)(iRam000000011d45ea58 + (int8)iVar14 * 0x2d0);
      if (iVar1 != 5) {
        iVar2 = iVar1;
        if (iVar17 == -1) {
joined_r0x00011d45e418:
          if (iVar2 != 3) goto joined_r0x00011d45e6d0;
        }
        else {
          iVar2 = *(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0);
          if ((((iVar2 != 5) && (iVar1 != 3)) && (iVar2 != 3)) && (iVar1 != 4)) {
joined_r0x00011d45e6d0:
            if (iVar2 != 4) goto code_r0x00011d45e424;
          }
        }
      }
code_r0x00011d45db84:
      puRam000000011d45ea90[0xb] = 0;
code_r0x00011d45db8c:
      puVar24 = puRam000000011d45ea90;
      *(xunknown1 *)(puRam000000011d45ea90 + 0xc) = *(xunknown1 *)(iVar21 + 0x24);
      *(xunknown1 *)((int8)puVar24 + 0x31) = *(xunknown1 *)(iVar21 + 0x25);
      if (iVar19 == -1) {
        *(xunknown1 *)(puVar24 + 0xd) = *(xunknown1 *)(iVar21 + 0x28);
        *(xunknown1 *)(puVar24 + 0xf) = 0;
      }
      else {
code_r0x00011d45dbac:
        puVar24 = puRam000000011d45ea90;
        if (*(int4 *)(iRam000000011d45ea58 + (int8)iVar19 * 0x2d0) == 1) goto code_r0x00011d45e290;
        *(xunknown1 *)(puRam000000011d45ea90 + 0xd) = *(xunknown1 *)(iVar21 + 0x28);
        *(xunknown1 *)(puVar24 + 0xf) = 0;
      }
    }
    iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x5e);
    if ((iVar3 == -1) || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) != 9)) {
      iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x5c);
      if ((iVar3 == -1) || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) != 7)) {
        puRam000000011d45ea90[0x10] = 0;
      }
      else {
        puRam000000011d45ea90[0x10] = 2;
      }
    }
    else {
      puRam000000011d45ea90[0x10] = 1;
    }
    puVar24 = puRam000000011d45ea90;
    if (((iVar8 == -1) || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar8 * 0x2d0) != 1)) &&
       ((iVar17 == -1 || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar17 * 0x2d0) != 1)))) {
      puRam000000011d45ea90[0x13] = 0;
      puVar24[0x14] = 0;
      puVar24[0x1a] = 0;
      puVar24[0x1b] = 0;
code_r0x00011d45dc80:
      iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
      iVar3 = *(int2 *)(iVar20 + 0x5a);
      if ((iVar3 == -1) || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) != 1)) {
        iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x5c);
        if (((iVar3 == -1) || (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) != 7)) &&
           ((iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x5e), iVar3 == -1 ||
            (*(int4 *)(iRam000000011d45ea58 + (int8)iVar3 * 0x2d0) != 9)))) {
          if (((*puRam000000011d45ea48 & 1) != 0) &&
             (((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0 &&
              (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)))) {
            (*pcVar13)(xRam000000011d45eab0,0x6f6,xRam000000011d45eaa0,xRam000000011d45ea98,0x6f6,xRam000000011d45ea60
                       ,(int8)*(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4));
          }
          goto code_r0x00011d45dd60;
        }
code_r0x00011d45e390:
        puRam000000011d45ea90[0x20] = 3;
      }
      else {
        uVar23 = *(uint4 *)(iVar20 + 300);
        uVar9 = uVar23 & 0xff0ffeff;
        if ((uVar9 - 0x214 & 0xffffffef) == 0) {
          puRam000000011d45ea90[0x20] = 0;
        }
        else if ((uVar9 == 0x21214 || uVar9 == 0x51214) || ((uVar23 & 0xff0fffff) == 0x21224 || uVar9 == 0x51224)) {
          puRam000000011d45ea90[0x20] = 1;
        }
        else {
          if ((uVar9 - 0x12214 & 0xffffffef) != 0) {
            if (((((uVar9 - 0x2214 & 0xffffffef) == 0 || (uVar23 & 0xff0fdeff) == 0x1214) || (uVar9 == 0x4214)) ||
                ((uVar23 & 0xff0fdeff) == 0x1224)) || ((uVar23 & 0xff0fffff) == 0x4224)) goto code_r0x00011d45e390;
            if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
              iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4);
              xVar18 = 0x6ba;
              goto code_r0x00011d45e9bc;
            }
            goto code_r0x00011d45dd60;
          }
          puRam000000011d45ea90[0x20] = 2;
        }
      }
      puVar24 = puRam000000011d45ea90;
      iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
      puRam000000011d45ea90[0x21] = 0;
      uVar9 = *(uint4 *)(iVar20 + 0x8c);
      puVar24[0x2b] = uVar9;
      uVar23 = *(uint4 *)(iVar20 + 0x90);
      puVar24[0x2c] = uVar23;
      uVar11 = *(uint4 *)(iVar20 + 0x84);
      puVar24[0x2d] = uVar11;
      uVar12 = *(uint4 *)(iVar20 + 0x88);
      puVar24[0x2e] = uVar12;
      puVar24[0x34] = uVar9;
      puVar24[0x35] = uVar23;
      puVar24[0x36] = uVar11;
      puVar24[0x37] = uVar12;
      puVar24[0x3c] = 0;
      puVar24[0x3d] = 0;
      *(xunknown8 *)(puVar24 + 0x3e) = xRam000000011d45eab8;
      puVar24[0x40] = (uint4)param_1;
      iVar8 = func_0x00011daa8d60();
      if (((iVar8 != 0) && ((*puRam000000011d45ea48 & 1) != 0)) &&
         (((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0 &&
          (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)))) {
        (*pcVar13)(xRam000000011d45eac0,0x71f,xRam000000011d45eaa0,xRam000000011d45ea98,0x71f,xRam000000011d45ea60,
                   iVar8);
      }
    }
    else {
      uVar23 = *(uint4 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x128);
      uVar9 = uVar23 & 0xff0ffeff;
      if ((uVar9 - 0x214 & 0xffffffef) == 0) {
        puRam000000011d45ea90[0x13] = 0;
        puVar24[0x1a] = 0;
code_r0x00011d45e128:
        puVar24 = puRam000000011d45ea90;
        puRam000000011d45ea90[0x14] = 0;
        puVar24[0x1b] = 0;
        goto code_r0x00011d45dc80;
      }
      if ((uVar9 == 0x21214 || uVar9 == 0x51214) || ((uVar23 & 0xff0fffff) == 0x21224 || uVar9 == 0x51224)) {
        puRam000000011d45ea90[0x13] = 1;
        puVar24[0x1a] = 1;
        goto code_r0x00011d45e128;
      }
      if ((uVar9 - 0x12214 & 0xffffffef) == 0) {
        puRam000000011d45ea90[0x13] = 2;
        puVar24[0x1a] = 2;
        goto code_r0x00011d45e128;
      }
      if (((((uVar9 - 0x2214 & 0xffffffef) == 0 || (uVar23 & 0xff0fdeff) == 0x1214) || (uVar9 == 0x4214)) ||
          ((uVar23 & 0xff0fdeff) == 0x1224)) || ((uVar23 & 0xff0fffff) == 0x4224)) {
        puRam000000011d45ea90[0x13] = 3;
        puVar24[0x1a] = 3;
        goto code_r0x00011d45e128;
      }
      if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        iVar3 = *(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4);
        xVar18 = 0x641;
code_r0x00011d45e9bc:
        (*pcVar13)(xRam000000011d45eaa8,xVar18,xRam000000011d45eaa0,xRam000000011d45ea98,xVar18,xRam000000011d45ea60,
                   (int8)iVar3);
      }
    }
code_r0x00011d45dd60:
    iVar8 = func_0x00011daab280(*(xunknown4 *)(iVar21 + 0xb0));
    if (iVar8 == 0) {
      iVar8 = func_0x00011daab130(iVar21 + 0x9c);
      if (iVar8 == 0) {
        iVar8 = func_0x00011daab1d0(iVar21 + 0xa4);
        if (iVar8 == 0) {
          uVar9 = *puRam000000011d45ea48 & 8;
          goto code_r0x00011d45de00;
        }
        uVar23 = uVar7 | 2;
        if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          xVar18 = 0x534;
          goto code_r0x00011d45ddb0;
        }
      }
      else {
        uVar23 = uVar7 | 2;
        if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          xVar18 = 0x530;
          goto code_r0x00011d45ddb0;
        }
      }
    }
    else {
      uVar23 = uVar7 | 2;
      if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        xVar18 = 0x52c;
code_r0x00011d45ddb0:
        (*pcVar13)(xRam000000011d45eac0,xVar18,xRam000000011d45eaa0,xRam000000011d45ea78,xVar18,xRam000000011d45ea60,
                   iVar8);
        uVar23 = uVar7 | 2;
      }
    }
  }
  else {
code_r0x00011d45de00:
    uVar23 = uVar7;
    if (((uVar9 != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d45eac8,xRam000000011d45ea78,0x53c,xRam000000011d45ea60,
                 (int8)*(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4));
    }
  }
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  cVar6 = func_0x00011d415610(*(xunknown2 *)(iVar20 + 0x50));
  if (((cVar6 == '\0') && ((*puRam000000011d45ea48 >> 2 & 1) != 0)) &&
     (((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0 &&
      (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)))) {
    (*pcVar13)(xRam000000011d45ead8,xRam000000011d45ead0,0x73b,xRam000000011d45ea60,(int8)*(int2 *)(iVar20 + 4));
  }
  uVar9 = func_0x00011d45d380(iVar10,1);
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  uVar25 = (uint8)*(uint1 *)(iVar20 + 8);
  iVar10 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d45eae0 + uVar25 * 4),0xffffffff);
  puVar24 = puRam000000011d45ea48;
  if (iVar10 == 0) {
    if (*(int4 *)(iVar20 + 0x7c) - 4U < 2 || *(int4 *)(iVar20 + 0x7c) == 7) {
      uVar11 = func_0x00011daa9d00(&iStack_8);
      if (iStack_8 == 1) {
        uVar7 = func_0x00011daa8c20(&uStack_4,7,1000);
        uVar11 = uVar11 | uVar7;
        if ((uStack_4 & 6) != 0) {
          uVar7 = func_0x00011daa8c00();
          uVar12 = func_0x00011daa8c20(&uStack_4,7,1000);
          uVar11 = uVar11 | uVar7 | uVar12;
          if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
            (*pcVar13)(xRam000000011d45eb08,0x79b,xRam000000011d45eaa0,xRam000000011d45eae8,0x79b,xRam000000011d45ea60
                       ,(int8)*(int2 *)(iVar20 + 4),uStack_4);
          }
        }
      }
      uVar12 = func_0x00011daa8b20();
      iVar10 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d45eae0 + uVar25 * 4));
      puVar24 = puRam000000011d45ea48;
      if (iVar10 == 0) {
        uVar7 = *puRam000000011d45ea48;
        if ((uVar12 | uVar11) == 0) {
          if (((uVar7 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d45eb10,xRam000000011d45eae8,0x7a9,xRam000000011d45ea60,
                         (int8)*(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4));
            }
code_r0x00011d45e72c:
            uVar7 = *puVar24;
          }
        }
        else {
          uVar9 = uVar9 | 2;
          if (((uVar7 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 == (code *)0x0) goto code_r0x00011d45e72c;
            (*pcVar13)(xRam000000011d45eac0,0x7a7,xRam000000011d45eaa0,xRam000000011d45eae8,0x7a7,xRam000000011d45ea60
                       ,uVar12 | uVar11);
            uVar7 = *puVar24;
          }
        }
      }
      else {
        uVar9 = uVar9 | 1;
        uVar7 = *puRam000000011d45ea48;
        if (((uVar7 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) {
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 != (code *)0x0) {
            (*pcVar13)(xRam000000011d45eb00,0x7a3,xRam000000011d45eaa0,xRam000000011d45eae8,0x7a3,xRam000000011d45ea60
                       ,(int8)*(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4),iVar10);
          }
          uVar7 = *puVar24;
        }
      }
    }
    else {
      if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        (*pcVar13)(xRam000000011d45eaf8,0x789,xRam000000011d45eaa0,xRam000000011d45eae8,0x789,xRam000000011d45ea60,
                   (int8)*(int2 *)(iVar20 + 4),*(xunknown4 *)(iVar20 + 0x7c));
      }
      iVar10 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d45eae0 + uVar25 * 4));
      puVar24 = puRam000000011d45ea48;
      if (iVar10 == 0) {
        uVar9 = uVar9 | 4;
        uVar7 = *puRam000000011d45ea48;
      }
      else {
        uVar9 = uVar9 | 1;
        uVar7 = *puRam000000011d45ea48;
        if (((uVar7 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) {
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 == (code *)0x0) goto code_r0x00011d45e72c;
          (*pcVar13)(xRam000000011d45eb00,0x78d,xRam000000011d45eaa0,xRam000000011d45eae8,0x78d,xRam000000011d45ea60,
                     (int8)*(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4),iVar10);
          uVar7 = *puVar24;
        }
      }
    }
  }
  else {
    uVar9 = uVar9 | 1;
    uVar7 = *puRam000000011d45ea48;
    if (((uVar7 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) {
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 != (code *)0x0) {
        (*pcVar13)(xRam000000011d45eaf0,0x781,xRam000000011d45eaa0,xRam000000011d45eae8,0x781,xRam000000011d45ea60,
                   (int8)*(int2 *)(iVar20 + 4),iVar10);
      }
      uVar7 = *puVar24;
    }
  }
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  *(xunknown1 *)(iVar20 + 0x139) = 0;
  if ((((uVar7 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) &&
     (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
    (*pcVar13)(xRam000000011d45eb20,xRam000000011d45eb18,0xa93,xRam000000011d45ea60,0,*(xunknown1 *)(iVar20 + 0x139),
               (int8)*(int2 *)(iVar20 + 4));
  }
  if (uVar23 != 0 || uVar9 != 0) {
    if ((((*puRam000000011d45ea48 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d45eb28,0xbca,xRam000000011d45eaa0,xRam000000011d45ea68,0xbca,xRam000000011d45ea60,
                 (int8)*(int2 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 4));
    }
    return 4;
  }
  *(xunknown4 *)(iRam000000011d45ea58 + iVar22 * 0x2d0 + 0x7c) = 6;
code_r0x00011d45d684:
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  if (*(uint1 *)(iVar20 + 0x138) != 1) {
    if (*(uint1 *)(iVar20 + 0x138) < 2) {
      return 0;
    }
    if (*(uint1 *)(iVar20 + 0x124) < 2) {
      if (*(uint1 *)(iVar20 + 0x124) != 1) {
        return 0;
      }
      if (*(char *)(iVar20 + 0x139) != '\0') {
        return 0;
      }
    }
    else if (*(uint4 *)(iVar20 + 8) != (uint4)*(uint1 *)(iVar20 + 0x139)) {
      return 0;
    }
  }
  iVar20 = iRam000000011d45ea58 + iVar22 * 0x2d0;
  *(int4 *)(iVar20 + 0x134) = *(int4 *)(iVar20 + 0x134) + 1;
  return 0;
}
