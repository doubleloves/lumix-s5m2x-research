
uint8 F_288D80(int8 param_1,uint4 *param_2,int8 param_3)

{
  uint2 uVar1;
  int4 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint8 uVar5;
  int4 iVar6;
  uint2 *puVar7;
  int2 iStack_8;
  xunknown1 axStack_6 [2];
  int2 iStack_4;
  xunknown1 axStack_2 [2];
  
  if (param_1 == 0) {
    return 0xffffffff;
  }
  if ((param_3 != 0) && (*(int8 *)(param_1 + 8) != param_3)) {
    func_0x00011f03ea70(param_1,param_3);
  }
  *(xunknown4 *)(param_1 + 4) = 0;
  *(int8 *)(param_1 + 0x88) = param_1;
  *(xunknown4 *)(param_1 + 0x90) = 0;
  if (param_2[1] != 0) {
    iVar2 = func_0x00011edd37b0((int2)*param_2,0);
    if (iVar2 == 0) {
      *(xunknown4 *)(param_1 + 4) = 1;
    }
    else {
      *(xunknown4 *)(param_1 + 0x90) = 1;
    }
  }
  *(xunknown8 *)(param_1 + 0xe0) = *(xunknown8 *)(param_2 + 4);
  *(uint4 *)(param_1 + 0xe8) = param_2[6];
  *(xunknown4 *)(param_1 + 0xec) = 0;
  iVar2 = func_0x00011f03dcb0(param_1,*param_2,&iStack_8,axStack_6,&iStack_4,axStack_2);
  if (iVar2 != 0) {
    *(uint4 *)(param_1 + 0x844) = param_2[2];
    uVar4 = *param_2;
    *(xunknown4 *)(param_1 + 0x860) = 0;
    *(xunknown8 *)(param_1 + 0x868) = 0;
    if (*(int4 *)(param_1 + 0x840) != 0) {
      puVar7 = *(uint2 **)(param_1 + 0x850);
      if (0 < *(int4 *)(param_1 + 0x848)) {
        if (uVar4 == *puVar7) {
code_r0x00011f03ef50:
          uVar1 = puVar7[1];
          *(uint4 *)(param_1 + 0x860) = (uint4)puVar7[3] - (uint4)uVar1;
          *(int8 *)(param_1 + 0x868) = *(int8 *)(param_1 + 0x858) + (int8)(int4)((uint4)uVar1 * 3);
        }
        else if ((int4)(uint4)*puVar7 <= (int4)uVar4) {
          uVar3 = 0;
          do {
            puVar7 = puVar7 + 2;
            uVar3 = uVar3 + 1 & 0xffff;
            if (*(int4 *)(param_1 + 0x848) <= (int4)uVar3) break;
            if (uVar4 == *puVar7) goto code_r0x00011f03ef50;
          } while ((int4)(uint4)*puVar7 <= (int4)uVar4);
        }
      }
    }
    iVar2 = 0;
    if (iStack_8 != 0) {
      iStack_8 = (int2)(((int4)iStack_8 * *piRam000000011f03efa8) / 1000);
      iVar2 = (int4)iStack_8;
    }
    iVar6 = 0;
    if (iStack_4 != 0) {
      iStack_4 = (int2)(((int4)iStack_4 * *piRam000000011f03efa8) / 1000);
      iVar6 = (int4)iStack_4;
    }
    *(int4 *)(param_1 + 0xcc) = iVar2;
    *(int4 *)(param_1 + 0xd0) = iVar6;
    *(xunknown8 *)(param_1 + 0xf0) = 0;
    if (0 < *(int4 *)(param_1 + 100)) {
      uVar5 = func_0x00011f03e230(param_1,0,0);
      if ((int4)uVar5 != 0) {
        return uVar5;
      }
      uVar3 = *(uint4 *)(param_1 + 0xec);
      param_2[7] = uVar3;
      uVar4 = 0;
      if ((int4)param_2[6] < (int4)uVar3) {
        uVar4 = 0xfffffffc;
      }
      return (uint8)uVar4;
    }
  }
  return 0xffffd8f0;
}
