
xunknown8 F_107A010(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  
  if (param_2 == 0) {
    if (((*(uint2 *)*pxRam000000011dab00e0 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dab00e8);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      uVar2 = *(uint2 *)(param_2 + 4);
      uVar3 = *(uint2 *)(param_2 + 6);
      iVar1 = iRam000000011dab00f8 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x928) = (*(uint2 *)(param_2 + 2) & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x92c) = uVar2 & 0x1fff | (uint4)((((uint8)uVar3 & 0x1fff) << 0x30) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab00e0 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dab00f0);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
