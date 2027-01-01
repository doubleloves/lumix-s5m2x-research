
xunknown8 F_3DBE20(int4 param_1,int8 param_2)

{
  uint4 uVar1;
  int4 iVar2;
  xunknown4 *pxVar3;
  uint8 uVar4;
  uint4 uVar5;
  uint8 uVar6;
  xunknown8 *pxVar7;
  xunknown8 xVar8;
  char *pcStack_8;
  
  pxVar3 = (xunknown4 *)func_0x00011ca3625c(xRam000000011ce12718,0,0x3c0);
  uVar5 = 0x1000;
  *pxVar3 = xRam000000000e200000;
  pxVar3[1] = xRam000000000e20000c;
  pxVar3[2] = xRam000000000e200014;
  pxVar3[3] = xRam000000000e200018;
  pxVar3[4] = xRam000000000e20001c;
  pxVar3[5] = xRam000000000e200020;
  pxVar3[6] = xRam000000000e200024;
  pxVar3[7] = xRam000000000e200028;
  pxVar3[8] = xRam000000000e200034;
  pxVar3 = pxVar3 + 9;
  do {
    *pxVar3 = *(xunknown4 *)(uint8)(uVar5 | 0xe200000);
    pxVar3[1] = *(xunknown4 *)(uint8)(uVar5 | 0xe200004);
    pxVar3[2] = *(xunknown4 *)(uint8)(uVar5 | 0xe200008);
    pxVar3[3] = *(xunknown4 *)(uint8)(uVar5 | 0xe20000c);
    pxVar3[4] = *(xunknown4 *)(uint8)(uVar5 | 0xe200010);
    pxVar3[5] = *(xunknown4 *)(uint8)(uVar5 | 0xe200014);
    pxVar3[6] = *(xunknown4 *)(uint8)(uVar5 | 0xe200018);
    pxVar3[7] = *(xunknown4 *)(uint8)(uVar5 | 0xe20001c);
    pxVar3[8] = *(xunknown4 *)(uint8)(uVar5 | 0xe200020);
    pxVar3[9] = *(xunknown4 *)(uint8)(uVar5 | 0xe200028);
    pxVar3[10] = *(xunknown4 *)(uint8)(uVar5 | 0xe20002c);
    pxVar3[0xb] = *(xunknown4 *)(uint8)(uVar5 | 0xe200030);
    pxVar3[0xc] = *(xunknown4 *)(uint8)(uVar5 | 0xe200034);
    pxVar3[0xd] = *(xunknown4 *)(uint8)(uVar5 | 0xe200040);
    pxVar3[0xe] = *(xunknown4 *)(uint8)(uVar5 | 0xe200044);
    pxVar3[0xf] = *(xunknown4 *)(uint8)(uVar5 | 0xe200048);
    pxVar3[0x10] = *(xunknown4 *)(uint8)(uVar5 | 0xe200054);
    pxVar3[0x11] = *(xunknown4 *)(uint8)(uVar5 | 0xe200058);
    pxVar3[0x12] = *(xunknown4 *)(uint8)(uVar5 | 0xe20005c);
    pxVar3[0x13] = *(xunknown4 *)(uint8)(uVar5 | 0xe200060);
    pxVar3[0x14] = *(xunknown4 *)(uint8)(uVar5 | 0xe200064);
    pxVar3[0x15] = *(xunknown4 *)(uint8)(uVar5 | 0xe200068);
    pxVar3[0x17] = *(xunknown4 *)(uint8)(uVar5 | 0xe20006c);
    pxVar3[0x18] = *(xunknown4 *)(uint8)(uVar5 | 0xe200070);
    pxVar3[0x19] = *(xunknown4 *)(uint8)(uVar5 | 0xe200074);
    pxVar3[0x1a] = *(xunknown4 *)(uint8)(uVar5 | 0xe200078);
    pxVar3[0x1b] = *(xunknown4 *)(uint8)(uVar5 | 0xe20007c);
    pxVar3[0x1c] = *(xunknown4 *)(uint8)(uVar5 | 0xe200080);
    pxVar3[0x1d] = *(xunknown4 *)(uint8)(uVar5 | 0xe200084);
    pxVar3[0x1e] = *(xunknown4 *)(uint8)(uVar5 | 0xe200088);
    pxVar3[0x1f] = *(xunknown4 *)(uint8)(uVar5 | 0xe20008c);
    pxVar3[0x20] = *(xunknown4 *)(uint8)(uVar5 | 0xe200090);
    uVar1 = uVar5 | 0xe200094;
    uVar5 = uVar5 + 0x1000;
    pxVar3[0x16] = *(xunknown4 *)(uint8)uVar1;
    pxVar3 = pxVar3 + 0x21;
  } while (uVar5 != 0x8000);
  if (param_1 < 2) {
    func_0x00011ce10df0(0);
  }
  else {
    pcStack_8 = (char *)0x0;
    pxVar7 = (xunknown8 *)(param_2 + 8);
    func_0x00011d12f490(xRam000000011ce12758,xRam000000011ce12750,xRam000000011ce12748,xRam000000011ce12740,
                        xRam000000011ce12738,xRam000000011ce12730,xRam000000011ce12728,xRam000000011ce12720,
                        xRam000000011ce12768,xRam000000011ce12760);
    do {
      uVar4 = func_0x00011ca36bbc(*pxVar7,&pcStack_8,0);
      if (*pcStack_8 == '\0') {
        uVar6 = uVar4 & 0xfff;
        if ((uVar4 & 0xf000) == 0) {
code_r0x00011ce12318:
          func_0x00011ce10be0(uVar6);
        }
        else {
code_r0x00011ce12214:
          func_0x00011ce10030(uVar6);
        }
      }
      else {
        iVar2 = func_0x00011ca36ff4(*pxVar7,xRam000000011ce12770);
        if (iVar2 != 0) {
          xVar8 = *pxVar7;
          iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12778);
          uVar6 = 0;
          if (iVar2 != 0) {
            iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12780);
            uVar6 = 0xc;
            if (iVar2 != 0) {
              iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12788);
              uVar6 = 0x14;
              if (iVar2 != 0) {
                iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12790);
                uVar6 = 0x18;
                if (iVar2 != 0) {
                  iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12798);
                  uVar6 = 0x1c;
                  if (iVar2 != 0) {
                    iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127a0);
                    uVar6 = 0x20;
                    if (iVar2 != 0) {
                      iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127a8);
                      uVar6 = 0x24;
                      if (iVar2 != 0) {
                        iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127b0);
                        if (iVar2 == 0) {
                          uVar6 = 0x28;
                        }
                        else {
                          iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127b8);
                          if (iVar2 != 0) {
                            iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127c0);
                            if (iVar2 == 0) {
                              uVar6 = 0;
                            }
                            else {
                              iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127c8);
                              if (iVar2 == 0) {
                                uVar6 = 4;
                              }
                              else {
                                iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127d0);
                                if (iVar2 == 0) {
                                  uVar6 = 8;
                                }
                                else {
                                  iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127d8);
                                  if (iVar2 == 0) {
                                    uVar6 = 0xc;
                                  }
                                  else {
                                    iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127e0);
                                    if (iVar2 == 0) {
                                      uVar6 = 0x10;
                                    }
                                    else {
                                      iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127e8);
                                      if (iVar2 == 0) {
                                        uVar6 = 0x14;
                                      }
                                      else {
                                        iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127f0);
                                        if (iVar2 == 0) {
                                          uVar6 = 0x18;
                                        }
                                        else {
                                          iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce127f8);
                                          if (iVar2 == 0) {
                                            uVar6 = 0x1c;
                                          }
                                          else {
                                            iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12800);
                                            if (iVar2 == 0) {
                                              uVar6 = 0x20;
                                            }
                                            else {
                                              iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12808);
                                              if (iVar2 == 0) {
                                                uVar6 = 0x28;
                                              }
                                              else {
                                                iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12810);
                                                if (iVar2 == 0) {
                                                  uVar6 = 0x2c;
                                                }
                                                else {
                                                  iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12818);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x30;
                                                  }
                                                  else {
                                                    iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12820);
                                                    if (iVar2 == 0) {
                                                      uVar6 = 0x34;
                                                    }
                                                    else {
                                                      iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12828);
                                                      if (iVar2 == 0) {
                                                        uVar6 = 0x40;
                                                      }
                                                      else {
                                                        iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12830);
                                                        if (iVar2 == 0) {
                                                          uVar6 = 0x44;
                                                        }
                                                        else {
                                                          iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12838);
                                                          if (iVar2 == 0) {
                                                            uVar6 = 0x48;
                                                          }
                                                          else {
                                                            iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12840);
                                                            if (iVar2 == 0) {
                                                              uVar6 = 0x54;
                                                            }
                                                            else {
                                                              iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12848);
                                                              if (iVar2 == 0) {
                                                                uVar6 = 0x58;
                                                              }
                                                              else {
                                                                iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12850
                                                                                           );
                                                                if (iVar2 == 0) {
                                                                  uVar6 = 0x5c;
                                                                }
                                                                else {
                                                                  iVar2 = func_0x00011ca36ff4(xVar8,
                                                           xRam000000011ce12858);
                                                           if (iVar2 == 0) {
                                                             uVar6 = 0x60;
                                                           }
                                                           else {
                                                             iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12860);
                                                             if (iVar2 == 0) {
                                                               uVar6 = 100;
                                                             }
                                                             else {
                                                               iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12868)
                                                               ;
                                                               if (iVar2 == 0) {
                                                                 uVar6 = 0x68;
                                                               }
                                                               else {
                                                                 iVar2 = func_0x00011ca36ff4(xVar8,
                                                           xRam000000011ce12870);
                                                           if (iVar2 == 0) {
                                                             uVar6 = 0x94;
                                                           }
                                                           else {
                                                             iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12878);
                                                             if (iVar2 == 0) {
                                                               uVar6 = 0x6c;
                                                             }
                                                             else {
                                                               iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12880)
                                                               ;
                                                               if (iVar2 == 0) {
                                                                 uVar6 = 0x70;
                                                               }
                                                               else {
                                                                 iVar2 = func_0x00011ca36ff4(xVar8,
                                                           xRam000000011ce12888);
                                                           if (iVar2 == 0) {
                                                             uVar6 = 0x74;
                                                           }
                                                           else {
                                                             iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12890);
                                                             if (iVar2 == 0) {
                                                               uVar6 = 0x78;
                                                             }
                                                             else {
                                                               iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce12898)
                                                               ;
                                                               if (iVar2 == 0) {
                                                                 uVar6 = 0x7c;
                                                               }
                                                               else {
                                                                 iVar2 = func_0x00011ca36ff4(xVar8,
                                                           xRam000000011ce128a0);
                                                           if (iVar2 == 0) {
                                                             uVar6 = 0x80;
                                                           }
                                                           else {
                                                             iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce128a8);
                                                             if (iVar2 == 0) {
                                                               uVar6 = 0x84;
                                                             }
                                                             else {
                                                               iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce128b0)
                                                               ;
                                                               if (iVar2 == 0) {
                                                                 uVar6 = 0x88;
                                                               }
                                                               else {
                                                                 iVar2 = func_0x00011ca36ff4(xVar8,
                                                           xRam000000011ce128b8);
                                                           if (iVar2 == 0) {
                                                             uVar6 = 0x8c;
                                                           }
                                                           else {
                                                             iVar2 = func_0x00011ca36ff4(xVar8,xRam000000011ce128c0);
                                                             if (iVar2 != 0) {
                                                               func_0x00011d12f490(xRam000000011ce128c8,*pxVar7);
                                                               goto code_r0x00011ce12218;
                                                             }
                                                             uVar6 = 0x90;
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                           }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                            goto code_r0x00011ce12214;
                          }
                          uVar6 = 0x34;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
          goto code_r0x00011ce12318;
        }
        func_0x00011ce10df0(1);
      }
code_r0x00011ce12218:
      pxVar7 = pxVar7 + 1;
    } while ((xunknown8 *)(param_2 + 0x10 + (uint8)(param_1 - 2) * 8) != pxVar7);
    func_0x00011d12f490(xRam000000011ce128d0);
  }
  return 0;
}
