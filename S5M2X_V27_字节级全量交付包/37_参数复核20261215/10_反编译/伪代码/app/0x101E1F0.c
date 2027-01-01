
void F_101E1F0(xunknown4 param_1,int4 *param_2,int8 param_3,char param_4)

{
  bool bVar1;
  int8 iVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint8 uVar5;
  uint1 uVar6;
  uint1 uVar7;
  int4 iVar8;
  uint8 uVar9;
  int8 iVar10;
  uint1 uVar11;
  xunknown4 xStack_28;
  uint4 uStack_24;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  if (param_2 == (int4 *)0x0) {
    return;
  }
  uVar9 = func_0x00011da4e760();
  uVar9 = uVar9 & 0xffffffff;
  iVar10 = func_0x00011da53650(param_1);
  xStack_28 = 0;
  uStack_24 = 0;
  xStack_20 = 0;
  xStack_18 = 0;
  if (param_4 == '\0') {
    F_101D5E0(param_2,&xStack_28,&uStack_24);
code_r0x00011da5424c:
    xStack_20._0_2_ =
         CONCAT11(xStack_20._1_1_ & 0xc0 | xStack_20._1_1_ & 0xf | (uint1)((uStack_24 & 3) << 4),
                  (uint1)xStack_20 & 0xe0 | (uint1)xStack_28 & 0x1f);
    if (param_2[2] != 0) goto code_r0x00011da54424;
code_r0x00011da5426c:
    uVar7 = 1;
    if (*(int4 *)(iVar10 + 4) != 1) {
      uVar7 = (*(int4 *)(iVar10 + 4) == 2) << 1;
    }
    xStack_20._0_2_ = CONCAT11(xStack_20._1_1_ & 0xfc | uVar7,(uint1)xStack_20);
  }
  else {
    if (*param_2 - 1U < 2) {
      xStack_28 = 2;
      uStack_24 = 2;
      goto code_r0x00011da5424c;
    }
    xStack_28 = 1;
    xStack_20 = 1;
    if (param_2[2] == 0) goto code_r0x00011da5426c;
code_r0x00011da54424:
    uVar7 = 1;
    if (*(int4 *)(iVar10 + 8) != 1) {
      uVar7 = (*(int4 *)(iVar10 + 8) == 2) << 1;
    }
    xStack_20._0_2_ = CONCAT11(xStack_20._1_1_ & 0xfc | uVar7,(uint1)xStack_20);
    if (uVar7 == 2) {
      xStack_10 = 0;
      xStack_8 = 0;
      iVar8 = func_0x00011ca376fc(*(xunknown1 *)(iRam000000011da54628 + uVar9 * 2),&xStack_10);
      bVar1 = false;
      if (iVar8 == 0) {
        bVar1 = (int4)xStack_10 - 5U < 4;
      }
      xStack_10 = 0;
      xStack_8 = 0;
      iVar8 = func_0x00011ca376fc(*(xunknown1 *)(iRam000000011da54628 + uVar9 * 2 + 6),&xStack_10);
      if (((iVar8 != 0) || (3 < (int4)xStack_10 - 5U)) || (!bVar1)) {
        xStack_20 = xStack_20 & 0xfffffffffffffcff | 0x100;
      }
    }
  }
  uVar5 = xStack_20;
  xStack_20._5_1_ = SUB81(uVar5,5);
  iVar2 = iRam000000011da54630 + uVar9 * 5;
  uVar7 = xStack_20._5_1_ & 8;
  xStack_20 = CONCAT26(CONCAT11(xStack_20._7_1_,xStack_20._6_1_ & 0xf0 | *(uint1 *)(iVar10 + 0xc) & 0xf),
                       CONCAT15(uVar7 | *(uint1 *)(iVar10 + 0xe) & 7 |
                                (*(uint1 *)(iVar2 + (uint8)*(uint4 *)(iVar10 + 0x10)) & 3) << 4 |
                                *(char *)(iVar2 + (uint8)*(uint4 *)(iVar10 + 0x14)) << 6,
                                CONCAT14(*(char *)(iVar10 + 0xd) << 4,(xunknown4)xStack_20)));
  if (param_3 == 0) {
    if (param_4 == '\0') {
      F_101D5E0(param_2,&xStack_28,&uStack_24);
    }
    else if (*param_2 - 1U < 2) {
      xStack_28 = 2;
      uStack_24 = 2;
    }
    else {
      xStack_28 = 1;
      uStack_24 = 0;
    }
    xStack_18._0_2_ =
         CONCAT11(xStack_18._1_1_ & 0xc0 | xStack_18._1_1_ & 0xf | (uint1)((uStack_24 & 3) << 4),
                  (uint1)xStack_18 & 0xe0 | (uint1)xStack_28 & 0x1f);
  }
  else {
    F_101D5E0(param_3,&xStack_28,&uStack_24);
    uVar7 = (uint1)xStack_18 & 0xe0 | (uint1)xStack_28 & 0x1f;
    uVar6 = xStack_18._1_1_;
    uVar3 = xStack_18._1_1_ & 0xc0;
    uVar4 = (uint1)((uStack_24 & 3) << 4);
    xStack_18._0_2_ = CONCAT11(uVar3 | xStack_18._1_1_ & 0xf | uVar4,uVar7);
    if (*(int4 *)(param_3 + 8) != 0) {
      uVar11 = 1;
      if (*(int4 *)(iVar10 + 0x1c) != 1) {
        uVar11 = (*(int4 *)(iVar10 + 0x1c) == 2) << 1;
      }
      xStack_18._0_2_ = CONCAT11(uVar3 | uVar6 & 0xc | uVar4 | uVar11,uVar7);
      if (uVar11 == 2) {
        xStack_10 = 0;
        xStack_8 = 0;
        iVar8 = func_0x00011ca376fc(*(xunknown1 *)(iRam000000011da54628 + uVar9 * 2 + 1),&xStack_10);
        bVar1 = false;
        if (iVar8 == 0) {
          bVar1 = (int4)xStack_10 - 5U < 4;
        }
        xStack_10 = 0;
        xStack_8 = 0;
        iVar8 = func_0x00011ca376fc(*(xunknown1 *)(iRam000000011da54628 + uVar9 * 2 + 7),&xStack_10);
        if (((iVar8 != 0) || (3 < (int4)xStack_10 - 5U)) || (!bVar1)) {
          xStack_18 = xStack_18 & 0xfffffffffffffcff | 0x100;
        }
      }
      goto code_r0x00011da54358;
    }
  }
  uVar7 = 1;
  if (*(int4 *)(iVar10 + 0x18) != 1) {
    uVar7 = (*(int4 *)(iVar10 + 0x18) == 2) << 1;
  }
  xStack_18._0_2_ = CONCAT11(xStack_18._1_1_ & 0xfc | uVar7,(uint1)xStack_18);
code_r0x00011da54358:
  uVar5 = xStack_18;
  xStack_18._5_1_ = SUB81(uVar5,5);
  iVar2 = iRam000000011da54630 + uVar9 * 5;
  uVar7 = xStack_18._5_1_ & 8;
  xStack_18 = CONCAT26(CONCAT11(xStack_18._7_1_,xStack_18._6_1_ & 0xf0 | *(uint1 *)(iVar10 + 0x20) & 0xf),
                       CONCAT15(uVar7 | *(uint1 *)(iVar10 + 0x22) & 7 |
                                (*(uint1 *)(iVar2 + (uint8)*(uint4 *)(iVar10 + 0x24) + 0xf) & 3) << 4 |
                                *(char *)(iVar2 + (uint8)*(uint4 *)(iVar10 + 0x28) + 0xf) << 6,
                                CONCAT14(*(char *)(iVar10 + 0x21) << 4,(xunknown4)xStack_18)));
  func_0x00011da9d410(uVar9,&xStack_18);
  func_0x00011da92b00(uVar9,&xStack_20);
  return;
}
