
void F_E1A7C0(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d850b38 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d850b50,xRam000000011d850b48,param_1,xRam000000011d850b40);
  }
  pxVar1 = pxRam000000011d850b38;
  if ((*(uint2 *)*pxRam000000011d850b38 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850b60,
                 iRam000000011d850b58 + param_1 * 0x8000 + 0x202f00,*(xunknown4 *)(iVar2 + 0x2f00),
                 *(xunknown4 *)(iVar2 + 0x2f00));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850b78,
                 iRam000000011d850b58 + param_1 * 0x8000 + 0x202f04,*(xunknown4 *)(iVar2 + 0x2f04),
                 *(xunknown4 *)(iVar2 + 0x2f04));
    }
  }
  pxVar1 = pxRam000000011d850b38;
  if ((*(uint2 *)*pxRam000000011d850b38 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850b80,
                 iRam000000011d850b58 + param_1 * 0x8000 + 0x202f08,*(xunknown4 *)(iVar2 + 0x2f08),
                 *(xunknown4 *)(iVar2 + 0x2f08));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850b88,
                 iRam000000011d850b58 + param_1 * 0x8000 + 0x202f14,*(xunknown4 *)(iVar2 + 0x2f14),
                 *(xunknown4 *)(iVar2 + 0x2f14));
    }
  }
  pxVar1 = pxRam000000011d850b38;
  if ((*(uint2 *)*pxRam000000011d850b38 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850b90,
                 iRam000000011d850b58 + param_1 * 0x8000 + 0x202f18,*(xunknown4 *)(iVar2 + 0x2f18),
                 *(xunknown4 *)(iVar2 + 0x2f18));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850b98,
                   iRam000000011d850b58 + param_1 * 0x8000 + 0x202f1c,*(xunknown4 *)(iVar2 + 0x2f1c),
                   *(xunknown4 *)(iVar2 + 0x2f1c));
      }
      pxVar1 = pxRam000000011d850b38;
      if ((*(uint2 *)*pxRam000000011d850b38 >> 1 & 1) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850ba0,
                     iRam000000011d850b58 + param_1 * 0x8000 + 0x202f20,*(xunknown4 *)(iVar2 + 0x2f20),
                     *(xunknown4 *)(iVar2 + 0x2f20));
        }
        if (((*(uint2 *)*pxVar1 & 2) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d850b18. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d850b70,xRam000000011d850b68,param_1,xRam000000011d850ba8,
                     iRam000000011d850b58 + param_1 * 0x8000 + 0x202f24,*(xunknown4 *)(iVar2 + 0x2f24),
                     *(xunknown4 *)(iVar2 + 0x2f24));
          return;
        }
      }
    }
  }
  return;
}
