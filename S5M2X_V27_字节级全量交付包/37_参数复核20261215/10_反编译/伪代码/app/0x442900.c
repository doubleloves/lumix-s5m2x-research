
void F_442900(int8 param_1,char *param_2,int8 param_3,int8 param_4,int8 param_5,int8 param_6,int8 *param_7)

{
  uint2 uVar1;
  xunknown2 xVar2;
  xunknown2 xVar3;
  bool bVar4;
  xunknown4 xVar5;
  uint4 uVar6;
  int8 iVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  int8 iVar10;
  uint4 uVar11;
  
  iVar7 = param_4 + 0x18;
  if (param_4 == 0) {
    iVar7 = iRam000000011ce78bb8;
  }
  *param_7 = iVar7;
  if (*(char *)(param_1 + 0x21c) == '\x01') {
    if (param_5 == 0) {
      func_0x00011d3c1440(param_6 != 0,xRam000000011ce78bc0,0xb6);
      xVar2 = *(xunknown2 *)(param_6 + 0x466);
      xVar3 = *(xunknown2 *)(param_6 + 0x464);
      iVar10 = param_6 + 0x10;
      xVar9 = 0xf;
      xVar5 = 3;
      iVar7 = *param_7;
    }
    else {
      xVar2 = *(xunknown2 *)(param_5 + 0xda);
      xVar3 = *(xunknown2 *)(param_5 + 0x4c);
      iVar10 = param_5 + 0xf58;
      xVar5 = *(xunknown4 *)(param_5 + 4);
      xVar9 = *(xunknown4 *)(param_5 + 0xf6c);
    }
    uVar11 = (*(uint2 *)(*(int8 *)(iVar7 + 0x38) + 6) + 5) / 6;
    *(uint4 *)((int8)param_7 + 0x14) = uVar11;
    uVar6 = *(uint2 *)(*(int8 *)(iVar7 + 0x38) + 8) + 5;
    *(uint4 *)(param_7 + 3) = uVar6 / 6;
    uVar6 = func_0x00011cd4a240(param_1,xVar5,xVar9,xVar2,xVar3,iVar10,0x140,0xf0,*(xunknown2 *)(param_1 + 0x218),
                                *(xunknown2 *)(param_1 + 0x21a),0x140,0xf0,(int2)uVar11,(int2)((uint8)uVar6 / 6));
    uVar6 = uVar6 & 0xffff;
    uVar1 = *(uint2 *)(*(int8 *)(*param_7 + 0x38) + 6);
    uVar11 = 0;
    if (uVar1 != 0) {
      uVar11 = uVar6 / uVar1;
    }
    *(uint4 *)((int8)param_7 + 0xc) = uVar6 - uVar11 * uVar1 & 0xffff;
    uVar11 = 0;
    uVar8 = (uint4)*(uint2 *)(*(int8 *)(*param_7 + 0x38) + 6);
    if (uVar8 != 0) {
      uVar11 = uVar6 / uVar8;
    }
    *(uint4 *)(param_7 + 2) = uVar11;
    *(xunknown1 *)(param_7 + 1) = 1;
  }
  else if (*(int2 *)(iRam000000011ce78bc8 + 0x181a) == 1) {
    *(uint4 *)((int8)param_7 + 0xc) = (*(uint2 *)(*(int8 *)(iVar7 + 0x38) + 6) >> 1) - 1;
    *(xunknown4 *)((int8)param_7 + 0x14) = 2;
    uVar1 = *(uint2 *)(*(int8 *)(iVar7 + 0x38) + 8);
    *(xunknown1 *)(param_7 + 1) = 1;
    *(uint4 *)(param_7 + 2) = (uVar1 >> 1) - 1;
    *(xunknown4 *)(param_7 + 3) = 2;
  }
  else {
    *(xunknown1 *)(param_7 + 1) = 0;
    *(xunknown8 *)((int8)param_7 + 0xc) = 0x400000004;
    *(xunknown8 *)((int8)param_7 + 0x14) = 0x400000004;
  }
  if (param_6 == 0) {
    func_0x00011d3c1440(param_5 != 0,xRam000000011ce78bc0,0xf4);
    xVar5 = func_0x00011ce72be0();
    iVar7 = iRam000000011ce78bd8;
    *(xunknown4 *)((int8)param_7 + 0x1c) = xVar5;
    func_0x00011ce76ee0(*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f47),*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f39),
                        *(xunknown2 *)(iVar7 + 0xba),0,param_7 + 4);
    xVar5 = func_0x00011d272180(param_5 + 0xf88);
    func_0x00011ce744a0(1,xVar5,0,0,(int8)param_7 + 0x24);
  }
  else {
    xVar5 = func_0x00011ce72bd0(param_3);
    *(xunknown4 *)((int8)param_7 + 0x1c) = xVar5;
    func_0x00011ce76ee0(*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f47),*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f39),
                        *(xunknown2 *)(param_3 + 6),0,param_7 + 4);
    func_0x00011ce744a0(0,*(int4 *)(param_6 + 0x46c) == 1,param_3,0,(int8)param_7 + 0x24);
  }
  bVar4 = true;
  if (*(char *)(param_1 + 0x10a) != '\x01') {
    bVar4 = *param_2 == '\r';
  }
  *(bool *)((int8)param_7 + 0x34) = bVar4;
  return;
}
