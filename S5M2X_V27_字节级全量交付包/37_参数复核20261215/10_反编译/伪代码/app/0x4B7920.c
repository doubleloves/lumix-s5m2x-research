
void F_4B7920(xunknown1 *param_1,int8 param_2)

{
  uint1 uVar1;
  int2 iVar2;
  uint8 uVar3;
  int8 iVar4;
  int4 iVar5;
  int4 iVar6;
  uint4 uVar7;
  int8 iVar8;
  xunknown4 axStack_a0 [2];
  uint2 auStack_98 [4];
  int8 aiStack_90 [3];
  uint2 auStack_78 [4];
  int8 aiStack_70 [2];
  xunknown4 xStack_60;
  xunknown4 axStack_50 [2];
  xunknown2 axStack_48 [4];
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown2 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  
  uVar3 = func_0x00011cee5220(*param_1,param_1[0x1b]);
  if (param_1[0x1a] == '\0') {
    uVar1 = *(uint1 *)(param_2 + 0xaec);
    if (uVar1 == 0x16) {
      uVar7 = (uint4)uVar3 & 0xff;
      if ((uVar7 < 0x40) && ((0xc701000000000140U >> (uVar3 & 0x3f) & 1) != 0)) {
        auStack_98[0] = 0;
        aiStack_90[1] = 0;
        aiStack_90[0] = 0;
        auStack_78[0] = 0;
        aiStack_70[1] = 0;
        aiStack_70[0] = 0;
        aiStack_90[2] = 0;
        xStack_60 = 3;
        axStack_a0[0] = func_0x00011ceed010(3,*(xunknown4 *)(param_1 + 0xc));
        if (((uint1)param_1[4] < 0x15) &&
           (iVar4 = *(int8 *)(iRam000000011ceee7f8 + (uint8)(uint1)param_1[4] * 8), iVar4 != 0)) {
          auStack_98[0] = auStack_98[0] + 1;
          if (auStack_98[0] < 4) {
            aiStack_90[(int4)(auStack_98[0] - 1)] = iVar4;
          }
          else {
            func_0x00011ceed5c0(auStack_98);
          }
        }
        if (((uint1)param_1[5] < 0x15) &&
           (iVar4 = *(int8 *)(iRam000000011ceee800 + (uint8)(uint1)param_1[5] * 8), iVar4 != 0)) {
          auStack_98[0] = auStack_98[0] + 1;
          if (auStack_98[0] < 4) {
            aiStack_90[(int4)(auStack_98[0] - 1)] = iVar4;
          }
          else {
            func_0x00011ceed5c0(auStack_98);
          }
        }
        uVar1 = param_1[6];
        iVar6 = 0x13;
        iVar5 = 0x13;
      }
      else {
        if (((0x37 < uVar7) || ((0xe0000100000008U >> (uVar3 & 0x3f) & 1) == 0)) && ((uVar7 - 0x1b & 0xf7) != 0)) {
          uVar7 = (uint1)param_1[3] - 1 & 0xff;
          if (uVar7 < 0x22) {
            uVar7 = (uint4)*(uint1 *)(iRam000000011ceee760 + (uint8)uVar7);
            goto code_r0x00011ceed9e0;
          }
          goto code_r0x00011ceedbc8;
        }
        auStack_98[0] = 0;
        aiStack_90[1] = 0;
        aiStack_90[0] = 0;
        auStack_78[0] = 0;
        aiStack_70[1] = 0;
        aiStack_70[0] = 0;
        aiStack_90[2] = 0;
        xStack_60 = 4;
        axStack_a0[0] = func_0x00011ceed010(4,*(xunknown4 *)(param_1 + 0xc));
        if (((uint1)param_1[4] < 0x15) &&
           (iVar4 = *(int8 *)(iRam000000011ceee7f8 + (uint8)(uint1)param_1[4] * 8), iVar4 != 0)) {
          auStack_98[0] = auStack_98[0] + 1;
          if (auStack_98[0] < 4) {
            aiStack_90[(int4)(auStack_98[0] - 1)] = iVar4;
          }
          else {
            func_0x00011ceed5c0(auStack_98);
          }
        }
        if (((uint1)param_1[5] < 0x15) &&
           (iVar4 = *(int8 *)(iRam000000011ceee800 + (uint8)(uint1)param_1[5] * 8), iVar4 != 0)) {
          auStack_98[0] = auStack_98[0] + 1;
          if (auStack_98[0] < 4) {
            aiStack_90[(int4)(auStack_98[0] - 1)] = iVar4;
          }
          else {
            func_0x00011ceed5c0(auStack_98);
          }
        }
        uVar1 = param_1[6];
        iVar6 = 0x14;
        iVar5 = 0x14;
      }
      if ((uVar1 < 0x15) && (iVar4 = *(int8 *)(iRam000000011ceee808 + (uint8)uVar1 * 8), iVar5 = iVar6, iVar4 != 0)) {
        auStack_98[0] = auStack_98[0] + 1;
        if (auStack_98[0] < 4) {
          aiStack_90[(int4)(auStack_98[0] - 1)] = iVar4;
        }
        else {
          func_0x00011ceed5c0(auStack_98);
        }
      }
    }
    else {
      if (uVar1 < 0x13) {
        uVar7 = *(uint4 *)(iRam000000011ceee758 + (uint8)uVar1 * 4);
code_r0x00011ceed9e0:
        auStack_98[0] = 0;
        aiStack_90[1] = 0;
        aiStack_90[0] = 0;
        auStack_78[0] = 0;
        aiStack_70[1] = 0;
        aiStack_70[0] = 0;
        aiStack_90[2] = 0;
        if (uVar7 - 1 < 0x24) {
                    /* WARNING: Could not recover jumptable at 0x00011ceeda18. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((int8)*(int2 *)(iRam000000011ceee768 + (uint8)(uVar7 - 1) * 2) * 4 + 0x11ceeda1c))();
          return;
        }
        goto code_r0x00011ceed964;
      }
code_r0x00011ceedbc8:
      auStack_98[0] = 0;
      aiStack_90[1] = 0;
      aiStack_90[0] = 0;
      auStack_78[0] = 0;
      aiStack_70[1] = 0;
      aiStack_70[0] = 0;
      aiStack_90[2] = 0;
      func_0x00011ceed600(param_1,axStack_a0);
      iVar5 = 0x10;
    }
  }
  else {
code_r0x00011ceed964:
    aiStack_70[1] = 0;
    aiStack_70[0] = 0;
    auStack_78[0] = 0;
    aiStack_90[2] = 0;
    aiStack_90[1] = 0;
    aiStack_90[0] = 0;
    auStack_98[0] = 0;
    axStack_a0[0] = func_0x00011ceed010(0xf,*(xunknown4 *)(param_1 + 0xc));
    xStack_60 = 0;
    iVar5 = 0;
  }
  iVar4 = param_2 + 8;
  if (*(char *)(param_2 + 0xaec) == '\x16') {
    func_0x00011ceed780(axStack_a0[0],auStack_98,iVar4);
    goto code_r0x00011ceed9a0;
  }
  iVar2 = func_0x00011cd4a210();
  if (iVar2 != 0) {
    if (iVar2 < 1) {
      if (iVar2 == -0xab) {
        iVar8 = iRam000000011ceee748;
      }
      else {
        if (iVar2 != -0x55) {
code_r0x00011ceeda4c:
          func_0x00011d3c1460(0,(int8)iVar2,xRam000000011ceee810,0x6c1);
          goto code_r0x00011ceeda68;
        }
        iVar8 = iRam000000011ceee750;
      }
    }
    else if (iVar2 == 0xab) {
      iVar8 = iRam000000011ceee738;
    }
    else if (iVar2 == 0x1ab) {
      iVar8 = iRam000000011ceee730;
    }
    else {
      if (iVar2 != 0x55) goto code_r0x00011ceeda4c;
      iVar8 = iRam000000011ceee740;
    }
    if (iVar8 != 0) {
      auStack_98[0] = auStack_98[0] + 1;
      if (auStack_98[0] < 4) {
        aiStack_90[(int4)(auStack_98[0] - 1)] = iVar8;
      }
      else {
        func_0x00011ceed5c0(auStack_98);
      }
      auStack_78[0] = auStack_78[0] + 1;
      if (auStack_78[0] < 3) {
        aiStack_70[(int4)(auStack_78[0] - 1)] = iVar8;
      }
      else {
        func_0x00011ceed740(auStack_98);
      }
    }
  }
code_r0x00011ceeda68:
  func_0x00011ceed780(axStack_a0[0],auStack_98,iVar4);
  if (iVar5 - 0x1dU < 2) {
    axStack_48[0] = 0;
    xStack_38 = 0;
    xStack_40 = 0;
    xStack_28 = 0;
    xStack_18 = 0;
    xStack_20 = 0;
    xStack_30 = 0;
    func_0x00011ceed600(param_1,axStack_50);
    func_0x00011ceed450(axStack_50[0],axStack_48,iVar4);
    *(xunknown4 *)(param_2 + 0xae8) = xStack_60;
    return;
  }
code_r0x00011ceed9a0:
  *(xunknown4 *)(param_2 + 0xae8) = xStack_60;
  return;
}
