
void F_37B240(void)

{
  uint4 uVar1;
  xunknown4 xVar2;
  uint1 uVar3;
  uint1 uVar4;
  int2 iVar5;
  int8 iVar6;
  char cVar7;
  xunknown2 xVar8;
  xunknown4 xVar9;
  int8 iVar10;
  xunknown2 *pxVar11;
  uint8 uVar12;
  int8 iVar13;
  xunknown2 xStack_d0;
  xunknown1 xStack_ce;
  xunknown4 xStack_cc;
  xunknown4 xStack_c8;
  xunknown4 xStack_c4;
  xunknown2 xStack_c0;
  xunknown1 xStack_be;
  xunknown4 axStack_bc [2];
  xunknown1 xStack_b4;
  int4 iStack_b0;
  xunknown1 xStack_ac;
  uint4 uStack_a8;
  xunknown1 xStack_a4;
  xunknown4 xStack_a0;
  xunknown4 xStack_9c;
  xunknown1 xStack_98;
  xunknown4 xStack_94;
  xunknown1 xStack_90;
  uint4 uStack_8c;
  xunknown1 xStack_88;
  xunknown4 xStack_84;
  xunknown4 xStack_80;
  uint4 uStack_7c;
  uint4 uStack_78;
  uint4 uStack_74;
  uint4 uStack_70;
  uint4 uStack_6c;
  uint4 uStack_68;
  uint4 uStack_64;
  int4 iStack_60;
  int4 iStack_5c;
  xunknown1 xStack_58;
  xunknown1 xStack_57;
  uint4 uStack_54;
  uint4 uStack_50;
  uint4 uStack_4c;
  uint4 uStack_48;
  uint4 uStack_44;
  uint4 uStack_40;
  uint4 uStack_3c;
  int4 iStack_38;
  int4 iStack_34;
  xunknown1 xStack_30;
  xunknown1 xStack_2f;
  xunknown1 xStack_2c;
  xunknown2 xStack_2a;
  xunknown2 xStack_28;
  xunknown2 xStack_26;
  xunknown2 xStack_24;
  xunknown2 xStack_22;
  xunknown2 xStack_20;
  xunknown2 xStack_1e;
  xunknown2 xStack_1c;
  xunknown2 xStack_1a;
  xunknown1 xStack_18;
  int8 iStack_10;
  xunknown8 xStack_8;
  
  if (*piRam000000011cdb15f0 == 1) {
    uVar12 = (uint8)*puRam000000011cdb15f8;
    iVar13 = iRam000000011cdb1600 + uVar12 * 0xdc;
    iVar10 = iRam000000011cdb1600 + uVar12 * 0xdc;
    xVar9 = *(xunknown4 *)(iVar10 + 200);
    xVar2 = *(xunknown4 *)(iVar10 + 0xcc);
    xStack_c4 = xVar2;
    if ((*(char *)(iVar10 + 0xd0) == '\0') && (*(int4 *)(iVar10 + 0xc) != 0)) {
      xStack_c4 = func_0x00011cd76a70(xVar2);
    }
    pxVar11 = (xunknown2 *)func_0x00011d26cae0(xVar2);
    xStack_d0 = (xunknown2)*(xunknown4 *)(pxVar11 + 2);
    iVar10 = iRam000000011cdb1600 + uVar12 * 0xdc;
    xStack_be = *(xunknown1 *)(iVar10 + 0xd0);
    xStack_cc = xVar9;
    xStack_c8 = xVar2;
    func_0x00011ca370a4(axStack_bc,iVar10 + 8,0xa8);
    xStack_18 = *(xunknown1 *)(iVar10 + 0xd8);
    axStack_bc[0] = *pxRam000000011cdb1608;
    if ((*(uint1 *)(iRam000000011cdb1610 + 0x2f4f) >> 2 & 1) != 0) {
      *pxRam000000011cdb1618 = axStack_bc[0];
    }
    iVar10 = iRam000000011cdb1620;
    iVar5 = *(int2 *)(iRam000000011cdb1600 + uVar12 * 0xdc + 0xb4);
    xStack_b4 = *(int2 *)(iRam000000011cdb1620 + 0x5c48) <= iVar5;
    iStack_b0 = 5;
    xStack_94 = 5;
    if ((*(int4 *)(pxVar11 + 0xb8) == -1) || (*(int4 *)(pxVar11 + 0xbc) == -1)) {
      xStack_90 = 0x20;
      xStack_ac = 0x20;
    }
    else {
      uVar1 = *(int4 *)(pxVar11 + 0xb8) + 1;
      xStack_ac = 0;
      if (uVar1 != 0) {
        xStack_ac = (xunknown1)(0x20 / uVar1);
      }
      uVar1 = *(int4 *)(pxVar11 + 0xbc) + 1;
      xStack_90 = 0;
      if (uVar1 != 0) {
        xStack_90 = (xunknown1)(0x20 / uVar1);
      }
    }
    uStack_a8 = (uint4)(*(int2 *)(iRam000000011cdb1620 + 0x5c4a) <= iVar5);
    xStack_a4 = 4;
    xStack_88 = 4;
    xStack_a0 = 3;
    xStack_84 = 3;
    xStack_9c = 0xc0040401;
    xStack_80 = 0xc0040401;
    xStack_98 = xStack_b4;
    uStack_8c = uStack_a8;
    cVar7 = func_0x00011cdba1f0();
    iVar6 = iRam000000011cdb1620;
    if (cVar7 == '\0') {
      uVar3 = *(uint1 *)(iVar10 + 0x5c4c);
      uVar4 = *(uint1 *)(iVar10 + 0x5c4d);
    }
    else {
      uVar3 = *(uint1 *)(iVar10 + 0x5c58);
      uVar4 = *(uint1 *)(iVar10 + 0x5c59);
    }
    uStack_78 = (uint4)uVar4;
    uStack_7c = (uint4)uVar3;
    uStack_74 = 0;
    if (*(int4 *)(pxVar11 + 0xb8) != 0) {
      uStack_74 = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c4e);
    }
    uStack_70 = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c4f);
    uVar3 = *(uint1 *)(iRam000000011cdb1620 + 0x5c50);
    uStack_6c = (uint4)uVar3;
    uStack_68 = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c51);
    if (iStack_b0 == 9) {
      uVar3 = *(uint1 *)(iRam000000011cdb1620 + 0x5c70);
    }
    uStack_64 = (uint4)uVar3;
    iStack_60 = (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cce) - (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cd0);
    iStack_5c = (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cce) + (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cd0);
    xStack_58 = 1;
    cVar7 = func_0x00011cdba1f0();
    if (cVar7 == '\0') {
      uVar3 = *(uint1 *)(iVar6 + 0x5c52);
      uVar4 = *(uint1 *)(iVar6 + 0x5c53);
    }
    else {
      uVar3 = *(uint1 *)(iVar6 + 0x5c5a);
      uVar4 = *(uint1 *)(iVar6 + 0x5c5b);
    }
    uStack_50 = (uint4)uVar4;
    uStack_54 = (uint4)uVar3;
    uStack_4c = 0;
    if (*(int4 *)(pxVar11 + 0xbc) != 0) {
      uStack_4c = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c54);
    }
    uStack_48 = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c55);
    uStack_44 = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c56);
    xStack_2c = 0;
    uStack_40 = (uint4)*(uint1 *)(iRam000000011cdb1620 + 0x5c57);
    iStack_38 = (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cd4) - (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cd6);
    iStack_34 = (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cd4) + (uint4)*(uint2 *)(iRam000000011cdb1620 + 0x5cd6);
    xStack_30 = 1;
    xStack_57 = *(int2 *)(iRam000000011cdb1620 + 0x5c5e) != 0;
    xStack_2a = *(xunknown2 *)(iRam000000011cdb1620 + 0x5de0);
    xStack_28 = *(xunknown2 *)(iRam000000011cdb1620 + 0x5de2);
    xStack_26 = *(xunknown2 *)(iRam000000011cdb1620 + 0x5de4);
    xStack_24 = *(xunknown2 *)(iRam000000011cdb1620 + 0x5de6);
    xStack_22 = *(xunknown2 *)(iRam000000011cdb1620 + 0x5de8);
    xStack_20 = *(xunknown2 *)(iRam000000011cdb1620 + 0x5dea);
    xStack_1e = *(xunknown2 *)(iRam000000011cdb1620 + 0x5dec);
    xStack_1c = *(xunknown2 *)(iRam000000011cdb1620 + 0x5dee);
    xStack_1a = *(xunknown2 *)(iRam000000011cdb1620 + 0x5df0);
    xStack_c0 = 0;
    xStack_ce = (xunknown1)*pxVar11;
    xStack_8 = xRam000000011cdb1628;
    uStack_3c = uStack_44;
    xStack_2f = xStack_57;
    iStack_10 = iVar13;
    func_0x00011d27f740(&xStack_d0);
    *piRam000000011cdb15f0 = 0;
  }
  else if (*piRam000000011cdb15f0 == 2) {
    *piRam000000011cdb15f0 = 0;
  }
  iVar10 = func_0x00011d26c890(*(xunknown4 *)(iRam000000011cdb1610 + 0xcc0));
  xVar9 = func_0x00011d1c6dd0();
  *(xunknown4 *)(iVar10 + 0x600) = xVar9;
  xVar8 = func_0x00011d1c6df0();
  *(xunknown2 *)(iVar10 + 0x604) = xVar8;
  return;
}
