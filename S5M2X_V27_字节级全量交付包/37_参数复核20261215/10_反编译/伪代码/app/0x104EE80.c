
xunknown8 F_104EE80(uint4 param_1,char param_2)

{
  int8 iVar1;
  int8 iVar2;
  xunknown1 *pxVar3;
  code *pcVar4;
  int4 iVar5;
  uint4 uVar6;
  int8 iVar7;
  uint4 uVar8;
  int8 iVar9;
  
  pxVar3 = pxRam000000011da85158;
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if (((*(uint2 *)*pxRam000000011da85148 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da85150);
    }
    return 0x2000001;
  }
  if (param_1 == 0) {
    uVar6 = 0;
code_r0x00011da84eec:
    *pxRam000000011da85158 = 0;
    if (uVar6 != 0) {
      pxVar3[0x58] = 0;
      pxVar3[2] = pxVar3[2] & 0xfb;
      pxVar3[0x5a] = pxVar3[0x5a] & 0xfb;
      iVar7 = 0;
      uVar8 = uVar6;
      goto code_r0x00011da84f24;
    }
    uVar8 = 0;
    uVar6 = 1;
    iVar5 = 0;
  }
  else {
    uVar6 = 1;
    if (param_1 != 1) goto code_r0x00011da84eec;
    pxRam000000011da85158[0x58] = 0;
    uVar8 = 1;
    uVar6 = 2;
    iVar5 = 1;
  }
  iVar7 = (int8)iVar5;
  pxRam000000011da85158[iVar7 * 0x58 + 2] = pxRam000000011da85158[iVar7 * 0x58 + 2] & 0xfb;
code_r0x00011da84f24:
  iVar2 = iRam000000011da85160;
  iVar9 = (int8)(int4)param_1;
  iVar1 = iRam000000011da85160 + iVar9 * 0x1000;
  *(uint4 *)(iVar1 + 0xc00) = *(uint4 *)(iVar1 + 0xc00) & 0xfffffffc;
  iVar1 = iRam000000011da85160;
  pxVar3 = pxRam000000011da85158;
  do {
  } while ((*(uint4 *)(iVar2 + iVar7 * 0x1000 + 0xc00) & 3) != 2);
  if (uVar8 < uVar6) {
    pxRam000000011da85158[iVar7 * 0x58 + 2] = pxRam000000011da85158[iVar7 * 0x58 + 2] & 0xfe;
    iVar2 = iVar2 + iVar9 * 0x1000;
    *(uint4 *)(iVar2 + 0x800) = *(uint4 *)(iVar2 + 0x800) & 0xfffffcff;
    pxVar3[iVar7 * 0x58 + 2] = pxVar3[iVar7 * 0x58 + 2] & 0xfd;
  }
  else {
    do {
    } while ((*(uint4 *)(iRam000000011da85160 + 0x1c00) & 3) != 2);
    pxRam000000011da85158[iVar7 * 0x58 + 2] = pxRam000000011da85158[iVar7 * 0x58 + 2] & 0xfe;
    pxVar3[0x5a] = pxVar3[0x5a] & 0xfe;
    iVar1 = iVar1 + iVar9 * 0x1000;
    *(uint4 *)(iVar1 + 0x800) = *(uint4 *)(iVar1 + 0x800) & 0xfffffcff;
    pxVar3[iVar7 * 0x58 + 2] = pxVar3[iVar7 * 0x58 + 2] & 0xfd;
    pxVar3[0x5a] = pxVar3[0x5a] & 0xfd;
  }
  iVar1 = iRam000000011da85160 + iVar9 * 0x1000;
  iVar7 = iRam000000011da85160 + iVar7 * 0x1000;
  *(uint4 *)(iVar1 + 0xa80) = *(uint4 *)(iVar1 + 0xa80) & 0xfffffffc;
  do {
  } while ((*(uint4 *)(iVar7 + 0xa80) & 3) != 2);
  if (uVar6 <= uVar8) {
    do {
    } while ((*(uint4 *)(iRam000000011da85160 + 0x1a80) & 3) != 2);
  }
  iVar7 = iRam000000011da85160 + iVar9 * 0x1000;
  if (param_2 == '\x02') {
    *(xunknown4 *)(iVar7 + 0xa40) = 0;
    *(xunknown4 *)(iVar7 + 0xa44) = 0x331f3;
    *(xunknown4 *)(iVar7 + 0x804) = 0;
    *(xunknown4 *)(iVar7 + 0x808) = 0x11;
    *(xunknown4 *)(iRam000000011da85168 + iVar9 * 4) = 0;
    *(xunknown4 *)(iRam000000011da85170 + iVar9 * 4) = 0;
  }
  else {
    *(xunknown4 *)(iVar7 + 0xa44) = 0x331f3;
    *(xunknown4 *)(iVar7 + 0x808) = 0x11;
  }
  func_0x00011da84780(param_1,0,0);
  func_0x00011da84970(param_1,0,0);
  iVar7 = iRam000000011da85160 + iVar9 * 0x1000;
  *(uint4 *)(iVar7 + 0xa5c) = *(uint4 *)(iVar7 + 0xa5c) & 0xfffffffc;
  return 0;
}
