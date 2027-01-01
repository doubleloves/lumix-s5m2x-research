
xunknown8 F_1052E30(char param_1,uint4 *param_2)

{
  uint1 uVar1;
  uint1 uVar2;
  int8 iVar3;
  code *pcVar4;
  uint4 uStack_18;
  uint4 uStack_14;
  uint4 uStack_10;
  uint4 uStack_c;
  uint4 uStack_8;
  uint4 uStack_4;
  
  iVar3 = iRam000000011da89010;
  if (param_1 == '\0') {
    if (param_2 != (uint4 *)0x0) {
      uStack_18 = *param_2 & 0x3ff03ff;
      uStack_14 = param_2[1] & 0x3ff03ff;
      uStack_10 = (uint4)((uint2)param_2[2] & 0x3ff);
      *(uint4 *)(iRam000000011da89010 + 0x5d50) = uStack_18;
      *(uint4 *)(iVar3 + 0x5d54) = uStack_14;
      *(uint4 *)(iVar3 + 0x5d58) = uStack_10;
      uStack_c = *(uint4 *)((int8)param_2 + 10) & 0x3ff03ff;
      uStack_8 = *(uint4 *)((int8)param_2 + 0xe) & 0x3ff03ff;
      uStack_4 = *(uint4 *)((int8)param_2 + 0x12) & 0x3ff03ff;
      *(uint4 *)(iVar3 + 0x5d30) = uStack_c;
      *(uint4 *)(iVar3 + 0x5d34) = uStack_8;
      *(uint4 *)(iVar3 + 0x5d38) = uStack_4;
      uVar1 = *(uint1 *)((int8)param_2 + 0x1a);
      uVar2 = *(uint1 *)((int8)param_2 + 0x1b);
      *(xunknown4 *)(iVar3 + 0x5d40) = *(xunknown4 *)((int8)param_2 + 0x16);
      *(uint4 *)(iVar3 + 0x5d44) = (uint4)uVar1 | (uint4)(((uint8)uVar2 << 0x28) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da88ff8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da89008);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da88ff8 >> 3 & 1) != 0) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011da89000,param_1);
  }
  return 0x4000001;
}
