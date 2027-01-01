
int4 F_1060970(uint8 param_1,uint4 *param_2,xunknown4 *param_3)

{
  int8 iVar1;
  int8 iVar2;
  xunknown4 xVar3;
  uint4 uVar4;
  xunknown8 *pxVar5;
  int4 iVar6;
  code *pcVar7;
  uint4 *puVar8;
  int4 iVar9;
  xunknown8 xVar10;
  
  if (param_2 == (uint4 *)0x0 && param_3 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da97068 >> 3 & 1) != 0) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011da97070);
    }
    return 0x6000001;
  }
  param_1 = param_1 & 0xffffffff;
  iVar6 = func_0x00011da8f3b0();
  if (iVar6 != 0) {
    return 0x6000001;
  }
  iVar6 = func_0x00011da9c380(param_1,param_2,param_3);
  iVar2 = iRam000000011da97078;
  if (iVar6 != 0) {
    return iVar6;
  }
  iVar1 = iRam000000011da97078 + param_1 * 0x4000;
  xVar3 = *(xunknown4 *)(iVar1 + 0x1224);
  *(xunknown4 *)(iVar1 + 0x1224) = 0;
  iVar6 = func_0x00011da9c5a0(param_1,param_2,param_3);
  *(xunknown4 *)(iVar1 + 0x1224) = xVar3;
  if (iVar6 == 0x20) {
    return 0;
  }
  xVar3 = *(xunknown4 *)(iVar1 + 0x1224);
  *(xunknown4 *)(iVar1 + 0x1224) = 0;
  if ((param_2 != (uint4 *)0x0) && ((*(uint4 *)(iVar1 + 0x1200) & 3) == 2)) {
    puVar8 = param_2 + 0xf;
    iVar9 = 0;
    *(uint4 *)(iVar1 + 0x1200) =
         *(uint4 *)(iVar1 + 0x1200) & 0xffffffe0 | *(uint4 *)(iVar1 + 0x1200) & 0xf | (*param_2 & 1) << 4;
    *(uint4 *)(iVar1 + 0x1204) = param_2[1];
    *(uint4 *)(iVar1 + 0x1208) = param_2[2];
    *(uint4 *)(iVar1 + 0x1220) = param_2[3] & 1;
    *(uint4 *)(iVar1 + 0x1300) = param_2[4];
    *(uint4 *)(iVar1 + 0x1304) = (uint1)param_2[5] & 1;
    *(uint4 *)(iVar1 + 0x1308) = param_2[6];
    *(uint4 *)(iVar1 + 0x130c) = (uint4)(uint2)param_2[7];
    *(uint4 *)(iVar1 + 0x1310) = param_2[8];
    *(uint4 *)(iVar1 + 0x1314) = (uint4)(uint2)param_2[9];
    *(uint4 *)(iVar1 + 0x1318) = param_2[10];
    *(uint4 *)(iVar1 + 0x131c) = (uint4)(uint2)param_2[0xb];
    *(uint4 *)(iVar1 + 0x1320) = (uint4)*(uint1 *)((int8)param_2 + 0x2e);
    *(uint4 *)(iVar1 + 0x1324) = (uint4)*(uint1 *)((int8)param_2 + 0x2f);
    *(uint4 *)(iVar1 + 0x1328) = (uint4)(uint2)param_2[0xc];
    *(uint4 *)(iVar1 + 0x132c) = (uint4)*(uint2 *)((int8)param_2 + 0x32);
    *(uint4 *)(iVar1 + 0x1330) = (uint1)param_2[0xd] & 1;
    *(uint4 *)(iVar1 + 0x1338) = *(uint1 *)((int8)param_2 + 0x35) & 1;
    *(uint4 *)(iVar1 + 0x1400) = param_2[0xe];
    do {
      iVar1 = param_1 * 0x1000 + (int8)iVar9;
      iVar9 = iVar9 + 1;
      *(uint4 *)(iVar2 + (iVar1 + 0x558) * 4) = *puVar8;
      *(uint4 *)(iVar2 + (iVar1 + 0x55c) * 4) = puVar8[4];
      *(uint4 *)(iVar2 + (iVar1 + 0x560) * 4) = puVar8[8];
      puVar8 = puVar8 + 1;
    } while (iVar9 != 4);
  }
  if (param_3 == (xunknown4 *)0x0) {
code_r0x00011da96c38:
    func_0x00011da9c4d0(param_1,param_2,param_3);
    *(xunknown4 *)(iRam000000011da97078 + param_1 * 0x4000 + 0x1224) = xVar3;
    return iVar6;
  }
  iVar2 = iRam000000011da97078 + param_1 * 0x4000;
  *(xunknown4 *)(iVar2 + 0x120c) = *param_3;
  *(xunknown4 *)(iVar2 + 0x1210) = param_3[1];
  *(uint4 *)(iVar2 + 0x1340) = *(uint4 *)(iVar2 + 0x1340) & 0xffffc000 | *(uint2 *)(param_3 + 2) & 0x3fff;
  *(xunknown4 *)(iVar2 + 0x1410) = param_3[3];
  *(xunknown4 *)(iVar2 + 0x1414) = param_3[4];
  *(xunknown4 *)(iVar2 + 0x1420) = param_3[5];
  *(xunknown4 *)(iVar2 + 0x1424) = param_3[6];
  iVar6 = func_0x00011da94ac0(param_1,param_3[7]);
  if (iVar6 == 0) {
    iVar6 = F_105ECA0(param_1,param_3 + 8,0x10);
    if (iVar6 == 0) {
      iVar6 = func_0x00011da94e90(param_1,param_3 + 0x18);
      if (iVar6 == 0) {
        *(uint4 *)(iVar2 + 0x148c) = *(uint1 *)(param_3 + 0x19) & 1 | (*(uint1 *)((int8)param_3 + 0x65) & 1) << 4;
        iVar6 = func_0x00011da95110(param_1,1,param_3 + 0x1a);
        if (iVar6 == 0) {
          iVar6 = func_0x00011da953b0(param_1,param_3 + 0x20);
          if (iVar6 == 0) {
            *(uint4 *)(iVar2 + 0x14e8) = (uint4)*(uint2 *)(param_3 + 0x29);
            iVar6 = func_0x00011da95a30(param_1,param_3 + 0x2a);
            if (iVar6 == 0) {
              *(xunknown4 *)(iVar2 + 0x1500) = param_3[0x2d];
              *(xunknown4 *)(iVar2 + 0x1504) = param_3[0x2e];
              iVar6 = func_0x00011da95110(param_1,0,param_3 + 0x30);
              if (iVar6 == 0) {
                if (*(uint1 *)(param_3 + 0x36) < 2) {
                  *(uint4 *)(iVar2 + 0x1530) =
                       *(uint4 *)(iVar2 + 0x1530) & 0xfffffffe | *(uint1 *)(param_3 + 0x36) & 1;
                }
                else {
                  if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                    return 0x6000001;
                  }
                  iVar6 = func_0x00011da91a40();
                  if (iVar6 != 0) {
                    if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                      return iVar6;
                    }
                    pcVar7 = (code *)func_0x00011ca368dc();
                    if (pcVar7 == (code *)0x0) {
                      return iVar6;
                    }
                    xVar10 = 0xa80;
                    goto code_r0x00011da96ca8;
                  }
                }
                pxVar5 = pxRam000000011da97068;
                if (*(uint1 *)((int8)param_3 + 0xd9) < 2) {
                  iVar2 = iRam000000011da97078 + param_1 * 0x4000;
                  uVar4 = *(uint4 *)(iVar2 + 0x1530);
                  *(uint4 *)(iVar2 + 0x1530) =
                       uVar4 & 0xfffffe00 | uVar4 & 0xff | (*(uint1 *)((int8)param_3 + 0xd9) & 1) << 8;
                }
                else {
                  if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                    return 0x6000001;
                  }
                  iVar6 = func_0x00011da91a40();
                  if (iVar6 != 0) {
                    if ((*(uint2 *)*pxVar5 >> 2 & 1) == 0) {
                      return iVar6;
                    }
                    pcVar7 = (code *)func_0x00011ca368dc();
                    if (pcVar7 == (code *)0x0) {
                      return iVar6;
                    }
                    xVar10 = 0xa85;
                    goto code_r0x00011da96ca8;
                  }
                }
                iVar2 = iRam000000011da97078 + param_1 * 0x4000;
                *(uint8 *)(iVar2 + 0x1540) = (uint8)*(unkuint6 *)((int8)param_3 + 0xda);
                iVar6 = func_0x00011da94fa0(param_1,param_3 + 0x38);
                if (iVar6 == 0) {
                  *(xunknown4 *)(iVar2 + 0x155c) = param_3[0x3a];
                  iVar6 = func_0x00011da95b90(param_1,param_3 + 0x3b);
                  if (iVar6 == 0) {
                    *(xunknown4 *)(iVar2 + 0x1620) = param_3[0x43];
                    iVar6 = func_0x00011da96470(param_1,0x20,param_3 + 0x44);
                    if (iVar6 == 0) {
                      iVar6 = func_0x00011da96800(param_1,0x40,param_3 + 0xc6);
                      if (iVar6 == 0) {
                        iVar6 = 0;
                        *(xunknown4 *)(iVar2 + 0x1b30) = param_3[0x10c];
                        func_0x00011ca370a4(iRam000000011da97098 + param_1 * 0x90,param_3 + 0x10e);
                        goto code_r0x00011da96c38;
                      }
                      if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                        return iVar6;
                      }
                      pcVar7 = (code *)func_0x00011ca368dc();
                      if (pcVar7 == (code *)0x0) {
                        return iVar6;
                      }
                      xVar10 = 0xab5;
                    }
                    else {
                      if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                        return iVar6;
                      }
                      pcVar7 = (code *)func_0x00011ca368dc();
                      if (pcVar7 == (code *)0x0) {
                        return iVar6;
                      }
                      xVar10 = 0xaad;
                    }
                  }
                  else {
                    if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                      return iVar6;
                    }
                    pcVar7 = (code *)func_0x00011ca368dc();
                    if (pcVar7 == (code *)0x0) {
                      return iVar6;
                    }
                    xVar10 = 0xaa3;
                  }
                }
                else {
                  if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                    return iVar6;
                  }
                  pcVar7 = (code *)func_0x00011ca368dc();
                  if (pcVar7 == (code *)0x0) {
                    return iVar6;
                  }
                  xVar10 = 0xa98;
                }
              }
              else {
                if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                  return iVar6;
                }
                pcVar7 = (code *)func_0x00011ca368dc();
                if (pcVar7 == (code *)0x0) {
                  return iVar6;
                }
                xVar10 = 0xa79;
              }
            }
            else {
              if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
                return iVar6;
              }
              pcVar7 = (code *)func_0x00011ca368dc();
              if (pcVar7 == (code *)0x0) {
                return iVar6;
              }
              xVar10 = 0xa6e;
            }
          }
          else {
            if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
              return iVar6;
            }
            pcVar7 = (code *)func_0x00011ca368dc();
            if (pcVar7 == (code *)0x0) {
              return iVar6;
            }
            xVar10 = 0xa5e;
          }
        }
        else {
          if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
            return iVar6;
          }
          pcVar7 = (code *)func_0x00011ca368dc();
          if (pcVar7 == (code *)0x0) {
            return iVar6;
          }
          xVar10 = 0xa57;
        }
      }
      else {
        if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
          return iVar6;
        }
        pcVar7 = (code *)func_0x00011ca368dc();
        if (pcVar7 == (code *)0x0) {
          return iVar6;
        }
        xVar10 = 0xa45;
      }
    }
    else {
      if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
        return iVar6;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return iVar6;
      }
      xVar10 = 0xa3e;
    }
  }
  else {
    if ((*(uint2 *)*pxRam000000011da97068 >> 2 & 1) == 0) {
      return iVar6;
    }
    pcVar7 = (code *)func_0x00011ca368dc();
    if (pcVar7 == (code *)0x0) {
      return iVar6;
    }
    xVar10 = 0xa37;
  }
code_r0x00011da96ca8:
  (*pcVar7)(xRam000000011da97090,xVar10,xRam000000011da97088,xRam000000011da97080);
  return iVar6;
}
