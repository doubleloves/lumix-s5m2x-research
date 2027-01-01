
void F_E155E0(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d84bca8,xRam000000011d84bca0,param_1,xRam000000011d84bc98);
  }
  pxVar1 = pxRam000000011d84bc90;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bcb8,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a00,*(xunknown4 *)(iVar2 + 0x1a00),
                 *(xunknown4 *)(iVar2 + 0x1a00));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bcd0,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a08,*(xunknown4 *)(iVar2 + 0x1a08),
                 *(xunknown4 *)(iVar2 + 0x1a08));
    }
  }
  pxVar1 = pxRam000000011d84bc90;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bcd8,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a0c,*(xunknown4 *)(iVar2 + 0x1a0c),
                 *(xunknown4 *)(iVar2 + 0x1a0c));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bce0,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a10,*(xunknown4 *)(iVar2 + 0x1a10),
                 *(xunknown4 *)(iVar2 + 0x1a10));
    }
  }
  pxVar1 = pxRam000000011d84bc90;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bce8,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a14,*(xunknown4 *)(iVar2 + 0x1a14),
                 *(xunknown4 *)(iVar2 + 0x1a14));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bcf0,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a18,*(xunknown4 *)(iVar2 + 0x1a18),
                 *(xunknown4 *)(iVar2 + 0x1a18));
    }
  }
  pxVar1 = pxRam000000011d84bc90;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bcf8,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a1c,*(xunknown4 *)(iVar2 + 0x1a1c),
                 *(xunknown4 *)(iVar2 + 0x1a1c));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd00,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a20,*(xunknown4 *)(iVar2 + 0x1a20),
                 *(xunknown4 *)(iVar2 + 0x1a20));
    }
    pxVar1 = pxRam000000011d84bc90;
    if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd08,
                   iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a28,*(xunknown4 *)(iVar2 + 0x1a28),
                   *(xunknown4 *)(iVar2 + 0x1a28));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd10,
                   iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a2c,*(xunknown4 *)(iVar2 + 0x1a2c),
                   *(xunknown4 *)(iVar2 + 0x1a2c));
      }
    }
  }
  pxVar1 = pxRam000000011d84bc90;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd18,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a50,*(xunknown4 *)(iVar2 + 0x1a50),
                 *(xunknown4 *)(iVar2 + 0x1a50));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd20,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a54,*(xunknown4 *)(iVar2 + 0x1a54),
                 *(xunknown4 *)(iVar2 + 0x1a54));
    }
    pxVar1 = pxRam000000011d84bc90;
    if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd28,
                   iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a58,*(xunknown4 *)(iVar2 + 0x1a58),
                   *(xunknown4 *)(iVar2 + 0x1a58));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd30,
                   iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a5c,*(xunknown4 *)(iVar2 + 0x1a5c),
                   *(xunknown4 *)(iVar2 + 0x1a5c));
      }
    }
  }
  pxVar1 = pxRam000000011d84bc90;
  if ((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd38,
                 iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a70,*(xunknown4 *)(iVar2 + 0x1a70),
                 *(xunknown4 *)(iVar2 + 0x1a70));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd40,
                   iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a74,*(xunknown4 *)(iVar2 + 0x1a74),
                   *(xunknown4 *)(iVar2 + 0x1a74));
      }
      if (((*(uint2 *)*pxRam000000011d84bc90 >> 1 & 1) != 0) &&
         (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d84bc74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d84bcc8,xRam000000011d84bcc0,param_1,xRam000000011d84bd48,
                   iRam000000011d84bcb0 + param_1 * 0x8000 + 0x201a78,*(xunknown4 *)(iVar2 + 0x1a78),
                   *(xunknown4 *)(iVar2 + 0x1a78));
        return;
      }
    }
  }
  return;
}
