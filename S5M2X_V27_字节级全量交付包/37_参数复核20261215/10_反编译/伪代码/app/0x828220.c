
void F_828220(void)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  int8 unaff_x19;
  int8 unaff_x20;
  xunknown4 unaff_w21;
  int4 unaff_w23;
  int8 unaff_x24;
  int8 unaff_x26;
  xunknown4 xStack0000000000000068;
  xunknown4 xStack000000000000006c;
  
  func_0x00011d252cc0(unaff_w21);
  func_0x00011d252490(unaff_w21,*(xunknown2 *)(unaff_x19 + 4),unaff_x26 + 0xe0);
  if (unaff_w23 == 0) goto code_r0x00011d239210;
  uVar1 = func_0x00011d253320(unaff_w21,unaff_x26 + 0xe0);
  uVar2 = func_0x00011dad6590(unaff_w21,unaff_x26 + 0x104);
  if (uVar2 != 0) {
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x17a);
  }
  uVar3 = func_0x00011dad6680(unaff_w21,unaff_x26 + 0x108);
  if (uVar3 != 0) {
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x20b);
  }
  uVar4 = func_0x00011d252e10(unaff_w21,unaff_x26 + 0x120);
  uVar5 = func_0x00011d2526b0(unaff_w21,unaff_x26 + 0x125c);
  uVar6 = func_0x00011dade440(unaff_w21,unaff_x26 + 0x1670);
  if (uVar6 != 0) {
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x33f);
  }
  uVar7 = func_0x00011d252e90(unaff_w21,unaff_x26 + 0x14c0);
  uVar8 = func_0x00011dade620(unaff_w21,unaff_x26 + 0x1690);
  if (uVar8 != 0) {
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x365);
  }
  uVar9 = func_0x00011daddfd0(unaff_w21,unaff_x26 + 0x16a4);
  if (uVar9 != 0) {
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x374);
  }
  if (*(char *)(unaff_x26 + 0x14) == '\0') {
    uVar10 = func_0x00011d252f10(unaff_w21,unaff_x26 + 0x16b0);
    uVar9 = uVar9 | uVar10;
  }
  uVar9 = uVar9 | uVar7 | uVar8 | uVar3 | uVar6 | uVar4 | uVar5 | uVar1 | uVar2;
  uVar1 = func_0x00011dae2060(unaff_w21,unaff_x26 + 0x25f8);
  if (uVar1 == 0) {
    uVar1 = func_0x00011dad3dd0(unaff_w21,unaff_x26 + 0x261c);
    uVar9 = uVar9 | uVar1;
    if (uVar1 != 0) goto code_r0x00011d25e478;
  }
  else {
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x4f6);
    uVar2 = func_0x00011dad3dd0(unaff_w21,unaff_x26 + 0x261c);
    uVar9 = uVar9 | uVar1 | uVar2;
    if (uVar2 == 0) {
      return;
    }
code_r0x00011d25e478:
    func_0x00011d3c1440(0,*(xunknown8 *)(unaff_x24 + 0x6b0),0x522);
  }
  if (uVar9 != 0) {
    return;
  }
code_r0x00011d239210:
  *(xunknown4 *)(unaff_x20 + (uint8)*(uint4 *)(unaff_x19 + 8) * 8) = xStack0000000000000068;
  *(xunknown4 *)(unaff_x20 + (uint8)*(uint4 *)(unaff_x19 + 8) * 8 + 4) = xStack000000000000006c;
  return;
}
