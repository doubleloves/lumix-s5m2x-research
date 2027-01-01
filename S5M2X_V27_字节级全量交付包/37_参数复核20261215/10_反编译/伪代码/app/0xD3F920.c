
int4 F_D3F920(xunknown4 *param_1,xunknown4 *param_2,xunknown8 *param_3)

{
  uint2 uVar1;
  int2 iVar2;
  xunknown8 *pxVar3;
  char cVar4;
  int4 iVar5;
  int4 iVar6;
  xunknown4 xVar7;
  code *pcVar8;
  int8 iVar9;
  xunknown8 xVar10;
  xunknown8 xVar11;
  xunknown8 xVar12;
  xunknown4 xVar13;
  xunknown8 xVar14;
  char *pcVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint8 uVar18;
  int8 iVar19;
  xunknown4 xStack_14;
  int8 iStack_10;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  cVar4 = func_0x00011d829a40();
  pxVar3 = pxRam000000011d7789e0;
  if (cVar4 == '\0') {
    return 1;
  }
  uVar1 = *(uint2 *)*pxRam000000011d7789e0;
  if (((param_2 == (xunknown4 *)0x0 || param_3 == (xunknown8 *)0x0) || param_1 == (xunknown4 *)0x0) ||
     (param_3[1] == 0)) {
    if ((uVar1 & 0x1000) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)
           ) && ((*(uint2 *)*pxRam000000011d7789e0 >> 1 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d7789f8,xStack_8,xRam000000011d7789f0,0x195,xRam000000011d7787a8);
      }
      *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d778a10,0x195,xRam000000011d778a08,xRam000000011d7787a8);
    return 4;
  }
  if (param_1[1] == 0) {
    xVar13 = 0;
    if ((uVar1 & 0x1000) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0))
         && (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
      {
        (*pcVar8)(xRam000000011d778a18,xStack_8,xRam000000011d7789f0,0x19a,xRam000000011d778790,param_1[1]);
      }
      *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
      xVar13 = param_1[1];
    }
    func_0x00011ca37134(0,xRam000000011d778a10,0x19a,xRam000000011d778a20,xRam000000011d778790,xVar13);
    return 2;
  }
  if ((((uVar1 & 0x1000) != 0) && ((*(uint2 *)*pxRam000000011d7789e8 >> 9 & 1) != 0)) &&
     ((*(int2 *)*pxRam000000011d778a28 != 0 && (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)))) {
    if (((*(uint2 *)*pxVar3 >> 1 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), xVar13 = xStack_8, pcVar8 != (code *)0x0)) {
      xVar7 = func_0x00011ca3782c();
      (*pcVar8)(xRam000000011d778a30,xVar13,xVar7,param_1[1]);
    }
    iVar2 = *(int2 *)*pxRam000000011d778a28;
    if (iVar2 != -1) {
      *(int2 *)*pxRam000000011d778a28 = iVar2 + -1;
    }
  }
  cVar4 = func_0x00011d747670(0xf);
  if (cVar4 != '\0') {
    func_0x00011d7477b0(param_1);
  }
  func_0x00011d7476b0(0);
  func_0x00011d7476d0();
  pxVar3 = pxRam000000011d7789e0;
  uVar18 = (uint8)((uint4)param_1[1] >> 0x10) & 0xf;
  uVar16 = (uint4)param_1[1] >> 0x14 & 0xff;
  uVar17 = (uint4)uVar18;
  if (uVar16 == 4) {
    if (2 < uVar17) goto code_r0x00011d775e9c;
    iVar19 = iRam000000011d778a40 + uVar18 * 0x22b8;
    goto code_r0x00011d775a78;
  }
  if (uVar16 < 5) {
    if (uVar16 == 2) {
      if (4 < uVar17) goto code_r0x00011d775e9c;
      cVar4 = func_0x00011d846380(0);
      if (cVar4 != '\0') {
        *(xunknown1 *)(iRam000000011d778a68 + (int8)(int4)uVar17 * 0x22b8 + 0x22b0) = 0;
        pxVar3 = pxRam000000011d7789e0;
        if ((*(uint2 *)*pxRam000000011d7789e0 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) &&
               (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
             (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
            (*pcVar8)(xRam000000011d778a70,xStack_8,xRam000000011d7789f0,0x1bf,xRam000000011d778870,param_1[1]);
          }
          *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d778a10,0x1bf,xRam000000011d778a78,xRam000000011d778870,param_1[1]);
        return 0x1d;
      }
      iVar19 = iRam000000011d778a68 + uVar18 * 0x22b8;
    }
    else {
      if ((uVar16 != 3) || (2 < uVar17)) {
code_r0x00011d775e9c:
        if ((*(uint2 *)*pxRam000000011d7789e0 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) &&
              (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
          {
            (*pcVar8)(xRam000000011d778a58,xStack_8,xRam000000011d7789f0,0x1b6);
          }
          *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d778a10,0x1b6,xRam000000011d778a60);
        return 3;
      }
      iVar19 = iRam000000011d778a38 + uVar18 * 0x22b8;
    }
  }
  else if (uVar16 == 5) {
    if (1 < uVar17) goto code_r0x00011d775e9c;
    iVar19 = iRam000000011d778a48 + uVar18 * 0x22b8;
  }
  else {
    if ((uVar16 != 6) || (1 < uVar17)) goto code_r0x00011d775e9c;
    iVar19 = iRam000000011d778a50 + uVar18 * 0x22b8;
  }
code_r0x00011d775a78:
  iVar5 = func_0x00011d82b130(uVar16,&xStack_14);
  pxVar3 = pxRam000000011d7789e0;
  if (iVar5 == 0) {
    iVar5 = func_0x00011da34f40(xStack_14,&iStack_10,0);
    pxVar3 = pxRam000000011d7789e0;
    if (iVar5 == 0) {
      pcVar15 = (char *)(iVar19 + 0xc98);
      func_0x00011ca3625c(iStack_10,0,0x200);
      *(uint4 *)(iStack_10 + 0x10) = uVar16;
      *(xunknown4 *)(iStack_10 + 0x14) = param_1[1];
      *(xunknown4 **)(iStack_10 + 0x30) = param_1;
      *(xunknown4 **)(iStack_10 + 0x38) = param_2;
      *(int8 *)(iStack_10 + 0x40) = iVar19;
      iVar9 = iVar19 + 0xd20;
      if (*(int4 *)(iVar19 + 0xd24) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x48) = iVar9;
      iVar9 = iVar19 + 0x1020;
      if (*(int4 *)(iVar19 + 0x1024) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x50) = iVar9;
      iVar9 = iVar19 + 0x10e0;
      if (*(int4 *)(iVar19 + 0x10e4) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x58) = iVar9;
      iVar9 = iVar19 + 0x1138;
      if (*(int4 *)(iVar19 + 0x113c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x60) = iVar9;
      iVar9 = iVar19 + 0x1168;
      if (*(int4 *)(iVar19 + 0x116c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x68) = iVar9;
      iVar9 = iVar19 + 0x12c8;
      if (*(int4 *)(iVar19 + 0x12cc) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x70) = iVar9;
      iVar9 = iVar19 + 0x1320;
      if (*(int4 *)(iVar19 + 0x1324) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x78) = iVar9;
      iVar9 = iVar19 + 5000;
      if (*(int4 *)(iVar19 + 0x138c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x80) = iVar9;
      iVar9 = iVar19 + 0x13c4;
      if (*(int4 *)(iVar19 + 0x13c8) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x88) = iVar9;
      iVar9 = iVar19 + 0x1c68;
      if (*(int4 *)(iVar19 + 0x1c6c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x90) = iVar9;
      iVar9 = iVar19 + 0x1d88;
      if (*(int4 *)(iVar19 + 0x1d8c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x98) = iVar9;
      iVar9 = iVar19 + 0x1e08;
      if (*(int4 *)(iVar19 + 0x1e0c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0xa0) = iVar9;
      iVar9 = iVar19 + 0x1e88;
      if (*(int4 *)(iVar19 + 0x1e8c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0xa8) = iVar9;
      iVar9 = iVar19 + 0x1f08;
      if (*(int4 *)(iVar19 + 0x1f0c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0xb0) = iVar9;
      iVar9 = iVar19 + 0x1f88;
      if (*(int4 *)(iVar19 + 0x1f8c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0xb8) = iVar9;
      iVar9 = iVar19 + 0x2060;
      if (*(int4 *)(iVar19 + 0x2064) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0xc0) = iVar9;
      *(xunknown8 *)(iStack_10 + 200) = *(xunknown8 *)(iVar19 + 0x2130);
      *(xunknown8 *)(iStack_10 + 0xd0) = *(xunknown8 *)(iVar19 + 0x2138);
      *(xunknown8 *)(iStack_10 + 0xd8) = *(xunknown8 *)(iVar19 + 0x2140);
      *(xunknown8 *)(iStack_10 + 0xe0) = *(xunknown8 *)(iVar19 + 0x2148);
      *(xunknown8 *)(iStack_10 + 0xe8) = *(xunknown8 *)(iVar19 + 0x2150);
      *(xunknown8 *)(iStack_10 + 0xf0) = *(xunknown8 *)(iVar19 + 0x2158);
      *(xunknown8 *)(iStack_10 + 0xf8) = *(xunknown8 *)(iVar19 + 0x2160);
      *(xunknown8 *)(iStack_10 + 0x100) = *(xunknown8 *)(iVar19 + 0x2168);
      *(xunknown8 *)(iStack_10 + 0x108) = *(xunknown8 *)(iVar19 + 0x2170);
      *(xunknown8 *)(iStack_10 + 0x110) = *(xunknown8 *)(iVar19 + 0x2178);
      *(xunknown8 *)(iStack_10 + 0x118) = *(xunknown8 *)(iVar19 + 0x2180);
      *(xunknown8 *)(iStack_10 + 0x120) = *(xunknown8 *)(iVar19 + 0x2188);
      *(xunknown8 *)(iStack_10 + 0x128) = *(xunknown8 *)(iVar19 + 0x2190);
      *(xunknown8 *)(iStack_10 + 0x130) = *(xunknown8 *)(iVar19 + 0x2198);
      *(xunknown8 *)(iStack_10 + 0x138) = *(xunknown8 *)(iVar19 + 0x21a0);
      *(xunknown8 *)(iStack_10 + 0x140) = *(xunknown8 *)(iVar19 + 0x21a8);
      iVar9 = iVar19 + 0x21b0;
      if (*(int4 *)(iVar19 + 0xd24) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x148) = iVar9;
      iVar9 = iVar19 + 0x21c0;
      if (*(int4 *)(iVar19 + 0x1024) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x150) = iVar9;
      iVar9 = iVar19 + 0x21d0;
      if (*(int4 *)(iVar19 + 0x10e4) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x158) = iVar9;
      iVar9 = iVar19 + 0x21e0;
      if (*(int4 *)(iVar19 + 0x113c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x160) = iVar9;
      iVar9 = iVar19 + 0x21f0;
      if (*(int4 *)(iVar19 + 0x116c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x168) = iVar9;
      iVar9 = iVar19 + 0x2200;
      if (*(int4 *)(iVar19 + 0x12cc) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x170) = iVar9;
      iVar9 = iVar19 + 0x2210;
      if (*(int4 *)(iVar19 + 0x1324) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x178) = iVar9;
      iVar9 = iVar19 + 0x2220;
      if (*(int4 *)(iVar19 + 0x138c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x180) = iVar9;
      iVar9 = iVar19 + 0x2230;
      if (*(int4 *)(iVar19 + 0x13c8) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x188) = iVar9;
      iVar9 = iVar19 + 0x2240;
      if (*(int4 *)(iVar19 + 0x1c6c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 400) = iVar9;
      iVar9 = iVar19 + 0x2250;
      if (*(int4 *)(iVar19 + 0x1d8c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x198) = iVar9;
      iVar9 = iVar19 + 0x2260;
      if (*(int4 *)(iVar19 + 0x1e0c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x1a0) = iVar9;
      iVar9 = iVar19 + 0x2270;
      if (*(int4 *)(iVar19 + 0x1e8c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x1a8) = iVar9;
      iVar9 = iVar19 + 0x2280;
      if (*(int4 *)(iVar19 + 0x1f0c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x1b0) = iVar9;
      iVar9 = iVar19 + 0x2290;
      if (*(int4 *)(iVar19 + 0x1f8c) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x1b8) = iVar9;
      iVar9 = iVar19 + 0x22a0;
      if (*(int4 *)(iVar19 + 0x2064) == 0) {
        iVar9 = 0;
      }
      *(int8 *)(iStack_10 + 0x1c0) = iVar9;
      xVar12 = param_3[1];
      *(xunknown8 *)(iStack_10 + 0x1c8) = *param_3;
      *(xunknown8 *)(iStack_10 + 0x1d0) = xVar12;
      *(int8 *)(iStack_10 + 0x1f0) = iVar19 + 0x22b0;
      iVar9 = iStack_10;
      do {
        if ((*pcVar15 != '\0') && (*(int8 *)(iVar9 + 0x90) == 0)) {
          if ((*(uint2 *)*pxRam000000011d7789e0 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) &&
                 (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)) &&
                ((*(uint2 *)*pxRam000000011d7789e0 >> 1 & 1) != 0)) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              (*pcVar8)(xRam000000011d7789f8,xStack_8,xRam000000011d7789f0,0x21a,xRam000000011d7787a8);
            }
            *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d778a10,0x21a,xRam000000011d778a08,xRam000000011d7787a8);
          iVar9 = iStack_10;
        }
        pcVar15 = pcVar15 + 0xc;
      } while ((char *)(iVar19 + 0xcc8) != pcVar15);
      *param_2 = *param_1;
      param_2[1] = param_1[1];
      iVar5 = func_0x00011da33350(0);
      pxVar3 = pxRam000000011d7789e0;
      if (iVar5 == 0) {
        return 0;
      }
      if ((*(uint2 *)*pxRam000000011d7789e0 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) &&
            (iVar6 = func_0x00011da31800(&xStack_8), iVar6 == 0)) &&
           (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
          if (iVar5 == 1) {
            xVar12 = xRam000000011d778798;
          }
          else if (iVar5 == 2) {
            xVar12 = xRam000000011d778790;
          }
          else if (iVar5 == 3) {
            xVar12 = xRam000000011d7787a0;
          }
          else if (iVar5 == 4) {
            xVar12 = xRam000000011d7787a8;
          }
          else if (iVar5 == 5) {
            xVar12 = xRam000000011d7787b0;
          }
          else if (iVar5 == 6) {
            xVar12 = xRam000000011d7787b8;
          }
          else if (iVar5 == 7) {
            xVar12 = xRam000000011d7787c0;
          }
          else if (iVar5 == 8) {
            xVar12 = xRam000000011d7787c8;
          }
          else if (iVar5 == 9) {
            xVar12 = xRam000000011d7787d0;
          }
          else if (iVar5 == 10) {
            xVar12 = xRam000000011d7787d8;
          }
          else if (iVar5 == 0xb) {
            xVar12 = xRam000000011d7787e0;
          }
          else if (iVar5 == 0xc) {
            xVar12 = xRam000000011d7787e8;
          }
          else if (iVar5 == 0xd) {
            xVar12 = xRam000000011d7787f0;
          }
          else if (iVar5 == 0xe) {
            xVar12 = xRam000000011d7787f8;
          }
          else if (iVar5 == 0xf) {
            xVar12 = xRam000000011d778800;
          }
          else if (iVar5 == 0x10) {
            xVar12 = xRam000000011d778808;
          }
          else if (iVar5 == 0x11) {
            xVar12 = xRam000000011d778810;
          }
          else if (iVar5 == 0x12) {
            xVar12 = xRam000000011d778818;
          }
          else if (iVar5 == 0x13) {
            xVar12 = xRam000000011d778820;
          }
          else if (iVar5 == 0x14) {
            xVar12 = xRam000000011d778828;
          }
          else if (iVar5 == 0x15) {
            xVar12 = xRam000000011d778830;
          }
          else if (iVar5 == 0x16) {
            xVar12 = xRam000000011d778838;
          }
          else if (iVar5 == 0x17) {
            xVar12 = xRam000000011d778840;
          }
          else if (iVar5 == 0x18) {
            xVar12 = xRam000000011d778848;
          }
          else if (iVar5 == 0x19) {
            xVar12 = xRam000000011d778850;
          }
          else if (iVar5 == 0x1a) {
            xVar12 = xRam000000011d778858;
          }
          else if (iVar5 == 0x1b) {
            xVar12 = xRam000000011d778860;
          }
          else if (iVar5 == 0x1c) {
            xVar12 = xRam000000011d778868;
          }
          else if (iVar5 == 0x1d) {
            xVar12 = xRam000000011d778870;
          }
          else if (iVar5 == 0x1e) {
            xVar12 = xRam000000011d778878;
          }
          else if (iVar5 == 0x1f) {
            xVar12 = xRam000000011d778880;
          }
          else if (iVar5 == 0x20) {
            xVar12 = xRam000000011d778888;
          }
          else if (iVar5 == 0x21) {
            xVar12 = xRam000000011d778890;
          }
          else if (iVar5 == 0x22) {
            xVar12 = xRam000000011d778898;
          }
          else if (iVar5 == 0x23) {
            xVar12 = xRam000000011d7788a0;
          }
          else if (iVar5 == 0x24) {
            xVar12 = xRam000000011d7788a8;
          }
          else if (iVar5 == 0x25) {
            xVar12 = xRam000000011d7788b0;
          }
          else if (iVar5 == 0x26) {
            xVar12 = xRam000000011d7788b8;
          }
          else if (iVar5 == 0x27) {
            xVar12 = xRam000000011d7788c0;
          }
          else if (iVar5 == 0x28) {
            xVar12 = xRam000000011d7788c8;
          }
          else if (iVar5 == 0x29) {
            xVar12 = xRam000000011d7788d0;
          }
          else if (iVar5 == 0x2a) {
            xVar12 = xRam000000011d7788d8;
          }
          else if (iVar5 == 0x2b) {
            xVar12 = xRam000000011d7788e0;
          }
          else if (iVar5 == 0x2c) {
            xVar12 = xRam000000011d7788e8;
          }
          else if (iVar5 == 0x2d) {
            xVar12 = xRam000000011d7788f0;
          }
          else if (iVar5 == 0x2e) {
            xVar12 = xRam000000011d7788f8;
          }
          else if (iVar5 == 0x2f) {
            xVar12 = xRam000000011d778900;
          }
          else if (iVar5 == 0x30) {
            xVar12 = xRam000000011d778908;
          }
          else if (iVar5 == 0x31) {
            xVar12 = xRam000000011d778910;
          }
          else if (iVar5 == 0x32) {
            xVar12 = xRam000000011d778918;
          }
          else if (iVar5 == 0x33) {
            xVar12 = xRam000000011d778920;
          }
          else {
            xVar12 = xRam000000011d778930;
            if (iVar5 != 0x34) {
              xVar12 = xRam000000011d778928;
            }
          }
          if (uVar16 == 2) {
            xVar14 = xRam000000011d778940;
          }
          else if (uVar16 == 3) {
            xVar14 = xRam000000011d778938;
          }
          else if (uVar16 == 4) {
            xVar14 = xRam000000011d778948;
          }
          else if (uVar16 == 5) {
            xVar14 = xRam000000011d778950;
          }
          else if (uVar16 == 6) {
            xVar14 = xRam000000011d778958;
          }
          else if (uVar16 == 8) {
            xVar14 = xRam000000011d778960;
          }
          else if (uVar16 == 9) {
            xVar14 = xRam000000011d778968;
          }
          else if (uVar16 == 10) {
            xVar14 = xRam000000011d778970;
          }
          else if (uVar16 == 0xb) {
            xVar14 = xRam000000011d778978;
          }
          else if (uVar16 == 0xc) {
            xVar14 = xRam000000011d778980;
          }
          else if (uVar16 == 0xf) {
            xVar14 = xRam000000011d778988;
          }
          else if (uVar16 == 0x10) {
            xVar14 = xRam000000011d778990;
          }
          else if (uVar16 == 0x11) {
            xVar14 = xRam000000011d778998;
          }
          else if (uVar16 == 0x12) {
            xVar14 = xRam000000011d7789a0;
          }
          else if (uVar16 == 0x13) {
            xVar14 = xRam000000011d7789a8;
          }
          else if (uVar16 == 0x15) {
            xVar14 = xRam000000011d7789b0;
          }
          else if (uVar16 == 0x16) {
            xVar14 = xRam000000011d7789b8;
          }
          else if (uVar16 == 0x17) {
            xVar14 = xRam000000011d7789c0;
          }
          else if (uVar16 == 0x18) {
            xVar14 = xRam000000011d7789c8;
          }
          else if (uVar16 == 0x19) {
            xVar14 = xRam000000011d7789d0;
          }
          else {
            xVar14 = xRam000000011d7789d8;
            if (uVar16 != 0x1b) {
              xVar14 = xRam000000011d778928;
            }
          }
          (*pcVar8)(xRam000000011d778aa0,CONCAT44(xStack_4,xStack_8),xRam000000011d7789f0,0x224,xVar12,xVar14,
                    param_1[1]);
        }
        *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
      }
      if (iVar5 == 1) {
        xVar12 = xRam000000011d778798;
      }
      else if (iVar5 == 2) {
        xVar12 = xRam000000011d778790;
      }
      else if (iVar5 == 3) {
        xVar12 = xRam000000011d7787a0;
      }
      else if (iVar5 == 4) {
        xVar12 = xRam000000011d7787a8;
      }
      else if (iVar5 == 5) {
        xVar12 = xRam000000011d7787b0;
      }
      else if (iVar5 == 6) {
        xVar12 = xRam000000011d7787b8;
      }
      else if (iVar5 == 7) {
        xVar12 = xRam000000011d7787c0;
      }
      else if (iVar5 == 8) {
        xVar12 = xRam000000011d7787c8;
      }
      else if (iVar5 == 9) {
        xVar12 = xRam000000011d7787d0;
      }
      else if (iVar5 == 10) {
        xVar12 = xRam000000011d7787d8;
      }
      else if (iVar5 == 0xb) {
        xVar12 = xRam000000011d7787e0;
      }
      else if (iVar5 == 0xc) {
        xVar12 = xRam000000011d7787e8;
      }
      else if (iVar5 == 0xd) {
        xVar12 = xRam000000011d7787f0;
      }
      else if (iVar5 == 0xe) {
        xVar12 = xRam000000011d7787f8;
      }
      else if (iVar5 == 0xf) {
        xVar12 = xRam000000011d778800;
      }
      else if (iVar5 == 0x10) {
        xVar12 = xRam000000011d778808;
      }
      else if (iVar5 == 0x11) {
        xVar12 = xRam000000011d778810;
      }
      else if (iVar5 == 0x12) {
        xVar12 = xRam000000011d778818;
      }
      else if (iVar5 == 0x13) {
        xVar12 = xRam000000011d778820;
      }
      else if (iVar5 == 0x14) {
        xVar12 = xRam000000011d778828;
      }
      else if (iVar5 == 0x15) {
        xVar12 = xRam000000011d778830;
      }
      else if (iVar5 == 0x16) {
        xVar12 = xRam000000011d778838;
      }
      else if (iVar5 == 0x17) {
        xVar12 = xRam000000011d778840;
      }
      else if (iVar5 == 0x18) {
        xVar12 = xRam000000011d778848;
      }
      else if (iVar5 == 0x19) {
        xVar12 = xRam000000011d778850;
      }
      else if (iVar5 == 0x1a) {
        xVar12 = xRam000000011d778858;
      }
      else if (iVar5 == 0x1b) {
        xVar12 = xRam000000011d778860;
      }
      else if (iVar5 == 0x1c) {
        xVar12 = xRam000000011d778868;
      }
      else if (iVar5 == 0x1d) {
        xVar12 = xRam000000011d778870;
      }
      else if (iVar5 == 0x1e) {
        xVar12 = xRam000000011d778878;
      }
      else if (iVar5 == 0x1f) {
        xVar12 = xRam000000011d778880;
      }
      else if (iVar5 == 0x20) {
        xVar12 = xRam000000011d778888;
      }
      else if (iVar5 == 0x21) {
        xVar12 = xRam000000011d778890;
      }
      else if (iVar5 == 0x22) {
        xVar12 = xRam000000011d778898;
      }
      else if (iVar5 == 0x23) {
        xVar12 = xRam000000011d7788a0;
      }
      else if (iVar5 == 0x24) {
        xVar12 = xRam000000011d7788a8;
      }
      else if (iVar5 == 0x25) {
        xVar12 = xRam000000011d7788b0;
      }
      else if (iVar5 == 0x26) {
        xVar12 = xRam000000011d7788b8;
      }
      else if (iVar5 == 0x27) {
        xVar12 = xRam000000011d7788c0;
      }
      else if (iVar5 == 0x28) {
        xVar12 = xRam000000011d7788c8;
      }
      else if (iVar5 == 0x29) {
        xVar12 = xRam000000011d7788d0;
      }
      else if (iVar5 == 0x2a) {
        xVar12 = xRam000000011d7788d8;
      }
      else if (iVar5 == 0x2b) {
        xVar12 = xRam000000011d7788e0;
      }
      else if (iVar5 == 0x2c) {
        xVar12 = xRam000000011d7788e8;
      }
      else if (iVar5 == 0x2d) {
        xVar12 = xRam000000011d7788f0;
      }
      else if (iVar5 == 0x2e) {
        xVar12 = xRam000000011d7788f8;
      }
      else if (iVar5 == 0x2f) {
        xVar12 = xRam000000011d778900;
      }
      else if (iVar5 == 0x30) {
        xVar12 = xRam000000011d778908;
      }
      else if (iVar5 == 0x31) {
        xVar12 = xRam000000011d778910;
      }
      else if (iVar5 == 0x32) {
        xVar12 = xRam000000011d778918;
      }
      else if (iVar5 == 0x33) {
        xVar12 = xRam000000011d778920;
      }
      else {
        xVar12 = xRam000000011d778930;
        if (iVar5 != 0x34) {
          xVar12 = xRam000000011d778928;
        }
      }
      if (uVar16 == 2) {
        xVar14 = xRam000000011d778940;
      }
      else if (uVar16 == 3) {
        xVar14 = xRam000000011d778938;
      }
      else if (uVar16 == 4) {
        xVar14 = xRam000000011d778948;
      }
      else if (uVar16 == 5) {
        xVar14 = xRam000000011d778950;
      }
      else if (uVar16 == 6) {
        xVar14 = xRam000000011d778958;
      }
      else if (uVar16 == 8) {
        xVar14 = xRam000000011d778960;
      }
      else if (uVar16 == 9) {
        xVar14 = xRam000000011d778968;
      }
      else if (uVar16 == 10) {
        xVar14 = xRam000000011d778970;
      }
      else if (uVar16 == 0xb) {
        xVar14 = xRam000000011d778978;
      }
      else if (uVar16 == 0xc) {
        xVar14 = xRam000000011d778980;
      }
      else if (uVar16 == 0xf) {
        xVar14 = xRam000000011d778988;
      }
      else if (uVar16 == 0x10) {
        xVar14 = xRam000000011d778990;
      }
      else if (uVar16 == 0x11) {
        xVar14 = xRam000000011d778998;
      }
      else if (uVar16 == 0x12) {
        xVar14 = xRam000000011d7789a0;
      }
      else if (uVar16 == 0x13) {
        xVar14 = xRam000000011d7789a8;
      }
      else if (uVar16 == 0x15) {
        xVar14 = xRam000000011d7789b0;
      }
      else if (uVar16 == 0x16) {
        xVar14 = xRam000000011d7789b8;
      }
      else if (uVar16 == 0x17) {
        xVar14 = xRam000000011d7789c0;
      }
      else if (uVar16 == 0x18) {
        xVar14 = xRam000000011d7789c8;
      }
      else if (uVar16 == 0x19) {
        xVar14 = xRam000000011d7789d0;
      }
      else {
        xVar14 = xRam000000011d7789d8;
        if (uVar16 != 0x1b) {
          xVar14 = xRam000000011d778928;
        }
      }
      func_0x00011ca37134(0,xRam000000011d778a10,0x224,xRam000000011d778aa8,xVar12,xVar14,param_1[1]);
      *(xunknown1 *)(iVar19 + 0x22b0) = 0;
      func_0x00011da354c0(xStack_14,iStack_10);
      return iVar5;
    }
    if (iVar5 == 0xc) {
      iVar5 = 0x2f;
    }
    if ((*(uint2 *)*pxRam000000011d7789e0 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) && (iVar6 = func_0x00011da31800(&xStack_8), iVar6 == 0))
         && (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
      {
        if (iVar5 == 1) {
          xVar12 = xRam000000011d778798;
        }
        else if (iVar5 == 2) {
          xVar12 = xRam000000011d778790;
        }
        else if (iVar5 == 3) {
          xVar12 = xRam000000011d7787a0;
        }
        else if (iVar5 == 4) {
          xVar12 = xRam000000011d7787a8;
        }
        else if (iVar5 == 5) {
          xVar12 = xRam000000011d7787b0;
        }
        else if (iVar5 == 6) {
          xVar12 = xRam000000011d7787b8;
        }
        else if (iVar5 == 7) {
          xVar12 = xRam000000011d7787c0;
        }
        else if (iVar5 == 8) {
          xVar12 = xRam000000011d7787c8;
        }
        else if (iVar5 == 9) {
          xVar12 = xRam000000011d7787d0;
        }
        else if (iVar5 == 10) {
          xVar12 = xRam000000011d7787d8;
        }
        else if (iVar5 == 0xb) {
          xVar12 = xRam000000011d7787e0;
        }
        else if (iVar5 == 0xd) {
          xVar12 = xRam000000011d7787f0;
        }
        else if (iVar5 == 0xe) {
          xVar12 = xRam000000011d7787f8;
        }
        else if (iVar5 == 0xf) {
          xVar12 = xRam000000011d778800;
        }
        else if (iVar5 == 0x10) {
          xVar12 = xRam000000011d778808;
        }
        else if (iVar5 == 0x11) {
          xVar12 = xRam000000011d778810;
        }
        else if (iVar5 == 0x12) {
          xVar12 = xRam000000011d778818;
        }
        else if (iVar5 == 0x13) {
          xVar12 = xRam000000011d778820;
        }
        else if (iVar5 == 0x14) {
          xVar12 = xRam000000011d778828;
        }
        else if (iVar5 == 0x15) {
          xVar12 = xRam000000011d778830;
        }
        else if (iVar5 == 0x16) {
          xVar12 = xRam000000011d778838;
        }
        else if (iVar5 == 0x17) {
          xVar12 = xRam000000011d778840;
        }
        else if (iVar5 == 0x18) {
          xVar12 = xRam000000011d778848;
        }
        else if (iVar5 == 0x19) {
          xVar12 = xRam000000011d778850;
        }
        else if (iVar5 == 0x1a) {
          xVar12 = xRam000000011d778858;
        }
        else if (iVar5 == 0x1b) {
          xVar12 = xRam000000011d778860;
        }
        else if (iVar5 == 0x1c) {
          xVar12 = xRam000000011d778868;
        }
        else if (iVar5 == 0x1d) {
          xVar12 = xRam000000011d778870;
        }
        else if (iVar5 == 0x1e) {
          xVar12 = xRam000000011d778878;
        }
        else if (iVar5 == 0x1f) {
          xVar12 = xRam000000011d778880;
        }
        else if (iVar5 == 0x20) {
          xVar12 = xRam000000011d778888;
        }
        else if (iVar5 == 0x21) {
          xVar12 = xRam000000011d778890;
        }
        else if (iVar5 == 0x22) {
          xVar12 = xRam000000011d778898;
        }
        else if (iVar5 == 0x23) {
          xVar12 = xRam000000011d7788a0;
        }
        else if (iVar5 == 0x24) {
          xVar12 = xRam000000011d7788a8;
        }
        else if (iVar5 == 0x25) {
          xVar12 = xRam000000011d7788b0;
        }
        else if (iVar5 == 0x26) {
          xVar12 = xRam000000011d7788b8;
        }
        else if (iVar5 == 0x27) {
          xVar12 = xRam000000011d7788c0;
        }
        else if (iVar5 == 0x28) {
          xVar12 = xRam000000011d7788c8;
        }
        else if (iVar5 == 0x29) {
          xVar12 = xRam000000011d7788d0;
        }
        else if (iVar5 == 0x2a) {
          xVar12 = xRam000000011d7788d8;
        }
        else if (iVar5 == 0x2b) {
          xVar12 = xRam000000011d7788e0;
        }
        else if (iVar5 == 0x2c) {
          xVar12 = xRam000000011d7788e8;
        }
        else if (iVar5 == 0x2d) {
          xVar12 = xRam000000011d7788f0;
        }
        else if (iVar5 == 0x2e) {
          xVar12 = xRam000000011d7788f8;
        }
        else if (iVar5 == 0x2f) {
          xVar12 = xRam000000011d778900;
        }
        else if (iVar5 == 0x30) {
          xVar12 = xRam000000011d778908;
        }
        else if (iVar5 == 0x31) {
          xVar12 = xRam000000011d778910;
        }
        else if (iVar5 == 0x32) {
          xVar12 = xRam000000011d778918;
        }
        else if (iVar5 == 0x33) {
          xVar12 = xRam000000011d778920;
        }
        else {
          xVar12 = xRam000000011d778930;
          if (iVar5 != 0x34) {
            xVar12 = xRam000000011d778928;
          }
        }
        if (uVar16 == 2) {
          xVar14 = xRam000000011d778940;
        }
        else if (uVar16 == 3) {
          xVar14 = xRam000000011d778938;
        }
        else if (uVar16 == 4) {
          xVar14 = xRam000000011d778948;
        }
        else if (uVar16 == 5) {
          xVar14 = xRam000000011d778950;
        }
        else if (uVar16 == 6) {
          xVar14 = xRam000000011d778958;
        }
        else if (uVar16 == 8) {
          xVar14 = xRam000000011d778960;
        }
        else if (uVar16 == 9) {
          xVar14 = xRam000000011d778968;
        }
        else if (uVar16 == 10) {
          xVar14 = xRam000000011d778970;
        }
        else if (uVar16 == 0xb) {
          xVar14 = xRam000000011d778978;
        }
        else if (uVar16 == 0xc) {
          xVar14 = xRam000000011d778980;
        }
        else if (uVar16 == 0xf) {
          xVar14 = xRam000000011d778988;
        }
        else if (uVar16 == 0x10) {
          xVar14 = xRam000000011d778990;
        }
        else if (uVar16 == 0x11) {
          xVar14 = xRam000000011d778998;
        }
        else if (uVar16 == 0x12) {
          xVar14 = xRam000000011d7789a0;
        }
        else if (uVar16 == 0x13) {
          xVar14 = xRam000000011d7789a8;
        }
        else if (uVar16 == 0x15) {
          xVar14 = xRam000000011d7789b0;
        }
        else if (uVar16 == 0x16) {
          xVar14 = xRam000000011d7789b8;
        }
        else if (uVar16 == 0x17) {
          xVar14 = xRam000000011d7789c0;
        }
        else if (uVar16 == 0x18) {
          xVar14 = xRam000000011d7789c8;
        }
        else if (uVar16 == 0x19) {
          xVar14 = xRam000000011d7789d0;
        }
        else {
          xVar14 = xRam000000011d7789d8;
          if (uVar16 != 0x1b) {
            xVar14 = xRam000000011d778928;
          }
        }
        (*pcVar8)(xRam000000011d778a90,CONCAT44(xStack_4,xStack_8),xRam000000011d7789f0,0x1d1,xVar12,xVar14,param_1[1]
                 );
      }
      *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
    }
    if (iVar5 == 1) {
      xVar12 = xRam000000011d778798;
    }
    else if (iVar5 == 2) {
      xVar12 = xRam000000011d778790;
    }
    else if (iVar5 == 3) {
      xVar12 = xRam000000011d7787a0;
    }
    else if (iVar5 == 4) {
      xVar12 = xRam000000011d7787a8;
    }
    else if (iVar5 == 5) {
      xVar12 = xRam000000011d7787b0;
    }
    else if (iVar5 == 6) {
      xVar12 = xRam000000011d7787b8;
    }
    else if (iVar5 == 7) {
      xVar12 = xRam000000011d7787c0;
    }
    else if (iVar5 == 8) {
      xVar12 = xRam000000011d7787c8;
    }
    else if (iVar5 == 9) {
      xVar12 = xRam000000011d7787d0;
    }
    else if (iVar5 == 10) {
      xVar12 = xRam000000011d7787d8;
    }
    else if (iVar5 == 0xb) {
      xVar12 = xRam000000011d7787e0;
    }
    else if (iVar5 == 0xd) {
      xVar12 = xRam000000011d7787f0;
    }
    else if (iVar5 == 0xe) {
      xVar12 = xRam000000011d7787f8;
    }
    else if (iVar5 == 0xf) {
      xVar12 = xRam000000011d778800;
    }
    else if (iVar5 == 0x10) {
      xVar12 = xRam000000011d778808;
    }
    else if (iVar5 == 0x11) {
      xVar12 = xRam000000011d778810;
    }
    else if (iVar5 == 0x12) {
      xVar12 = xRam000000011d778818;
    }
    else if (iVar5 == 0x13) {
      xVar12 = xRam000000011d778820;
    }
    else if (iVar5 == 0x14) {
      xVar12 = xRam000000011d778828;
    }
    else if (iVar5 == 0x15) {
      xVar12 = xRam000000011d778830;
    }
    else if (iVar5 == 0x16) {
      xVar12 = xRam000000011d778838;
    }
    else if (iVar5 == 0x17) {
      xVar12 = xRam000000011d778840;
    }
    else if (iVar5 == 0x18) {
      xVar12 = xRam000000011d778848;
    }
    else if (iVar5 == 0x19) {
      xVar12 = xRam000000011d778850;
    }
    else if (iVar5 == 0x1a) {
      xVar12 = xRam000000011d778858;
    }
    else if (iVar5 == 0x1b) {
      xVar12 = xRam000000011d778860;
    }
    else if (iVar5 == 0x1c) {
      xVar12 = xRam000000011d778868;
    }
    else if (iVar5 == 0x1d) {
      xVar12 = xRam000000011d778870;
    }
    else if (iVar5 == 0x1e) {
      xVar12 = xRam000000011d778878;
    }
    else if (iVar5 == 0x1f) {
      xVar12 = xRam000000011d778880;
    }
    else if (iVar5 == 0x20) {
      xVar12 = xRam000000011d778888;
    }
    else if (iVar5 == 0x21) {
      xVar12 = xRam000000011d778890;
    }
    else if (iVar5 == 0x22) {
      xVar12 = xRam000000011d778898;
    }
    else if (iVar5 == 0x23) {
      xVar12 = xRam000000011d7788a0;
    }
    else if (iVar5 == 0x24) {
      xVar12 = xRam000000011d7788a8;
    }
    else if (iVar5 == 0x25) {
      xVar12 = xRam000000011d7788b0;
    }
    else if (iVar5 == 0x26) {
      xVar12 = xRam000000011d7788b8;
    }
    else if (iVar5 == 0x27) {
      xVar12 = xRam000000011d7788c0;
    }
    else if (iVar5 == 0x28) {
      xVar12 = xRam000000011d7788c8;
    }
    else if (iVar5 == 0x29) {
      xVar12 = xRam000000011d7788d0;
    }
    else if (iVar5 == 0x2a) {
      xVar12 = xRam000000011d7788d8;
    }
    else if (iVar5 == 0x2b) {
      xVar12 = xRam000000011d7788e0;
    }
    else if (iVar5 == 0x2c) {
      xVar12 = xRam000000011d7788e8;
    }
    else if (iVar5 == 0x2d) {
      xVar12 = xRam000000011d7788f0;
    }
    else if (iVar5 == 0x2e) {
      xVar12 = xRam000000011d7788f8;
    }
    else if (iVar5 == 0x2f) {
      xVar12 = xRam000000011d778900;
    }
    else if (iVar5 == 0x30) {
      xVar12 = xRam000000011d778908;
    }
    else if (iVar5 == 0x31) {
      xVar12 = xRam000000011d778910;
    }
    else if (iVar5 == 0x32) {
      xVar12 = xRam000000011d778918;
    }
    else if (iVar5 == 0x33) {
      xVar12 = xRam000000011d778920;
    }
    else {
      xVar12 = xRam000000011d778930;
      if (iVar5 != 0x34) {
        xVar12 = xRam000000011d778928;
      }
    }
    if (uVar16 == 2) {
      xVar14 = xRam000000011d778940;
    }
    else if (uVar16 == 3) {
      xVar14 = xRam000000011d778938;
    }
    else if (uVar16 == 4) {
      xVar14 = xRam000000011d778948;
    }
    else if (uVar16 == 5) {
      xVar14 = xRam000000011d778950;
    }
    else if (uVar16 == 6) {
      xVar14 = xRam000000011d778958;
    }
    else if (uVar16 == 8) {
      xVar14 = xRam000000011d778960;
    }
    else if (uVar16 == 9) {
      xVar14 = xRam000000011d778968;
    }
    else if (uVar16 == 10) {
      xVar14 = xRam000000011d778970;
    }
    else if (uVar16 == 0xb) {
      xVar14 = xRam000000011d778978;
    }
    else if (uVar16 == 0xc) {
      xVar14 = xRam000000011d778980;
    }
    else if (uVar16 == 0xf) {
      xVar14 = xRam000000011d778988;
    }
    else if (uVar16 == 0x10) {
      xVar14 = xRam000000011d778990;
    }
    else if (uVar16 == 0x11) {
      xVar14 = xRam000000011d778998;
    }
    else if (uVar16 == 0x12) {
      xVar14 = xRam000000011d7789a0;
    }
    else if (uVar16 == 0x13) {
      xVar14 = xRam000000011d7789a8;
    }
    else if (uVar16 == 0x15) {
      xVar14 = xRam000000011d7789b0;
    }
    else if (uVar16 == 0x16) {
      xVar14 = xRam000000011d7789b8;
    }
    else if (uVar16 == 0x17) {
      xVar14 = xRam000000011d7789c0;
    }
    else if (uVar16 == 0x18) {
      xVar14 = xRam000000011d7789c8;
    }
    else if (uVar16 == 0x19) {
      xVar14 = xRam000000011d7789d0;
    }
    else {
      xVar14 = xRam000000011d7789d8;
      if (uVar16 != 0x1b) {
        xVar14 = xRam000000011d778928;
      }
    }
    xVar10 = 0x1d1;
    xVar13 = param_1[1];
    xVar11 = xRam000000011d778a98;
  }
  else {
    if ((*(uint2 *)*pxRam000000011d7789e0 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7789e8 >> 1 & 1) != 0) && (iVar6 = func_0x00011da31800(&xStack_8), iVar6 == 0)
           ) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
         (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        if (iVar5 == 1) {
          xVar12 = xRam000000011d778798;
        }
        else if (iVar5 == 2) {
          xVar12 = xRam000000011d778790;
        }
        else if (iVar5 == 3) {
          xVar12 = xRam000000011d7787a0;
        }
        else if (iVar5 == 4) {
          xVar12 = xRam000000011d7787a8;
        }
        else if (iVar5 == 5) {
          xVar12 = xRam000000011d7787b0;
        }
        else if (iVar5 == 6) {
          xVar12 = xRam000000011d7787b8;
        }
        else if (iVar5 == 7) {
          xVar12 = xRam000000011d7787c0;
        }
        else if (iVar5 == 8) {
          xVar12 = xRam000000011d7787c8;
        }
        else if (iVar5 == 9) {
          xVar12 = xRam000000011d7787d0;
        }
        else if (iVar5 == 10) {
          xVar12 = xRam000000011d7787d8;
        }
        else if (iVar5 == 0xb) {
          xVar12 = xRam000000011d7787e0;
        }
        else if (iVar5 == 0xc) {
          xVar12 = xRam000000011d7787e8;
        }
        else if (iVar5 == 0xd) {
          xVar12 = xRam000000011d7787f0;
        }
        else if (iVar5 == 0xe) {
          xVar12 = xRam000000011d7787f8;
        }
        else if (iVar5 == 0xf) {
          xVar12 = xRam000000011d778800;
        }
        else if (iVar5 == 0x10) {
          xVar12 = xRam000000011d778808;
        }
        else if (iVar5 == 0x11) {
          xVar12 = xRam000000011d778810;
        }
        else if (iVar5 == 0x12) {
          xVar12 = xRam000000011d778818;
        }
        else if (iVar5 == 0x13) {
          xVar12 = xRam000000011d778820;
        }
        else if (iVar5 == 0x14) {
          xVar12 = xRam000000011d778828;
        }
        else if (iVar5 == 0x15) {
          xVar12 = xRam000000011d778830;
        }
        else if (iVar5 == 0x16) {
          xVar12 = xRam000000011d778838;
        }
        else if (iVar5 == 0x17) {
          xVar12 = xRam000000011d778840;
        }
        else if (iVar5 == 0x18) {
          xVar12 = xRam000000011d778848;
        }
        else if (iVar5 == 0x19) {
          xVar12 = xRam000000011d778850;
        }
        else if (iVar5 == 0x1a) {
          xVar12 = xRam000000011d778858;
        }
        else if (iVar5 == 0x1b) {
          xVar12 = xRam000000011d778860;
        }
        else if (iVar5 == 0x1c) {
          xVar12 = xRam000000011d778868;
        }
        else if (iVar5 == 0x1d) {
          xVar12 = xRam000000011d778870;
        }
        else if (iVar5 == 0x1e) {
          xVar12 = xRam000000011d778878;
        }
        else if (iVar5 == 0x1f) {
          xVar12 = xRam000000011d778880;
        }
        else if (iVar5 == 0x20) {
          xVar12 = xRam000000011d778888;
        }
        else if (iVar5 == 0x21) {
          xVar12 = xRam000000011d778890;
        }
        else if (iVar5 == 0x22) {
          xVar12 = xRam000000011d778898;
        }
        else if (iVar5 == 0x23) {
          xVar12 = xRam000000011d7788a0;
        }
        else if (iVar5 == 0x24) {
          xVar12 = xRam000000011d7788a8;
        }
        else if (iVar5 == 0x25) {
          xVar12 = xRam000000011d7788b0;
        }
        else if (iVar5 == 0x26) {
          xVar12 = xRam000000011d7788b8;
        }
        else if (iVar5 == 0x27) {
          xVar12 = xRam000000011d7788c0;
        }
        else if (iVar5 == 0x28) {
          xVar12 = xRam000000011d7788c8;
        }
        else if (iVar5 == 0x29) {
          xVar12 = xRam000000011d7788d0;
        }
        else if (iVar5 == 0x2a) {
          xVar12 = xRam000000011d7788d8;
        }
        else if (iVar5 == 0x2b) {
          xVar12 = xRam000000011d7788e0;
        }
        else if (iVar5 == 0x2c) {
          xVar12 = xRam000000011d7788e8;
        }
        else if (iVar5 == 0x2d) {
          xVar12 = xRam000000011d7788f0;
        }
        else if (iVar5 == 0x2e) {
          xVar12 = xRam000000011d7788f8;
        }
        else if (iVar5 == 0x2f) {
          xVar12 = xRam000000011d778900;
        }
        else if (iVar5 == 0x30) {
          xVar12 = xRam000000011d778908;
        }
        else if (iVar5 == 0x31) {
          xVar12 = xRam000000011d778910;
        }
        else if (iVar5 == 0x32) {
          xVar12 = xRam000000011d778918;
        }
        else if (iVar5 == 0x33) {
          xVar12 = xRam000000011d778920;
        }
        else {
          xVar12 = xRam000000011d778930;
          if (iVar5 != 0x34) {
            xVar12 = xRam000000011d778928;
          }
        }
        if (uVar16 == 2) {
          xVar14 = xRam000000011d778940;
        }
        else if (uVar16 == 3) {
          xVar14 = xRam000000011d778938;
        }
        else if (uVar16 == 4) {
          xVar14 = xRam000000011d778948;
        }
        else if (uVar16 == 5) {
          xVar14 = xRam000000011d778950;
        }
        else if (uVar16 == 6) {
          xVar14 = xRam000000011d778958;
        }
        else if (uVar16 == 8) {
          xVar14 = xRam000000011d778960;
        }
        else if (uVar16 == 9) {
          xVar14 = xRam000000011d778968;
        }
        else if (uVar16 == 10) {
          xVar14 = xRam000000011d778970;
        }
        else if (uVar16 == 0xb) {
          xVar14 = xRam000000011d778978;
        }
        else if (uVar16 == 0xc) {
          xVar14 = xRam000000011d778980;
        }
        else if (uVar16 == 0xf) {
          xVar14 = xRam000000011d778988;
        }
        else if (uVar16 == 0x10) {
          xVar14 = xRam000000011d778990;
        }
        else if (uVar16 == 0x11) {
          xVar14 = xRam000000011d778998;
        }
        else if (uVar16 == 0x12) {
          xVar14 = xRam000000011d7789a0;
        }
        else if (uVar16 == 0x13) {
          xVar14 = xRam000000011d7789a8;
        }
        else if (uVar16 == 0x15) {
          xVar14 = xRam000000011d7789b0;
        }
        else if (uVar16 == 0x16) {
          xVar14 = xRam000000011d7789b8;
        }
        else if (uVar16 == 0x17) {
          xVar14 = xRam000000011d7789c0;
        }
        else if (uVar16 == 0x18) {
          xVar14 = xRam000000011d7789c8;
        }
        else if (uVar16 == 0x19) {
          xVar14 = xRam000000011d7789d0;
        }
        else {
          xVar14 = xRam000000011d7789d8;
          if (uVar16 != 0x1b) {
            xVar14 = xRam000000011d778928;
          }
        }
        (*pcVar8)(xRam000000011d778a80,CONCAT44(xStack_4,xStack_8),xRam000000011d7789f0,0x1c7,xVar12,xVar14,param_1[1]
                 );
      }
      *(int2 *)*pxRam000000011d778a00 = *(int2 *)*pxRam000000011d778a00 + 1;
    }
    if (iVar5 == 1) {
      xVar12 = xRam000000011d778798;
    }
    else if (iVar5 == 2) {
      xVar12 = xRam000000011d778790;
    }
    else if (iVar5 == 3) {
      xVar12 = xRam000000011d7787a0;
    }
    else if (iVar5 == 4) {
      xVar12 = xRam000000011d7787a8;
    }
    else if (iVar5 == 5) {
      xVar12 = xRam000000011d7787b0;
    }
    else if (iVar5 == 6) {
      xVar12 = xRam000000011d7787b8;
    }
    else if (iVar5 == 7) {
      xVar12 = xRam000000011d7787c0;
    }
    else if (iVar5 == 8) {
      xVar12 = xRam000000011d7787c8;
    }
    else if (iVar5 == 9) {
      xVar12 = xRam000000011d7787d0;
    }
    else if (iVar5 == 10) {
      xVar12 = xRam000000011d7787d8;
    }
    else if (iVar5 == 0xb) {
      xVar12 = xRam000000011d7787e0;
    }
    else if (iVar5 == 0xc) {
      xVar12 = xRam000000011d7787e8;
    }
    else if (iVar5 == 0xd) {
      xVar12 = xRam000000011d7787f0;
    }
    else if (iVar5 == 0xe) {
      xVar12 = xRam000000011d7787f8;
    }
    else if (iVar5 == 0xf) {
      xVar12 = xRam000000011d778800;
    }
    else if (iVar5 == 0x10) {
      xVar12 = xRam000000011d778808;
    }
    else if (iVar5 == 0x11) {
      xVar12 = xRam000000011d778810;
    }
    else if (iVar5 == 0x12) {
      xVar12 = xRam000000011d778818;
    }
    else if (iVar5 == 0x13) {
      xVar12 = xRam000000011d778820;
    }
    else if (iVar5 == 0x14) {
      xVar12 = xRam000000011d778828;
    }
    else if (iVar5 == 0x15) {
      xVar12 = xRam000000011d778830;
    }
    else if (iVar5 == 0x16) {
      xVar12 = xRam000000011d778838;
    }
    else if (iVar5 == 0x17) {
      xVar12 = xRam000000011d778840;
    }
    else if (iVar5 == 0x18) {
      xVar12 = xRam000000011d778848;
    }
    else if (iVar5 == 0x19) {
      xVar12 = xRam000000011d778850;
    }
    else if (iVar5 == 0x1a) {
      xVar12 = xRam000000011d778858;
    }
    else if (iVar5 == 0x1b) {
      xVar12 = xRam000000011d778860;
    }
    else if (iVar5 == 0x1c) {
      xVar12 = xRam000000011d778868;
    }
    else if (iVar5 == 0x1d) {
      xVar12 = xRam000000011d778870;
    }
    else if (iVar5 == 0x1e) {
      xVar12 = xRam000000011d778878;
    }
    else if (iVar5 == 0x1f) {
      xVar12 = xRam000000011d778880;
    }
    else if (iVar5 == 0x20) {
      xVar12 = xRam000000011d778888;
    }
    else if (iVar5 == 0x21) {
      xVar12 = xRam000000011d778890;
    }
    else if (iVar5 == 0x22) {
      xVar12 = xRam000000011d778898;
    }
    else if (iVar5 == 0x23) {
      xVar12 = xRam000000011d7788a0;
    }
    else if (iVar5 == 0x24) {
      xVar12 = xRam000000011d7788a8;
    }
    else if (iVar5 == 0x25) {
      xVar12 = xRam000000011d7788b0;
    }
    else if (iVar5 == 0x26) {
      xVar12 = xRam000000011d7788b8;
    }
    else if (iVar5 == 0x27) {
      xVar12 = xRam000000011d7788c0;
    }
    else if (iVar5 == 0x28) {
      xVar12 = xRam000000011d7788c8;
    }
    else if (iVar5 == 0x29) {
      xVar12 = xRam000000011d7788d0;
    }
    else if (iVar5 == 0x2a) {
      xVar12 = xRam000000011d7788d8;
    }
    else if (iVar5 == 0x2b) {
      xVar12 = xRam000000011d7788e0;
    }
    else if (iVar5 == 0x2c) {
      xVar12 = xRam000000011d7788e8;
    }
    else if (iVar5 == 0x2d) {
      xVar12 = xRam000000011d7788f0;
    }
    else if (iVar5 == 0x2e) {
      xVar12 = xRam000000011d7788f8;
    }
    else if (iVar5 == 0x2f) {
      xVar12 = xRam000000011d778900;
    }
    else if (iVar5 == 0x30) {
      xVar12 = xRam000000011d778908;
    }
    else if (iVar5 == 0x31) {
      xVar12 = xRam000000011d778910;
    }
    else if (iVar5 == 0x32) {
      xVar12 = xRam000000011d778918;
    }
    else if (iVar5 == 0x33) {
      xVar12 = xRam000000011d778920;
    }
    else {
      xVar12 = xRam000000011d778930;
      if (iVar5 != 0x34) {
        xVar12 = xRam000000011d778928;
      }
    }
    if (uVar16 == 2) {
      xVar14 = xRam000000011d778940;
    }
    else if (uVar16 == 3) {
      xVar14 = xRam000000011d778938;
    }
    else if (uVar16 == 4) {
      xVar14 = xRam000000011d778948;
    }
    else if (uVar16 == 5) {
      xVar14 = xRam000000011d778950;
    }
    else if (uVar16 == 6) {
      xVar14 = xRam000000011d778958;
    }
    else if (uVar16 == 8) {
      xVar14 = xRam000000011d778960;
    }
    else if (uVar16 == 9) {
      xVar14 = xRam000000011d778968;
    }
    else if (uVar16 == 10) {
      xVar14 = xRam000000011d778970;
    }
    else if (uVar16 == 0xb) {
      xVar14 = xRam000000011d778978;
    }
    else if (uVar16 == 0xc) {
      xVar14 = xRam000000011d778980;
    }
    else if (uVar16 == 0xf) {
      xVar14 = xRam000000011d778988;
    }
    else if (uVar16 == 0x10) {
      xVar14 = xRam000000011d778990;
    }
    else if (uVar16 == 0x11) {
      xVar14 = xRam000000011d778998;
    }
    else if (uVar16 == 0x12) {
      xVar14 = xRam000000011d7789a0;
    }
    else if (uVar16 == 0x13) {
      xVar14 = xRam000000011d7789a8;
    }
    else if (uVar16 == 0x15) {
      xVar14 = xRam000000011d7789b0;
    }
    else if (uVar16 == 0x16) {
      xVar14 = xRam000000011d7789b8;
    }
    else if (uVar16 == 0x17) {
      xVar14 = xRam000000011d7789c0;
    }
    else if (uVar16 == 0x18) {
      xVar14 = xRam000000011d7789c8;
    }
    else if (uVar16 == 0x19) {
      xVar14 = xRam000000011d7789d0;
    }
    else {
      xVar14 = xRam000000011d7789d8;
      if (uVar16 != 0x1b) {
        xVar14 = xRam000000011d778928;
      }
    }
    xVar10 = 0x1c7;
    xVar13 = param_1[1];
    xVar11 = xRam000000011d778a88;
  }
  func_0x00011ca37134(0,xRam000000011d778a10,xVar10,xVar11,xVar12,xVar14,xVar13);
  return iVar5;
}
