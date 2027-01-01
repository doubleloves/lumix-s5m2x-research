
void F_204CC0(void)

{
  xunknown1 *pxVar1;
  uint4 uVar2;
  uint1 uVar3;
  int8 iVar4;
  int8 iVar5;
  char cVar6;
  xunknown1 xVar7;
  uint2 uVar8;
  int2 iVar9;
  xunknown2 xVar10;
  xunknown2 xVar11;
  int4 iVar12;
  xunknown4 xVar13;
  xunknown8 xVar14;
  xunknown1 axStack_c [12];
  
  iVar4 = iRam000000011cc3c710;
  if (*(char *)(iRam000000011cc3c710 + 0x4be2) == '\x02') {
    uVar8 = func_0x00011cb8e9b0();
    iVar5 = iRam000000011cc3c710;
    if (uVar8 == 0x30c8) {
      iVar9 = *(int2 *)(iVar4 + 0x4bda);
      *(int2 *)(iVar4 + 0xdca) = iVar9;
      if (iVar9 == 1) {
        func_0x00011ccd80a0(xRam000000011cc3c730,2);
        func_0x00011cbe3ce0(1);
        func_0x00011d035800();
        return;
      }
      if (iVar9 == 0) {
        func_0x00011ccd80a0(xRam000000011cc3c730,2);
        func_0x00011cc25940(0x30ca,*(xunknown1 *)(iVar4 + 0x6bfa),xRam000000011cc3c7d8);
        *(xunknown1 *)(iVar4 + 0x1ca5) = 0;
        func_0x00011d035800();
        return;
      }
      if (iVar9 == 2) {
        func_0x00011ccd80a0(xRam000000011cc3c730,2);
        func_0x00011cc386a0(0x30cd,0,xRam000000011cc3c7e0);
        *(xunknown1 *)(iVar4 + 0x1ca5) = 1;
        func_0x00011d035800();
        return;
      }
      if (iVar9 == 3) {
        func_0x00011ccd80a0(xRam000000011cc3c730,2);
        func_0x00011cc386a0(0x30ce,0,xRam000000011cc3c7e8);
        func_0x00011d035800();
        return;
      }
      goto code_r0x00011cc3af88;
    }
    if (0x30c8 < uVar8) {
      if (uVar8 == 0x7094) {
        func_0x00011ccd80a0(xRam000000011cc3c750,2);
        if (*(int2 *)(iVar4 + 0x4bda) == 0) {
          func_0x00011cbb4f00(0);
          return;
        }
        if (*(int2 *)(iVar4 + 0x4bda) == 1) {
          func_0x00011cbb4f70();
          return;
        }
        return;
      }
      if (0x7094 < uVar8) {
        if (uVar8 == 0x70e0) {
          func_0x00011cc37bb0();
          return;
        }
        if (uVar8 < 0x70e1) {
          if (uVar8 == 0x70be) {
            func_0x00011ccd80a0(xRam000000011cc3c7b8,2);
            *(xunknown2 *)(iVar4 + 0x496) = *(xunknown2 *)(iVar4 + 0x4bda);
            func_0x00011cc386a0(0x70bf,*(xunknown2 *)(iVar4 + 0x4bda),xRam000000011cc3c7c0);
            return;
          }
          if (uVar8 < 0x70bf) {
            if (uVar8 == 0x70bb) {
              func_0x00011cc399d0();
              return;
            }
            if (uVar8 == 0x70bc) {
              func_0x00011ccd80a0(xRam000000011cc3c7b8,2);
              iVar4 = iRam000000011cc3c710;
              xVar10 = func_0x00011cb57140(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
              *(xunknown2 *)(iVar4 + 0x496) = xVar10;
              func_0x00011cc2b470(0x70bd,0,xRam000000011cc3c780);
              return;
            }
            if (uVar8 == 0x70a3) {
              uVar2 = *(uint1 *)(iRam000000011cc3c710 + 0x4bda) & 1;
              *(uint1 *)(iRam000000011cc3c758 + 0x104f6) =
                   *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 0xf0 |
                   *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 7 | (uint1)(uVar2 << 3);
              *(uint1 *)(iVar5 + 0x632a) =
                   *(uint1 *)(iVar5 + 0x632a) & 0xf0 | *(uint1 *)(iVar5 + 0x632a) & 7 | (uint1)(uVar2 << 3);
              func_0x00011cc3a220(xRam000000011cc3c718);
              return;
            }
          }
          else {
            if (uVar8 == 0x70c0) {
              func_0x00011cc39b00();
              return;
            }
            if (uVar8 < 0x70c0) {
              func_0x00011cd0b830(*(xunknown2 *)(iRam000000011cc3c710 + 0x496),
                                  *(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
              func_0x00011cb8f0a0(0x1de);
              func_0x00011cc37980(1);
              return;
            }
            if (uVar8 == 0x70c1) {
              *(xunknown2 *)(iRam000000011cc3c710 + 0x496) = *(xunknown2 *)(iRam000000011cc3c710 + 0x4bda);
              cVar6 = func_0x00011ccd7f40(0);
              if (cVar6 == '\0') {
                func_0x00011ccd7e90();
              }
              func_0x00011ccd80a0(xRam000000011cc3c7b8,2);
              func_0x00011cc2b470(0x70c2,0,xRam000000011cc3c780);
              return;
            }
            if (uVar8 == 0x70df) {
              func_0x00011cc3a130();
              return;
            }
          }
        }
        else {
          if (uVar8 == 0x70ef) {
            if (*(uint2 *)(iVar4 + 0x4bda) < 10) {
              func_0x00011ca370a4(iVar4 + 0xc84,puRam000000011cc3c770 + (uint8)*(uint2 *)(iVar4 + 0x4bda) * 9 + 0x777d
                                  ,0x12);
              *(xunknown1 *)(iVar4 + 0xda5) = 0;
              func_0x00011ccd80a0(xRam000000011cc3c798,2);
              func_0x00011cc86fd0();
              return;
            }
            return;
          }
          if (uVar8 < 0x70f0) {
            if (uVar8 == 0x70ed) {
              uVar8 = *(uint2 *)(iRam000000011cc3c710 + 0x4bda);
              if (uVar8 < 10) {
                func_0x00011ca370a4(iRam000000011cc3c710 + 0xc84,
                                    puRam000000011cc3c770 + (uint8)(uint4)uVar8 * 9 + 0x777d,0x12);
                func_0x00011ccd80a0(xRam000000011cc3c798,2);
                func_0x00011cc2b470(0x70f2,0,xRam000000011cc3c780);
                return;
              }
              if (uVar8 != 10) {
                return;
              }
              if (*puRam000000011cc3c770 < 10) {
                func_0x00011ccd80a0(xRam000000011cc3c798,2);
                func_0x00011cc86e30();
                return;
              }
code_r0x00011cc3c2b0:
              func_0x00011cb8f0a0(0x1bd);
              return;
            }
            if (0x70ed < uVar8) {
              func_0x00011cc38fe0();
              return;
            }
            if (uVar8 == 0x70ec) {
              func_0x00011cc39660();
              return;
            }
          }
          else {
            if (uVar8 == 0x70f1) {
              if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 0) {
                if (*(char *)(iRam000000011cc3c710 + 0x6a1f) == '\x01') {
                  func_0x00011cc3ac80();
                  return;
                }
                func_0x00011cc86f30();
                return;
              }
              if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 1) {
                func_0x00011ccd80a0(xRam000000011cc3c7a0,2);
                func_0x00011cbb83d0(0x30,xRam000000011cc3c7a8);
                return;
              }
              return;
            }
            if (uVar8 < 0x70f1) {
              if (*(uint2 *)(iRam000000011cc3c710 + 0x4bda) < 10) {
                func_0x00011ca370a4(iRam000000011cc3c710 + 0xc84,
                                    puRam000000011cc3c770 +
                                    (uint8)*(uint2 *)(iRam000000011cc3c710 + 0x4bda) * 9 + 0x777d,0x12);
                func_0x00011ccd80a0(xRam000000011cc3c798,2);
                func_0x00011cc2b470(0x70f3,0,xRam000000011cc3c780);
                return;
              }
              return;
            }
            if (uVar8 == 0x70f6) {
              if (*(uint2 *)(iRam000000011cc3c710 + 0x4bda) != 0) {
                func_0x00011cd11d50(*(uint2 *)(iRam000000011cc3c710 + 0x4bda) - 1);
                func_0x00011cd11e10(*(uint2 *)(iVar5 + 0x4bda) - 1);
                func_0x00011cc19570(0);
                return;
              }
code_r0x00011cc3bfcc:
              func_0x00011ccd80a0(xRam000000011cc3c730,2);
              func_0x00011ccb5240(xRam000000011cc3c760,0);
              return;
            }
            if (uVar8 == 0x7108) {
              func_0x00011cc38a00();
              return;
            }
          }
        }
        goto code_r0x00011cc3b23c;
      }
      if (uVar8 == 0x406f) {
        if (*(int2 *)(iVar4 + 0x4bda) == 0x3b) {
          func_0x00011d011290(0xc9);
        }
        else {
          func_0x00011d011290();
        }
        if (*pcRam000000011cc3c7d0 == '\0') {
          func_0x00011cc37980(1);
          return;
        }
        func_0x00011cc70a90();
        return;
      }
      if (uVar8 < 0x4070) {
        if (uVar8 == 0x30cf) {
          iVar9 = *(int2 *)(iVar4 + 0x4bda);
          if (iVar9 == 2) {
            uVar3 = *(uint1 *)(iVar4 + 0xdc8);
            if ((uVar3 >> 1 & 1) == 0) {
              *(uint1 *)(iRam000000011cc3c710 + 0xdc8) = uVar3 | 2;
              goto code_r0x00011cc3bff8;
            }
            *(uint1 *)(iRam000000011cc3c710 + 0xdc8) = uVar3 & 0xfd;
          }
          else if (iVar9 == 4) {
            uVar3 = *(uint1 *)(iRam000000011cc3c710 + 0xdc8);
            if ((uVar3 >> 2 & 1) == 0) {
              *(uint1 *)(iRam000000011cc3c710 + 0xdc8) = uVar3 | 4;
              goto code_r0x00011cc3bff8;
            }
            *(uint1 *)(iRam000000011cc3c710 + 0xdc8) = uVar3 & 0xfb;
          }
          else if (iVar9 == 1) {
            uVar3 = *(uint1 *)(iRam000000011cc3c710 + 0xdc8);
            if ((uVar3 & 1) == 0) {
              *(uint1 *)(iRam000000011cc3c710 + 0xdc8) = uVar3 | 1;
              goto code_r0x00011cc3bff8;
            }
            *(uint1 *)(iRam000000011cc3c710 + 0xdc8) = uVar3 & 0xfe;
          }
          if (*(char *)(iRam000000011cc3c710 + 0xdc8) == '\0') {
            func_0x00011ccd39d0(0x1080,1,xRam000000011cc3c800);
            func_0x00011d035800();
            return;
          }
code_r0x00011cc3bff8:
          func_0x00011ccd39d0(0x1080,4,xRam000000011cc3c800);
          func_0x00011d035800();
          return;
        }
        if (uVar8 < 0x30d0) {
          if (uVar8 == 0x30cd) {
            if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 0) {
              func_0x00011ccd80a0(xRam000000011cc3c718,2);
              func_0x00011cc1a330();
              return;
            }
            if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 1) {
              func_0x00011ccd80a0(xRam000000011cc3c718,2);
              func_0x00011cc1b1d0(1);
              return;
            }
            return;
          }
          if (0x30cd < uVar8) {
            uVar8 = *(uint2 *)(iRam000000011cc3c710 + 0x4bda);
            if (uVar8 == 2) {
              cVar6 = func_0x00011d0ae140();
              if (cVar6 == '\0') {
                cVar6 = func_0x00011cf87200();
                if (cVar6 == '\0') {
                  func_0x00011ccd80a0(xRam000000011cc3c718,2);
                  func_0x00011cc2b470(0x30c7,0,xRam000000011cc3c780);
                  func_0x00011d035800();
                  return;
                }
                func_0x00011cb8f0a0(0x13c);
                func_0x00011d035800();
                return;
              }
code_r0x00011cc3c590:
              func_0x00011cb8f0a0(0x4c);
              func_0x00011d035800();
              func_0x00011d035800();
              return;
            }
            if (uVar8 < 3) {
              if (uVar8 == 0) {
                cVar6 = func_0x00011d0ae140();
                if (cVar6 == '\0') {
                  func_0x00011ccd80a0(xRam000000011cc3c718,2);
                  func_0x00011cc25940(0x30c9,*(xunknown1 *)(iVar5 + 0x6bf8),xRam000000011cc3c7f0);
                  func_0x00011d035800();
                  return;
                }
                goto code_r0x00011cc3c590;
              }
              if (uVar8 == 1) {
                func_0x00011ccd80a0(xRam000000011cc3c718,2);
                func_0x00011cc386a0(0x30cf,1,xRam000000011cc3c7f8);
                func_0x00011d035800();
                return;
              }
            }
            else {
              if (uVar8 == 3) {
                func_0x00011ccd80a0(xRam000000011cc3c718,2);
                func_0x00011cbe3d70();
                func_0x00011d035800();
                return;
              }
              if (uVar8 == 4) {
                func_0x00011ccd80a0(xRam000000011cc3c718,2);
                func_0x00011cc2b470(0x30c6,0,xRam000000011cc3c780);
                func_0x00011d035800();
                return;
              }
            }
            goto code_r0x00011cc3af88;
          }
          if (uVar8 == 0x30cc) {
            if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) != 0) {
              if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 1) {
                func_0x00011ccd80a0(xRam000000011cc3c718,2);
                func_0x00011cc2b470(0x30d8,0,xRam000000011cc3c780);
                return;
              }
              return;
            }
            func_0x00011ccd80a0(xRam000000011cc3c718,2);
            func_0x00011cf60eb0(2);
            if ((((*(char *)(iVar5 + 0x1a019) != '\0') && (*(char *)(iVar5 + 0x1a099) != '\0')) &&
                (*(char *)(iVar5 + 0x1a119) != '\0')) && (*(char *)(iVar5 + 0x1a13e) != '\0')) {
              func_0x00011cc2b470(0x30db,0,xRam000000011cc3c780);
              return;
            }
            if (*(char *)(iRam000000011cc3c710 + 0x6bfa) == '\0') {
              func_0x00011d023850(1);
              func_0x00011cfc16c0();
            }
code_r0x00011cc3c06c:
            func_0x00011cc14830(1);
            func_0x00011cc164d0();
            return;
          }
          goto code_r0x00011cc3b23c;
        }
        if (uVar8 == 0x30e1) {
          if ((uint2)*(uint1 *)(iRam000000011cc3c710 + 0x6bf8) != *(uint2 *)(iRam000000011cc3c710 + 0x4bda)) {
            func_0x00011d0238a0();
            func_0x00011cf61400();
          }
          func_0x00011cc386a0(0x30ce,0,xRam000000011cc3c7e8);
          return;
        }
        if (uVar8 < 0x30e2) {
          if (uVar8 == 0x30e0) {
            if (*(uint2 *)(iRam000000011cc3c710 + 0x4bda) == 0) goto code_r0x00011cc3bfcc;
            func_0x00011cd11d50(*(uint2 *)(iRam000000011cc3c710 + 0x4bda) - 1);
            func_0x00011cd11e10(*(uint2 *)(iVar5 + 0x4bda) - 1);
            func_0x00011cd11d70();
            if (*(char *)(iVar5 + 0x6bfa) != '\x01') {
              func_0x00011cc1b1d0(0);
              return;
            }
            goto code_r0x00011cc3c06c;
          }
          goto code_r0x00011cc3b23c;
        }
        if (uVar8 < 0x406c) goto code_r0x00011cc3b23c;
      }
      else {
        if (uVar8 == 0x7087) {
          func_0x00011cc387c0();
          return;
        }
        if (0x7087 < uVar8) {
          if (uVar8 == 0x708b) {
            func_0x00011cb880d0(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
            func_0x00011ccd80a0(xRam000000011cc3c738,2);
            func_0x00011cbb2910();
            return;
          }
          if (0x708b < uVar8) {
            if (uVar8 == 0x7092) {
              if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) != 0) {
                return;
              }
              iVar12 = func_0x00011cd101a0();
              if (iVar12 == 0) {
                func_0x00011ccd80a0(xRam000000011cc3c738,2);
                func_0x00011ccb5240(xRam000000011cc3c748,1);
                return;
              }
              func_0x00011ccd80a0(xRam000000011cc3c738,2);
              func_0x00011cbb4aa0(xRam000000011cc3c740);
              return;
            }
            if (uVar8 == 0x7093) {
              xVar7 = *(xunknown1 *)(iRam000000011cc3c710 + 0x4bda);
              *(xunknown1 *)(iRam000000011cc3c758 + 0x104ba) = xVar7;
              *(xunknown1 *)(iVar5 + 0x62ee) = xVar7;
              func_0x00011cc19330();
              return;
            }
            goto code_r0x00011cc3b23c;
          }
          if (uVar8 != 0x7088) goto code_r0x00011cc3b23c;
          iVar9 = *(int2 *)(iRam000000011cc3c710 + 0x4bda);
          if (iVar9 == 1) {
            func_0x00011ccd80a0(xRam000000011cc3c718,2);
            func_0x00011cc386a0(0x708b,0,xRam000000011cc3c728);
            return;
          }
          if (iVar9 == 0) {
            func_0x00011ccd80a0(xRam000000011cc3c718,2);
            func_0x00011cf624e0(1);
            if (*(char *)(iVar5 + 0x6c07) == '\x01') goto code_r0x00011cc3b698;
          }
          else if (iVar9 == 2) {
            func_0x00011ccd80a0(xRam000000011cc3c718,2);
            func_0x00011cf624e0(3);
            if (*(char *)(iVar5 + 0x6c07) == '\x03') goto code_r0x00011cc3b698;
          }
          else {
            if (iVar9 != 3) {
              return;
            }
            func_0x00011ccd80a0(xRam000000011cc3c718,2);
            func_0x00011cf624e0(4);
            if (*(char *)(iVar5 + 0x6c07) == '\x04') goto code_r0x00011cc3b698;
          }
          cVar6 = func_0x00011cbb49a0(xRam000000011cc3c720,2);
          if (cVar6 != '\0') {
            return;
          }
code_r0x00011cc3b698:
          func_0x00011cbb28a0(2);
          return;
        }
        if (uVar8 != 0x40a2) {
          if (uVar8 == 0x707d) goto code_r0x00011cc3b4f0;
          if (uVar8 != 0x4074) goto code_r0x00011cc3b23c;
        }
      }
      pxVar1 = (xunknown1 *)(iRam000000011cc3c710 + 0x4bda);
      *(xunknown1 *)(iRam000000011cc3c710 + 0x5c32) = *pxVar1;
      *(xunknown1 *)(iRam000000011cc3c758 + 0xfdfe) = *pxVar1;
      func_0x00011d0278a0();
code_r0x00011cc3b4f0:
      func_0x00011cc3a220(xRam000000011cc3c730);
      return;
    }
    if (uVar8 == 0x5e) {
      func_0x00011d002650(*(xunknown2 *)(iVar4 + 0x4bda));
      func_0x00011cc386a0(0x4a,0x1f9,xRam000000011cc3c810);
      return;
    }
    if (0x5e < uVar8) {
      if (uVar8 == 0x119a) {
        func_0x00011d029ae0(*(xunknown2 *)(iVar4 + 0x4bda));
        func_0x00011cc386a0(0x1197,2,xRam000000011cc3c830);
        return;
      }
      if (uVar8 < 0x119b) {
        if (uVar8 == 0x1157) {
          func_0x00011d014650(*(xunknown2 *)(iVar4 + 0x4bda));
          func_0x00011cc386a0(0x1153,5,xRam000000011cc3c808);
          return;
        }
        if (uVar8 < 0x1158) {
          if (uVar8 == 0x1155) {
            func_0x00011d027970(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
            func_0x00011cc386a0(0x1153,1,xRam000000011cc3c808);
            return;
          }
          if (0x1155 < uVar8) {
            func_0x00011d0279c0(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
            func_0x00011cc386a0(0x1153,2,xRam000000011cc3c808);
            return;
          }
          if (uVar8 == 0x1153) {
            func_0x00011cc39ba0();
            return;
          }
        }
        else {
          if (uVar8 == 0x1197) {
            iVar9 = *(int2 *)(iRam000000011cc3c710 + 0x4bda);
            if (iVar9 == 1) {
              func_0x00011ccd80a0(xRam000000011cc3c730,2);
              func_0x00011cc386a0(0x1199,*(xunknown1 *)(iVar5 + 0x5f1f),xRam000000011cc3c820);
              func_0x00011d035800();
              return;
            }
            if (iVar9 == 0) {
              func_0x00011ccd80a0(xRam000000011cc3c730,2);
              func_0x00011cc386a0(0x1198,*(xunknown1 *)(iVar5 + 0x5f1e),xRam000000011cc3c818);
              func_0x00011d035800();
              return;
            }
            if (iVar9 == 2) {
              func_0x00011ccd80a0(xRam000000011cc3c730);
              func_0x00011cc386a0(0x119a,*(xunknown1 *)(iVar5 + 0x5f20),xRam000000011cc3c828);
              func_0x00011d035800();
              return;
            }
            goto code_r0x00011cc3af88;
          }
          if (uVar8 < 0x1198) {
            if (uVar8 == 0x1167) {
              func_0x00011cc37b10();
              return;
            }
          }
          else {
            if (uVar8 == 0x1198) {
              func_0x00011d029a40(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
              func_0x00011cc386a0(0x1197,0,xRam000000011cc3c830);
              return;
            }
            if (uVar8 == 0x1199) {
              func_0x00011d029a90(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
              func_0x00011cc386a0(0x1197,1,xRam000000011cc3c830);
              return;
            }
          }
        }
      }
      else {
        if (uVar8 == 0x30ac) {
          iVar9 = *(int2 *)(iVar4 + 0x4bda);
          if (iVar9 == 0) {
            func_0x00011cb88990();
            func_0x00011cfa6320();
            iVar9 = *(int2 *)(iVar4 + 0x4bda);
          }
          else if (iVar9 == 1) {
            func_0x00011cb88990();
            func_0x00011cfa6380();
            iVar9 = *(int2 *)(iRam000000011cc3c710 + 0x4bda);
          }
          func_0x00011cb88c60(iVar9);
          func_0x00011ccd80a0(xRam000000011cc3c730,2);
          func_0x00011cc391b0();
          return;
        }
        if (uVar8 < 0x30ad) {
          if (uVar8 == 0x30aa) {
            func_0x00011cc392a0();
            return;
          }
          if (0x30aa < uVar8) {
            iVar9 = func_0x00011cb88c40();
            func_0x00011ccd80a0(xRam000000011cc3c718,2);
            iVar4 = iRam000000011cc3c710;
            uVar8 = *(uint2 *)(iRam000000011cc3c710 + 0x4bda);
            if (iVar9 == 1) {
              *(uint2 *)(iRam000000011cc3c710 + 0x48b0) = uVar8 + 1;
              *(xunknown4 *)(iVar4 + 0x48dc) = 2;
            }
            else {
              iVar9 = uVar8 + 100;
              if (899 < uVar8) {
                iVar9 = 0;
              }
              *(int2 *)(iRam000000011cc3c710 + 0x48b0) = iVar9;
              *(xunknown4 *)(iVar4 + 0x48dc) = 1;
            }
            xVar10 = func_0x00011cb88990();
            xVar11 = func_0x00011cb88990();
            xVar13 = func_0x00011cf8b800(xVar11);
            xVar13 = func_0x00011d0585c0(xVar10,xVar13);
            func_0x00011cc50680(0xc,xVar13);
            return;
          }
          if (uVar8 == 0x3065) {
            if (*(uint2 *)(iRam000000011cc3c710 + 0x4bda) < 2) {
              func_0x00011cd07f50();
              func_0x00011d035800();
              return;
            }
            goto code_r0x00011cc3af88;
          }
        }
        else {
          if (uVar8 == 0x30b0) {
            iVar9 = *(int2 *)(iRam000000011cc3c710 + 0x4bda);
            if (iVar9 == 0) {
              func_0x00011cb88990();
              func_0x00011cfa6320();
              iVar9 = *(int2 *)(iVar5 + 0x4bda);
            }
            else if (iVar9 == 1) {
              func_0x00011cb88990();
              func_0x00011cfa6380();
              iVar9 = *(int2 *)(iVar5 + 0x4bda);
            }
            func_0x00011cb88c60(iVar9);
            func_0x00011ccd80a0(xRam000000011cc3c730,2);
            func_0x00011cc39240();
            return;
          }
          if (uVar8 < 0x30b1) {
            if (uVar8 == 0x30af) {
              iVar9 = func_0x00011cb88c40();
              func_0x00011ccd80a0(xRam000000011cc3c718,2);
              iVar4 = iRam000000011cc3c710;
              uVar8 = *(uint2 *)(iRam000000011cc3c710 + 0x4bda);
              if (iVar9 == 1) {
                *(uint2 *)(iRam000000011cc3c710 + 0x48b0) = uVar8 + 1;
                *(xunknown4 *)(iVar4 + 0x48dc) = 2;
              }
              else {
                iVar9 = uVar8 + 100;
                if (899 < uVar8) {
                  iVar9 = 0;
                }
                *(int2 *)(iRam000000011cc3c710 + 0x48b0) = iVar9;
                *(xunknown4 *)(iVar4 + 0x48dc) = 1;
              }
              xVar10 = func_0x00011cb88990();
              xVar11 = func_0x00011cb88990();
              xVar13 = func_0x00011cf8b800(xVar11);
              xVar13 = func_0x00011d0585c0(xVar10,xVar13);
              func_0x00011cc50680(0xd,xVar13);
              return;
            }
          }
          else {
            if (uVar8 == 0x30b4) {
              iVar9 = *(int2 *)(iRam000000011cc3c710 + 0x4bda);
              if (iVar9 == 1) {
                func_0x00011ccd80a0(xRam000000011cc3c730,2);
                func_0x00011cbc2720(0x30b7);
                func_0x00011d035800();
                return;
              }
              if (iVar9 == 0) {
                func_0x00011ccd80a0(xRam000000011cc3c730,2);
                func_0x00011cbc2720(0x30b6);
                func_0x00011d035800();
                return;
              }
              if (iVar9 == 2) {
                func_0x00011ccd80a0(xRam000000011cc3c730);
                func_0x00011cc386a0(0x30b5,0xffffffff,xRam000000011cc3c7c8);
                func_0x00011d035800();
                return;
              }
              goto code_r0x00011cc3af88;
            }
            if (uVar8 == 0x30b5) {
              func_0x00011ccd80a0(xRam000000011cc3c718,2);
              iVar9 = *(uint2 *)(iRam000000011cc3c710 + 0x4bda) + 100;
              if (899 < *(uint2 *)(iRam000000011cc3c710 + 0x4bda)) {
                iVar9 = 0;
              }
              *(int2 *)(iRam000000011cc3c710 + 0x48b2) = iVar9;
              func_0x00011cbc2720(0x30b8);
              return;
            }
          }
        }
      }
code_r0x00011cc3b23c:
      func_0x00011d035920(1);
      func_0x00011cc37980(1);
      return;
    }
    if (uVar8 < 0x42) {
      if (0x3e < uVar8) {
        uVar8 = *(uint2 *)(iVar4 + 0x494);
        iVar9 = *(uint2 *)(iVar4 + 0x4bda) + 100;
        if (899 < *(uint2 *)(iVar4 + 0x4bda)) {
          iVar9 = 0;
        }
        xVar13 = func_0x00011cf8b800();
        func_0x00011cfa6730(uVar8 & 0xff,iVar9,xVar13);
        func_0x00011ca370a4(axStack_c,puRam000000011cc3c770 + (uint8)*(uint2 *)(iVar4 + 0x4bda) * 9 + 4,10);
        func_0x00011d013c00(axStack_c);
        return;
      }
      if (uVar8 == 0x37) {
        if (*(int2 *)(iVar4 + 0x4bda) == 0) {
          func_0x00011ccd80a0(xRam000000011cc3c788,2);
          func_0x00011cc7b760(0);
          return;
        }
        if (*(int2 *)(iVar4 + 0x4bda) == 1) {
          func_0x00011ccd80a0(xRam000000011cc3c788,2);
          func_0x00011cbb83d0(0x26,xRam000000011cc3c790);
          return;
        }
        return;
      }
      if (uVar8 < 0x38) {
        if (uVar8 == 0x35) {
          func_0x00011cc39570();
          return;
        }
        if (0x35 < uVar8) {
          uVar8 = *(uint2 *)(iRam000000011cc3c710 + 0x4bda);
          if (uVar8 < 10) {
            func_0x00011ca370a4(iRam000000011cc3c710 + 0x454,puRam000000011cc3c770 + (uint8)(uint4)uVar8 * 9 + 1,0x12)
            ;
            func_0x00011ccd80a0(xRam000000011cc3c778,2);
            func_0x00011cc2b470(0x38,0,xRam000000011cc3c780);
            return;
          }
          if (uVar8 != 10) {
            return;
          }
          if (*puRam000000011cc3c770 < 10) {
            func_0x00011ccd80a0(xRam000000011cc3c778,2);
            func_0x00011cc7b660();
            return;
          }
          goto code_r0x00011cc3c2b0;
        }
        if (uVar8 == 0x34) {
          func_0x00011cc38de0();
          return;
        }
      }
      else {
        if (uVar8 == 0x3d) {
          if (*(uint2 *)(iRam000000011cc3c710 + 0x4bda) < 10) {
            func_0x00011ca370a4(iRam000000011cc3c710 + 0x454,
                                puRam000000011cc3c770 + (uint8)*(uint2 *)(iRam000000011cc3c710 + 0x4bda) * 9 + 1,0x12)
            ;
            func_0x00011ccd80a0(xRam000000011cc3c778,2);
            func_0x00011cc2b470(0x39,0,xRam000000011cc3c780);
            return;
          }
          return;
        }
        if (0x3d < uVar8) {
code_r0x00011cc3bac4:
          func_0x00011cc39800();
          return;
        }
        if (uVar8 == 0x3b) {
          if (*(uint2 *)(iRam000000011cc3c710 + 0x4bda) < 10) {
            func_0x00011ca370a4(iRam000000011cc3c710 + 0x454,
                                puRam000000011cc3c770 + (uint8)*(uint2 *)(iRam000000011cc3c710 + 0x4bda) * 9 + 1,0x12)
            ;
            func_0x00011ccd80a0(xRam000000011cc3c778,2);
            func_0x00011cc7b820();
            return;
          }
          return;
        }
      }
      goto code_r0x00011cc3b23c;
    }
    if (uVar8 == 0x4a) {
      func_0x00011cc39d60();
      return;
    }
    if (uVar8 < 0x4b) {
      if (uVar8 == 0x44) {
        func_0x00011cc3ab30();
        return;
      }
      if (uVar8 == 0x45) goto code_r0x00011cc3bac4;
      if (uVar8 == 0x42) {
        if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 0) {
          func_0x00011ccd80a0(xRam000000011cc3c718,2);
          func_0x00011cbe2ff0();
          return;
        }
        if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 1) {
          func_0x00011ccd80a0(xRam000000011cc3c718,2);
          func_0x00011cbb83d0(0x27,xRam000000011cc3c7b0);
          return;
        }
        return;
      }
      goto code_r0x00011cc3b23c;
    }
    if (uVar8 == 0x54) {
      func_0x00011cc39410();
      return;
    }
    if (uVar8 < 0x55) {
      if (uVar8 == 0x53) {
        func_0x00011d013fe0(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bda));
        func_0x00011d28f910();
        xVar14 = func_0x00011d06f230();
        func_0x00011cf8ceb0(xVar14,0);
        func_0x00011cc386a0(0x54,0,xRam000000011cc3c768);
        return;
      }
      goto code_r0x00011cc3b23c;
    }
    if (uVar8 == 0x55) {
      if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 0) {
        func_0x00011cbe35b0();
        func_0x00011cbe3380(0,0);
        func_0x00011d035800();
        return;
      }
      if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 1) {
        func_0x00011cbe35b0();
        func_0x00011cbe3380(1,0);
        func_0x00011d035800();
        return;
      }
    }
    else {
      if (uVar8 != 0x56) goto code_r0x00011cc3b23c;
      if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 0) {
        func_0x00011ccd80a0(xRam000000011cc3c730,2);
        func_0x00011cc1b4d0(0);
        func_0x00011d035800();
        return;
      }
      if (*(int2 *)(iRam000000011cc3c710 + 0x4bda) == 1) {
        func_0x00011ccd80a0(xRam000000011cc3c730,2);
        func_0x00011cc1b4d0(1);
      }
    }
    goto code_r0x00011cc3af88;
  }
  uVar8 = func_0x00011cb8e9b0();
  iVar5 = iRam000000011cc3c710;
  if (uVar8 == 0x1167) {
    func_0x00011cc37b10();
  }
  else if (uVar8 < 0x1168) {
    if (uVar8 == 0x45) {
code_r0x00011cc3b220:
      func_0x00011cc39800();
    }
    else if (uVar8 < 0x46) {
      if (uVar8 == 0x3e) goto code_r0x00011cc3b220;
      if (uVar8 == 0x44) {
        func_0x00011cc3ab30();
      }
      else if (uVar8 == 0x35) {
        func_0x00011cc39570();
      }
    }
    else if (uVar8 == 0x54) {
      func_0x00011cc39410();
    }
    else if (uVar8 == 0x1153) {
      func_0x00011cc39ba0();
    }
    else if (uVar8 == 0x4a) {
      func_0x00011cc39d60();
    }
  }
  else if (uVar8 == 0x70c0) {
    func_0x00011cc39b00();
  }
  else if (uVar8 < 0x70c1) {
    if (uVar8 == 0x7087) {
      uVar8 = *(uint2 *)(iVar4 + 0x4bda);
      if (uVar8 == 5) {
        if (*(uint2 *)(iVar4 + 0x4bdc) != (*(uint1 *)(iVar4 + 0x632a) >> 4 & 1)) {
          func_0x00011ccd80a0(xRam000000011cc3c730,2);
          if (*(int2 *)(iVar4 + 0x4bdc) == 1) {
            iVar12 = func_0x00011cd101a0();
            if (iVar12 == 1) {
              *(uint1 *)(iRam000000011cc3c758 + 0x104f6) = *(uint1 *)(iRam000000011cc3c758 + 0x104f6) | 0x10;
              iVar4 = iRam000000011cc3c710;
              *(uint1 *)(iRam000000011cc3c710 + 0x632a) = *(uint1 *)(iRam000000011cc3c710 + 0x632a) | 0x10;
              func_0x00011cfc16c0();
              xVar7 = func_0x00011d01e1c0();
              *(xunknown1 *)(iVar4 + 0x6c08) = xVar7;
              xVar7 = func_0x00011cf923a0();
              *(xunknown1 *)(iVar4 + 0x1cb3) = xVar7;
              xVar7 = func_0x00011d0096a0();
              *(xunknown1 *)(iVar4 + 0x6484) = xVar7;
              xVar7 = func_0x00011d04ef20();
              *(xunknown1 *)(iVar4 + 0x1587) = xVar7;
              func_0x00011cf5ecf0();
              func_0x00011cdd5cb0(1);
            }
            else {
              iVar12 = func_0x00011cd101a0();
              if (iVar12 == 0) {
                *(uint1 *)(iRam000000011cc3c758 + 0x104f6) = *(uint1 *)(iRam000000011cc3c758 + 0x104f6) | 0x10;
                iVar4 = iRam000000011cc3c710;
                *(uint1 *)(iRam000000011cc3c710 + 0x632a) = *(uint1 *)(iRam000000011cc3c710 + 0x632a) | 0x10;
                func_0x00011cfc16c0();
                xVar7 = func_0x00011d01e1c0();
                *(xunknown1 *)(iVar4 + 0x6c08) = xVar7;
                xVar7 = func_0x00011cf923a0();
                *(xunknown1 *)(iVar4 + 0x1cb3) = xVar7;
                xVar7 = func_0x00011d0096a0();
                *(xunknown1 *)(iVar4 + 0x6484) = xVar7;
                xVar7 = func_0x00011d04ef20();
                *(xunknown1 *)(iVar4 + 0x1587) = xVar7;
                func_0x00011cf5e030(1);
              }
              else {
                func_0x00011cbb4aa0(xRam000000011cc3c858);
              }
            }
          }
          else {
            func_0x00011d030920(0);
            cVar6 = func_0x00011cf5df90();
            if (cVar6 == '\0') {
              iVar12 = func_0x00011cd101a0();
              if ((iVar12 == 1) || (cVar6 = func_0x00011cdd4e90(), cVar6 == '\0')) {
                func_0x00011cb95390(0x1e);
                func_0x00011cc3a750();
              }
              else {
                func_0x00011cbb4aa0(xRam000000011cc3c860);
              }
            }
            else {
              func_0x00011cbb4b10(xRam000000011cc3c860,1);
            }
          }
        }
      }
      else if (uVar8 < 6) {
        if (uVar8 == 0) {
          if (*(int2 *)(iVar4 + 0x4bdc) == 0) {
            if (*(char *)(iRam000000011cc3c710 + 0x6c07) != '\0') {
              func_0x00011ccd80a0(xRam000000011cc3c730,2);
              cVar6 = func_0x00011cf5df90();
              if ((cVar6 == '\0') || (cVar6 = func_0x00011cf5f130(0), cVar6 == '\0')) {
                cVar6 = func_0x00011d09c230();
                if (((cVar6 == '\0') ||
                    ((cVar6 = func_0x00011cb87e70(), cVar6 == '\0' && (cVar6 = func_0x00011cb87ec0(), cVar6 == '\0')))
                    ) && ((cVar6 = func_0x00011cdd4e90(), cVar6 == '\0' ||
                          (iVar12 = func_0x00011cd101a0(), iVar12 == 1)))) {
                  func_0x00011cb95390(0x1e);
                  func_0x00011cc3a420();
                }
                else {
                  func_0x00011cbb4aa0(xRam000000011cc3c838);
                }
              }
              else {
                func_0x00011cbb4b10(xRam000000011cc3c838,0);
              }
            }
          }
          else {
            cVar6 = func_0x00011cdd4b70();
            if (cVar6 == '\0') {
              *pxRam000000011cc3c840 = 0;
              func_0x00011cb8eda0(1);
              *pxRam000000011cc3c848 = 1;
              *pxRam000000011cc3c850 = *(xunknown2 *)(iRam000000011cc3c710 + 0x4bdc);
              iVar12 = func_0x00011cf5d6a0();
              if (iVar12 == 0) {
                func_0x00011cf5fb20(1);
              }
            }
            else {
              func_0x00011cc39e20(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bdc));
            }
          }
        }
        else if (uVar8 == 2) {
          func_0x00011d028840(*(xunknown2 *)(iRam000000011cc3c710 + 0x4bdc));
          func_0x00011cb54a90();
        }
      }
      else if (uVar8 == 6) {
        uVar2 = *(uint1 *)(iVar4 + 0x4bdc) & 1;
        *(uint1 *)(iRam000000011cc3c758 + 0x104f6) =
             *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 0xc0 |
             *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 0x1f | (uint1)(uVar2 << 5);
        *(uint1 *)(iVar4 + 0x632a) =
             *(uint1 *)(iVar4 + 0x632a) & 0xc0 | *(uint1 *)(iVar4 + 0x632a) & 0x1f | (uint1)(uVar2 << 5);
        func_0x00011cf5dda0();
      }
      else {
code_r0x00011cc3ad40:
        if (uVar8 == 7) {
          uVar2 = *(uint1 *)(iRam000000011cc3c710 + 0x4bdc) & 1;
          *(uint1 *)(iRam000000011cc3c758 + 0x104f6) =
               *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 0x80 |
               *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 0x3f | (uint1)(uVar2 << 6);
          *(uint1 *)(iVar5 + 0x632a) =
               *(uint1 *)(iVar5 + 0x632a) & 0x80 | *(uint1 *)(iVar5 + 0x632a) & 0x3f | (uint1)(uVar2 << 6);
          func_0x00011cf5dc50();
        }
      }
code_r0x00011cc3ad84:
      func_0x00011d035920(1);
      func_0x00011d035800();
    }
    else if (uVar8 == 0x70bb) {
      func_0x00011cc399d0();
    }
    else if (uVar8 == 0x30aa) {
      func_0x00011cc392a0();
    }
  }
  else if (uVar8 == 0x70e0) {
    func_0x00011cc37bb0();
  }
  else if (uVar8 < 0x70e1) {
    if (uVar8 == 0x70df) {
      func_0x00011cc3a130();
    }
  }
  else if (uVar8 == 0x70ec) {
    func_0x00011cc39660();
  }
  else if (uVar8 == 0x7108) {
    uVar8 = *(uint2 *)(iVar4 + 0x4bda);
    if (uVar8 != 2) goto code_r0x00011cc3ad40;
    uVar2 = *(uint1 *)(iRam000000011cc3c710 + 0x4bdc) & 1;
    *(uint1 *)(iRam000000011cc3c758 + 0x104f6) =
         *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 0xf8 |
         *(uint1 *)(iRam000000011cc3c758 + 0x104f6) & 3 | (uint1)(uVar2 << 2);
    *(uint1 *)(iVar5 + 0x632a) =
         *(uint1 *)(iVar5 + 0x632a) & 0xf8 | *(uint1 *)(iVar5 + 0x632a) & 3 | (uint1)(uVar2 << 2);
    func_0x00011cb54d80();
    goto code_r0x00011cc3ad84;
  }
  cVar6 = func_0x00011ccd8060();
  if (cVar6 == '\0') {
    return;
  }
code_r0x00011cc3af88:
  func_0x00011d035800();
  return;
}
