
xunknown8 F_1054310(char param_1,uint4 *param_2)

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
  
  iVar5 = iRam000000011da8a4b8;
  if (param_1 == '\0') {
    if (param_2 != (uint4 *)0x0) {
      uStack_c = *param_2 & 0x3ff03ff;
      uStack_8 = param_2[1] & 0x3ff03ff;
      uStack_4 = (uint4)((uint2)param_2[2] & 0x3ff);
      *(uint4 *)(iRam000000011da8a4b8 + 0x51b0) = uStack_c;
      *(uint4 *)(iVar5 + 0x51b4) = uStack_8;
      *(uint4 *)(iVar5 + 0x51b8) = uStack_4;
      uVar3 = *(uint2 *)((int8)param_2 + 0x12);
      uVar4 = param_2[5];
      *(uint4 *)(iVar5 + 0x5198) =
           *(uint2 *)((int8)param_2 + 10) & 0xff | ((uint2)param_2[3] & 0xff) << 8 |
           (*(uint2 *)((int8)param_2 + 0xe) & 0xff) << 0x10 | (uint4)(uint2)param_2[4] << 0x18;
      *(uint4 *)(iVar5 + 0x519c) = uVar3 & 0xff | (uint4)((((uint8)(uint2)uVar4 & 0xff) << 0x28) >> 0x20);
      uVar1 = *(uint1 *)((int8)param_2 + 0x1a);
      uVar2 = *(uint1 *)((int8)param_2 + 0x1b);
      *(xunknown4 *)(iVar5 + 0x51a0) = *(xunknown4 *)((int8)param_2 + 0x16);
      *(uint4 *)(iVar5 + 0x51a4) = (uint4)uVar1 | (uint4)(((uint8)uVar2 << 0x28) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da8a4a0 >> 3 & 1) != 0) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011da8a4b0);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da8a4a0 >> 3 & 1) != 0) &&
          (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011da8a4a8,param_1);
  }
  return 0x4000001;
}
