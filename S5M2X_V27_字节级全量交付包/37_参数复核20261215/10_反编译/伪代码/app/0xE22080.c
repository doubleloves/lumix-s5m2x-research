
void F_E22080(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d859ff0,xRam000000011d859fe8,param_1,xRam000000011d859fe0);
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a000,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207800,*(xunknown4 *)(iVar2 + 0x7800),
                 *(xunknown4 *)(iVar2 + 0x7800));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a018,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207804,*(xunknown4 *)(iVar2 + 0x7804),
                 *(xunknown4 *)(iVar2 + 0x7804));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a020,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207808,*(xunknown4 *)(iVar2 + 0x7808),
                 *(xunknown4 *)(iVar2 + 0x7808));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a028,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x20780c,*(xunknown4 *)(iVar2 + 0x780c),
                 *(xunknown4 *)(iVar2 + 0x780c));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a030,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207810,*(xunknown4 *)(iVar2 + 0x7810),
                 *(xunknown4 *)(iVar2 + 0x7810));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a038,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207814,*(xunknown4 *)(iVar2 + 0x7814),
                 *(xunknown4 *)(iVar2 + 0x7814));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a040,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207818,*(xunknown4 *)(iVar2 + 0x7818),
                 *(xunknown4 *)(iVar2 + 0x7818));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a048,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x20781c,*(xunknown4 *)(iVar2 + 0x781c),
                 *(xunknown4 *)(iVar2 + 0x781c));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a050,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207840,*(xunknown4 *)(iVar2 + 0x7840),
                 *(xunknown4 *)(iVar2 + 0x7840));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a058,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207844,*(xunknown4 *)(iVar2 + 0x7844),
                 *(xunknown4 *)(iVar2 + 0x7844));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a060,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207848,*(xunknown4 *)(iVar2 + 0x7848),
                 *(xunknown4 *)(iVar2 + 0x7848));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a068,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x20784c,*(xunknown4 *)(iVar2 + 0x784c),
                 *(xunknown4 *)(iVar2 + 0x784c));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a070,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207850,*(xunknown4 *)(iVar2 + 0x7850),
                 *(xunknown4 *)(iVar2 + 0x7850));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a078,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207854,*(xunknown4 *)(iVar2 + 0x7854),
                 *(xunknown4 *)(iVar2 + 0x7854));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a080,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207880,*(xunknown4 *)(iVar2 + 0x7880),
                 *(xunknown4 *)(iVar2 + 0x7880));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a088,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207884,*(xunknown4 *)(iVar2 + 0x7884),
                 *(xunknown4 *)(iVar2 + 0x7884));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a090,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207888,*(xunknown4 *)(iVar2 + 0x7888),
                 *(xunknown4 *)(iVar2 + 0x7888));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a098,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x20788c,*(xunknown4 *)(iVar2 + 0x788c),
                 *(xunknown4 *)(iVar2 + 0x788c));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0a0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207890,*(xunknown4 *)(iVar2 + 0x7890),
                 *(xunknown4 *)(iVar2 + 0x7890));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0a8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207894,*(xunknown4 *)(iVar2 + 0x7894),
                 *(xunknown4 *)(iVar2 + 0x7894));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0b0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078a0,*(xunknown4 *)(iVar2 + 0x78a0),
                 *(xunknown4 *)(iVar2 + 0x78a0));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0b8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078a8,*(xunknown4 *)(iVar2 + 0x78a8),
                 *(xunknown4 *)(iVar2 + 0x78a8));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0c0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078ac,*(xunknown4 *)(iVar2 + 0x78ac),
                 *(xunknown4 *)(iVar2 + 0x78ac));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0c8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078b0,*(xunknown4 *)(iVar2 + 0x78b0),
                 *(xunknown4 *)(iVar2 + 0x78b0));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0d0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078b4,*(xunknown4 *)(iVar2 + 0x78b4),
                 *(xunknown4 *)(iVar2 + 0x78b4));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0d8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078b8,*(xunknown4 *)(iVar2 + 0x78b8),
                 *(xunknown4 *)(iVar2 + 0x78b8));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0e0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078c0,*(xunknown4 *)(iVar2 + 0x78c0),
                 *(xunknown4 *)(iVar2 + 0x78c0));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0e8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078c4,*(xunknown4 *)(iVar2 + 0x78c4),
                 *(xunknown4 *)(iVar2 + 0x78c4));
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a0f0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2078c8,*(xunknown4 *)(iVar2 + 0x78c8),
                 *(xunknown4 *)(iVar2 + 0x78c8));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a0f8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207900,*(xunknown8 *)(iVar2 + 0x7900),
                 *(xunknown8 *)(iVar2 + 0x7900));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a108,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207908,*(xunknown8 *)(iVar2 + 0x7908),
                   *(xunknown8 *)(iVar2 + 0x7908));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a110,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207910,*(xunknown8 *)(iVar2 + 0x7910),
                   *(xunknown8 *)(iVar2 + 0x7910));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a118,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207918,*(xunknown8 *)(iVar2 + 31000),
                 *(xunknown8 *)(iVar2 + 31000));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a120,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207920,*(xunknown8 *)(iVar2 + 0x7920),
                 *(xunknown8 *)(iVar2 + 0x7920));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a128,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207928,*(xunknown8 *)(iVar2 + 0x7928),
                   *(xunknown8 *)(iVar2 + 0x7928));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a130,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207930,*(xunknown8 *)(iVar2 + 0x7930),
                   *(xunknown8 *)(iVar2 + 0x7930));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a138,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207938,*(xunknown8 *)(iVar2 + 0x7938),
                 *(xunknown8 *)(iVar2 + 0x7938));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a140,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207940,*(xunknown8 *)(iVar2 + 0x7940),
                 *(xunknown8 *)(iVar2 + 0x7940));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a148,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207948,*(xunknown8 *)(iVar2 + 0x7948),
                   *(xunknown8 *)(iVar2 + 0x7948));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a150,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207950,*(xunknown8 *)(iVar2 + 0x7950),
                   *(xunknown8 *)(iVar2 + 0x7950));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a158,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207958,*(xunknown8 *)(iVar2 + 0x7958),
                 *(xunknown8 *)(iVar2 + 0x7958));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a160,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207960,*(xunknown8 *)(iVar2 + 0x7960),
                 *(xunknown8 *)(iVar2 + 0x7960));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a168,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207968,*(xunknown8 *)(iVar2 + 0x7968),
                   *(xunknown8 *)(iVar2 + 0x7968));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a170,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207970,*(xunknown8 *)(iVar2 + 0x7970),
                   *(xunknown8 *)(iVar2 + 0x7970));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a178,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207978,*(xunknown8 *)(iVar2 + 0x7978),
                 *(xunknown8 *)(iVar2 + 0x7978));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a180,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207980,*(xunknown8 *)(iVar2 + 0x7980),
                 *(xunknown8 *)(iVar2 + 0x7980));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a188,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207988,*(xunknown8 *)(iVar2 + 0x7988),
                   *(xunknown8 *)(iVar2 + 0x7988));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a190,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207990,*(xunknown8 *)(iVar2 + 0x7990),
                   *(xunknown8 *)(iVar2 + 0x7990));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a198,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207998,*(xunknown8 *)(iVar2 + 0x7998),
                 *(xunknown8 *)(iVar2 + 0x7998));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1a0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2079a0,*(xunknown8 *)(iVar2 + 0x79a0),
                 *(xunknown8 *)(iVar2 + 0x79a0));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1a8,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x2079a8,*(xunknown8 *)(iVar2 + 0x79a8),
                   *(xunknown8 *)(iVar2 + 0x79a8));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1b0,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x2079b0,*(xunknown8 *)(iVar2 + 0x79b0),
                   *(xunknown8 *)(iVar2 + 0x79b0));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1b8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x2079b8,*(xunknown8 *)(iVar2 + 0x79b8),
                 *(xunknown8 *)(iVar2 + 0x79b8));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1c0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a00,*(xunknown8 *)(iVar2 + 0x7a00),
                 *(xunknown8 *)(iVar2 + 0x7a00));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1c8,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a08,*(xunknown8 *)(iVar2 + 0x7a08),
                   *(xunknown8 *)(iVar2 + 0x7a08));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1d0,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a10,*(xunknown8 *)(iVar2 + 0x7a10),
                   *(xunknown8 *)(iVar2 + 0x7a10));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1d8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a18,*(xunknown8 *)(iVar2 + 0x7a18),
                 *(xunknown8 *)(iVar2 + 0x7a18));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1e0,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a20,*(xunknown8 *)(iVar2 + 0x7a20),
                 *(xunknown8 *)(iVar2 + 0x7a20));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1e8,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a28,*(xunknown8 *)(iVar2 + 0x7a28),
                   *(xunknown8 *)(iVar2 + 0x7a28));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1f0,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a30,*(xunknown8 *)(iVar2 + 0x7a30),
                   *(xunknown8 *)(iVar2 + 0x7a30));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a1f8,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a38,*(xunknown8 *)(iVar2 + 0x7a38),
                 *(xunknown8 *)(iVar2 + 0x7a38));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a200,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a40,*(xunknown8 *)(iVar2 + 0x7a40),
                 *(xunknown8 *)(iVar2 + 0x7a40));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a208,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a48,*(xunknown8 *)(iVar2 + 0x7a48),
                   *(xunknown8 *)(iVar2 + 0x7a48));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a210,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a50,*(xunknown8 *)(iVar2 + 0x7a50),
                   *(xunknown8 *)(iVar2 + 0x7a50));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a218,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a58,*(xunknown8 *)(iVar2 + 0x7a58),
                 *(xunknown8 *)(iVar2 + 0x7a58));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a220,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a60,*(xunknown8 *)(iVar2 + 0x7a60),
                 *(xunknown8 *)(iVar2 + 0x7a60));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a228,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a68,*(xunknown8 *)(iVar2 + 0x7a68),
                   *(xunknown8 *)(iVar2 + 0x7a68));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a230,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a70,*(xunknown8 *)(iVar2 + 0x7a70),
                   *(xunknown8 *)(iVar2 + 0x7a70));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a238,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a78,*(xunknown8 *)(iVar2 + 0x7a78),
                 *(xunknown8 *)(iVar2 + 0x7a78));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a240,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a80,*(xunknown8 *)(iVar2 + 0x7a80),
                 *(xunknown8 *)(iVar2 + 0x7a80));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a248,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a88,*(xunknown8 *)(iVar2 + 0x7a88),
                   *(xunknown8 *)(iVar2 + 0x7a88));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a250,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a90,*(xunknown8 *)(iVar2 + 0x7a90),
                   *(xunknown8 *)(iVar2 + 0x7a90));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a258,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207a98,*(xunknown8 *)(iVar2 + 0x7a98),
                 *(xunknown8 *)(iVar2 + 0x7a98));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a260,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207aa0,*(xunknown8 *)(iVar2 + 0x7aa0),
                 *(xunknown8 *)(iVar2 + 0x7aa0));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a268,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207aa8,*(xunknown8 *)(iVar2 + 0x7aa8),
                   *(xunknown8 *)(iVar2 + 0x7aa8));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a270,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207ab0,*(xunknown8 *)(iVar2 + 0x7ab0),
                   *(xunknown8 *)(iVar2 + 0x7ab0));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a100,xRam000000011d85a008,param_1,xRam000000011d85a278,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207ab8,*(xunknown8 *)(iVar2 + 0x7ab8),
                 *(xunknown8 *)(iVar2 + 0x7ab8));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a280,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c00,*(xunknown4 *)(iVar2 + 0x7c00),
                 *(xunknown4 *)(iVar2 + 0x7c00));
    }
    pxVar1 = pxRam000000011d859fd8;
    if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a288,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c04,*(xunknown4 *)(iVar2 + 0x7c04),
                   *(xunknown4 *)(iVar2 + 0x7c04));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a290,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c08,*(xunknown4 *)(iVar2 + 0x7c08),
                   *(xunknown4 *)(iVar2 + 0x7c08));
      }
    }
  }
  pxVar1 = pxRam000000011d859fd8;
  if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a298,
                 iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c0c,*(xunknown4 *)(iVar2 + 0x7c0c),
                 *(xunknown4 *)(iVar2 + 0x7c0c));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a2a0,
                   iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c10,*(xunknown4 *)(iVar2 + 0x7c10),
                   *(xunknown4 *)(iVar2 + 0x7c10));
      }
      pxVar1 = pxRam000000011d859fd8;
      if ((*(uint2 *)*pxRam000000011d859fd8 >> 1 & 1) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a2a8,
                     iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c14,*(xunknown4 *)(iVar2 + 0x7c14),
                     *(xunknown4 *)(iVar2 + 0x7c14));
        }
        if (((*(uint2 *)*pxVar1 & 2) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d859fb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d85a010,xRam000000011d85a008,param_1,xRam000000011d85a2b0,
                     iRam000000011d859ff8 + param_1 * 0x8000 + 0x207c18,*(xunknown4 *)(iVar2 + 0x7c18),
                     *(xunknown4 *)(iVar2 + 0x7c18));
          return;
        }
      }
    }
  }
  return;
}
