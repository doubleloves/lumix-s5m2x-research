
void F_E2DC90(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d8642a0,xRam000000011d864298,param_1,xRam000000011d864290);
  }
  pxVar1 = pxRam000000011d864288;
  if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642b0,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201800,*(xunknown4 *)(iVar2 + 0x1800),
                 *(xunknown4 *)(iVar2 + 0x1800));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642c8,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201804,*(xunknown4 *)(iVar2 + 0x1804),
                 *(xunknown4 *)(iVar2 + 0x1804));
    }
  }
  pxVar1 = pxRam000000011d864288;
  if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642d0,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201808,*(xunknown4 *)(iVar2 + 0x1808),
                 *(xunknown4 *)(iVar2 + 0x1808));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642d8,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x20180c,*(xunknown4 *)(iVar2 + 0x180c),
                 *(xunknown4 *)(iVar2 + 0x180c));
    }
  }
  pxVar1 = pxRam000000011d864288;
  if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642e0,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201810,*(xunknown4 *)(iVar2 + 0x1810),
                 *(xunknown4 *)(iVar2 + 0x1810));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642e8,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201814,*(xunknown4 *)(iVar2 + 0x1814),
                 *(xunknown4 *)(iVar2 + 0x1814));
    }
    pxVar1 = pxRam000000011d864288;
    if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642f0,
                   iRam000000011d8642a8 + param_1 * 0x8000 + 0x201818,*(xunknown4 *)(iVar2 + 0x1818),
                   *(xunknown4 *)(iVar2 + 0x1818));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d8642f8,
                   iRam000000011d8642a8 + param_1 * 0x8000 + 0x20181c,*(xunknown4 *)(iVar2 + 0x181c),
                   *(xunknown4 *)(iVar2 + 0x181c));
      }
    }
  }
  pxVar1 = pxRam000000011d864288;
  if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864300,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201820,*(xunknown4 *)(iVar2 + 0x1820),
                 *(xunknown4 *)(iVar2 + 0x1820));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864308,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201824,*(xunknown4 *)(iVar2 + 0x1824),
                 *(xunknown4 *)(iVar2 + 0x1824));
    }
    pxVar1 = pxRam000000011d864288;
    if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864310,
                   iRam000000011d8642a8 + param_1 * 0x8000 + 0x201830,*(xunknown4 *)(iVar2 + 0x1830),
                   *(xunknown4 *)(iVar2 + 0x1830));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864318,
                   iRam000000011d8642a8 + param_1 * 0x8000 + 0x201834,*(xunknown4 *)(iVar2 + 0x1834),
                   *(xunknown4 *)(iVar2 + 0x1834));
      }
    }
  }
  pxVar1 = pxRam000000011d864288;
  if ((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864320,
                 iRam000000011d8642a8 + param_1 * 0x8000 + 0x201838,*(xunknown4 *)(iVar2 + 0x1838),
                 *(xunknown4 *)(iVar2 + 0x1838));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864328,
                   iRam000000011d8642a8 + param_1 * 0x8000 + 0x20183c,*(xunknown4 *)(iVar2 + 0x183c),
                   *(xunknown4 *)(iVar2 + 0x183c));
      }
      if (((*(uint2 *)*pxRam000000011d864288 >> 1 & 1) != 0) &&
         (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86426c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8642c0,xRam000000011d8642b8,param_1,xRam000000011d864330,
                   iRam000000011d8642a8 + param_1 * 0x8000 + 0x201840,*(xunknown4 *)(iVar2 + 0x1840),
                   *(xunknown4 *)(iVar2 + 0x1840));
        return;
      }
    }
  }
  return;
}
