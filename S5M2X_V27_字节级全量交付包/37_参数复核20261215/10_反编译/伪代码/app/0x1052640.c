
xunknown8 F_1052640(char param_1,uint4 *param_2)

{
  uint2 uVar1;
  uint4 uVar2;
  int8 iVar3;
  code *pcVar4;
  
  iVar3 = iRam000000011da889c0;
  if (param_1 == '\0') {
    if (param_2 != (uint4 *)0x0) {
      *(uint4 *)(iRam000000011da889c0 + 0x5000) = *param_2 & 1;
      *(uint4 *)(iVar3 + 0x5008) = param_2[1] & 1;
      *(uint4 *)(iVar3 + 0x5020) = param_2[2] & 1;
      uVar2 = param_2[4];
      uVar1 = *(uint2 *)((int8)param_2 + 0x12);
      *(uint4 *)(iVar3 + 0x5028) = (uint2)param_2[3] & 0x3ff | (*(uint2 *)((int8)param_2 + 0xe) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x502c) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[6];
      uVar1 = *(uint2 *)((int8)param_2 + 0x1a);
      *(uint4 *)(iVar3 + 0x5030) = (uint2)param_2[5] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x16) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5034) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[8];
      uVar1 = *(uint2 *)((int8)param_2 + 0x22);
      *(uint4 *)(iVar3 + 0x5038) = (uint2)param_2[7] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x1e) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x503c) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[10];
      uVar1 = *(uint2 *)((int8)param_2 + 0x2a);
      *(uint4 *)(iVar3 + 0x5040) = (uint2)param_2[9] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x26) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5044) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      *(uint4 *)(iVar3 + 0x504c) = (uint2)param_2[0xb] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x2e) & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5048) = param_2[0xc] & 1;
      *(uint4 *)(iVar3 + 0x5054) = param_2[0xd] & 1;
      *(uint4 *)(iVar3 + 0x50b0) = param_2[0xe] & 1;
      *(uint4 *)(iVar3 + 0x5080) = param_2[0xf] & 1;
      *(uint4 *)(iVar3 + 0x5100) = param_2[0x10] & 1;
      uVar2 = param_2[0x12];
      uVar1 = *(uint2 *)((int8)param_2 + 0x4a);
      *(uint4 *)(iVar3 + 0x5108) = (uint2)param_2[0x11] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x46) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x510c) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[0x14];
      uVar1 = *(uint2 *)((int8)param_2 + 0x52);
      *(uint4 *)(iVar3 + 0x5110) = (uint2)param_2[0x13] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x4e) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5114) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[0x16];
      uVar1 = *(uint2 *)((int8)param_2 + 0x5a);
      *(uint4 *)(iVar3 + 0x5118) = (uint2)param_2[0x15] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x56) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x511c) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[0x18];
      uVar1 = *(uint2 *)((int8)param_2 + 0x62);
      *(uint4 *)(iVar3 + 0x5120) = (uint2)param_2[0x17] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x5e) & 0x3ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5124) = (uint2)uVar2 & 0x3ff | (uint4)((((uint8)uVar1 & 0x3ff) << 0x30) >> 0x20);
      *(uint4 *)(iVar3 + 0x512c) = (uint2)param_2[0x19] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x66) & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5128) = *(uint4 *)(iVar3 + 0x5128) & 0xfffffffe | param_2[0x1a] & 1;
      *(uint4 *)(iVar3 + 0x5134) = *(uint4 *)(iVar3 + 0x5134) & 0xfffffffe | param_2[0x1b] & 1;
      *(uint4 *)(iVar3 + 0x5190) = *(uint4 *)(iVar3 + 0x5190) & 0xfffffffe | param_2[0x1c] & 1;
      *(uint4 *)(iVar3 + 0x5160) = *(uint4 *)(iVar3 + 0x5160) & 0xfffffffe | param_2[0x1d] & 1;
      *(uint4 *)(iVar3 + 0x5210) = *(uint4 *)(iVar3 + 0x5210) & 0xfffffffe | param_2[0x1e] & 1;
      *(uint4 *)(iVar3 + 0x5214) = (uint2)param_2[0x1f] & 0x1f | (param_2[0x20] & 3) << 8;
      *(uint4 *)(iVar3 + 0x51d0) = *(uint4 *)(iVar3 + 0x51d0) & 0xfffffffc | param_2[0x21] & 3;
      *(uint4 *)(iVar3 + 0x51d4) =
           (uint2)param_2[0x22] & 0x1f | (param_2[0x23] & 1) << 8 | (param_2[0x24] & 0xf) << 0xc;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da889a8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da889b8);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da889a8 >> 3 & 1) != 0) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011da889b0,param_1);
  }
  return 0x4000001;
}
