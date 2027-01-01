
int4 F_2F8CF0(int8 param_1)

{
  int2 iVar1;
  uint1 uVar2;
  char cVar3;
  int4 iVar4;
  int4 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  
  uVar2 = func_0x00011ceeee30();
  cVar3 = func_0x00011cd2f440(param_1);
  if (cVar3 == '\0') {
    if (uVar2 < 2) goto code_r0x00011cd2ed8c;
  }
  else if (*(int2 *)(param_1 + 0x536) == -0x8000) {
code_r0x00011cd2ed8c:
    func_0x00011d3c1440(param_1 != 0,xRam000000011cd2edb0,0x10cb);
    return 0;
  }
  func_0x00011d3c1440(param_1 != 0,xRam000000011cd2edb0,0x10cb);
  iVar4 = func_0x00011cd2c320(param_1,uVar2);
  iVar5 = func_0x00011cd2f910(param_1);
  if ((iVar4 - iVar5 & 0xffffU) >> 0xf == 0) {
    return 0;
  }
  iVar4 = (int4)(int2)-(int2)(iVar4 - iVar5);
  iVar5 = iVar4;
  if ((iVar4 < 0) && (-1 < iVar4 + -0xff)) {
    iVar5 = iVar4 + -0xff;
  }
  uVar7 = iVar5 >> 8 & 0xff;
  iVar5 = uVar7 * 0x100;
  uVar6 = iVar4 + uVar7 * -0x100;
  uVar7 = uVar6 & 0xffff;
  iVar1 = (int2)uVar6;
  if (iVar1 < 0) {
    uVar6 = -uVar7 & 0xffff;
    iVar1 = (int2)-uVar7;
    if (iVar1 == 0x56) {
      uVar6 = 0x55;
    }
    else if (iVar1 == 0xaa) {
      uVar6 = 0xab;
    }
    return iVar5 + (-uVar6 & 0xffff);
  }
  if (iVar1 == 0x56) {
    return iVar5 + 0x55;
  }
  if (iVar1 == 0xaa) {
    uVar7 = 0xab;
  }
  return iVar5 + uVar7;
}
