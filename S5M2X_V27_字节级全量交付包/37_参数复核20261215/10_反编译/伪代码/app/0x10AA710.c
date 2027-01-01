
xunknown8 F_10AA710(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae0848 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dae0850);
      return 0xf000001;
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      uVar2 = param_2[6];
      uVar3 = param_2[9];
      iVar1 = iRam000000011dae0858 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x3200) = *param_2 & 0x3ff | (param_2[3] & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3204) = uVar2 & 0x3ff | (uint4)((((uint8)uVar3 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[7];
      uVar3 = param_2[10];
      *(uint4 *)(iVar1 + 0x3208) = param_2[1] & 0x3ff | (param_2[4] & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x320c) = uVar2 & 0x3ff | (uint4)((((uint8)uVar3 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[8];
      uVar3 = param_2[0xb];
      *(uint4 *)(iVar1 + 0x3280) = param_2[2] & 0x3ff | (param_2[5] & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3284) = uVar2 & 0x3ff | (uint4)((((uint8)uVar3 & 0x3ff) << 0x30) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae0848 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dae0860);
    }
  }
  return 0xf000001;
}
