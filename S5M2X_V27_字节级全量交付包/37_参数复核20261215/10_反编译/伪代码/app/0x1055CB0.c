
xunknown8 F_1055CB0(char param_1,uint2 *param_2)

{
  uint2 uVar1;
  unkbyte6 Var2;
  int8 iVar3;
  code *pcVar4;
  xunknown4 xStack_24;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  iVar3 = iRam000000011da8c138;
  if (param_1 == '\0') {
    if (param_2 != (uint2 *)0x0) {
      *(uint4 *)(iRam000000011da8c138 + 0x5400) = *param_2 & 3;
      *(uint4 *)(iVar3 + 0x5404) = param_2[1] & 0x3ff | (param_2[2] & 0xff) << 0x10;
      uVar1 = param_2[5];
      *(uint4 *)(iVar3 + 0x5408) = param_2[3] & 0x1ff | (param_2[4] & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x540c) = uVar1 & 0x1ff;
      *(uint4 *)(iVar3 + 0x5410) = param_2[6] & 0x1ff | (param_2[7] & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5414) = (uint4)param_2[8];
      Var2 = *(unkbyte6 *)(param_2 + 9);
      *(int4 *)(iVar3 + 0x5420) = (int4)Var2;
      *(uint4 *)(iVar3 + 0x5424) = *(uint4 *)(iVar3 + 0x5424) & 0xffff0000 | (uint4)(uint2)((unkuint6)Var2 >> 0x20);
      Var2 = *(unkbyte6 *)(param_2 + 0xc);
      *(int4 *)(iVar3 + 0x5428) = (int4)Var2;
      *(uint4 *)(iVar3 + 0x542c) = *(uint4 *)(iVar3 + 0x542c) & 0xffff0000 | (uint4)(uint2)((unkuint6)Var2 >> 0x20);
      xStack_24._0_2_ = (uint2)*(xunknown4 *)(iVar3 + 0x5430);
      xStack_24._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x5430) >> 0x10);
      xStack_24 = CONCAT22(xStack_24._2_2_ & 0xfc00 | param_2[0x10] & 0x3ff,
                           (uint2)xStack_24 & 0xfc00 | param_2[0xf] & 0x3ff);
      xStack_20._0_2_ = (uint2)*(xunknown4 *)(iVar3 + 0x5434);
      xStack_20._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x5434) >> 0x10);
      xStack_20 = CONCAT22(xStack_20._2_2_ & 0xfc00 | param_2[0x12] & 0x3ff,
                           (uint2)xStack_20 & 0xfc00 | param_2[0x11] & 0x3ff);
      xStack_1c = CONCAT22((int2)((uint4)*(xunknown4 *)(iVar3 + 0x5438) >> 0x10),
                           (uint2)*(xunknown4 *)(iVar3 + 0x5438) & 0xfc00 | param_2[0x13] & 0x3ff);
      *(xunknown4 *)(iVar3 + 0x5430) = xStack_24;
      *(xunknown4 *)(iVar3 + 0x5434) = xStack_20;
      *(xunknown4 *)(iVar3 + 0x5438) = xStack_1c;
      uVar1 = param_2[0x16];
      *(uint4 *)(iVar3 + 0x5440) =
           *(uint4 *)(iVar3 + 0x5440) & 0xfe000000 |
           *(uint4 *)(iVar3 + 0x5440) & 0xfe00 | param_2[0x14] & 0x1ff | (param_2[0x15] & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x5444) = *(uint4 *)(iVar3 + 0x5444) & 0xfffffe00 | uVar1 & 0x1ff;
      *(uint4 *)(iVar3 + 0x5448) =
           *(uint4 *)(iVar3 + 0x5448) & 0xfe000000 |
           *(uint4 *)(iVar3 + 0x5448) & 0xfe00 | param_2[0x17] & 0x1ff | (param_2[0x18] & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x544c) = *(uint4 *)(iVar3 + 0x544c) & 0xffff0000 | (uint4)param_2[0x19];
      *(uint4 *)(iVar3 + 0x5450) = *(uint4 *)(iVar3 + 0x5450) & 0xffff0000 | (uint4)param_2[0x1a];
      *(uint4 *)(iVar3 + 0x5454) = *(uint4 *)(iVar3 + 0x5454) & 0xffff0000 | (uint4)param_2[0x1b];
      xStack_18._0_2_ = (uint2)*(xunknown4 *)(iVar3 + 0x5480);
      xStack_18._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x5480) >> 0x10);
      xStack_18 = CONCAT22(xStack_18._2_2_ & 0xfe00 | param_2[0x1d] & 0x1ff,
                           (uint2)xStack_18 & 0xfe00 | param_2[0x1c] & 0x1ff);
      xStack_14._0_2_ = (uint2)*(xunknown4 *)(iVar3 + 0x5484);
      xStack_14._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x5484) >> 0x10);
      xStack_14 = CONCAT22(xStack_14._2_2_ & 0xfe00 | param_2[0x1f] & 0x1ff,
                           (uint2)xStack_14 & 0xfe00 | param_2[0x1e] & 0x1ff);
      xStack_10._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x5488) >> 0x10);
      xStack_10 = CONCAT22(xStack_10._2_2_ & 0xfe00 | param_2[0x21] & 0x1ff,
                           (uint2)*(xunknown4 *)(iVar3 + 0x5488) & 0xfe00 | param_2[0x20] & 0x1ff);
      *(xunknown4 *)(iVar3 + 0x5480) = xStack_18;
      *(xunknown4 *)(iVar3 + 0x5484) = xStack_14;
      *(xunknown4 *)(iVar3 + 0x5488) = xStack_10;
      Var2 = *(unkbyte6 *)(param_2 + 0x22);
      *(int4 *)(iVar3 + 0x5490) = (int4)Var2;
      *(uint4 *)(iVar3 + 0x5494) = *(uint4 *)(iVar3 + 0x5494) & 0xffff0000 | (uint4)(uint2)((unkuint6)Var2 >> 0x20);
      xStack_c._0_2_ = (uint2)*(xunknown4 *)(iVar3 + 0x54a0);
      xStack_c._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x54a0) >> 0x10);
      xStack_c = CONCAT22(xStack_c._2_2_ & 0x8000 | param_2[0x26] & 0x7fff,
                          (uint2)xStack_c & 0x8000 | param_2[0x25] & 0x7fff);
      xStack_8._0_2_ = (uint2)*(xunknown4 *)(iVar3 + 0x54a4);
      xStack_8._2_2_ = (uint2)((uint4)*(xunknown4 *)(iVar3 + 0x54a4) >> 0x10);
      xStack_8 = CONCAT22(xStack_8._2_2_ & 0x8000 | param_2[0x28] & 0x7fff,
                          (uint2)xStack_8 & 0x8000 | param_2[0x27] & 0x7fff);
      xStack_4 = CONCAT22((int2)((uint4)*(xunknown4 *)(iVar3 + 0x54a8) >> 0x10),
                          (uint2)*(xunknown4 *)(iVar3 + 0x54a8) & 0x8000 | param_2[0x29] & 0x7fff);
      *(xunknown4 *)(iVar3 + 0x54a0) = xStack_c;
      *(xunknown4 *)(iVar3 + 0x54a4) = xStack_8;
      *(xunknown4 *)(iVar3 + 0x54a8) = xStack_4;
      uVar1 = param_2[0x2c];
      *(uint4 *)(iVar3 + 0x54b0) =
           *(uint4 *)(iVar3 + 0x54b0) & 0xfe000000 |
           *(uint4 *)(iVar3 + 0x54b0) & 0xfe00 | param_2[0x2a] & 0x1ff | (param_2[0x2b] & 0x1ff) << 0x10;
      *(uint4 *)(iVar3 + 0x54b4) = *(uint4 *)(iVar3 + 0x54b4) & 0xfffffe00 | uVar1 & 0x1ff;
      *(uint4 *)(iVar3 + 0x54b8) =
           *(uint4 *)(iVar3 + 0x54b8) & 0xfe000000 |
           *(uint4 *)(iVar3 + 0x54b8) & 0xfe00 | param_2[0x2d] & 0x1ff | (param_2[0x2e] & 0x1ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da8c120 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da8c130);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da8c120 >> 3 & 1) != 0) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011da8c128,param_1);
  }
  return 0x4000001;
}
