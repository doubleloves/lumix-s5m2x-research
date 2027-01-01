
xunknown8 F_1054680(char param_1,uint4 *param_2)

{
  uint1 uVar1;
  uint1 uVar2;
  uint2 uVar3;
  uint4 uVar4;
  int8 iVar5;
  code *pcVar6;
  uint4 uStack_c;
  uint4 uStack_8;
  uint4 uStack_4;
  
  iVar5 = iRam000000011da8a828;
  if (param_1 == '\0') {
    if (param_2 != (uint4 *)0x0) {
      uStack_c = *param_2 & 0x3ff03ff;
      uStack_8 = param_2[1] & 0x3ff03ff;
      uStack_4 = (uint4)((uint2)param_2[2] & 0x3ff);
      *(uint4 *)(iRam000000011da8a828 + 0x51f0) = uStack_c;
      *(uint4 *)(iVar5 + 0x51f4) = uStack_8;
      *(uint4 *)(iVar5 + 0x51f8) = uStack_4;
      uVar3 = *(uint2 *)((int8)param_2 + 0x12);
      uVar4 = param_2[5];
      *(uint4 *)(iVar5 + 0x51d8) =
           *(uint2 *)((int8)param_2 + 10) & 0x3f | ((uint2)param_2[3] & 0x3f) << 8 |
           (*(uint2 *)((int8)param_2 + 0xe) & 0x3f) << 0x10 | ((uint2)param_2[4] & 0x3f) << 0x18;
      *(uint4 *)(iVar5 + 0x51dc) = uVar3 & 0x3f | (uint4)((((uint8)(uint2)uVar4 & 0x3f) << 0x28) >> 0x20);
      uVar1 = *(uint1 *)((int8)param_2 + 0x1a);
      uVar2 = *(uint1 *)((int8)param_2 + 0x1b);
      *(xunknown4 *)(iVar5 + 0x51e0) = *(xunknown4 *)((int8)param_2 + 0x16);
      *(uint4 *)(iVar5 + 0x51e4) = (uint4)uVar1 | (uint4)(((uint8)uVar2 << 0x28) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da8a810 >> 3 & 1) != 0) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011da8a820);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da8a810 >> 3 & 1) != 0) &&
          (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011da8a818,param_1);
  }
  return 0x4000001;
}
