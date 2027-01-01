
void F_E35EE0(uint8 param_1,int8 param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  
  param_1 = param_1 & 0xffffffff;
  if (((*(uint2 *)*pxRam000000011d86c228 >> 1 & 1) != 0) &&
     (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d86c240,xRam000000011d86c238,param_1,xRam000000011d86c230);
  }
  if ((param_2 != 0) && ((*(uint2 *)*pxRam000000011d86c228 >> 1 & 1) != 0)) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c250,
                 iRam000000011d86c248 + param_1 * 0x1000 + 0xe20,*(xunknown4 *)(param_2 + 0xe20),
                 *(xunknown4 *)(param_2 + 0xe20));
    }
    pxVar1 = pxRam000000011d86c228;
    if ((*(uint2 *)*pxRam000000011d86c228 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c268,
                   iRam000000011d86c248 + param_1 * 0x1000 + 0xe24,*(xunknown4 *)(param_2 + 0xe24),
                   *(xunknown4 *)(param_2 + 0xe24));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c270,
                   iRam000000011d86c248 + param_1 * 0x1000 + 0xe28,*(xunknown4 *)(param_2 + 0xe28),
                   *(xunknown4 *)(param_2 + 0xe28));
      }
    }
    pxVar1 = pxRam000000011d86c228;
    if ((*(uint2 *)*pxRam000000011d86c228 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c278,
                   iRam000000011d86c248 + param_1 * 0x1000 + 0xe2c,*(xunknown4 *)(param_2 + 0xe2c),
                   *(xunknown4 *)(param_2 + 0xe2c));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c280,
                   iRam000000011d86c248 + param_1 * 0x1000 + 0xe30,*(xunknown4 *)(param_2 + 0xe30),
                   *(xunknown4 *)(param_2 + 0xe30));
      }
    }
    pxVar1 = pxRam000000011d86c228;
    if ((*(uint2 *)*pxRam000000011d86c228 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c288,
                   iRam000000011d86c248 + param_1 * 0x1000 + 0xe34,*(xunknown4 *)(param_2 + 0xe34),
                   *(xunknown4 *)(param_2 + 0xe34));
      }
      if ((*(uint2 *)*pxVar1 & 2) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c290,
                     iRam000000011d86c248 + param_1 * 0x1000 + 0xe38,*(xunknown4 *)(param_2 + 0xe38),
                     *(xunknown4 *)(param_2 + 0xe38));
        }
        if (((*(uint2 *)*pxRam000000011d86c228 >> 1 & 1) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86c21c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d86c260,xRam000000011d86c258,param_1,xRam000000011d86c298,
                     iRam000000011d86c248 + param_1 * 0x1000 + 0xe3c,*(xunknown4 *)(param_2 + 0xe3c),
                     *(xunknown4 *)(param_2 + 0xe3c));
          return;
        }
      }
    }
  }
  return;
}
