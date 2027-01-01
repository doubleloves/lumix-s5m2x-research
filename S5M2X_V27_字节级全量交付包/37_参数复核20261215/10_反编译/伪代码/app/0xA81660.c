
void F_A81660(void)

{
  uint4 uVar1;
  int2 iVar2;
  uint4 uVar3;
  xunknown4 xVar4;
  code *pcVar5;
  uint4 uVar6;
  int8 iVar7;
  xunknown8 xVar8;
  xunknown8 xVar9;
  uint2 *puVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4b8218 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d4b8238,xRam000000011d4b8230,0x17d6,xRam000000011d4b8228);
  }
  xVar4 = *pxRam000000011d4b8240;
  do {
    func_0x00011ca364bc(xVar4,0x1ffffff,1,&uStack_4,0xffffffff);
    puVar10 = (uint2 *)(iRam000000011d4b8248 + 4);
    uVar11 = 0;
    uVar12 = 0;
    xVar4 = *pxRam000000011d4b8240;
    uStack_4 = uStack_4 & 0x1ffffff;
    do {
      uVar13 = 0x1f << (uint8)(uVar11 & 0x1f);
      uVar1 = uVar13 & uStack_4;
      if (uVar1 != 0) {
        func_0x00011ca375a4(xVar4,~uVar13);
        iVar2 = *(int2 *)(iRam000000011d4b8250 + ((uint8)*puVar10 * 0x170 + (int8)(int4)uVar12) * 2 + 0x21c);
        if (iVar2 == -1) {
          if ((((*puRam000000011d4b8218 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 2 & 1) == 0)) ||
             (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
            func_0x00011ca36de4();
            return;
          }
          (*pcVar5)(xRam000000011d4b8260,0x1808,xRam000000011d4b8258,xRam000000011d4b8230,0x1808,xRam000000011d4b8228,
                    uVar12);
          func_0x00011ca36de4();
          return;
        }
        uVar13 = uVar12 & 0xff;
        if (uVar12 == 0) {
          if ((uVar1 & 1) == 0) {
            uVar13 = 0;
code_r0x00011d4b7a18:
            if (((((uVar1 & 2) != 0) && (uVar13 = uVar13 | 2, (*puRam000000011d4b8218 >> 3 & 1) != 0)) &&
                ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) != 0)) &&
               (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
              (*pcVar5)(xRam000000011d4b8278,xRam000000011d4b8268,0x1a1a,xRam000000011d4b8228,0);
            }
          }
          else {
            if (((*puRam000000011d4b8218 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) != 0)) {
              pcVar5 = (code *)func_0x00011ca368dc();
              if (pcVar5 == (code *)0x0) {
                uVar13 = 1;
              }
              else {
                uVar13 = 1;
                (*pcVar5)(xRam000000011d4b8270,xRam000000011d4b8268,0x1a14,xRam000000011d4b8228,0);
              }
              goto code_r0x00011d4b7a18;
            }
            uVar13 = 3;
            if ((uVar1 & 2) == 0) {
              uVar13 = 1;
            }
          }
          if ((uVar1 >> 2 & 1) != 0) {
            if ((((*puRam000000011d4b8218 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 2 & 1) == 0)) ||
               (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
              uVar13 = uVar13 | 4;
            }
            else {
              (*pcVar5)(xRam000000011d4b8280,0x1a20,xRam000000011d4b8258,xRam000000011d4b8268,0x1a20,
                        xRam000000011d4b8228,0);
              uVar13 = uVar13 | 4;
            }
          }
          if ((uVar1 >> 3 & 1) != 0) {
            if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
               (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
              uVar13 = uVar13 | 8;
            }
            else {
              (*pcVar5)(xRam000000011d4b8288,xRam000000011d4b8268,0x1a26,xRam000000011d4b8228,0);
              uVar13 = uVar13 | 8;
            }
          }
          if ((uVar1 >> 4 & 1) != 0) {
            if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
               (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) goto code_r0x00011d4b77e0;
            xVar9 = 0;
            xVar8 = 0x1a2c;
            goto code_r0x00011d4b790c;
          }
        }
        else {
          if (uVar13 == 1) {
            uVar13 = uVar1 & 0x20;
            if ((uVar1 >> 5 & 1) != 0) {
              if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = 1;
              }
              else {
                (*pcVar5)(xRam000000011d4b8270,xRam000000011d4b8268,0x1a37,xRam000000011d4b8228,1);
                uVar13 = 1;
              }
            }
            if ((uVar1 >> 6 & 1) != 0) {
              if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = uVar13 | 2;
              }
              else {
                (*pcVar5)(xRam000000011d4b8278,xRam000000011d4b8268,0x1a3d,xRam000000011d4b8228,1);
                uVar13 = uVar13 | 2;
              }
            }
            if ((uVar1 >> 7 & 1) != 0) {
              if ((((*puRam000000011d4b8218 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 2 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = uVar13 | 4;
              }
              else {
                (*pcVar5)(xRam000000011d4b8280,0x1a43,xRam000000011d4b8258,xRam000000011d4b8268,0x1a43,
                          xRam000000011d4b8228,1);
                uVar13 = uVar13 | 4;
              }
            }
            if ((uVar1 >> 8 & 1) != 0) {
              if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = uVar13 | 8;
              }
              else {
                (*pcVar5)(xRam000000011d4b8288,xRam000000011d4b8268,0x1a49,xRam000000011d4b8228,1);
                uVar13 = uVar13 | 8;
              }
            }
            if ((uVar1 >> 9 & 1) == 0) goto code_r0x00011d4b77e4;
            if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
               (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) goto code_r0x00011d4b77e0;
            xVar9 = 1;
            xVar8 = 0x1a4f;
code_r0x00011d4b790c:
            (*pcVar5)(xRam000000011d4b8288,xRam000000011d4b8268,xVar8,xRam000000011d4b8228,xVar9);
          }
          else {
            if (uVar13 != 2) {
              if (uVar13 == 3) {
                uVar13 = uVar1 & 0x8000;
                if ((uVar1 >> 0xf & 1) != 0) {
                  if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0))
                     || (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                    uVar13 = 1;
                  }
                  else {
                    (*pcVar5)(xRam000000011d4b8270,xRam000000011d4b8268,0x1a7d,xRam000000011d4b8228,3);
                    uVar13 = 1;
                  }
                }
                if ((uVar1 >> 0x10 & 1) != 0) {
                  if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0))
                     || (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                    uVar13 = uVar13 | 2;
                  }
                  else {
                    (*pcVar5)(xRam000000011d4b8278,xRam000000011d4b8268,0x1a83,xRam000000011d4b8228,3);
                    uVar13 = uVar13 | 2;
                  }
                }
                if ((uVar1 >> 0x11 & 1) != 0) {
                  if ((((*puRam000000011d4b8218 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 2 & 1) == 0)) ||
                     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                    uVar13 = uVar13 | 4;
                  }
                  else {
                    (*pcVar5)(xRam000000011d4b8280,0x1a89,xRam000000011d4b8258,xRam000000011d4b8268,0x1a89,
                              xRam000000011d4b8228,3);
                    uVar13 = uVar13 | 4;
                  }
                }
                if ((uVar1 >> 0x12 & 1) != 0) {
                  if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0))
                     || (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                    uVar13 = uVar13 | 8;
                  }
                  else {
                    (*pcVar5)(xRam000000011d4b8288,xRam000000011d4b8268,0x1a8f,xRam000000011d4b8228,3);
                    uVar13 = uVar13 | 8;
                  }
                }
                if ((uVar1 >> 0x13 & 1) != 0) {
                  if ((((*puRam000000011d4b8218 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) != 0))
                     && (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
                    xVar9 = 3;
                    xVar8 = 0x1a95;
                    goto code_r0x00011d4b790c;
                  }
                  goto code_r0x00011d4b77e0;
                }
              }
              else {
                uVar13 = 0;
                if (uVar12 == 4) {
                  if ((uVar1 >> 0x14 & 1) != 0) {
                    if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) ||
                        ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                      uVar13 = 1;
                    }
                    else {
                      (*pcVar5)(xRam000000011d4b8270,xRam000000011d4b8268,0x1aa0,xRam000000011d4b8228,4);
                      uVar13 = 1;
                    }
                  }
                  if ((uVar1 >> 0x15 & 1) != 0) {
                    if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) ||
                        ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                      uVar13 = uVar13 | 2;
                    }
                    else {
                      (*pcVar5)(xRam000000011d4b8278,xRam000000011d4b8268,0x1aa6,xRam000000011d4b8228,4);
                      uVar13 = uVar13 | 2;
                    }
                  }
                  if ((uVar1 >> 0x16 & 1) != 0) {
                    if ((((*puRam000000011d4b8218 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 2 & 1) == 0)) ||
                       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                      uVar13 = uVar13 | 4;
                    }
                    else {
                      (*pcVar5)(xRam000000011d4b8280,0x1aac,xRam000000011d4b8258,xRam000000011d4b8268,0x1aac,
                                xRam000000011d4b8228,4);
                      uVar13 = uVar13 | 4;
                    }
                  }
                  if ((uVar1 >> 0x17 & 1) != 0) {
                    if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) ||
                        ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                      uVar13 = uVar13 | 8;
                    }
                    else {
                      (*pcVar5)(xRam000000011d4b8288,xRam000000011d4b8268,0x1ab2,xRam000000011d4b8228,4);
                      uVar13 = uVar13 | 8;
                    }
                  }
                  if ((uVar1 >> 0x18 & 1) != 0) {
                    if ((((*puRam000000011d4b8218 >> 3 & 1) != 0) &&
                        ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) != 0)) &&
                       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
                      xVar9 = 4;
                      xVar8 = 0x1ab8;
                      goto code_r0x00011d4b790c;
                    }
                    goto code_r0x00011d4b77e0;
                  }
                }
              }
              goto code_r0x00011d4b77e4;
            }
            uVar13 = uVar1 & 0x400;
            if ((uVar1 >> 10 & 1) != 0) {
              if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = 1;
              }
              else {
                (*pcVar5)(xRam000000011d4b8270,xRam000000011d4b8268,0x1a5a,xRam000000011d4b8228,2);
                uVar13 = 1;
              }
            }
            if ((uVar1 >> 0xb & 1) != 0) {
              if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = uVar13 | 2;
              }
              else {
                (*pcVar5)(xRam000000011d4b8278,xRam000000011d4b8268,0x1a60,xRam000000011d4b8228,2);
                uVar13 = uVar13 | 2;
              }
            }
            if ((uVar1 >> 0xc & 1) != 0) {
              if ((((*puRam000000011d4b8218 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 2 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = uVar13 | 4;
              }
              else {
                (*pcVar5)(xRam000000011d4b8280,0x1a66,xRam000000011d4b8258,xRam000000011d4b8268,0x1a66,
                          xRam000000011d4b8228,2);
                uVar13 = uVar13 | 4;
              }
            }
            if ((uVar1 >> 0xd & 1) != 0) {
              if ((((*puRam000000011d4b8218 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) == 0)) ||
                 (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
                uVar13 = uVar13 | 8;
              }
              else {
                (*pcVar5)(xRam000000011d4b8288,xRam000000011d4b8268,0x1a6c,xRam000000011d4b8228,2);
                uVar13 = uVar13 | 8;
              }
            }
            if ((uVar1 >> 0xe & 1) == 0) goto code_r0x00011d4b77e4;
            if ((((*puRam000000011d4b8218 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b8220 >> 3 & 1) != 0)) &&
               (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
              xVar9 = 2;
              xVar8 = 0x1a72;
              goto code_r0x00011d4b790c;
            }
          }
code_r0x00011d4b77e0:
          uVar13 = uVar13 | 0x10;
        }
code_r0x00011d4b77e4:
        iVar7 = *(int8 *)(iRam000000011d4b8290 + (int8)(int4)iVar2 * 0x2d0 + 0x28);
        uVar6 = (uint4)(*(char *)(iVar7 + 4) != '\0');
        uVar1 = uVar6 | 2;
        if (*(char *)(iVar7 + 5) == '\0') {
          uVar1 = uVar6;
        }
        uVar3 = (uint4)(*(char *)(iVar7 + 6) != '\0') << 2;
        uVar6 = uVar3 | 8;
        if (*(char *)(iVar7 + 7) == '\0') {
          uVar6 = uVar3;
        }
        if (((uVar6 | uVar1) & uVar13) != 0) {
          func_0x00011d40b260((int4)iVar2,0x20,uVar13);
        }
        xVar4 = *pxRam000000011d4b8240;
      }
      uVar12 = uVar12 + 1;
      uVar11 = uVar11 + 5;
      puVar10 = puVar10 + 4;
    } while (uVar12 != 5);
  } while( true );
}
