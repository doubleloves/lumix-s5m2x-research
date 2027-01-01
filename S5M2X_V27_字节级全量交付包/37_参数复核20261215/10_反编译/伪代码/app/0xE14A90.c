
void F_E14A90(uint8 param_1,xunknown8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  xunknown4 *pxVar2;
  
  if (param_2 == (xunknown8 *)0x0) {
    return;
  }
  pxVar2 = (xunknown4 *)*param_2;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d84b1b0,xRam000000011d84b1a8,param_1,xRam000000011d84b1a0);
  }
  pxVar1 = pxRam000000011d84b198;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b1c0,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200000,*pxVar2,*pxVar2);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b1d8,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200004,pxVar2[1],pxVar2[1]);
    }
  }
  pxVar1 = pxRam000000011d84b198;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b1e0,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200008,pxVar2[2],pxVar2[2]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b1e8,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x20000c,pxVar2[3],pxVar2[3]);
    }
  }
  pxVar1 = pxRam000000011d84b198;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b1f0,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200010,pxVar2[4],pxVar2[4]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b1f8,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200014,pxVar2[5],pxVar2[5]);
    }
  }
  pxVar1 = pxRam000000011d84b198;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b200,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200018,pxVar2[6],pxVar2[6]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b208,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x20001c,pxVar2[7],pxVar2[7]);
    }
    pxVar1 = pxRam000000011d84b198;
    if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b210,
                   iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200020,pxVar2[8],pxVar2[8]);
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b218,
                   iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200024,pxVar2[9],pxVar2[9]);
      }
    }
  }
  pxVar1 = pxRam000000011d84b198;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b220,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x20003c,pxVar2[0xf],pxVar2[0xf]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b228,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200040,pxVar2[0x10],pxVar2[0x10]);
    }
    pxVar1 = pxRam000000011d84b198;
    if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b230,
                   iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200044,pxVar2[0x11],pxVar2[0x11]);
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b238,
                   iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200080,pxVar2[0x20],pxVar2[0x20]);
      }
    }
  }
  pxVar1 = pxRam000000011d84b198;
  if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b240,
                 iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200084,pxVar2[0x21],pxVar2[0x21]);
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b248,
                   iRam000000011d84b1b8 + param_1 * 0x8000 + 0x200088,pxVar2[0x22],pxVar2[0x22]);
      }
      pxVar1 = pxRam000000011d84b198;
      if ((*(uint2 *)*pxRam000000011d84b198 >> 1 & 1) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b250,
                     iRam000000011d84b1b8 + param_1 * 0x8000 + 0x2000a0,pxVar2[0x28],pxVar2[0x28]);
        }
        if (((*(uint2 *)*pxVar1 & 2) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d84b17c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d84b1d0,xRam000000011d84b1c8,param_1,xRam000000011d84b258,
                     iRam000000011d84b1b8 + param_1 * 0x8000 + 0x2000a4,pxVar2[0x29],pxVar2[0x29]);
          return;
        }
      }
    }
  }
  return;
}
