
xunknown8 F_1051940(uint8 param_1,uint4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  param_1 = param_1 & 0xff;
  if ((uint4)param_1 < 4) {
    if (param_2 != (uint4 *)0x0) {
      iVar1 = iRam000000011da87b28 + param_1 * 0x1000;
      *(uint4 *)(iVar1 + 0x1080) = *param_2 & 7 | (param_2[1] & 0xf) << 4;
      *(uint4 *)(iVar1 + 0x1084) = (uint2)param_2[2] & 0x7fff;
      *(uint4 *)(iVar1 + 0x1088) = *(uint2 *)((int8)param_2 + 10) & 0x7fff;
      *(uint4 *)(iVar1 + 0x10a8) = param_2[3] & 0x3ffff;
      *(uint8 *)(iVar1 + 0x10a0) = *(uint8 *)(param_2 + 4) & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x10c0) = param_2[6] & 0x3ffff;
      *(uint8 *)(iVar1 + 0x10b0) = *(uint8 *)(param_2 + 8) & 0xfffffffff;
      *(uint8 *)(iVar1 + 0x10b8) = *(uint8 *)(param_2 + 10) & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x10d0) = param_2[0xc] & 0x3ffff;
      *(uint8 *)(iVar1 + 0x10c8) =
           *(uint8 *)(iVar1 + 0x10c8) & 0xfffffff000000000 | *(uint8 *)(param_2 + 0xe) & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x10e8) = param_2[0x10] & 0x3ffff;
      *(uint8 *)(iVar1 + 0x10d8) = *(uint8 *)(param_2 + 0x12) & 0xfffffffff;
      *(uint8 *)(iVar1 + 0x10e0) = *(uint8 *)(param_2 + 0x14) & 0xfffffffff;
      *(uint8 *)(iVar1 + 0x10f0) = *(uint8 *)(param_2 + 0x16) & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x1014) =
           param_2[0x18] & 1 | (param_2[0x19] & 1) << 4 | ((uint2)param_2[0x1a] & 0x7fff) << 0x10;
      *(xunknown8 *)(iRam000000011da87b30 + param_1 * 8) = *(xunknown8 *)(param_2 + 0x1c);
      *(uint4 *)(iRam000000011da87b38 + param_1 * 4) = param_2[0x1e];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da87b10 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da87b20);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da87b10 >> 3 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011da87b18,param_1);
  }
  return 0x4000001;
}
