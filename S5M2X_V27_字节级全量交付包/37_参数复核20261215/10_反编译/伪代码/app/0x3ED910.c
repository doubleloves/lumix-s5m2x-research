
/* WARNING: Removing unreachable block (ram,0x00011ce22f00) */
/* WARNING: Removing unreachable block (ram,0x00011ce22cfc) */
/* WARNING: Removing unreachable block (ram,0x00011ce22d30) */
/* WARNING: Removing unreachable block (ram,0x00011ce22d38) */
/* WARNING: Removing unreachable block (ram,0x00011ce22ff0) */
/* WARNING: Removing unreachable block (ram,0x00011ce22d3c) */
/* WARNING: Removing unreachable block (ram,0x00011ce22d58) */
/* WARNING: Removing unreachable block (ram,0x00011ce23054) */
/* WARNING: Removing unreachable block (ram,0x00011ce22d14) */
/* WARNING: Removing unreachable block (ram,0x00011ce22af4) */
/* WARNING: Removing unreachable block (ram,0x00011ce22afc) */
/* WARNING: Removing unreachable block (ram,0x00011ce22e60) */
/* WARNING: Removing unreachable block (ram,0x00011ce22b00) */
/* WARNING: Removing unreachable block (ram,0x00011ce22e44) */
/* WARNING: Removing unreachable block (ram,0x00011ce22b08) */
/* WARNING: Removing unreachable block (ram,0x00011ce22e78) */
/* WARNING: Removing unreachable block (ram,0x00011ce22ee0) */
/* WARNING: Removing unreachable block (ram,0x00011ce22f48) */
/* WARNING: Removing unreachable block (ram,0x00011ce22f54) */
/* WARNING: Removing unreachable block (ram,0x00011ce22f68) */
/* WARNING: Removing unreachable block (ram,0x00011ce22fc0) */
/* WARNING: Removing unreachable block (ram,0x00011ce22f38) */
/* WARNING: Removing unreachable block (ram,0x00011ce22e24) */

void F_3ED910(int4 param_1,xunknown4 param_2,uint4 param_3)

{
  uint4 uVar1;
  xunknown2 xVar2;
  xunknown8 xVar3;
  char cVar4;
  char cVar5;
  int4 iVar6;
  xunknown4 xVar7;
  int8 iVar8;
  xunknown8 xVar9;
  uint8 uVar10;
  xunknown2 *pxVar11;
  uint8 uVar12;
  xunknown8 unaff_x19;
  xunknown8 unaff_x20;
  xunknown8 unaff_x21;
  xunknown8 unaff_x22;
  uint4 uStack_60;
  uint4 uStack_5c;
  xunknown8 xStack_58;
  xunknown8 xStack_50;
  xunknown8 xStack_48;
  uint8 uStack_40;
  xunknown8 xStack_38;
  
  func_0x00011ce3f3c0(1,xRam000000011ce23990,param_1,param_2,param_3);
  func_0x00011ca3636c(0x1e);
  *pxRam000000011ce23998 = 1;
  cVar5 = func_0x00011ce065e0();
  iVar8 = func_0x00011d1fea20(0x42cc88800,1);
  uVar12 = iVar8 + 0x7fU & 0xffffffffffffff80;
  xStack_50 = 0;
  xStack_48 = 0;
  uStack_40 = 0;
  xStack_38 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  func_0x00011ce3f3c0(2,xRam000000011ce23098,param_1,param_2,0,1,param_3,0,unaff_x19,unaff_x20,unaff_x21,unaff_x22);
  func_0x00011ce3f3c0(2,xRam000000011ce230a0,uVar12,0x18000);
  iVar6 = func_0x00011d202d70();
  if ((iVar6 == 0) && ((iVar6 = func_0x00011ce22390(), iVar6 == 4 || (iVar6 = func_0x00011ce22390(), iVar6 == 5)))) {
    func_0x00011ce1e460();
    func_0x00011ce223f0(0);
  }
  cVar4 = func_0x00011ce223f0(3);
  if (cVar4 == '\0') {
    func_0x00011d3c1440(0,xRam000000011ce230a8,0x180);
    return;
  }
  func_0x00011ce02b30();
  xVar9 = func_0x00011ce41db0(uVar12);
  iVar8 = iRam000000011ce23090;
  uStack_60 = 0x8000;
  if (param_1 == 2) {
    uStack_60 = 0x18000;
    uStack_5c = 0xc000;
    func_0x00011ce3f3c0(2,xRam000000011ce230b8);
  }
  else {
    uStack_5c = 0x4000;
    func_0x00011ce3f3c0(2,xRam000000011ce230b8);
    if (param_1 != 3) {
      uVar10 = 0;
      pxVar11 = (xunknown2 *)(uVar12 + 2);
      if (uStack_60 >> 1 != 0) {
        do {
          xVar2 = *(xunknown2 *)(iVar8 + (uint8)((uint4)(uVar10 >> 1) % 0x10) * 2);
          *pxVar11 = xVar2;
          *(xunknown2 *)(uVar12 + uVar10 * 2) = xVar2;
          uVar1 = (int4)uVar10 + 2;
          uVar10 = (uint8)uVar1;
          pxVar11 = pxVar11 + 2;
        } while (uVar1 < uStack_60 >> 1);
      }
      goto code_r0x00011ce22b90;
    }
  }
  xVar3 = xRam000000011ce230a8;
  func_0x00011d3c1460(1,0,xRam000000011ce230a8,0x1c6);
  if (param_3 < 4) {
    func_0x00011ce07730(param_1,param_2,cVar5,&xStack_58,&uStack_60,&uStack_5c,param_3);
    xVar9 = func_0x00011ce41db0(xStack_58);
  }
  else {
    func_0x00011d3c1460(cVar5 == '\0',cVar5,xVar3,0x1d5);
    func_0x00011ce078a0(2,0,0,uVar12,0x30,0,param_3);
    uStack_60 = uStack_60 >> 4;
    uStack_5c = uStack_5c >> 4;
  }
  func_0x00011d3c1460(uStack_60 < 0x18001,uStack_60,xRam000000011ce230a8,0x1da);
code_r0x00011ce22b90:
  func_0x00011d5e6180(uVar12,0x18000);
  xVar7 = func_0x00011ca37a4c(5);
  cVar5 = func_0x00011d39b4f0();
  if (cVar5 != 'i') {
    func_0x00011d39b4f0();
  }
  func_0x00011ce46570();
  func_0x00011ce06040(0);
  func_0x00011ca36c9c(5,xVar7);
  func_0x00011ce1e110((int8)register0x00000008 + -0x2c);
  func_0x00011ce1d6e0(3,1);
  xVar7 = func_0x00011ca37a4c(5);
  uStack_40 = uStack_40 & 0xffffffffffffff00;
  xStack_38 = xRam000000011ce230c0;
  xStack_48 = CONCAT44(uStack_5c,uStack_60);
  xStack_50 = xVar9;
  func_0x00011ca36c9c(5,xVar7);
  func_0x00011ce1e310(&xStack_50);
  return;
}
