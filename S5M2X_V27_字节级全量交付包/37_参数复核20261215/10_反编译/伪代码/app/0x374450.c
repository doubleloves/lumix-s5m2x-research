
int4 F_374450(void)

{
  uint4 uVar1;
  int4 iVar2;
  uint2 uVar3;
  int8 iVar4;
  uint2 uVar5;
  int2 iVar6;
  int2 iVar7;
  
  if ((*(uint1 *)(iRam000000011cdaa678 + 0x706) >> 2 & 1) == 0) {
    uVar1 = (int4)*(int2 *)(iRam000000011cdaa678 + 0x720) + 0x2a;
    if ((int4)uVar1 < 0) {
      uVar5 = *puRam000000011cdaa688;
    }
    else if ((int4)uVar1 < 0x901) {
      uVar5 = puRam000000011cdaa688[(int4)((uVar1 & 0xff) / 0x55 + ((int4)uVar1 >> 8) * 3)];
    }
    else {
      uVar5 = puRam000000011cdaa688[0x1b];
    }
    iVar6 = *(int2 *)(iRam000000011cdaa678 + 0x71e);
    iVar7 = *(int2 *)(iRam000000011cdaa678 + 0x70c);
    if (*(int4 *)(iRam000000011cdaa680 + 0x14f8) != 0x101) goto code_r0x00011cdaa59c;
code_r0x00011cdaa4d0:
    if (*(uint2 *)(iRam000000011cdaa680 + 0xba4) < 0x4020) goto code_r0x00011cdaa59c;
    if (((((*(char *)(iRam000000011cdaa690 + 0x10a) == '\x01') && (*(char *)(iRam000000011cdaa680 + 0xd19) != '\0'))
         && (*(char *)(iRam000000011cdaa690 + 0x1e2) == '\0')) || (*(int4 *)(iRam000000011cdaa680 + 0xca8) == 5)) ||
       ((*(char *)(iRam000000011cdaa690 + 0x111) == '\x02' &&
        ((*(char *)(iRam000000011cdaa690 + 0x10a) == '\x01' || (*(char *)(iRam000000011cdaa690 + 0x2a4) == '\x01')))))
       ) {
      uVar3 = *(uint2 *)(iRam000000011cdaa698 + 0x5c7e);
    }
    else {
      uVar3 = *(uint2 *)(iRam000000011cdaa698 + 0x5c40);
    }
  }
  else {
    if ((((*(uint1 *)(iRam000000011cdaa680 + 0xde4) & 1) != 0) && (*(char *)(iRam000000011cdaa680 + 0xcd5) != '\0'))
       && (iVar2 = 1, *(char *)(iRam000000011cdaa680 + 0xcdb) != '\0')) goto code_r0x00011cdaa5dc;
    iVar4 = *(int8 *)(iRam000000011cdaa680 + 0x3070);
    uVar1 = (int4)*(int2 *)(iVar4 + 0x28) + 0x2a;
    if ((int4)uVar1 < 0) {
      uVar5 = *puRam000000011cdaa688;
    }
    else if ((int4)uVar1 < 0x901) {
      uVar5 = puRam000000011cdaa688[(int4)((uVar1 & 0xff) / 0x55 + ((int4)uVar1 >> 8) * 3)];
    }
    else {
      uVar5 = puRam000000011cdaa688[0x1b];
    }
    iVar6 = *(int2 *)(iVar4 + 0x2c);
    iVar7 = *(int2 *)(iVar4 + 0x2a);
    if (*(int4 *)(iRam000000011cdaa680 + 0x14f8) == 0x101) goto code_r0x00011cdaa4d0;
code_r0x00011cdaa59c:
    uVar3 = *(uint2 *)(iRam000000011cdaa698 + 0x5c26);
  }
  iVar2 = 2;
  if ((uVar5 <= uVar3) && (iVar6 <= *(int2 *)(iRam000000011cdaa698 + 0x5c42))) {
    iVar2 = (uint4)(iVar7 < *(int2 *)(iRam000000011cdaa698 + 0x5c46)) << 1;
  }
code_r0x00011cdaa5dc:
  if ((**(uint1 **)(iRam000000011cdaa678 + 0x818) & 0x10) != 0) {
    iVar2 = 0;
  }
  return iVar2;
}
