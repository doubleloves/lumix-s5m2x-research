
xunknown8 F_10AA010(uint8 param_1,uint1 *param_2)

{
  uint1 uVar1;
  uint1 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  int8 iVar5;
  code *pcVar6;
  int8 iVar7;
  uint4 uStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  iVar5 = iRam000000011dae0350;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae0338 >> 3 & 1) != 0) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011dae0340);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 2) {
      iVar7 = param_1 * 4;
      uVar2 = *(uint1 *)(iRam000000011dae0350 + iVar7);
      uVar1 = *param_2;
      *(uint1 *)(iRam000000011dae0350 + iVar7) = uVar2 & 0xfe | uVar1 & 1;
      uVar1 = uVar1 & 1 | (param_2[1] & 1) << 1;
      *(uint1 *)(iVar5 + iVar7) = uVar2 & 0xfc | uVar1;
      *(uint1 *)(iVar5 + iVar7) = uVar2 & 0xf8 | uVar1 | (param_2[2] & 1) << 2;
      iVar7 = iRam000000011dae0358 + param_1 * 0x80000;
      *(xunknown4 *)(iVar7 + 0x3080) = *(xunknown4 *)(iVar5 + param_1 * 4);
      uStack_c = CONCAT13((char)*(xunknown2 *)(param_2 + 8),*(unkbyte3 *)(param_2 + 4)) & 0xffff03ff;
      xStack_8 = CONCAT13((char)*(xunknown2 *)(param_2 + 0x10),
                          CONCAT12((char)*(xunknown2 *)(param_2 + 0xe),
                                   CONCAT11((char)*(xunknown2 *)(param_2 + 0xc),(char)*(xunknown2 *)(param_2 + 10))));
      xStack_4._0_3_ =
           CONCAT12((char)*(xunknown2 *)(param_2 + 0x16),
                    CONCAT11((char)*(xunknown2 *)(param_2 + 0x14),(char)*(xunknown2 *)(param_2 + 0x12)));
      xStack_4 = (uint4)(unkuint3)xStack_4;
      *(uint4 *)(iVar7 + 0x3090) = uStack_c;
      *(xunknown4 *)(iVar7 + 0x3094) = xStack_8;
      *(uint4 *)(iVar7 + 0x3098) = xStack_4;
      uVar3 = *(uint2 *)(param_2 + 0x1c);
      uVar4 = *(uint2 *)(param_2 + 0x1e);
      *(uint4 *)(iVar7 + 0x30a0) = *(uint2 *)(param_2 + 0x18) & 0x3ff | (*(uint2 *)(param_2 + 0x1a) & 0x3ff) << 0x10;
      *(uint4 *)(iVar7 + 0x30a4) = uVar3 & 0x3ff | (uint4)((((uint8)uVar4 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar7 + 0x30a8) = *(xunknown4 *)(param_2 + 0x20);
      uVar3 = *(uint2 *)(param_2 + 0x28);
      *(uint4 *)(iVar7 + 0x30b0) = *(uint2 *)(param_2 + 0x24) & 0x3ff | (*(uint2 *)(param_2 + 0x26) & 0x3ff) << 0x10;
      *(uint4 *)(iVar7 + 0x30b4) = uVar3 & 0x3ff;
      uVar3 = *(uint2 *)(param_2 + 0x2e);
      uVar4 = *(uint2 *)(param_2 + 0x30);
      *(uint4 *)(iVar7 + 0x30b8) = *(uint2 *)(param_2 + 0x2a) & 0x3ff | (*(uint2 *)(param_2 + 0x2c) & 0x3ff) << 0x10;
      *(uint4 *)(iVar7 + 0x30bc) = uVar3 & 0x3ff | (uint4)((((uint8)uVar4 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar7 + 0x30c0) = *(xunknown4 *)(param_2 + 0x32);
      uVar3 = *(uint2 *)(param_2 + 0x3a);
      *(uint4 *)(iVar7 + 0x30c8) = *(uint2 *)(param_2 + 0x36) & 0x3ff | (*(uint2 *)(param_2 + 0x38) & 0x3ff) << 0x10;
      *(uint4 *)(iVar7 + 0x30cc) = uVar3 & 0x3ff;
      *(uint4 *)(iVar7 + 0x30d0) = param_2[0x3c] & 0x3f;
      uVar3 = *(uint2 *)(param_2 + 0x42);
      *(uint4 *)(iVar7 + 0x30d8) = *(uint2 *)(param_2 + 0x3e) & 0x1ff | (*(uint2 *)(param_2 + 0x40) & 0x1ff) << 0x10;
      *(uint4 *)(iVar7 + 0x30dc) = uVar3 & 0x1ff;
      *(uint4 *)(iVar7 + 0x30e0) = (uint4)*(unkuint3 *)(param_2 + 0x44);
      *(uint4 *)(iVar7 + 0x30e4) = *(uint2 *)(param_2 + 0x48) & 0x3ff | (*(uint2 *)(param_2 + 0x4a) & 0x3ff) << 0x10;
      uVar3 = *(uint2 *)(param_2 + 0x50);
      *(uint4 *)(iVar7 + 0x30e8) = *(uint2 *)(param_2 + 0x4c) & 0x1ff | (*(uint2 *)(param_2 + 0x4e) & 0x1ff) << 0x10;
      *(uint4 *)(iVar7 + 0x30ec) = uVar3 & 0x1ff;
      *(uint4 *)(iVar7 + 0x30f0) = (uint4)*(unkuint3 *)(param_2 + 0x52);
      *(uint4 *)(iVar7 + 0x30f4) = *(uint2 *)(param_2 + 0x56) & 0x3ff | (*(uint2 *)(param_2 + 0x58) & 0x3ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae0338 >> 3 & 1) != 0) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011dae0348);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
