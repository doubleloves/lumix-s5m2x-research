
xunknown8 F_1079E20(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daafef8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011daaff00);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      uVar2 = param_2[2];
      uVar3 = param_2[3];
      iVar1 = iRam000000011daaff10 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x920) = *param_2 & 0x1ff | (param_2[1] & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x924) = uVar2 & 0x1ff | (uint4)((((uint8)uVar3 & 0x1ff) << 0x30) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daafef8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011daaff08);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
