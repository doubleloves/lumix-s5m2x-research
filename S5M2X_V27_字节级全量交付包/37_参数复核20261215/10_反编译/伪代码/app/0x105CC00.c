
int4 F_105CC00(uint8 param_1,uint4 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  int4 iVar3;
  code *pcVar4;
  xunknown8 *pxVar5;
  
  if (param_2 == (uint4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da931a8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da931b0);
    }
    return 0x6000001;
  }
  if ((*param_2 & 0x1f) == 0) {
    iVar3 = func_0x00011da8ed50(param_2);
    pxVar5 = pxRam000000011da931a8;
    if (iVar3 != 0) {
      if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
        return 0x6000001;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011da931d0,0x3b0,xRam000000011da931b8);
      }
      uVar2 = *(uint2 *)*pxVar5 & 4;
      goto code_r0x00011da92ce8;
    }
    if ((param_2[3] & 0x3f) == 0) {
      if ((param_2[4] & 0x3f) == 0) {
        if ((param_2[5] & 1) == 0) {
          if (param_2[6] < 0x20 || (param_2[6] & 1) != 0) {
            if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
              return 0x6000001;
            }
            pcVar4 = (code *)func_0x00011ca368dc();
            if (pcVar4 != (code *)0x0) {
              (*pcVar4)(xRam000000011da93208,0x3c7,xRam000000011da931b8);
            }
            pxVar5 = pxRam000000011da931a8;
            if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
              return 0x6000001;
            }
            pcVar4 = (code *)func_0x00011ca368dc();
            if (pcVar4 != (code *)0x0) {
              (*pcVar4)(xRam000000011da93210,0x3c8,xRam000000011da931b8,param_2[6]);
              uVar2 = *(uint2 *)*pxVar5 & 4;
              goto code_r0x00011da92ce8;
            }
          }
          else {
            if ((param_2[7] < 2 || (param_2[7] & 1) != 0) && ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) != 0)) {
              pcVar4 = (code *)func_0x00011ca368dc();
              if (pcVar4 != (code *)0x0) {
                (*pcVar4)(xRam000000011da93218,0x3cc,xRam000000011da931b8);
              }
              if (((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) != 0) &&
                 (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
                (*pcVar4)(xRam000000011da93220,0x3cd,xRam000000011da931b8,param_2[7]);
              }
            }
            if ((param_2[8] & 1) == 0) {
              iVar3 = func_0x00011da9d290(param_2);
              if (iVar3 == 0) {
                iVar1 = iRam000000011da93240 + (param_1 & 0xffffffff) * 0x4000;
                *(uint4 *)(iVar1 + 0x270) = *param_2 & 0xffff;
                *(uint4 *)(iVar1 + 0x208) = param_2[1] & 0xffff | (param_2[2] & 0x3fff) << 0x10;
                *(uint4 *)(iVar1 + 0x250) = param_2[3];
                *(uint4 *)(iVar1 + 0x254) = param_2[4];
                *(uint4 *)(iVar1 + 0x274) = param_2[5] & 0xffff;
                *(uint4 *)(iVar1 + 0x2c0) = param_2[6] & 0xffff | (param_2[7] & 0x3fff) << 0x10;
                *(uint4 *)(iVar1 + 0x2c4) = param_2[8] & 0xffff | (param_2[9] & 0x3fff) << 0x10;
                func_0x00011da9d370(param_1 & 0xffffffff,param_2);
                return 0;
              }
              return iVar3;
            }
            if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
              return 0x6000001;
            }
            pcVar4 = (code *)func_0x00011ca368dc();
            if (pcVar4 != (code *)0x0) {
              (*pcVar4)(xRam000000011da93228,0x3d2,xRam000000011da931b8);
            }
            pxVar5 = pxRam000000011da931a8;
            if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
              return 0x6000001;
            }
            pcVar4 = (code *)func_0x00011ca368dc();
            if (pcVar4 != (code *)0x0) {
              (*pcVar4)(xRam000000011da93230,0x3d3,xRam000000011da931b8,param_2[8]);
            }
          }
        }
        else {
          if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
            return 0x6000001;
          }
          pcVar4 = (code *)func_0x00011ca368dc();
          if (pcVar4 != (code *)0x0) {
            (*pcVar4)(xRam000000011da931f8,0x3c1,xRam000000011da931b8);
          }
          pxVar5 = pxRam000000011da931a8;
          if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
            return 0x6000001;
          }
          pcVar4 = (code *)func_0x00011ca368dc();
          if (pcVar4 != (code *)0x0) {
            (*pcVar4)(xRam000000011da93200,0x3c2,xRam000000011da931b8,param_2[5]);
            uVar2 = *(uint2 *)*pxVar5 & 4;
            goto code_r0x00011da92ce8;
          }
        }
      }
      else {
        if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
          return 0x6000001;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 != (code *)0x0) {
          (*pcVar4)(xRam000000011da931e8,0x3bb,xRam000000011da931b8);
        }
        pxVar5 = pxRam000000011da931a8;
        if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
          return 0x6000001;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 != (code *)0x0) {
          (*pcVar4)(xRam000000011da931f0,0x3bc,xRam000000011da931b8,param_2[4]);
          uVar2 = *(uint2 *)*pxVar5 & 4;
          goto code_r0x00011da92ce8;
        }
      }
    }
    else {
      if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
        return 0x6000001;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011da931d8,0x3b5,xRam000000011da931b8);
      }
      pxVar5 = pxRam000000011da931a8;
      if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
        return 0x6000001;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011da931e0,0x3b6,xRam000000011da931b8,param_2[3]);
        uVar2 = *(uint2 *)*pxVar5 & 4;
        goto code_r0x00011da92ce8;
      }
    }
  }
  else {
    if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
      return 0x6000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011da931c0,0x3aa,xRam000000011da931b8);
    }
    pxVar5 = pxRam000000011da931a8;
    if ((*(uint2 *)*pxRam000000011da931a8 >> 2 & 1) == 0) {
      return 0x6000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011da931c8,0x3ab,xRam000000011da931b8,*param_2);
      uVar2 = *(uint2 *)*pxVar5 & 4;
      goto code_r0x00011da92ce8;
    }
  }
  uVar2 = *(uint2 *)*pxVar5 & 4;
code_r0x00011da92ce8:
  if ((uVar2 == 0) || (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
    return 0x6000001;
  }
  (*pcVar4)(xRam000000011da93238,0xfc0,xRam000000011da931b8);
  return 0x6000001;
}
