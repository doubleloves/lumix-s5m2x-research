
char F_187650(uint4 *param_1,uint2 *param_2)

{
  uint2 *puVar1;
  uint4 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  int4 iVar5;
  xunknown2 xVar6;
  uint4 uVar7;
  bool bVar8;
  char cVar9;
  char cVar10;
  char cVar11;
  uint2 uVar12;
  int2 iVar13;
  uint4 uVar14;
  int4 iVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint4 uVar18;
  int4 iVar19;
  xunknown4 xVar20;
  uint4 uVar21;
  uint2 *puVar22;
  int8 iVar23;
  uint4 uVar24;
  uint2 *puVar25;
  uint2 *puVar26;
  uint2 *puVar27;
  uint2 *puVar28;
  xunknown1 xStack_3c;
  xunknown1 xStack_38;
  xunknown4 xStack_34;
  uint4 uStack_30;
  uint4 uStack_2c;
  char cStack_11;
  xunknown4 xStack_10;
  uint4 uStack_c;
  xunknown4 xStack_8;
  uint2 uStack_4;
  uint2 uStack_2;
  
  cStack_11 = '\0';
  xStack_10 = *param_1;
  cVar9 = func_0x00011ef4aa40();
  if (cVar9 == '\x01') {
    xStack_34 = func_0x00011ef4aad0();
    xStack_3c = func_0x00011eef6bc0();
    xStack_38 = func_0x00011ef4a9d0();
    func_0x00011ef4aa60(0);
    func_0x00011eef6840(0);
    func_0x00011ef4a990(1);
    func_0x00011eef9650(0);
  }
  else {
    xStack_3c = 0;
    xStack_38 = 1;
    xStack_34 = 0;
  }
  cVar9 = func_0x00011ef3c0a0(&xStack_10);
  if (cVar9 == '\0') {
    return '\x03';
  }
  puVar22 = (uint2 *)func_0x00011ef42910((xunknown2)xStack_10,xStack_10._2_2_,&cStack_11);
  uVar7 = xStack_10;
  cVar10 = cStack_11;
  if (cStack_11 != '\0') {
    xVar6 = (xunknown2)xStack_10;
    uVar4 = xStack_10._2_2_;
    uStack_c = xStack_10;
    iVar23 = func_0x00011eea3360();
    cVar11 = '\0';
    puVar28 = *(uint2 **)(iVar23 + 0x4d90);
code_r0x00011ef3d788:
    uVar12 = *puVar28;
    if (uVar12 != 0xffff) {
      puVar27 = puVar22;
code_r0x00011ef3d7b8:
      if (puVar27[1] == uVar12) {
        uVar17 = uVar7 & 0xffff;
        uVar14 = (uint4)uVar4;
        if (*(int4 *)puVar27 == 0x17110011) {
          uStack_c = uVar7;
          iVar13 = func_0x00011ef3c190(uVar7,param_2,puVar27);
          if (iVar13 == 2) {
code_r0x00011ef3d7fc:
            if (cVar11 != -2) goto code_r0x00011ef3d9e0;
            goto code_r0x00011ef3d808;
          }
        }
        else {
          if (*(int4 *)puVar27 != 0x170f0011) {
            uVar12 = *puVar27;
            *param_2 = uVar12;
            param_2[1] = puVar27[1];
            uVar21 = *(uint4 *)(puVar27 + 2);
            *(uint4 *)(param_2 + 2) = uVar21;
            uVar3 = puVar27[1];
            uVar18 = uVar7 & 0xffff;
            if (uVar3 == 0x1033) {
code_r0x00011ef3da40:
              iVar23 = func_0x00011eea3360();
              xStack_8 = func_0x00011eec92f0(0,*(uint2 *)(iVar23 + 0x591a) >> 7 & 3,0);
              uVar14 = func_0x00011eef9de0();
              uVar17 = func_0x00011eef9da0();
              uStack_30 = (-8 - (xStack_8 & 0xffff)) + ((uVar14 & 0xffff) - (uVar17 & 0xffff)) & 0xffff;
              uVar14 = func_0x00011eef9e60();
              uVar17 = func_0x00011eef9e20();
              uStack_2c = (-0x7c - (xStack_8 >> 0x10)) + ((uVar14 & 0xffff) - (uVar17 & 0xffff));
              uVar14 = func_0x00011eef9da0();
              uVar17 = func_0x00011eef9e20();
              iVar23 = func_0x00011eea3360();
              if (*(char *)(iVar23 + 0x590d) < '\0') {
                uVar21 = func_0x00011ef44150(1);
                uStack_30 = uStack_30 - (uVar21 & 0xffff) & 0xffff;
              }
              iVar23 = func_0x00011eea3360();
              bVar8 = (*(uint2 *)(iVar23 + 0x591a) & 0x180) == 0x80;
              iVar19 = 0xaf;
              if (bVar8) {
                iVar19 = 0x9f;
              }
              iVar15 = 0xca;
              if (bVar8) {
                iVar15 = 0xfc;
              }
              uVar21 = 0;
              if (uStack_30 != 0) {
                uVar21 = (int4)((uVar18 - ((uVar14 & 0xffff) + 4 & 0xffff)) * iVar15) / (int4)uStack_30;
              }
              iVar15 = (uint4)uVar4 - ((uVar17 & 0xffff) + 0x32 & 0xffff);
            }
            else {
              uVar16 = (uint4)uVar3;
              if (0x1033 < uVar3) {
                if (0x1174 < uVar3) {
                  if (uVar16 == 0x1500) {
                    uVar17 = func_0x00011eef9e20();
                    uVar17 = (uVar17 & 0xffff) + 0x18c & 0xffff;
                    puVar25 = puRam000000011ef3e420;
                    uVar21 = uVar17;
                    goto code_r0x00011ef3dc84;
                  }
                  if (uVar16 < 0x1501) {
                    if (3 < uVar16 - 0x11aa) goto code_r0x00011ef3d910;
code_r0x00011ef3de54:
                    xVar20 = func_0x00011eebc680();
                    iVar23 = func_0x00011eea3360();
                    func_0x00011eed89f0(*(xunknown1 *)(iVar23 + 0x1a18f),xVar20,&xStack_8);
                    uVar21 = (uint4)xStack_8._2_2_ - (xStack_8 & 0xffff) & 0xffff;
                    uVar2 = (uint4)uStack_2 - (uint4)uStack_4 & 0xffff;
                    uVar16 = 0;
                    if (uVar2 != 0 && uVar21 != 0) {
                      uVar16 = uStack_4 + 2;
                      uVar24 = uVar16 & 0xffff;
                      if (uVar17 != uVar16 && uVar16 <= uVar18) {
                        uVar24 = uVar17;
                      }
                      if (uStack_2 <= uVar24) {
                        uVar24 = (uint4)uStack_2;
                      }
                      uVar17 = (xStack_8 & 0xffff) + 2;
                      uVar18 = uVar17 & 0xffff;
                      if (uVar17 < uVar14) {
                        uVar18 = uVar14;
                      }
                      if (xStack_8._2_2_ <= uVar18) {
                        uVar18 = (uint4)xStack_8._2_2_;
                      }
                      iVar19 = 0;
                      if (uVar21 != 0) {
                        iVar19 = (int4)(((uVar18 - (xStack_8 & 0xffff)) + -2) * 0xf0) / (int4)uVar21;
                      }
                      uVar14 = 0;
                      if (uVar2 != 0) {
                        uVar14 = (int4)(((uVar24 - uStack_4) + -2) * 0x140) / (int4)uVar2;
                      }
                      uVar16 = (uVar14 & 0xffff) + iVar19 * 0x10000;
                    }
                  }
                  else {
                    if (uVar3 != 0x1731) goto code_r0x00011ef3d910;
                    uVar16 = func_0x00011eff5610(xVar6);
                    uVar16 = uVar16 & 0xffff;
                  }
                  goto code_r0x00011ef3d90c;
                }
                if (0x1172 < uVar3) {
code_r0x00011ef3de30:
                  if (uVar21 == 0xffff) {
                    param_2[1] = 0;
                  }
                  goto code_r0x00011ef3d910;
                }
                if (uVar16 != 0x10a2) {
                  if (0x10a2 < uVar16) {
                    if (uVar3 == 0x10f1) {
                      uVar16 = 0xffffffff;
                      if ((uVar21 != 0xffffffff) && (uVar16 = 0xffff, uVar21 != 0)) {
                        uVar16 = uVar21 - (uVar21 >> 0x10) & 0xffff;
                        iVar23 = func_0x00011eea3360();
                        if (*(int4 *)(iVar23 + 0x4210) - 2U < 2) {
                          uVar16 = uVar16 * 0x10001 + (param_2[3] - uVar14) * 0x10000;
                        }
                        else {
                          uVar16 = uVar16 + (uVar17 - param_2[3]) * 0x10000;
                        }
                      }
                    }
                    else {
                      if (uVar3 != 0x1140) goto code_r0x00011ef3d910;
                      uVar16 = 0xffffffff;
                      if ((uVar21 != 0xffffffff) && (uVar16 = 0xffff, uVar21 != 0)) {
                        uVar16 = (uVar21 - (uVar21 >> 0x10) & 0xffff) + (uVar18 - (uVar21 >> 0x10)) * 0x10000;
                      }
                    }
                    goto code_r0x00011ef3d90c;
                  }
                  if (uVar3 != 0x1062) goto code_r0x00011ef3d910;
                }
code_r0x00011ef3df1c:
                uVar14 = uVar21 >> 0x10;
                iVar19 = uVar4 - uVar14;
                if (uVar12 == 0xc3) {
                  iVar19 = uVar18 - uVar14;
                }
                *(uint4 *)(param_2 + 2) = iVar19 * 0x10000 + (uVar21 - uVar14 & 0xffff);
                goto code_r0x00011ef3d910;
              }
              if (uVar3 != 0x102b) {
                if (uVar3 < 0x102c) {
                  if (0x1017 < uVar3) {
                    if (uVar3 == 0x101a) goto code_r0x00011ef3df1c;
                    goto code_r0x00011ef3d910;
                  }
                  if (uVar3 < 0x1016) {
                    if (uVar3 == 0x1001) goto code_r0x00011ef3de30;
                    goto code_r0x00011ef3d910;
                  }
                  goto code_r0x00011ef3df1c;
                }
                if (uVar16 != 0x1030) {
                  if ((0x1030 < uVar3) || (uVar16 == 0x102c)) goto code_r0x00011ef3de54;
                  if (uVar3 == 0x102d) goto code_r0x00011ef3da40;
                  goto code_r0x00011ef3d910;
                }
              }
              uVar21 = func_0x00011eef9de0();
              uVar18 = func_0x00011eef9da0();
              iVar19 = func_0x00011ef4aad0();
              if (iVar19 == 1) {
code_r0x00011ef3dd28:
                iVar19 = 0x84;
              }
              else {
                iVar23 = func_0x00011eea3360();
                iVar19 = 100;
                if (*(char *)(iVar23 + 0x34) != '\x01') goto code_r0x00011ef3dd28;
              }
              uStack_30 = ((uVar21 & 0xffff) - 4 & 0xffff) - ((uVar18 & 0xffff) + iVar19) & 0xffff;
              uVar21 = func_0x00011eef9e60();
              uVar18 = func_0x00011eef9e20();
              iVar19 = func_0x00011ef4aad0();
              if (iVar19 == 1) {
code_r0x00011ef3dd84:
                iVar19 = 0x84;
              }
              else {
                iVar23 = func_0x00011eea3360();
                iVar19 = 100;
                if (*(char *)(iVar23 + 0x34) != '\x01') goto code_r0x00011ef3dd84;
              }
              uStack_2c = ((uVar21 & 0xffff) - 0x78 & 0xffff) - ((uVar18 & 0xffff) + iVar19);
              uVar18 = func_0x00011eef9da0();
              uVar16 = func_0x00011eef9e20();
              iVar23 = func_0x00011eea3360();
              if (*(char *)(iVar23 + 0x590d) < '\0') {
                uVar21 = func_0x00011ef44150(1);
                uStack_30 = uStack_30 - (uVar21 & 0xffff) & 0xffff;
              }
              iVar19 = 0x72;
              uVar21 = 0;
              if (uStack_30 != 0) {
                uVar21 = (int4)((uVar17 - ((uVar18 & 0xffff) + 4 & 0xffff)) * 0x11c) / (int4)uStack_30;
              }
              iVar15 = uVar14 - ((uVar16 & 0xffff) + 0x32 & 0xffff);
            }
            uStack_2c = uStack_2c & 0xffff;
            iVar5 = 0;
            if (uStack_2c != 0) {
              iVar5 = (iVar15 * iVar19) / (int4)uStack_2c;
            }
            uVar16 = iVar5 * 0x10000 + (uVar21 & 0xffff);
            goto code_r0x00011ef3d90c;
          }
          uStack_c = uVar7;
          iVar13 = func_0x00011ef3c190(uVar7,param_2,puVar27);
          if (iVar13 == 1) goto code_r0x00011ef3d7fc;
        }
      }
      if (puVar22 + (uint8)(uint1)(cVar10 - 1) * 4 + 4 == puVar27 + 4) goto code_r0x00011ef3d860;
      puVar27 = puVar27 + 4;
      uVar12 = *puVar28;
      goto code_r0x00011ef3d7b8;
    }
code_r0x00011ef3d970:
    cVar9 = func_0x00011ef3d580();
    if (cVar9 != '\0') {
      cVar9 = '\0';
code_r0x00011ef3db88:
      iVar23 = func_0x00011eea3360();
      puVar27 = *(uint2 **)(iVar23 + 0x4de0);
      puVar28 = puVar27 + 0x7f0;
      do {
        uVar4 = *puVar27;
        if (uVar4 == 0xffff) goto code_r0x00011ef3d6cc;
        puVar25 = puVar22;
        if (puVar22[1] == uVar4) {
          puVar26 = puVar22;
code_r0x00011ef3dbf0:
          *param_2 = *puVar26;
          param_2[1] = puVar26[1];
          *(int4 *)(param_2 + 2) = *(int4 *)(puVar26 + 2);
          break;
        }
        while (puVar26 = puVar25 + 4, puVar26 != puVar22 + (uint8)(uint1)(cVar10 - 1) * 4 + 4) {
          puVar1 = puVar25 + 5;
          puVar25 = puVar26;
          if (*puVar1 == uVar4) goto code_r0x00011ef3dbf0;
        }
        if (puVar27 == puVar28) goto code_r0x00011ef3d6cc;
        puVar27 = puVar27 + 8;
      } while (cVar9 == '\0');
code_r0x00011ef3d9f0:
      cVar9 = '\x01';
      goto code_r0x00011ef3d6cc;
    }
  }
  cVar9 = '\0';
code_r0x00011ef3d6cc:
  cVar10 = func_0x00011ef4aa40();
  if (cVar10 == '\x01') {
    func_0x00011ef4aa60(xStack_34);
    func_0x00011eef6840(xStack_3c);
    func_0x00011ef4a990(xStack_38);
    func_0x00011eef9650(0);
    return cVar9;
  }
  return cVar9;
code_r0x00011ef3dc84:
  uVar12 = *puVar25;
  if (uVar12 == 0xffff) goto code_r0x00011ef3dc90;
  uVar18 = uVar17 - (int4)((puVar25[1] - 0x9c4) * 0x134) / 0x1d4c & 0xffff;
  if (uVar14 < uVar18 || uVar21 < uVar14) {
    uVar21 = uVar18 - 1 & 0xffff;
    puVar25 = puVar25 + 4;
    if (puRam000000011ef3e420 + 0x130 == puVar25) goto code_r0x00011ef3dc90;
    goto code_r0x00011ef3dc84;
  }
  if (uVar12 == 0x1900) {
code_r0x00011ef3e078:
    uVar16 = 0x1964;
    goto code_r0x00011ef3d90c;
  }
  if (uVar12 < 0x1901) {
    if (uVar12 == 0x1194) {
code_r0x00011ef3e144:
      uVar16 = 0x1194;
      goto code_r0x00011ef3d90c;
    }
    if (0x1194 < uVar12) {
      if (uVar12 == 0x1518) goto code_r0x00011ef3e108;
      if (uVar12 < 0x1519) {
        if (uVar12 != 0x1324) {
          if (uVar12 < 0x1325) {
            if (uVar12 == 0x125c) goto code_r0x00011ef3e144;
            if (uVar12 != 0x12c0) {
              if (uVar12 == 0x11f8) {
                uVar16 = 0x1194;
                goto code_r0x00011ef3d90c;
              }
              goto code_r0x00011ef3dc90;
            }
          }
          else if (uVar12 != 0x13ec) {
            if (uVar12 < 0x13ed) {
              if (uVar12 != 5000) goto code_r0x00011ef3dc90;
            }
            else if (uVar12 != 0x1450) {
              if (uVar12 == 0x14b4) goto code_r0x00011ef3e108;
              goto code_r0x00011ef3dc90;
            }
          }
        }
        uVar16 = 5000;
        goto code_r0x00011ef3d90c;
      }
      if (uVar12 != 0x170c) {
        if (uVar12 < 0x170d) {
          if (uVar12 != 0x15e0) {
            if (uVar12 < 0x15e1) {
              if (uVar12 == 0x157c) {
                uVar16 = 0x157c;
                goto code_r0x00011ef3d90c;
              }
              goto code_r0x00011ef3dc90;
            }
            if (uVar12 != 0x1644) {
              if (uVar12 == 0x16a8) goto code_r0x00011ef3e0c8;
              goto code_r0x00011ef3dc90;
            }
          }
code_r0x00011ef3e108:
          uVar16 = 0x157c;
          goto code_r0x00011ef3d90c;
        }
        if (uVar12 != 0x17d4) {
          if (uVar12 < 0x17d5) {
            if (uVar12 == 6000) {
              uVar16 = 6000;
              goto code_r0x00011ef3d90c;
            }
            goto code_r0x00011ef3dc90;
          }
          if (uVar12 != 0x1838) {
            if (uVar12 == 0x189c) goto code_r0x00011ef3e078;
            goto code_r0x00011ef3dc90;
          }
        }
      }
code_r0x00011ef3e0c8:
      uVar16 = 6000;
      goto code_r0x00011ef3d90c;
    }
    if (uVar12 == 0xe10) goto code_r0x00011ef3dfa0;
    if (0xe10 < uVar12) {
      if (uVar12 != 4000) {
        if (uVar12 < 0xfa1) {
          if ((uVar12 != 0xed8) && (uVar12 != 0xf3c)) {
            if (uVar12 == 0xe74) {
              uVar16 = 0xdac;
              goto code_r0x00011ef3d90c;
            }
            goto code_r0x00011ef3dc90;
          }
        }
        else if (uVar12 != 0x1068) {
          if (0x1068 < uVar12) {
            if ((uVar12 == 0x10cc) || (uVar12 == 0x1130)) goto code_r0x00011ef3e144;
            goto code_r0x00011ef3dc90;
          }
          if (uVar12 != 0x1004) goto code_r0x00011ef3dc90;
        }
      }
      uVar16 = 4000;
      goto code_r0x00011ef3d90c;
    }
    if (uVar12 != 0xc1c) {
      if (0xc1c < uVar12) {
        if (uVar12 != 0xce4) {
          if (uVar12 < 0xce5) {
            if (uVar12 == 0xc80) goto code_r0x00011ef3e194;
            goto code_r0x00011ef3dc90;
          }
          if ((uVar12 != 0xd48) && (uVar12 != 0xdac)) goto code_r0x00011ef3dc90;
        }
code_r0x00011ef3dfa0:
        uVar16 = 0xdac;
        goto code_r0x00011ef3d90c;
      }
      if ((uVar12 != 0xb54) && (uVar12 != 3000)) {
        if (uVar12 == 0xaf0) {
          uVar16 = 3000;
          goto code_r0x00011ef3d90c;
        }
        goto code_r0x00011ef3dc90;
      }
    }
code_r0x00011ef3e194:
    uVar16 = 3000;
    goto code_r0x00011ef3d90c;
  }
  if (uVar12 == 0x2008) {
code_r0x00011ef3e224:
    uVar16 = 8000;
    goto code_r0x00011ef3d90c;
  }
  if (0x2008 < uVar12) {
    if (uVar12 == 0x238c) goto code_r0x00011ef3e184;
    if (0x238c < uVar12) {
      if (uVar12 != 0x2580) {
        if (0x2580 < uVar12) {
          if (uVar12 != 0x2648) {
            if (uVar12 < 0x2649) {
              if (uVar12 == 0x25e4) goto code_r0x00011ef3e2e0;
              goto code_r0x00011ef3dc90;
            }
            if ((uVar12 != 0x26ac) && (uVar12 != 10000)) {
              uVar16 = 0x9c4;
              goto code_r0x00011ef3d90c;
            }
          }
          uVar16 = 10000;
          goto code_r0x00011ef3d90c;
        }
        if (uVar12 != 0x2454) {
          if (uVar12 < 0x2455) {
            if (uVar12 == 0x23f0) {
              uVar16 = 9000;
              goto code_r0x00011ef3d90c;
            }
            goto code_r0x00011ef3dc90;
          }
          if ((uVar12 != 0x24b8) && (uVar12 != 0x251c)) {
            uVar16 = 0x9c4;
            goto code_r0x00011ef3d90c;
          }
        }
      }
code_r0x00011ef3e2e0:
      uVar16 = 0x251c;
      goto code_r0x00011ef3d90c;
    }
    if (uVar12 != 0x2198) {
      if (0x2198 < uVar12) {
        if (uVar12 != 0x2260) {
          if (uVar12 < 0x2261) {
            if (uVar12 == 0x21fc) goto code_r0x00011ef3e278;
            goto code_r0x00011ef3dc90;
          }
          if ((uVar12 != 0x22c4) && (uVar12 != 9000)) goto code_r0x00011ef3dc90;
        }
code_r0x00011ef3e184:
        uVar16 = 9000;
        goto code_r0x00011ef3d90c;
      }
      if ((uVar12 != 0x20d0) && (uVar12 != 0x2134)) {
        if (uVar12 == 0x206c) {
          uVar16 = 0x2134;
          goto code_r0x00011ef3d90c;
        }
        goto code_r0x00011ef3dc90;
      }
    }
code_r0x00011ef3e278:
    uVar16 = 0x2134;
    goto code_r0x00011ef3d90c;
  }
  if (uVar12 != 0x1c84) {
    if (uVar12 < 0x1c85) {
      if (uVar12 != 0x1a90) {
        if (uVar12 < 0x1a91) {
          if ((uVar12 == 0x19c8) || (uVar12 == 0x1a2c)) goto code_r0x00011ef3e078;
          if (uVar12 == 0x1964) {
            uVar16 = 0x1964;
            goto code_r0x00011ef3d90c;
          }
          goto code_r0x00011ef3dc90;
        }
        if (uVar12 != 7000) {
          if (uVar12 < 0x1b59) {
            if (uVar12 == 0x1af4) {
              uVar16 = 7000;
              goto code_r0x00011ef3d90c;
            }
            goto code_r0x00011ef3dc90;
          }
          if ((uVar12 != 0x1bbc) && (uVar12 != 0x1c20)) goto code_r0x00011ef3dc90;
        }
      }
      uVar16 = 7000;
      goto code_r0x00011ef3d90c;
    }
    if (uVar12 != 0x1e14) {
      if (0x1e14 < uVar12) {
        if (uVar12 == 0x1edc) goto code_r0x00011ef3e224;
        if (uVar12 < 0x1edd) {
          if (uVar12 == 0x1e78) {
            uVar16 = 8000;
            goto code_r0x00011ef3d90c;
          }
          goto code_r0x00011ef3dc90;
        }
        if ((uVar12 != 8000) && (uVar12 != 0x1fa4)) goto code_r0x00011ef3dc90;
        goto code_r0x00011ef3e224;
      }
      if ((uVar12 != 0x1d4c) && ((uVar12 != 0x1db0 && (uVar12 != 0x1ce8)))) goto code_r0x00011ef3dc90;
    }
  }
  uVar16 = 0x1d4c;
  goto code_r0x00011ef3d90c;
code_r0x00011ef3dc90:
  uVar16 = 0x9c4;
code_r0x00011ef3d90c:
  *(uint4 *)(param_2 + 2) = uVar16;
code_r0x00011ef3d910:
  iVar23 = func_0x00011eea3360();
  if (*(char *)(iVar23 + 0x34) == '\x01') {
    uVar12 = *puVar27;
    uVar14 = (uint4)uVar12;
    if (uVar12 < 0x54) {
      if ((uVar12 < 0x52) && (uVar12 != 5)) {
        if (uVar12 < 6) {
          if (2 < uVar14 - 1) goto code_r0x00011ef3d9e0;
        }
        else if (uVar12 != 0x11) goto code_r0x00011ef3d9e0;
      }
    }
    else if ((uVar14 < 0x1c2) || ((0x1c3 < uVar14 && (uVar14 != 0x1c5)))) goto code_r0x00011ef3d9e0;
    if (puVar27[1] != 0x1001 && puVar27[1] != 0x113b) {
      if (cVar11 == -2) goto code_r0x00011ef3d970;
      goto code_r0x00011ef3d86c;
    }
  }
code_r0x00011ef3d9e0:
  cVar9 = func_0x00011ef3d580();
  if (cVar9 != '\0') goto code_r0x00011ef3db88;
  goto code_r0x00011ef3d9f0;
code_r0x00011ef3d860:
  if (cVar11 == -2) {
    cVar9 = '\0';
code_r0x00011ef3d808:
    cVar11 = func_0x00011ef3d580();
    if (cVar11 != '\0') goto code_r0x00011ef3db88;
    goto code_r0x00011ef3d6cc;
  }
code_r0x00011ef3d86c:
  cVar11 = cVar11 + '\x01';
  puVar28 = puVar28 + 8;
  goto code_r0x00011ef3d788;
}
