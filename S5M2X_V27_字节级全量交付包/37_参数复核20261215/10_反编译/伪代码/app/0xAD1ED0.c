
xunknown8 F_AD1ED0(uint4 param_1,int4 *param_2)

{
  int4 iVar1;
  code *pcVar2;
  xunknown4 xStack_80;
  xunknown2 xStack_7c;
  uint8 uStack_78;
  xunknown8 xStack_70;
  xunknown2 xStack_68;
  xunknown4 xStack_60;
  xunknown1 xStack_5c;
  xunknown4 xStack_58;
  xunknown4 xStack_54;
  xunknown4 xStack_50;
  int4 iStack_4c;
  xunknown4 xStack_48;
  int4 iStack_44;
  uint4 uStack_40;
  xunknown2 xStack_3c;
  xunknown1 xStack_3a;
  xunknown2 xStack_38;
  xunknown1 xStack_34;
  xunknown1 xStack_33;
  uint4 uStack_30;
  uint4 uStack_2c;
  uint4 uStack_28;
  uint4 uStack_24;
  uint4 uStack_20;
  xunknown1 xStack_1c;
  xunknown1 xStack_1b;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown4 xStack_8;
  
  if (7 < param_1) {
    if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar2 = (code *)func_0x00011ca368dc();
    if (pcVar2 == (code *)0x0) {
      return 2;
    }
    (*pcVar2)(xRam000000011d5085e8,0x2171,xRam000000011d5085e0,param_1);
    return 2;
  }
  if (*param_2 == 0) {
    xStack_48 = 0;
  }
  else {
    if (*param_2 != 1) {
      if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d5085f0,0x2180,xRam000000011d5085e0,*param_2);
      return 2;
    }
    xStack_48 = 1;
  }
  iStack_44 = param_2[1];
  if (iStack_44 != 1) {
    if (iStack_44 == 0) {
      iStack_44 = 0;
    }
    else if ((iStack_44 != 2) && (iStack_44 != 3)) {
      if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d5085f8,0x2196,xRam000000011d5085e0,param_2[1]);
      return 2;
    }
  }
  uStack_40 = param_2[2];
  if (uStack_40 != 2) {
    if (uStack_40 < 3) {
      if (uStack_40 == 0) {
        uStack_40 = 0;
      }
      else if (uStack_40 != 1) goto code_r0x00011d508130;
    }
    else if ((uStack_40 != 3) && (uStack_40 != 4)) {
code_r0x00011d508130:
      if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d508600,0x21b0,xRam000000011d5085e0,param_2[2]);
      return 2;
    }
  }
  xStack_3c = (xunknown2)param_2[3];
  xStack_3a = *(xunknown1 *)((int8)param_2 + 0xe);
  xStack_38 = (xunknown2)param_2[4];
  xStack_34 = *(xunknown1 *)((int8)param_2 + 0x12);
  xStack_33 = *(xunknown1 *)((int8)param_2 + 0x13);
  uStack_30 = param_2[5];
  if (uStack_30 != 2) {
    if (uStack_30 < 3) {
      if (uStack_30 == 0) {
        uStack_30 = 0;
      }
      else if (uStack_30 != 1) goto code_r0x00011d508184;
    }
    else if ((uStack_30 != 3) && (uStack_30 != 4)) {
code_r0x00011d508184:
      if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d508608,0x21d0,xRam000000011d5085e0,param_2[5]);
      return 2;
    }
  }
  uStack_2c = (uint4)*(uint2 *)(param_2 + 6);
  uStack_28 = (uint4)*(uint2 *)((int8)param_2 + 0x1a);
  uStack_24 = (uint4)*(uint2 *)(param_2 + 7);
  uStack_20 = (uint4)*(uint2 *)((int8)param_2 + 0x1e);
  xStack_1c = *(xunknown1 *)((int8)param_2 + 0x21);
  xStack_1b = (xunknown1)param_2[8];
  xStack_18 = *(xunknown8 *)(param_2 + 0xc);
  xStack_10 = *(xunknown8 *)(param_2 + 10);
  if (param_2[0xe] == 0) {
    xStack_8 = 0;
  }
  else {
    if (param_2[0xe] != 1) {
      if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d508610,0x21e8,xRam000000011d5085e0,param_2[0xe]);
      return 2;
    }
    xStack_8 = 1;
  }
  iVar1 = func_0x00011dac6830(param_1,&xStack_48);
  if (iVar1 == 0) {
    iVar1 = func_0x00011dac67f0(param_1,1);
    if (iVar1 == 0) {
      xStack_70 = *(xunknown8 *)(param_2 + 0x10);
      xStack_68 = 0x101;
      iVar1 = func_0x00011dac68c0(param_1,&xStack_70);
      if (iVar1 == 0) {
        if (param_2[0x12] == 0) {
          xStack_60 = 1;
        }
        else {
          if (param_2[0x12] != 1) {
            if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar2 = (code *)func_0x00011ca368dc();
            if (pcVar2 == (code *)0x0) {
              return 2;
            }
            (*pcVar2)(xRam000000011d508630,0x220f,xRam000000011d5085e0,param_2[0x12]);
            return 2;
          }
          xStack_60 = 0;
        }
        xStack_5c = 0;
        if (param_2[0x13] == 0) {
          xStack_58 = 0;
        }
        else {
          if (param_2[0x13] != 1) {
            if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar2 = (code *)func_0x00011ca368dc();
            if (pcVar2 == (code *)0x0) {
              return 2;
            }
            (*pcVar2)(xRam000000011d508638,0x221f,xRam000000011d5085e0,param_2[0x13]);
            return 2;
          }
          xStack_58 = 1;
        }
        xStack_54 = 1;
        xStack_50 = 0;
        iStack_4c = param_2[0x16];
        iVar1 = func_0x00011dac6aa0(param_1,&xStack_60);
        if (iVar1 == 0) {
          if (param_2[0x14] == 0) {
            xStack_80 = 0;
          }
          else {
            if (param_2[0x14] != 1) {
              if ((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar2 = (code *)func_0x00011ca368dc();
              if (pcVar2 == (code *)0x0) {
                return 2;
              }
              (*pcVar2)(xRam000000011d508648,0x2237,xRam000000011d5085e0,param_2[0x14]);
              return 2;
            }
            xStack_80 = 1;
          }
          xStack_7c = (xunknown2)param_2[0x15];
          iVar1 = func_0x00011dac6b30(param_1,&xStack_80);
          if (iVar1 == 0) {
            if (param_2[0x17] == 1) {
              uStack_78 = 1;
            }
            else {
              uStack_78 = 0x100000000;
            }
            if (param_2[0x18] == 1) {
              uStack_78 = uStack_78 | 0x10;
            }
            else {
              uStack_78 = uStack_78 | 0x1000000000;
            }
            if (param_2[0x19] == 1) {
              uStack_78 = uStack_78 | 0x100;
            }
            else {
              uStack_78 = uStack_78 | 0x10000000000;
            }
            iVar1 = func_0x00011dac6c50(param_1,&uStack_78);
            if (iVar1 == 0) {
              return 0;
            }
            if (((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) != 0) &&
               (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
              (*pcVar2)(xRam000000011d508658,0x225b,xRam000000011d5085e0,iVar1);
              return 2;
            }
          }
          else if (((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) != 0) &&
                  (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
            (*pcVar2)(xRam000000011d508650,0x223f,xRam000000011d5085e0,iVar1);
            return 2;
          }
        }
        else if (((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) != 0) &&
                (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
          (*pcVar2)(xRam000000011d508640,0x2229,xRam000000011d5085e0,iVar1);
          return 2;
        }
      }
      else if (((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) != 0) &&
              (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
        (*pcVar2)(xRam000000011d508628,0x2201,xRam000000011d5085e0,iVar1);
        return 2;
      }
    }
    else if (((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) != 0) &&
            (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d508620,0x21f4,xRam000000011d5085e0,iVar1);
      return 2;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d5085d8 >> 2 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d508618,0x21ee,xRam000000011d5085e0,iVar1);
    return 2;
  }
  return 2;
}
