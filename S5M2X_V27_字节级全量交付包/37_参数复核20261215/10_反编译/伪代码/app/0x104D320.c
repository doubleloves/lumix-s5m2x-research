
xunknown8 F_104D320(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  code *pcVar4;
  int8 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  
  iVar1 = iRam000000011da834f8;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da834d8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da834e0);
    }
    return 0x2000001;
  }
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011da834d8 >> 3 & 1) == 0) {
      return 0x2000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0x2000001;
    }
    (*pcVar4)(xRam000000011da834e8);
    return 0x2000001;
  }
  if (param_1 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = 1;
    if (param_1 == 1) {
      iVar5 = 1;
      uVar7 = 1;
      uVar6 = 1;
      goto code_r0x00011da8334c;
    }
  }
  iVar5 = 0;
  uVar7 = 0;
code_r0x00011da8334c:
  uVar2 = *(uint4 *)(iRam000000011da834f0 + iVar5 * 0x1000 + 0xa80);
  uVar3 = uVar7;
  while( true ) {
    if ((uVar2 & 3) != 2) {
      return 0x2000005;
    }
    uVar3 = uVar3 + 1;
    if (uVar6 < (uVar3 & 0xff)) break;
    uVar2 = *(uint4 *)(iRam000000011da834f0 + (-(uint8)(uVar3 >> 0x1f) & 0xfffff00000000000 | (uint8)uVar3 << 0xc) +
                      0xa80);
  }
  do {
    iVar5 = iVar1 + (int8)(int4)uVar7 * 0x58;
    *(uint1 *)(iVar5 + 0x2c) = param_2[4];
    *(uint1 *)(iVar5 + 0x3c) = param_2[5];
    uVar7 = uVar7 + 1;
    *(xunknown4 *)(iVar5 + 0x38) = *(xunknown4 *)(param_2 + 8);
    *(xunknown1 *)(iVar5 + 1) = 0;
  } while ((uVar7 & 0xff) <= uVar6);
  iVar1 = iRam000000011da834f0 + (uint8)param_1 * 0x1000;
  *(uint4 *)(iVar1 + 0xa18) = *param_2 & 3 | (param_2[1] & 3) << 0xc;
  *(uint4 *)(iVar1 + 0xa20) = (uint4)*(uint2 *)(param_2 + 2);
  *(xunknown4 *)(iVar1 + 0xa48) = 0;
  *(uint4 *)(iVar1 + 0xa84) = *(uint4 *)(iVar1 + 0xa84) & 0xfffffffc | param_2[4] & 3;
  *(xunknown4 *)(iVar1 + 0xa98) = *(xunknown4 *)(param_2 + 8);
  *(uint4 *)(iVar1 + 0xaac) = (uint4)*(uint2 *)(param_2 + 0xc);
  return 0;
}
