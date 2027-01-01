
void F_2071F0(int2 param_1)

{
  bool bVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  int8 iVar6;
  int8 iVar7;
  uint2 uStack_18;
  uint2 uStack_16;
  uint2 uStack_14;
  uint2 uStack_12;
  xunknown1 axStack_10 [16];
  
  uStack_12 = 0;
  uStack_14 = 0;
  uStack_16 = 0;
  uStack_18 = 0;
  iVar6 = func_0x00011eea3360();
  if (*(int4 *)(iVar6 + 0x24bc) != -1) {
    iVar6 = 0;
    func_0x00011eebc6a0(axStack_10);
    func_0x00011eeb9bc0(axStack_10,&uStack_18);
    bVar1 = false;
    do {
      uVar3 = (uint4)iVar6;
      uVar2 = uVar3 & 0xff;
      func_0x00011eeb9d90(axStack_10,uVar2,0,&uStack_14);
      if (param_1 != 0) {
        iVar7 = func_0x00011eea3360();
        F_18C4A0(*(xunknown2 *)(iVar7 + 0x4d88),param_1,uVar3 + 1,uStack_14,uStack_12,
                 (uint4)uStack_14 + (uint4)uStack_18,(uint4)uStack_12 + (uint4)uStack_16);
      }
      iVar7 = func_0x00011eea3360();
      if (uVar2 < *(uint1 *)(iVar7 + 0x24c8)) {
        iVar7 = func_0x00011eea3360();
        uVar4 = *(uint4 *)(iVar7 + 0x24c4);
      }
      else {
        func_0x00011ef8ff50(&uStack_14,&uStack_18);
        iVar7 = func_0x00011eea3360();
        uVar4 = *(uint4 *)(iVar7 + 0x24c4);
      }
      if (uVar4 == uVar3) {
        func_0x00011ef90020(&uStack_14,&uStack_18,0);
      }
      iVar7 = func_0x00011eea3360();
      if ((*(uint1 *)(iVar7 + 0x24c8) <= uVar2) && (!bVar1)) {
        uVar4 = func_0x00011eefce50(0x236,4);
        uVar5 = func_0x00011eefc3d0(0x236);
        uVar2 = ((uint4)uStack_14 + (uint4)(uStack_18 >> 1)) - ((uVar4 & 0xffff) >> 1) & 0xffff;
        uVar3 = ((uint4)uStack_12 + (uint4)(uStack_16 >> 1)) - ((uVar5 & 0xffff) >> 1) & 0xffff;
        func_0x00011ef47310(uVar3,(uVar5 & 0xffff) + uVar3,uVar2,(uVar4 & 0xffff) + uVar2,0xec,0);
        func_0x00011ef4a0c0(uVar2,uVar3,0x236,4,1,0);
        bVar1 = true;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 != 3);
    uVar2 = func_0x00011eefce50(0x234,4);
    uVar3 = func_0x00011eefc3d0(0x234);
    uVar4 = func_0x00011eef9f60();
    uVar5 = func_0x00011eef9f20();
    func_0x00011ef4a0c0(((int4)((uVar4 & 0xffff) + (uVar5 & 0xffff)) >> 1) - ((uVar2 & 0xffff) >> 1),
                        (uStack_12 - 0x1c) - (uVar3 & 0xffff),0x234,4,0xec,0);
    func_0x00011eeb9d90(axStack_10,0,0,&uStack_14);
    iVar6 = func_0x00011eea3360();
    func_0x00011ef8ace0(&uStack_14,&uStack_18,*(xunknown1 *)(iVar6 + 0x1174),uStack_18);
  }
  return;
}
