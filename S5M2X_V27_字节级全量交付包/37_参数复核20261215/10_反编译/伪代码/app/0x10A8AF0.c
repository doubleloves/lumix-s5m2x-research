
xunknown8 F_10A8AF0(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint1 uVar3;
  uint1 uVar4;
  code *pcVar5;
  uint1 *puVar6;
  int8 iVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 uStack_40;
  uint4 uStack_38;
  uint4 uStack_34;
  uint4 uStack_30;
  xunknown4 xStack_2c;
  uint4 uStack_28;
  xunknown4 xStack_20;
  uint4 uStack_1c;
  uint4 uStack_18;
  uint4 uStack_10;
  uint4 uStack_8;
  uint4 uStack_4;
  
  iVar2 = iRam000000011dadefb8;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadefa0 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dadefa8);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 2) {
      iVar1 = iRam000000011dadefb0 + param_1 * 0x80000;
      iVar7 = param_1 * 4;
      uVar14 = *(uint4 *)(iVar1 + 0x2f88);
      uVar13 = *(uint4 *)(iVar1 + 0x2f8c);
      uVar12 = *(uint4 *)(iVar1 + 0x2f90);
      uVar11 = *(uint4 *)(iVar1 + 0x2f94);
      xStack_20 = *(xunknown4 *)(iVar1 + 0x2f98);
      uStack_1c = *(uint4 *)(iVar1 + 0x2fa0);
      uStack_28 = *(uint4 *)(iVar1 + 0x2fa4);
      uStack_8 = *(uint4 *)(iVar1 + 0x2fa8);
      uStack_40 = *(uint4 *)(iVar1 + 0x2fac);
      xStack_2c = *(xunknown4 *)(iVar1 + 0x2fb0);
      uStack_4 = *(uint4 *)(iVar1 + 0x2fb8);
      uStack_18 = *(uint4 *)(iVar1 + 0x2fbc);
      uStack_30 = *(uint4 *)(iVar1 + 0x2fc0);
      uStack_38 = *(uint4 *)(iVar1 + 0x2fc8);
      uVar3 = *param_2;
      uStack_10 = *(uint4 *)(iVar1 + 0x2fcc);
      uStack_34 = *(uint4 *)(iVar1 + 0x2fd0);
      uVar15 = *(uint4 *)(iVar1 + 0x2fd4);
      uVar10 = *(uint4 *)(iVar1 + 0x2fd8);
      uVar16 = *(uint4 *)(iVar1 + 0x2fdc);
      uVar9 = *(uint4 *)(iVar1 + 0x2fe0);
      uVar8 = *(uint4 *)(iVar1 + 0x2fe4);
      iVar1 = iRam000000011dadefb8 + iVar7;
      uVar4 = *(uint1 *)(iVar1 + 2);
      *(uint1 *)(iVar1 + 2) = uVar4 & 0xfc | uVar3 & 3;
      uVar3 = uVar3 & 3 | (param_2[1] & 3) << 2;
      *(uint1 *)(iVar1 + 2) = uVar4 & 0xf0 | uVar3;
      uVar3 = uVar3 | (param_2[2] & 3) << 4;
      *(uint1 *)(iVar1 + 2) = uVar4 & 0xc0 | uVar3;
      *(uint1 *)(iVar1 + 2) = uVar3 | param_2[3] << 6;
      puVar6 = *(uint1 **)(param_2 + 8);
      if (puVar6 != (uint1 *)0x0) {
        uVar4 = *(uint1 *)(iVar2 + iVar7);
        uVar3 = *puVar6;
        *(uint1 *)(iVar2 + iVar7) = uVar4 & 0xfe | uVar3 & 1;
        uVar3 = uVar3 & 1 | (puVar6[1] & 1) << 1;
        *(uint1 *)(iVar2 + iVar7) = uVar4 & 0xfc | uVar3;
        *(uint1 *)(iVar2 + iVar7) = uVar4 & 0xf8 | uVar3 | (puVar6[2] & 1) << 2;
        *(uint1 *)(iVar1 + 3) = *(uint1 *)(iVar1 + 3) & 0xf0 | puVar6[3] & 0xf;
        uVar14 = uVar14 & 0xfc00 | *(uint2 *)(puVar6 + 4) & 0x3ff | (*(uint2 *)(puVar6 + 6) & 0xff) << 0x10 |
                 (uint4)*(uint2 *)(puVar6 + 8) << 0x18;
        uVar13 = uVar13 & 0xff000000 |
                 *(uint2 *)(puVar6 + 10) & 0xff | (uint4)((((uint8)*(uint2 *)(puVar6 + 0xc) & 0xff) << 0x28) >> 0x20)
                 | (uint4)((((uint8)*(uint2 *)(puVar6 + 0xe) & 0xff) << 0x30) >> 0x20);
        uVar12 = uVar12 & 0xfc000000 |
                 uVar12 & 0xfc00 | *(uint2 *)(puVar6 + 0x10) & 0x3ff | (*(uint2 *)(puVar6 + 0x12) & 0x3ff) << 0x10;
        uVar11 = uVar11 & 0xfc000000 |
                 uVar11 & 0xfc00 | *(uint2 *)(puVar6 + 0x14) & 0x3ff |
                 (uint4)((((uint8)*(uint2 *)(puVar6 + 0x16) & 0x3ff) << 0x30) >> 0x20);
        xStack_20 = *(xunknown4 *)(puVar6 + 0x18);
        uStack_1c = uStack_1c & 0xfc000000 |
                    uStack_1c & 0xfc00 | *(uint2 *)(puVar6 + 0x1c) & 0x3ff |
                    (*(uint2 *)(puVar6 + 0x1e) & 0x3ff) << 0x10;
        uStack_28 = uStack_28 & 0xfffffc00 | *(uint2 *)(puVar6 + 0x20) & 0x3ff;
        uStack_8 = uStack_8 & 0xfc000000 |
                   uStack_8 & 0xfc00 | *(uint2 *)(puVar6 + 0x22) & 0x3ff | (*(uint2 *)(puVar6 + 0x24) & 0x3ff) << 0x10
        ;
        uStack_40 = uStack_40 & 0xfc000000 |
                    uStack_40 & 0xfc00 | *(uint2 *)(puVar6 + 0x26) & 0x3ff |
                    (uint4)((((uint8)*(uint2 *)(puVar6 + 0x28) & 0x3ff) << 0x30) >> 0x20);
        xStack_2c = *(xunknown4 *)(puVar6 + 0x2a);
        uStack_4 = uStack_4 & 0xfc000000 |
                   uStack_4 & 0xfc00 | *(uint2 *)(puVar6 + 0x2e) & 0x3ff | (*(uint2 *)(puVar6 + 0x30) & 0x3ff) << 0x10
        ;
        uStack_18 = uStack_18 & 0xfffffc00 | *(uint2 *)(puVar6 + 0x32) & 0x3ff;
        uStack_30 = uStack_30 & 0xffffffc0 | puVar6[0x34] & 0x3f;
        uStack_38 = uStack_38 & 0xfe000000 |
                    uStack_38 & 0xfe00 | *(uint2 *)(puVar6 + 0x36) & 0x1ff |
                    (*(uint2 *)(puVar6 + 0x38) & 0x1ff) << 0x10;
        uStack_10 = uStack_10 & 0xfffffe00 | *(uint2 *)(puVar6 + 0x3a) & 0x1ff;
        uStack_34 = uStack_34 & 0xff000000 | (uint4)*(unkuint3 *)(puVar6 + 0x3c);
        uVar15 = uVar15 & 0xfc000000 |
                 uVar15 & 0xfc00 | *(uint2 *)(puVar6 + 0x40) & 0x3ff | (*(uint2 *)(puVar6 + 0x42) & 0x3ff) << 0x10;
        uVar10 = uVar10 & 0xfe000000 |
                 uVar10 & 0xfe00 | *(uint2 *)(puVar6 + 0x44) & 0x1ff | (*(uint2 *)(puVar6 + 0x46) & 0x1ff) << 0x10;
        uVar16 = uVar16 & 0xfffffe00 | *(uint2 *)(puVar6 + 0x48) & 0x1ff;
        uVar9 = uVar9 & 0xff000000 | (uint4)*(unkuint3 *)(puVar6 + 0x4a);
        uVar8 = uVar8 & 0xfc000000 |
                uVar8 & 0xfc00 | *(uint2 *)(puVar6 + 0x4e) & 0x3ff | (*(uint2 *)(puVar6 + 0x50) & 0x3ff) << 0x10;
      }
      iVar2 = iRam000000011dadefb0 + param_1 * 0x80000;
      *(xunknown4 *)(iVar2 + 0x2f80) = *(xunknown4 *)(iRam000000011dadefb8 + param_1 * 4);
      *(uint4 *)(iVar2 + 0x2f88) = uVar14;
      *(uint4 *)(iVar2 + 0x2f8c) = uVar13;
      *(uint4 *)(iVar2 + 0x2f90) = uVar12;
      *(uint4 *)(iVar2 + 0x2f94) = uVar11;
      *(xunknown4 *)(iVar2 + 0x2f98) = xStack_20;
      *(uint4 *)(iVar2 + 0x2fa0) = uStack_1c;
      *(uint4 *)(iVar2 + 0x2fa4) = uStack_28;
      *(uint4 *)(iVar2 + 0x2fa8) = uStack_8;
      *(uint4 *)(iVar2 + 0x2fac) = uStack_40;
      *(xunknown4 *)(iVar2 + 0x2fb0) = xStack_2c;
      *(uint4 *)(iVar2 + 0x2fb8) = uStack_4;
      *(uint4 *)(iVar2 + 0x2fbc) = uStack_18;
      *(uint4 *)(iVar2 + 0x2fc0) = uStack_30;
      *(uint4 *)(iVar2 + 0x2fc8) = uStack_38;
      *(uint4 *)(iVar2 + 0x2fcc) = uStack_10;
      *(uint4 *)(iVar2 + 0x2fd0) = uStack_34;
      *(uint4 *)(iVar2 + 0x2fd4) = uVar15;
      *(uint4 *)(iVar2 + 0x2fd8) = uVar10;
      *(uint4 *)(iVar2 + 0x2fdc) = uVar16;
      *(uint4 *)(iVar2 + 0x2fe0) = uVar9;
      *(uint4 *)(iVar2 + 0x2fe4) = uVar8;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadefa0 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dadefc0);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
