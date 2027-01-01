
void F_43FE90(uint1 *param_1,int8 param_2,int8 param_3,int8 param_4,xunknown4 *param_5,int4 param_6,xunknown8 param_7,
             xunknown2 *param_8)

{
  int2 iVar1;
  uint1 uVar2;
  unkuint7 Var3;
  uint8 uVar4;
  xunknown2 xVar5;
  int4 iVar6;
  xunknown8 xVar7;
  xunknown1 xStack_a5;
  xunknown1 axStack_a4 [2];
  xunknown2 xStack_a2;
  xunknown4 xStack_a0;
  xunknown4 xStack_9c;
  xunknown8 xStack_98;
  int2 iStack_90;
  xunknown2 xStack_8e;
  uint4 uStack_8c;
  xunknown4 xStack_88;
  xunknown4 xStack_84;
  xunknown4 xStack_80;
  int2 aiStack_7c [2];
  uint4 uStack_78;
  xunknown4 xStack_74;
  xunknown4 xStack_70;
  xunknown4 xStack_6c;
  int4 iStack_68;
  xunknown4 xStack_64;
  xunknown4 xStack_60;
  int4 iStack_5c;
  xunknown4 xStack_58;
  xunknown4 xStack_54;
  xunknown4 xStack_50;
  xunknown4 xStack_4c;
  xunknown2 xStack_48;
  xunknown2 xStack_46;
  xunknown2 xStack_44;
  uint4 uStack_40;
  xunknown4 xStack_3c;
  xunknown4 xStack_38;
  int2 iStack_34;
  xunknown2 xStack_32;
  xunknown1 xStack_30;
  xunknown1 xStack_2f;
  xunknown1 xStack_2e;
  xunknown1 xStack_2d;
  uint4 uStack_2c;
  xunknown4 xStack_28;
  uint4 uStack_24;
  uint4 uStack_20;
  uint4 uStack_1c;
  xunknown1 xStack_18;
  xunknown1 xStack_17;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  int4 iStack_4;
  
  if (param_6 == 0) {
    *pcRam000000011ce76220 = '\0';
  }
  iVar1 = *(int2 *)(param_3 + 0x24) + 0x300;
  if (*(char *)(param_2 + 0x13) != '\0') {
    iVar1 = *(int2 *)(param_3 + 0x24);
  }
  iStack_90 = 0;
  xStack_8e = 0;
  xStack_98 = (uint8)*(uint1 *)(param_2 + 0x22) << 0x28;
  if (*(uint1 *)(param_2 + 0x22) != 0) {
    xStack_98._0_7_ = CONCAT16(*(xunknown1 *)(param_3 + 0x4b),(unkbyte6)xStack_98);
    Var3 = (unkuint7)xStack_98;
    xStack_98 = (uint8)(unkuint7)xStack_98;
    if ((*(uint1 *)(param_3 + 0x4a) < 0xf) && ((1L << ((uint8)*(uint1 *)(param_3 + 0x4a) & 0x3f) & 0x4508U) != 0)) {
      xStack_98 = CONCAT17(1,Var3);
    }
    xStack_8e = *(xunknown2 *)(param_3 + 0x4c);
    iStack_90 = *(int2 *)(param_3 + 0x4e);
  }
  uVar4 = xStack_98;
  xStack_98._5_3_ = SUB83(uVar4,5);
  xStack_98._0_5_ =
       CONCAT14(*(xunknown1 *)(param_3 + 0x51),
                CONCAT13(*(uint1 *)(iRam000000011ce76228 + 0x10) >> 1,
                         CONCAT12(*(xunknown1 *)(param_3 + 0x50),
                                  CONCAT11(*(xunknown1 *)(param_2 + 0x23),*(xunknown1 *)(param_4 + 0x143)))));
  func_0x00011ce6bc20(&xStack_a0);
  xVar7 = func_0x00011ce72750(param_4 + 9);
  uVar2 = *param_1;
  iVar6 = func_0x00011ce72550(xVar7,&xStack_98,uVar2,*(xunknown1 *)(param_3 + 0x48));
  if (*(char *)(param_4 + 0x2d5) == '\x01') {
    func_0x00011ce72300(axStack_a4);
    goto code_r0x00011ce75fc0;
  }
  if (param_6 == 0 || *(char *)(param_4 + 0x2d5) != '\x02') {
    if (iVar6 - 9U < 0x11) {
      xStack_3c = 0;
      xStack_38 = 0;
      uStack_40 = (uint4)xStack_98._7_1_;
      iStack_34 = iStack_90;
      xStack_32 = xStack_8e;
      func_0x00011ce72340(&xStack_98,&xStack_3c,&xStack_38);
      xStack_58 = *param_5;
      xStack_54 = param_5[1];
      xStack_50 = param_5[2];
      xStack_4c = param_5[3];
      xStack_48 = *(xunknown2 *)(param_4 + 0xe);
      xStack_46 = *(xunknown2 *)(param_4 + 0x28e);
      xStack_44 = *(xunknown2 *)(param_4 + 0x290);
      iStack_5c = iVar6;
      func_0x00011ce7b010(&iStack_5c,axStack_a4);
      goto code_r0x00011ce75fc0;
    }
    if (xStack_98._5_1_ != '\0') {
      xStack_88 = 0;
      xStack_84 = 0;
      uStack_8c = (uint4)xStack_98._7_1_;
      xStack_80 = CONCAT22(xStack_8e,iStack_90);
      func_0x00011ce72340(&xStack_98,&xStack_88,&xStack_84);
      if ((xStack_98._5_1_ != '\0') && (iStack_90 == -1)) {
        xStack_80 = CONCAT22(0x32,(xunknown2)xStack_80);
      }
      uStack_78 = uStack_8c;
      xStack_74 = xStack_88;
      xStack_70 = xStack_84;
      xStack_6c = xStack_80;
      xStack_64 = xStack_a0;
      xStack_60 = xStack_9c;
      aiStack_7c[0] = iVar1;
      iStack_68 = iVar6;
      if (*pcRam000000011ce76220 == '\0') {
        func_0x00011ce72290(axStack_a4);
        func_0x00011ce70fc0(aiStack_7c,axStack_a4,axStack_a4);
        *pcRam000000011ce76220 = '\x01';
      }
      else {
        func_0x00011ce722d0(axStack_a4);
      }
      goto code_r0x00011ce75fc0;
    }
  }
  func_0x00011ce72290(axStack_a4);
code_r0x00011ce75fc0:
  func_0x00011ce76ee0(*(xunknown1 *)(iRam000000011ce76230 + 0x2f47),*(xunknown1 *)(iRam000000011ce76230 + 0x2f39),
                      *(xunknown2 *)(param_3 + 6),0,&xStack_a5);
  xStack_30 = (xunknown1)*(xunknown2 *)(param_4 + 10);
  xStack_2f = (xunknown1)*(xunknown2 *)(param_4 + 0xc);
  xStack_2e = (xunknown1)*(xunknown2 *)(param_4 + 0x134);
  xStack_2d = *(xunknown1 *)(param_4 + 0x137);
  xStack_18 = 0;
  uStack_2c = (uint4)*(uint1 *)(param_4 + 0x10);
  uStack_24 = (uint4)uVar2;
  uStack_20 = (uint4)*(uint1 *)(param_4 + 0xbf);
  uStack_1c = (uint4)param_1[0xaec];
  xStack_17 = xStack_a5;
  xStack_14 = *param_5;
  xStack_10 = param_5[1];
  xStack_c = param_5[2];
  xStack_8 = param_5[3];
  xStack_28 = (int4)xVar7;
  iStack_4 = iVar6;
  func_0x00011ce766a0(&xStack_30,axStack_a4,param_7,0,0,0);
  xVar5 = func_0x00011ce795c0(xStack_a2);
  *param_8 = xVar5;
  return;
}
