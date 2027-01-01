
xunknown8 F_107E400(uint4 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  uint8 uVar3;
  code *pcVar4;
  uint8 uVar5;
  uint4 uVar6;
  
  param_1 = param_1 & 0xff;
  uVar3 = (uint8)param_1;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011dab44d8 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 != (code *)0x0) {
      (*pcVar4)(xRam000000011dab44e0);
    }
    return 0xb000001;
  }
  *(xunknown4 *)(iRam000000011dab44e8 + uVar3 * 0x2000 + 8) = 0;
  uVar6 = 0;
  if (param_1 != 0) {
    uVar6 = 1;
    uVar5 = uVar3;
    if (param_1 == 1) goto code_r0x00011dab4478;
    uVar6 = 1;
  }
  uVar5 = 0;
code_r0x00011dab4478:
  do {
    do {
    } while ((*(uint4 *)(iRam000000011dab44e8 + (-(uVar5 >> 0x1f) & 0xffffe00000000000 | uVar5 << 0xd) + 8) & 3) != 2)
    ;
    uVar1 = (int4)uVar5 + 1;
    uVar5 = (uint8)uVar1;
  } while ((uVar1 & 0xff) <= uVar6);
  iVar2 = iRam000000011dab44e8 + uVar3 * 0x2000;
  *(xunknown4 *)(iVar2 + 0x20) = 0x10301011;
  *(xunknown4 *)(iVar2 + 4) = 0;
  return 0;
}
