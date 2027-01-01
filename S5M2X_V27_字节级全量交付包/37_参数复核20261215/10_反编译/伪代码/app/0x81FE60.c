
void F_81FE60(char *param_1,xunknown1 *param_2,xunknown1 *param_3)

{
  xunknown2 xVar1;
  xunknown2 xVar2;
  xunknown2 xVar3;
  uint8 uVar4;
  xunknown1 xVar5;
  uint4 uVar6;
  uint8 uVar7;
  xunknown8 xVar8;
  xunknown4 xVar9;
  int4 iVar10;
  xunknown8 xVar11;
  xunknown2 xVar12;
  int8 iVar13;
  xunknown2 xVar14;
  xunknown2 xVar15;
  xunknown2 xVar16;
  uint1 uStack_22;
  xunknown1 xStack_21;
  uint4 uStack_20;
  uint4 uStack_1c;
  uint2 *puStack_18;
  uint2 *puStack_10;
  
  iVar10 = (int4)*(int2 *)(param_1 + 0x1fa);
  param_2[1] = 0;
  iVar13 = iRam000000011d2568b0;
  uVar6 = *(uint4 *)(param_1 + 0xa74);
  if ((uVar6 & 0xfffffff7) == 0) {
    if (param_1[0xa71] == '\0') {
      xVar5 = *(xunknown1 *)(iRam000000011d2568b0 + 0x14884);
    }
    else {
      xVar5 = *(xunknown1 *)(iRam000000011d2568b0 + 0x148fa);
    }
    *param_2 = xVar5;
    iVar13 = iRam000000011d2568b0;
    param_2[2] = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x14886);
    param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x14890);
    *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x14892);
    *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x14894);
    *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x14896);
    *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x14898);
    *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x1489a);
    *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x1489c);
    *(xunknown2 *)(param_2 + 0x36) = *(xunknown2 *)(iVar13 + 0x1489e);
    *(xunknown2 *)(param_2 + 0x38) = *(xunknown2 *)(iVar13 + 0x148a0);
    *(xunknown2 *)(param_2 + 0x3a) = *(xunknown2 *)(iVar13 + 0x148a2);
    xVar12 = *(xunknown2 *)(iVar13 + 0x148a4);
    *(xunknown2 *)(param_2 + 0x40) = *(xunknown2 *)(iVar13 + 0x148a6);
    *(xunknown2 *)(param_2 + 0x42) = *(xunknown2 *)(iVar13 + 0x148a8);
    xVar14 = *(xunknown2 *)(iVar13 + 0x148aa);
    *(xunknown2 *)(param_2 + 0x44) = *(xunknown2 *)(iVar13 + 0x148ac);
    *(xunknown2 *)(param_2 + 0x46) = *(xunknown2 *)(iVar13 + 0x148ae);
    *(xunknown2 *)(param_2 + 0x48) = *(xunknown2 *)(iVar13 + 0x148b0);
    xVar15 = *(xunknown2 *)(iVar13 + 0x148b2);
    *(xunknown2 *)(param_2 + 0x4e) = *(xunknown2 *)(iVar13 + 0x148b4);
    *(xunknown2 *)(param_2 + 0x50) = *(xunknown2 *)(iVar13 + 0x148b6);
    xVar16 = *(xunknown2 *)(iVar13 + 0x148b8);
    func_0x00011d2629b0(xRam000000011d2568f0,7,iVar10,&uStack_20);
  }
  else if (uVar6 < 0xb) {
    if (uVar6 < 9) {
      if (uVar6 == 5) {
        *param_2 = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x136b2);
        param_2[2] = (char)*(xunknown2 *)(iVar13 + 0x136b4);
        param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x136ba);
        *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x136bc);
        *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x136be);
        *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x136c0);
        *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x136c2);
        *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x136c4);
        *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x136c6);
        xVar15 = *(xunknown2 *)(iVar13 + 0x136ce);
        *(xunknown2 *)(param_2 + 0x36) = xVar15;
        xVar16 = *(xunknown2 *)(iVar13 + 0x136d0);
        *(xunknown2 *)(param_2 + 0x38) = xVar16;
        xVar1 = *(xunknown2 *)(iVar13 + 0x136d2);
        *(xunknown2 *)(param_2 + 0x3a) = xVar1;
        xVar12 = *(xunknown2 *)(iVar13 + 0x136d4);
        xVar2 = *(xunknown2 *)(iVar13 + 0x136d6);
        *(xunknown2 *)(param_2 + 0x40) = xVar2;
        xVar3 = *(xunknown2 *)(iVar13 + 0x136d8);
        *(xunknown2 *)(param_2 + 0x42) = xVar3;
        xVar14 = *(xunknown2 *)(iVar13 + 0x136da);
        *(xunknown2 *)(param_2 + 0x44) = xVar15;
        *(xunknown2 *)(param_2 + 0x46) = xVar16;
        *(xunknown2 *)(param_2 + 0x48) = xVar1;
        *(xunknown2 *)(param_2 + 0x4e) = xVar2;
        *(xunknown2 *)(param_2 + 0x50) = xVar3;
        *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x136c8);
        *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x136ca);
        *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x136cc);
        func_0x00011d2629b0(xRam000000011d2568e0,5,iVar10,&uStack_20);
        xVar15 = xVar12;
        xVar16 = xVar14;
      }
      else {
        if (uVar6 < 6) {
          if (uVar6 - 2 < 2) {
            if (uVar6 == 3) {
              xVar5 = (xunknown1)*(xunknown2 *)(iRam000000011d2568b0 + 0x1376c);
            }
            else {
              xVar5 = (xunknown1)*(xunknown2 *)(iRam000000011d2568b0 + 0x13710);
            }
            *param_2 = xVar5;
            iVar13 = iRam000000011d2568b0;
            param_2[2] = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x13712);
            param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x13718);
            *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x1371a);
            *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x1371c);
            *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x1371e);
            *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x13720);
            *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x13722);
            *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x13724);
            xVar15 = *(xunknown2 *)(iVar13 + 0x1372c);
            *(xunknown2 *)(param_2 + 0x36) = xVar15;
            xVar16 = *(xunknown2 *)(iVar13 + 0x1372e);
            *(xunknown2 *)(param_2 + 0x38) = xVar16;
            xVar1 = *(xunknown2 *)(iVar13 + 0x13730);
            *(xunknown2 *)(param_2 + 0x3a) = xVar1;
            xVar12 = *(xunknown2 *)(iVar13 + 0x13732);
            xVar2 = *(xunknown2 *)(iVar13 + 0x13734);
            *(xunknown2 *)(param_2 + 0x40) = xVar2;
            xVar3 = *(xunknown2 *)(iVar13 + 0x13736);
            *(xunknown2 *)(param_2 + 0x42) = xVar3;
            xVar14 = *(xunknown2 *)(iVar13 + 0x13738);
            *(xunknown2 *)(param_2 + 0x44) = xVar15;
            *(xunknown2 *)(param_2 + 0x46) = xVar16;
            *(xunknown2 *)(param_2 + 0x48) = xVar1;
            *(xunknown2 *)(param_2 + 0x4e) = xVar2;
            *(xunknown2 *)(param_2 + 0x50) = xVar3;
            *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x13726);
            *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x13728);
            *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x1372a);
            func_0x00011d2629b0(xRam000000011d2568d8,5,iVar10,&uStack_20);
            xVar15 = xVar12;
            xVar16 = xVar14;
            goto code_r0x00011d255f78;
          }
        }
        else if (uVar6 == 6) goto code_r0x00011d2565cc;
code_r0x00011d25677c:
        *param_2 = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x13654);
        param_2[2] = (char)*(xunknown2 *)(iVar13 + 0x13656);
        param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x1365c);
        *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x1365e);
        *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x13660);
        *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x13662);
        *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x13664);
        *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x13666);
        *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x13668);
        xVar15 = *(xunknown2 *)(iVar13 + 0x13670);
        *(xunknown2 *)(param_2 + 0x36) = xVar15;
        xVar16 = *(xunknown2 *)(iVar13 + 0x13672);
        *(xunknown2 *)(param_2 + 0x38) = xVar16;
        xVar1 = *(xunknown2 *)(iVar13 + 0x13674);
        *(xunknown2 *)(param_2 + 0x3a) = xVar1;
        xVar12 = *(xunknown2 *)(iVar13 + 0x13676);
        xVar2 = *(xunknown2 *)(iVar13 + 0x13678);
        *(xunknown2 *)(param_2 + 0x40) = xVar2;
        xVar3 = *(xunknown2 *)(iVar13 + 0x1367a);
        *(xunknown2 *)(param_2 + 0x42) = xVar3;
        xVar14 = *(xunknown2 *)(iVar13 + 0x1367c);
        *(xunknown2 *)(param_2 + 0x44) = xVar15;
        *(xunknown2 *)(param_2 + 0x46) = xVar16;
        *(xunknown2 *)(param_2 + 0x48) = xVar1;
        *(xunknown2 *)(param_2 + 0x4e) = xVar2;
        *(xunknown2 *)(param_2 + 0x50) = xVar3;
        *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x1366a);
        *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x1366c);
        *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x1366e);
        func_0x00011d2629b0(xRam000000011d2568e8,5,iVar10,&uStack_20);
        xVar15 = xVar12;
        xVar16 = xVar14;
      }
    }
    else {
code_r0x00011d2565cc:
      *param_2 = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x134c4);
      param_2[2] = (char)*(xunknown2 *)(iVar13 + 0x134c6);
      param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x134cc);
      *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x134ce);
      *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x134d0);
      *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x134d2);
      *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x134d4);
      *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x134d6);
      *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x134d8);
      xVar15 = *(xunknown2 *)(iVar13 + 0x134e0);
      *(xunknown2 *)(param_2 + 0x36) = xVar15;
      xVar16 = *(xunknown2 *)(iVar13 + 0x134e2);
      *(xunknown2 *)(param_2 + 0x38) = xVar16;
      xVar1 = *(xunknown2 *)(iVar13 + 0x134e4);
      *(xunknown2 *)(param_2 + 0x3a) = xVar1;
      xVar12 = *(xunknown2 *)(iVar13 + 0x134e6);
      xVar2 = *(xunknown2 *)(iVar13 + 0x134e8);
      *(xunknown2 *)(param_2 + 0x40) = xVar2;
      xVar3 = *(xunknown2 *)(iVar13 + 0x134ea);
      *(xunknown2 *)(param_2 + 0x42) = xVar3;
      xVar14 = *(xunknown2 *)(iVar13 + 0x134ec);
      *(xunknown2 *)(param_2 + 0x44) = xVar15;
      *(xunknown2 *)(param_2 + 0x46) = xVar16;
      *(xunknown2 *)(param_2 + 0x48) = xVar1;
      *(xunknown2 *)(param_2 + 0x4e) = xVar2;
      *(xunknown2 *)(param_2 + 0x50) = xVar3;
      *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x134da);
      *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x134dc);
      *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x134de);
      func_0x00011d2629b0(xRam000000011d2568d0,5,iVar10,&uStack_20);
      xVar15 = xVar12;
      xVar16 = xVar14;
    }
  }
  else if (uVar6 < 0x10) {
    if (uVar6 < 0xd) {
      *param_2 = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x13522);
      param_2[2] = (char)*(xunknown2 *)(iVar13 + 0x13524);
      param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x1352a);
      if (*(int4 *)(param_1 + 0xa74) == 0xc) {
        *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x1357e);
        *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x13580);
        *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x13582);
        *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x13584);
        *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x13586);
        *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x13588);
      }
      else {
        *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x1352c);
        *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x1352e);
        *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x13530);
        *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x13532);
        *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x13534);
        *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x13536);
      }
      iVar13 = iRam000000011d2568b0;
      xVar15 = *(xunknown2 *)(iRam000000011d2568b0 + 0x1353e);
      *(xunknown2 *)(param_2 + 0x36) = xVar15;
      xVar16 = *(xunknown2 *)(iVar13 + 0x13540);
      *(xunknown2 *)(param_2 + 0x38) = xVar16;
      xVar1 = *(xunknown2 *)(iVar13 + 0x13542);
      *(xunknown2 *)(param_2 + 0x3a) = xVar1;
      xVar12 = *(xunknown2 *)(iVar13 + 0x13544);
      xVar2 = *(xunknown2 *)(iVar13 + 0x13546);
      *(xunknown2 *)(param_2 + 0x40) = xVar2;
      xVar3 = *(xunknown2 *)(iVar13 + 0x13548);
      *(xunknown2 *)(param_2 + 0x42) = xVar3;
      xVar14 = *(xunknown2 *)(iVar13 + 0x1354a);
      *(xunknown2 *)(param_2 + 0x44) = xVar15;
      *(xunknown2 *)(param_2 + 0x46) = xVar16;
      *(xunknown2 *)(param_2 + 0x48) = xVar1;
      *(xunknown2 *)(param_2 + 0x4e) = xVar2;
      *(xunknown2 *)(param_2 + 0x50) = xVar3;
      *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x13538);
      *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x1353a);
      *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x1353c);
      func_0x00011d2629b0(xRam000000011d2568b8,5,iVar10,&uStack_20);
      xVar15 = xVar12;
      xVar16 = xVar14;
    }
    else {
      *param_2 = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x13598);
      param_2[2] = (char)*(xunknown2 *)(iVar13 + 0x1359a);
      param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x135a0);
      *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x135a2);
      *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x135a4);
      *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x135a6);
      *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x135a8);
      *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x135aa);
      *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x135ac);
      xVar15 = *(xunknown2 *)(iVar13 + 0x135b4);
      *(xunknown2 *)(param_2 + 0x36) = xVar15;
      xVar16 = *(xunknown2 *)(iVar13 + 0x135b6);
      *(xunknown2 *)(param_2 + 0x38) = xVar16;
      xVar1 = *(xunknown2 *)(iVar13 + 0x135b8);
      *(xunknown2 *)(param_2 + 0x3a) = xVar1;
      xVar12 = *(xunknown2 *)(iVar13 + 0x135ba);
      xVar2 = *(xunknown2 *)(iVar13 + 0x135bc);
      *(xunknown2 *)(param_2 + 0x40) = xVar2;
      xVar3 = *(xunknown2 *)(iVar13 + 0x135be);
      *(xunknown2 *)(param_2 + 0x42) = xVar3;
      xVar14 = *(xunknown2 *)(iVar13 + 0x135c0);
      *(xunknown2 *)(param_2 + 0x44) = xVar15;
      *(xunknown2 *)(param_2 + 0x46) = xVar16;
      *(xunknown2 *)(param_2 + 0x48) = xVar1;
      *(xunknown2 *)(param_2 + 0x4e) = xVar2;
      *(xunknown2 *)(param_2 + 0x50) = xVar3;
      *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x135ae);
      *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x135b0);
      *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x135b2);
      func_0x00011d2629b0(xRam000000011d2568c0,5,iVar10,&uStack_20);
      xVar15 = xVar12;
      xVar16 = xVar14;
    }
  }
  else {
    if (0x11 < uVar6) goto code_r0x00011d25677c;
    *param_2 = (char)*(xunknown2 *)(iRam000000011d2568b0 + 0x135f6);
    param_2[2] = (char)*(xunknown2 *)(iVar13 + 0x135f8);
    param_2[3] = (char)*(xunknown2 *)(iVar13 + 0x135fe);
    *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)(iVar13 + 0x13600);
    *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(iVar13 + 0x13602);
    *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(iVar13 + 0x13604);
    *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(iVar13 + 0x13606);
    *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(iVar13 + 0x13608);
    *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(iVar13 + 0x1360a);
    xVar15 = *(xunknown2 *)(iVar13 + 0x13612);
    *(xunknown2 *)(param_2 + 0x36) = xVar15;
    xVar16 = *(xunknown2 *)(iVar13 + 0x13614);
    *(xunknown2 *)(param_2 + 0x38) = xVar16;
    xVar1 = *(xunknown2 *)(iVar13 + 0x13616);
    *(xunknown2 *)(param_2 + 0x3a) = xVar1;
    xVar12 = *(xunknown2 *)(iVar13 + 0x13618);
    xVar2 = *(xunknown2 *)(iVar13 + 0x1361a);
    *(xunknown2 *)(param_2 + 0x40) = xVar2;
    xVar3 = *(xunknown2 *)(iVar13 + 0x1361c);
    *(xunknown2 *)(param_2 + 0x42) = xVar3;
    xVar14 = *(xunknown2 *)(iVar13 + 0x1361e);
    *(xunknown2 *)(param_2 + 0x44) = xVar15;
    *(xunknown2 *)(param_2 + 0x46) = xVar16;
    *(xunknown2 *)(param_2 + 0x48) = xVar1;
    *(xunknown2 *)(param_2 + 0x4e) = xVar2;
    *(xunknown2 *)(param_2 + 0x50) = xVar3;
    *(xunknown2 *)(param_2 + 0x1c) = *(xunknown2 *)(iVar13 + 0x1360c);
    *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)(iVar13 + 0x1360e);
    *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)(iVar13 + 0x13610);
    func_0x00011d2629b0(xRam000000011d2568c8,5,iVar10,&uStack_20);
    xVar15 = xVar12;
    xVar16 = xVar14;
  }
code_r0x00011d255f78:
  func_0x00011d255680(*(xunknown4 *)(param_1 + 0xa74),&uStack_20,&uStack_22,&xStack_21,param_2 + 0x10,param_2 + 0x1c,
                      param_2 + 0x18,param_2 + 0x22,param_2 + 0x2e,param_2 + 0x2a);
  func_0x00011d253aa0(param_2 + 0x36,xVar12,param_2 + 0x40,xVar14,param_2 + 0x3c);
  func_0x00011d253aa0(param_2 + 0x44,xVar15,param_2 + 0x4e,xVar16,param_2 + 0x4a);
  uVar6 = *(uint4 *)(param_1 + 0xa74);
  if (uVar6 == 0xc) {
    xVar11 = xRam000000011d2568f8;
  }
  else if (uVar6 == 10) {
    xVar11 = xRam000000011d256900;
  }
  else if (uVar6 == 0xe) {
    xVar11 = xRam000000011d256908;
  }
  else if (uVar6 == 0xf) {
    xVar11 = xRam000000011d256910;
  }
  else if (uVar6 == 0x11) {
    xVar11 = xRam000000011d256918;
  }
  else {
    if (uVar6 != 3) {
      uVar7 = (uint8)uStack_22;
      goto code_r0x00011d256014;
    }
    xVar11 = xRam000000011d256920;
  }
  func_0x00011d2629b0(xVar11,5,iVar10,&uStack_20);
  uVar4 = (uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f;
  uVar7 = uVar4 & 0xff;
  uStack_22 = (uint1)uVar4;
  xStack_21 = (xunknown1)
              ((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f)
  ;
  uVar6 = *(uint4 *)(param_1 + 0xa74);
code_r0x00011d256014:
  if (((uVar6 & 0xfffffff7) == 0) || (*(uint4 *)(param_1 + 0xae4) < 100)) {
    param_2[0x34] = (char)uVar7;
  }
  else {
    xVar5 = func_0x00011cf04910(100,*(xunknown4 *)(param_1 + 0xae8),uVar7,xStack_21);
    param_2[0x34] = xVar5;
  }
  if (*param_1 == '\0') {
    *param_3 = 1;
    *(xunknown2 *)(param_2 + 0x256) = 0x100;
    iVar13 = 0x80;
    xVar11 = 3;
    xVar9 = 0x80;
  }
  else {
    *param_3 = 0;
    *(xunknown2 *)(param_2 + 0x256) = 0x200;
    iVar13 = 0x100;
    xVar11 = 2;
    xVar9 = 0x100;
  }
  F_81EA20(param_1,xVar9,xVar11,0,param_2 + 0x53);
  F_81EA20(param_1,xVar9,xVar11,1,param_2 + 0x53 + iVar13);
  if (*param_1 == '\0') {
    param_3[2] = 1;
    *(xunknown2 *)(param_2 + 0x45a) = 0x80;
    xVar8 = 3;
    xVar11 = 0x40;
  }
  else {
    param_3[2] = 0;
    *(xunknown2 *)(param_2 + 0x45a) = 0x100;
    xVar8 = 2;
    xVar11 = 0x80;
  }
  func_0x00011d254160(param_1[9],param_1[10],*(xunknown2 *)(param_1 + 0x1fa),*(xunknown4 *)(param_1 + 0xa74),xVar11,
                      xVar8,0,param_2 + 600);
  return;
}
