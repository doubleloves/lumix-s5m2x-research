
uint4 F_1A2C0(xunknown8 *param_1,int8 param_2,uint8 param_3,xunknown8 param_4,xunknown8 param_5,xunknown8 param_6,
             xunknown8 param_7)

{
  int4 iVar1;
  int4 *piVar2;
  uint4 uVar3;
  int8 iVar4;
  uint8 uVar5;
  uint4 uVar6;
  int4 iStack_4;
  
  piVar2 = piRam000000011edd0508;
  param_3 = param_3 & 0xffffffff;
  uVar6 = *(uint4 *)(param_1 + 0x38e);
  iVar1 = *piRam000000011edd0508;
  if ((int4)uVar6 < iVar1) {
    if (*piRam000000011edd0510 == 0) {
      return 0xfffffff6;
    }
    if (param_1[0x38d] != 0) {
      func_0x00011edd32c0(param_1[0x38d]);
      iVar1 = *piVar2;
    }
    if (*piRam000000011edd0518 == 1) {
      uVar3 = iVar1 + 0x406;
      if (-1 < (int4)(iVar1 + 0x207U)) {
        uVar3 = iVar1 + 0x207U;
      }
      iVar1 = (uVar3 & 0xfffffe00) - 8;
    }
    *(int4 *)(param_1 + 0x38e) = iVar1;
    iVar4 = func_0x00011edd3200();
    param_1[0x38d] = iVar4;
    if (iVar4 == 0) {
      if (*piRam000000011edd0518 != 1) {
code_r0x00011edd04d8:
        param_1[0x38d] = 0;
        *(xunknown4 *)(param_1 + 0x38e) = 0;
        return 0xfffffff6;
      }
      uVar5 = func_0x00011edd31b0();
      if ((int4)uVar5 < (int4)uVar6) {
        uVar5 = (uint8)uVar6;
        *(uint4 *)(param_1 + 0x38e) = uVar6;
      }
      else {
        *(int4 *)(param_1 + 0x38e) = (int4)uVar5;
      }
      iVar4 = func_0x00011edd3200(uVar5);
      param_1[0x38d] = iVar4;
      if (iVar4 == 0) goto code_r0x00011edd04d8;
    }
    uVar6 = *(uint4 *)(param_1 + 0x38e);
    if (*(int4 *)((int8)param_1 + 0x1c74) < (int4)uVar6) {
      *(uint4 *)((int8)param_1 + 0x1c74) = uVar6;
    }
  }
  else {
    iVar4 = param_1[0x38d];
  }
  uVar5 = -(param_3 >> 0x1f) & 0xfffffffe00000000 | param_3 << 1;
  iStack_4 = 0;
  if (*(char *)(param_1 + 0x3ab) == '\0') {
    uVar3 = func_0x00011ede4650(*param_1,*(xunknown2 *)(*(int8 *)(param_2 + 8) + uVar5));
    uVar6 = uVar3 + 0xf;
    if (uVar6 < 0xf) goto code_r0x00011edd0424;
code_r0x00011edd0350:
    uVar6 = uVar3 & 3;
    if ((int4)uVar3 < 1) {
      uVar6 = 0;
    }
  }
  else {
    uVar3 = func_0x00011ede46a0(*param_1,*(xunknown2 *)(*(int8 *)(param_2 + 8) + uVar5),param_3,iVar4,uVar6,&iStack_4)
    ;
    uVar6 = uVar3 + 0xf;
    if (0xe < uVar6) goto code_r0x00011edd0350;
code_r0x00011edd0424:
    uVar6 = *(uint4 *)(iRam000000011edd0520 + (uint8)uVar6 * 4);
    if ((int4)uVar6 < 0) {
      iVar1 = *piRam000000011edd0510;
      goto joined_r0x00011edd0440;
    }
  }
  if (0 < iStack_4) {
    if (*(int4 *)((int8)param_1 + 0x74) == 1) {
      F_1A130(param_1,param_1[0x38d],iStack_4,param_4,param_5,param_6,param_7);
    }
    else {
      F_19F70();
    }
  }
  iVar1 = *piRam000000011edd0510;
joined_r0x00011edd0440:
  if (iVar1 != 1) {
    return uVar6;
  }
  if (param_1[0x38d] != 0) {
    func_0x00011edd32c0();
  }
  param_1[0x38d] = 0;
  *(xunknown4 *)(param_1 + 0x38e) = 0;
  return uVar6;
}
