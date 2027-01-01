
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A280B0(xunknown8 param_1,int8 param_2,int4 param_3,xunknown8 param_4,int4 param_5,int4 param_6)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  int4 iVar5;
  int2 iVar6;
  char cVar7;
  int4 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  int8 iVar13;
  code *pcVar14;
  int8 iVar15;
  xunknown8 xVar16;
  uint4 in_w8;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x22;
  uint4 unaff_w23;
  uint4 uVar17;
  uint4 unaff_w24;
  uint8 uVar18;
  uint4 *puVar19;
  xunknown8 xStack0000000000000068;
  
  *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 8) = 0;
  iVar13 = *(int8 *)(param_2 + 0xa90);
  *(xunknown4 *)(iVar13 + 0xc) = *(xunknown4 *)(unaff_x19 + 4);
  *(xunknown4 *)(iVar13 + 0x10) = *(xunknown4 *)(unaff_x19 + 8);
  *(xunknown4 *)(iVar13 + 0x14) = *(xunknown4 *)(unaff_x19 + 0xc);
  *(xunknown1 *)(iVar13 + 0x18) = *(xunknown1 *)(unaff_x19 + 0x10);
  *(xunknown1 *)(iVar13 + 0x1a) = *(xunknown1 *)(unaff_x19 + 0x12);
  *(xunknown1 *)(iVar13 + 0x19) = *(xunknown1 *)(unaff_x19 + 0x11);
  *(xunknown1 *)(iVar13 + 0x1b) = *(xunknown1 *)(unaff_x19 + 0x13);
  *(xunknown1 *)(iVar13 + 0x1d) = *(xunknown1 *)(unaff_x19 + 0x15);
  *(xunknown1 *)(iVar13 + 0x1c) = *(xunknown1 *)(unaff_x19 + 0x14);
  *(xunknown1 *)(iVar13 + 0x1e) = *(xunknown1 *)(unaff_x19 + 0x16);
  *(xunknown1 *)(iVar13 + 0x20) = *(xunknown1 *)(unaff_x19 + 0x18);
  *(xunknown1 *)(iVar13 + 0x1f) = *(xunknown1 *)(unaff_x19 + 0x17);
  *(xunknown1 *)(iVar13 + 0x21) = *(xunknown1 *)(unaff_x19 + 0x19);
  *(xunknown1 *)(iVar13 + 0x23) = *(xunknown1 *)(unaff_x19 + 0x1b);
  *(xunknown1 *)(iVar13 + 0x22) = *(xunknown1 *)(unaff_x19 + 0x1a);
  *(xunknown1 *)(iVar13 + 0x24) = *(xunknown1 *)(unaff_x19 + 0x1c);
  *(xunknown1 *)(iVar13 + 0x26) = *(xunknown1 *)(unaff_x19 + 0x1e);
  *(xunknown1 *)(iVar13 + 0x25) = *(xunknown1 *)(unaff_x19 + 0x1d);
  *(xunknown1 *)(iVar13 + 0x27) = *(xunknown1 *)(unaff_x19 + 0x1f);
  *(xunknown1 *)(iVar13 + 0x29) = *(xunknown1 *)(unaff_x19 + 0x21);
  *(xunknown1 *)(iVar13 + 0x28) = *(xunknown1 *)(unaff_x19 + 0x20);
  if (param_3 == -1) {
    if (param_5 != -1) {
      iVar8 = *(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_5 * 0x2d0);
      if (iVar8 != 5) goto joined_r0x00011d45e418;
      goto code_r0x00011d45db84;
    }
code_r0x00011d45e424:
    iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x5c);
    if ((iVar6 != -1) && (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) == 7))
    goto code_r0x00011d45db84;
    iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x5e);
    if ((iVar6 != -1) && (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) == 9))
    goto code_r0x00011d45db84;
    if (((param_3 == -1) ||
        (iVar13 = *(int8 *)(unaff_x20 + 0xa58), *(int4 *)(iVar13 + (int8)param_3 * 0x2d0) != 1 || param_5 == -1)) ||
       (*(int4 *)(iVar13 + (int8)param_5 * 0x2d0) != 1 || param_6 == -1)) goto code_r0x00011d45db8c;
    if (*(int4 *)(iVar13 + (int8)param_6 * 0x2d0) != 1) {
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown1 *)(iVar13 + 0x30) = *(xunknown1 *)(unaff_x19 + 0x24);
      *(xunknown1 *)(iVar13 + 0x31) = *(xunknown1 *)(unaff_x19 + 0x25);
      goto code_r0x00011d45dbac;
    }
    if (in_w8 < 0x1519) {
      *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x2c) = 0;
    }
    else {
      *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x2c) = 1;
    }
    iVar13 = *(int8 *)(param_2 + 0xa90);
    *(xunknown1 *)(iVar13 + 0x30) = *(xunknown1 *)(unaff_x19 + 0x24);
    *(xunknown1 *)(iVar13 + 0x31) = *(xunknown1 *)(unaff_x19 + 0x25);
code_r0x00011d45e290:
    iVar13 = *(int8 *)(param_2 + 0xa90);
    *(xunknown1 *)(iVar13 + 0x32) = *(xunknown1 *)(unaff_x19 + 0x26);
    *(xunknown1 *)(iVar13 + 0x33) = *(xunknown1 *)(unaff_x19 + 0x27);
    *(xunknown1 *)(iVar13 + 0x34) = *(xunknown1 *)(unaff_x19 + 0x28);
    *(xunknown1 *)(iVar13 + 0x3c) = 0;
    if (*(char *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_6 * 0x2d0 + 0xc) != '\x01') {
      *(xunknown1 *)(iVar13 + 0x3c) = 1;
    }
  }
  else {
    iVar5 = *(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_3 * 0x2d0);
    if (iVar5 != 5) {
      iVar8 = iVar5;
      if (param_5 == -1) {
joined_r0x00011d45e418:
        if (iVar8 != 3) goto joined_r0x00011d45e6d0;
      }
      else {
        iVar8 = *(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_5 * 0x2d0);
        if ((((iVar8 != 5) && (iVar5 != 3)) && (iVar8 != 3)) && (iVar5 != 4)) {
joined_r0x00011d45e6d0:
          if (iVar8 != 4) goto code_r0x00011d45e424;
        }
      }
    }
code_r0x00011d45db84:
    *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x2c) = 0;
code_r0x00011d45db8c:
    iVar13 = *(int8 *)(param_2 + 0xa90);
    *(xunknown1 *)(iVar13 + 0x30) = *(xunknown1 *)(unaff_x19 + 0x24);
    *(xunknown1 *)(iVar13 + 0x31) = *(xunknown1 *)(unaff_x19 + 0x25);
    if (param_6 == -1) {
      *(xunknown1 *)(iVar13 + 0x34) = *(xunknown1 *)(unaff_x19 + 0x28);
      *(xunknown1 *)(iVar13 + 0x3c) = 0;
    }
    else {
code_r0x00011d45dbac:
      if (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_6 * 0x2d0) == 1) goto code_r0x00011d45e290;
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown1 *)(iVar13 + 0x34) = *(xunknown1 *)(unaff_x19 + 0x28);
      *(xunknown1 *)(iVar13 + 0x3c) = 0;
    }
  }
  iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x5e);
  if ((iVar6 == -1) || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) != 9)) {
    iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x5c);
    if ((iVar6 == -1) || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) != 7)) {
      *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x40) = 0;
    }
    else {
      *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x40) = 2;
    }
  }
  else {
    *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x40) = 1;
  }
  if (((param_3 == -1) || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_3 * 0x2d0) != 1)) &&
     ((param_5 == -1 || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)param_5 * 0x2d0) != 1)))) {
    iVar13 = *(int8 *)(param_2 + 0xa90);
    *(xunknown4 *)(iVar13 + 0x4c) = 0;
    *(xunknown4 *)(iVar13 + 0x50) = 0;
    *(xunknown4 *)(iVar13 + 0x68) = 0;
    *(xunknown4 *)(iVar13 + 0x6c) = 0;
code_r0x00011d45dc80:
    iVar13 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
    iVar6 = *(int2 *)(iVar13 + 0x5a);
    if ((iVar6 == -1) || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) != 1)) {
      iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x5c);
      if ((iVar6 == -1) || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) != 7)) {
        iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x5e);
        if ((iVar6 == -1) || (*(int4 *)(*(int8 *)(unaff_x20 + 0xa58) + (int8)iVar6 * 0x2d0) != 9)) {
          if (((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) &&
             (((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0 &&
              (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
            (*pcVar14)(xRam000000011d45eab0,0x6f6,xRam000000011d45eaa0,xRam000000011d45ea98,0x6f6,xRam000000011d45ea60
                       ,(int8)*(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4));
          }
          goto code_r0x00011d45dd60;
        }
      }
code_r0x00011d45e390:
      *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x80) = 3;
    }
    else {
      uVar9 = *(uint4 *)(iVar13 + 300);
      uVar17 = uVar9 & 0xff0ffeff;
      if ((uVar17 - 0x214 & 0xffffffef) == 0) {
        *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x80) = 0;
      }
      else if ((uVar17 == 0x21214 || uVar17 == 0x51214) || ((uVar9 & 0xff0fffff) == 0x21224 || uVar17 == 0x51224)) {
        *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x80) = 1;
      }
      else {
        if ((uVar17 - 0x12214 & 0xffffffef) != 0) {
          if (((((uVar17 - 0x2214 & 0xffffffef) == 0 || (uVar9 & 0xff0fdeff) == 0x1214) || (uVar17 == 0x4214)) ||
              ((uVar9 & 0xff0fdeff) == 0x1224)) || ((uVar9 & 0xff0fffff) == 0x4224)) goto code_r0x00011d45e390;
          if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
             (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
            iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4);
            xVar16 = 0x6ba;
            goto code_r0x00011d45e9bc;
          }
          goto code_r0x00011d45dd60;
        }
        *(xunknown4 *)(*(int8 *)(param_2 + 0xa90) + 0x80) = 2;
      }
    }
    iVar13 = *(int8 *)(param_2 + 0xa90);
    iVar15 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
    *(xunknown4 *)(iVar13 + 0x84) = 0;
    xVar1 = *(xunknown4 *)(iVar15 + 0x8c);
    *(xunknown4 *)(iVar13 + 0xac) = xVar1;
    xVar2 = *(xunknown4 *)(iVar15 + 0x90);
    *(xunknown4 *)(iVar13 + 0xb0) = xVar2;
    xVar3 = *(xunknown4 *)(iVar15 + 0x84);
    *(xunknown4 *)(iVar13 + 0xb4) = xVar3;
    xVar4 = *(xunknown4 *)(iVar15 + 0x88);
    *(xunknown4 *)(iVar13 + 0xb8) = xVar4;
    *(xunknown4 *)(iVar13 + 0xd0) = xVar1;
    *(xunknown4 *)(iVar13 + 0xd4) = xVar2;
    *(xunknown4 *)(iVar13 + 0xd8) = xVar3;
    *(xunknown4 *)(iVar13 + 0xdc) = xVar4;
    *(xunknown8 *)(iVar13 + 0xf0) = 0;
    *(xunknown8 *)(iVar13 + 0xf8) = xRam000000011d45eab8;
    *(uint4 *)(iVar13 + 0x100) = unaff_w23 & 0xffff;
    iVar8 = func_0x00011daa8d60();
    if (((iVar8 != 0) && ((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0)) &&
       (((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0 &&
        (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
      (*pcVar14)(xRam000000011d45eac0,0x71f,xRam000000011d45eaa0,xRam000000011d45ea98,0x71f,xRam000000011d45ea60,iVar8
                );
    }
  }
  else {
    uVar9 = *(uint4 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x128);
    uVar17 = uVar9 & 0xff0ffeff;
    if ((uVar17 - 0x214 & 0xffffffef) == 0) {
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown4 *)(iVar13 + 0x4c) = 0;
      *(xunknown4 *)(iVar13 + 0x68) = 0;
code_r0x00011d45e128:
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown4 *)(iVar13 + 0x50) = 0;
      *(xunknown4 *)(iVar13 + 0x6c) = 0;
      goto code_r0x00011d45dc80;
    }
    if ((uVar17 == 0x21214 || uVar17 == 0x51214) || ((uVar9 & 0xff0fffff) == 0x21224 || uVar17 == 0x51224)) {
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown4 *)(iVar13 + 0x4c) = 1;
      *(xunknown4 *)(iVar13 + 0x68) = 1;
      goto code_r0x00011d45e128;
    }
    if ((uVar17 - 0x12214 & 0xffffffef) == 0) {
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown4 *)(iVar13 + 0x4c) = 2;
      *(xunknown4 *)(iVar13 + 0x68) = 2;
      goto code_r0x00011d45e128;
    }
    if (((((uVar17 - 0x2214 & 0xffffffef) == 0 || (uVar9 & 0xff0fdeff) == 0x1214) || (uVar17 == 0x4214)) ||
        ((uVar9 & 0xff0fdeff) == 0x1224)) || ((uVar9 & 0xff0fffff) == 0x4224)) {
      iVar13 = *(int8 *)(param_2 + 0xa90);
      *(xunknown4 *)(iVar13 + 0x4c) = 3;
      *(xunknown4 *)(iVar13 + 0x68) = 3;
      goto code_r0x00011d45e128;
    }
    if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
       (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
      iVar6 = *(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4);
      xVar16 = 0x641;
code_r0x00011d45e9bc:
      (*pcVar14)(xRam000000011d45eaa8,xVar16,xRam000000011d45eaa0,xRam000000011d45ea98,xVar16,xRam000000011d45ea60,
                 (int8)iVar6);
    }
  }
code_r0x00011d45dd60:
  iVar8 = func_0x00011daab280(*(xunknown4 *)(unaff_x19 + 0xb0));
  if (iVar8 == 0) {
    iVar8 = func_0x00011daab130(unaff_x19 + 0x9c);
    if (iVar8 == 0) {
      iVar8 = func_0x00011daab1d0(unaff_x19 + 0xa4);
      if (iVar8 == 0) {
        uVar17 = unaff_w24;
        if ((((**(uint4 **)(unaff_x22 + 0xa48) & 8) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) &&
           (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
          (*pcVar14)(xRam000000011d45eac8,xRam000000011d45ea78,0x53c,xRam000000011d45ea60,
                     (int8)*(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4));
        }
      }
      else {
        uVar17 = unaff_w24 | 2;
        if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
           (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
          xVar16 = 0x534;
          goto code_r0x00011d45ddb0;
        }
      }
    }
    else {
      uVar17 = unaff_w24 | 2;
      if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
         (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
        xVar16 = 0x530;
        goto code_r0x00011d45ddb0;
      }
    }
  }
  else {
    uVar17 = unaff_w24 | 2;
    if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
       (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
      xVar16 = 0x52c;
code_r0x00011d45ddb0:
      (*pcVar14)(xRam000000011d45eac0,xVar16,xRam000000011d45eaa0,xRam000000011d45ea78,xVar16,xRam000000011d45ea60,
                 iVar8);
      uVar17 = unaff_w24 | 2;
    }
  }
  iVar13 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
  cVar7 = func_0x00011d415610(*(xunknown2 *)(iVar13 + 0x50));
  if (((cVar7 == '\0') && ((**(uint4 **)(unaff_x22 + 0xa48) >> 2 & 1) != 0)) &&
     (((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0 &&
      (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)))) {
    (*pcVar14)(xRam000000011d45ead8,xRam000000011d45ead0,0x73b,xRam000000011d45ea60,(int8)*(int2 *)(iVar13 + 4));
  }
  uVar9 = func_0x00011d45d380(unaff_w23,1);
  iVar13 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
  uVar18 = (uint8)*(uint1 *)(iVar13 + 8);
  iVar8 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d45eae0 + uVar18 * 4),0xffffffff);
  if (iVar8 != 0) {
    puVar19 = *(uint4 **)(unaff_x22 + 0xa48);
    uVar9 = uVar9 | 1;
    uVar12 = *puVar19;
    if (((uVar12 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) {
      pcVar14 = (code *)func_0x00011ca368dc();
      if (pcVar14 != (code *)0x0) {
        (*pcVar14)(xRam000000011d45eaf0,0x781,xRam000000011d45eaa0,xRam000000011d45eae8,0x781,xRam000000011d45ea60,
                   (int8)*(int2 *)(iVar13 + 4),iVar8);
      }
      uVar12 = *puVar19;
    }
    goto code_r0x00011d45deb8;
  }
  if (*(int4 *)(iVar13 + 0x7c) - 4U < 2 || *(int4 *)(iVar13 + 0x7c) == 7) {
    uVar10 = func_0x00011daa9d00(&xStack0000000000000068);
    if ((int4)xStack0000000000000068 == 1) {
      uVar12 = func_0x00011daa8c20((int8)&xStack0000000000000068 + 4,7,1000);
      uVar10 = uVar10 | uVar12;
      if ((xStack0000000000000068._4_4_ & 6) != 0) {
        uVar12 = func_0x00011daa8c00();
        uVar11 = func_0x00011daa8c20((int8)&xStack0000000000000068 + 4,7,1000);
        uVar10 = uVar10 | uVar12 | uVar11;
        if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
           (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
          (*pcVar14)(xRam000000011d45eb08,0x79b,xRam000000011d45eaa0,xRam000000011d45eae8,0x79b,xRam000000011d45ea60,
                     (int8)*(int2 *)(iVar13 + 4),xStack0000000000000068._4_4_);
        }
      }
    }
    uVar11 = func_0x00011daa8b20();
    iVar8 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d45eae0 + uVar18 * 4));
    if (iVar8 != 0) {
      puVar19 = *(uint4 **)(unaff_x22 + 0xa48);
      uVar9 = uVar9 | 1;
      uVar12 = *puVar19;
      if (((uVar12 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) {
        pcVar14 = (code *)func_0x00011ca368dc();
        if (pcVar14 != (code *)0x0) {
          (*pcVar14)(xRam000000011d45eb00,0x7a3,xRam000000011d45eaa0,xRam000000011d45eae8,0x7a3,xRam000000011d45ea60,
                     (int8)*(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4),iVar8);
        }
        uVar12 = *puVar19;
      }
      goto code_r0x00011d45deb8;
    }
    puVar19 = *(uint4 **)(unaff_x22 + 0xa48);
    uVar12 = *puVar19;
    if ((uVar11 | uVar10) == 0) {
      if (((uVar12 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) == 0)) goto code_r0x00011d45deb8;
      pcVar14 = (code *)func_0x00011ca368dc();
      if (pcVar14 != (code *)0x0) {
        (*pcVar14)(xRam000000011d45eb10,xRam000000011d45eae8,0x7a9,xRam000000011d45ea60,
                   (int8)*(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4));
      }
    }
    else {
      uVar9 = uVar9 | 2;
      if (((uVar12 & 1) == 0) || ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) == 0)) goto code_r0x00011d45deb8;
      pcVar14 = (code *)func_0x00011ca368dc();
      if (pcVar14 != (code *)0x0) {
        (*pcVar14)(xRam000000011d45eac0,0x7a7,xRam000000011d45eaa0,xRam000000011d45eae8,0x7a7,xRam000000011d45ea60,
                   uVar11 | uVar10);
        uVar12 = *puVar19;
        goto code_r0x00011d45deb8;
      }
    }
  }
  else {
    if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
       (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
      (*pcVar14)(xRam000000011d45eaf8,0x789,xRam000000011d45eaa0,xRam000000011d45eae8,0x789,xRam000000011d45ea60,
                 (int8)*(int2 *)(iVar13 + 4),*(xunknown4 *)(iVar13 + 0x7c));
    }
    iVar8 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d45eae0 + uVar18 * 4));
    if (iVar8 == 0) {
      uVar9 = uVar9 | 4;
      uVar12 = **(uint4 **)(unaff_x22 + 0xa48);
      goto code_r0x00011d45deb8;
    }
    puVar19 = *(uint4 **)(unaff_x22 + 0xa48);
    uVar9 = uVar9 | 1;
    uVar12 = *puVar19;
    if (((uVar12 & 1) == 0) || ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) == 0)) goto code_r0x00011d45deb8;
    pcVar14 = (code *)func_0x00011ca368dc();
    if (pcVar14 != (code *)0x0) {
      (*pcVar14)(xRam000000011d45eb00,0x78d,xRam000000011d45eaa0,xRam000000011d45eae8,0x78d,xRam000000011d45ea60,
                 (int8)*(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4),iVar8);
      uVar12 = *puVar19;
      goto code_r0x00011d45deb8;
    }
  }
  uVar12 = *puVar19;
code_r0x00011d45deb8:
  iVar13 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
  *(xunknown1 *)(iVar13 + 0x139) = 0;
  if ((((uVar12 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 3 & 1) != 0)) &&
     (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
    (*pcVar14)(xRam000000011d45eb20,xRam000000011d45eb18,0xa93,xRam000000011d45ea60,0,*(xunknown1 *)(iVar13 + 0x139),
               (int8)*(int2 *)(iVar13 + 4));
  }
  if (uVar17 != 0 || uVar9 != 0) {
    if ((((**(uint4 **)(unaff_x22 + 0xa48) & 1) != 0) && ((*(uint2 *)*pxRam000000011d45ea50 >> 2 & 1) != 0)) &&
       (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
      (*pcVar14)(xRam000000011d45eb28,0xbca,xRam000000011d45eaa0,xRam000000011d45ea68,0xbca,xRam000000011d45ea60,
                 (int8)*(int2 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 4));
    }
    return 4;
  }
  *(xunknown4 *)(*(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0 + 0x7c) = 6;
  iVar13 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
  if (*(uint1 *)(iVar13 + 0x138) != 1) {
    if (*(uint1 *)(iVar13 + 0x138) < 2) {
      return 0;
    }
    if (*(uint1 *)(iVar13 + 0x124) < 2) {
      if (*(uint1 *)(iVar13 + 0x124) != 1) {
        return 0;
      }
      if (*(char *)(iVar13 + 0x139) != '\0') {
        return 0;
      }
    }
    else if (*(uint4 *)(iVar13 + 8) != (uint4)*(uint1 *)(iVar13 + 0x139)) {
      return 0;
    }
  }
  iVar13 = *(int8 *)(unaff_x20 + 0xa58) + unaff_x21 * 0x2d0;
  *(int4 *)(iVar13 + 0x134) = *(int4 *)(iVar13 + 0x134) + 1;
  return 0;
}
