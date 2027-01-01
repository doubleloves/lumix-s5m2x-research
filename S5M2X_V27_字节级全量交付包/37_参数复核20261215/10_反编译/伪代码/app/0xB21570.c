
int4 F_B21570(int8 param_1,int4 param_2)

{
  uint4 uVar1;
  int8 *piVar2;
  uint8 *puVar3;
  int4 iVar4;
  uint8 *puVar5;
  xunknown8 xVar6;
  uint4 uVar7;
  uint8 *puVar8;
  uint8 *puVar9;
  xunknown8 xVar10;
  int8 *piVar11;
  uint4 uVar12;
  xunknown8 xVar13;
  xunknown8 xVar14;
  uint4 uStack_c;
  xunknown8 xStack_8;
  
  uVar12 = 0;
  xVar10 = *(xunknown8 *)(param_1 + 0x10);
  *(xunknown4 *)(param_1 + 0x688) = 0;
  uStack_c = 0;
  do {
    iVar4 = func_0x00011d568a50(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x30),0xffffffff);
    if (iVar4 < 0) {
code_r0x00011d55797c:
      *(xunknown4 *)(param_1 + 0x688) = 0xffffffff;
      return iVar4;
    }
    func_0x00011d568bb0(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x5b0),&uStack_c);
    if (uStack_c == 0) {
code_r0x00011d55795c:
      iVar4 = func_0x00011d568a80(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x30));
      if (iVar4 < 0) {
code_r0x00011d557970:
        func_0x00011d568a80(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x30));
      }
      else {
        iVar4 = 0;
        if ((param_2 == 0) && (iVar4 = func_0x00011d554bf0(param_1), 0 < iVar4)) {
          iVar4 = 0;
        }
      }
      goto code_r0x00011d55797c;
    }
    if ((int4)uStack_c < 0) {
      func_0x00011d551200(xRam000000011d5579c0);
      func_0x00011d55f320(*(xunknown8 *)(*(int8 *)(param_1 + 0x10) + 0x18));
      uStack_c = uStack_c & 0x7fffffff;
    }
    if (((uStack_c >> 0x1e & 1) != 0) && (*(int4 *)(*(int8 *)(*(int8 *)(param_1 + 0x10) + 0x18) + 0xd0) != 0)) {
      uStack_c = uStack_c & 0xbfffffff;
    }
    puVar5 = (uint8 *)(param_1 + 0x38);
    uVar7 = 0;
    puVar3 = puVar5;
    puVar9 = (uint8 *)0x0;
code_r0x00011d557638:
    do {
      puVar8 = puVar3;
      if ((puVar8[2] != 0) && (uVar1 = 1 << (uint8)(uVar7 & 0x1f), (uVar1 & uStack_c) != 0)) {
        if (puVar9 == (uint8 *)0x0) {
          uVar7 = uVar7 + 1;
          puVar3 = puVar8 + 6;
          puVar9 = puVar8;
          uVar12 = uVar1;
          if (uVar7 == 0x1d) break;
          goto code_r0x00011d557638;
        }
        if (*puVar8 < *puVar9) {
          puVar9 = puVar8;
          uVar12 = uVar1;
        }
        else {
        }
      }
      uVar7 = uVar7 + 1;
      puVar3 = puVar8 + 6;
    } while (uVar7 != 0x1d);
    if (puVar9 == (uint8 *)0x0) {
      func_0x00011d568b00(*(xunknown8 *)(param_1 + 0x5b0));
      goto code_r0x00011d55795c;
    }
    do {
      if (((puVar5[2] != 0) && (*puVar5 < *puVar9)) && ((uint4)puVar5[1] <= (uint4)puVar9[1])) {
        uVar12 = 0;
        puVar9 = puVar5;
      }
      puVar5 = puVar5 + 6;
    } while (puVar5 != (uint8 *)(param_1 + 0x5a8));
    func_0x00011d568b00(*(xunknown8 *)(param_1 + 0x5b0),uVar12);
    iVar4 = func_0x00011d55ecc0(*(xunknown8 *)(*(int8 *)(param_1 + 0x10) + 0x18),0x106);
    if (iVar4 == 0) {
      **(uint8 **)(*(int8 *)(*(int8 *)(*(int8 *)(param_1 + 0x10) + 0x20) + 0x118) + 0x18) = puVar9[5];
    }
    func_0x00011d5486b0(*(xunknown8 *)(param_1 + 8),
                        *(xunknown8 *)(*(int8 *)(*(int8 *)(param_1 + 0x10) + 0x20) + 0x118));
    piVar11 = (int8 *)puVar9[2];
    puVar9[2] = 0;
    *(int4 *)(param_1 + 0x5a8) = *(int4 *)(param_1 + 0x5a8) + 1;
    iVar4 = func_0x00011d568a80(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x30));
    if (iVar4 < 0) goto code_r0x00011d557970;
    while (piVar2 = piVar11, piVar2 != (int8 *)0x0) {
      uVar7 = *(uint4 *)(piVar2 + 1);
      piVar11 = (int8 *)*piVar2;
      if (uVar7 == 0x12) {
        if (piVar2[8] == 0) {
          func_0x00011d56a110(*(xunknown8 *)(param_1 + 8),piVar2[6],1);
        }
        else {
          func_0x00011d56a160(*(xunknown8 *)(param_1 + 8),piVar2[6]);
        }
      }
      else if (uVar7 < 0x13) {
        if (uVar7 == 6) {
          xVar13 = *(xunknown8 *)(param_1 + 8);
          xVar6 = F_B10450(xVar10,*(xunknown4 *)(piVar2 + 7));
          func_0x00011d569660(xVar13,xVar6,piVar2[8],piVar2[6]);
          F_B104C0(xVar10,*(xunknown4 *)(piVar2 + 7));
        }
        else if (uVar7 == 0xf) {
          xVar6 = piVar2[6];
          func_0x00011d56e3b0(*(xunknown8 *)(param_1 + 0x10),xVar6,*(xunknown4 *)(piVar2 + 7),0);
          func_0x00011d56eb40(*(xunknown8 *)(param_1 + 0x10),xVar6);
        }
        else if (uVar7 == 4) {
          xVar13 = *(xunknown8 *)(param_1 + 8);
          xVar14 = piVar2[6];
          xVar6 = F_B10450(xVar10,*(xunknown4 *)(piVar2 + 7));
          func_0x00011d5684c0(xVar13,xVar14,xVar6,piVar2[8]);
          F_B104C0(xVar10,*(xunknown4 *)(piVar2 + 7));
        }
      }
      else if (uVar7 == 0x27) {
        if (*(int4 *)((int8)piVar2 + 0x34) == 0) {
          func_0x00011d568cb0(*(int8 *)(param_1 + 0x10) + (uint8)*(uint4 *)(piVar2 + 6) * 0x10 + 0x78);
        }
        else if (*(int4 *)((int8)piVar2 + 0x34) == 1) {
          func_0x00011d568cb0(*(int8 *)(param_1 + 0x10) + ((uint8)*(uint4 *)(piVar2 + 6) + 7) * 0x10);
        }
      }
      else if (uVar7 == 0x35) {
        xVar13 = *(xunknown8 *)(param_1 + 0x10);
        xVar14 = piVar2[6];
        xVar6 = F_B10450(xVar10,*(xunknown4 *)(piVar2 + 7));
        func_0x00011d545740(xVar13,xVar14,xVar6,piVar2[8]);
        F_B104C0(xVar10,*(xunknown4 *)(piVar2 + 7));
      }
      else if (((uVar7 == 0x13) &&
               (iVar4 = func_0x00011d568830(*(xunknown8 *)(param_1 + 8),*(xunknown4 *)(piVar2 + 6),4,&xStack_8),
               -1 < iVar4)) &&
              (iVar4 = func_0x00011d5697c0(*(xunknown8 *)(param_1 + 8),xStack_8,*(xunknown4 *)((int8)piVar2 + 0x34)),
              -1 < iVar4)) {
        func_0x00011d568930(*(xunknown8 *)(param_1 + 8),xStack_8,4);
      }
      iVar4 = func_0x00011d568a50(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x5c8),0xffffffff);
      if (-1 < iVar4) {
        *piVar2 = *(xunknown8 *)(param_1 + 0x5b8);
        *(int8 **)(param_1 + 0x5b8) = piVar2;
        *(int8 *)(param_1 + 0x5c0) = *(int8 *)(param_1 + 0x5c0) + 1;
        iVar4 = func_0x00011d568a80(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x5c8));
        if (iVar4 < 0) {
          func_0x00011d568a80(*(xunknown8 *)(param_1 + 8),*(xunknown8 *)(param_1 + 0x5c8));
        }
      }
    }
  } while( true );
}
