
/* WARNING: Type propagation algorithm not settling */

int4 F_1005370(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  int4 iVar4;
  int4 iVar5;
  int8 iVar6;
  uint4 uVar7;
  int8 iVar8;
  int8 iVar9;
  uint8 uVar10;
  code *pcStack_98;
  xunknown8 xStack_90;
  xunknown8 xStack_88;
  int8 iStack_80;
  uint8 uStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  int8 iStack_60;
  int8 iStack_58;
  uint8 uStack_50;
  uint8 uStack_48;
  int8 iStack_40;
  uint8 uStack_38;
  int8 iStack_30;
  int8 iStack_28;
  uint8 uStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  if (*(char *)(iRam000000011da3b740 + 0x684) == '\0') {
    return 5;
  }
  if (0xc < param_1) {
    return 3;
  }
  uVar10 = (uint8)param_1;
  iVar1 = iRam000000011da3b740 + uVar10 * 0x80;
  iVar4 = func_0x00011da36c80(iVar1);
  if (iVar4 != 0) {
    return 5;
  }
  iVar4 = func_0x00011da37360();
  if (iVar4 != 0) {
    return iVar4;
  }
  if (param_2 == (uint4 *)0x0) {
    return 3;
  }
  if (2 < *param_2) {
    return 3;
  }
  iVar9 = 0x11da3b000;
  xVar2 = *(xunknown4 *)(iRam000000011da3b748 + uVar10 * 4);
  iVar6 = *(int8 *)(param_2 + 4);
  if (iVar6 == 0) {
    iVar8 = *(int8 *)(param_2 + 6);
    if (iVar8 == 0) {
      return 3;
    }
    uVar7 = param_2[8];
    if (uVar7 == 0) {
      return 3;
    }
    xStack_18 = *(xunknown8 *)(iVar1 + 0x6c);
    xStack_10 = *(xunknown8 *)(iVar1 + 0x74);
    xStack_8 = xStack_10;
    if (param_1 < 4) {
code_r0x00011da3b474:
      uStack_20 = 0;
      iStack_28 = 0;
      iStack_30 = 0;
      uStack_38 = 0;
      iStack_40 = 0;
      uStack_48 = 0;
      uStack_50 = 0;
      iStack_58 = 0;
      iStack_60 = 0;
      xStack_68 = 0;
      xStack_70 = 0;
      xStack_88 = 0;
      if (*(char *)(iRam000000011da3b740 + uVar10 * 0x80 + 0x6a) == '\0') {
        pcStack_98 = pcRam000000011da3b768;
      }
      else {
        pcStack_98 = pcRam000000011da3b760;
      }
      if (iVar8 == 0) {
        iStack_80 = iVar6;
      }
      else {
        iStack_80 = iVar8;
      }
      xStack_90 = (uint8)(iVar8 != 0);
      uStack_78 = (uint8)uVar7;
      func_0x00011da3ad80(uVar10,(int8)&xStack_90 + 4,param_2);
    }
    else {
code_r0x00011da3b644:
      uStack_20 = 0;
      iStack_28 = 0;
      iStack_30 = 0;
      uStack_38 = 0;
      iStack_40 = 0;
      uStack_48 = 0;
      uStack_50 = 0;
      iStack_58 = 0;
      iStack_60 = 0;
      xStack_68 = 0;
      xStack_70 = 0;
      uStack_78 = 0;
      iStack_80 = 0;
      xStack_88 = 0;
      xStack_90 = 0;
      if (*param_2 != 1) {
        return 3;
      }
      iVar1 = iRam000000011da3b740 + uVar10 * 0x80;
      *(char *)(iVar1 + 0x68) = (char)param_2[1];
      *(char *)(iVar1 + 0x69) = (char)param_2[2];
      iVar6 = *(int8 *)(param_2 + 4);
      iVar8 = *(int8 *)(param_2 + 6);
      if ((iVar6 == 0) || (iVar8 == 0)) {
        if (*(char *)(iRam000000011da3b740 + uVar10 * 0x80 + 0x6a) == '\0') {
          pcStack_98 = pcRam000000011da3b788;
        }
        else {
          pcStack_98 = pcRam000000011da3b780;
        }
        if (iVar8 == 0) {
          iStack_40 = iVar6;
        }
        else {
          iStack_40 = iVar8;
        }
        uStack_48 = (uint8)(iVar8 != 0);
        uStack_38 = (uint8)param_2[8];
      }
      else {
        if (*(char *)(iVar1 + 0x6a) == '\0') {
          pcStack_98 = pcRam000000011da3b778;
        }
        else {
          pcStack_98 = pcRam000000011da3b770;
        }
        uStack_20 = (uint8)param_2[8];
        iStack_30 = iVar6;
        iStack_28 = iVar8;
      }
    }
    if (pcStack_98 == (code *)0x0) {
      return 1;
    }
    if (param_1 < 4) goto code_r0x00011da3b604;
    xVar3 = *(xunknown4 *)(*(int8 *)(iVar9 + 0x748) + uVar10 * 4);
    func_0x00011da37150(3,xVar3);
    func_0x00011da37150(4,xVar3);
  }
  else {
    uVar7 = param_2[8];
    if (uVar7 == 0) {
      return 3;
    }
    xStack_90 = 0;
    xStack_88 = 0;
    iStack_80 = 0;
    uStack_78 = 0;
    xStack_70 = 0;
    xStack_68 = 0;
    uStack_48 = 0;
    iStack_40 = 0;
    uStack_38 = 0;
    iStack_30 = 0;
    iStack_28 = 0;
    uStack_20 = 0;
    xStack_18 = *(xunknown8 *)(iVar1 + 0x6c);
    xStack_10 = *(xunknown8 *)(iVar1 + 0x74);
    xStack_8 = xStack_18;
    if (3 < param_1) goto code_r0x00011da3b644;
    iStack_58 = *(int8 *)(param_2 + 6);
    iVar8 = 0;
    if (iStack_58 == 0) goto code_r0x00011da3b474;
    if (*(char *)(iRam000000011da3b740 + uVar10 * 0x80 + 0x6a) == '\0') {
      pcStack_98 = pcRam000000011da3b758;
    }
    else {
      pcStack_98 = pcRam000000011da3b750;
    }
    uStack_50 = (uint8)uVar7;
    iStack_60 = iVar6;
    func_0x00011da3ad80(uVar10,&xStack_70,param_2);
    if (pcStack_98 == (code *)0x0) {
      return 1;
    }
code_r0x00011da3b604:
    func_0x00011da37150(2,uVar10);
  }
  if (param_1 - 4 < 9) {
    iVar1 = iRam000000011da3b740 + uVar10 * 0x80;
    if (*(char *)(iVar1 + 0x68) != '\0') {
      func_0x00011da37eb0(*(xunknown4 *)(iVar1 + 0x58),*(xunknown1 *)(iVar1 + 0x69));
    }
    iVar4 = (*pcStack_98)(xVar2,&pcStack_98);
    iVar5 = 0;
    if (iVar4 == 0) goto code_r0x00011da3b52c;
  }
  else {
    iVar4 = (*pcStack_98)(xVar2,&pcStack_98);
    if (iVar4 == 0) {
      return 0;
    }
  }
  func_0x00011da3ae80(uVar10);
  iVar5 = func_0x00011da36a90(iVar4);
code_r0x00011da3b52c:
  iVar1 = iRam000000011da3b740 + uVar10 * 0x80;
  if (*(int8 *)(iVar1 + 0x60) != 0 || 8 < param_1 - 4) {
    return iVar5;
  }
  if (*(char *)(iVar1 + 0x68) == '\0') {
    return iVar5;
  }
  func_0x00011da3aee0(uVar10);
  return iVar5;
}
