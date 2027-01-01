
void F_4406A0(char *param_1,xunknown2 *param_2,xunknown2 *param_3,char *param_4,char *param_5,xunknown4 *param_6)

{
  char *pcVar1;
  int8 iVar2;
  xunknown8 xVar3;
  xunknown8 xVar4;
  uint4 uVar5;
  int2 *piVar6;
  uint1 uVar7;
  char cVar8;
  char cVar9;
  int4 iVar10;
  uint4 uStack_1c;
  xunknown8 xStack_18;
  uint4 uStack_10;
  uint4 uStack_c;
  int2 iStack_8;
  int2 iStack_6;
  int2 iStack_4;
  int2 iStack_2;
  
  uStack_1c = 0x10000;
  F_435AC0(param_2,param_1 + 0x1c,&uStack_10);
  if ((*pcRam000000011ce76e68 != '\0') && ((*(uint2 *)(iRam000000011ce76e70 + 2) >> 0xc & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce76e80,xRam000000011ce76e78,0x2c2,*param_2,param_2[1],uStack_10,uStack_c);
  }
  xStack_18 = 0x1000000010000;
  func_0x00011ce765e0(param_1,&xStack_18);
  func_0x00011d3c1440(param_1 != (char *)0x0,xRam000000011ce76e88,0x216);
  if (param_4 != (char *)0x0) {
    *param_4 = *param_1;
  }
  if (param_5 != (char *)0x0) {
    *param_5 = param_1[1];
  }
  uVar5 = *(uint4 *)(param_1 + 0x14);
  if (uVar5 == 0x16) {
    if (*(int4 *)(param_1 + 0xc) == 0x34 || *(int4 *)(param_1 + 0xc) == 0x49) {
      iVar10 = (int4)param_1[2];
      iStack_2 = 0;
      cVar9 = '\0';
    }
    else {
      cVar8 = *param_1;
      cVar9 = param_1[1];
      if (*(int4 *)(param_1 + 4) - 1U < 0x12) {
                    /* WARNING: Could not recover jumptable at 0x00011ce76b40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011ce76eb0 + (uint8)(*(int4 *)(param_1 + 4) - 1U) * 2) * 4 + 0x11ce76b44)
        )();
        return;
      }
      if ('\t' < cVar8) {
        cVar8 = '\t';
      }
      if (cVar8 < -9) {
        cVar8 = -9;
      }
      iVar10 = (int4)cVar8;
      if ('\t' < cVar9) {
        cVar9 = '\t';
      }
      if (cVar9 < -9) {
        cVar9 = -9;
      }
      if (param_4 != (char *)0x0) {
        *param_4 = cVar8;
      }
      iStack_2 = (int2)cVar9;
      if (param_5 != (char *)0x0) {
        *param_5 = cVar9;
      }
    }
    if (iVar10 < 1) {
      iStack_8 = (int2)iVar10 * -5;
      iStack_6 = 0;
    }
    else {
      iStack_6 = (int2)iVar10 * 5;
      iStack_8 = 0;
    }
    if (cVar9 < '\x01') {
      iStack_4 = 0;
      iStack_2 = iStack_2 * -0x7d;
      piVar6 = &iStack_8;
    }
    else {
      iStack_4 = iStack_2 * 0x7d;
      iStack_2 = 0;
      piVar6 = &iStack_8;
    }
  }
  else {
    uVar7 = param_1[3];
    if (4 < uVar7) {
      func_0x00011d3c1460(0,uVar7,xRam000000011ce76e88,0x221);
      uVar7 = 2;
      uVar5 = *(uint4 *)(param_1 + 0x14);
    }
    if (uVar5 == 2) {
      piVar6 = (int2 *)(iRam000000011ce76e98 + (uint8)uVar7 * 8);
    }
    else {
      if (uVar5 < 2) {
        if (uVar5 == 1) {
          piVar6 = (int2 *)(iRam000000011ce76e90 + (uint8)uVar7 * 8);
          goto code_r0x00011ce767a8;
        }
      }
      else {
        if (uVar5 == 3) {
          piVar6 = (int2 *)(iRam000000011ce76ea0 + (uint8)uVar7 * 8);
          goto code_r0x00011ce767a8;
        }
        if (uVar5 == 6) {
          piVar6 = (int2 *)(iRam000000011ce76ea8 + (uint8)uVar7 * 8);
          goto code_r0x00011ce767a8;
        }
      }
      piVar6 = (int2 *)0x0;
    }
  }
code_r0x00011ce767a8:
  func_0x00011ce76460(piVar6,&xStack_18);
  uStack_10 = (uint4)((uint8)uStack_10 * (xStack_18 & 0xffffffff) + 0x8000 >> 0x10);
  uStack_c = (uint4)((uint8)uStack_c * (xStack_18 >> 0x20) + 0x8000 >> 0x10);
  if ((*pcRam000000011ce76e68 != '\0') && ((*(uint2 *)(iRam000000011ce76e70 + 2) >> 0xc & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce76ec0,xRam000000011ce76eb8,0x268);
  }
  if (param_6 != (xunknown4 *)0x0) {
    *param_6 = (xunknown4)xStack_18;
    param_6[1] = xStack_18._4_4_;
  }
  xVar4 = xRam000000011ce76ec8;
  xVar3 = xRam000000011ce76e78;
  iVar2 = iRam000000011ce76e70;
  pcVar1 = pcRam000000011ce76e68;
  if ((((*pcRam000000011ce76e68 != '\0') && ((*(uint2 *)(iRam000000011ce76e70 + 2) >> 0xc & 1) != 0)) &&
      (func_0x00011d130240(xRam000000011ce76ec8,xRam000000011ce76e78,0x2c8,uStack_10,uStack_c), *pcVar1 != '\0')) &&
     ((*(uint2 *)(iVar2 + 2) >> 0xc & 1) != 0)) {
    func_0x00011d130240(xVar4,xVar3,0x2ce,uStack_10,uStack_c);
  }
  func_0x00011ce76240(&uStack_10,&uStack_1c,&uStack_c);
  if ((*pcRam000000011ce76e68 != '\0') && ((*(uint2 *)(iRam000000011ce76e70 + 2) >> 0xc & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce76ed0,xRam000000011ce76e78,0x2d4);
  }
  uVar5 = uStack_10;
  if (0x3fffc0 < uStack_10) {
    uVar5 = 0x3fffc0;
  }
  uVar5 = uVar5 + 0x20 >> 6;
  if (0x1fff < uVar5) {
    uVar5 = 0x1fff;
  }
  *param_3 = (int2)uVar5;
  uVar5 = uStack_1c;
  if (0x3fffc0 < uStack_1c) {
    uVar5 = 0x3fffc0;
  }
  uVar5 = uVar5 + 0x20 >> 6;
  if (0x1fff < uVar5) {
    uVar5 = 0x1fff;
  }
  param_3[1] = (int2)uVar5;
  uVar5 = uStack_c;
  if (0x3fffc0 < uStack_c) {
    uVar5 = 0x3fffc0;
  }
  uVar5 = uVar5 + 0x20 >> 6;
  if (0x1fff < uVar5) {
    uVar5 = 0x1fff;
  }
  param_3[2] = (int2)uVar5;
  if ((*pcRam000000011ce76e68 != '\0') && ((*(uint2 *)(iRam000000011ce76e70 + 2) >> 0xc & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce76ed8,xRam000000011ce76e78,0x2de);
  }
  if (param_6 != (xunknown4 *)0x0) {
    param_6[2] = 0x10000;
    param_6[3] = 0x10000;
    param_6[4] = 0x10000;
    param_6[5] = 0x10000;
    *(xunknown2 *)(param_6 + 6) = *param_3;
    *(xunknown2 *)((int8)param_6 + 0x1a) = param_3[1];
    *(xunknown2 *)(param_6 + 7) = param_3[2];
  }
  return;
}
