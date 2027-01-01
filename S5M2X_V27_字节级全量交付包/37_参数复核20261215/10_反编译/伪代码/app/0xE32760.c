
void F_E32760(uint8 param_1,xunknown4 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  
  param_1 = param_1 & 0xffffffff;
  if (((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) &&
     (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d869f10,xRam000000011d869f08,param_1,xRam000000011d869f00);
  }
  if ((param_2 == (xunknown4 *)0x0) || ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) == 0)) {
    return;
  }
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)
              (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f20,
               iRam000000011d869f18 + param_1 * 0x1000,*param_2,*param_2);
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f38,
                 iRam000000011d869f18 + param_1 * 0x1000 + 4,param_2[1],param_2[1]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f40,
                 iRam000000011d869f18 + param_1 * 0x1000 + 8,param_2[2],param_2[2]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f48,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0xc,param_2[3],param_2[3]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f50,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x10,param_2[4],param_2[4]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f58,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x14,param_2[5],param_2[5]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f60,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x18,param_2[6],param_2[6]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f68,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x1c,param_2[7],param_2[7]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f70,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x40,param_2[0x10],param_2[0x10]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f78,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x44,param_2[0x11],param_2[0x11]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f80,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x48,param_2[0x12],param_2[0x12]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f88,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x4c,param_2[0x13],param_2[0x13]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f90,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x50,param_2[0x14],param_2[0x14]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869f98,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x54,param_2[0x15],param_2[0x15]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fa0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x80,param_2[0x20],param_2[0x20]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fa8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x84,param_2[0x21],param_2[0x21]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fb0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x88,param_2[0x22],param_2[0x22]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fb8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x8c,param_2[0x23],param_2[0x23]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fc0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x90,param_2[0x24],param_2[0x24]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fc8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x94,param_2[0x25],param_2[0x25]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fd0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0xa0,param_2[0x28],param_2[0x28]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d869fd8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0xa8,*(xunknown8 *)(param_2 + 0x2a),
                 *(xunknown8 *)(param_2 + 0x2a));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869fe8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0xb0,param_2[0x2c],param_2[0x2c]);
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869ff0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0xb4,param_2[0x2d],param_2[0x2d]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d869ff8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0xb8,param_2[0x2e],param_2[0x2e]);
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a000,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0xc0,param_2[0x30],param_2[0x30]);
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a008,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0xc4,param_2[0x31],param_2[0x31]);
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a010,
                 iRam000000011d869f18 + param_1 * 0x1000 + 200,param_2[0x32],param_2[0x32]);
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a018,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x100,*(xunknown8 *)(param_2 + 0x40),
                 *(xunknown8 *)(param_2 + 0x40));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a020,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x108,*(xunknown8 *)(param_2 + 0x42),
                   *(xunknown8 *)(param_2 + 0x42));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a028,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x110,*(xunknown8 *)(param_2 + 0x44),
                   *(xunknown8 *)(param_2 + 0x44));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a030,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x118,*(xunknown8 *)(param_2 + 0x46),
                 *(xunknown8 *)(param_2 + 0x46));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a038,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x120,*(xunknown8 *)(param_2 + 0x48),
                 *(xunknown8 *)(param_2 + 0x48));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a040,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x128,*(xunknown8 *)(param_2 + 0x4a),
                   *(xunknown8 *)(param_2 + 0x4a));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a048,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x130,*(xunknown8 *)(param_2 + 0x4c),
                   *(xunknown8 *)(param_2 + 0x4c));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a050,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x138,*(xunknown8 *)(param_2 + 0x4e),
                 *(xunknown8 *)(param_2 + 0x4e));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a058,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x140,*(xunknown8 *)(param_2 + 0x50),
                 *(xunknown8 *)(param_2 + 0x50));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a060,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x148,*(xunknown8 *)(param_2 + 0x52),
                   *(xunknown8 *)(param_2 + 0x52));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a068,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x150,*(xunknown8 *)(param_2 + 0x54),
                   *(xunknown8 *)(param_2 + 0x54));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a070,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x158,*(xunknown8 *)(param_2 + 0x56),
                 *(xunknown8 *)(param_2 + 0x56));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a078,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x160,*(xunknown8 *)(param_2 + 0x58),
                 *(xunknown8 *)(param_2 + 0x58));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a080,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x168,*(xunknown8 *)(param_2 + 0x5a),
                   *(xunknown8 *)(param_2 + 0x5a));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a088,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x170,*(xunknown8 *)(param_2 + 0x5c),
                   *(xunknown8 *)(param_2 + 0x5c));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a090,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x178,*(xunknown8 *)(param_2 + 0x5e),
                 *(xunknown8 *)(param_2 + 0x5e));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a098,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x200,*(xunknown8 *)(param_2 + 0x80),
                 *(xunknown8 *)(param_2 + 0x80));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0a0,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x208,*(xunknown8 *)(param_2 + 0x82),
                   *(xunknown8 *)(param_2 + 0x82));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0a8,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x210,*(xunknown8 *)(param_2 + 0x84),
                   *(xunknown8 *)(param_2 + 0x84));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0b0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x218,*(xunknown8 *)(param_2 + 0x86),
                 *(xunknown8 *)(param_2 + 0x86));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0b8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x220,*(xunknown8 *)(param_2 + 0x88),
                 *(xunknown8 *)(param_2 + 0x88));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0c0,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x228,*(xunknown8 *)(param_2 + 0x8a),
                   *(xunknown8 *)(param_2 + 0x8a));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0c8,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x230,*(xunknown8 *)(param_2 + 0x8c),
                   *(xunknown8 *)(param_2 + 0x8c));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0d0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x238,*(xunknown8 *)(param_2 + 0x8e),
                 *(xunknown8 *)(param_2 + 0x8e));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0d8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x240,*(xunknown8 *)(param_2 + 0x90),
                 *(xunknown8 *)(param_2 + 0x90));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0e0,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x248,*(xunknown8 *)(param_2 + 0x92),
                   *(xunknown8 *)(param_2 + 0x92));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0e8,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x250,*(xunknown8 *)(param_2 + 0x94),
                   *(xunknown8 *)(param_2 + 0x94));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0f0,
                 iRam000000011d869f18 + param_1 * 0x1000 + 600,*(xunknown8 *)(param_2 + 0x96),
                 *(xunknown8 *)(param_2 + 0x96));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a0f8,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x260,*(xunknown8 *)(param_2 + 0x98),
                 *(xunknown8 *)(param_2 + 0x98));
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a100,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x268,*(xunknown8 *)(param_2 + 0x9a),
                   *(xunknown8 *)(param_2 + 0x9a));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a108,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x270,*(xunknown8 *)(param_2 + 0x9c),
                   *(xunknown8 *)(param_2 + 0x9c));
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869fe0,xRam000000011d869f28,param_1,xRam000000011d86a110,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x278,*(xunknown8 *)(param_2 + 0x9e),
                 *(xunknown8 *)(param_2 + 0x9e));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a118,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x400,param_2[0x100],param_2[0x100]);
    }
    pxVar1 = pxRam000000011d869ef8;
    if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a120,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x404,param_2[0x101],param_2[0x101]);
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a128,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x408,param_2[0x102],param_2[0x102]);
      }
    }
  }
  pxVar1 = pxRam000000011d869ef8;
  if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a130,
                 iRam000000011d869f18 + param_1 * 0x1000 + 0x40c,param_2[0x103],param_2[0x103]);
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a138,
                   iRam000000011d869f18 + param_1 * 0x1000 + 0x410,param_2[0x104],param_2[0x104]);
      }
      pxVar1 = pxRam000000011d869ef8;
      if ((*(uint2 *)*pxRam000000011d869ef8 >> 1 & 1) != 0) {
        UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
        if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a140,
                     iRam000000011d869f18 + param_1 * 0x1000 + 0x414,param_2[0x105],param_2[0x105]);
        }
        if (((*(uint2 *)*pxVar1 & 2) != 0) &&
           (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d869ee0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)
                    (xRam000000011d869f30,xRam000000011d869f28,param_1,xRam000000011d86a148,
                     iRam000000011d869f18 + param_1 * 0x1000 + 0x418,param_2[0x106],param_2[0x106]);
          return;
        }
      }
    }
  }
  return;
}
