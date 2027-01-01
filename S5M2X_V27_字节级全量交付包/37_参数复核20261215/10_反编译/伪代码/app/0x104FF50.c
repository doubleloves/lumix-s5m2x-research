
xunknown8 F_104FF50(uint4 param_1,uint4 param_2)

{
  uint4 uVar1;
  int8 iVar2;
  code *pcVar3;
  int4 iVar4;
  uint4 uVar5;
  uint8 uVar6;
  
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if (((*(uint2 *)*pxRam000000011da860b0 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011da860b8);
    }
    return 0x2000001;
  }
  iVar2 = iRam000000011da860c0 + (int8)(int4)param_1 * 0x1000;
  *(uint4 *)(iVar2 + 4) = *(uint4 *)(iVar2 + 4) & 0xfffffffc | param_2 & 3;
  if (param_1 == 0) {
    uVar5 = 0;
    uVar6 = 0;
  }
  else {
    uVar5 = 1;
    if (param_1 == 1) {
      uVar5 = 1;
      uVar6 = 1;
    }
    else {
      uVar6 = 0;
    }
  }
  do {
    iVar4 = 100;
    while ((*(uint4 *)(iRam000000011da860c0 + (-(uVar6 >> 0x1f) & 0xfffff00000000000 | uVar6 << 0xc) + 4) & 3) != 2) {
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) {
        if (((*(uint2 *)*pxRam000000011da860b0 >> 3 & 1) != 0) &&
           (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
          (*pcVar3)(xRam000000011da860c8,uVar6);
        }
        return 0x2000005;
      }
    }
    uVar1 = (int4)uVar6 + 1;
    uVar6 = (uint8)uVar1;
  } while ((uVar1 & 0xff) <= uVar5);
  *(xunknown4 *)(iRam000000011da860c0 + (int8)(int4)param_1 * 0x1000 + 0x14) = 0x3f;
  func_0x00011da84780(param_1,0,0);
  func_0x00011da84970(param_1,0,0);
  return 0;
}
