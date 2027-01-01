
void F_E182C0(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d84eaf8,xRam000000011d84eaf0,param_1,xRam000000011d84eae8);
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb08,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a00,*(xunknown4 *)(iVar2 + 0x2a00),
                 *(xunknown4 *)(iVar2 + 0x2a00));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb20,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a04,*(xunknown4 *)(iVar2 + 0x2a04),
                 *(xunknown4 *)(iVar2 + 0x2a04));
    }
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb28,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a08,*(xunknown4 *)(iVar2 + 0x2a08),
                 *(xunknown4 *)(iVar2 + 0x2a08));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb30,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a0c,*(xunknown4 *)(iVar2 + 0x2a0c),
                 *(xunknown4 *)(iVar2 + 0x2a0c));
    }
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb38,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a10,*(xunknown4 *)(iVar2 + 0x2a10),
                 *(xunknown4 *)(iVar2 + 0x2a10));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb40,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a14,*(xunknown4 *)(iVar2 + 0x2a14),
                 *(xunknown4 *)(iVar2 + 0x2a14));
    }
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb48,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a18,*(xunknown4 *)(iVar2 + 0x2a18),
                 *(xunknown4 *)(iVar2 + 0x2a18));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb50,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a1c,*(xunknown4 *)(iVar2 + 0x2a1c),
                 *(xunknown4 *)(iVar2 + 0x2a1c));
    }
    pxVar1 = pxRam000000011d84eae0;
    if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb58,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a20,*(xunknown4 *)(iVar2 + 0x2a20),
                   *(xunknown4 *)(iVar2 + 0x2a20));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84eb60,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a24,*(xunknown4 *)(iVar2 + 0x2a24),
                   *(xunknown4 *)(iVar2 + 0x2a24));
      }
    }
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eb68,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a40,*(xunknown8 *)(iVar2 + 0x2a40),
                 *(xunknown8 *)(iVar2 + 0x2a40));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eb78,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a48,*(xunknown8 *)(iVar2 + 0x2a48),
                 *(xunknown8 *)(iVar2 + 0x2a48));
    }
    pxVar1 = pxRam000000011d84eae0;
    if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eb80,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a50,*(xunknown8 *)(iVar2 + 0x2a50),
                   *(xunknown8 *)(iVar2 + 0x2a50));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eb88,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a58,*(xunknown8 *)(iVar2 + 0x2a58),
                   *(xunknown8 *)(iVar2 + 0x2a58));
      }
    }
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eb90,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a60,*(xunknown8 *)(iVar2 + 0x2a60),
                 *(xunknown8 *)(iVar2 + 0x2a60));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eb98,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a68,*(xunknown8 *)(iVar2 + 0x2a68),
                 *(xunknown8 *)(iVar2 + 0x2a68));
    }
    pxVar1 = pxRam000000011d84eae0;
    if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eba0,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a70,*(xunknown8 *)(iVar2 + 0x2a70),
                   *(xunknown8 *)(iVar2 + 0x2a70));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb70,xRam000000011d84eb10,param_1,xRam000000011d84eba8,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a78,*(xunknown8 *)(iVar2 + 0x2a78),
                   *(xunknown8 *)(iVar2 + 0x2a78));
      }
    }
  }
  pxVar1 = pxRam000000011d84eae0;
  if ((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84ebb0,
                 iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a80,*(xunknown4 *)(iVar2 + 0x2a80),
                 *(xunknown4 *)(iVar2 + 0x2a80));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84ebb8,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a84,*(xunknown4 *)(iVar2 + 0x2a84),
                   *(xunknown4 *)(iVar2 + 0x2a84));
      }
      if (((*(uint2 *)*pxRam000000011d84eae0 >> 1 & 1) != 0) &&
         (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d84eac4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84eb18,xRam000000011d84eb10,param_1,xRam000000011d84ebc0,
                   iRam000000011d84eb00 + param_1 * 0x8000 + 0x202a88,*(xunknown4 *)(iVar2 + 0x2a88),
                   *(xunknown4 *)(iVar2 + 0x2a88));
        return;
      }
    }
  }
  return;
}
