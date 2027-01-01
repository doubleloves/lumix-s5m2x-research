
/* WARNING: Possible PIC construction at 0x00011d230888: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d230a9c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d230adc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d230b0c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d230b3c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d230b6c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d230b40) */
/* WARNING: Removing unreachable block (ram,0x00011d230b10) */
/* WARNING: Removing unreachable block (ram,0x00011d230ae0) */
/* WARNING: Removing unreachable block (ram,0x00011d230aa0) */
/* WARNING: Removing unreachable block (ram,0x00011d230b70) */

uint8 F_7FA7E0(int8 param_1,int8 param_2,xunknown8 param_3,uint4 *param_4)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown1 xVar3;
  char cVar4;
  int4 iVar5;
  int4 iVar6;
  int4 iVar7;
  int4 iVar8;
  int4 iVar9;
  uint4 uVar10;
  uint8 uVar11;
  xunknown8 xVar12;
  
  uVar1 = *(uint4 *)(param_2 + 4);
  uVar2 = *(uint4 *)(param_2 + -0x6638);
  iVar5 = *(int4 *)(param_1 + 8);
  if (iVar5 == 0) {
    xVar12 = 0;
  }
  else if (iVar5 == 1) {
    xVar12 = 1;
  }
  else {
    xVar12 = 2;
    if (iVar5 != 2) {
      return 0;
    }
  }
  xVar3 = 4;
  if (*(int4 *)(param_1 + 0x30) != 0) {
    xVar3 = 1;
  }
  *(xunknown1 *)(param_2 + 8) = xVar3;
  if (*(char *)(param_2 + 0x108) != '\0') {
    iVar5 = func_0x00011ca36abc();
    uVar10 = func_0x00011ca36abc();
    *(uint4 *)(param_2 + 0x10c) = uVar10 & 0xffff | iVar5 << 0x10;
    iVar5 = func_0x00011ca36abc();
    uVar10 = func_0x00011ca36abc();
    *(uint4 *)(param_2 + 0x110) = uVar10 & 0xffff | iVar5 << 0x10;
    iVar5 = func_0x00011ca36abc();
    uVar10 = func_0x00011ca36abc();
    *(uint4 *)(param_2 + 0x114) = uVar10 & 0xffff | iVar5 << 0x10;
    iVar5 = func_0x00011ca36abc();
    uVar10 = func_0x00011ca36abc();
    *(uint4 *)(param_2 + 0x118) = uVar10 & 0xffff | iVar5 << 0x10;
  }
  iVar5 = func_0x00011da80040(xVar12,param_2 + 0x108);
  if (iVar5 == 0) {
    func_0x00011ca370a4(param_3,param_2 + 8,6);
    cVar4 = func_0x00011d239110(uVar2,uVar1,param_1,param_4);
    if (cVar4 == '\0') {
code_r0x00011d230998:
      if (*(uint4 *)(param_1 + 8) == 2) {
        *param_4 = uVar2;
        param_4[1] = uVar1;
        param_4[2] = uVar2;
        param_4[3] = uVar1;
        return (uint8)uVar2;
      }
      param_4[(uint8)*(uint4 *)(param_1 + 8) * 2] = uVar2;
      uVar2 = *(uint4 *)(param_1 + 8);
      param_4[(uint8)uVar2 * 2 + 1] = uVar1;
      return (uint8)uVar2;
    }
    iVar5 = func_0x00011da7eda0(xVar12,param_2 + 0xe);
    if (iVar5 != 0) {
      func_0x00011d3c1440(0,xRam000000011d230b90,0xb2);
    }
    iVar6 = func_0x00011da7ee70(xVar12,param_2 + 0x10);
    if (iVar6 == 0) {
      iVar6 = func_0x00011da7f080(xVar12,param_2 + 0x2e);
      if (iVar6 != 0) {
        func_0x00011d3c1440(0,xRam000000011d230b90,0xbe);
      }
      iVar7 = func_0x00011da7f1a0(xVar12,param_2 + 0x37);
      if (iVar7 == 0) {
        iVar7 = func_0x00011da7f270(xVar12,param_2 + 0x38);
        if (iVar7 != 0) {
          func_0x00011d3c1440(0,xRam000000011d230b90,0xca);
        }
        iVar8 = func_0x00011da7f360(xVar12,param_2 + 0x3e);
        if (iVar8 == 0) {
          iVar8 = func_0x00011da7f510(xVar12,param_2 + 0x54);
          if (iVar8 != 0) {
            func_0x00011d3c1440(0,xRam000000011d230b90,0xd6);
          }
          iVar9 = func_0x00011da7fa10(xVar12,param_2 + 0xaa);
          if (iVar9 == 0) {
            iVar9 = func_0x00011da7faf0(xVar12,param_2 + 0xac);
            if ((iVar9 == 0) && (uVar11 = func_0x00011da7fc60(xVar12,param_2 + 0xbc), (int4)uVar11 == 0)) {
              if (iVar8 != 0 || (iVar7 != 0 || (iVar6 != 0 || iVar5 != 0))) {
                return uVar11;
              }
              goto code_r0x00011d230998;
            }
          }
        }
      }
    }
  }
  return 0;
}
