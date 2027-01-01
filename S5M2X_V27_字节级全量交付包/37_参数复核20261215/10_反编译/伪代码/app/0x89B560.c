
void F_89B560(int8 param_1,int4 *param_2,int4 *param_3,xunknown8 param_4,xunknown2 *param_5,xunknown1 param_6,
             int8 param_7)

{
  xunknown8 *pxVar1;
  uint4 uVar2;
  xunknown8 xVar3;
  bool bVar4;
  char cVar5;
  xunknown1 xVar6;
  xunknown1 xVar7;
  xunknown4 xVar8;
  xunknown4 xVar9;
  int8 iVar10;
  int8 iVar11;
  xunknown4 *pxVar12;
  xunknown8 xVar13;
  xunknown1 xStack_1d4;
  xunknown1 xStack_1d3;
  xunknown1 xStack_1d0;
  xunknown1 xStack_1cc;
  xunknown8 xStack_1c8;
  xunknown4 xStack_1c0;
  xunknown4 xStack_1bc;
  int4 iStack_1b8;
  int4 iStack_1b4;
  int4 iStack_1b0;
  int4 iStack_1ac;
  xunknown4 xStack_1a8;
  xunknown4 xStack_1a4;
  xunknown4 xStack_1a0;
  xunknown4 xStack_19c;
  xunknown1 axStack_198 [32];
  xunknown1 axStack_178 [36];
  xunknown1 axStack_154 [36];
  uint2 uStack_130;
  uint2 uStack_12e;
  uint2 uStack_12c;
  uint2 uStack_12a;
  uint2 uStack_126;
  uint2 uStack_124;
  xunknown1 xStack_dc;
  xunknown1 xStack_db;
  xunknown1 xStack_da;
  uint4 uStack_d8;
  uint4 uStack_d4;
  uint4 uStack_d0;
  uint4 uStack_cc;
  uint4 uStack_c8;
  uint4 uStack_c4;
  uint4 uStack_bc;
  uint4 uStack_b8;
  uint4 uStack_b4;
  uint4 uStack_b0;
  uint4 uStack_ac;
  uint4 uStack_a8;
  xunknown1 xStack_a0;
  xunknown4 xStack_9c;
  xunknown1 xStack_98;
  xunknown4 xStack_94;
  int4 iStack_90;
  int4 iStack_8c;
  int4 iStack_88;
  int4 iStack_84;
  xunknown8 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown8 xStack_60;
  xunknown8 xStack_58;
  xunknown8 xStack_50;
  xunknown8 xStack_48;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  int4 iStack_8;
  
  iVar10 = func_0x00011cf1cfd0();
  iVar11 = func_0x00011d2cccd0(*(xunknown4 *)(*(int8 *)(param_1 + 0x1620) + 0xc));
  xVar8 = func_0x00011d27ac00(*(xunknown8 *)(param_1 + 200));
  if (*(char *)(param_1 + 0x18) == '\0') {
    pxVar12 = *(xunknown4 **)(param_1 + 0x80);
  }
  else {
    pxVar1 = (xunknown8 *)(param_1 + 0x90);
    if (*(char *)(param_1 + 0x19) != '\0') {
      pxVar1 = (xunknown8 *)(param_1 + 0xa0);
    }
    pxVar12 = (xunknown4 *)*pxVar1;
  }
  xStack_1c0 = *(xunknown4 *)(iVar11 + 0x6f0);
  xStack_1c8 = 0;
  xStack_1bc = *(xunknown4 *)(iVar11 + 0x6f4);
  iStack_1b8 = *param_3;
  iStack_1b4 = param_3[1];
  iStack_1b0 = param_3[2];
  iStack_1ac = param_3[3];
  func_0x00011d2e4390(&iStack_1b8);
  func_0x00011d2e4410(1,xVar8,*(xunknown4 *)(param_1 + 0xd0),*(xunknown8 *)(param_1 + 200),&iStack_1b8,axStack_198);
  func_0x00011d2e4420(axStack_198,axStack_154);
  xVar9 = func_0x00011d2e42e0();
  func_0x00011d2e4690(1,xVar9,xVar8,*(xunknown8 *)(param_1 + 200),&iStack_1b8,axStack_154,axStack_178);
  xVar6 = *(xunknown1 *)(param_1 + 0x18);
  cVar5 = func_0x00011cf32ac0();
  if (cVar5 == '\0') {
    cVar5 = func_0x00011d2ded20(axStack_178,xVar6,param_7 + 0x248);
    if (cVar5 == '\0') {
      func_0x00011d2e48b0(axStack_178,*(xunknown8 *)(param_7 + 0x248));
      func_0x00011d2de950(axStack_178,*(xunknown8 *)(param_7 + 0x248));
    }
  }
  else {
    xVar13 = func_0x00011d2dec00();
    *(xunknown8 *)(param_7 + 0x248) = xVar13;
    func_0x00011d2e48b0(axStack_178,xVar13);
  }
  xStack_1a8 = *pxVar12;
  xStack_1a4 = pxVar12[1];
  xStack_1a0 = pxVar12[2];
  xStack_19c = pxVar12[3];
  func_0x00011d2e4330(&xStack_1a0);
  func_0x00011d2e46b0(&xStack_1a8,&xStack_1c8,axStack_154);
  func_0x00011d2e4300(param_7 + 0x250);
  func_0x00011d2e4310(param_7 + 0x29c);
  cVar5 = func_0x00011cf32ae0();
  if (cVar5 == '\0') {
    cVar5 = func_0x00011d2df2e0(param_2,param_7 + 0x2d0);
    if (cVar5 == '\0') {
      func_0x00011d2e4320(param_2,*(xunknown8 *)(param_7 + 0x2d0));
      func_0x00011d2dea30(param_2,*(xunknown8 *)(param_7 + 0x2d0));
    }
  }
  else {
    xVar13 = func_0x00011d2dec20();
    *(xunknown8 *)(param_7 + 0x2d0) = xVar13;
    func_0x00011d2e4320(param_2,xVar13);
  }
  func_0x00011d2e5280(param_7 + 0x120,param_5,0,param_6);
  func_0x00011d2dc290(param_7 + 0x1f8);
  func_0x00011d2e2250(param_4,param_7 + 0x238);
  func_0x00011ca3625c(&xStack_dc,0,0x5c);
  bVar4 = true;
  xVar13 = *(xunknown8 *)(param_1 + 0x1b0);
  func_0x00011d3ae2c0(xVar13,&xStack_1d4);
  xStack_dc = xStack_1d0;
  xStack_db = xStack_1d4;
  xStack_da = xStack_1d3;
  func_0x00011d3ae300(xVar13,&uStack_130,&xStack_80);
  uStack_d8 = (uint4)uStack_130;
  uStack_d4 = (uint4)uStack_12e;
  uStack_d0 = (uint4)uStack_12c;
  uStack_cc = (uint4)uStack_12a;
  uStack_c8 = (uint4)uStack_126;
  uStack_c4 = (uint4)uStack_124;
  uStack_bc = (uint4)(uint2)xStack_80;
  uStack_b8 = (uint4)xStack_80._2_2_;
  uStack_b4 = (uint4)xStack_80._4_2_;
  uStack_b0 = (uint4)xStack_80._6_2_;
  uStack_ac = xStack_78._2_4_ & 0xffff;
  uStack_a8 = xStack_78._2_4_ >> 0x10;
  xStack_a0 = func_0x00011cdb1d20();
  xStack_9c = func_0x00011cdb1d40();
  xStack_98 = func_0x00011cdb1d30();
  xStack_94 = func_0x00011cdb1d70();
  iStack_90 = *param_2;
  iStack_8c = param_2[1];
  iStack_88 = param_2[2];
  iStack_84 = param_2[3];
  func_0x00011d2286f0(&xStack_dc,param_7);
  iVar11 = *(int8 *)(param_1 + 0x1b0);
  if (*(int4 *)(*(int8 *)(param_1 + 0x80) + 8) == *(int4 *)(*(int8 *)(param_1 + 0x90) + 8)) {
    bVar4 = *(int4 *)(*(int8 *)(param_1 + 0x80) + 0xc) != *(int4 *)(*(int8 *)(param_1 + 0x90) + 0xc);
  }
  xVar6 = func_0x00011d271e50(*(xunknown8 *)(param_1 + 200));
  xVar7 = func_0x00011d271e70(*(xunknown8 *)(param_1 + 200));
  xVar8 = func_0x00011d272ca0(*(xunknown8 *)(param_1 + 200));
  xVar13 = func_0x00011d272180(*(xunknown8 *)(param_1 + 200));
  cVar5 = func_0x00011d2d1470(xVar13,*(xunknown4 *)(*(int8 *)(param_1 + 0x80) + 8),param_5,iVar11,
                              *(xunknown8 *)(param_1 + 200));
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_70 = 0;
  xStack_68 = 0;
  xStack_60 = 0;
  xStack_58 = 0;
  xStack_50 = 0;
  xStack_48 = 0;
  xStack_40 = 0;
  xStack_38 = 0;
  xStack_30 = 0;
  xStack_28 = 0;
  xStack_20 = 0;
  xStack_18 = 0;
  xStack_10 = 0;
  iStack_8 = 0;
  func_0x00011d36fa10(*(xunknown8 *)(param_1 + 200),param_1 + 0xe0,*(xunknown8 *)(param_1 + 0x1b0),&uStack_130);
  func_0x00011cd7bc10(&uStack_130,&xStack_1d4);
  xVar3 = xStack_10;
  xVar13 = xStack_78;
  uVar2 = *(uint4 *)(param_1 + 0x162c);
  xStack_80 = *(xunknown8 *)(iVar11 + 0x24);
  xStack_78._3_5_ = SUB85(xVar13,3);
  xStack_78._0_3_ = CONCAT12(xVar7,CONCAT11(xVar6,bVar4));
  xStack_70._0_2_ = CONCAT11((char)(uVar2 >> 0xf),(uVar2 & 0xf00) == 0x300) & 0x1ff;
  uVar2 = uVar2 & 0xffff3fff;
  xStack_78 = CONCAT44(xVar8,(xunknown4)xStack_78);
  if (uVar2 == 0x234) {
code_r0x00011d2d1ad4:
    xStack_70._0_3_ = CONCAT12(1,(uint2)xStack_70);
  }
  else {
    if (uVar2 < 0x235) {
      if (uVar2 == 0x122) goto code_r0x00011d2d1ad4;
    }
    else if ((uVar2 == 0x312) || (uVar2 == 0x41a)) goto code_r0x00011d2d1ad4;
    xStack_70._0_3_ = (unkuint3)(uint2)xStack_70;
  }
  xStack_70 = CONCAT26(*(xunknown2 *)(iVar10 + 0x4a),
                       CONCAT24(*(xunknown2 *)(iVar10 + 0x18),
                                CONCAT13(*(char *)(param_1 + 0x1630) == '\x01',(unkuint3)xStack_70)));
  xStack_68 = CONCAT44(param_2[2],CONCAT22(0x100,*(xunknown2 *)(iVar10 + 0x58)));
  xStack_40 = CONCAT26(param_5[1],CONCAT24(*param_5,param_2[3]));
  xStack_60 = CONCAT44(xStack_40._4_4_,param_2[3]);
  xStack_58 = CONCAT44(*param_3 - *param_2,*(xunknown4 *)(param_5 + 2));
  xStack_38 = CONCAT44(*param_3 - *param_2,*(xunknown4 *)(param_5 + 2));
  xVar6 = *(xunknown1 *)(param_1 + 0x18);
  xStack_50 = CONCAT44(param_3[2],param_3[1] - param_2[1]);
  xStack_30 = CONCAT44(param_3[2],param_3[1] - param_2[1]);
  xStack_48 = CONCAT44(param_2[2],param_3[3]);
  xStack_28 = CONCAT44(xStack_28._4_4_,param_3[3]);
  xStack_18 = CONCAT71(xStack_18._1_7_,xStack_1cc);
  xStack_18 = CONCAT26(*(xunknown2 *)(iVar10 + 0x4e),CONCAT24(*(xunknown2 *)(iVar10 + 0x4c),(xunknown4)xStack_18));
  xStack_10._6_2_ = SUB82(xVar3,6);
  xStack_10._0_6_ = CONCAT24(0x800,CONCAT22(0x400,*(xunknown2 *)(iVar10 + 0x50)));
  iStack_8 = (cVar5 != '\0') + 3;
  cVar5 = func_0x00011cf32b00();
  if (cVar5 == '\0') {
    cVar5 = func_0x00011d2df430(&xStack_80,xVar6,param_7 + 0x110);
    if (cVar5 == '\0') {
      func_0x00011d14c1a0(&xStack_80,*(xunknown8 *)(param_7 + 0x110),0);
      func_0x00011d2deaa0(&xStack_80,*(xunknown8 *)(param_7 + 0x110));
    }
  }
  else {
    xVar13 = func_0x00011d2dec40();
    *(xunknown8 *)(param_7 + 0x110) = xVar13;
    func_0x00011d14c1a0(&xStack_80,xVar13,0);
  }
  xVar13 = func_0x00011d2dec90();
  *(xunknown8 *)(param_7 + 0x118) = xVar13;
  func_0x00011d14c1a0(&xStack_80,xVar13,1);
  return;
}
