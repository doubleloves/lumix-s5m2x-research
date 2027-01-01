
void F_E31480(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d867ba8,xRam000000011d867ba0,param_1,xRam000000011d867b98);
  }
  pxVar1 = pxRam000000011d867b90;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867bb8,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202400,*(xunknown4 *)(iVar2 + 0x2400),
                 *(xunknown4 *)(iVar2 + 0x2400));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867bd0,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202440,*(xunknown4 *)(iVar2 + 0x2440),
                 *(xunknown4 *)(iVar2 + 0x2440));
    }
  }
  pxVar1 = pxRam000000011d867b90;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867bd8,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202444,*(xunknown4 *)(iVar2 + 0x2444),
                 *(xunknown4 *)(iVar2 + 0x2444));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867be0,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202448,*(xunknown4 *)(iVar2 + 0x2448),
                 *(xunknown4 *)(iVar2 + 0x2448));
    }
  }
  pxVar1 = pxRam000000011d867b90;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867be8,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x20244c,*(xunknown4 *)(iVar2 + 0x244c),
                 *(xunknown4 *)(iVar2 + 0x244c));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867bf0,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202450,*(xunknown4 *)(iVar2 + 0x2450),
                 *(xunknown4 *)(iVar2 + 0x2450));
    }
  }
  pxVar1 = pxRam000000011d867b90;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867bf8,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202454,*(xunknown4 *)(iVar2 + 0x2454),
                 *(xunknown4 *)(iVar2 + 0x2454));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c00,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202458,*(xunknown4 *)(iVar2 + 0x2458),
                 *(xunknown4 *)(iVar2 + 0x2458));
    }
    pxVar1 = pxRam000000011d867b90;
    if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c08,
                   iRam000000011d867bb0 + param_1 * 0x8000 + 0x20245c,*(xunknown4 *)(iVar2 + 0x245c),
                   *(xunknown4 *)(iVar2 + 0x245c));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c10,
                   iRam000000011d867bb0 + param_1 * 0x8000 + 0x202460,*(xunknown4 *)(iVar2 + 0x2460),
                   *(xunknown4 *)(iVar2 + 0x2460));
      }
    }
  }
  pxVar1 = pxRam000000011d867b90;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c18,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202464,*(xunknown4 *)(iVar2 + 0x2464),
                 *(xunknown4 *)(iVar2 + 0x2464));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c20,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202468,*(xunknown4 *)(iVar2 + 0x2468),
                 *(xunknown4 *)(iVar2 + 0x2468));
    }
    pxVar1 = pxRam000000011d867b90;
    if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c28,
                   iRam000000011d867bb0 + param_1 * 0x8000 + 0x20246c,*(xunknown4 *)(iVar2 + 0x246c),
                   *(xunknown4 *)(iVar2 + 0x246c));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c30,
                   iRam000000011d867bb0 + param_1 * 0x8000 + 0x202470,*(xunknown4 *)(iVar2 + 0x2470),
                   *(xunknown4 *)(iVar2 + 0x2470));
      }
    }
  }
  pxVar1 = pxRam000000011d867b90;
  if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c38,
                 iRam000000011d867bb0 + param_1 * 0x8000 + 0x202474,*(xunknown4 *)(iVar2 + 0x2474),
                 *(xunknown4 *)(iVar2 + 0x2474));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c40,
                   iRam000000011d867bb0 + param_1 * 0x8000 + 0x202478,*(xunknown4 *)(iVar2 + 0x2478),
                   *(xunknown4 *)(iVar2 + 0x2478));
      }
      pxVar1 = pxRam000000011d867b90;
      if ((*(uint2 *)*pxRam000000011d867b90 >> 1 & 1) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d867bc8,xRam000000011d867bc0,param_1,xRam000000011d867c48,
                     iRam000000011d867bb0 + param_1 * 0x8000 + 0x20247c,*(xunknown4 *)(iVar2 + 0x247c),
                     *(xunknown4 *)(iVar2 + 0x247c));
        }
        if (((*(uint2 *)*pxVar1 & 2) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d867b70. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d867c58,xRam000000011d867bc0,param_1,xRam000000011d867c50,
                     iRam000000011d867bb0 + param_1 * 0x8000 + 0x202480,*(xunknown8 *)(iVar2 + 0x2480),
                     *(xunknown8 *)(iVar2 + 0x2480));
          return;
        }
      }
    }
  }
  return;
}
