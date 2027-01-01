
xunknown8 F_10AAB80(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  uint4 uStack_14;
  uint4 uStack_10;
  uint4 uStack_c;
  uint4 uStack_8;
  uint4 uStack_4;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae0d80 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dae0d88);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae0d98 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x3400) = *param_2 & 1 | (param_2[1] & 1) << 4;
      uStack_14 = *(uint4 *)(param_2 + 2) & 0x1ff01ff;
      uStack_10 = *(uint4 *)(param_2 + 6) & 0x1ff01ff;
      uStack_c = *(uint4 *)(param_2 + 10) & 0x1ff01ff;
      uStack_8 = *(uint4 *)(param_2 + 0xe) & 0x1ff01ff;
      uStack_4 = (uint4)(*(uint2 *)(param_2 + 0x12) & 0x1ff);
      *(uint4 *)(iVar1 + 0x3420) = uStack_14;
      *(uint4 *)(iVar1 + 0x3424) = uStack_10;
      *(uint4 *)(iVar1 + 0x3428) = uStack_c;
      *(uint4 *)(iVar1 + 0x342c) = uStack_8;
      *(uint4 *)(iVar1 + 0x3430) = uStack_4;
      *(xunknown4 *)(iVar1 + 0x3440) = *(xunknown4 *)(param_2 + 0x14);
      uVar2 = *(uint2 *)(param_2 + 0x1c);
      uVar3 = *(uint2 *)(param_2 + 0x1e);
      *(uint4 *)(iVar1 + 0x3448) = *(uint2 *)(param_2 + 0x18) & 0x3ff | (*(uint2 *)(param_2 + 0x1a) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x344c) = uVar2 & 0x3ff | (uint4)((((uint8)uVar3 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = *(uint2 *)(param_2 + 0x24);
      *(uint4 *)(iVar1 + 0x3450) = *(uint2 *)(param_2 + 0x20) & 0x3ff | (*(uint2 *)(param_2 + 0x22) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3454) = uVar2 & 0x3ff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae0d80 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dae0d90);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
