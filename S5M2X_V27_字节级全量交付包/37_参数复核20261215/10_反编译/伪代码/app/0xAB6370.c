
uint4 F_AB6370(int4 param_1,char param_2,xunknown2 *param_3)

{
  uint4 uVar1;
  int2 *piVar2;
  uint4 uVar3;
  uint8 uVar4;
  int8 iVar5;
  
  if (param_1 - 1U < 0x23) {
    if (param_2 == '\0') {
      func_0x00011ca3784c(*pxRam000000011d4ec610,0xffffffff);
      if (param_3 == (xunknown2 *)0x0) {
        uVar1 = 2;
      }
      else {
        uVar3 = 0;
        piVar2 = (int2 *)(iRam000000011d4ec618 + 4);
        do {
          if (*piVar2 == -1) {
            *param_3 = (int2)uVar3;
            uVar1 = F_AB55B0(uVar3 & 0xffff,param_1);
            if (uVar1 == 0) {
              iVar5 = iRam000000011d4ec618 + (int8)(int4)uVar3 * 0xd0;
              *(xunknown2 *)(iVar5 + 4) = *param_3;
              *(int4 *)(iVar5 + 8) = param_1;
            }
            goto code_r0x00011d4ec4fc;
          }
          uVar3 = uVar3 + 1;
          piVar2 = piVar2 + 0x68;
        } while (uVar3 != 4);
        uVar1 = 9;
      }
code_r0x00011d4ec4fc:
      func_0x00011ca3772c(*pxRam000000011d4ec610);
      return uVar1;
    }
    func_0x00011ca3784c(*pxRam000000011d4ec600,0xffffffff);
    if (param_3 == (xunknown2 *)0x0) {
      uVar1 = 2;
    }
    else {
      uVar3 = 0;
      piVar2 = (int2 *)(iRam000000011d4ec620 + 4);
      do {
        if (*piVar2 == -1) {
          uVar1 = (uVar3 & 0xffff) + 4;
          *param_3 = (int2)uVar1;
          uVar1 = F_AB55B0(uVar1 & 0xffff,param_1);
          if (uVar1 == 0) {
            iVar5 = iRam000000011d4ec620 + (int8)(int4)uVar3 * 0xd0;
            *(xunknown2 *)(iVar5 + 4) = *param_3;
            *(int4 *)(iVar5 + 8) = param_1;
          }
          goto code_r0x00011d4ec3f4;
        }
        uVar3 = uVar3 + 1;
        piVar2 = piVar2 + 0x68;
      } while (uVar3 != 4);
      uVar1 = 9;
    }
code_r0x00011d4ec3f4:
    func_0x00011ca3772c(*pxRam000000011d4ec600);
  }
  else {
    uVar1 = 2;
    if (param_1 - 0x24U < 0x26) {
      func_0x00011ca3784c(*pxRam000000011d4ec608,0xffffffff);
      if (param_3 != (xunknown2 *)0x0) {
        uVar4 = 0;
        piVar2 = (int2 *)(iRam000000011d4ec628 + 4);
        do {
          if (*piVar2 == -1) {
            uVar1 = (int4)uVar4 + 8;
            *param_3 = (int2)uVar1;
            uVar1 = F_AB55B0(uVar1 & 0xffff,param_1);
            if (uVar1 == 0) {
              iVar5 = iRam000000011d4ec628 + uVar4 * 0xa0;
              *(xunknown2 *)(iVar5 + 4) = *param_3;
              *(int4 *)(iVar5 + 8) = param_1;
              uVar1 = 0;
            }
            else {
              uVar1 = uVar1 & 0xffff;
            }
            goto code_r0x00011d4ec480;
          }
          uVar1 = (int4)uVar4 + 1;
          uVar4 = (uint8)uVar1;
          piVar2 = piVar2 + 0x50;
        } while (uVar1 != 8);
        uVar1 = 9;
      }
code_r0x00011d4ec480:
      func_0x00011ca3772c(*pxRam000000011d4ec608);
      return uVar1;
    }
  }
  return uVar1;
}
