
xunknown8 F_806BD0(xunknown8 *param_1,int4 *param_2,int4 *param_3)

{
  uint4 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  char cVar4;
  xunknown8 xVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  int4 iVar9;
  int4 iVar10;
  int8 iVar11;
  xunknown8 xVar12;
  bool bVar13;
  uint4 uVar14;
  uint4 uStack_324;
  int4 iStack_304;
  char *pcStack_300;
  xunknown1 axStack_2f1 [17];
  char acStack_2e0 [240];
  char acStack_1f0 [240];
  uint1 auStack_100 [256];
  
  pcStack_300 = (char *)*param_1;
  iStack_304 = *param_2;
  param_3[2] = 0;
  param_3[3] = 0;
  param_3[1] = 0;
  *param_3 = 0;
  param_3[4] = 0x3f800000;
  param_3[5] = 0x3f800000;
  param_3[6] = 0x3f800000;
  param_3[7] = 0x2e;
  if (0 < iStack_304) {
    bVar13 = false;
    bVar8 = false;
    bVar7 = false;
    bVar6 = false;
    uStack_324 = 0;
    do {
      func_0x00011d23c1b0(&pcStack_300,&iStack_304,auStack_100);
      if (auStack_100[0] != 0) {
        if (auStack_100[0] == 0x23) {
          uVar14 = 0;
          uVar3 = 0x23;
          do {
            iVar11 = func_0x00011ca361bc();
            uVar2 = uVar3 - 0x20;
            if ((*(uint1 *)(iVar11 + (uint8)uVar3 + 1) & 3) != 2) {
              uVar2 = uVar3;
            }
            auStack_100[(int4)uVar14] = uVar2;
            uVar14 = uVar14 + 1 & 0xff;
            uVar3 = auStack_100[(int4)uVar14];
          } while (uVar3 != 0);
          iVar9 = func_0x00011ca37344(auStack_100,xRam000000011d23d430,axStack_2f1);
          if (((iVar9 == 1) && (iVar9 = func_0x00011ca37304(axStack_2f1,xRam000000011d23d438,0x11), iVar9 == 0)) &&
             (!bVar13)) {
            iVar9 = func_0x00011ca37344(auStack_100,xRam000000011d23d440,acStack_1f0);
            xVar5 = xRam000000011d23d448;
            if (iVar9 != 1) goto code_r0x00011d23cdc8;
            if (acStack_1f0[0] != '\0') {
              uVar14 = 0;
              cVar4 = acStack_1f0[0];
              do {
                if (cVar4 == -0x7f) {
                  uVar1 = uVar14 + 1;
                  iVar9 = uVar14 + 1;
                  uVar14 = uVar14 + 2 & 0xff;
                  uVar1 = uVar1 & 0xff;
                  if (acStack_1f0[iVar9] != '@') goto code_r0x00011d23cda0;
                }
                else if (cVar4 == -0x1d) {
                  if ((acStack_1f0[(int4)(uVar14 + 1)] != -0x80) || (acStack_1f0[(int4)(uVar14 + 2)] != -0x80)) {
                    uVar1 = uVar14 + 1 & 0xff;
                    goto code_r0x00011d23cda0;
                  }
                  uVar14 = uVar14 + 3 & 0xff;
                }
                else {
                  uVar14 = uVar14 + 1 & 0xff;
                  if (cVar4 != ' ' && cVar4 != '\t') {
                    uVar1 = uVar14;
code_r0x00011d23cda0:
                    uVar14 = uVar1;
                    acStack_2e0[(int4)uStack_324] = cVar4;
                    uStack_324 = uStack_324 + 1 & 0xff;
                  }
                }
                cVar4 = acStack_1f0[(int4)uVar14];
              } while (cVar4 != '\0');
            }
            xVar12 = func_0x00011ca365fc(xRam000000011d23d448);
            iVar10 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
            xVar5 = xRam000000011d23d450;
            iVar9 = 0;
            if (iVar10 != 0) {
              xVar12 = func_0x00011ca365fc(xRam000000011d23d450);
              iVar10 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
              xVar5 = xRam000000011d23d458;
              iVar9 = 1;
              if (iVar10 != 0) {
                xVar12 = func_0x00011ca365fc(xRam000000011d23d458);
                iVar10 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                xVar5 = xRam000000011d23d460;
                iVar9 = 2;
                if (iVar10 != 0) {
                  xVar12 = func_0x00011ca365fc(xRam000000011d23d460);
                  iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                  xVar5 = xRam000000011d23d468;
                  if (iVar9 != 0) {
                    xVar12 = func_0x00011ca365fc(xRam000000011d23d468);
                    iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                    xVar5 = xRam000000011d23d470;
                    if (iVar9 != 0) {
                      xVar12 = func_0x00011ca365fc(xRam000000011d23d470);
                      iVar10 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                      xVar5 = xRam000000011d23d478;
                      iVar9 = 0xe;
                      if (iVar10 != 0) {
                        xVar12 = func_0x00011ca365fc(xRam000000011d23d478);
                        iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                        xVar5 = xRam000000011d23d480;
                        if (iVar9 == 0) {
                          iVar9 = 5;
                        }
                        else {
                          xVar12 = func_0x00011ca365fc(xRam000000011d23d480);
                          iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                          xVar5 = xRam000000011d23d488;
                          if (iVar9 == 0) {
                            iVar9 = 6;
                          }
                          else {
                            xVar12 = func_0x00011ca365fc(xRam000000011d23d488);
                            iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                            xVar5 = xRam000000011d23d490;
                            if (iVar9 == 0) {
                              iVar9 = 3;
                            }
                            else {
                              xVar12 = func_0x00011ca365fc(xRam000000011d23d490);
                              iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                              xVar5 = xRam000000011d23d498;
                              if (iVar9 != 0) {
                                xVar12 = func_0x00011ca365fc(xRam000000011d23d498);
                                iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                xVar5 = xRam000000011d23d4a0;
                                if (iVar9 != 0) {
                                  xVar12 = func_0x00011ca365fc(xRam000000011d23d4a0);
                                  iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                  xVar5 = xRam000000011d23d4a8;
                                  if (iVar9 != 0) {
                                    xVar12 = func_0x00011ca365fc(xRam000000011d23d4a8);
                                    iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                    xVar5 = xRam000000011d23d4b0;
                                    if (iVar9 != 0) {
                                      xVar12 = func_0x00011ca365fc(xRam000000011d23d4b0);
                                      iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                      xVar5 = xRam000000011d23d4b8;
                                      if (iVar9 != 0) {
                                        xVar12 = func_0x00011ca365fc(xRam000000011d23d4b8);
                                        iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                        xVar5 = xRam000000011d23d4c0;
                                        if (iVar9 != 0) {
                                          xVar12 = func_0x00011ca365fc(xRam000000011d23d4c0);
                                          iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                          xVar5 = xRam000000011d23d4c8;
                                          if (iVar9 == 0) {
                                            iVar9 = 0x1e;
                                            goto code_r0x00011d23cf5c;
                                          }
                                          xVar12 = func_0x00011ca365fc(xRam000000011d23d4c8);
                                          iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                          xVar5 = xRam000000011d23d4d0;
                                          if (iVar9 != 0) {
                                            xVar12 = func_0x00011ca365fc(xRam000000011d23d4d0);
                                            iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                            xVar5 = xRam000000011d23d4d8;
                                            if (iVar9 != 0) {
                                              xVar12 = func_0x00011ca365fc(xRam000000011d23d4d8);
                                              iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                              xVar5 = xRam000000011d23d4e0;
                                              if (iVar9 != 0) {
                                                xVar12 = func_0x00011ca365fc(xRam000000011d23d4e0);
                                                iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                xVar5 = xRam000000011d23d4e8;
                                                if (iVar9 != 0) {
                                                  xVar12 = func_0x00011ca365fc(xRam000000011d23d4e8);
                                                  iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                  xVar5 = xRam000000011d23d4f0;
                                                  if (iVar9 != 0) {
                                                    xVar12 = func_0x00011ca365fc(xRam000000011d23d4f0);
                                                    iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                    xVar5 = xRam000000011d23d4f8;
                                                    if (iVar9 != 0) {
                                                      xVar12 = func_0x00011ca365fc(xRam000000011d23d4f8);
                                                      iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                      xVar5 = xRam000000011d23d500;
                                                      if (iVar9 != 0) {
                                                        xVar12 = func_0x00011ca365fc(xRam000000011d23d500);
                                                        iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                        xVar5 = xRam000000011d23d508;
                                                        if (iVar9 == 0) {
                                                          iVar9 = 0xc;
                                                        }
                                                        else {
                                                          xVar12 = func_0x00011ca365fc(xRam000000011d23d508);
                                                          iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                          xVar5 = xRam000000011d23d510;
                                                          if (iVar9 != 0) {
                                                            xVar12 = func_0x00011ca365fc(xRam000000011d23d510);
                                                            iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                            xVar5 = xRam000000011d23d518;
                                                            if (iVar9 != 0) {
                                                              xVar12 = func_0x00011ca365fc(xRam000000011d23d518);
                                                              iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                              xVar5 = xRam000000011d23d520;
                                                              if (iVar9 != 0) {
                                                                xVar12 = func_0x00011ca365fc(xRam000000011d23d520);
                                                                iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12);
                                                                xVar5 = xRam000000011d23d528;
                                                                if (iVar9 != 0) {
                                                                  xVar12 = func_0x00011ca365fc(xRam000000011d23d528);
                                                                  iVar9 = func_0x00011ca37304(acStack_2e0,xVar5,xVar12
                                                                                             );
                                                                  xVar5 = xRam000000011d23d530;
                                                                  if (iVar9 != 0) {
                                                                    xVar12 = func_0x00011ca365fc(xRam000000011d23d530)
                                                                    ;
                                                                    iVar10 = func_0x00011ca37304(acStack_2e0,xVar5,
                                                                                                 xVar12);
                                                                    iVar9 = 0x2e;
                                                                    if (iVar10 == 0) {
                                                                      iVar9 = 10;
                                                                    }
                                                                    goto code_r0x00011d23cf5c;
                                                                  }
                                                                }
                                                              }
                                                              iVar9 = 0x30;
                                                              goto code_r0x00011d23cf5c;
                                                            }
                                                          }
                                                          iVar9 = 0x22;
                                                        }
                                                        goto code_r0x00011d23cf5c;
                                                      }
                                                    }
                                                  }
                                                  iVar9 = 9;
                                                  goto code_r0x00011d23cf5c;
                                                }
                                              }
                                              iVar9 = 0x10;
                                              goto code_r0x00011d23cf5c;
                                            }
                                          }
                                          iVar9 = 0xf;
                                          goto code_r0x00011d23cf5c;
                                        }
                                      }
                                      iVar9 = 4;
                                      goto code_r0x00011d23cf5c;
                                    }
                                  }
                                  iVar9 = 0x11;
                                  goto code_r0x00011d23cf5c;
                                }
                              }
                              iVar9 = 0xd;
                            }
                          }
                        }
                      }
                      goto code_r0x00011d23cf5c;
                    }
                  }
                  iVar9 = 0x12;
                }
              }
            }
code_r0x00011d23cf5c:
            bVar13 = true;
            param_3[7] = iVar9;
          }
        }
        else {
          iVar9 = func_0x00011ca37344(auStack_100,xRam000000011d23d430,axStack_2f1);
          if (iVar9 == 1) {
            iVar9 = func_0x00011ca37304(axStack_2f1,xRam000000011d23d538,0x11);
            if (iVar9 == 0 && !bVar7) {
              iVar9 = func_0x00011ca37344(auStack_100,xRam000000011d23d540,param_3);
              bVar7 = iVar9 == 1;
            }
            else {
              iVar9 = func_0x00011ca37304(axStack_2f1,xRam000000011d23d548,0x11);
              if (iVar9 == 0 && !bVar8) {
                iVar9 = func_0x00011ca37344(auStack_100,xRam000000011d23d550,param_3 + 1,param_3 + 2,param_3 + 3);
                bVar8 = iVar9 == 3;
              }
              else {
                iVar9 = func_0x00011ca37304(axStack_2f1,xRam000000011d23d558,0x11);
                if ((iVar9 == 0) && (!bVar6)) {
                  iVar9 = func_0x00011ca37344(auStack_100,xRam000000011d23d560,param_3 + 4,param_3 + 5,param_3 + 6);
                  bVar6 = iVar9 == 3;
                }
              }
            }
          }
        }
      }
      if ((uint1)(*pcStack_300 - 0x2cU) < 0xe) {
code_r0x00011d23cdc8:
        if (iStack_304 < 1 || !bVar7) {
          return 1;
        }
        if (*param_3 - 2U < 0x20) {
          *param_1 = pcStack_300;
          *param_2 = iStack_304;
          return 0;
        }
        return 1;
      }
    } while (0 < iStack_304);
  }
  return 1;
}
