
int8 F_249A0(int8 param_1,uint2 param_2,int2 param_3,int2 param_4,uint4 param_5,uint4 param_6)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  int4 iVar4;
  int8 iVar5;
  
  uVar2 = (uint4)param_3;
  uVar3 = (uint4)param_4;
  iVar5 = *(int8 *)(param_1 + 0x28);
  uVar1 = *(uint4 *)(iVar5 + 0xc);
  if (uVar1 < 0x12f) {
    if (uVar1 < 0x12d) {
      if (uVar1 != 300) {
        return 0;
      }
      if (*(int4 *)(iVar5 + 0x14) < (int4)uVar2) {
        return 0;
      }
      if (*(int4 *)(iVar5 + 0x14) < (int4)uVar3) {
        return 0;
      }
    }
  }
  else {
    if (uVar1 != 0x12f) {
      return 0;
    }
    if (*(int4 *)(iVar5 + 0x14) < (int4)uVar2) {
      return 0;
    }
  }
  if ((*(int4 *)(param_1 + 0x18) == 0) ||
     (iVar4 = func_0x00011edda140(param_1,(uint4)param_2 + ((uVar2 & 0xff) * 0x100 + (uVar3 & 0xff)) * 0x10000,
                                  (param_5 & 0xffff) + param_6 * 0x10000,*(xunknown8 *)(param_1 + 0x30),param_1 + 0x18
                                  ,0xffffffff,*(xunknown4 *)(iVar5 + 0x10)), iVar4 < 0)) {
    return 0;
  }
  if (*(int4 *)(param_1 + 0x18) != 0) {
    func_0x00011edda470(param_1,(int4)(int2)param_2,uVar2,uVar3,param_5 & 0xffff,param_6 & 0xffff);
  }
  return *(int8 *)(param_1 + 0x48) + (int8)(int4)*(int2 *)(*(int8 *)(param_1 + 0x30) + (int8)iVar4 * 8 + 6) * 0x18;
}
