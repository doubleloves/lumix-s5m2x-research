
void F_442B80(void)

{
  uint2 uVar1;
  uint4 uVar2;
  int8 iVar3;
  bool bVar4;
  xunknown4 xVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 in_x5;
  int8 *unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x22;
  char *unaff_x23;
  int8 unaff_x24;
  
  func_0x00011d3c1440(in_x5 != 0,xRam000000011ce78bc0,0xb6);
  *(uint4 *)((int8)unaff_x19 + 0x14) = (*(uint2 *)(*(int8 *)(*unaff_x19 + 0x38) + 6) + 5) / 6;
  *(uint4 *)(unaff_x19 + 3) = (*(uint2 *)(*(int8 *)(*unaff_x19 + 0x38) + 8) + 5) / 6;
  uVar6 = func_0x00011cd4a240();
  uVar6 = uVar6 & 0xffff;
  uVar1 = *(uint2 *)(*(int8 *)(*unaff_x19 + 0x38) + 6);
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = uVar6 / uVar1;
  }
  *(uint4 *)((int8)unaff_x19 + 0xc) = uVar6 - uVar2 * uVar1 & 0xffff;
  uVar2 = 0;
  uVar7 = (uint4)*(uint2 *)(*(int8 *)(*unaff_x19 + 0x38) + 6);
  if (uVar7 != 0) {
    uVar2 = uVar6 / uVar7;
  }
  *(uint4 *)(unaff_x19 + 2) = uVar2;
  *(xunknown1 *)(unaff_x19 + 1) = 1;
  if (unaff_x24 == 0) {
    func_0x00011d3c1440(unaff_x21 != 0,xRam000000011ce78bc0,0xf4);
    xVar5 = func_0x00011ce72be0();
    iVar3 = iRam000000011ce78bd8;
    *(xunknown4 *)((int8)unaff_x19 + 0x1c) = xVar5;
    func_0x00011ce76ee0(*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f47),*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f39),
                        *(xunknown2 *)(iVar3 + 0xba),0,unaff_x19 + 4);
    xVar5 = func_0x00011d272180(unaff_x21 + 0xf88);
    func_0x00011ce744a0(1,xVar5,0,0,(int8)unaff_x19 + 0x24);
  }
  else {
    xVar5 = func_0x00011ce72bd0();
    *(xunknown4 *)((int8)unaff_x19 + 0x1c) = xVar5;
    func_0x00011ce76ee0(*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f47),*(xunknown1 *)(iRam000000011ce78bd0 + 0x2f39),
                        *(xunknown2 *)(unaff_x22 + 6),0,unaff_x19 + 4);
    func_0x00011ce744a0(0,*(int4 *)(unaff_x24 + 0x46c) == 1);
  }
  bVar4 = true;
  if (*(char *)(unaff_x20 + 0x10a) != '\x01') {
    bVar4 = *unaff_x23 == '\r';
  }
  *(bool *)((int8)unaff_x19 + 0x34) = bVar4;
  return;
}
