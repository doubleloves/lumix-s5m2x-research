
/* WARNING: Type propagation algorithm not settling */

void F_C39F70(int2 param_1,uint4 param_2,uint4 *param_3,xunknown4 param_4,xunknown8 param_5,xunknown4 *param_6)

{
  uint2 *puVar1;
  int2 iVar2;
  xunknown8 *pxVar3;
  xunknown2 xVar4;
  uint4 uVar5;
  int4 iVar6;
  xunknown4 xVar7;
  xunknown4 *pxVar8;
  xunknown8 xVar9;
  uint4 *puVar10;
  int8 iVar11;
  code *pcVar12;
  uint2 *puVar13;
  int8 iVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 uVar17;
  int8 iVar18;
  int8 iVar19;
  int8 iVar20;
  int4 *piVar21;
  uint8 uVar22;
  uint8 uVar23;
  int8 iVar24;
  uint8 uVar25;
  uint8 uVar26;
  xunknown4 xStack_f8;
  xunknown4 xStack_f4;
  xunknown4 xStack_ec;
  int2 iStack_e8;
  xunknown4 xStack_e4;
  xunknown4 xStack_e0;
  xunknown4 xStack_dc;
  xunknown4 xStack_d8;
  xunknown8 xStack_d4;
  xunknown4 xStack_cc;
  xunknown4 xStack_c4;
  xunknown8 xStack_c0;
  xunknown4 xStack_b8;
  int4 iStack_a8;
  int4 iStack_a4;
  uint1 uStack_a0;
  xunknown1 xStack_9f;
  xunknown1 xStack_9e;
  xunknown1 xStack_9d;
  uint4 auStack_9c [32];
  xunknown8 xStack_1c;
  xunknown1 xStack_4;
  
  param_2 = param_2 & 0xffff;
  func_0x00011ca3625c(&xStack_ec,0,0xec);
  pxVar8 = (xunknown4 *)func_0x00011d6a7f80(param_4);
  pxVar3 = pxRam000000011d672ba8;
  if (pxVar8 == (xunknown4 *)0x0 || param_6 == (xunknown4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
           (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
         (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
        (*pcVar12)(xRam000000011d672bc8,xStack_f8,xRam000000011d672bc0,0x397,param_1,param_4);
      }
      *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d672be0,0x397,xRam000000011d672bd8,param_1,param_4);
    return;
  }
  if (param_3 == (uint4 *)0x0) {
    pxVar8[0x1d6] = 0xd;
    pxVar3 = pxRam000000011d672ba8;
    if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) && (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)
          ) && (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
        (*pcVar12)(xRam000000011d672be8,xStack_f8,xRam000000011d672bc0,0x39d,param_1,*pxVar8,param_4);
      }
      *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d672be0,0x39d,xRam000000011d672bf0,param_1,*pxVar8,param_4);
    return;
  }
  iVar24 = *(int8 *)(pxVar8 + 0x108);
  pcVar12 = *(code **)(iVar24 + 0x1ae8);
  if (pcVar12 != (code *)0x0) {
    xStack_ec = *pxVar8;
    xStack_d4 = *(xunknown8 *)(pxVar8 + 0x10c);
    xVar7 = 2;
    xStack_cc = pxVar8[0x10e];
    xStack_d8 = 2;
    xStack_c4 = 2;
    xStack_4 = *(xunknown1 *)((int8)pxVar8 + 0x41a);
    iStack_e8 = param_1;
    xStack_dc = param_4;
    if ((param_3[2] >> 0xc & 1) == 0) {
      if ((param_3[1] >> 0xc & 1) != 0) {
        xVar7 = 1;
        goto code_r0x00011d6704bc;
      }
      uVar5 = *param_3;
      if ((uVar5 >> 0xc & 1) != 0) {
        xVar7 = 0;
        goto code_r0x00011d6704bc;
      }
    }
    else {
code_r0x00011d6704bc:
      piVar21 = *(int4 **)(pxVar8 + 0x1da);
      if (piVar21 == (int4 *)0x0) {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0))
             )) {
            (*pcVar12)(xRam000000011d672c08,xStack_f8,xRam000000011d672bc0,0x3cf,*pxVar8);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x3cf,xRam000000011d672c10,*pxVar8);
      }
      else {
        uStack_a0 = *(uint1 *)(piVar21 + 0x4e);
        xStack_9d = 0;
        xStack_9f = 1;
        xStack_e0 = 0xf;
        iVar6 = (int4)xStack_d4;
        if (iVar6 == 2) {
          iVar6 = 1;
        }
        xStack_c0 = CONCAT44((int4)((uint8)xStack_d4 >> 0x20),iVar6);
        iStack_a8 = piVar21[0x23];
        iStack_a4 = piVar21[0x24];
        xStack_9e = *(xunknown1 *)((int8)piVar21 + 0x139);
        xStack_1c = 0x1000000010000;
        xStack_e4 = xVar7;
        xStack_b8 = xStack_cc;
        if (uStack_a0 < 5) {
          if (uStack_a0 != 0) {
            puVar13 = (uint2 *)(piVar21 + 0x2a);
            puVar10 = auStack_9c;
            do {
              *puVar10 = (uint4)*puVar13;
              puVar10[1] = (uint4)puVar13[1];
              puVar10[2] = (uint4)puVar13[2];
              puVar1 = puVar13 + 3;
              puVar13 = puVar13 + 8;
              puVar10[3] = (uint4)*puVar1;
              puVar10 = puVar10 + 4;
            } while ((uint2 *)(piVar21 + (uint8)(uint1)(uStack_a0 - 1) * 4 + 0x2e) != puVar13);
          }
        }
        else {
          pxVar8[0x1d6] = 0xd;
          pxVar3 = pxRam000000011d672ba8;
          if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                 (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
               (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
              iVar6 = *piVar21;
              if (iVar6 == 0) {
                xVar9 = xRam000000011d672ae8;
              }
              else if (iVar6 == 1) {
                xVar9 = xRam000000011d672ae0;
              }
              else if (iVar6 == 2) {
                xVar9 = xRam000000011d672af0;
              }
              else if (iVar6 == 3) {
                xVar9 = xRam000000011d672af8;
              }
              else if (iVar6 == 4) {
                xVar9 = xRam000000011d672b00;
              }
              else if (iVar6 == 5) {
                xVar9 = xRam000000011d672b08;
              }
              else if (iVar6 == 6) {
                xVar9 = xRam000000011d672b10;
              }
              else if (iVar6 == 7) {
                xVar9 = xRam000000011d672b18;
              }
              else if (iVar6 == 8) {
                xVar9 = xRam000000011d672b20;
              }
              else if (iVar6 == 9) {
                xVar9 = xRam000000011d672b28;
              }
              else if (iVar6 == 10) {
                xVar9 = xRam000000011d672b30;
              }
              else if (iVar6 == 0xb) {
                xVar9 = xRam000000011d672b38;
              }
              else if (iVar6 == 0xc) {
                xVar9 = xRam000000011d672b40;
              }
              else if (iVar6 == 0xd) {
                xVar9 = xRam000000011d672b48;
              }
              else if (iVar6 == 0xe) {
                xVar9 = xRam000000011d672b50;
              }
              else if (iVar6 == 0xf) {
                xVar9 = xRam000000011d672b58;
              }
              else if (iVar6 == 0x10) {
                xVar9 = xRam000000011d672b60;
              }
              else if (iVar6 == 0x11) {
                xVar9 = xRam000000011d672b68;
              }
              else if (iVar6 == 0x12) {
                xVar9 = xRam000000011d672b70;
              }
              else if (iVar6 == 0x13) {
                xVar9 = xRam000000011d672b78;
              }
              else if (iVar6 == 0x14) {
                xVar9 = xRam000000011d672b80;
              }
              else if (iVar6 == 0x15) {
                xVar9 = xRam000000011d672b88;
              }
              else if (iVar6 == 0x16) {
                xVar9 = xRam000000011d672b90;
              }
              else {
                xVar9 = xRam000000011d672ba0;
                if (iVar6 != 0x17) {
                  xVar9 = xRam000000011d672b98;
                }
              }
              (*pcVar12)(xRam000000011d672bf8,CONCAT44(xStack_f4,xStack_f8),xRam000000011d672bc0,0x3c8,xVar9,
                         (char)piVar21[0x4e]);
            }
            *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
          }
          iVar6 = *piVar21;
          if (iVar6 == 0) {
            xVar9 = xRam000000011d672ae8;
          }
          else if (iVar6 == 1) {
            xVar9 = xRam000000011d672ae0;
          }
          else if (iVar6 == 2) {
            xVar9 = xRam000000011d672af0;
          }
          else if (iVar6 == 3) {
            xVar9 = xRam000000011d672af8;
          }
          else if (iVar6 == 4) {
            xVar9 = xRam000000011d672b00;
          }
          else if (iVar6 == 5) {
            xVar9 = xRam000000011d672b08;
          }
          else if (iVar6 == 6) {
            xVar9 = xRam000000011d672b10;
          }
          else if (iVar6 == 7) {
            xVar9 = xRam000000011d672b18;
          }
          else if (iVar6 == 8) {
            xVar9 = xRam000000011d672b20;
          }
          else if (iVar6 == 9) {
            xVar9 = xRam000000011d672b28;
          }
          else if (iVar6 == 10) {
            xVar9 = xRam000000011d672b30;
          }
          else if (iVar6 == 0xb) {
            xVar9 = xRam000000011d672b38;
          }
          else if (iVar6 == 0xc) {
            xVar9 = xRam000000011d672b40;
          }
          else if (iVar6 == 0xd) {
            xVar9 = xRam000000011d672b48;
          }
          else if (iVar6 == 0xe) {
            xVar9 = xRam000000011d672b50;
          }
          else if (iVar6 == 0xf) {
            xVar9 = xRam000000011d672b58;
          }
          else if (iVar6 == 0x10) {
            xVar9 = xRam000000011d672b60;
          }
          else if (iVar6 == 0x11) {
            xVar9 = xRam000000011d672b68;
          }
          else if (iVar6 == 0x12) {
            xVar9 = xRam000000011d672b70;
          }
          else if (iVar6 == 0x13) {
            xVar9 = xRam000000011d672b78;
          }
          else if (iVar6 == 0x14) {
            xVar9 = xRam000000011d672b80;
          }
          else if (iVar6 == 0x15) {
            xVar9 = xRam000000011d672b88;
          }
          else if (iVar6 == 0x16) {
            xVar9 = xRam000000011d672b90;
          }
          else {
            xVar9 = xRam000000011d672ba0;
            if (iVar6 != 0x17) {
              xVar9 = xRam000000011d672b98;
            }
          }
          func_0x00011ca37134(0,xRam000000011d672be0,0x3c8,xRam000000011d672c00,xVar9,(char)piVar21[0x4e]);
          pcVar12 = *(code **)(iVar24 + 0x1ae8);
        }
        (*pcVar12)(*(xunknown8 *)(iVar24 + 0x1ae0),&xStack_ec);
      }
      func_0x00011d6fe500();
      uVar5 = *param_3;
    }
    if ((uVar5 >> 0xd & 1) != 0) {
      piVar21 = *(int4 **)(pxVar8 + 0x1dc);
      if (piVar21 == (int4 *)0x0) {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0))
             )) {
            (*pcVar12)(xRam000000011d672c08,xStack_f8,xRam000000011d672bc0,0x3f6,*pxVar8);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x3f6,xRam000000011d672c10,*pxVar8);
        uVar5 = *param_3;
      }
      else {
        uStack_a0 = *(uint1 *)(piVar21 + 0x4e);
        xStack_9f = 1;
        xStack_9d = 0;
        xStack_e4 = 0;
        xStack_e0 = 0x10;
        xStack_cc = 0;
        xStack_b8 = 0;
        iVar6 = (int4)xStack_d4;
        if ((int4)xStack_d4 == 2) {
          iVar6 = 1;
        }
        xStack_d4 = CONCAT44(xStack_d4._4_4_,iVar6);
        xStack_c0 = xStack_d4;
        iStack_a8 = piVar21[0x23];
        iStack_a4 = piVar21[0x24];
        xStack_9e = *(xunknown1 *)((int8)piVar21 + 0x139);
        xStack_1c = 0x1000000010000;
        if (uStack_a0 < 5) {
          if (uStack_a0 != 0) {
            puVar13 = (uint2 *)(piVar21 + 0x2a);
            puVar10 = auStack_9c;
            do {
              *puVar10 = (uint4)*puVar13;
              puVar10[1] = (uint4)puVar13[1];
              puVar10[2] = (uint4)puVar13[2];
              puVar1 = puVar13 + 3;
              puVar13 = puVar13 + 8;
              puVar10[3] = (uint4)*puVar1;
              puVar10 = puVar10 + 4;
            } while ((uint2 *)(piVar21 + (uint8)(uint1)(uStack_a0 - 1) * 4 + 0x2e) != puVar13);
          }
        }
        else {
          pxVar8[0x1d6] = 0xd;
          pxVar3 = pxRam000000011d672ba8;
          if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
               (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
              iVar6 = *piVar21;
              if (iVar6 == 0) {
                xVar9 = xRam000000011d672ae8;
              }
              else if (iVar6 == 1) {
                xVar9 = xRam000000011d672ae0;
              }
              else if (iVar6 == 2) {
                xVar9 = xRam000000011d672af0;
              }
              else if (iVar6 == 3) {
                xVar9 = xRam000000011d672af8;
              }
              else if (iVar6 == 4) {
                xVar9 = xRam000000011d672b00;
              }
              else if (iVar6 == 5) {
                xVar9 = xRam000000011d672b08;
              }
              else if (iVar6 == 6) {
                xVar9 = xRam000000011d672b10;
              }
              else if (iVar6 == 7) {
                xVar9 = xRam000000011d672b18;
              }
              else if (iVar6 == 8) {
                xVar9 = xRam000000011d672b20;
              }
              else if (iVar6 == 9) {
                xVar9 = xRam000000011d672b28;
              }
              else if (iVar6 == 10) {
                xVar9 = xRam000000011d672b30;
              }
              else if (iVar6 == 0xb) {
                xVar9 = xRam000000011d672b38;
              }
              else if (iVar6 == 0xc) {
                xVar9 = xRam000000011d672b40;
              }
              else if (iVar6 == 0xd) {
                xVar9 = xRam000000011d672b48;
              }
              else if (iVar6 == 0xe) {
                xVar9 = xRam000000011d672b50;
              }
              else if (iVar6 == 0xf) {
                xVar9 = xRam000000011d672b58;
              }
              else if (iVar6 == 0x10) {
                xVar9 = xRam000000011d672b60;
              }
              else if (iVar6 == 0x11) {
                xVar9 = xRam000000011d672b68;
              }
              else if (iVar6 == 0x12) {
                xVar9 = xRam000000011d672b70;
              }
              else if (iVar6 == 0x13) {
                xVar9 = xRam000000011d672b78;
              }
              else if (iVar6 == 0x14) {
                xVar9 = xRam000000011d672b80;
              }
              else if (iVar6 == 0x15) {
                xVar9 = xRam000000011d672b88;
              }
              else if (iVar6 == 0x16) {
                xVar9 = xRam000000011d672b90;
              }
              else {
                xVar9 = xRam000000011d672ba0;
                if (iVar6 != 0x17) {
                  xVar9 = xRam000000011d672b98;
                }
              }
              (*pcVar12)(xRam000000011d672bf8,CONCAT44(xStack_f4,xStack_f8),xRam000000011d672bc0,0x3ef,xVar9,
                         (char)piVar21[0x4e]);
            }
            *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
          }
          iVar6 = *piVar21;
          if (iVar6 == 0) {
            xVar9 = xRam000000011d672ae8;
          }
          else if (iVar6 == 1) {
            xVar9 = xRam000000011d672ae0;
          }
          else if (iVar6 == 2) {
            xVar9 = xRam000000011d672af0;
          }
          else if (iVar6 == 3) {
            xVar9 = xRam000000011d672af8;
          }
          else if (iVar6 == 4) {
            xVar9 = xRam000000011d672b00;
          }
          else if (iVar6 == 5) {
            xVar9 = xRam000000011d672b08;
          }
          else if (iVar6 == 6) {
            xVar9 = xRam000000011d672b10;
          }
          else if (iVar6 == 7) {
            xVar9 = xRam000000011d672b18;
          }
          else if (iVar6 == 8) {
            xVar9 = xRam000000011d672b20;
          }
          else if (iVar6 == 9) {
            xVar9 = xRam000000011d672b28;
          }
          else if (iVar6 == 10) {
            xVar9 = xRam000000011d672b30;
          }
          else if (iVar6 == 0xb) {
            xVar9 = xRam000000011d672b38;
          }
          else if (iVar6 == 0xc) {
            xVar9 = xRam000000011d672b40;
          }
          else if (iVar6 == 0xd) {
            xVar9 = xRam000000011d672b48;
          }
          else if (iVar6 == 0xe) {
            xVar9 = xRam000000011d672b50;
          }
          else if (iVar6 == 0xf) {
            xVar9 = xRam000000011d672b58;
          }
          else if (iVar6 == 0x10) {
            xVar9 = xRam000000011d672b60;
          }
          else if (iVar6 == 0x11) {
            xVar9 = xRam000000011d672b68;
          }
          else if (iVar6 == 0x12) {
            xVar9 = xRam000000011d672b70;
          }
          else if (iVar6 == 0x13) {
            xVar9 = xRam000000011d672b78;
          }
          else if (iVar6 == 0x14) {
            xVar9 = xRam000000011d672b80;
          }
          else if (iVar6 == 0x15) {
            xVar9 = xRam000000011d672b88;
          }
          else if (iVar6 == 0x16) {
            xVar9 = xRam000000011d672b90;
          }
          else {
            xVar9 = xRam000000011d672ba0;
            if (iVar6 != 0x17) {
              xVar9 = xRam000000011d672b98;
            }
          }
          func_0x00011ca37134(0,xRam000000011d672be0,0x3ef,xRam000000011d672c00,xVar9,(char)piVar21[0x4e]);
        }
        (**(code **)(iVar24 + 0x1ae8))(*(xunknown8 *)(iVar24 + 0x1ae0),&xStack_ec);
        uVar5 = *param_3;
      }
    }
    if ((uVar5 >> 0xf & 1) != 0) {
      xVar9 = func_0x00011d7427f0(0);
      uVar5 = (uint4)xVar9 & 0xff;
      if (uVar5 < 4) {
        xVar7 = func_0x00011d7076d0(xVar9,0,0,pxVar8,&xStack_ec);
        pxVar8[0x1d6] = xVar7;
        uVar5 = *param_3;
      }
      else {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
               (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d672c18,xStack_f8,xRam000000011d672bc0,0x401,0,uVar5);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x401,xRam000000011d672c20,0,uVar5);
        uVar5 = *param_3;
      }
    }
    if ((uVar5 >> 0x10 & 1) != 0) {
      xVar9 = func_0x00011d7427f0(1);
      uVar5 = (uint4)xVar9 & 0xff;
      if (uVar5 < 4) {
        xVar7 = func_0x00011d7076d0(xVar9,0,1,pxVar8,&xStack_ec);
        pxVar8[0x1d6] = xVar7;
        uVar5 = *param_3;
      }
      else {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0))
             )) {
            (*pcVar12)(xRam000000011d672c18,xStack_f8,xRam000000011d672bc0,0x40b,1,uVar5);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x40b,xRam000000011d672c20,1,uVar5);
        uVar5 = *param_3;
      }
    }
    if ((uVar5 >> 0x11 & 1) != 0) {
      xVar9 = func_0x00011d7427f0(2);
      uVar5 = (uint4)xVar9 & 0xff;
      if (uVar5 < 4) {
        xVar7 = func_0x00011d7076d0(xVar9,0,2,pxVar8,&xStack_ec);
        pxVar8[0x1d6] = xVar7;
        uVar5 = *param_3;
      }
      else {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0))
             )) {
            (*pcVar12)(xRam000000011d672c18,xStack_f8,xRam000000011d672bc0,0x415,2,uVar5);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x415,xRam000000011d672c20,2,uVar5);
        uVar5 = *param_3;
      }
    }
    if ((uVar5 >> 0x12 & 1) != 0) {
      xVar9 = func_0x00011d7427f0(3);
      uVar5 = (uint4)xVar9 & 0xff;
      if (uVar5 < 4) {
        xVar7 = func_0x00011d7076d0(xVar9,0,3,pxVar8,&xStack_ec);
        pxVar8[0x1d6] = xVar7;
        uVar5 = *param_3;
      }
      else {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
               (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
             (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
            (*pcVar12)(xRam000000011d672c18,xStack_f8,xRam000000011d672bc0,0x41f,3,uVar5);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x41f,xRam000000011d672c20,3,uVar5);
        uVar5 = *param_3;
      }
    }
    if ((uVar5 >> 0x13 & 1) != 0) {
      xVar9 = func_0x00011d7427f0(4);
      uVar5 = (uint4)xVar9 & 0xff;
      if (uVar5 < 4) {
        xVar7 = func_0x00011d7076d0(xVar9,0,4,pxVar8,&xStack_ec);
        pxVar8[0x1d6] = xVar7;
      }
      else {
        pxVar8[0x1d6] = 0xd;
        pxVar3 = pxRam000000011d672ba8;
        if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0))
             )) {
            (*pcVar12)(xRam000000011d672c18,xStack_f8,xRam000000011d672bc0,0x429,4,uVar5);
          }
          *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d672be0,0x429,xRam000000011d672c20,4,uVar5);
      }
    }
  }
  pxVar3 = pxRam000000011d672ba8;
  if ((1 < *(uint1 *)(pxVar8 + 6)) || (param_2 >> 0xf == 0)) {
    *param_6 = 0;
    func_0x00011d66b210(param_1,param_2,1);
    *pcRam000000011d672c40 = '\0';
    return;
  }
  uVar26 = (uint8)(uint4)(uint2)(param_1 - 4);
  if (*(char *)((int8)pxVar8 + 0x41a) != '\0') {
    if (((((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d672bb0 >> 0xc & 1) != 0)
         ) && (*(int2 *)*pxRam000000011d672c28 != 0)) && (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) {
      if (((*(uint2 *)*pxVar3 >> 1 & 1) != 0) && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
        (*pcVar12)(xRam000000011d672c38,xStack_f8,xRam000000011d672c30,0x66a,param_1,param_2);
      }
      iVar2 = *(int2 *)*pxRam000000011d672c28;
      if (iVar2 != -1) {
        *(int2 *)*pxRam000000011d672c28 = iVar2 + -1;
      }
    }
    if (*pcRam000000011d672c40 != '\0') {
      xVar4 = func_0x00011d4ec770(param_1);
      puVar10 = (uint4 *)func_0x00011d4ec7a0();
      pxVar3 = pxRam000000011d672ba8;
      if (puVar10 != (uint4 *)0x0) {
        uVar5 = 0;
        uVar16 = 0;
        uVar15 = 0;
        uVar17 = *puVar10;
        if (1 < uVar17 - 0x16) {
          iVar24 = (int8)(int4)(uint4)(uint2)(param_1 - 4);
          do {
            if (uVar17 == 0xe) {
              if ((puVar10 == (uint4 *)0x0) || (*(int8 *)(puVar10 + 10) == 0)) {
                if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                  if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                       (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0))
                     && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
                    (*pcVar12)(xRam000000011d672c60,xStack_f8,xRam000000011d672c98,0x706);
                  }
                  *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
                }
                func_0x00011ca37134(0,xRam000000011d672be0,0x706,xRam000000011d672c68);
              }
              else {
                iVar18 = iRam000000011d672ca0 + iVar24 * 0x2d0;
                if (((*(int8 *)(iVar18 + 0x30) == *(int8 *)(puVar10 + 0xc)) &&
                    (*(int8 *)(iVar18 + 0x38) == *(int8 *)(puVar10 + 0xe))) &&
                   (*(int4 *)(iRam000000011d672ca8 + iVar24 * 0x200 + 0x130) ==
                    *(int4 *)(*(int8 *)(puVar10 + 10) + 0x130))) goto code_r0x00011d671268;
              }
code_r0x00011d6710f8:
              pxVar3 = pxRam000000011d672ba8;
              if (((((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) &&
                   ((*(uint2 *)*pxRam000000011d672bb0 >> 0xc & 1) != 0)) && (*(int2 *)*pxRam000000011d672c28 != 0)) &&
                 (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) {
                if (((*(uint2 *)*pxVar3 >> 1 & 1) != 0) &&
                   (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
                  uVar5 = *puVar10;
                  if (uVar5 == 0) {
                    xVar9 = xRam000000011d672ae8;
                  }
                  else if (uVar5 == 1) {
                    xVar9 = xRam000000011d672ae0;
                  }
                  else if (uVar5 == 2) {
                    xVar9 = xRam000000011d672af0;
                  }
                  else if (uVar5 == 3) {
                    xVar9 = xRam000000011d672af8;
                  }
                  else if (uVar5 == 4) {
                    xVar9 = xRam000000011d672b00;
                  }
                  else if (uVar5 == 5) {
                    xVar9 = xRam000000011d672b08;
                  }
                  else if (uVar5 == 6) {
                    xVar9 = xRam000000011d672b10;
                  }
                  else if (uVar5 == 7) {
                    xVar9 = xRam000000011d672b18;
                  }
                  else if (uVar5 == 8) {
                    xVar9 = xRam000000011d672b20;
                  }
                  else if (uVar5 == 9) {
                    xVar9 = xRam000000011d672b28;
                  }
                  else if (uVar5 == 10) {
                    xVar9 = xRam000000011d672b30;
                  }
                  else if (uVar5 == 0xb) {
                    xVar9 = xRam000000011d672b38;
                  }
                  else if (uVar5 == 0xc) {
                    xVar9 = xRam000000011d672b40;
                  }
                  else if (uVar5 == 0xd) {
                    xVar9 = xRam000000011d672b48;
                  }
                  else if (uVar5 == 0xe) {
                    xVar9 = xRam000000011d672b50;
                  }
                  else if (uVar5 == 0xf) {
                    xVar9 = xRam000000011d672b58;
                  }
                  else if (uVar5 == 0x10) {
                    xVar9 = xRam000000011d672b60;
                  }
                  else if (uVar5 == 0x11) {
                    xVar9 = xRam000000011d672b68;
                  }
                  else if (uVar5 == 0x12) {
                    xVar9 = xRam000000011d672b70;
                  }
                  else if (uVar5 == 0x13) {
                    xVar9 = xRam000000011d672b78;
                  }
                  else if (uVar5 == 0x14) {
                    xVar9 = xRam000000011d672b80;
                  }
                  else if (uVar5 == 0x15) {
                    xVar9 = xRam000000011d672b88;
                  }
                  else if (uVar5 == 0x16) {
                    xVar9 = xRam000000011d672b90;
                  }
                  else {
                    xVar9 = xRam000000011d672ba0;
                    if (uVar5 != 0x17) {
                      xVar9 = xRam000000011d672b98;
                    }
                  }
                  (*pcVar12)(xRam000000011d672cf0,CONCAT44(xStack_f4,xStack_f8),xRam000000011d672c30,0x6a1,0,xVar9);
                }
                iVar2 = *(int2 *)*pxRam000000011d672c28;
                if (iVar2 != -1) {
                  *(int2 *)*pxRam000000011d672c28 = iVar2 + -1;
                }
              }
              goto code_r0x00011d67036c;
            }
            if (0xe < uVar17) {
              if (uVar17 < 0x11) {
                if ((puVar10 == (uint4 *)0x0) || (iVar18 = *(int8 *)(puVar10 + 10), iVar18 == 0)) {
                  if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                        (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
                       (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                        (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
                      (*pcVar12)(xRam000000011d672c60,xStack_f8,xRam000000011d672cb0,0x728);
                    }
                    *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
                  }
                  func_0x00011ca37134(0,xRam000000011d672be0,0x728,xRam000000011d672c68);
                }
                else {
                  iVar19 = iRam000000011d672cb8 + iVar24 * 0xb40 + (int8)(int4)uVar16 * 0x2d0;
                  if ((((*(int8 *)(iVar19 + 0x30) == *(int8 *)(puVar10 + 0xc)) &&
                       (*(int8 *)(iVar19 + 0x38) == *(int8 *)(puVar10 + 0xe))) &&
                      (iVar19 = iRam000000011d672cc0 + (iVar24 * 4 + (int8)(int4)uVar16) * 0x40,
                      *(char *)(iVar19 + 0x14) == *(char *)(iVar18 + 0x14))) &&
                     (*(char *)(iVar19 + 0x38) == *(char *)(iVar18 + 0x38))) {
                    uVar16 = uVar16 + 1 & 0xff;
                    goto code_r0x00011d671268;
                  }
                }
              }
              else {
                if (0x15 < uVar17) goto code_r0x00011d671618;
                if ((puVar10 == (uint4 *)0x0) || (iVar18 = *(int8 *)(puVar10 + 10), iVar18 == 0)) {
                  if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                         (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)
                        ) && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
                      (*pcVar12)(xRam000000011d672c60,xStack_f8,xRam000000011d672cc8,0x74b);
                    }
                    *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
                  }
                  func_0x00011ca37134(0,xRam000000011d672be0,0x74b,xRam000000011d672c68);
                }
                else {
                  iVar14 = (int8)(int4)uVar5;
                  iVar19 = iRam000000011d672cd0 + iVar24 * 0xb40 + iVar14 * 0x2d0;
                  if (((*(int8 *)(iVar19 + 0x30) == *(int8 *)(puVar10 + 0xc)) &&
                      (*(int8 *)(iVar19 + 0x38) == *(int8 *)(puVar10 + 0xe))) &&
                     ((((iVar19 = iRam000000011d672cd8 + iVar24 * 0x1180 + iVar14 * 0x460,
                        *(int8 *)(iVar19 + 0x448) == *(int8 *)(iVar18 + 0x448) &&
                        ((*(int8 *)(iVar19 + 0x450) == *(int8 *)(iVar18 + 0x450) &&
                         (iVar19 = iRam000000011d672cd8 + iVar24 * 0x1180 + iVar14 * 0x460,
                         *(int4 *)(iVar19 + 0x458) == *(int4 *)(iVar18 + 0x458))))) &&
                       (*(int4 *)(iVar19 + 0x78) == *(int4 *)(iVar18 + 0x78))) &&
                      (((*(int4 *)(iVar19 + 0x20) == *(int4 *)(iVar18 + 0x20) &&
                        (*(int4 *)(iVar19 + 0x14) == *(int4 *)(iVar18 + 0x14))) &&
                       (*(int4 *)(iVar19 + 0x40) == *(int4 *)(iVar18 + 0x40))))))) {
                    uVar5 = uVar5 + 1 & 0xff;
                    goto code_r0x00011d671268;
                  }
                }
              }
              goto code_r0x00011d6710f8;
            }
            if (uVar17 != 1) {
              if ((uVar17 != 0) && (10 < uVar17)) {
                if ((puVar10 == (uint4 *)0x0) || (iVar18 = *(int8 *)(puVar10 + 10), iVar18 == 0)) {
                  if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                        (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
                       (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                        (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
                      (*pcVar12)(xRam000000011d672c60,xStack_f8,xRam000000011d672c80,0x6de);
                    }
                    *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
                  }
                  func_0x00011ca37134(0,xRam000000011d672be0,0x6de,xRam000000011d672c68);
                }
                else {
                  iVar19 = iRam000000011d672c88 + iVar24 * 0x2d0;
                  if ((((((*(char *)(iVar19 + 0xc) == (char)puVar10[3]) &&
                         (*(int8 *)(iVar19 + 0x30) == *(int8 *)(puVar10 + 0xc))) &&
                        (*(int8 *)(iVar19 + 0x38) == *(int8 *)(puVar10 + 0xe))) &&
                       ((iVar19 = iRam000000011d672c90 + iVar24 * 0x98,
                        (*(uint4 *)(iVar19 + 0x20) & 0xffffff) == (*(uint4 *)(iVar18 + 0x20) & 0xffffff) &&
                        (*(int4 *)(iVar19 + 0x2c) == *(int4 *)(iVar18 + 0x2c))))) &&
                      (*(int8 *)(iVar19 + 0x30) == *(int8 *)(iVar18 + 0x30))) &&
                     (*(int4 *)(iVar19 + 0x38) == *(int4 *)(iVar18 + 0x38))) goto code_r0x00011d671268;
                }
                goto code_r0x00011d6710f8;
              }
code_r0x00011d671618:
              if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                    (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
                   (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                    (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
                  uVar5 = *puVar10;
                  if (uVar5 == 0) {
                    xVar9 = xRam000000011d672ae8;
                  }
                  else if (uVar5 == 1) {
                    xVar9 = xRam000000011d672ae0;
                  }
                  else if (uVar5 == 2) {
                    xVar9 = xRam000000011d672af0;
                  }
                  else if (uVar5 == 3) {
                    xVar9 = xRam000000011d672af8;
                  }
                  else if (uVar5 == 4) {
                    xVar9 = xRam000000011d672b00;
                  }
                  else if (uVar5 == 5) {
                    xVar9 = xRam000000011d672b08;
                  }
                  else if (uVar5 == 6) {
                    xVar9 = xRam000000011d672b10;
                  }
                  else if (uVar5 == 7) {
                    xVar9 = xRam000000011d672b18;
                  }
                  else if (uVar5 == 8) {
                    xVar9 = xRam000000011d672b20;
                  }
                  else if (uVar5 == 9) {
                    xVar9 = xRam000000011d672b28;
                  }
                  else if (uVar5 == 10) {
                    xVar9 = xRam000000011d672b30;
                  }
                  else if (uVar5 == 0xb) {
                    xVar9 = xRam000000011d672b38;
                  }
                  else if (uVar5 == 0xc) {
                    xVar9 = xRam000000011d672b40;
                  }
                  else if (uVar5 == 0xd) {
                    xVar9 = xRam000000011d672b48;
                  }
                  else if (uVar5 == 0xe) {
                    xVar9 = xRam000000011d672b50;
                  }
                  else if (uVar5 == 0xf) {
                    xVar9 = xRam000000011d672b58;
                  }
                  else if (uVar5 == 0x10) {
                    xVar9 = xRam000000011d672b60;
                  }
                  else if (uVar5 == 0x11) {
                    xVar9 = xRam000000011d672b68;
                  }
                  else if (uVar5 == 0x12) {
                    xVar9 = xRam000000011d672b70;
                  }
                  else if (uVar5 == 0x13) {
                    xVar9 = xRam000000011d672b78;
                  }
                  else if (uVar5 == 0x14) {
                    xVar9 = xRam000000011d672b80;
                  }
                  else if (uVar5 == 0x15) {
                    xVar9 = xRam000000011d672b88;
                  }
                  else if (uVar5 == 0x16) {
                    xVar9 = xRam000000011d672b90;
                  }
                  else {
                    xVar9 = xRam000000011d672ba0;
                    if (uVar5 != 0x17) {
                      xVar9 = xRam000000011d672b98;
                    }
                  }
                  (*pcVar12)(xRam000000011d672ce0,CONCAT44(xStack_f4,xStack_f8),xRam000000011d672c30,0x69b,xVar9);
                }
                *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
              }
              uVar5 = *puVar10;
              if (uVar5 == 0) {
                xVar9 = xRam000000011d672ae8;
              }
              else if (uVar5 == 1) {
                xVar9 = xRam000000011d672ae0;
              }
              else if (uVar5 == 2) {
                xVar9 = xRam000000011d672af0;
              }
              else if (uVar5 == 3) {
                xVar9 = xRam000000011d672af8;
              }
              else if (uVar5 == 4) {
                xVar9 = xRam000000011d672b00;
              }
              else if (uVar5 == 5) {
                xVar9 = xRam000000011d672b08;
              }
              else if (uVar5 == 6) {
                xVar9 = xRam000000011d672b10;
              }
              else if (uVar5 == 7) {
                xVar9 = xRam000000011d672b18;
              }
              else if (uVar5 == 8) {
                xVar9 = xRam000000011d672b20;
              }
              else if (uVar5 == 9) {
                xVar9 = xRam000000011d672b28;
              }
              else if (uVar5 == 10) {
                xVar9 = xRam000000011d672b30;
              }
              else if (uVar5 == 0xb) {
                xVar9 = xRam000000011d672b38;
              }
              else if (uVar5 == 0xc) {
                xVar9 = xRam000000011d672b40;
              }
              else if (uVar5 == 0xd) {
                xVar9 = xRam000000011d672b48;
              }
              else if (uVar5 == 0xe) {
                xVar9 = xRam000000011d672b50;
              }
              else if (uVar5 == 0xf) {
                xVar9 = xRam000000011d672b58;
              }
              else if (uVar5 == 0x10) {
                xVar9 = xRam000000011d672b60;
              }
              else if (uVar5 == 0x11) {
                xVar9 = xRam000000011d672b68;
              }
              else if (uVar5 == 0x12) {
                xVar9 = xRam000000011d672b70;
              }
              else if (uVar5 == 0x13) {
                xVar9 = xRam000000011d672b78;
              }
              else if (uVar5 == 0x14) {
                xVar9 = xRam000000011d672b80;
              }
              else if (uVar5 == 0x15) {
                xVar9 = xRam000000011d672b88;
              }
              else if (uVar5 == 0x16) {
                xVar9 = xRam000000011d672b90;
              }
              else {
                xVar9 = xRam000000011d672ba0;
                if (uVar5 != 0x17) {
                  xVar9 = xRam000000011d672b98;
                }
              }
              func_0x00011ca37134(0,xRam000000011d672be0,0x69b,xRam000000011d672ce8,xVar9);
              goto code_r0x00011d67036c;
            }
            if ((puVar10 == (uint4 *)0x0) || (piVar21 = *(int4 **)(puVar10 + 10), piVar21 == (int4 *)0x0)) {
              if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                     (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
                   (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
                  (*pcVar12)(xRam000000011d672c60,xStack_f8,xRam000000011d672c58,0x6b6);
                }
                *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
              }
              func_0x00011ca37134(0,xRam000000011d672be0,0x6b6,xRam000000011d672c68);
              goto code_r0x00011d6710f8;
            }
            iVar19 = (int8)(int4)uVar15;
            iVar18 = iRam000000011d672c70 + iVar24 * 0x1680 + iVar19 * 0x2d0;
            if (((((*(char *)(iVar18 + 0xc) != (char)puVar10[3]) ||
                  (*(int8 *)(iVar18 + 0x30) != *(int8 *)(puVar10 + 0xc))) ||
                 ((*(int8 *)(iVar18 + 0x38) != *(int8 *)(puVar10 + 0xe) ||
                  ((iVar18 = iVar24 * 0x4d3c0 + iVar19 * 0x9a78,
                   (*(uint8 *)(iRam000000011d672c78 + iVar18 + 0x20) & 0xffffffffff) !=
                   (*(uint8 *)(piVar21 + 8) & 0xffffffffff) || (*(int4 *)(iRam000000011d672c78 + iVar18) != *piVar21))
                  )))) || (iVar18 = iRam000000011d672c78 + iVar24 * 0x4d3c0 + iVar19 * 0x9a78,
                          *(int4 *)(iVar18 + 0x28) != piVar21[10])) || (*(int2 *)(iVar18 + 4) != (int2)piVar21[1]))
            goto code_r0x00011d6710f8;
            uVar15 = uVar15 + 1 & 0xff;
code_r0x00011d671268:
            puVar10 = puVar10 + 0xb4;
            uVar17 = *puVar10;
          } while (1 < uVar17 - 0x16);
        }
        if ((((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) &&
            ((*(uint2 *)*pxRam000000011d672bb0 >> 0xc & 1) != 0)) &&
           ((*(int2 *)*pxRam000000011d672c28 != 0 && (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)))) {
          if (((*(uint2 *)*pxVar3 >> 1 & 1) != 0) && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)
             ) {
            (*pcVar12)(xRam000000011d672cf8,xStack_f8,xRam000000011d672c30,0x6a6,1);
          }
          iVar2 = *(int2 *)*pxRam000000011d672c28;
          if (iVar2 != -1) {
            *(int2 *)*pxRam000000011d672c28 = iVar2 + -1;
          }
        }
        *param_6 = 1;
        func_0x00011d66b210(param_1,param_2,0);
        goto code_r0x00011d670380;
      }
      if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
            (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
           (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0))))
        {
          (*pcVar12)(xRam000000011d672c48,xStack_f8,xRam000000011d672c30,0x677,xVar4);
        }
        *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d672be0,0x677,xRam000000011d672c50,xVar4);
    }
  }
code_r0x00011d67036c:
  *param_6 = 0;
  func_0x00011d66b210(param_1,param_2,1);
code_r0x00011d670380:
  xVar4 = func_0x00011d4ec770(param_1);
  puVar10 = (uint4 *)func_0x00011d4ec7a0();
  pxVar3 = pxRam000000011d672ba8;
  if (puVar10 == (uint4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
           (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
         (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)) {
        (*pcVar12)(xRam000000011d672c48,xStack_f8,xRam000000011d672d00,0x4e3,xVar4);
      }
      *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d672be0,0x4e3,xRam000000011d672c50,xVar4);
  }
  else {
    uVar5 = *puVar10;
    if (1 < uVar5 - 0x16) {
      uVar25 = 0;
      uVar23 = 0;
      uVar22 = 0;
      iVar24 = uVar26 * 0x2d0 + iRam000000011d672ca0;
      iVar18 = uVar26 * 0x200 + iRam000000011d672ca8;
      iVar19 = uVar26 * 0x2d0 + iRam000000011d672c88;
      iVar14 = iRam000000011d672c90 + uVar26 * 0x98;
      do {
        pxVar3 = pxRam000000011d672ba8;
        if (uVar5 == 0xe) {
          xVar9 = 0x200;
          iVar11 = iVar24;
          iVar20 = iVar18;
        }
        else if (uVar5 < 0xf) {
          if (uVar5 == 1) {
            xVar9 = 0x38;
            iVar11 = uVar26 * 0x1680 + uVar22 * 0x2d0 + iRam000000011d672c70;
            iVar20 = uVar26 * 0x4d3c0 + uVar22 * 0x9a78 + iRam000000011d672c78;
            uVar22 = (uint8)((int4)uVar22 + 1U & 0xff);
          }
          else {
            if ((uVar5 == 0) || (uVar5 < 0xb)) {
code_r0x00011d670c08:
              if ((*(uint2 *)*pxRam000000011d672ba8 >> 0xc & 1) != 0) {
                if ((((*(uint2 *)*pxRam000000011d672bb8 >> 1 & 1) != 0) &&
                    (iVar6 = func_0x00011da31800(&xStack_f8), iVar6 == 0)) &&
                   (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                    (pcVar12 = (code *)func_0x00011ca368dc(), pcVar12 != (code *)0x0)))) {
                  uVar5 = *puVar10;
                  if (uVar5 == 0) {
                    xVar9 = xRam000000011d672ae8;
                  }
                  else if (uVar5 == 1) {
                    xVar9 = xRam000000011d672ae0;
                  }
                  else if (uVar5 == 2) {
                    xVar9 = xRam000000011d672af0;
                  }
                  else if (uVar5 == 3) {
                    xVar9 = xRam000000011d672af8;
                  }
                  else if (uVar5 == 4) {
                    xVar9 = xRam000000011d672b00;
                  }
                  else if (uVar5 == 5) {
                    xVar9 = xRam000000011d672b08;
                  }
                  else if (uVar5 == 6) {
                    xVar9 = xRam000000011d672b10;
                  }
                  else if (uVar5 == 7) {
                    xVar9 = xRam000000011d672b18;
                  }
                  else if (uVar5 == 8) {
                    xVar9 = xRam000000011d672b20;
                  }
                  else if (uVar5 == 9) {
                    xVar9 = xRam000000011d672b28;
                  }
                  else if (uVar5 == 10) {
                    xVar9 = xRam000000011d672b30;
                  }
                  else if (uVar5 == 0xb) {
                    xVar9 = xRam000000011d672b38;
                  }
                  else if (uVar5 == 0xc) {
                    xVar9 = xRam000000011d672b40;
                  }
                  else if (uVar5 == 0xd) {
                    xVar9 = xRam000000011d672b48;
                  }
                  else if (uVar5 == 0xe) {
                    xVar9 = xRam000000011d672b50;
                  }
                  else if (uVar5 == 0xf) {
                    xVar9 = xRam000000011d672b58;
                  }
                  else if (uVar5 == 0x10) {
                    xVar9 = xRam000000011d672b60;
                  }
                  else if (uVar5 == 0x11) {
                    xVar9 = xRam000000011d672b68;
                  }
                  else if (uVar5 == 0x12) {
                    xVar9 = xRam000000011d672b70;
                  }
                  else if (uVar5 == 0x13) {
                    xVar9 = xRam000000011d672b78;
                  }
                  else if (uVar5 == 0x14) {
                    xVar9 = xRam000000011d672b80;
                  }
                  else if (uVar5 == 0x15) {
                    xVar9 = xRam000000011d672b88;
                  }
                  else if (uVar5 == 0x16) {
                    xVar9 = xRam000000011d672b90;
                  }
                  else {
                    xVar9 = xRam000000011d672ba0;
                    if (uVar5 != 0x17) {
                      xVar9 = xRam000000011d672b98;
                    }
                  }
                  (*pcVar12)(xRam000000011d672ce0,CONCAT44(xStack_f4,xStack_f8),xRam000000011d672d00,0x515,xVar9);
                }
                *(int2 *)*pxRam000000011d672bd0 = *(int2 *)*pxRam000000011d672bd0 + 1;
              }
              uVar5 = *puVar10;
              if (uVar5 == 0) {
                xVar9 = xRam000000011d672ae8;
              }
              else if (uVar5 == 1) {
                xVar9 = xRam000000011d672ae0;
              }
              else if (uVar5 == 2) {
                xVar9 = xRam000000011d672af0;
              }
              else if (uVar5 == 3) {
                xVar9 = xRam000000011d672af8;
              }
              else if (uVar5 == 4) {
                xVar9 = xRam000000011d672b00;
              }
              else if (uVar5 == 5) {
                xVar9 = xRam000000011d672b08;
              }
              else if (uVar5 == 6) {
                xVar9 = xRam000000011d672b10;
              }
              else if (uVar5 == 7) {
                xVar9 = xRam000000011d672b18;
              }
              else if (uVar5 == 8) {
                xVar9 = xRam000000011d672b20;
              }
              else if (uVar5 == 9) {
                xVar9 = xRam000000011d672b28;
              }
              else if (uVar5 == 10) {
                xVar9 = xRam000000011d672b30;
              }
              else if (uVar5 == 0xb) {
                xVar9 = xRam000000011d672b38;
              }
              else if (uVar5 == 0xc) {
                xVar9 = xRam000000011d672b40;
              }
              else if (uVar5 == 0xd) {
                xVar9 = xRam000000011d672b48;
              }
              else if (uVar5 == 0xe) {
                xVar9 = xRam000000011d672b50;
              }
              else if (uVar5 == 0xf) {
                xVar9 = xRam000000011d672b58;
              }
              else if (uVar5 == 0x10) {
                xVar9 = xRam000000011d672b60;
              }
              else if (uVar5 == 0x11) {
                xVar9 = xRam000000011d672b68;
              }
              else if (uVar5 == 0x12) {
                xVar9 = xRam000000011d672b70;
              }
              else if (uVar5 == 0x13) {
                xVar9 = xRam000000011d672b78;
              }
              else if (uVar5 == 0x14) {
                xVar9 = xRam000000011d672b80;
              }
              else if (uVar5 == 0x15) {
                xVar9 = xRam000000011d672b88;
              }
              else if (uVar5 == 0x16) {
                xVar9 = xRam000000011d672b90;
              }
              else {
                xVar9 = xRam000000011d672ba0;
                if (uVar5 != 0x17) {
                  xVar9 = xRam000000011d672b98;
                }
              }
              func_0x00011ca37134(0,xRam000000011d672be0,0x515,xRam000000011d672ce8,xVar9);
              break;
            }
            xVar9 = 0x98;
            iVar11 = iVar19;
            iVar20 = iVar14;
          }
        }
        else if (uVar5 < 0x11) {
          iVar11 = uVar23 * 0x2d0;
          iVar20 = uVar23 + uVar26 * 4;
          uVar23 = (uint8)((int4)uVar23 + 1U & 0xff);
          xVar9 = 0x40;
          iVar11 = uVar26 * 0xb40 + iVar11 + iRam000000011d672cb8;
          iVar20 = iRam000000011d672cc0 + iVar20 * 0x40;
        }
        else {
          if (0x15 < uVar5) goto code_r0x00011d670c08;
          xVar9 = 0x460;
          iVar11 = uVar26 * 0xb40 + uVar25 * 0x2d0 + iRam000000011d672cd0;
          iVar20 = uVar26 * 0x1180 + uVar25 * 0x460 + iRam000000011d672cd8;
          uVar25 = (uint8)((int4)uVar25 + 1U & 0xff);
        }
        func_0x00011ca370a4(iVar11,puVar10,0x50);
        func_0x00011ca370a4(iVar20,*(xunknown8 *)(puVar10 + 10),xVar9);
        puVar10 = puVar10 + 0xb4;
        uVar5 = *puVar10;
      } while (1 < uVar5 - 0x16);
    }
  }
  *pcRam000000011d672c40 = '\x01';
  return;
}
