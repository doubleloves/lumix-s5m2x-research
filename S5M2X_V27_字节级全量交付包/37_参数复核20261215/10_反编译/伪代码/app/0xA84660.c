
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A84660(int2 param_1)

{
  char cVar1;
  int2 iVar2;
  int2 iVar3;
  uint4 uVar4;
  uint4 *puVar5;
  unkuint3 Var6;
  uint2 uVar7;
  bool bVar8;
  int4 iVar9;
  uint4 uVar10;
  uint4 uVar11;
  xunknown4 *pxVar12;
  code *pcVar13;
  int8 iVar14;
  char *pcVar15;
  uint4 uVar16;
  uint4 uVar17;
  xunknown4 *pxVar18;
  int8 iVar19;
  int8 iVar20;
  int8 iVar21;
  int2 iVar22;
  int2 *piVar23;
  uint2 *puVar24;
  xunknown8 xVar25;
  int2 *piVar26;
  xunknown4 xVar27;
  uint4 uVar28;
  int8 iVar29;
  int8 iVar30;
  int8 iVar31;
  xunknown1 *pxVar32;
  uint8 uVar33;
  int4 *piVar34;
  int8 iVar35;
  int4 iVar36;
  int4 iVar37;
  int4 iVar38;
  uint8 uVar39;
  xunknown1 xStack0000000000000000;
  int2 *piStack_488;
  int4 iStack_480;
  int4 iStack_470;
  int4 iStack_450;
  xunknown4 xStack_44c;
  uint4 uStack_448;
  int4 iStack_444;
  xunknown4 xStack_440;
  xunknown4 xStack_43c;
  uint4 uStack_438;
  xunknown4 xStack_434;
  xunknown4 xStack_430;
  xunknown8 xStack_42c;
  uint2 uStack_424;
  int2 iStack_422;
  int2 iStack_420;
  int2 iStack_41e;
  uint2 uStack_41c;
  xunknown4 axStack_418 [8];
  xunknown4 axStack_3f8 [16];
  xunknown4 xStack_3b8;
  xunknown4 xStack_3b4;
  xunknown4 xStack_3b0;
  xunknown2 xStack_3ac;
  xunknown1 xStack_3aa;
  xunknown2 xStack_3a8;
  xunknown8 xStack_3a4;
  int4 iStack_39c;
  uint4 uStack_398;
  uint4 uStack_394;
  uint4 uStack_390;
  xunknown4 xStack_378;
  int4 aiStack_36c [17];
  xunknown1 axStack_328 [20];
  xunknown4 axStack_314 [4];
  int4 iStack_304;
  xunknown4 axStack_2f4 [8];
  xunknown4 axStack_2d4 [4];
  xunknown4 xStack_2c4;
  xunknown1 axStack_2b4 [212];
  xunknown1 axStack_1e0 [2];
  int2 aiStack_1de [3];
  int4 iStack_1d8;
  xunknown2 xStack_1d4;
  xunknown2 xStack_1d2;
  xunknown2 xStack_1d0;
  uint2 auStack_1ce [4];
  uint2 uStack_1c6;
  xunknown8 xStack_1be;
  int2 iStack_15a;
  xunknown2 xStack_158;
  uint2 uStack_156;
  int2 iStack_146;
  
  iVar38 = (int4)param_1;
  if ((*puRam000000011d4bd0d8 >> 4 & 1) == 0) {
code_r0x00011d4ba694:
    iVar31 = iRam000000011d4bd0d0 + (int8)iVar38 * 0x2d0;
    iVar30 = *(int8 *)(iVar31 + 0x28);
    uVar11 = *(uint4 *)(iVar31 + 0x24);
    if ((uVar11 >> 2 & 1) != 0) goto code_r0x00011d4ba6b0;
code_r0x00011d4ba7f4:
    xStack_44c = 0;
    func_0x00011ca370a4(axStack_2b4,iVar30 + 0x300,0xd4);
    iVar9 = func_0x00011dac7110(axStack_2b4);
    if (iVar9 != 0) {
      if ((*puRam000000011d4bd0d8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 == (code *)0x0) {
        return 2;
      }
      xVar25 = 0xa49;
      goto code_r0x00011d4ba854;
    }
    if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xa4a,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar31 + 4),4);
    }
    uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + (int8)iVar38 * 0x2d0 + 0x24);
    if ((uVar11 >> 5 & 1) == 0) goto code_r0x00011d4ba6b4;
code_r0x00011d4baae0:
    iVar31 = (int8)iVar38;
    if ((uVar11 >> 2 & 1) == 0) {
      uVar33 = 0;
      uVar11 = 0;
      do {
        uVar10 = uVar11 + *(uint1 *)(iVar30 + uVar33 + 0x3e4) & 0xff;
        if (0x11 < uVar10) {
          if ((*puRam000000011d4bd0d8 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 == (code *)0x0) {
            return 2;
          }
          (*pcVar13)(xRam000000011d4bd138,0xab6,xRam000000011d4bd100,xRam000000011d4bd0f0,0xab6,xRam000000011d4bd0e8,
                     (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4),uVar33 & 0xffffffff,
                     *(xunknown1 *)(iVar30 + (int4)uVar33 + 0x3e4));
          return 2;
        }
        if (uVar11 < uVar10) {
          iVar9 = 0;
          do {
            aiStack_36c[(int4)(uVar11 + iVar9)] = (int4)uVar33;
            axStack_328[(int4)(uVar11 + iVar9)] = (char)iVar9;
            iVar9 = iVar9 + 1;
          } while ((uVar10 + ~uVar11 & 0xff) + 1 != iVar9);
        }
        uVar33 = uVar33 + 1;
        uVar11 = uVar10;
      } while (uVar33 != 4);
      if (uVar10 != 0x11) {
        iVar9 = uVar10 + 1;
        uVar11 = 0x10 - uVar10;
        do {
          aiStack_36c[(int4)uVar10] = 7;
          axStack_328[(int4)uVar10] = 0;
          uVar10 = uVar10 + 1;
        } while (iVar9 + (uVar11 & 0xff) != uVar10);
      }
      iVar9 = func_0x00011dac77c0(aiStack_36c);
      if (iVar9 != 0) {
        if ((*puRam000000011d4bd0d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 == (code *)0x0) {
          return 2;
        }
        xVar25 = 0xac8;
code_r0x00011d4ba854:
        (*pcVar13)(xRam000000011d4bd108,xVar25,xRam000000011d4bd100,xRam000000011d4bd0f0,xVar25,xRam000000011d4bd0e8,
                   iVar9);
        return 2;
      }
      if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
        uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
      }
      else {
        iVar31 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
        (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xaca,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar31 + 4),4)
        ;
        uVar11 = *(uint4 *)(iVar31 + 0x24);
      }
    }
  }
  else {
    if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0) {
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 != (code *)0x0) {
        iVar30 = iRam000000011d4bd0d0 + (int8)iVar38 * 0x2d0;
        (*pcVar13)(xRam000000011d4bd0f8,xRam000000011d4bd0f0,0xa3b,xRam000000011d4bd0e8,*(xunknown4 *)(iVar30 + 0x24),
                   (int8)*(int2 *)(iVar30 + 4));
      }
      goto code_r0x00011d4ba694;
    }
    iVar31 = iRam000000011d4bd0d0 + (int8)iVar38 * 0x2d0;
    iVar30 = *(int8 *)(iVar31 + 0x28);
    uVar11 = *(uint4 *)(iVar31 + 0x24);
    if ((uVar11 >> 2 & 1) == 0) goto code_r0x00011d4ba7f4;
code_r0x00011d4ba6b0:
    xStack_44c = 0;
    if ((uVar11 >> 5 & 1) == 0) {
code_r0x00011d4ba6b4:
      iVar31 = (int8)iVar38;
      pxVar12 = axStack_314;
      uVar11 = 0;
      pxVar18 = (xunknown4 *)(iVar30 + 0x5e4);
      do {
        uVar10 = pxVar18[8];
        if (7 < uVar10) {
          if ((*puRam000000011d4bd0d8 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 == (code *)0x0) {
            return 2;
          }
          (*pcVar13)(xRam000000011d4bd118,0xa80,xRam000000011d4bd100,xRam000000011d4bd0f0,0xa80,xRam000000011d4bd0e8,
                     (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4),uVar11,
                     *(xunknown4 *)(iVar30 + (uint8)uVar11 * 4 + 0x604));
          return 2;
        }
        if (*(int4 *)(iVar30 + 0x3d0) == 1) {
          *pxVar12 = *(xunknown4 *)(iRam000000011d4bd120 + (uint8)uVar10 * 4);
        }
        else {
          *pxVar12 = *(xunknown4 *)(iRam000000011d4bd128 + (uint8)uVar10 * 4);
        }
        pxVar12[0x10] = *(xunknown4 *)(iRam000000011d4bd130 + (uint8)uVar10 * 4);
        if ((uVar11 == 4 & *(uint1 *)(iVar30 + 0x116c)) != 0) {
          if (uVar10 == 0) {
            iStack_304 = 1;
            xStack_2c4 = 1;
          }
          else {
            iStack_304 = iStack_304 + -1;
            xStack_2c4 = 0;
          }
        }
        uVar11 = uVar11 + 1;
        pxVar12[8] = *pxVar18;
        pxVar12 = pxVar12 + 1;
        pxVar18 = pxVar18 + 1;
      } while (uVar11 != 8);
      iVar9 = func_0x00011dac78f0(axStack_314);
      if (iVar9 != 0) {
        if ((*puRam000000011d4bd0d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 == (code *)0x0) {
          return 2;
        }
        xVar25 = 0xaa5;
        goto code_r0x00011d4ba780;
      }
      if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xaa7,xRam000000011d4bd0e8,
                   (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4),0x20);
      }
      iVar9 = func_0x00011dac86a0(iVar30 + 0x624);
      if (iVar9 != 0) {
        if ((*puRam000000011d4bd0d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 == (code *)0x0) {
          return 2;
        }
        xVar25 = 0xaab;
        goto code_r0x00011d4ba780;
      }
      uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
      goto code_r0x00011d4baae0;
    }
  }
  iVar31 = (int8)iVar38;
  if ((uVar11 >> 4 & 1) == 0) {
    iVar9 = func_0x00011dac7a40(iVar30 + 0x5d8);
    if (iVar9 != 0) {
      if ((*puRam000000011d4bd0d8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 == (code *)0x0) {
        return 2;
      }
      xVar25 = 0xad1;
code_r0x00011d4ba780:
      (*pcVar13)(xRam000000011d4bd108,xVar25,xRam000000011d4bd100,xRam000000011d4bd0f0,xVar25,xRam000000011d4bd0e8,
                 iVar9);
      return 2;
    }
    if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
      uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
    }
    else {
      iVar19 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
      (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xad3,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar19 + 4),0x10
                );
      uVar11 = *(uint4 *)(iVar19 + 0x24);
    }
  }
  if (((uVar11 ^ 0xffffffff) & 0x100008) == 0) {
    uVar10 = 1;
code_r0x00011d4bb0ac:
    piVar34 = (int4 *)(iVar30 + 0x2b4);
    iVar19 = 0;
    iVar29 = iVar31 * 0x2d0;
    do {
      if (*piVar34 != 1) {
        if (iVar19 == 0) {
          iStack_480 = 0;
          iStack_470 = 8;
        }
        else {
          bVar8 = ((uint4)iVar19 & 0xff) != 1;
          iStack_470 = 10;
          if (bVar8) {
            iStack_470 = 0xc;
          }
          iStack_480 = 3;
          if (bVar8) {
            iStack_480 = 6;
          }
        }
        uVar16 = 0x4000 << (uint8)((uint4)iVar19 & 0x1f);
        iVar36 = 0;
        while( true ) {
          if ((uVar16 & uVar11) == 0) {
            uVar11 = iStack_470 + iVar36;
            iVar9 = func_0x00011dacaf40(uVar11,iVar30 + (uint8)uVar11 * 0xa0 + 0x7f8);
            if (iVar9 != 0) {
              if ((*puRam000000011d4bd0d8 & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 == (code *)0x0) {
                return 2;
              }
              xVar25 = 0xbb6;
              goto code_r0x00011d4bb508;
            }
            iVar20 = iVar30 + (uint8)uVar11 * 0xa0;
            xStack_43c = 1;
            uStack_438 = *(uint4 *)(iVar20 + 0x808);
            xStack_434 = *(xunknown4 *)(iVar20 + 0x80c);
            iVar9 = func_0x00011daccb30(uVar11,&xStack_43c);
            uVar17 = uStack_438;
            if (iVar9 != 0) {
              if ((*puRam000000011d4bd0d8 & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 == (code *)0x0) {
                return 2;
              }
              xVar25 = 0xbbe;
              goto code_r0x00011d4bb508;
            }
            if ((uStack_438 & 0xfffffffd) == 1) {
              iVar9 = func_0x00011daccc80(uVar11,*(xunknown4 *)(iVar20 + 0x810));
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xbc2;
                goto code_r0x00011d4bb508;
              }
              iVar20 = iVar30 + (uint8)uVar11 * 0xa0 + 0x858;
              iVar9 = func_0x00011dacccc0(uVar11,0,iVar20);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xbc6;
                goto code_r0x00011d4bb508;
              }
              func_0x00011dacccc0(uVar11,uVar17 & 0xfffffffd,iVar20);
            }
            iStack_444 = *(int4 *)(iVar30 + (uint8)uVar11 * 0xa0 + 0x820);
            uStack_448 = iStack_444 + 0x3fe;
            if (-1 < (int4)(iStack_444 + 0x1ffU)) {
              uStack_448 = iStack_444 + 0x1ffU;
            }
            uStack_448 = uStack_448 & 0xfffffe00;
            xStack_440 = 1;
            iVar9 = func_0x00011dacd320(iStack_480 + iVar36,&uStack_448);
            if (iVar9 != 0) {
              if ((*puRam000000011d4bd0d8 & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 == (code *)0x0) {
                return 2;
              }
              xVar25 = 0xbd0;
              goto code_r0x00011d4bb508;
            }
            if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
              uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar29 + 0x24);
            }
            else {
              iVar20 = iRam000000011d4bd0d0 + iVar29;
              (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xbd2,xRam000000011d4bd0e8,
                         (int8)*(int2 *)(iVar20 + 4),uVar16);
              uVar11 = *(uint4 *)(iVar20 + 0x24);
            }
          }
          if ((uVar11 >> 9 & 1) == 0) {
            iVar9 = func_0x00011dacd170((uint8)(uint4)(iStack_480 + iVar36),
                                        iVar30 + (uint8)(uint4)(iStack_480 + iVar36) * 3 + 0x7d8);
            if (iVar9 != 0) {
              if ((*puRam000000011d4bd0d8 & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 == (code *)0x0) {
                return 2;
              }
              xVar25 = 0xbd8;
              goto code_r0x00011d4bb508;
            }
            if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
              uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar29 + 0x24);
            }
            else {
              iVar20 = iRam000000011d4bd0d0 + iVar29;
              (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xbda,xRam000000011d4bd0e8,
                         (int8)*(int2 *)(iVar20 + 4),0x200);
              uVar11 = *(uint4 *)(iVar20 + 0x24);
            }
          }
          if (iVar36 != 0) break;
          iVar36 = 1;
        }
      }
      iVar19 = iVar19 + 1;
      piVar34 = piVar34 + 1;
    } while (iVar19 != 3);
    piVar34 = (int4 *)(iVar30 + 0x2c0);
    iVar19 = 0;
    iVar29 = iVar31 * 0x2d0;
    do {
      uVar16 = (uint4)iVar19;
      if (*piVar34 != 1) {
        if (iVar19 == 0) {
          uVar28 = 0;
          uVar17 = 2;
        }
        else {
          bVar8 = (uVar16 & 0xff) == 1;
          uVar28 = 2;
          if (bVar8) {
            uVar28 = 1;
          }
          uVar17 = 5;
          if (!bVar8) {
            uVar17 = 8;
          }
        }
        if ((uVar11 >> 8 & 1) == 0) {
          iVar9 = func_0x00011daccf90(uVar28,iVar30 + (uint8)uVar28 * 0x28 + 0x760);
          if (iVar9 != 0) {
            if ((*puRam000000011d4bd0d8 & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 == (code *)0x0) {
              return 2;
            }
            xVar25 = 0xbf7;
            goto code_r0x00011d4bb508;
          }
          if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
            uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar29 + 0x24);
          }
          else {
            iVar20 = iRam000000011d4bd0d0 + iVar29;
            (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xbf9,xRam000000011d4bd0e8,
                       (int8)*(int2 *)(iVar20 + 4),0x100);
            uVar11 = *(uint4 *)(iVar20 + 0x24);
          }
        }
        uVar4 = 0x20000 << (uint8)(uVar16 & 0x1f);
        if ((uVar4 & uVar11) == 0) {
          iVar20 = iVar30 + 0x10b8 + iVar19 * 0x30;
          iVar9 = func_0x00011d415c80(param_1,uVar28,2,iVar20);
          if (iVar9 != 0) {
            if ((((*puRam000000011d4bd0d8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) != 0)) &&
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
              (*pcVar13)(xRam000000011d4bd148,0xc01,xRam000000011d4bd100,xRam000000011d4bd0f0,0xc01,
                         xRam000000011d4bd0e8,(int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4));
            }
            if (iVar9 == 1) {
              pcVar15 = (char *)func_0x00011d418e50(param_1,1);
              if (pcVar15 == (char *)0x0) {
                return 1;
              }
              if (*pcVar15 != '\0') {
                return 1;
              }
              iVar30 = iVar30 + (int8)(int4)uVar16 * 0x30;
              func_0x00011db383d0(pcVar15,0x20,xRam000000011d4bd150,uVar28,*(xunknown2 *)(iVar30 + 0x10ca),
                                  *(xunknown2 *)(iVar30 + 0x10c8));
              iVar30 = func_0x00011d418e50(param_1,0);
              if (iVar30 == 0) {
                return 1;
              }
              xVar25 = 0xc03;
            }
            else {
              if (iVar9 != 2) {
                return 1;
              }
              pcVar15 = (char *)func_0x00011d418e50(param_1,1);
              if (pcVar15 == (char *)0x0) {
                return 1;
              }
              if (*pcVar15 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar15,0x20,xRam000000011d4bd168);
              iVar30 = func_0x00011d418e50(param_1,0);
              if (iVar30 == 0) {
                return 1;
              }
              xVar25 = 0xc05;
            }
            func_0x00011db383d0(iVar30,0x20,xRam000000011d4bd160,xRam000000011d4bd158,xVar25);
            return 1;
          }
          func_0x00011d4161c0(param_1,iVar20,&uStack_448);
          iVar9 = func_0x00011dacd320(uVar17,&uStack_448);
          if (iVar9 != 0) {
            if ((*puRam000000011d4bd0d8 & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 == (code *)0x0) {
              return 2;
            }
            xVar25 = 0xc19;
            goto code_r0x00011d4bb508;
          }
          if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
            uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar29 + 0x24);
          }
          else {
            iVar20 = iRam000000011d4bd0d0 + iVar29;
            (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc1b,xRam000000011d4bd0e8,
                       (int8)*(int2 *)(iVar20 + 4),uVar4);
            uVar11 = *(uint4 *)(iVar20 + 0x24);
          }
        }
        if ((uVar11 >> 9 & 1) == 0) {
          iVar9 = func_0x00011dacd170(uVar17,iVar30 + (uint8)uVar17 * 3 + 0x7d8);
          if (iVar9 != 0) {
            if ((*puRam000000011d4bd0d8 & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 == (code *)0x0) {
              return 2;
            }
            xVar25 = 0xc22;
            goto code_r0x00011d4bb508;
          }
          if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
            uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar29 + 0x24);
          }
          else {
            iVar20 = iRam000000011d4bd0d0 + iVar29;
            (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc23,xRam000000011d4bd0e8,
                       (int8)*(int2 *)(iVar20 + 4),0x200);
            uVar11 = *(uint4 *)(iVar20 + 0x24);
          }
        }
      }
      iVar19 = iVar19 + 1;
      piVar34 = piVar34 + 1;
    } while (iVar19 != 3);
    if ((uVar11 >> 0x14 & 1) == 0) {
      if (*(int4 *)(iVar30 + 0x2cc) == 1) {
        if ((*puRam000000011d4bd0d8 & 0x10) != 0) goto code_r0x00011d4bb494;
      }
      else {
        uVar11 = (*(int4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x30) +
                  ((uint4)(uint2)xStack_1be - (uint4)auStack_1ce[1]) >> 1 & 0x7fff) + 1 & 0xfffe;
        uVar16 = (uint4)auStack_1ce[1];
        if (uVar10 < 3) {
          xStack_430 = 0;
          if (uVar10 == 1) {
            uStack_424 = (uint2)xStack_1be;
            iStack_41e = 0;
            xStack_42c = 0;
            iStack_422 = 0;
            iStack_420 = 0;
          }
          else {
            if (uVar10 != 2) goto code_r0x00011d4bb3c8;
            iVar36 = (uint2)xStack_1be - uVar11;
            iVar9 = iVar36 + 3;
            iVar36 = iVar36 + 6;
            if (-1 < iVar9) {
              iVar36 = iVar9;
            }
            iVar9 = (iVar36 >> 2 & 0x3fffU) * 4;
            uStack_424 = (uint2)iVar9;
            iVar9 = ((uint4)auStack_1ce[0] - (uint4)auStack_1ce[1]) + iVar9;
            xStack_42c._0_4_ = iVar9 * 0x10000;
            iStack_422 = xStack_1be._2_2_ - (int2)iVar9;
            xStack_42c = (uint8)(uint4)xStack_42c;
            iStack_420 = 0;
            iStack_41e = 0;
          }
        }
        else {
          xStack_430 = 1;
          if (uVar10 == 3) {
            iVar36 = (uint2)xStack_1be - uVar11;
            iVar9 = iVar36 + 3;
            iVar36 = iVar36 + 6;
            if (-1 < iVar9) {
              iVar36 = iVar9;
            }
            iVar9 = (iVar36 >> 2 & 0x3fffU) * 4;
            uStack_424 = (uint2)iVar9;
            uVar11 = (auStack_1ce[0] - uVar16) + iVar9;
            xStack_42c._0_4_ = uVar11 * 0x10000;
            iVar36 = (uint4)xStack_1be._2_2_ - (uVar11 & 0xffff);
            iVar9 = iVar36 + 3;
            iVar36 = iVar36 + 6;
            if (-1 < iVar9) {
              iVar36 = iVar9;
            }
            iStack_422 = (int2)(iVar36 >> 2) * 4;
            iStack_420 = (auStack_1ce[1] - auStack_1ce[2]) + iStack_422;
            xStack_42c._0_6_ = CONCAT24(iStack_420,(uint4)xStack_42c);
            iStack_420 = xStack_1be._4_2_ - iStack_420;
            xStack_42c = (uint8)(unkuint6)xStack_42c;
            iStack_41e = 0;
          }
          else {
code_r0x00011d4bb3c8:
            if (uVar10 == 4) {
              iVar36 = (uint2)xStack_1be - uVar11;
              iVar9 = iVar36 + 3;
              iVar36 = iVar36 + 6;
              if (-1 < iVar9) {
                iVar36 = iVar9;
              }
              iVar9 = (iVar36 >> 2 & 0x3fffU) * 4;
              uStack_424 = (uint2)iVar9;
              uVar11 = (auStack_1ce[0] - uVar16) + iVar9;
              xStack_42c._0_4_ = uVar11 * 0x10000;
              iVar36 = (uint4)xStack_1be._2_2_ - (uVar11 & 0xffff);
              iVar9 = iVar36 + 3;
              iVar36 = iVar36 + 6;
              if (-1 < iVar9) {
                iVar36 = iVar9;
              }
              iVar9 = (iVar36 >> 2 & 0x3fffU) * 4;
              iStack_422 = (int2)iVar9;
              uVar11 = (uVar16 - auStack_1ce[2]) + iVar9;
              xStack_42c._0_6_ = CONCAT24((int2)uVar11,(uint4)xStack_42c);
              iVar36 = (uint4)xStack_1be._4_2_ - (uVar11 & 0xffff);
              iVar9 = iVar36 + 3;
              iVar36 = iVar36 + 6;
              if (-1 < iVar9) {
                iVar36 = iVar9;
              }
              iStack_420 = (int2)(iVar36 >> 2) * 4;
              iStack_41e = (auStack_1ce[2] - auStack_1ce[3]) + iStack_420;
              xStack_42c = CONCAT26(iStack_41e,(unkuint6)xStack_42c);
              iStack_41e = xStack_1be._6_2_ - iStack_41e;
            }
          }
        }
        uStack_41c = *(uint2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x3c) >> 1;
        if ((*puRam000000011d4bd0d8 & 0x10) != 0) {
code_r0x00011d4bb494:
          if (((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0) &&
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
            (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc67,xRam000000011d4bd0e8,
                       (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4),0x100000);
          }
        }
        uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
        if ((uVar11 >> 0x14 & 1) != 0) goto joined_r0x00011d4bb650;
      }
      iVar9 = func_0x00011dacd440(&xStack_430);
      if (iVar9 != 0) {
        if ((*puRam000000011d4bd0d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 == (code *)0x0) {
          return 2;
        }
        xVar25 = 0xc71;
        goto code_r0x00011d4bb508;
      }
      if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
        uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
      }
      else {
        iVar19 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
        (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc73,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar19 + 4),
                   0x100000);
        uVar11 = *(uint4 *)(iVar19 + 0x24);
      }
    }
joined_r0x00011d4bb650:
    if ((uVar11 >> 2 & 1) == 0) {
      iVar9 = func_0x00011dac8750(iVar30 + 1000);
      if (iVar9 != 0) {
        if ((*puRam000000011d4bd0d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 == (code *)0x0) {
          return 2;
        }
        xVar25 = 0xc7b;
        goto code_r0x00011d4bb508;
      }
      if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
        uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
      }
      else {
        iVar19 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
        (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc7d,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar19 + 4),4)
        ;
        uVar11 = *(uint4 *)(iVar19 + 0x24);
      }
    }
    if ((uVar11 >> 6 & 1) == 0) {
      if (*(int4 *)(iVar30 + 1000) == 1) {
        uVar33 = 0;
        piVar23 = (int2 *)((int8)iVar38 * 0x2d0 + 0x5e + iRam000000011d4bd0d0);
        while( true ) {
          uVar11 = func_0x00011d4b8710(param_1);
          iVar19 = iRam000000011d4bd0d0;
          uVar10 = (uint4)uVar33;
          if ((uVar11 & 0xff) <= uVar10) break;
          uVar39 = (uint8)(uVar10 * 4);
          piVar26 = piVar23;
          do {
            uVar11 = (int4)uVar39 + 2;
            do {
              iVar20 = iVar19 + (int8)*piVar26 * 0x2d0;
              iVar29 = *(int8 *)(iVar20 + 0x28) + uVar33 * 0x10;
              iStack_39c = *(int4 *)(iVar20 + 0x30) + (uint4)*(uint2 *)(iVar29 + 0xf4);
              uStack_398 = *(uint4 *)(iVar20 + 0x34);
              uStack_390 = *(uint2 *)(iVar29 + 0xf2) + 1 >> 1;
              uStack_394 = (uint4)*(uint2 *)(iVar29 + 0xf0);
              iVar29 = iVar30 + (-(uVar39 >> 0x1f) & 0xffffffe000000000 | uVar39 << 5);
              xStack_3b8 = *(xunknown4 *)(iVar29 + 0x648);
              xStack_3b4 = *(xunknown4 *)(iVar29 + 0x64c);
              xStack_3b0 = *(xunknown4 *)(iVar29 + 0x650);
              xStack_3ac = *(xunknown2 *)(iVar29 + 0x654);
              xStack_3aa = *(xunknown1 *)(iVar29 + 0x656);
              xStack_3a8 = *(xunknown2 *)(iVar29 + 0x658);
              xStack_378 = *(xunknown4 *)(iVar29 + 0x664);
              xStack_3a4 = *(xunknown8 *)(iVar29 + 0x65c);
              iVar9 = func_0x00011dacc3e0(uVar39,&xStack_3b8);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xca5;
                goto code_r0x00011d4bb508;
              }
              uVar16 = (int4)uVar39 + 1;
              uVar39 = (uint8)uVar16;
            } while (uVar11 != uVar16);
            piVar26 = piVar26 + 1;
          } while (uVar10 * 4 + 4 != uVar11);
          uVar33 = (uint8)(uVar10 + 1 & 0xff);
        }
      }
      else {
        iVar19 = 0;
        piStack_488 = (int2 *)((int8)iVar38 * 0x2d0 + 0x5e + iRam000000011d4bd0d0);
        uVar11 = 0;
        do {
          iVar29 = iRam000000011d4bd0d0;
          if (*piStack_488 != -1) {
            iVar14 = (int8)*piStack_488 * 0x2d0;
            iVar20 = iRam000000011d4bd0d0 + iVar14;
            if ((*(int4 *)(iRam000000011d4bd0d0 + iVar14) == 1) && (*(char *)(iVar20 + 0xc) != '\x01')) {
              iVar35 = *(int8 *)(iVar20 + 0x28);
              if (*(char *)(iVar35 + 0x24) != '\0') {
                uVar33 = 0;
                iVar36 = uVar11 + 1;
                do {
                  iVar37 = (int4)uVar33;
                  if (iVar37 == 0) {
                    iStack_39c = *(int4 *)(iRam000000011d4bd0d0 + iVar14 + 0x30);
                  }
                  else {
                    iStack_39c = *(int4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x13c);
                  }
                  uStack_398 = *(uint4 *)(iVar20 + 0x34) >> 1;
                  iVar21 = iVar35 + uVar33 * 0x10;
                  uStack_390 = *(uint2 *)(iVar21 + 0xf2) + 1 >> 1;
                  uStack_394 = (uint4)*(uint2 *)(iVar21 + 0xf0);
                  uVar10 = iVar37 + (int4)iVar19;
                  uVar16 = uVar10 * 2;
                  uVar11 = uVar16 + 1;
                  if (7 < (int4)uVar11) {
                    if ((*puRam000000011d4bd0d8 & 1) == 0) {
                      return 4;
                    }
                    if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                      return 4;
                    }
                    pcVar13 = (code *)func_0x00011ca368dc();
                    if (pcVar13 == (code *)0x0) {
                      return 4;
                    }
                    xVar25 = 0xcc9;
                    iVar29 = iVar29 + iVar31 * 0x2d0;
                    iVar30 = (int8)*(int2 *)(iVar29 + 4);
                    xVar27 = *(xunknown4 *)(iVar29 + 0x7c);
                    goto code_r0x00011d4bc8e8;
                  }
                  iVar21 = iVar30 + (-(uint8)((uVar10 & 0x7fffffff) >> 0x1e) & 0xffffffe000000000 | (uint8)uVar16 << 5
                                    );
                  xStack_3b8 = *(xunknown4 *)(iVar21 + 0x648);
                  xStack_3b4 = *(xunknown4 *)(iVar21 + 0x64c);
                  xStack_3b0 = *(xunknown4 *)(iVar21 + 0x650);
                  xStack_3ac = *(xunknown2 *)(iVar21 + 0x654);
                  xStack_3aa = *(xunknown1 *)(iVar21 + 0x656);
                  xStack_3a8 = *(xunknown2 *)(iVar21 + 0x658);
                  xStack_3a4 = *(xunknown8 *)(iVar21 + 0x65c);
                  xStack_378 = *(xunknown4 *)(iVar21 + 0x664);
                  iVar9 = func_0x00011dacc3e0((uint8)uVar16,&xStack_3b8);
                  if (iVar9 != 0) {
                    if ((*puRam000000011d4bd0d8 & 1) == 0) {
                      return 2;
                    }
                    if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                      return 2;
                    }
                    pcVar13 = (code *)func_0x00011ca368dc();
                    if (pcVar13 == (code *)0x0) {
                      return 2;
                    }
                    xVar25 = 0xcd9;
                    goto code_r0x00011d4bb508;
                  }
                  xStack_3b8 = *(xunknown4 *)(iVar21 + 0x668);
                  xStack_3b4 = *(xunknown4 *)(iVar21 + 0x66c);
                  xStack_3b0 = *(xunknown4 *)(iVar21 + 0x670);
                  xStack_3ac = *(xunknown2 *)(iVar21 + 0x674);
                  xStack_3aa = *(xunknown1 *)(iVar21 + 0x676);
                  iVar21 = iVar30 + (-(uint8)(uVar11 >> 0x1f) & 0xffffffe000000000 | (uint8)uVar11 << 5);
                  xStack_3a8 = *(xunknown2 *)(iVar21 + 0x658);
                  xStack_378 = *(xunknown4 *)(iVar21 + 0x664);
                  xStack_3a4 = *(xunknown8 *)(iVar21 + 0x65c);
                  iVar9 = func_0x00011dacc3e0((uint8)uVar11,&xStack_3b8);
                  if (iVar9 != 0) {
                    if ((*puRam000000011d4bd0d8 & 1) == 0) {
                      return 2;
                    }
                    if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                      return 2;
                    }
                    pcVar13 = (code *)func_0x00011ca368dc();
                    if (pcVar13 == (code *)0x0) {
                      return 2;
                    }
                    xVar25 = 0xce7;
                    goto code_r0x00011d4bb508;
                  }
                  uVar11 = iVar37 + iVar36 & 0xff;
                  uVar10 = iVar37 + 1U & 0xff;
                  uVar33 = (uint8)uVar10;
                } while (uVar10 < *(uint1 *)(iVar35 + 0x24));
              }
              if (4 < uVar11) {
                if ((((*puRam000000011d4bd0d8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) != 0)) &&
                   (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                  iVar31 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
                  iVar30 = (int8)*(int2 *)(iVar31 + 4);
                  xVar25 = 0xcec;
                  xVar27 = *(xunknown4 *)(iVar31 + 0x7c);
code_r0x00011d4bc8e8:
                  (*pcVar13)(xRam000000011d4bd170,xVar25,xRam000000011d4bd100,xRam000000011d4bd0f0,xVar25,
                             xRam000000011d4bd0e8,iVar30,xVar27);
                }
                return 4;
              }
            }
          }
          iVar19 = iVar19 + 1;
          piStack_488 = piStack_488 + 1;
        } while (iVar19 != 4);
      }
      if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xcf5,xRam000000011d4bd0e8,
                   (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4),0x40);
      }
    }
    iVar19 = iRam000000011d4bd0d0;
    if (*(int4 *)(iRam000000011d4bd178 + (uint8)*(uint2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x50) * 0x2e0 +
                 0x2b8) == 0) {
      func_0x00011ca3625c(axStack_3f8,0,0x40);
      func_0x00011ca3625c(axStack_418,0,0x20);
      piVar26 = (int2 *)((int8)iVar38 * 0x2d0 + 0x5e + iVar19);
      iVar19 = 0;
      piVar23 = piVar26;
      do {
        if (((*piVar23 != -1) &&
            (iVar20 = (int8)*piVar23 * 0x2d0, iVar29 = iRam000000011d4bd0d0 + iVar20,
            *(int4 *)(iRam000000011d4bd0d0 + iVar20) == 1)) &&
           ((*(char *)(iVar29 + 0xc) != '\x01' && (cVar1 = *(char *)(*(int8 *)(iVar29 + 0x28) + 0x24), cVar1 != '\0'))
           )) {
          iVar9 = (int4)iVar19 * 2;
          do {
            axStack_418[iVar9] = 1;
            axStack_418[iVar9 + 1] = 1;
            iVar9 = iVar9 + 2;
          } while (((int4)iVar19 + 1 + (uint4)(uint1)(cVar1 - 1)) * 2 != iVar9);
        }
        iVar19 = iVar19 + 1;
        piVar23 = piVar23 + 1;
      } while (iVar19 != 4);
      iVar9 = func_0x00011dac8480(axStack_418);
      if (iVar9 == 0xe000005) {
        if ((((*puRam000000011d4bd0d8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d4bd180,xRam000000011d4bd0f0,0xd10,xRam000000011d4bd0e8);
        }
      }
      else if (iVar9 != 0) {
        if ((*puRam000000011d4bd0d8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar13 = (code *)func_0x00011ca368dc();
        if (pcVar13 == (code *)0x0) {
          return 2;
        }
        xVar25 = 0xd13;
        goto code_r0x00011d4bb508;
      }
      iVar19 = 0;
      do {
        iVar3 = *piVar26;
        if ((((iVar3 != -1) &&
             (iVar20 = (int8)(int4)iVar3 * 0x2d0, iVar29 = iRam000000011d4bd0d0 + iVar20,
             *(int4 *)(iRam000000011d4bd0d0 + iVar20) == 1)) && (*(char *)(iVar29 + 0xc) != '\x01')) &&
           (iVar29 = *(int8 *)(iVar29 + 0x28), *(char *)(iVar29 + 0x24) != '\0')) {
          uVar11 = 0;
          do {
            iVar9 = (uVar11 + (int4)iVar19) * 2;
            piVar23 = (int2 *)((int8)(int4)iVar3 * 0x2d0 + 0x5a + iRam000000011d4bd0d0);
            do {
              if ((*piVar23 != -1) && (iVar20 = (int8)*piVar23 * 0x2d0, *(int4 *)(iRam000000011d4bd0d0 + iVar20) == 3)
                 ) {
                iVar36 = *(int4 *)(iRam000000011d4bd0d0 + iVar20 + 8);
                if (iVar36 == 0) {
                  axStack_3f8[iVar9] = 1;
                  axStack_3f8[iVar9 + 1] = 1;
                }
                else {
                  if (iVar36 != 1) {
                    return 2;
                  }
                  axStack_3f8[(int8)iVar9 + 8] = 1;
                  axStack_3f8[(int8)(iVar9 + 1) + 8] = 1;
                }
              }
              piVar23 = piVar23 + 1;
            } while ((int2 *)(iRam000000011d4bd0d0 + 0x66 + (int8)(int4)iVar3 * 0x2d0) != piVar23);
            uVar11 = uVar11 + 1 & 0xff;
          } while (uVar11 < *(uint1 *)(iVar29 + 0x24));
        }
        iVar19 = iVar19 + 1;
        piVar26 = piVar26 + 1;
      } while (iVar19 != 4);
      iVar9 = func_0x00011dac8560(axStack_3f8);
      puVar5 = puRam000000011d4bd0d8;
      if (iVar9 == 0xe000005) {
        uVar11 = *puRam000000011d4bd0d8;
        if ((uVar11 >> 3 & 1) != 0) {
          if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0) goto code_r0x00011d4bb768;
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 != (code *)0x0) {
            (*pcVar13)(xRam000000011d4bd188,xRam000000011d4bd0f0,0xd3b,xRam000000011d4bd0e8);
          }
          uVar11 = *puVar5;
        }
      }
      else {
        uVar11 = *puRam000000011d4bd0d8;
        if (iVar9 != 0) {
          if ((((uVar11 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0)) ||
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
            return 2;
          }
          xVar25 = 0xd3e;
          goto code_r0x00011d4bb508;
        }
      }
      if ((((uVar11 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        (*pcVar13)(xRam000000011d4bd190,xRam000000011d4bd0f0,0xd41,xRam000000011d4bd0e8,
                   (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4));
      }
    }
code_r0x00011d4bb768:
    if (*(int4 *)(iVar30 + 1000) == 1) {
      piVar23 = (int2 *)((int8)iVar38 * 0x2d0 + 0x5e + iRam000000011d4bd0d0);
      iVar19 = iRam000000011d4bd0d0 + 0x62;
      uVar11 = 0;
      while( true ) {
        uVar10 = func_0x00011d4b8710(param_1);
        iVar29 = iRam000000011d4bd0d0;
        if ((uVar10 & 0xff) <= uVar11) break;
        iVar36 = uVar11 << 2;
        iVar20 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
        piVar26 = piVar23;
        do {
          iVar37 = iVar36 + 2;
          do {
            iVar14 = *(int8 *)(iVar29 + (int8)*piVar26 * 0x2d0 + 0x28);
            if ((*(uint4 *)(iVar20 + 0x24) >> 7 & 1) == 0) {
              iVar9 = func_0x00011dacc650(iVar36,iVar30 + (int8)iVar36 * 3 + 0x748);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xd5e;
                goto code_r0x00011d4bb508;
              }
              if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xd5f,xRam000000011d4bd0e8,
                           (int8)*(int2 *)(iVar20 + 4),0x80);
              }
            }
            iVar35 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
            if (*(int4 *)(iRam000000011d4bd178 + (uint8)*(uint2 *)(iVar35 + 0x50) * 0x2e0 + 0x2b8) == 0) {
              iStack_450 = (uint4)*(uint2 *)(iVar14 + 4) * 2;
              iVar9 = func_0x00011dacc950(iVar36,&iStack_450);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xd6c;
                goto code_r0x00011d4bb508;
              }
              if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4bd190,xRam000000011d4bd0f0,0xd72,xRam000000011d4bd0e8,
                           (int8)*(int2 *)(iVar35 + 4));
              }
            }
            iVar36 = iVar36 + 1;
          } while (iVar37 != iVar36);
          piVar26 = piVar26 + 1;
        } while ((int2 *)(iVar19 + (int8)iVar38 * 0x2d0) != piVar26);
        uVar11 = uVar11 + 1 & 0xff;
      }
    }
    else {
      iVar19 = 0;
      piStack_488 = (int2 *)((int8)iVar38 * 0x2d0 + 0x5e + iRam000000011d4bd0d0);
      do {
        if ((((*piStack_488 != -1) &&
             (iVar20 = (int8)*piStack_488 * 0x2d0, iVar29 = iRam000000011d4bd0d0 + iVar20,
             *(int4 *)(iRam000000011d4bd0d0 + iVar20) == 1)) && (*(char *)(iVar29 + 0xc) != '\x01')) &&
           (iVar29 = *(int8 *)(iVar29 + 0x28), *(char *)(iVar29 + 0x24) != '\0')) {
          iVar36 = (int4)iVar19 * 2;
          iVar38 = iVar36 + 1;
          uVar11 = 0;
          iVar20 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
          while( true ) {
            if ((*(uint4 *)(iVar20 + 0x24) >> 7 & 1) == 0) {
              iVar9 = func_0x00011dacc650(iVar36,iVar30 + (int8)iVar36 * 3 + 0x748);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xd8d;
                goto code_r0x00011d4bb508;
              }
              iVar9 = func_0x00011dacc650(iVar38,iVar30 + (int8)iVar38 * 3 + 0x748);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xd91;
                goto code_r0x00011d4bb508;
              }
              if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xd93,xRam000000011d4bd0e8,
                           (int8)*(int2 *)(iVar20 + 4),0x80);
              }
            }
            iVar14 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
            if (*(int4 *)(iRam000000011d4bd178 + (uint8)*(uint2 *)(iVar14 + 0x50) * 0x2e0 + 0x2b8) == 0) {
              iStack_450 = (uint4)*(uint2 *)(iVar29 + 4) * 2;
              iVar9 = func_0x00011dacc950(iVar36,&iStack_450);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xda0;
                goto code_r0x00011d4bb508;
              }
              iVar9 = func_0x00011dacc950(iVar38,&iStack_450);
              if (iVar9 != 0) {
                if ((*puRam000000011d4bd0d8 & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar13 = (code *)func_0x00011ca368dc();
                if (pcVar13 == (code *)0x0) {
                  return 2;
                }
                xVar25 = 0xda4;
                goto code_r0x00011d4bb508;
              }
              if ((((*puRam000000011d4bd0d8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4bd190,xRam000000011d4bd0f0,0xdad,xRam000000011d4bd0e8,
                           (int8)*(int2 *)(iVar14 + 4));
              }
            }
            uVar11 = uVar11 + 1 & 0xff;
            if (*(uint1 *)(iVar29 + 0x24) <= uVar11) break;
            iVar36 = (uVar11 + (int4)iVar19) * 2;
            iVar38 = iVar36 + 1;
            if (7 < iVar38) {
              if ((*puRam000000011d4bd0d8 & 1) == 0) {
                return 4;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 4;
              }
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 == (code *)0x0) {
                return 4;
              }
              iVar31 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
              iVar30 = (int8)*(int2 *)(iVar31 + 4);
              xVar25 = 0xd85;
              xVar27 = *(xunknown4 *)(iVar31 + 0x7c);
              goto code_r0x00011d4bc8e8;
            }
          }
        }
        iVar19 = iVar19 + 1;
        piStack_488 = piStack_488 + 1;
      } while (iVar19 != 4);
    }
    if ((((*puRam000000011d4bd0d8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d4bd198,xRam000000011d4bd0f0,0xdb7,xRam000000011d4bd0e8,
                 (int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4));
    }
    xVar25 = 0;
  }
  else {
    iVar19 = iVar30 + 0x3f8;
    pxVar32 = axStack_1e0;
    do {
      func_0x00011ca370a4(pxVar32,iVar19,0x78);
      pxVar32 = pxVar32 + 0x78;
      iVar19 = iVar19 + 0x78;
    } while (&xStack0000000000000000 != pxVar32);
    iVar19 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
    iVar3 = *(int2 *)(iVar19 + 0x5a);
    iVar22 = *(int2 *)(iVar19 + 0x5c);
    iVar9 = (int4)iVar22;
    Var6 = xStack_44c._1_3_;
    uVar7 = xStack_44c._2_2_;
    if ((iVar3 == -1) || (iVar19 = (int8)(int4)iVar3, *(int4 *)(iRam000000011d4bd0d0 + iVar19 * 0x2d0) != 3)) {
      xStack_44c = (uint4)Var6 << 8;
      if ((iVar22 != -1) && (*(int4 *)(iRam000000011d4bd0d0 + (int8)(int4)iVar22 * 0x2d0) == 3))
      goto code_r0x00011d4bae98;
      xStack_44c = (uint4)uVar7 << 0x10;
      uVar10 = 1;
      xStack_1be = 0x2000200020002;
    }
    else {
      xStack_44c = CONCAT31(Var6,1);
      if ((iVar9 == -1) || (*(int4 *)(iRam000000011d4bd0d0 + (int8)iVar9 * 0x2d0) != 3)) {
        xStack_44c = CONCAT22(uVar7,1);
        uVar10 = (uint4)*(uint1 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x138);
code_r0x00011d4baec0:
        if (((*(int4 *)(iRam000000011d4bd0d0 + iVar19 * 0x2d0) != 3 || iVar9 == -1) ||
            (*(int4 *)(iRam000000011d4bd0d0 + (int8)iVar22 * 0x2d0) != 3)) || (*(int4 *)(iVar30 + 1000) != 1))
        goto code_r0x00011d4baedc;
        uVar10 = 4;
code_r0x00011d4baee4:
        iVar3 = *(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x30);
        uVar11 = 0;
        piVar23 = (int2 *)((int8)iVar38 * 0x2d0 + 0xac + iRam000000011d4bd0d0);
        puVar24 = auStack_1ce;
        do {
          *puVar24 = iVar3 + *piVar23;
          uVar11 = uVar11 + 1 & 0xff;
          piVar23 = piVar23 + 8;
          puVar24 = puVar24 + 1;
        } while (uVar11 < uVar10);
        if (uVar10 < 2) goto code_r0x00011d4bb988;
        iVar19 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
        xStack_1be._0_4_ = CONCAT22(*(xunknown2 *)(iVar19 + 0xb8),*(xunknown2 *)(iVar19 + 0xa8));
        if (uVar10 == 2) goto code_r0x00011d4bb9ac;
        xStack_1be._0_6_ = CONCAT24(*(xunknown2 *)(iVar19 + 200),(xunknown4)xStack_1be);
        if (uVar10 != 3) {
          xStack_1be = CONCAT26(*(xunknown2 *)(iVar19 + 0xd8),(unkbyte6)xStack_1be);
          goto code_r0x00011d4ba9ac;
        }
      }
      else {
code_r0x00011d4bae98:
        xStack_44c._0_2_ = CONCAT11(1,(xunknown1)xStack_44c);
        uVar10 = (uint4)*(uint1 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x138);
        if (iVar3 != -1) {
          iVar19 = (int8)(int4)iVar3;
          goto code_r0x00011d4baec0;
        }
code_r0x00011d4baedc:
        if (uVar10 != 0) goto code_r0x00011d4baee4;
code_r0x00011d4bb988:
        auStack_1ce[1] = uStack_1c6;
        xStack_1be._0_4_ = CONCAT22(4,(int2)*(xunknown4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x38));
code_r0x00011d4bb9ac:
        xStack_1be._0_6_ = CONCAT24(2,(xunknown4)xStack_1be);
      }
      xStack_1be = CONCAT26(2,(unkbyte6)xStack_1be);
    }
code_r0x00011d4ba9ac:
    piVar23 = (int2 *)&xStack_1be;
    iVar19 = 0;
    uVar11 = 0;
    iVar29 = iVar31 * 0x2d0;
    piVar26 = (int2 *)((int8)iVar38 * 0x2d0 + 0x5e + iRam000000011d4bd0d0);
    do {
      iVar3 = *piVar26;
      if (((iVar3 != -1) && (iVar20 = (int8)iVar3 * 0x2d0, *(int4 *)(iRam000000011d4bd0d0 + iVar20) == 1)) &&
         ((*(char *)(iRam000000011d4bd0d0 + iVar20 + 0xc) != '\x01' &&
          ((*(char *)((int8)axStack_418 + iVar19 + -0x34) == '\0' || (*(int4 *)(iVar30 + 0x2cc) != 1)))))) {
        iVar20 = *(int8 *)(iRam000000011d4bd0d0 + (int8)iVar3 * 0x2d0 + 0x28);
        uVar10 = (uint4)*(uint1 *)(iVar20 + 0x24);
        if (*(uint1 *)(iVar20 + 0x24) != 0) {
          iVar3 = *(int2 *)(iRam000000011d4bd0d0 + iVar29 + 0x30);
          uVar33 = 0;
          do {
            piVar23[-8] = iVar3 + *(int2 *)(iVar20 + 0xf4);
            iVar22 = *(int2 *)(iVar20 + 0xf0);
            *piVar23 = iVar22;
            uVar16 = (uint4)*(uint1 *)(iVar20 + 0x24);
            if (0 < (int4)(*(uint1 *)(iVar20 + 0x24) - 1)) {
              aiStack_1de[(int8)(int4)iVar19 + 0x10] =
                   iVar22 + (int2)*(xunknown4 *)(iRam000000011d4bd0d0 + iVar29 + 0x144);
              uVar16 = (uint4)*(uint1 *)(iVar20 + 0x24);
            }
            while( true ) {
              uVar11 = uVar11 + 1;
              uVar17 = (int4)uVar33 + 1U & 0xff;
              uVar33 = (uint8)uVar17;
              if (uVar16 <= uVar17) goto code_r0x00011d4baa04;
              if (uVar17 == 0) break;
              iVar14 = iVar20 + uVar33 * 0x10;
              iVar35 = iRam000000011d4bd0d0 + iVar29;
              iVar2 = *(int2 *)(iVar35 + 0x140);
              iVar21 = (int8)(int4)((int4)iVar19 + uVar17);
              aiStack_1de[iVar21 + 8] = (iVar3 - iVar2) + *(int2 *)(iVar14 + 0xf4);
              iVar22 = *(int2 *)(iVar14 + 0xf0);
              aiStack_1de[iVar21 + 0x10] = iVar22;
              if ((int4)uVar17 < (int4)(*(uint1 *)(iVar20 + 0x24) - 1)) {
                iVar2 = *(int2 *)(iVar35 + 0x140);
                iVar22 = iVar22 + (int2)*(xunknown4 *)(iVar35 + 0x144);
              }
              aiStack_1de[iVar21 + 0x10] = iVar22 + iVar2;
              uVar16 = (uint4)*(uint1 *)(iVar20 + 0x24);
            }
          } while( true );
        }
      }
code_r0x00011d4baa04:
      iVar19 = iVar19 + 1;
      piVar26 = piVar26 + 1;
      piVar23 = piVar23 + 1;
    } while (iVar19 != 4);
    if (4 < uVar11) {
      if ((*puRam000000011d4bd0d8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 == (code *)0x0) {
        return 2;
      }
      (*pcVar13)(xRam000000011d4bd140,0xb78,xRam000000011d4bd100,xRam000000011d4bd0f0,0xb78,xRam000000011d4bd0e8,
                 uVar11,(int8)*(int2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 4));
      return 2;
    }
    if (*(int4 *)(iVar30 + 0x400) == 0) {
      iStack_1d8 = uVar10 - 1;
    }
    if (iStack_1d8 == 0) {
      iStack_1d8 = 1;
    }
    xStack_1d4 = *(xunknown2 *)(iVar30 + 0x404);
    xStack_1d2 = *(xunknown2 *)(iVar30 + 0x406);
    xStack_1d0 = *(xunknown2 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x3c);
    if ((iStack_15a != 0) && (iStack_146 == 0)) {
      uStack_156 = auStack_1ce[0];
      iStack_146 = (uint2)xStack_1be;
      xStack_158 = xStack_1d0;
    }
    piVar34 = (int4 *)(iVar30 + 0x3d4);
    uVar33 = 0;
    while (iVar9 = func_0x00011daca4d0(0,axStack_1e0), iVar9 == 0) {
      while( true ) {
        uVar33 = uVar33 + 1;
        piVar34 = piVar34 + 1;
        if (uVar33 == 0) break;
        if ((*piVar34 == 1) &&
           (iVar9 = func_0x00011daca4d0(uVar33 & 0xffffffff,axStack_1e0 + uVar33 * 0x78), iVar9 != 0))
        goto code_r0x00011d4bb034;
        if (((uint4)uVar33 & 0xff) == 3) {
          if ((((*puRam000000011d4bd0d8 >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
            uVar11 = *(uint4 *)(iRam000000011d4bd0d0 + iVar31 * 0x2d0 + 0x24);
          }
          else {
            iVar19 = iRam000000011d4bd0d0 + iVar31 * 0x2d0;
            (*pcVar13)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xb9d,xRam000000011d4bd0e8,
                       (int8)*(int2 *)(iVar19 + 4),8);
            uVar11 = *(uint4 *)(iVar19 + 0x24);
          }
          goto code_r0x00011d4bb0ac;
        }
      }
    }
code_r0x00011d4bb034:
    if ((*puRam000000011d4bd0d8 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 == (code *)0x0) {
      return 2;
    }
    xVar25 = 0xb99;
code_r0x00011d4bb508:
    (*pcVar13)(xRam000000011d4bd108,xVar25,xRam000000011d4bd100,xRam000000011d4bd0f0,xVar25,xRam000000011d4bd0e8,iVar9
              );
    xVar25 = 2;
  }
  return xVar25;
}
