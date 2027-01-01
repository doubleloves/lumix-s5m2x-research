
void F_9911D0(char *param_1,int8 param_2,xunknown8 param_3,int8 param_4,xunknown8 param_5,int4 *param_6)

{
  int8 iVar1;
  int4 iVar2;
  uint4 uVar3;
  int8 iVar4;
  uint2 *puVar5;
  xunknown2 *pxVar6;
  int4 aiStack_188 [49];
  uint4 auStack_c4 [49];
  
  iVar4 = param_2;
  if (*param_1 == '\0') {
    iVar4 = param_2 + 0x2b8;
    iVar2 = *(int4 *)(param_1 + 0xa80);
    if (iVar2 != 1) {
      if (iVar2 != 0) {
        iVar4 = param_2 + 0x570;
        if (iVar2 == 2) goto code_r0x00011d3c7228;
        func_0x00011d3c1440(0,xRam000000011d3c7410,0x58b);
      }
      iVar4 = param_2 + 0x828;
    }
  }
code_r0x00011d3c7228:
  iVar1 = iVar4 + 0x28;
  func_0x00011ca370a4(param_3,iVar1,0xd0);
  func_0x00011ca370a4(param_4,iVar4 + 0x118,0xd0);
  iVar2 = func_0x00011ca36d24(param_3,xRam000000011d3c7418,0xd0);
  if (iVar2 == 0) {
    func_0x00011ca370a4(param_5,xRam000000011d3c7420,0x800);
    *param_6 = *piRam000000011d3c7428;
    iVar2 = *(int4 *)(param_1 + 4);
  }
  else {
    iVar4 = 0;
    puVar5 = (uint2 *)(param_4 + 0xc);
    do {
      *(uint4 *)((int8)aiStack_188 + iVar4) = (uint4)puVar5[0x31] << 4;
      *(uint4 *)((int8)auStack_c4 + iVar4) = (uint4)*puVar5;
      iVar4 = iVar4 + 4;
      puVar5 = puVar5 + 1;
    } while (iVar4 != 0xc4);
    func_0x00011d3d2020(param_3,iVar1,0x31);
    func_0x00011d3d2350(param_5,param_3);
    func_0x00011ca370a4(xRam000000011d3c7418,iVar1,0xd0);
    func_0x00011ca370a4(xRam000000011d3c7420,param_5,0x800);
    iVar2 = *piRam000000011d3c7428;
    *piRam000000011d3c7428 = iVar2 + 1;
    *param_6 = iVar2 + 1;
    iVar2 = *(int4 *)(param_1 + 4);
  }
  if (iVar2 != 2) {
    return;
  }
  pxVar6 = *(xunknown2 **)(iRam000000011d3c7430 + 0x2f88);
  func_0x00011d3c1460(*(char *)(param_2 + 0x28) == *(char *)(param_2 + 0x118),
                      CONCAT11(*(char *)(param_2 + 0x28),*(char *)(param_2 + 0x118)),xRam000000011d3c7410,0x514);
  uVar3 = (uint4)*(uint1 *)(param_2 + 0x28);
  if (0x31 < *(uint1 *)(param_2 + 0x28)) {
    uVar3 = 0x31;
  }
  func_0x00011ca3625c(pxVar6,0,0x128);
  *pxVar6 = 0xb0b;
  iVar4 = (uint8)uVar3 << 1;
  func_0x00011ca370a4(pxVar6 + 1,param_2 + 0x34,iVar4);
  func_0x00011ca370a4(pxVar6 + 0x32,param_2 + 0x96,iVar4);
  func_0x00011ca370a4(pxVar6 + 99,param_2 + 0x186,iVar4);
  return;
}
