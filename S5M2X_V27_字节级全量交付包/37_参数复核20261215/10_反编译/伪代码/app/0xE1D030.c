
void F_E1D030(uint8 param_1,int8 *param_2)

{
  xunknown8 *pxVar1;
  code *UNRECOVERED_JUMPTABLE;
  int8 iVar2;
  
  if (param_2 == (int8 *)0x0) {
    return;
  }
  iVar2 = *param_2;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) == 0) {
    return;
  }
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d853868,xRam000000011d853860,param_1,xRam000000011d853858);
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853878,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203600,*(xunknown4 *)(iVar2 + 0x3600),
                 *(xunknown4 *)(iVar2 + 0x3600));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853890,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203604,*(xunknown4 *)(iVar2 + 0x3604),
                 *(xunknown4 *)(iVar2 + 0x3604));
    }
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853898,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203608,*(xunknown4 *)(iVar2 + 0x3608),
                 *(xunknown4 *)(iVar2 + 0x3608));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d8538a0,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x20360c,*(xunknown4 *)(iVar2 + 0x360c),
                 *(xunknown4 *)(iVar2 + 0x360c));
    }
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d8538a8,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203610,*(xunknown4 *)(iVar2 + 0x3610),
                 *(xunknown4 *)(iVar2 + 0x3610));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d8538b0,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203614,*(xunknown4 *)(iVar2 + 0x3614),
                 *(xunknown4 *)(iVar2 + 0x3614));
    }
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d8538b8,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203618,*(xunknown4 *)(iVar2 + 0x3618),
                 *(xunknown4 *)(iVar2 + 0x3618));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d8538c0,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x20361c,*(xunknown4 *)(iVar2 + 0x361c),
                 *(xunknown4 *)(iVar2 + 0x361c));
    }
    pxVar1 = pxRam000000011d853850;
    if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d8538c8,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203620,*(xunknown4 *)(iVar2 + 0x3620),
                   *(xunknown4 *)(iVar2 + 0x3620));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d8538d0,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203640,*(xunknown8 *)(iVar2 + 0x3640),
                   *(xunknown8 *)(iVar2 + 0x3640));
      }
    }
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d8538e0,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203648,*(xunknown8 *)(iVar2 + 0x3648),
                 *(xunknown8 *)(iVar2 + 0x3648));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d8538e8,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203650,*(xunknown8 *)(iVar2 + 0x3650),
                 *(xunknown8 *)(iVar2 + 0x3650));
    }
    pxVar1 = pxRam000000011d853850;
    if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d8538f0,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203658,*(xunknown8 *)(iVar2 + 0x3658),
                   *(xunknown8 *)(iVar2 + 0x3658));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d8538f8,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203660,*(xunknown8 *)(iVar2 + 0x3660),
                   *(xunknown8 *)(iVar2 + 0x3660));
      }
    }
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d853900,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203668,*(xunknown8 *)(iVar2 + 0x3668),
                 *(xunknown8 *)(iVar2 + 0x3668));
    }
    if ((*(uint2 *)*pxVar1 & 2) == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d853908,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203670,*(xunknown8 *)(iVar2 + 0x3670),
                 *(xunknown8 *)(iVar2 + 0x3670));
    }
    pxVar1 = pxRam000000011d853850;
    if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d8538d8,xRam000000011d853880,param_1,xRam000000011d853910,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203678,*(xunknown8 *)(iVar2 + 0x3678),
                   *(xunknown8 *)(iVar2 + 0x3678));
      }
      if ((*(uint2 *)*pxVar1 & 2) == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853918,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203680,*(xunknown4 *)(iVar2 + 0x3680),
                   *(xunknown4 *)(iVar2 + 0x3680));
      }
    }
  }
  pxVar1 = pxRam000000011d853850;
  if ((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853920,
                 iRam000000011d853870 + param_1 * 0x8000 + 0x203684,*(xunknown4 *)(iVar2 + 0x3684),
                 *(xunknown4 *)(iVar2 + 0x3684));
    }
    if ((*(uint2 *)*pxVar1 & 2) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853928,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x203688,*(xunknown4 *)(iVar2 + 0x3688),
                   *(xunknown4 *)(iVar2 + 0x3688));
      }
      if (((*(uint2 *)*pxRam000000011d853850 >> 1 & 1) != 0) &&
         (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d853834. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d853888,xRam000000011d853880,param_1,xRam000000011d853930,
                   iRam000000011d853870 + param_1 * 0x8000 + 0x20368c,*(xunknown4 *)(iVar2 + 0x368c),
                   *(xunknown4 *)(iVar2 + 0x368c));
        return;
      }
    }
  }
  return;
}
