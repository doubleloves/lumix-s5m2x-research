
xunknown8 F_ACDFB0(uint4 *param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  int4 iVar3;
  code *pcVar4;
  uint8 uVar5;
  int8 iVar6;
  xunknown4 xStack_28;
  xunknown2 xStack_24;
  uint8 uStack_20;
  xunknown4 xStack_18;
  xunknown1 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  uVar1 = *param_1;
  if (3 < uVar1) {
    if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 2;
    }
    (*pcVar4)(xRam000000011d504688,0x878,xRam000000011d504680,*param_1);
    return 2;
  }
  uVar2 = param_1[1];
  if (uVar2 == 3) {
code_r0x00011d504060:
    *(uint4 *)(iRam000000011d504690 + (uint8)uVar1 * 0x38) = uVar2;
  }
  else {
    if (3 < uVar2) {
      if (uVar2 != 5) {
        if (uVar2 < 5) {
          *(xunknown4 *)(iRam000000011d504690 + (uint8)uVar1 * 0x38) = 4;
          goto code_r0x00011d504078;
        }
        if (uVar2 != 6) {
          if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar4 = (code *)func_0x00011ca368dc();
          if (pcVar4 == (code *)0x0) {
            return 2;
          }
          (*pcVar4)(xRam000000011d504698,0x89b,xRam000000011d504680,param_1[1]);
          return 2;
        }
      }
      goto code_r0x00011d504060;
    }
    if (uVar2 == 1) goto code_r0x00011d504060;
    if (uVar2 < 2) {
      *(xunknown4 *)(iRam000000011d504690 + (uint8)uVar1 * 0x38) = 0;
    }
    else {
      *(xunknown4 *)(iRam000000011d504690 + (uint8)uVar1 * 0x38) = 2;
    }
  }
code_r0x00011d504078:
  uVar5 = (uint8)uVar1;
  uVar2 = param_1[2];
  if (uVar2 != 1) {
    if (uVar2 == 0) {
      *(xunknown4 *)(iRam000000011d504690 + uVar5 * 0x38 + 4) = 0;
      uVar2 = param_1[3];
      goto joined_r0x00011d5040a4;
    }
    if (uVar2 != 2) {
      if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 2;
      }
      (*pcVar4)(xRam000000011d5046a0,0x8ad,xRam000000011d504680,param_1[2]);
      return 2;
    }
  }
  *(uint4 *)(iRam000000011d504690 + uVar5 * 0x38 + 4) = uVar2;
  uVar2 = param_1[3];
joined_r0x00011d5040a4:
  if (uVar2 == 0) {
    *(xunknown4 *)(iRam000000011d504690 + uVar5 * 0x38 + 8) = 0;
  }
  else {
    if (uVar2 != 1) {
      if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 2;
      }
      (*pcVar4)(xRam000000011d5046a8,0x8bb,xRam000000011d504680,param_1[3]);
      return 2;
    }
    *(xunknown4 *)(iRam000000011d504690 + uVar5 * 0x38 + 8) = 1;
  }
  iVar6 = iRam000000011d504690 + uVar5 * 0x38;
  *(int2 *)(iVar6 + 0xc) = (int2)param_1[4];
  *(xunknown2 *)(iVar6 + 0xe) = *(xunknown2 *)((int8)param_1 + 0x12);
  *(int2 *)(iVar6 + 0x10) = (int2)param_1[5];
  *(xunknown2 *)(iVar6 + 0x12) = *(xunknown2 *)((int8)param_1 + 0x1a);
  *(xunknown2 *)(iVar6 + 0x14) = *(xunknown2 *)((int8)param_1 + 0x16);
  *(int2 *)(iVar6 + 0x16) = (int2)param_1[6];
  *(int2 *)(iVar6 + 0x18) = (int2)param_1[7];
  *(xunknown2 *)(iVar6 + 0x1a) = *(xunknown2 *)((int8)param_1 + 0x1e);
  *(int2 *)(iVar6 + 0x1c) = (int2)param_1[8];
  *(xunknown2 *)(iVar6 + 0x1e) = *(xunknown2 *)((int8)param_1 + 0x22);
  *(int2 *)(iVar6 + 0x20) = (int2)param_1[9];
  *(xunknown2 *)(iVar6 + 0x22) = *(xunknown2 *)((int8)param_1 + 0x26);
  *(int2 *)(iVar6 + 0x24) = (int2)param_1[10];
  *(xunknown2 *)(iVar6 + 0x26) = *(xunknown2 *)((int8)param_1 + 0x2a);
  *(int2 *)(iVar6 + 0x28) = (int2)param_1[0xb];
  *(xunknown2 *)(iVar6 + 0x2a) = *(xunknown2 *)((int8)param_1 + 0x2e);
  *(int2 *)(iVar6 + 0x2c) = (int2)param_1[0xc];
  *(xunknown2 *)(iVar6 + 0x2e) = *(xunknown2 *)((int8)param_1 + 0x32);
  *(int2 *)(iVar6 + 0x30) = (int2)param_1[0xd];
  *(xunknown2 *)(iVar6 + 0x32) = *(xunknown2 *)((int8)param_1 + 0x36);
  *(int2 *)(iVar6 + 0x34) = (int2)param_1[0xe];
  *(xunknown2 *)(iVar6 + 0x36) = *(xunknown2 *)((int8)param_1 + 0x3a);
  iVar3 = func_0x00011dad2100(uVar1);
  if (iVar3 == 0) {
    func_0x00011dad2460(uVar1);
    uVar2 = *param_1;
    if (uVar2 < 6) {
      if (param_1[0x10] == 0) {
        xStack_18 = 1;
      }
      else {
        if (param_1[0x10] != 1) {
          if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar4 = (code *)func_0x00011ca368dc();
          if (pcVar4 == (code *)0x0) {
            return 2;
          }
          (*pcVar4)(xRam000000011d5046b8,0x905,xRam000000011d504680,param_1[0x10]);
          return 2;
        }
        xStack_18 = 0;
      }
      xStack_14 = 0;
      if (param_1[0x11] == 0) {
        xStack_10 = 0;
      }
      else {
        if (param_1[0x11] != 1) {
          if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar4 = (code *)func_0x00011ca368dc();
          if (pcVar4 == (code *)0x0) {
            return 2;
          }
          (*pcVar4)(xRam000000011d5046c0,0x915,xRam000000011d504680,param_1[0x11]);
          return 2;
        }
        xStack_10 = 1;
      }
      xStack_c = 1;
      xStack_8 = 0;
      xStack_4 = 0;
      iVar3 = func_0x00011dad2700(uVar2,&xStack_18);
      if (iVar3 == 0) {
        if (param_1[0x12] == 0) {
          xStack_28 = 0;
        }
        else {
          if (param_1[0x12] != 1) {
            if ((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar4 = (code *)func_0x00011ca368dc();
            if (pcVar4 == (code *)0x0) {
              return 2;
            }
            (*pcVar4)(xRam000000011d5046d0,0x92d,xRam000000011d504680,param_1[0x12]);
            return 2;
          }
          xStack_28 = 1;
        }
        xStack_24 = (xunknown2)param_1[0x13];
        iVar3 = func_0x00011dac6b30(uVar1,&xStack_28);
        if (iVar3 == 0) {
          if (param_1[0x15] == 1) {
            uStack_20 = 1;
          }
          else {
            uStack_20 = 0x100000000;
          }
          if (param_1[0x16] == 1) {
            uStack_20 = uStack_20 | 0x10;
          }
          else {
            uStack_20 = uStack_20 | 0x1000000000;
          }
          if (param_1[0x17] == 1) {
            uStack_20 = uStack_20 | 0x100;
          }
          else {
            uStack_20 = uStack_20 | 0x10000000000;
          }
          iVar3 = func_0x00011dad2820(uVar2,&uStack_20);
          if (iVar3 == 0) {
            return 0;
          }
          if (((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) != 0) &&
             (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
            (*pcVar4)(xRam000000011d5046e0,0x953,xRam000000011d504680,iVar3);
            return 2;
          }
        }
        else if (((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) != 0) &&
                (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          (*pcVar4)(xRam000000011d5046d8,0x935,xRam000000011d504680,iVar3);
          return 2;
        }
      }
      else if (((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) != 0) &&
              (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d5046c8,0x91f,xRam000000011d504680,iVar3);
        return 2;
      }
    }
    else if (((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) != 0) &&
            (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d504688,0x8f6,xRam000000011d504680,*param_1);
      return 2;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d504678 >> 2 & 1) != 0) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d5046b0,0x8da,xRam000000011d504680,iVar3);
    return 2;
  }
  return 2;
}
