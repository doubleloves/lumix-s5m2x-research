
void F_100DFF0(int4 *param_1,int8 param_2,uint8 param_3,xunknown4 *param_4)

{
  int8 iVar1;
  uint4 uVar2;
  int4 iVar3;
  xunknown4 xVar4;
  
  param_3 = param_3 & 0xffff;
  uVar2 = *(uint4 *)(iRam000000011da44138 + param_3 * 4);
  if (uVar2 == 5) {
    iVar3 = param_1[5];
    goto code_r0x00011da440b8;
  }
  if (uVar2 < 6) {
    if (uVar2 == 2) {
code_r0x00011da4410c:
      iVar3 = param_1[2];
      goto code_r0x00011da440b8;
    }
    if (2 < uVar2) {
      if (uVar2 == 3) {
        iVar3 = param_1[3];
      }
      else {
        if (uVar2 != 4) goto code_r0x00011da440c8;
        iVar3 = param_1[4];
      }
      goto code_r0x00011da440b8;
    }
    if (uVar2 == 0) {
      iVar3 = *param_1;
      goto code_r0x00011da440b8;
    }
    if (uVar2 == 1) {
      iVar3 = param_1[1];
      goto code_r0x00011da440b8;
    }
code_r0x00011da440c8:
    xVar4 = 3;
    *param_4 = 3;
  }
  else {
    if (uVar2 == 8) {
      iVar3 = param_1[8];
code_r0x00011da440b8:
      if (iVar3 != 1) {
        if (iVar3 == 2) {
code_r0x00011da44030:
          xVar4 = 2;
          *param_4 = 2;
          goto code_r0x00011da44044;
        }
        goto code_r0x00011da440c8;
      }
    }
    else {
      if (uVar2 < 9) {
        if (uVar2 == 6) goto code_r0x00011da4410c;
        if (uVar2 != 7) goto code_r0x00011da440c8;
        iVar3 = param_1[7];
        goto code_r0x00011da440b8;
      }
      if (uVar2 != 10) {
        if (uVar2 < 10) {
          iVar3 = param_1[9];
          goto code_r0x00011da440b8;
        }
        if (uVar2 != 0xb) goto code_r0x00011da440c8;
        goto code_r0x00011da44030;
      }
    }
    xVar4 = 1;
    *param_4 = 1;
  }
code_r0x00011da44044:
  *(xunknown4 *)(iRam000000011da44140 + param_3 * 4) = xVar4;
  *(xunknown2 *)(param_4 + 1) = *(xunknown2 *)(param_2 + param_3 * 2);
  iVar1 = param_2 + param_3 * 4;
  param_4[2] = *(xunknown4 *)(iVar1 + 8);
  param_4[3] = *(xunknown4 *)(iVar1 + 0x18);
  param_4[4] = *(xunknown4 *)(iVar1 + 0x28);
  *(xunknown2 *)(param_4 + 5) = *(xunknown2 *)(param_2 + param_3 * 2 + 0x38);
  *(xunknown8 *)(param_4 + 6) = *(xunknown8 *)(param_2 + (param_3 + 8) * 8);
  return;
}
