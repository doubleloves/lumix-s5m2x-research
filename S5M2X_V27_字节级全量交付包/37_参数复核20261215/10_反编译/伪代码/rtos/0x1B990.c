
xunknown4 F_1B990(uint8 param_1,xunknown4 *param_2)

{
  int4 iVar1;
  code *pcVar2;
  uint4 uVar3;
  uint4 uVar4;
  xunknown1 xStack_86;
  char cStack_85;
  uint2 auStack_84 [2];
  xunknown4 xStack_80;
  uint2 uStack_7c;
  uint4 uStack_78;
  xunknown4 xStack_74;
  xunknown4 xStack_70;
  xunknown4 xStack_6c;
  char acStack_66 [2];
  xunknown2 xStack_64;
  xunknown2 xStack_62;
  xunknown2 xStack_60;
  xunknown2 xStack_5e;
  xunknown4 xStack_5c;
  xunknown8 xStack_58;
  uint4 uStack_50;
  char cStack_4c;
  xunknown8 xStack_48;
  uint4 uStack_40;
  char cStack_3c;
  xunknown8 xStack_38;
  xunknown4 xStack_30;
  xunknown2 xStack_2c;
  xunknown8 xStack_28;
  uint4 uStack_20;
  int2 iStack_1c;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown1 xStack_c;
  xunknown2 xStack_a;
  xunknown4 xStack_8;
  xunknown2 xStack_4;
  
  if (param_2 == (xunknown4 *)0x0 || 2 < (int4)param_1 - 0x49U) {
    return 1;
  }
  iVar1 = func_0x00010f93ee60(param_1,*(xunknown1 *)(param_2 + 1),0,&xStack_58);
  if (iVar1 != 0) {
    return 1;
  }
  iVar1 = func_0x00010f93ee60(param_1 & 0xffffffff,*(xunknown1 *)(param_2 + 1),1,&xStack_48);
  if (iVar1 != 0) {
    return 1;
  }
  if (uStack_50 == 0) {
    if (uStack_40 == 0) {
      return 1;
    }
    uVar4 = 0;
  }
  else {
    if (0x10000000 < uStack_50) {
      return 1;
    }
    uVar4 = 1;
    if (uStack_40 == 0) goto code_r0x00010f941a18;
  }
  if (0x10000000 < uStack_40) {
    return 1;
  }
  uVar4 = uVar4 | 2;
code_r0x00010f941a18:
  if (param_2[3] == 5) {
    if (((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00010f94ed80(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000010f942010);
      return 1;
    }
  }
  else {
    iVar1 = func_0x00010f951ea0((uint4)*(uint1 *)(param_2 + 1) | (int4)param_1 << 0x18,auStack_84,&xStack_86);
    if (iVar1 == 0) {
      xStack_74 = param_2[2];
      xStack_70 = 0;
      xStack_6c = param_2[3];
      iVar1 = func_0x00010f94ff80(4,xStack_86,0,&xStack_74);
      if ((iVar1 == 0) && (iVar1 = func_0x00010f94ff80(4,xStack_86,1,&xStack_74), iVar1 == 0)) {
        xStack_38 = 0x800000000;
        xStack_30 = 0x20000000;
        xStack_2c = (xunknown2)param_2[4];
        iVar1 = func_0x00010f9501e0(4,xStack_86,0,&xStack_38);
        if (iVar1 == 0) {
          xStack_38 = 0xc00000000;
          iVar1 = func_0x00010f9501e0(4,xStack_86,1,&xStack_38);
          if (iVar1 == 0) {
            if ((uint4)param_2[2] < 0xb) {
              uVar3 = (uint4)*(uint1 *)(iRam000000010f942030 + (uint8)(uint4)param_2[2]);
            }
            else {
              uVar3 = 0;
            }
            if ((uint4)param_2[3] < 5) {
              iVar1 = *(int4 *)(iRam000000010f942038 + (uint8)(uint4)param_2[3] * 4);
            }
            else {
              iVar1 = 10000;
            }
            uVar3 = (int4)(((uint8)((param_2[5] + 0x1f & 0xffffffe0) << 1) * (uint8)(uVar3 * iVar1)) / 80000) + 0x1ffU
                    & 0xfe00;
            iStack_1c = (int2)uVar3;
            if ((uVar3 >> 9 & 1) == 0) {
              iStack_1c = iStack_1c + 0x200;
            }
            uStack_20 = uStack_50;
            xStack_28 = xStack_58;
            iVar1 = func_0x00010f950430(4,xStack_86,0,&xStack_28);
            if (iVar1 == 0) {
              uStack_20 = uStack_40;
              xStack_28 = xStack_48;
              iVar1 = func_0x00010f950430(4,xStack_86,1,&xStack_28);
              if (iVar1 == 0) {
                xStack_64 = *(xunknown2 *)(param_2 + 7);
                xStack_62 = *(xunknown2 *)((int8)param_2 + 0x1e);
                xStack_60 = *(xunknown2 *)(param_2 + 8);
                xStack_5e = *(xunknown2 *)((int8)param_2 + 0x22);
                acStack_66[0] = cStack_4c + -1;
                xStack_5c = 0;
                iVar1 = func_0x00010f950550(4,xStack_86,0,acStack_66);
                if (iVar1 == 0) {
                  acStack_66[0] = cStack_3c + -1;
                  iVar1 = func_0x00010f950550(4,xStack_86,1,acStack_66);
                  if (iVar1 == 0) {
                    xStack_a = 0;
                    xStack_4 = 0;
                    xStack_14 = param_2[10];
                    xStack_10 = param_2[0xb];
                    xStack_c = *(xunknown1 *)(param_2 + 0xc);
                    xStack_8 = param_2[0xd];
                    iVar1 = func_0x00010f950800(4,xStack_86,0,&xStack_14);
                    if ((iVar1 != 0) || (iVar1 = func_0x00010f950800(4,xStack_86,1,&xStack_14), iVar1 != 0)) {
                      if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                        return 1;
                      }
                      pcVar2 = (code *)func_0x00010f94ed80();
                      if (pcVar2 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar2)(xRam000000010f942050,4,xStack_86);
                      return 1;
                    }
                    xStack_80 = *param_2;
                    uStack_7c = auStack_84[0] & 0x3fff;
                    uStack_78 = uVar4;
                    iVar1 = func_0x00010f94fbf0(4,xStack_86,&cStack_85);
                    if (iVar1 != 0) {
                      if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                        return 1;
                      }
                      pcVar2 = (code *)func_0x00010f94ed80();
                      if (pcVar2 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar2)(xRam000000010f942058,4,xStack_86);
                      return 1;
                    }
                    if (cStack_85 == '\x02') {
                      iVar1 = func_0x00010f94fd00(4,xStack_86,&xStack_80);
                      if (iVar1 == 0) {
                        iVar1 = func_0x00010f94fb10(4,xStack_86,1);
                        if (iVar1 == 0) {
                          return 0;
                        }
                        if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                          return 1;
                        }
                        pcVar2 = (code *)func_0x00010f94ed80();
                        if (pcVar2 == (code *)0x0) {
                          return 1;
                        }
                        (*pcVar2)(xRam000000010f942068,4,xStack_86);
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                        return 1;
                      }
                      pcVar2 = (code *)func_0x00010f94ed80();
                      if (pcVar2 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar2)(xRam000000010f942060,4,xStack_86);
                      return 1;
                    }
                    if (cStack_85 == '\x03') {
                      iVar1 = func_0x00010f94fe20(4,xStack_86,&xStack_80);
                      if (iVar1 == 0) {
                        return 0;
                      }
                      if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                        return 1;
                      }
                      pcVar2 = (code *)func_0x00010f94ed80();
                      if (pcVar2 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar2)(xRam000000010f942070,4,xStack_86);
                      return 1;
                    }
                    if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                      return 1;
                    }
                    pcVar2 = (code *)func_0x00010f94ed80();
                    if (pcVar2 == (code *)0x0) {
                      return 1;
                    }
                    (*pcVar2)(xRam000000010f942078,4,xStack_86);
                    return 1;
                  }
                }
                if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
                  return 1;
                }
                pcVar2 = (code *)func_0x00010f94ed80();
                if (pcVar2 == (code *)0x0) {
                  return 1;
                }
                (*pcVar2)(xRam000000010f942048,4,xStack_86);
                return 1;
              }
            }
            if ((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) == 0) {
              return 1;
            }
            pcVar2 = (code *)func_0x00010f94ed80();
            if (pcVar2 == (code *)0x0) {
              return 1;
            }
            (*pcVar2)(xRam000000010f942040,4,xStack_86);
            return 1;
          }
        }
        if (((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) != 0) &&
           (pcVar2 = (code *)func_0x00010f94ed80(), pcVar2 != (code *)0x0)) {
          (*pcVar2)(xRam000000010f942028,4,xStack_86);
          return 1;
        }
      }
      else if (((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) != 0) &&
              (pcVar2 = (code *)func_0x00010f94ed80(), pcVar2 != (code *)0x0)) {
        (*pcVar2)(xRam000000010f942020,4,xStack_86);
        return 1;
      }
    }
    else if (((*(uint2 *)*pxRam000000010f942008 >> 1 & 1) != 0) &&
            (pcVar2 = (code *)func_0x00010f94ed80(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000010f942018,param_1 & 0xffffffff);
      return 1;
    }
  }
  return 1;
}
