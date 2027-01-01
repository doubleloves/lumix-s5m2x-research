
void F_E16580(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d84cbf0,xRam000000011d84cbe8,param_1,xRam000000011d84cbe0);
  }
  pxVar1 = pxRam000000011d84cbd8;
  if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc00,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202500,*(xunknown4 *)(iVar2 + 0x2500),
                 *(xunknown4 *)(iVar2 + 0x2500));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc18,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202504,*(xunknown4 *)(iVar2 + 0x2504),
                 *(xunknown4 *)(iVar2 + 0x2504));
    }
  }
  pxVar1 = pxRam000000011d84cbd8;
  if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc20,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202508,*(xunknown4 *)(iVar2 + 0x2508),
                 *(xunknown4 *)(iVar2 + 0x2508));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc28,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x20250c,*(xunknown4 *)(iVar2 + 0x250c),
                 *(xunknown4 *)(iVar2 + 0x250c));
    }
  }
  pxVar1 = pxRam000000011d84cbd8;
  if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc30,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202510,*(xunknown4 *)(iVar2 + 0x2510),
                 *(xunknown4 *)(iVar2 + 0x2510));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc38,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202514,*(xunknown4 *)(iVar2 + 0x2514),
                 *(xunknown4 *)(iVar2 + 0x2514));
    }
    pxVar1 = pxRam000000011d84cbd8;
    if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc40,
                   iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202518,*(xunknown4 *)(iVar2 + 0x2518),
                   *(xunknown4 *)(iVar2 + 0x2518));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc48,
                   iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202550,*(xunknown4 *)(iVar2 + 0x2550),
                   *(xunknown4 *)(iVar2 + 0x2550));
      }
    }
  }
  pxVar1 = pxRam000000011d84cbd8;
  if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc50,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202554,*(xunknown4 *)(iVar2 + 0x2554),
                 *(xunknown4 *)(iVar2 + 0x2554));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc58,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202558,*(xunknown4 *)(iVar2 + 0x2558),
                 *(xunknown4 *)(iVar2 + 0x2558));
    }
    pxVar1 = pxRam000000011d84cbd8;
    if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc60,
                   iRam000000011d84cbf8 + param_1 * 0x8000 + 0x20255c,*(xunknown4 *)(iVar2 + 0x255c),
                   *(xunknown4 *)(iVar2 + 0x255c));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc68,
                   iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202560,*(xunknown4 *)(iVar2 + 0x2560),
                   *(xunknown4 *)(iVar2 + 0x2560));
      }
    }
  }
  pxVar1 = pxRam000000011d84cbd8;
  if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc70,
                 iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202564,*(xunknown4 *)(iVar2 + 0x2564),
                 *(xunknown4 *)(iVar2 + 0x2564));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84cc80,xRam000000011d84cc08,param_1,xRam000000011d84cc78,
                   iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202568,*(xunknown8 *)(iVar2 + 0x2568),
                   *(xunknown8 *)(iVar2 + 0x2568));
      }
      pxVar1 = pxRam000000011d84cbd8;
      if ((*(uint2 *)*pxRam000000011d84cbd8 >> 1 & 1) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d84cc80,xRam000000011d84cc08,param_1,xRam000000011d84cc88,
                     iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202570,*(xunknown8 *)(iVar2 + 0x2570),
                     *(xunknown8 *)(iVar2 + 0x2570));
        }
        if (((*(uint2 *)*pxVar1 & 2) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d84cbb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d84cc10,xRam000000011d84cc08,param_1,xRam000000011d84cc90,
                     iRam000000011d84cbf8 + param_1 * 0x8000 + 0x202578,*(xunknown4 *)(iVar2 + 0x2578),
                     *(xunknown4 *)(iVar2 + 0x2578));
          return;
        }
      }
    }
  }
  return;
}
