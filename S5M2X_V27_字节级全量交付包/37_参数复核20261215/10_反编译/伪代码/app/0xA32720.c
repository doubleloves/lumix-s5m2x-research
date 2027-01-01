
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A32720(int2 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  uint1 uVar3;
  int2 iVar4;
  int4 iVar5;
  code *pcVar6;
  char cVar7;
  uint4 uVar8;
  xunknown8 xVar9;
  uint4 uVar10;
  int8 iVar11;
  uint8 uVar12;
  uint8 uVar13;
  uint4 *puVar14;
  char cStack_a;
  char cStack_9;
  char cStack_8;
  xunknown1 axStack_5 [3];
  char cStack_2;
  
  uVar12 = (uint8)param_1;
  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
  uVar2 = *(uint4 *)(iVar11 + 8);
  if ((((*puRam000000011d469370 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 3 & 1) == 0)) ||
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
    iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
    iVar5 = *(int4 *)(iVar11 + 0x7c);
    puVar14 = puRam000000011d469370;
  }
  else {
    (*pcVar6)(xRam000000011d469390,xRam000000011d469388,0x158d,xRam000000011d469380,*(xunknown4 *)(iVar11 + 0x7c),
              *(xunknown4 *)(iVar11 + 0x130),*(xunknown4 *)(iVar11 + 0x134));
    iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
    iVar5 = *(int4 *)(iVar11 + 0x7c);
    puVar14 = puRam000000011d469370;
  }
  if (1 < iVar5 - 4U) {
    puRam000000011d469370 = puVar14;
    return 0;
  }
  uVar2 = uVar2 & 0xff;
  puRam000000011d469370 = puVar14;
  if (*(int4 *)(iVar11 + 0x134) != *(int4 *)(iVar11 + 0x130)) goto code_r0x00011d4687b8;
  cVar7 = *(char *)(iVar11 + 0x124);
  if ((cVar7 == '\x02' && uVar2 == 1) && (*(int2 *)(iVar11 + 0x138) == 0x303)) {
    uVar10 = (uint4)*(uint1 *)(iVar11 + 0x139);
    uVar3 = *(uint1 *)(iVar11 + 0x138);
    iVar5 = 0;
    uVar8 = *puVar14;
code_r0x00011d46890c:
    iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
    if (uVar3 < 3) {
      *(char *)(iVar11 + 0x139) = (char)*(xunknown4 *)(iVar11 + 8);
    }
    else {
      *(uint1 *)(iVar11 + 0x139) = (char)uVar10 + 2U & 3;
    }
  }
  else {
    if (param_1 < 0) {
      iVar5 = 2;
      uVar8 = *puVar14;
      if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) {
        pcVar6 = (code *)func_0x00011ca368dc();
        if (pcVar6 != (code *)0x0) {
          (*pcVar6)(xRam000000011d4693a8,0xb4f,xRam000000011d4693a0,xRam000000011d469398,0xb4f,xRam000000011d469380,
                    uVar12 & 0xffffffff);
        }
        cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
        uVar8 = *puVar14;
      }
    }
    else {
      iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
      uVar13 = (uint8)*(uint4 *)(iVar11 + 8);
      func_0x00011d462a90((int4)param_1,&cStack_a);
      puVar14 = puRam000000011d469370;
      if ((cStack_9 == -1) && (cStack_9 = cStack_8, cStack_8 == -1)) {
        uVar8 = *puRam000000011d469370;
        if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) == 0)) {
          cVar7 = *(char *)(iVar11 + 0x124);
          iVar5 = 1;
        }
        else {
          pcVar6 = (code *)func_0x00011ca368dc();
          if (pcVar6 != (code *)0x0) {
            (*pcVar6)(xRam000000011d4693b0,0xb61,xRam000000011d4693a0,xRam000000011d469398,0xb61,xRam000000011d469380,
                      (int8)*(int2 *)(iVar11 + 4));
          }
          cVar7 = *(char *)(iVar11 + 0x124);
          uVar8 = *puVar14;
          iVar5 = 1;
        }
      }
      else {
        iVar5 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d4693b8 + (int8)cStack_a * 4),0xffffffff);
        puVar14 = puRam000000011d469370;
        if (iVar5 == 0) {
          iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
          if (*(int4 *)(iVar11 + 0x7c) - 4U < 2 || *(int4 *)(iVar11 + 0x7c) == 7) {
            if (*(int4 *)(iVar11 + 0x78) == 0) {
              if ((*(uint1 *)(iVar11 + 0x138) < 2) ||
                 ((uint4)*(uint1 *)(iVar11 + 0x138) == *(uint1 *)(iVar11 + 0x139) + 1)) {
                iVar5 = func_0x00011d40bc00(uVar12 & 0xffffffff,7,0x14,1);
              }
              else {
                iVar5 = func_0x00011d40bc00(uVar12 & 0xffffffff,5,0x14,1);
              }
              if (iVar5 != 0) {
                if ((((*puRam000000011d469370 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) &&
                   (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
                  (*pcVar6)(xRam000000011d4693d8,0xb87,xRam000000011d4693a0,xRam000000011d469398,0xb87,
                            xRam000000011d469380,(int8)*(int2 *)(iRam000000011d469368 + uVar12 * 0x2d0 + 4));
                }
                iVar5 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d4693b8 + (int8)cStack_a * 4));
                puVar14 = puRam000000011d469370;
                if (iVar5 != 0) {
                  uVar8 = *puRam000000011d469370;
                  if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) == 0))
                  goto code_r0x00011d468ae8;
                  pcVar6 = (code *)func_0x00011ca368dc();
                  if (pcVar6 == (code *)0x0) goto code_r0x00011d469324;
                  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
                  (*pcVar6)(xRam000000011d4693d0,0xb8b,xRam000000011d4693a0,xRam000000011d469398,0xb8b,
                            xRam000000011d469380,(int8)*(int2 *)(iVar11 + 4),iVar5);
                  cVar7 = *(char *)(iVar11 + 0x124);
                  uVar8 = *puVar14;
                  iVar5 = 1;
                  goto code_r0x00011d4688f0;
                }
                goto code_r0x00011d468f00;
              }
            }
            puVar14 = puRam000000011d469370;
            iVar11 = iRam000000011d4693e0 + ((int8)cStack_9 & 0xffffffffU) * 6;
            if (*(char *)(iVar11 + 2) == -1) {
              if (*(char *)(iVar11 + 4) == '\0') {
                F_A32650(uVar12 & 0xffffffff,1);
                *(xunknown2 *)(iRam000000011d469400 + (uVar13 & 0xff) * 2) = 0xffff;
                iVar11 = iRam000000011d4693e0 + ((int8)cStack_9 & 0xffffffffU) * 6;
                *(xunknown1 *)(iVar11 + 3) = 0;
                *(xunknown1 *)(iVar11 + 4) = 1;
                goto code_r0x00011d468e2c;
              }
code_r0x00011d468c88:
              uVar8 = *puRam000000011d469370;
              if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) {
                pcVar6 = (code *)func_0x00011ca368dc();
                if (pcVar6 == (code *)0x0) {
                  cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
                  iVar5 = 1;
                  uVar8 = *puVar14;
                }
                else {
                  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
                  (*pcVar6)(xRam000000011d469408,0xbcc,xRam000000011d4693a0,xRam000000011d469398,0xbcc,
                            xRam000000011d469380,(int8)*(int2 *)(iRam000000011d469400 + (uVar13 & 0xff) * 2),
                            (int8)*(int2 *)(iVar11 + 4));
                  cVar7 = *(char *)(iVar11 + 0x124);
                  iVar5 = 1;
                  uVar8 = *puVar14;
                }
                goto code_r0x00011d4688f0;
              }
            }
            else {
              iVar1 = iRam000000011d4693e0 + (int8)*(char *)(iVar11 + 2) * 6;
              if (*(char *)(iVar1 + 4) != '\0' || *(char *)(iVar11 + 4) != '\0') goto code_r0x00011d468c88;
              F_A32650(uVar12 & 0xffffffff,1);
              *(xunknown2 *)(iRam000000011d469400 + (uVar13 & 0xff) * 2) = 0xffff;
              *(xunknown1 *)(iVar11 + 3) = 0;
              *(xunknown1 *)(iVar11 + 4) = 1;
              *(xunknown1 *)(iVar1 + 3) = 0;
              *(xunknown1 *)(iVar1 + 4) = 1;
code_r0x00011d468e2c:
              iVar5 = F_A2F2A0(uVar12 & 0xffffffff);
              if (iVar5 != 0) {
                iVar5 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d4693b8 + (int8)cStack_a * 4));
                puVar14 = puRam000000011d469370;
                if (iVar5 == 0) {
                  cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
                  iVar5 = 1;
                  uVar8 = *puRam000000011d469370;
                }
                else {
                  uVar8 = *puRam000000011d469370;
                  if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) == 0))
                  goto code_r0x00011d468ca8;
                  pcVar6 = (code *)func_0x00011ca368dc();
                  if (pcVar6 == (code *)0x0) goto code_r0x00011d469284;
                  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
                  iVar4 = *(int2 *)(iVar11 + 4);
                  xVar9 = 0xbc0;
code_r0x00011d468ec8:
                  (*pcVar6)(xRam000000011d4693d0,xVar9,xRam000000011d4693a0,xRam000000011d469398,xVar9,
                            xRam000000011d469380,(int8)iVar4,iVar5);
                  cVar7 = *(char *)(iVar11 + 0x124);
                  uVar8 = *puVar14;
                  iVar5 = 1;
                }
                goto code_r0x00011d4688f0;
              }
              func_0x00011d462a90(uVar12 & 0xffffffff,axStack_5);
              iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
              if ((((*(int4 *)(iRam000000011d469368 + uVar12 * 0x2d0) == 0xb) && (*(int4 *)(iVar11 + 0x78) == 0)) &&
                  (*(int2 *)(iVar11 + 0x5a) != -1)) &&
                 (*(int4 *)(iRam000000011d469368 + (int8)*(int2 *)(iVar11 + 0x5a) * 0x2d0) == 0xe)) {
                iVar5 = func_0x00011db03cd0(cStack_2);
                if (iVar5 == 0x1000000) {
                  if ((((*puRam000000011d469370 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 3 & 1) != 0))
                     && (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
                    (*pcVar6)(xRam000000011d4693f8,xRam000000011d4693e8,0xb30,xRam000000011d469380,(int8)cStack_2,
                              (int8)*(int2 *)(iVar11 + 4));
                  }
                }
                else if ((((*puRam000000011d469370 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0))
                        && (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
                  (*pcVar6)(xRam000000011d4693f0,0xb2d,xRam000000011d4693a0,xRam000000011d4693e8,0xb2d,
                            xRam000000011d469380,(int8)*(int2 *)(iVar11 + 4),iVar5);
                }
              }
              iVar5 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d4693b8 + (int8)cStack_a * 4));
              puVar14 = puRam000000011d469370;
              if (iVar5 == 0) {
                uVar8 = *puRam000000011d469370;
                iVar5 = 0;
                if (((uVar8 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 3 & 1) == 0)) {
                  cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
                }
                else {
                  pcVar6 = (code *)func_0x00011ca368dc();
                  if (pcVar6 == (code *)0x0) {
                    cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
                    uVar8 = *puVar14;
                  }
                  else {
                    iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
                    (*pcVar6)(xRam000000011d469410,xRam000000011d469398,0xbe5,xRam000000011d469380,
                              (int8)*(int2 *)(iVar11 + 4));
                    cVar7 = *(char *)(iVar11 + 0x124);
                    uVar8 = *puVar14;
                  }
                }
                goto code_r0x00011d4688f0;
              }
              uVar8 = *puRam000000011d469370;
              if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) {
                pcVar6 = (code *)func_0x00011ca368dc();
                if (pcVar6 != (code *)0x0) {
                  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
                  iVar4 = *(int2 *)(iVar11 + 4);
                  xVar9 = 0xbe1;
                  goto code_r0x00011d468ec8;
                }
code_r0x00011d469284:
                cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
                uVar8 = *puVar14;
                iVar5 = 1;
                goto code_r0x00011d4688f0;
              }
            }
code_r0x00011d468ca8:
            cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
            iVar5 = 1;
          }
          else {
            if ((((*puRam000000011d469370 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) &&
               (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
              (*pcVar6)(xRam000000011d4693c8,0xb6f,xRam000000011d4693a0,xRam000000011d469398,0xb6f,
                        xRam000000011d469380,(int8)*(int2 *)(iVar11 + 4),*(xunknown4 *)(iVar11 + 0x7c));
            }
            iVar5 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d4693b8 + (int8)cStack_a * 4));
            puVar14 = puRam000000011d469370;
            if (iVar5 == 0) {
code_r0x00011d468f00:
              cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
              iVar5 = 4;
              uVar8 = *puRam000000011d469370;
            }
            else {
              uVar8 = *puRam000000011d469370;
              if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) == 0)) goto code_r0x00011d468ae8;
              pcVar6 = (code *)func_0x00011ca368dc();
              if (pcVar6 == (code *)0x0) {
code_r0x00011d469324:
                cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
                uVar8 = *puVar14;
                iVar5 = 1;
              }
              else {
                iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
                (*pcVar6)(xRam000000011d4693d0,0xb73,xRam000000011d4693a0,xRam000000011d469398,0xb73,
                          xRam000000011d469380,(int8)*(int2 *)(iVar11 + 4),iVar5);
                cVar7 = *(char *)(iVar11 + 0x124);
                uVar8 = *puVar14;
                iVar5 = 1;
              }
            }
          }
        }
        else {
          uVar8 = *puRam000000011d469370;
          if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) == 0)) {
code_r0x00011d468ae8:
            cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
            iVar5 = 1;
          }
          else {
            pcVar6 = (code *)func_0x00011ca368dc();
            if (pcVar6 == (code *)0x0) {
              cVar7 = *(char *)(iRam000000011d469368 + uVar12 * 0x2d0 + 0x124);
              iVar5 = 1;
              uVar8 = *puVar14;
            }
            else {
              iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
              (*pcVar6)(xRam000000011d4693c0,0xb67,xRam000000011d4693a0,xRam000000011d469398,0xb67,
                        xRam000000011d469380,(int8)*(int2 *)(iVar11 + 4),iVar5);
              cVar7 = *(char *)(iVar11 + 0x124);
              iVar5 = 1;
              uVar8 = *puVar14;
            }
          }
        }
      }
    }
code_r0x00011d4688f0:
    iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
    uVar10 = (uint4)*(uint1 *)(iVar11 + 0x139);
    uVar3 = *(uint1 *)(iVar11 + 0x138);
    if (cVar7 != '\x01') goto code_r0x00011d46890c;
    cVar7 = '\0';
    if (uVar3 != 0) {
      cVar7 = (char)((uVar10 + 1) / (uint4)uVar3);
    }
    *(uint1 *)(iVar11 + 0x139) = (char)(uVar10 + 1) - cVar7 * uVar3;
  }
  if ((((uVar8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 3 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
    (*pcVar6)(xRam000000011d469420,xRam000000011d469418,0x10fa,xRam000000011d469380,uVar10,
              *(xunknown1 *)(iVar11 + 0x139),(int8)*(int2 *)(iVar11 + 4));
  }
  if (iVar5 != 0) {
    if ((((*puRam000000011d469370 & 1) != 0) && ((*(uint2 *)*pxRam000000011d469378 >> 2 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d469428,0x15b1,xRam000000011d4693a0,xRam000000011d469388,0x15b1,xRam000000011d469380,
                (int8)*(int2 *)(iRam000000011d469368 + uVar12 * 0x2d0 + 4));
    }
    return 4;
  }
  func_0x00011d40ba20(uVar12 & 0xffffffff,6);
  F_A317E0(uVar12 & 0xffffffff,0);
code_r0x00011d4687b8:
  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
  if (*(uint1 *)(iVar11 + 0x138) != 1) {
    if (*(uint1 *)(iVar11 + 0x138) < 2) {
      return 0;
    }
    if (*(uint1 *)(iVar11 + 0x124) < 2) {
      if (*(uint1 *)(iVar11 + 0x124) != 1) {
        return 0;
      }
      if (*(char *)(iVar11 + 0x139) != '\0') {
        return 0;
      }
    }
    else if (*(uint1 *)(iVar11 + 0x139) != uVar2) {
      return 0;
    }
  }
  iVar11 = iRam000000011d469368 + uVar12 * 0x2d0;
  *(int4 *)(iVar11 + 0x134) = *(int4 *)(iVar11 + 0x134) + 1;
  return 0;
}
