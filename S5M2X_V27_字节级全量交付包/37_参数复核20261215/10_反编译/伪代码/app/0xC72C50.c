
int4 F_C72C50(int8 param_1,char param_2,int8 param_3)

{
  uint4 uVar1;
  char cVar2;
  int2 iVar3;
  uint2 uVar4;
  uint2 uVar5;
  xunknown8 *pxVar6;
  uint4 uVar7;
  xunknown4 xVar8;
  int4 iVar9;
  uint4 uVar10;
  int4 iVar11;
  uint4 *puVar12;
  xunknown2 *pxVar13;
  uint4 *puVar14;
  code *pcVar15;
  xunknown1 xVar16;
  int2 *piVar17;
  xunknown8 xVar18;
  xunknown8 xVar19;
  int8 iVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint4 uVar23;
  int8 iVar24;
  uint8 uVar25;
  xunknown4 xStack_14;
  uint8 uStack_10;
  xunknown4 xStack_8;
  
  pxVar6 = pxRam000000011d6ac598;
  if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) == 0) {
    if ((param_1 != 0) && (param_3 != 0 || param_2 == '\0')) goto code_r0x00011d6a8d28;
  }
  else {
    if (((*(uint2 *)*pxRam000000011d6ac5a0 >> 2 & 1) == 0) || (*(int2 *)*pxRam000000011d6ac5b0 == 0)) {
      if ((param_1 != 0) && (param_3 != 0 || param_2 == '\0')) goto code_r0x00011d6a8d28;
    }
    else {
      iVar9 = func_0x00011da31800(&uStack_10);
      if (iVar9 == 0) {
        if (((*(uint2 *)*pxVar6 >> 1 & 1) != 0) && (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0))
        {
          iVar9 = *(int4 *)(param_1 + 8);
          if (iVar9 == 0) {
            xVar18 = xRam000000011d6ac1a8;
          }
          else if (iVar9 == 1) {
            xVar18 = xRam000000011d6ac1a0;
          }
          else if (iVar9 == 2) {
            xVar18 = xRam000000011d6ac1b0;
          }
          else if (iVar9 == 3) {
            xVar18 = xRam000000011d6ac1b8;
          }
          else if (iVar9 == 4) {
            xVar18 = xRam000000011d6ac1c0;
          }
          else if (iVar9 == 5) {
            xVar18 = xRam000000011d6ac1c8;
          }
          else if (iVar9 == 6) {
            xVar18 = xRam000000011d6ac1d0;
          }
          else if (iVar9 == 7) {
            xVar18 = xRam000000011d6ac1d8;
          }
          else if (iVar9 == 8) {
            xVar18 = xRam000000011d6ac1e0;
          }
          else if (iVar9 == 9) {
            xVar18 = xRam000000011d6ac1e8;
          }
          else if (iVar9 == 10) {
            xVar18 = xRam000000011d6ac1f0;
          }
          else if (iVar9 == 0xb) {
            xVar18 = xRam000000011d6ac1f8;
          }
          else if (iVar9 == 0xc) {
            xVar18 = xRam000000011d6ac200;
          }
          else if (iVar9 == 0xd) {
            xVar18 = xRam000000011d6ac208;
          }
          else if (iVar9 == 0xe) {
            xVar18 = xRam000000011d6ac210;
          }
          else if (iVar9 == 0xf) {
            xVar18 = xRam000000011d6ac218;
          }
          else if (iVar9 == 0x10) {
            xVar18 = xRam000000011d6ac220;
          }
          else if (iVar9 == 0x11) {
            xVar18 = xRam000000011d6ac228;
          }
          else if (iVar9 == 0x12) {
            xVar18 = xRam000000011d6ac230;
          }
          else if (iVar9 == 0x13) {
            xVar18 = xRam000000011d6ac238;
          }
          else if (iVar9 == 0x14) {
            xVar18 = xRam000000011d6ac240;
          }
          else if (iVar9 == 0x15) {
            xVar18 = xRam000000011d6ac248;
          }
          else if (iVar9 == 0x16) {
            xVar18 = xRam000000011d6ac250;
          }
          else if (iVar9 == 0x17) {
            xVar18 = xRam000000011d6ac258;
          }
          else if (iVar9 == 0x18) {
            xVar18 = xRam000000011d6ac260;
          }
          else if (iVar9 == 0x19) {
            xVar18 = xRam000000011d6ac268;
          }
          else if (iVar9 == 0x1a) {
            xVar18 = xRam000000011d6ac270;
          }
          else if (iVar9 == 0x1b) {
            xVar18 = xRam000000011d6ac278;
          }
          else if (iVar9 == 0x1c) {
            xVar18 = xRam000000011d6ac280;
          }
          else if (iVar9 == 0x1d) {
            xVar18 = xRam000000011d6ac288;
          }
          else if (iVar9 == 0x1e) {
            xVar18 = xRam000000011d6ac290;
          }
          else if (iVar9 == 0x1f) {
            xVar18 = xRam000000011d6ac298;
          }
          else if (iVar9 == 0x20) {
            xVar18 = xRam000000011d6ac2a0;
          }
          else if (iVar9 == 0x21) {
            xVar18 = xRam000000011d6ac2a8;
          }
          else if (iVar9 == 0x22) {
            xVar18 = xRam000000011d6ac2b0;
          }
          else if (iVar9 == 0x23) {
            xVar18 = xRam000000011d6ac2b8;
          }
          else if (iVar9 == 0x24) {
            xVar18 = xRam000000011d6ac2c0;
          }
          else if (iVar9 == 0x25) {
            xVar18 = xRam000000011d6ac2c8;
          }
          else if (iVar9 == 0x26) {
            xVar18 = xRam000000011d6ac2d0;
          }
          else if (iVar9 == 0x27) {
            xVar18 = xRam000000011d6ac2d8;
          }
          else if (iVar9 == 0x28) {
            xVar18 = xRam000000011d6ac2e0;
          }
          else if (iVar9 == 0x29) {
            xVar18 = xRam000000011d6ac2e8;
          }
          else if (iVar9 == 0x2a) {
            xVar18 = xRam000000011d6ac2f0;
          }
          else if (iVar9 == 0x2b) {
            xVar18 = xRam000000011d6ac2f8;
          }
          else if (iVar9 == 0x2c) {
            xVar18 = xRam000000011d6ac300;
          }
          else if (iVar9 == 0x2d) {
            xVar18 = xRam000000011d6ac308;
          }
          else if (iVar9 == 0x2e) {
            xVar18 = xRam000000011d6ac310;
          }
          else if (iVar9 == 0x2f) {
            xVar18 = xRam000000011d6ac318;
          }
          else if (iVar9 == 0x30) {
            xVar18 = xRam000000011d6ac320;
          }
          else if (iVar9 == 0x31) {
            xVar18 = xRam000000011d6ac328;
          }
          else if (iVar9 == 0x32) {
            xVar18 = xRam000000011d6ac330;
          }
          else if (iVar9 == 0x33) {
            xVar18 = xRam000000011d6ac338;
          }
          else if (iVar9 == 0x34) {
            xVar18 = xRam000000011d6ac340;
          }
          else if (iVar9 == 0x35) {
            xVar18 = xRam000000011d6ac348;
          }
          else if (iVar9 == 0x36) {
            xVar18 = xRam000000011d6ac350;
          }
          else if (iVar9 == 0x37) {
            xVar18 = xRam000000011d6ac358;
          }
          else if (iVar9 == 0x38) {
            xVar18 = xRam000000011d6ac360;
          }
          else if (iVar9 == 0x39) {
            xVar18 = xRam000000011d6ac368;
          }
          else if (iVar9 == 0x3a) {
            xVar18 = xRam000000011d6ac370;
          }
          else if (iVar9 == 0x3b) {
            xVar18 = xRam000000011d6ac378;
          }
          else if (iVar9 == 0x3c) {
            xVar18 = xRam000000011d6ac380;
          }
          else if (iVar9 == 0x3d) {
            xVar18 = xRam000000011d6ac388;
          }
          else if (iVar9 == 0x3e) {
            xVar18 = xRam000000011d6ac390;
          }
          else if (iVar9 == 0x3f) {
            xVar18 = xRam000000011d6ac398;
          }
          else if (iVar9 == 0x40) {
            xVar18 = xRam000000011d6ac3a0;
          }
          else if (iVar9 == 0x41) {
            xVar18 = xRam000000011d6ac3a8;
          }
          else if (iVar9 == 0x42) {
            xVar18 = xRam000000011d6ac3b0;
          }
          else if (iVar9 == 0x43) {
            xVar18 = xRam000000011d6ac3b8;
          }
          else if (iVar9 == 0x44) {
            xVar18 = xRam000000011d6ac3c0;
          }
          else if (iVar9 == 0x45) {
            xVar18 = xRam000000011d6ac3c8;
          }
          else if (iVar9 == 0x46) {
            xVar18 = xRam000000011d6ac3d0;
          }
          else if (iVar9 == 0x47) {
            xVar18 = xRam000000011d6ac3d8;
          }
          else if (iVar9 == 0x48) {
            xVar18 = xRam000000011d6ac3e0;
          }
          else {
            xVar18 = xRam000000011d6ac3f0;
            if (iVar9 != 0x49) {
              xVar18 = xRam000000011d6ac3e8;
            }
          }
          (*pcVar15)(xRam000000011d6ac5b8,uStack_10,xVar18,*(xunknown2 *)(param_1 + 0xc));
        }
        iVar3 = *(int2 *)*pxRam000000011d6ac5b0;
        if (iVar3 != -1) {
          *(int2 *)*pxRam000000011d6ac5b0 = iVar3 + -1;
        }
      }
      if ((param_1 != 0) && (param_3 != 0 || param_2 == '\0')) {
code_r0x00011d6a8d28:
        puVar12 = (uint4 *)func_0x00011d4ec7a0(*(xunknown2 *)(param_1 + 0x1a));
        *(uint4 **)(param_1 + 0x20) = puVar12;
        pxVar6 = pxRam000000011d6ac598;
        if (puVar12 == (uint4 *)0x0) {
          if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                 (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) && ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)) &&
               (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
              (*pcVar15)(xRam000000011d6ac5e8,uStack_10 & 0xffffffff,xRam000000011d6ac5c0,0x3b,
                         (int8)*(int2 *)(param_1 + 0x1a));
            }
            *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d6ac5e0,0x3b,xRam000000011d6ac5f0,(int8)*(int2 *)(param_1 + 0x1a));
          return 0xd;
        }
        uVar21 = 0;
        uVar22 = 0;
        uVar7 = *puVar12;
joined_r0x00011d6a8d54:
        if (uVar7 - 0x16 < 2) {
          pxRam000000011d6ac598 = pxVar6;
          return 0;
        }
        pxRam000000011d6ac598 = pxVar6;
        if (uVar7 != 0xe) {
          if (uVar7 < 0xf) {
            if (uVar7 != 1) {
              if ((uVar7 == 0) || (uVar7 < 0xb)) goto code_r0x00011d6a9340;
              if (param_2 == '\0') {
                if (puVar12 == (uint4 *)0x0) {
                  if ((*(uint2 *)*pxVar6 >> 0xc & 1) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                        (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                       (((*(uint2 *)*pxRam000000011d6ac598 >> 1 & 1) != 0 &&
                        (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                      (*pcVar15)(xRam000000011d6ac5c8,uStack_10 & 0xffffffff,xRam000000011d6ac658,0x2b5,
                                 xRam000000011d6ac458);
                    }
                    *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                  }
                  xVar18 = 0x2b5;
                  goto code_r0x00011d6a9708;
                }
                *(uint4 **)(param_1 + 0x760) = puVar12;
                *(bool *)(puVar12 + 3) = *(char *)(*(int8 *)(param_1 + 0x420) + 0x1af8) == '\0';
                if ((*(int4 *)(param_1 + 0x490) == 0) || (*(int4 *)(param_1 + 0x494) == 0)) {
                  puVar12[0xc] = 0;
                  puVar12[0xd] = 0;
                  puVar12[0xe] = *(uint4 *)(param_1 + 0x470);
                  puVar12[0xf] = *(uint4 *)(param_1 + 0x474);
                }
                else {
                  puVar12[0xc] = *(uint4 *)(param_1 + 0x488);
                  puVar12[0xd] = *(uint4 *)(param_1 + 0x48c);
                  puVar12[0xe] = (uint4)*(uint2 *)(param_1 + 0x492) + (uint4)*(uint2 *)(param_1 + 0x478) +
                                 (uint4)*(uint2 *)(param_1 + 0x47a);
                  puVar12[0xf] = (uint4)*(uint2 *)(param_1 + 0x496) + (uint4)*(uint2 *)(param_1 + 0x47c) +
                                 (uint4)*(uint2 *)(param_1 + 0x47e);
                }
                iVar9 = func_0x00011d6fc480(param_1,*puVar12,puVar12[2],1,*(xunknown8 *)(puVar12 + 10));
                pxVar6 = pxRam000000011d6ac598;
                if (iVar9 != 0) {
                  if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                         (iVar11 = func_0x00011da31800(&uStack_10), iVar11 == 0)) &&
                        ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)) &&
                       (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
                      if (iVar9 == 1) {
                        xVar18 = xRam000000011d6ac3f8;
                      }
                      else if (iVar9 == 2) {
                        xVar18 = xRam000000011d6ac400;
                      }
                      else if (iVar9 == 3) {
                        xVar18 = xRam000000011d6ac408;
                      }
                      else if (iVar9 == 4) {
                        xVar18 = xRam000000011d6ac410;
                      }
                      else if (iVar9 == 5) {
                        xVar18 = xRam000000011d6ac418;
                      }
                      else if (iVar9 == 6) {
                        xVar18 = xRam000000011d6ac420;
                      }
                      else if (iVar9 == 7) {
                        xVar18 = xRam000000011d6ac428;
                      }
                      else if (iVar9 == 8) {
                        xVar18 = xRam000000011d6ac430;
                      }
                      else if (iVar9 == 9) {
                        xVar18 = xRam000000011d6ac438;
                      }
                      else if (iVar9 == 10) {
                        xVar18 = xRam000000011d6ac440;
                      }
                      else if (iVar9 == 0xb) {
                        xVar18 = xRam000000011d6ac448;
                      }
                      else if (iVar9 == 0xc) {
                        xVar18 = xRam000000011d6ac450;
                      }
                      else if (iVar9 == 0xd) {
                        xVar18 = xRam000000011d6ac458;
                      }
                      else if (iVar9 == 0xe) {
                        xVar18 = xRam000000011d6ac460;
                      }
                      else if (iVar9 == 0xf) {
                        xVar18 = xRam000000011d6ac468;
                      }
                      else if (iVar9 == 0x10) {
                        xVar18 = xRam000000011d6ac470;
                      }
                      else if (iVar9 == 0x11) {
                        xVar18 = xRam000000011d6ac478;
                      }
                      else if (iVar9 == 0x12) {
                        xVar18 = xRam000000011d6ac480;
                      }
                      else if (iVar9 == 0x13) {
                        xVar18 = xRam000000011d6ac488;
                      }
                      else if (iVar9 == 0x14) {
                        xVar18 = xRam000000011d6ac490;
                      }
                      else if (iVar9 == 0x15) {
                        xVar18 = xRam000000011d6ac498;
                      }
                      else if (iVar9 == 0x16) {
                        xVar18 = xRam000000011d6ac4a0;
                      }
                      else if (iVar9 == 0x17) {
                        xVar18 = xRam000000011d6ac4a8;
                      }
                      else if (iVar9 == 0x18) {
                        xVar18 = xRam000000011d6ac4b0;
                      }
                      else if (iVar9 == 0x19) {
                        xVar18 = xRam000000011d6ac4b8;
                      }
                      else if (iVar9 == 0x1a) {
                        xVar18 = xRam000000011d6ac4c0;
                      }
                      else if (iVar9 == 0x1b) {
                        xVar18 = xRam000000011d6ac4c8;
                      }
                      else if (iVar9 == 0x1c) {
                        xVar18 = xRam000000011d6ac4d0;
                      }
                      else if (iVar9 == 0x1d) {
                        xVar18 = xRam000000011d6ac4d8;
                      }
                      else if (iVar9 == 0x1e) {
                        xVar18 = xRam000000011d6ac4e0;
                      }
                      else if (iVar9 == 0x1f) {
                        xVar18 = xRam000000011d6ac4e8;
                      }
                      else if (iVar9 == 0x20) {
                        xVar18 = xRam000000011d6ac4f0;
                      }
                      else if (iVar9 == 0x21) {
                        xVar18 = xRam000000011d6ac4f8;
                      }
                      else if (iVar9 == 0x22) {
                        xVar18 = xRam000000011d6ac500;
                      }
                      else if (iVar9 == 0x23) {
                        xVar18 = xRam000000011d6ac508;
                      }
                      else if (iVar9 == 0x24) {
                        xVar18 = xRam000000011d6ac510;
                      }
                      else if (iVar9 == 0x25) {
                        xVar18 = xRam000000011d6ac518;
                      }
                      else if (iVar9 == 0x26) {
                        xVar18 = xRam000000011d6ac520;
                      }
                      else if (iVar9 == 0x27) {
                        xVar18 = xRam000000011d6ac528;
                      }
                      else if (iVar9 == 0x28) {
                        xVar18 = xRam000000011d6ac530;
                      }
                      else if (iVar9 == 0x29) {
                        xVar18 = xRam000000011d6ac538;
                      }
                      else if (iVar9 == 0x2a) {
                        xVar18 = xRam000000011d6ac540;
                      }
                      else if (iVar9 == 0x2b) {
                        xVar18 = xRam000000011d6ac548;
                      }
                      else if (iVar9 == 0x2c) {
                        xVar18 = xRam000000011d6ac550;
                      }
                      else if (iVar9 == 0x2d) {
                        xVar18 = xRam000000011d6ac558;
                      }
                      else if (iVar9 == 0x2e) {
                        xVar18 = xRam000000011d6ac560;
                      }
                      else if (iVar9 == 0x2f) {
                        xVar18 = xRam000000011d6ac568;
                      }
                      else if (iVar9 == 0x30) {
                        xVar18 = xRam000000011d6ac570;
                      }
                      else if (iVar9 == 0x31) {
                        xVar18 = xRam000000011d6ac578;
                      }
                      else if (iVar9 == 0x32) {
                        xVar18 = xRam000000011d6ac580;
                      }
                      else if (iVar9 == 0x33) {
                        xVar18 = xRam000000011d6ac588;
                      }
                      else if (iVar9 == 0x34) {
                        xVar18 = xRam000000011d6ac590;
                      }
                      else {
                        xVar18 = xRam000000011d6ac3e8;
                      }
                      (*pcVar15)(xRam000000011d6ac5c8,uStack_10,xRam000000011d6ac658,0x2d7,xVar18);
                    }
                    *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                  }
                  if (iVar9 == 1) {
                    xVar18 = xRam000000011d6ac3f8;
                  }
                  else if (iVar9 == 2) {
                    xVar18 = xRam000000011d6ac400;
                  }
                  else if (iVar9 == 3) {
                    xVar18 = xRam000000011d6ac408;
                  }
                  else if (iVar9 == 4) {
                    xVar18 = xRam000000011d6ac410;
                  }
                  else if (iVar9 == 5) {
                    xVar18 = xRam000000011d6ac418;
                  }
                  else if (iVar9 == 6) {
                    xVar18 = xRam000000011d6ac420;
                  }
                  else if (iVar9 == 7) {
                    xVar18 = xRam000000011d6ac428;
                  }
                  else if (iVar9 == 8) {
                    xVar18 = xRam000000011d6ac430;
                  }
                  else if (iVar9 == 9) {
                    xVar18 = xRam000000011d6ac438;
                  }
                  else if (iVar9 == 10) {
                    xVar18 = xRam000000011d6ac440;
                  }
                  else if (iVar9 == 0xb) {
                    xVar18 = xRam000000011d6ac448;
                  }
                  else if (iVar9 == 0xc) {
                    xVar18 = xRam000000011d6ac450;
                  }
                  else if (iVar9 == 0xd) {
                    xVar18 = xRam000000011d6ac458;
                  }
                  else if (iVar9 == 0xe) {
                    xVar18 = xRam000000011d6ac460;
                  }
                  else if (iVar9 == 0xf) {
                    xVar18 = xRam000000011d6ac468;
                  }
                  else if (iVar9 == 0x10) {
                    xVar18 = xRam000000011d6ac470;
                  }
                  else if (iVar9 == 0x11) {
                    xVar18 = xRam000000011d6ac478;
                  }
                  else if (iVar9 == 0x12) {
                    xVar18 = xRam000000011d6ac480;
                  }
                  else if (iVar9 == 0x13) {
                    xVar18 = xRam000000011d6ac488;
                  }
                  else if (iVar9 == 0x14) {
                    xVar18 = xRam000000011d6ac490;
                  }
                  else if (iVar9 == 0x15) {
                    xVar18 = xRam000000011d6ac498;
                  }
                  else if (iVar9 == 0x16) {
                    xVar18 = xRam000000011d6ac4a0;
                  }
                  else if (iVar9 == 0x17) {
                    xVar18 = xRam000000011d6ac4a8;
                  }
                  else if (iVar9 == 0x18) {
                    xVar18 = xRam000000011d6ac4b0;
                  }
                  else if (iVar9 == 0x19) {
                    xVar18 = xRam000000011d6ac4b8;
                  }
                  else if (iVar9 == 0x1a) {
                    xVar18 = xRam000000011d6ac4c0;
                  }
                  else if (iVar9 == 0x1b) {
                    xVar18 = xRam000000011d6ac4c8;
                  }
                  else if (iVar9 == 0x1c) {
                    xVar18 = xRam000000011d6ac4d0;
                  }
                  else if (iVar9 == 0x1d) {
                    xVar18 = xRam000000011d6ac4d8;
                  }
                  else if (iVar9 == 0x1e) {
                    xVar18 = xRam000000011d6ac4e0;
                  }
                  else if (iVar9 == 0x1f) {
                    xVar18 = xRam000000011d6ac4e8;
                  }
                  else if (iVar9 == 0x20) {
                    xVar18 = xRam000000011d6ac4f0;
                  }
                  else if (iVar9 == 0x21) {
                    xVar18 = xRam000000011d6ac4f8;
                  }
                  else if (iVar9 == 0x22) {
                    xVar18 = xRam000000011d6ac500;
                  }
                  else if (iVar9 == 0x23) {
                    xVar18 = xRam000000011d6ac508;
                  }
                  else if (iVar9 == 0x24) {
                    xVar18 = xRam000000011d6ac510;
                  }
                  else if (iVar9 == 0x25) {
                    xVar18 = xRam000000011d6ac518;
                  }
                  else if (iVar9 == 0x26) {
                    xVar18 = xRam000000011d6ac520;
                  }
                  else if (iVar9 == 0x27) {
                    xVar18 = xRam000000011d6ac528;
                  }
                  else if (iVar9 == 0x28) {
                    xVar18 = xRam000000011d6ac530;
                  }
                  else if (iVar9 == 0x29) {
                    xVar18 = xRam000000011d6ac538;
                  }
                  else if (iVar9 == 0x2a) {
                    xVar18 = xRam000000011d6ac540;
                  }
                  else if (iVar9 == 0x2b) {
                    xVar18 = xRam000000011d6ac548;
                  }
                  else if (iVar9 == 0x2c) {
                    xVar18 = xRam000000011d6ac550;
                  }
                  else if (iVar9 == 0x2d) {
                    xVar18 = xRam000000011d6ac558;
                  }
                  else if (iVar9 == 0x2e) {
                    xVar18 = xRam000000011d6ac560;
                  }
                  else if (iVar9 == 0x2f) {
                    xVar18 = xRam000000011d6ac568;
                  }
                  else if (iVar9 == 0x30) {
                    xVar18 = xRam000000011d6ac570;
                  }
                  else if (iVar9 == 0x31) {
                    xVar18 = xRam000000011d6ac578;
                  }
                  else if (iVar9 == 0x32) {
                    xVar18 = xRam000000011d6ac580;
                  }
                  else if (iVar9 == 0x33) {
                    xVar18 = xRam000000011d6ac588;
                  }
                  else if (iVar9 == 0x34) {
                    xVar18 = xRam000000011d6ac590;
                  }
                  else {
                    xVar18 = xRam000000011d6ac3e8;
                  }
                  func_0x00011ca37134(0,xRam000000011d6ac5e0,0x2d7,xRam000000011d6ac5d8,xVar18);
                  goto code_r0x00011d6a9328;
                }
                if ((*(uint1 *)(param_1 + 0x41f) & 1) != 0) {
                  *(uint4 *)(param_1 + 0x14) = *(uint4 *)(param_1 + 0x14) | 0x20;
                }
                if ((*(uint1 *)(param_1 + 0x41f) >> 1 & 1) != 0) {
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  *(uint4 *)(param_1 + 0x14) = *(uint4 *)(param_1 + 0x14) | 0x40;
                  goto code_r0x00011d6a8d8c;
                }
              }
              goto code_r0x00011d6a8d88;
            }
            xStack_14 = 0;
            if ((puVar12 != (uint4 *)0x0) && (pxVar13 = *(xunknown2 **)(puVar12 + 10), pxVar13 != (xunknown2 *)0x0)) {
              piVar17 = (int2 *)((int8)puVar12 + 0xe);
              uVar25 = 0;
code_r0x00011d6a93e8:
              if (*piVar17 == -1) goto code_r0x00011d6a9b50;
              puVar14 = (uint4 *)func_0x00011d4ec7a0();
              if (puVar14 == (uint4 *)0x0) {
                if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                  if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                      (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                     (((*(uint2 *)*pxRam000000011d6ac598 >> 1 & 1) != 0 &&
                      (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                    (*pcVar15)(xRam000000011d6ac600,uStack_10 & 0xffffffff,xRam000000011d6ac5f8,0xa0,
                               (int8)(int2)puVar12[1],uVar25 & 0xffffffff);
                  }
                  *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                }
                func_0x00011ca37134(0,xRam000000011d6ac5e0,0xa0,xRam000000011d6ac608,(int8)(int2)puVar12[1],
                                    uVar25 & 0xffffffff);
                goto code_r0x00011d6a9638;
              }
              uVar7 = *puVar14;
              if (uVar7 == 0xe) {
                if (param_2 != '\0') {
                  if (param_3 != 0) {
                    *(int4 *)(param_3 + 8) =
                         *(int4 *)(param_3 + 8) + *(int4 *)(param_1 + (int8)(int4)uVar21 * 0x54 + 0x2c);
                  }
                  goto code_r0x00011d6aa59c;
                }
                if (((int2)puVar14[6] == (int2)puVar12[1]) && (*(char *)(param_1 + 0x4a0) != '\0')) {
                  uVar23 = (uint4)*(uint2 *)(param_1 + 0x4e8);
                  uVar7 = (uint4)*(uint2 *)(param_1 + 0x4ec);
                  xStack_8 = *(xunknown4 *)(param_1 + 0x4b0);
                  uStack_10 = *(uint8 *)(param_1 + 0x4a8);
                  func_0x00011d72f590(uStack_10,xStack_8,*(xunknown4 *)(param_1 + 0x4f8),&xStack_14);
                  if (*(int4 *)(param_1 + 0x4fc) == 0) {
                    iVar9 = 0;
                  }
                  else {
                    iVar9 = (*(int4 *)(param_1 + 0x4fc) != 1) + 1;
                  }
                  iVar20 = *(int8 *)(param_1 + 0x420);
                  if (*(int4 *)(iVar20 + 0x1af0) == 0) {
                    iVar24 = (uint8)(*(uint4 *)(iVar20 + 0x40) >> 1) + *(int8 *)(iVar20 + 0x38);
                    iVar20 = *(int8 *)(iVar20 + 0x38);
                  }
                  else {
                    iVar24 = (uint8)(*(uint4 *)(iVar20 + 0x40) >> 1) + *(int8 *)(iVar20 + 0x38);
                    iVar20 = iVar24;
                  }
                  xVar8 = 0;
                  xVar16 = 0;
                  *(int8 *)(param_1 + 0x4b8) = iVar20;
                  *(int8 *)(param_1 + 0x4c0) = iVar24;
                }
                else if ((*(int2 *)((int8)puVar14 + 0x1a) == (int2)puVar12[1]) && (*(char *)(param_1 + 0x518) != '\0')
                        ) {
                  uVar23 = (uint4)*(uint2 *)(param_1 + 0x560);
                  xStack_8 = *(xunknown4 *)(param_1 + 0x528);
                  uVar1 = *(uint4 *)(param_1 + 0x564);
                  uVar7 = uVar1 & 0xffff;
                  uStack_10 = *(uint8 *)(param_1 + 0x520);
                  func_0x00011d72f590(uStack_10,xStack_8,*(xunknown4 *)(param_1 + 0x570),&xStack_14);
                  if (*(int4 *)(param_1 + 0x574) == 0) {
                    iVar9 = 0;
                  }
                  else {
                    iVar9 = (*(int4 *)(param_1 + 0x574) != 1) + 1;
                  }
                  uVar10 = func_0x00011d40c500(xStack_14,uVar23,iVar9);
                  iVar20 = *(int8 *)(*(int8 *)(param_1 + 0x420) + 0x38);
                  iVar24 = (uint8)((uVar1 & 0xffff) * (uVar10 & 0xffff)) + iVar20;
                  xVar8 = 0;
                  xVar16 = 0;
                  *(int8 *)(param_1 + 0x530) = iVar20;
                  *(int8 *)(param_1 + 0x538) = iVar24;
                }
                else {
                  uVar4 = *(uint2 *)(param_1 + 0x470);
                  uVar5 = *(uint2 *)(param_1 + 0x474);
                  xStack_8 = *(xunknown4 *)(param_1 + 0x438);
                  xVar8 = *(xunknown4 *)(param_1 + 0x480);
                  uStack_10 = *(uint8 *)(param_1 + 0x430);
code_r0x00011d6aab60:
                  uVar7 = (uint4)uVar5;
                  uVar23 = (uint4)uVar4;
                  func_0x00011d72f590(uStack_10,xStack_8,xVar8,&xStack_14);
                  iVar24 = 0;
                  iVar20 = 0;
                  iVar9 = 0;
                  xVar8 = 0;
                  xVar16 = 1;
                }
              }
              else {
                if (uVar7 < 0xf) {
                  if (10 < uVar7) {
                    if (param_2 == '\0') {
                      uVar23 = (uint4)*(uint2 *)(param_1 + 0x6c0);
                      uVar7 = (uint4)*(uint2 *)(param_1 + 0x6c4);
                      xStack_8 = *(xunknown4 *)(param_1 + 0x688);
                      uStack_10 = *(uint8 *)(param_1 + 0x680);
                      func_0x00011d72f590(uStack_10,xStack_8,*(xunknown4 *)(param_1 + 0x6d0),&xStack_14);
                      iVar9 = 0;
                      if (*(int4 *)(param_1 + 0x6d4) != 0) {
                        iVar9 = (*(int4 *)(param_1 + 0x6d4) != 1) + 1;
                      }
                      iVar20 = 0;
                      if ((*(uint1 *)(param_1 + 0x41f) & 1) != 0) {
                        iVar20 = *(int8 *)(param_1 + 0x690);
                      }
                      if ((*(uint1 *)(param_1 + 0x41f) >> 1 & 1) == 0) {
                        iVar24 = 0;
                        xVar8 = 0;
                        xVar16 = 0;
                      }
                      else {
                        xVar8 = 0;
                        xVar16 = 0;
                        iVar24 = *(int8 *)(param_1 + 0x698);
                      }
                      goto code_r0x00011d6a94d0;
                    }
                    if (param_3 == 0) goto code_r0x00011d6aa59c;
                    iVar20 = param_1 + (int8)(int4)uVar21 * 0x54;
                    *(xunknown4 *)(param_3 + 8) = *(xunknown4 *)(iVar20 + 0x2c);
                    if (*(int4 *)(*(int8 *)(param_1 + 0x420) + 0xc) != 0) goto code_r0x00011d6aa59c;
                    iVar24 = *(int8 *)(param_1 + 0x20);
                    uVar7 = (uint4)*(uint2 *)(iVar20 + 0x34);
                    *(uint4 *)(param_1 + 0x4c8) = uVar7;
                    *(uint4 *)(param_1 + 0x4cc) = uVar7;
                    goto code_r0x00011d6a9520;
                  }
code_r0x00011d6a9b50:
                  uVar25 = uVar25 + 1;
                  piVar17 = piVar17 + 1;
                  if (uVar25 == 4) goto code_r0x00011d6a9638;
                  goto code_r0x00011d6a93e8;
                }
                if (uVar7 == 0x10) {
                  if (param_2 == '\0') {
                    uVar23 = (uint4)*(uint2 *)(param_1 + 0x4e8);
                    uVar7 = (uint4)*(uint2 *)(param_1 + 0x4ec);
                    xStack_8 = *(xunknown4 *)(param_1 + 0x4b0);
                    uStack_10 = *(uint8 *)(param_1 + 0x4a8);
                    func_0x00011d72f590(uStack_10,xStack_8,*(xunknown4 *)(param_1 + 0x4f8),&xStack_14);
                    iVar9 = 0;
                    if (*(int4 *)(param_1 + 0x4fc) != 0) {
                      iVar9 = (*(int4 *)(param_1 + 0x4fc) != 1) + 1;
                    }
                    iVar24 = *(int8 *)(param_1 + 0x420);
                    if (*(int4 *)(iVar24 + 0x1af0) == 0) {
                      if (*(char *)(iVar24 + 0x1af8) == '\0') {
                        iVar20 = *(int8 *)(iVar24 + 0x1d0);
                        iVar24 = *(int8 *)(iVar24 + 0x1d8);
                      }
                      else {
                        iVar20 = *(int8 *)(iVar24 + 0x48);
                        iVar24 = (uint8)(*(uint4 *)(iVar24 + 0x50) >> 1) + iVar20;
                      }
                    }
                    else {
                      iVar20 = 0;
                      iVar24 = *(int8 *)(iVar24 + 0x48);
                    }
                    xVar8 = 0;
                    *(int8 *)(param_1 + 0x4b8) = iVar20;
                    *(int8 *)(param_1 + 0x4c0) = iVar24;
                    xVar16 = 0;
                    goto code_r0x00011d6a94d0;
                  }
                  if (param_3 == 0) goto code_r0x00011d6aa59c;
                  iVar24 = param_1 + (int8)(int4)uVar21 * 0x54;
                  *(xunknown4 *)(param_3 + 0x18) = *(xunknown4 *)(iVar24 + 0x2c);
                  uVar4 = *(uint2 *)(iVar24 + 0x36);
                  uVar7 = (uVar4 >> 2) + 0xf & 0x7ff0;
                  if (uVar4 < 4) {
                    uVar7 = 0;
                  }
                  *(uint4 *)(param_3 + 0x28) = (uVar7 * 0x240 + 0x9000) * 4;
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  goto code_r0x00011d6a9520;
                }
                if ((uVar7 < 0x10) || (0x15 < uVar7)) goto code_r0x00011d6a9b50;
                uVar7 = func_0x00011d742880(uVar7 - 0x11);
                uVar7 = uVar7 & 0xff;
                if (3 < uVar7) {
                  if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                         (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                        ((*(uint2 *)*pxRam000000011d6ac598 >> 1 & 1) != 0)) &&
                       (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
                      (*pcVar15)(xRam000000011d6ac610,uStack_10 & 0xffffffff,xRam000000011d6ac5f8,0x144,
                                 *puVar14 - 0x11,uVar7);
                    }
                    *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                  }
                  func_0x00011ca37134(0,xRam000000011d6ac5e0,0x144,xRam000000011d6ac618,*puVar14 - 0x11,uVar7);
                  goto code_r0x00011d6a9638;
                }
                iVar24 = (int8)(int4)uVar7;
                cVar2 = *(char *)(param_1 + iVar24 * 0x78 + 0x4a0);
                if (param_2 != '\0') {
                  if ((cVar2 == '\0') || (param_3 == 0)) goto code_r0x00011d6aa59c;
                  iVar20 = param_1 + (int8)(int4)uVar21 * 0x54;
                  *(xunknown4 *)(param_3 + (int8)(int4)(uVar7 + 4) * 0x10 + 8) = *(xunknown4 *)(iVar20 + 0x30);
                  iVar24 = param_1 + iVar24 * 0x78;
                  uVar7 = (uint4)*(uint2 *)(iVar20 + 0x34);
                  *(uint4 *)(iVar24 + 0x4c8) = uVar7;
                  *(uint4 *)(iVar24 + 0x4cc) = uVar7;
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  goto code_r0x00011d6a9520;
                }
                if (cVar2 == '\0') {
                  uVar4 = *(uint2 *)(param_1 + 0x470);
                  uVar5 = *(uint2 *)(param_1 + 0x474);
                  xStack_8 = *(xunknown4 *)(param_1 + 0x438);
                  xVar8 = *(xunknown4 *)(param_1 + 0x480);
                  uStack_10 = *(uint8 *)(param_1 + 0x430) & 0xffffffff00000000;
                  goto code_r0x00011d6aab60;
                }
                iVar20 = param_1 + iVar24 * 0x78;
                uVar23 = (uint4)*(uint2 *)(iVar20 + 0x4e8);
                uVar7 = (uint4)*(uint2 *)(iVar20 + 0x4ec);
                xStack_8 = *(xunknown4 *)(iVar20 + 0x4b0);
                uStack_10 = *(uint8 *)(iVar20 + 0x4a8);
                func_0x00011d72f590(uStack_10,xStack_8,*(xunknown4 *)(iVar20 + 0x4f8),&xStack_14);
                xVar8 = *(xunknown4 *)(iVar20 + 0x4b0);
                if (*(int4 *)(iVar20 + 0x4fc) == 0) {
                  iVar9 = 0;
                }
                else {
                  iVar9 = (*(int4 *)(iVar20 + 0x4fc) != 1) + 1;
                }
                iVar24 = param_1 + iVar24 * 0x78;
                xVar16 = 0;
                iVar20 = *(int8 *)(iVar24 + 0x4b8);
                iVar24 = *(int8 *)(iVar24 + 0x4c0);
              }
code_r0x00011d6a94d0:
              *(xunknown1 *)(puVar12 + 3) = xVar16;
              puVar12[0xc] = 0;
              puVar12[0xd] = 0;
              puVar12[0xe] = uVar23;
              puVar12[0xf] = uVar7;
              *pxVar13 = (int2)uVar23;
              pxVar13[1] = (int2)uVar7;
              *(xunknown4 *)(pxVar13 + 0x10) = xStack_14;
              *(xunknown1 *)(pxVar13 + 0x12) = *(xunknown1 *)(param_1 + 0x18);
              func_0x00011d740280(xVar8,pxVar13);
              *(int8 *)(pxVar13 + 4) = iVar20;
              *(int8 *)(pxVar13 + 8) = iVar24;
              *(int4 *)(pxVar13 + 0x16) = iVar9;
              iVar24 = *(int8 *)(param_1 + 0x20);
              goto code_r0x00011d6a9520;
            }
code_r0x00011d6a9638:
            iVar24 = *(int8 *)(param_1 + 0x20);
            if (param_2 == '\0') {
              if ((iVar24 != 0) && (pxVar13 = *(xunknown2 **)(iVar24 + 0x28), pxVar13 != (xunknown2 *)0x0)) {
                piVar17 = (int2 *)(iVar24 + 0x16);
                uVar25 = 0;
                do {
                  if (*piVar17 != -1) {
                    puVar12 = (uint4 *)func_0x00011d4ec7a0();
                    pxVar6 = pxRam000000011d6ac598;
                    if (puVar12 == (uint4 *)0x0) {
                      if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                        if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                            (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                           (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 &&
                            (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                          (*pcVar15)(xRam000000011d6ac600,uStack_10 & 0xffffffff,xRam000000011d6ac620,0x1b3,
                                     (int8)*(int2 *)(iVar24 + 4),uVar25 & 0xffffffff);
                        }
                        *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                      }
                      func_0x00011ca37134(0,xRam000000011d6ac5e0,0x1b3,xRam000000011d6ac608,
                                          (int8)*(int2 *)(iVar24 + 4),uVar25 & 0xffffffff);
                      break;
                    }
                    if ((*puVar12 < 0x16) && ((1L << ((uint8)*puVar12 & 0x3f) & 0x3f7800U) != 0))
                    goto code_r0x00011d6aad44;
                  }
                  uVar25 = uVar25 + 1;
                  piVar17 = piVar17 + 1;
                  if (uVar25 == 6) break;
                } while( true );
              }
              pxVar6 = pxRam000000011d6ac598;
              if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                     (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) && ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)) &&
                   (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
                  (*pcVar15)(xRam000000011d6ac5c8,uStack_10 & 0xffffffff,xRam000000011d6ac628,0x20b,
                             xRam000000011d6ac458);
                }
                *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
              }
              xVar18 = 0x20b;
code_r0x00011d6a9708:
              func_0x00011ca37134(0,xRam000000011d6ac5e0,xVar18,xRam000000011d6ac5d8,xRam000000011d6ac458);
              cVar2 = *(char *)(param_1 + 0x419);
joined_r0x00011d6a9b18:
              iVar9 = 0xd;
joined_r0x00011d6a9d58:
              if (cVar2 == '\0') {
                func_0x00011d731940(0x13,*(xunknown8 *)(param_1 + 0x20));
                return iVar9;
              }
              return iVar9;
            }
            goto code_r0x00011d6a9520;
          }
          if (uVar7 == 0x10) {
            if (param_2 == '\0') {
              if (puVar12 == (uint4 *)0x0) {
                if ((*(uint2 *)*pxVar6 >> 0xc & 1) != 0) {
                  if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                      (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                     (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 &&
                      (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                    (*pcVar15)(xRam000000011d6ac638,uStack_10 & 0xffffffff,xRam000000011d6ac630,0x271,
                               xRam000000011d6ac458,uVar22);
                  }
                  *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                }
                xVar19 = 0x271;
                xVar18 = xRam000000011d6ac640;
code_r0x00011d6a9b00:
                func_0x00011ca37134(0,xRam000000011d6ac5e0,xVar19,xVar18,xRam000000011d6ac458,uVar22);
                cVar2 = *(char *)(param_1 + 0x419);
                goto joined_r0x00011d6a9b18;
              }
              *(uint4 **)(param_1 + (uint8)(uint1)uVar22 * 8 + 0x778) = puVar12;
              *(xunknown1 *)(puVar12 + 3) = 0;
              puVar12[0xc] = 0;
              puVar12[0xd] = 0;
              puVar12[0xe] = *(uint4 *)(param_1 + 0x470);
              puVar12[0xf] = *(uint4 *)(param_1 + 0x474);
              iVar24 = *(int8 *)(param_1 + 0x420);
              iVar9 = func_0x00011d6fc050(*(xunknown1 *)(param_1 + 0x41a),4,
                                          (uint8)((*(uint4 *)(iVar24 + 0x60) >> 2) * uVar22) +
                                          *(int8 *)(iVar24 + 0x58),iVar24 + 0x1a0,*(xunknown8 *)(puVar12 + 10));
              pxVar6 = pxRam000000011d6ac598;
              if (iVar9 != 0) {
                if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                  if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                      (iVar11 = func_0x00011da31800(&uStack_10), iVar11 == 0)) &&
                     (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 &&
                      (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                    if (iVar9 == 1) {
                      xVar18 = xRam000000011d6ac3f8;
                    }
                    else if (iVar9 == 2) {
                      xVar18 = xRam000000011d6ac400;
                    }
                    else if (iVar9 == 3) {
                      xVar18 = xRam000000011d6ac408;
                    }
                    else if (iVar9 == 4) {
                      xVar18 = xRam000000011d6ac410;
                    }
                    else if (iVar9 == 5) {
                      xVar18 = xRam000000011d6ac418;
                    }
                    else if (iVar9 == 6) {
                      xVar18 = xRam000000011d6ac420;
                    }
                    else if (iVar9 == 7) {
                      xVar18 = xRam000000011d6ac428;
                    }
                    else if (iVar9 == 8) {
                      xVar18 = xRam000000011d6ac430;
                    }
                    else if (iVar9 == 9) {
                      xVar18 = xRam000000011d6ac438;
                    }
                    else if (iVar9 == 10) {
                      xVar18 = xRam000000011d6ac440;
                    }
                    else if (iVar9 == 0xb) {
                      xVar18 = xRam000000011d6ac448;
                    }
                    else if (iVar9 == 0xc) {
                      xVar18 = xRam000000011d6ac450;
                    }
                    else if (iVar9 == 0xd) {
                      xVar18 = xRam000000011d6ac458;
                    }
                    else if (iVar9 == 0xe) {
                      xVar18 = xRam000000011d6ac460;
                    }
                    else if (iVar9 == 0xf) {
                      xVar18 = xRam000000011d6ac468;
                    }
                    else if (iVar9 == 0x10) {
                      xVar18 = xRam000000011d6ac470;
                    }
                    else if (iVar9 == 0x11) {
                      xVar18 = xRam000000011d6ac478;
                    }
                    else if (iVar9 == 0x12) {
                      xVar18 = xRam000000011d6ac480;
                    }
                    else if (iVar9 == 0x13) {
                      xVar18 = xRam000000011d6ac488;
                    }
                    else if (iVar9 == 0x14) {
                      xVar18 = xRam000000011d6ac490;
                    }
                    else if (iVar9 == 0x15) {
                      xVar18 = xRam000000011d6ac498;
                    }
                    else if (iVar9 == 0x16) {
                      xVar18 = xRam000000011d6ac4a0;
                    }
                    else if (iVar9 == 0x17) {
                      xVar18 = xRam000000011d6ac4a8;
                    }
                    else if (iVar9 == 0x18) {
                      xVar18 = xRam000000011d6ac4b0;
                    }
                    else if (iVar9 == 0x19) {
                      xVar18 = xRam000000011d6ac4b8;
                    }
                    else if (iVar9 == 0x1a) {
                      xVar18 = xRam000000011d6ac4c0;
                    }
                    else if (iVar9 == 0x1b) {
                      xVar18 = xRam000000011d6ac4c8;
                    }
                    else if (iVar9 == 0x1c) {
                      xVar18 = xRam000000011d6ac4d0;
                    }
                    else if (iVar9 == 0x1d) {
                      xVar18 = xRam000000011d6ac4d8;
                    }
                    else if (iVar9 == 0x1e) {
                      xVar18 = xRam000000011d6ac4e0;
                    }
                    else if (iVar9 == 0x1f) {
                      xVar18 = xRam000000011d6ac4e8;
                    }
                    else if (iVar9 == 0x20) {
                      xVar18 = xRam000000011d6ac4f0;
                    }
                    else if (iVar9 == 0x21) {
                      xVar18 = xRam000000011d6ac4f8;
                    }
                    else if (iVar9 == 0x22) {
                      xVar18 = xRam000000011d6ac500;
                    }
                    else if (iVar9 == 0x23) {
                      xVar18 = xRam000000011d6ac508;
                    }
                    else if (iVar9 == 0x24) {
                      xVar18 = xRam000000011d6ac510;
                    }
                    else if (iVar9 == 0x25) {
                      xVar18 = xRam000000011d6ac518;
                    }
                    else if (iVar9 == 0x26) {
                      xVar18 = xRam000000011d6ac520;
                    }
                    else if (iVar9 == 0x27) {
                      xVar18 = xRam000000011d6ac528;
                    }
                    else if (iVar9 == 0x28) {
                      xVar18 = xRam000000011d6ac530;
                    }
                    else if (iVar9 == 0x29) {
                      xVar18 = xRam000000011d6ac538;
                    }
                    else if (iVar9 == 0x2a) {
                      xVar18 = xRam000000011d6ac540;
                    }
                    else if (iVar9 == 0x2b) {
                      xVar18 = xRam000000011d6ac548;
                    }
                    else if (iVar9 == 0x2c) {
                      xVar18 = xRam000000011d6ac550;
                    }
                    else if (iVar9 == 0x2d) {
                      xVar18 = xRam000000011d6ac558;
                    }
                    else if (iVar9 == 0x2e) {
                      xVar18 = xRam000000011d6ac560;
                    }
                    else if (iVar9 == 0x2f) {
                      xVar18 = xRam000000011d6ac568;
                    }
                    else if (iVar9 == 0x30) {
                      xVar18 = xRam000000011d6ac570;
                    }
                    else if (iVar9 == 0x31) {
                      xVar18 = xRam000000011d6ac578;
                    }
                    else if (iVar9 == 0x32) {
                      xVar18 = xRam000000011d6ac580;
                    }
                    else if (iVar9 == 0x33) {
                      xVar18 = xRam000000011d6ac588;
                    }
                    else if (iVar9 == 0x34) {
                      xVar18 = xRam000000011d6ac590;
                    }
                    else {
                      xVar18 = xRam000000011d6ac3e8;
                    }
                    (*pcVar15)(xRam000000011d6ac638,uStack_10,xRam000000011d6ac630,0x287,xVar18,uVar22);
                  }
                  *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                }
                if (iVar9 == 1) {
                  xVar18 = xRam000000011d6ac3f8;
                }
                else if (iVar9 == 2) {
                  xVar18 = xRam000000011d6ac400;
                }
                else if (iVar9 == 3) {
                  xVar18 = xRam000000011d6ac408;
                }
                else if (iVar9 == 4) {
                  xVar18 = xRam000000011d6ac410;
                }
                else if (iVar9 == 5) {
                  xVar18 = xRam000000011d6ac418;
                }
                else if (iVar9 == 6) {
                  xVar18 = xRam000000011d6ac420;
                }
                else if (iVar9 == 7) {
                  xVar18 = xRam000000011d6ac428;
                }
                else if (iVar9 == 8) {
                  xVar18 = xRam000000011d6ac430;
                }
                else if (iVar9 == 9) {
                  xVar18 = xRam000000011d6ac438;
                }
                else if (iVar9 == 10) {
                  xVar18 = xRam000000011d6ac440;
                }
                else if (iVar9 == 0xb) {
                  xVar18 = xRam000000011d6ac448;
                }
                else if (iVar9 == 0xc) {
                  xVar18 = xRam000000011d6ac450;
                }
                else if (iVar9 == 0xd) {
                  xVar18 = xRam000000011d6ac458;
                }
                else if (iVar9 == 0xe) {
                  xVar18 = xRam000000011d6ac460;
                }
                else if (iVar9 == 0xf) {
                  xVar18 = xRam000000011d6ac468;
                }
                else if (iVar9 == 0x10) {
                  xVar18 = xRam000000011d6ac470;
                }
                else if (iVar9 == 0x11) {
                  xVar18 = xRam000000011d6ac478;
                }
                else if (iVar9 == 0x12) {
                  xVar18 = xRam000000011d6ac480;
                }
                else if (iVar9 == 0x13) {
                  xVar18 = xRam000000011d6ac488;
                }
                else if (iVar9 == 0x14) {
                  xVar18 = xRam000000011d6ac490;
                }
                else if (iVar9 == 0x15) {
                  xVar18 = xRam000000011d6ac498;
                }
                else if (iVar9 == 0x16) {
                  xVar18 = xRam000000011d6ac4a0;
                }
                else if (iVar9 == 0x17) {
                  xVar18 = xRam000000011d6ac4a8;
                }
                else if (iVar9 == 0x18) {
                  xVar18 = xRam000000011d6ac4b0;
                }
                else if (iVar9 == 0x19) {
                  xVar18 = xRam000000011d6ac4b8;
                }
                else if (iVar9 == 0x1a) {
                  xVar18 = xRam000000011d6ac4c0;
                }
                else if (iVar9 == 0x1b) {
                  xVar18 = xRam000000011d6ac4c8;
                }
                else if (iVar9 == 0x1c) {
                  xVar18 = xRam000000011d6ac4d0;
                }
                else if (iVar9 == 0x1d) {
                  xVar18 = xRam000000011d6ac4d8;
                }
                else if (iVar9 == 0x1e) {
                  xVar18 = xRam000000011d6ac4e0;
                }
                else if (iVar9 == 0x1f) {
                  xVar18 = xRam000000011d6ac4e8;
                }
                else if (iVar9 == 0x20) {
                  xVar18 = xRam000000011d6ac4f0;
                }
                else if (iVar9 == 0x21) {
                  xVar18 = xRam000000011d6ac4f8;
                }
                else if (iVar9 == 0x22) {
                  xVar18 = xRam000000011d6ac500;
                }
                else if (iVar9 == 0x23) {
                  xVar18 = xRam000000011d6ac508;
                }
                else if (iVar9 == 0x24) {
                  xVar18 = xRam000000011d6ac510;
                }
                else if (iVar9 == 0x25) {
                  xVar18 = xRam000000011d6ac518;
                }
                else if (iVar9 == 0x26) {
                  xVar18 = xRam000000011d6ac520;
                }
                else if (iVar9 == 0x27) {
                  xVar18 = xRam000000011d6ac528;
                }
                else if (iVar9 == 0x28) {
                  xVar18 = xRam000000011d6ac530;
                }
                else if (iVar9 == 0x29) {
                  xVar18 = xRam000000011d6ac538;
                }
                else if (iVar9 == 0x2a) {
                  xVar18 = xRam000000011d6ac540;
                }
                else if (iVar9 == 0x2b) {
                  xVar18 = xRam000000011d6ac548;
                }
                else if (iVar9 == 0x2c) {
                  xVar18 = xRam000000011d6ac550;
                }
                else if (iVar9 == 0x2d) {
                  xVar18 = xRam000000011d6ac558;
                }
                else if (iVar9 == 0x2e) {
                  xVar18 = xRam000000011d6ac560;
                }
                else if (iVar9 == 0x2f) {
                  xVar18 = xRam000000011d6ac568;
                }
                else if (iVar9 == 0x30) {
                  xVar18 = xRam000000011d6ac570;
                }
                else if (iVar9 == 0x31) {
                  xVar18 = xRam000000011d6ac578;
                }
                else if (iVar9 == 0x32) {
                  xVar18 = xRam000000011d6ac580;
                }
                else if (iVar9 == 0x33) {
                  xVar18 = xRam000000011d6ac588;
                }
                else if (iVar9 == 0x34) {
                  xVar18 = xRam000000011d6ac590;
                }
                else {
                  xVar18 = xRam000000011d6ac3e8;
                }
                func_0x00011ca37134(0,xRam000000011d6ac5e0,0x287,xRam000000011d6ac640,xVar18,uVar22);
code_r0x00011d6a9328:
                if (*(char *)(param_1 + 0x419) != '\0') {
                  return iVar9;
                }
                goto code_r0x00011d6a9330;
              }
              if (uVar22 == 1) {
                *(uint4 *)(param_1 + 0x14) = *(uint4 *)(param_1 + 0x14) | 4;
              }
              else if (uVar22 == 0) {
                *(uint4 *)(param_1 + 0x14) = *(uint4 *)(param_1 + 0x14) | 2;
              }
              else if (uVar22 == 2) {
                *(uint4 *)(param_1 + 0x14) = *(uint4 *)(param_1 + 0x14) | 8;
              }
              else {
                if (uVar22 != 3) {
                  if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                         (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) && ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)
                        ) && (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
                      (*pcVar15)(xRam000000011d6ac648,uStack_10 & 0xffffffff,xRam000000011d6ac630,0x293,
                                 xRam000000011d6ac458,uVar22);
                    }
                    *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                  }
                  xVar19 = 0x293;
                  xVar18 = xRam000000011d6ac650;
                  goto code_r0x00011d6a9b00;
                }
                *(uint4 *)(param_1 + 0x14) = *(uint4 *)(param_1 + 0x14) | 0x10;
              }
              uVar22 = uVar22 + 1 & 0xff;
              iVar24 = *(int8 *)(param_1 + 0x20);
            }
            else {
              uVar21 = uVar21 + 1 & 0xff;
              uVar22 = uVar22 + 1 & 0xff;
              iVar24 = *(int8 *)(param_1 + 0x20);
            }
          }
          else {
            if ((uVar7 < 0x10) || (0x15 < uVar7)) {
code_r0x00011d6a9340:
              if ((*(uint2 *)*pxVar6 >> 0xc & 1) != 0) {
                if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                    (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                   (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 &&
                    (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                  (*pcVar15)(xRam000000011d6ac5c8,uStack_10 & 0xffffffff,xRam000000011d6ac5c0,0x62,
                             xRam000000011d6ac458);
                }
                *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
              }
              func_0x00011ca37134(0,xRam000000011d6ac5e0,0x62,xRam000000011d6ac5d8,xRam000000011d6ac458);
              return 0xd;
            }
            uVar7 = uVar7 - 0x11 & 0xff;
            xVar18 = func_0x00011d742880(uVar7);
            uVar1 = (uint4)xVar18 & 0xff;
            if (param_2 == '\0') {
              iVar24 = *(int8 *)(param_1 + 0x20);
              if (iVar24 == 0) {
                if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                  if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                       (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                      ((*(uint2 *)*pxRam000000011d6ac598 >> 1 & 1) != 0)) &&
                     (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
                    (*pcVar15)(xRam000000011d6ac5c8,uStack_10 & 0xffffffff,xRam000000011d6ac660,0x2fe,
                               xRam000000011d6ac458);
                  }
                  *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                }
                xVar18 = 0x2fe;
                goto code_r0x00011d6a9708;
              }
              if (3 < uVar1) {
                if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                  if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                      (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0)) &&
                     (((*(uint2 *)*pxRam000000011d6ac598 >> 1 & 1) != 0 &&
                      (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
                    (*pcVar15)(xRam000000011d6ac668,uStack_10 & 0xffffffff,xRam000000011d6ac660,0x306,
                               (int8)*(int2 *)(iVar24 + 4),uVar7);
                  }
                  *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                }
                func_0x00011ca37134(0,xRam000000011d6ac5e0,0x306,xRam000000011d6ac670,(int8)*(int2 *)(iVar24 + 4),
                                    uVar7);
                cVar2 = *(char *)(param_1 + 0x419);
                iVar9 = 3;
                goto joined_r0x00011d6a9d58;
              }
              if (uVar7 == 0) {
                *(int8 *)(param_1 + 0x798) = iVar24;
              }
              else if (uVar7 == 1) {
                *(int8 *)(param_1 + 0x7a0) = iVar24;
              }
              else if (uVar7 == 2) {
                *(int8 *)(param_1 + 0x7a8) = iVar24;
              }
              else if (uVar7 == 3) {
                *(int8 *)(param_1 + 0x7b0) = iVar24;
              }
              else {
                *(int8 *)(param_1 + 0x7b8) = iVar24;
              }
              *(bool *)(iVar24 + 0xc) = *(char *)(param_1 + (int8)(int4)uVar1 * 0x78 + 0x4a0) == '\0';
              if ((*(int4 *)(param_1 + 0x490) == 0) || (*(int4 *)(param_1 + 0x494) == 0)) {
                *(uint4 *)(iVar24 + 0x30) = (uint4)*(uint2 *)(param_1 + 0x478) << 0xe;
                *(uint4 *)(iVar24 + 0x34) = (uint4)*(uint2 *)(param_1 + 0x47c) << 0xe;
                *(uint4 *)(iVar24 + 0x38) =
                     ((*(int4 *)(param_1 + 0x470) - (uint4)*(uint2 *)(param_1 + 0x478)) -
                     (uint4)*(uint2 *)(param_1 + 0x47a)) * 0x4000;
                *(uint4 *)(iVar24 + 0x3c) =
                     ((*(int4 *)(param_1 + 0x474) - (uint4)*(uint2 *)(param_1 + 0x47c)) -
                     (uint4)*(uint2 *)(param_1 + 0x47e)) * 0x4000;
              }
              else {
                *(uint4 *)(iVar24 + 0x30) = *(uint4 *)(param_1 + 0x488) >> 2;
                *(uint4 *)(iVar24 + 0x34) = *(uint4 *)(param_1 + 0x48c) >> 2;
                *(uint4 *)(iVar24 + 0x38) = *(uint4 *)(param_1 + 0x490) >> 2;
                *(uint4 *)(iVar24 + 0x3c) = *(uint4 *)(param_1 + 0x494) >> 2;
              }
              iVar9 = func_0x00011d705370(xVar18,param_1,*(xunknown8 *)(iVar24 + 0x28));
              pxVar6 = pxRam000000011d6ac598;
              if (iVar9 != 0) {
                if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) != 0) {
                  if (((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) &&
                       (iVar11 = func_0x00011da31800(&uStack_10), iVar11 == 0)) && ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)
                      ) && (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)) {
                    if (iVar9 == 1) {
                      xVar18 = xRam000000011d6ac3f8;
                    }
                    else if (iVar9 == 2) {
                      xVar18 = xRam000000011d6ac400;
                    }
                    else if (iVar9 == 3) {
                      xVar18 = xRam000000011d6ac408;
                    }
                    else if (iVar9 == 4) {
                      xVar18 = xRam000000011d6ac410;
                    }
                    else if (iVar9 == 5) {
                      xVar18 = xRam000000011d6ac418;
                    }
                    else if (iVar9 == 6) {
                      xVar18 = xRam000000011d6ac420;
                    }
                    else if (iVar9 == 7) {
                      xVar18 = xRam000000011d6ac428;
                    }
                    else if (iVar9 == 8) {
                      xVar18 = xRam000000011d6ac430;
                    }
                    else if (iVar9 == 9) {
                      xVar18 = xRam000000011d6ac438;
                    }
                    else if (iVar9 == 10) {
                      xVar18 = xRam000000011d6ac440;
                    }
                    else if (iVar9 == 0xb) {
                      xVar18 = xRam000000011d6ac448;
                    }
                    else if (iVar9 == 0xc) {
                      xVar18 = xRam000000011d6ac450;
                    }
                    else if (iVar9 == 0xd) {
                      xVar18 = xRam000000011d6ac458;
                    }
                    else if (iVar9 == 0xe) {
                      xVar18 = xRam000000011d6ac460;
                    }
                    else if (iVar9 == 0xf) {
                      xVar18 = xRam000000011d6ac468;
                    }
                    else if (iVar9 == 0x10) {
                      xVar18 = xRam000000011d6ac470;
                    }
                    else if (iVar9 == 0x11) {
                      xVar18 = xRam000000011d6ac478;
                    }
                    else if (iVar9 == 0x12) {
                      xVar18 = xRam000000011d6ac480;
                    }
                    else if (iVar9 == 0x13) {
                      xVar18 = xRam000000011d6ac488;
                    }
                    else if (iVar9 == 0x14) {
                      xVar18 = xRam000000011d6ac490;
                    }
                    else if (iVar9 == 0x15) {
                      xVar18 = xRam000000011d6ac498;
                    }
                    else if (iVar9 == 0x16) {
                      xVar18 = xRam000000011d6ac4a0;
                    }
                    else if (iVar9 == 0x17) {
                      xVar18 = xRam000000011d6ac4a8;
                    }
                    else if (iVar9 == 0x18) {
                      xVar18 = xRam000000011d6ac4b0;
                    }
                    else if (iVar9 == 0x19) {
                      xVar18 = xRam000000011d6ac4b8;
                    }
                    else if (iVar9 == 0x1a) {
                      xVar18 = xRam000000011d6ac4c0;
                    }
                    else if (iVar9 == 0x1b) {
                      xVar18 = xRam000000011d6ac4c8;
                    }
                    else if (iVar9 == 0x1c) {
                      xVar18 = xRam000000011d6ac4d0;
                    }
                    else if (iVar9 == 0x1d) {
                      xVar18 = xRam000000011d6ac4d8;
                    }
                    else if (iVar9 == 0x1e) {
                      xVar18 = xRam000000011d6ac4e0;
                    }
                    else if (iVar9 == 0x1f) {
                      xVar18 = xRam000000011d6ac4e8;
                    }
                    else if (iVar9 == 0x20) {
                      xVar18 = xRam000000011d6ac4f0;
                    }
                    else if (iVar9 == 0x21) {
                      xVar18 = xRam000000011d6ac4f8;
                    }
                    else if (iVar9 == 0x22) {
                      xVar18 = xRam000000011d6ac500;
                    }
                    else if (iVar9 == 0x23) {
                      xVar18 = xRam000000011d6ac508;
                    }
                    else if (iVar9 == 0x24) {
                      xVar18 = xRam000000011d6ac510;
                    }
                    else if (iVar9 == 0x25) {
                      xVar18 = xRam000000011d6ac518;
                    }
                    else if (iVar9 == 0x26) {
                      xVar18 = xRam000000011d6ac520;
                    }
                    else if (iVar9 == 0x27) {
                      xVar18 = xRam000000011d6ac528;
                    }
                    else if (iVar9 == 0x28) {
                      xVar18 = xRam000000011d6ac530;
                    }
                    else if (iVar9 == 0x29) {
                      xVar18 = xRam000000011d6ac538;
                    }
                    else if (iVar9 == 0x2a) {
                      xVar18 = xRam000000011d6ac540;
                    }
                    else if (iVar9 == 0x2b) {
                      xVar18 = xRam000000011d6ac548;
                    }
                    else if (iVar9 == 0x2c) {
                      xVar18 = xRam000000011d6ac550;
                    }
                    else if (iVar9 == 0x2d) {
                      xVar18 = xRam000000011d6ac558;
                    }
                    else if (iVar9 == 0x2e) {
                      xVar18 = xRam000000011d6ac560;
                    }
                    else if (iVar9 == 0x2f) {
                      xVar18 = xRam000000011d6ac568;
                    }
                    else if (iVar9 == 0x30) {
                      xVar18 = xRam000000011d6ac570;
                    }
                    else if (iVar9 == 0x31) {
                      xVar18 = xRam000000011d6ac578;
                    }
                    else if (iVar9 == 0x32) {
                      xVar18 = xRam000000011d6ac580;
                    }
                    else if (iVar9 == 0x33) {
                      xVar18 = xRam000000011d6ac588;
                    }
                    else if (iVar9 == 0x34) {
                      xVar18 = xRam000000011d6ac590;
                    }
                    else {
                      xVar18 = xRam000000011d6ac3e8;
                    }
                    (*pcVar15)(xRam000000011d6ac5c8,uStack_10,xRam000000011d6ac660,0x338,xVar18);
                  }
                  *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
                }
                if (iVar9 == 1) {
                  xVar18 = xRam000000011d6ac3f8;
                }
                else if (iVar9 == 2) {
                  xVar18 = xRam000000011d6ac400;
                }
                else if (iVar9 == 3) {
                  xVar18 = xRam000000011d6ac408;
                }
                else if (iVar9 == 4) {
                  xVar18 = xRam000000011d6ac410;
                }
                else if (iVar9 == 5) {
                  xVar18 = xRam000000011d6ac418;
                }
                else if (iVar9 == 6) {
                  xVar18 = xRam000000011d6ac420;
                }
                else if (iVar9 == 7) {
                  xVar18 = xRam000000011d6ac428;
                }
                else if (iVar9 == 8) {
                  xVar18 = xRam000000011d6ac430;
                }
                else if (iVar9 == 9) {
                  xVar18 = xRam000000011d6ac438;
                }
                else if (iVar9 == 10) {
                  xVar18 = xRam000000011d6ac440;
                }
                else if (iVar9 == 0xb) {
                  xVar18 = xRam000000011d6ac448;
                }
                else if (iVar9 == 0xc) {
                  xVar18 = xRam000000011d6ac450;
                }
                else if (iVar9 == 0xd) {
                  xVar18 = xRam000000011d6ac458;
                }
                else if (iVar9 == 0xe) {
                  xVar18 = xRam000000011d6ac460;
                }
                else if (iVar9 == 0xf) {
                  xVar18 = xRam000000011d6ac468;
                }
                else if (iVar9 == 0x10) {
                  xVar18 = xRam000000011d6ac470;
                }
                else if (iVar9 == 0x11) {
                  xVar18 = xRam000000011d6ac478;
                }
                else if (iVar9 == 0x12) {
                  xVar18 = xRam000000011d6ac480;
                }
                else if (iVar9 == 0x13) {
                  xVar18 = xRam000000011d6ac488;
                }
                else if (iVar9 == 0x14) {
                  xVar18 = xRam000000011d6ac490;
                }
                else if (iVar9 == 0x15) {
                  xVar18 = xRam000000011d6ac498;
                }
                else if (iVar9 == 0x16) {
                  xVar18 = xRam000000011d6ac4a0;
                }
                else if (iVar9 == 0x17) {
                  xVar18 = xRam000000011d6ac4a8;
                }
                else if (iVar9 == 0x18) {
                  xVar18 = xRam000000011d6ac4b0;
                }
                else if (iVar9 == 0x19) {
                  xVar18 = xRam000000011d6ac4b8;
                }
                else if (iVar9 == 0x1a) {
                  xVar18 = xRam000000011d6ac4c0;
                }
                else if (iVar9 == 0x1b) {
                  xVar18 = xRam000000011d6ac4c8;
                }
                else if (iVar9 == 0x1c) {
                  xVar18 = xRam000000011d6ac4d0;
                }
                else if (iVar9 == 0x1d) {
                  xVar18 = xRam000000011d6ac4d8;
                }
                else if (iVar9 == 0x1e) {
                  xVar18 = xRam000000011d6ac4e0;
                }
                else if (iVar9 == 0x1f) {
                  xVar18 = xRam000000011d6ac4e8;
                }
                else if (iVar9 == 0x20) {
                  xVar18 = xRam000000011d6ac4f0;
                }
                else if (iVar9 == 0x21) {
                  xVar18 = xRam000000011d6ac4f8;
                }
                else if (iVar9 == 0x22) {
                  xVar18 = xRam000000011d6ac500;
                }
                else if (iVar9 == 0x23) {
                  xVar18 = xRam000000011d6ac508;
                }
                else if (iVar9 == 0x24) {
                  xVar18 = xRam000000011d6ac510;
                }
                else if (iVar9 == 0x25) {
                  xVar18 = xRam000000011d6ac518;
                }
                else if (iVar9 == 0x26) {
                  xVar18 = xRam000000011d6ac520;
                }
                else if (iVar9 == 0x27) {
                  xVar18 = xRam000000011d6ac528;
                }
                else if (iVar9 == 0x28) {
                  xVar18 = xRam000000011d6ac530;
                }
                else if (iVar9 == 0x29) {
                  xVar18 = xRam000000011d6ac538;
                }
                else if (iVar9 == 0x2a) {
                  xVar18 = xRam000000011d6ac540;
                }
                else if (iVar9 == 0x2b) {
                  xVar18 = xRam000000011d6ac548;
                }
                else if (iVar9 == 0x2c) {
                  xVar18 = xRam000000011d6ac550;
                }
                else if (iVar9 == 0x2d) {
                  xVar18 = xRam000000011d6ac558;
                }
                else if (iVar9 == 0x2e) {
                  xVar18 = xRam000000011d6ac560;
                }
                else if (iVar9 == 0x2f) {
                  xVar18 = xRam000000011d6ac568;
                }
                else if (iVar9 == 0x30) {
                  xVar18 = xRam000000011d6ac570;
                }
                else if (iVar9 == 0x31) {
                  xVar18 = xRam000000011d6ac578;
                }
                else if (iVar9 == 0x32) {
                  xVar18 = xRam000000011d6ac580;
                }
                else if (iVar9 == 0x33) {
                  xVar18 = xRam000000011d6ac588;
                }
                else if (iVar9 == 0x34) {
                  xVar18 = xRam000000011d6ac590;
                }
                else {
                  xVar18 = xRam000000011d6ac3e8;
                }
                func_0x00011ca37134(0,xRam000000011d6ac5e0,0x338,xRam000000011d6ac5d8,xVar18);
                goto code_r0x00011d6a9328;
              }
              if (*(char *)(param_1 + (int8)(int4)uVar1 * 0x78 + 0x4a0) != '\0') {
                uVar1 = *(uint4 *)(param_1 + 0x14);
                if (uVar7 == 0) {
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  *(uint4 *)(param_1 + 0x14) = uVar1 | 0x80;
                }
                else if (uVar7 == 1) {
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  *(uint4 *)(param_1 + 0x14) = uVar1 | 0x100;
                }
                else if (uVar7 == 2) {
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  *(uint4 *)(param_1 + 0x14) = uVar1 | 0x200;
                }
                else if (uVar7 == 3) {
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  *(uint4 *)(param_1 + 0x14) = uVar1 | 0x400;
                }
                else {
                  iVar24 = *(int8 *)(param_1 + 0x20);
                  *(uint4 *)(param_1 + 0x14) = uVar1 | 0x800;
                }
                goto code_r0x00011d6a8d8c;
              }
            }
code_r0x00011d6a8d88:
            iVar24 = *(int8 *)(param_1 + 0x20);
          }
          goto code_r0x00011d6a8d8c;
        }
        iVar9 = func_0x00011d6a7fa0(param_1,param_2);
        if (*(char *)(param_1 + 0x419) == '\0') {
code_r0x00011d6a9330:
          func_0x00011d731940(0x13,*(xunknown8 *)(param_1 + 0x20));
        }
        if (iVar9 != 0) {
          return iVar9;
        }
        iVar24 = *(int8 *)(param_1 + 0x20);
        goto code_r0x00011d6a8d94;
      }
      if ((*(uint2 *)*pxRam000000011d6ac598 >> 0xc & 1) == 0) goto code_r0x00011d6a8cd8;
    }
    if ((((*(uint2 *)*pxRam000000011d6ac5a8 >> 1 & 1) != 0) && (iVar9 = func_0x00011da31800(&uStack_10), iVar9 == 0))
       && (((*(uint2 *)*pxRam000000011d6ac598 >> 1 & 1) != 0 &&
           (pcVar15 = (code *)func_0x00011ca368dc(), pcVar15 != (code *)0x0)))) {
      (*pcVar15)(xRam000000011d6ac5c8,uStack_10 & 0xffffffff,xRam000000011d6ac5c0,0x33,xRam000000011d6ac458);
    }
    *(int2 *)*pxRam000000011d6ac5d0 = *(int2 *)*pxRam000000011d6ac5d0 + 1;
  }
code_r0x00011d6a8cd8:
  func_0x00011ca37134(0,xRam000000011d6ac5e0,0x33,xRam000000011d6ac5d8,xRam000000011d6ac458);
  return 0xd;
code_r0x00011d6aad44:
  *(xunknown1 *)(iVar24 + 0xc) = 0;
  *(xunknown8 *)(iVar24 + 0x30) = 0;
  *(xunknown4 *)(iVar24 + 0x38) = *(xunknown4 *)(param_1 + 0x470);
  *(xunknown4 *)(iVar24 + 0x3c) = *(xunknown4 *)(param_1 + 0x474);
  *pxVar13 = (int2)*(xunknown4 *)(param_1 + 0x470);
  pxVar13[1] = (int2)*(xunknown4 *)(param_1 + 0x474);
  *(xunknown1 *)(pxVar13 + 0x12) = *(xunknown1 *)(param_1 + 0x18);
  func_0x00011d72f590(*(xunknown8 *)(param_1 + 0x430),*(xunknown4 *)(param_1 + 0x438),*(xunknown4 *)(param_1 + 0x480),
                      pxVar13 + 0x10);
  if (*puVar12 - 0x11 < 5) {
    func_0x00011d740280(*(xunknown4 *)(param_1 + 0x438),pxVar13);
  }
  else {
    *(xunknown4 *)(pxVar13 + 0x14) = 5;
  }
  *(xunknown8 *)(pxVar13 + 4) = *(xunknown8 *)(param_1 + 0x440);
  *(xunknown8 *)(pxVar13 + 8) = *(xunknown8 *)(param_1 + 0x448);
  if (*(int4 *)(param_1 + 0x484) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = (*(int4 *)(param_1 + 0x484) != 1) + 1;
  }
  *(int4 *)(pxVar13 + 0x16) = iVar9;
  if (*puVar12 == 0xc) {
    *(xunknown8 *)(pxVar13 + 4) = 0;
    iVar24 = *(int8 *)(param_1 + 0x20);
  }
  else {
code_r0x00011d6aa59c:
    iVar24 = *(int8 *)(param_1 + 0x20);
  }
code_r0x00011d6a9520:
  uVar21 = uVar21 + 1 & 0xff;
code_r0x00011d6a8d8c:
  if (*(char *)(param_1 + 0x419) == '\0') {
    func_0x00011d731940(0x13,iVar24);
    iVar24 = *(int8 *)(param_1 + 0x20);
  }
code_r0x00011d6a8d94:
  puVar12 = (uint4 *)(iVar24 + 0x2d0);
  *(uint4 **)(param_1 + 0x20) = puVar12;
  uVar7 = *(uint4 *)(iVar24 + 0x2d0);
  pxVar6 = pxRam000000011d6ac598;
  goto joined_r0x00011d6a8d54;
}
