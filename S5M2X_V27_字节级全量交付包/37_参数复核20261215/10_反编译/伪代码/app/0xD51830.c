
xunknown8 F_D51830(int4 *param_1,xunknown8 *param_2)

{
  xunknown8 *pxVar1;
  int2 iVar2;
  xunknown8 *pxVar3;
  xunknown4 xVar4;
  int4 iVar5;
  uint4 uVar6;
  int4 iVar7;
  xunknown4 xVar8;
  xunknown4 *pxVar9;
  uint1 *puVar10;
  code *pcVar11;
  xunknown2 *pxVar12;
  xunknown8 xVar13;
  int8 iVar14;
  xunknown8 xStack_c8;
  xunknown8 xStack_c0;
  xunknown8 xStack_b8;
  xunknown8 xStack_b0;
  xunknown4 xStack_a8;
  xunknown4 xStack_a4;
  xunknown8 xStack_a0;
  xunknown8 xStack_98;
  xunknown8 xStack_90;
  xunknown8 xStack_88;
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
  xunknown8 *pxStack_10;
  xunknown8 xStack_8;
  
  pxVar1 = pxRam000000011d7881d0;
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
  pxStack_10 = (xunknown8 *)0x0;
  xStack_8 = 0;
  xStack_a0 = 0;
  xStack_98 = 0;
  xStack_90 = 0;
  xStack_88 = 0;
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_70 = 0;
  xStack_68 = 0;
  if ((((param_1 == (int4 *)0x0 || param_2 == (xunknown8 *)0x0) || (*(int8 *)(param_1 + 0xc) == 0)) ||
      (*(int8 *)(param_1 + 0x10) == 0)) ||
     (((*(int8 *)(param_1 + 4) == 0 && (param_1[6] != 0)) || ((*(int8 *)(param_1 + 8) == 0 && (param_1[10] != 0))))))
  {
    if ((*(uint2 *)*pxRam000000011d7881d0 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7881d8 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&xStack_a8), iVar5 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 &&
                (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)))) {
        (*pcVar11)(xRam000000011d7881f0,xStack_a8,xRam000000011d7881e8,0xac0,xRam000000011d7881e0);
      }
      *(int2 *)*pxRam000000011d7881f8 = *(int2 *)*pxRam000000011d7881f8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d788208,0xac0,xRam000000011d788200,xRam000000011d7881e0);
    xVar13 = 4;
  }
  else {
    if (((((*(uint2 *)*pxRam000000011d7881d0 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7881d8 >> 9 & 1) != 0))
        && (*(int2 *)*pxRam000000011d788210 != 0)) && (iVar5 = func_0x00011da31800(&xStack_a8), iVar5 == 0)) {
      if (((*(uint2 *)*pxVar1 >> 1 & 1) != 0) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), xVar4 = xStack_a8, pcVar11 != (code *)0x0)) {
        xVar8 = func_0x00011ca3782c();
        (*pcVar11)(xRam000000011d788218,xVar4,xVar8);
      }
      iVar2 = *(int2 *)*pxRam000000011d788210;
      if (iVar2 != -1) {
        *(int2 *)*pxRam000000011d788210 = iVar2 + -1;
      }
    }
    pxVar1 = pxRam000000011d7881d0;
    if (((char)param_1[0x12] == '\0') || (*(char *)((int8)param_1 + 0x49) == '\0')) {
      iVar5 = *param_1;
      if ((iVar5 < 0) || (iVar7 = param_1[1], iVar7 < 0)) {
        if ((*(uint2 *)*pxRam000000011d7881d0 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d7881d8 >> 1 & 1) != 0) &&
               (iVar5 = func_0x00011da31800(&xStack_a8), iVar5 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
             (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
            (*pcVar11)(xRam000000011d788238,xStack_a8,xRam000000011d7881e8,0xad0,xRam000000011d788220,*param_1,
                       param_1[1]);
          }
          *(int2 *)*pxRam000000011d7881f8 = *(int2 *)*pxRam000000011d7881f8 + 1;
          iVar5 = *param_1;
        }
        func_0x00011ca37134(0,xRam000000011d788208,0xad0,xRam000000011d788240,xRam000000011d788220,iVar5,param_1[1]);
        return 3;
      }
      func_0x00011ca3625c(param_2,0,0x900);
      pxVar12 = (xunknown2 *)((int8)&xStack_a0 + 4);
      iVar14 = *(int8 *)(param_1 + 0x10);
      pxVar9 = (xunknown4 *)(iVar14 + 4);
      do {
        *pxVar12 = (int2)*pxVar9;
        pxVar12[1] = (int2)pxVar9[1];
        pxVar12[2] = (int2)pxVar9[2];
        pxVar12[3] = (int2)pxVar9[3];
        pxVar9 = pxVar9 + 4;
        pxVar12 = pxVar12 + 8;
      } while ((xunknown4 *)(iVar14 + 0x44) != pxVar9);
      func_0x00011ca3789c(*(xunknown8 *)(param_1 + 4),&xStack_c8);
      func_0x00011ca3789c(*(xunknown8 *)(param_1 + 8),&xStack_c0);
      func_0x00011ca3789c(*(xunknown8 *)(param_1 + 0xc),&xStack_b8);
      xVar13 = xStack_8;
      puVar10 = *(uint1 **)(param_1 + 0x10);
      xStack_60 = CONCAT44(iVar7,iVar5);
      pxVar1 = param_2 + 0x10;
      xStack_58 = *(xunknown8 *)(puVar10 + 0x44);
      xStack_50 = *(xunknown8 *)(puVar10 + 0x4c);
      xStack_48 = CONCAT71(xStack_48._1_7_,puVar10[0x54]);
      xStack_48 = CONCAT44(param_1[2],(xunknown4)xStack_48);
      xStack_40 = xStack_c8;
      xStack_38 = CONCAT44(xStack_38._4_4_,param_1[6]);
      xStack_30 = xStack_c0;
      xStack_28 = CONCAT44(xStack_28._4_4_,param_1[10]);
      xStack_20 = xStack_b8;
      xStack_18 = CONCAT44(xStack_18._4_4_,param_1[0xe]);
      xStack_8._6_2_ = SUB82(xVar13,6);
      xStack_8._0_6_ = CONCAT15(*(xunknown1 *)((int8)param_1 + 0x49),CONCAT14((char)param_1[0x12],(uint4)*puVar10));
      pxStack_10 = &xStack_a0;
      iVar5 = func_0x00011d4089e0(&xStack_60,param_2,pxVar1,param_2 + 0x20);
      pxVar3 = pxRam000000011d7881d0;
      if (iVar5 != 0) {
        if (iVar5 != 8) {
          if ((*(uint2 *)*pxRam000000011d7881d0 & 0x1000) != 0) {
            if ((((*(uint2 *)*pxRam000000011d7881d8 >> 1 & 1) != 0) &&
                (iVar7 = func_0x00011da31800(&xStack_a8), iVar7 == 0)) &&
               (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)))) {
              if (iVar5 == 1) {
                xVar13 = xRam000000011d788168;
              }
              else if (iVar5 == 2) {
                xVar13 = xRam000000011d788160;
              }
              else if (iVar5 == 3) {
                xVar13 = xRam000000011d788170;
              }
              else if (iVar5 == 4) {
                xVar13 = xRam000000011d788178;
              }
              else if (iVar5 == 5) {
                xVar13 = xRam000000011d788180;
              }
              else if (iVar5 == 6) {
                xVar13 = xRam000000011d788188;
              }
              else if (iVar5 == 7) {
                xVar13 = xRam000000011d788190;
              }
              else if (iVar5 == 9) {
                xVar13 = xRam000000011d788198;
              }
              else if (iVar5 == 10) {
                xVar13 = xRam000000011d7881a0;
              }
              else if (iVar5 == 0x101) {
                xVar13 = xRam000000011d7881a8;
              }
              else if (iVar5 == 0x102) {
                xVar13 = xRam000000011d7881b0;
              }
              else if (iVar5 == 0x103) {
                xVar13 = xRam000000011d7881b8;
              }
              else {
                xVar13 = xRam000000011d7881c8;
                if (iVar5 != 0x104) {
                  xVar13 = xRam000000011d7881c0;
                }
              }
              (*pcVar11)(xRam000000011d788258,CONCAT44(xStack_a4,xStack_a8),xRam000000011d7881e8,0xb02,xVar13);
            }
            *(int2 *)*pxRam000000011d7881f8 = *(int2 *)*pxRam000000011d7881f8 + 1;
          }
          if (iVar5 == 1) {
            xVar13 = xRam000000011d788168;
          }
          else if (iVar5 == 2) {
            xVar13 = xRam000000011d788160;
          }
          else if (iVar5 == 3) {
            xVar13 = xRam000000011d788170;
          }
          else if (iVar5 == 4) {
            xVar13 = xRam000000011d788178;
          }
          else if (iVar5 == 5) {
            xVar13 = xRam000000011d788180;
          }
          else if (iVar5 == 6) {
            xVar13 = xRam000000011d788188;
          }
          else if (iVar5 == 7) {
            xVar13 = xRam000000011d788190;
          }
          else if (iVar5 == 9) {
            xVar13 = xRam000000011d788198;
          }
          else if (iVar5 == 10) {
            xVar13 = xRam000000011d7881a0;
          }
          else if (iVar5 == 0x101) {
            xVar13 = xRam000000011d7881a8;
          }
          else if (iVar5 == 0x102) {
            xVar13 = xRam000000011d7881b0;
          }
          else if (iVar5 == 0x103) {
            xVar13 = xRam000000011d7881b8;
          }
          else {
            xVar13 = xRam000000011d7881c8;
            if (iVar5 != 0x104) {
              xVar13 = xRam000000011d7881c0;
            }
          }
          func_0x00011ca37134(0,xRam000000011d788208,0xb02,xRam000000011d788260,xVar13);
          return 3;
        }
        if ((*(uint2 *)*pxRam000000011d7881d0 & 0x1000) != 0) {
          if ((((*(uint2 *)*pxRam000000011d7881d8 >> 1 & 1) != 0) &&
              (iVar5 = func_0x00011da31800(&xStack_a8), iVar5 == 0)) &&
             (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0))
             )) {
            (*pcVar11)(xRam000000011d788248,xStack_a8,xRam000000011d7881e8,0xaff);
          }
          *(int2 *)*pxRam000000011d7881f8 = *(int2 *)*pxRam000000011d7881f8 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d788208,0xaff,xRam000000011d788250);
      }
      do {
        func_0x00011ca3623c(*param_2,&xStack_b0);
        *param_2 = xStack_b0;
        func_0x00011ca3623c(param_2[2],&xStack_b0);
        param_2[2] = xStack_b0;
        param_2 = param_2 + 4;
      } while (pxVar1 != param_2);
      uVar6 = func_0x00011d5e6180(xStack_b8,param_1[0xe]);
      pxVar1 = pxRam000000011d7881d0;
      xVar13 = 0;
      if (2 < uVar6) {
        if ((*(uint2 *)*pxRam000000011d7881d0 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d7881d8 >> 1 & 1) != 0) &&
               (iVar5 = func_0x00011da31800(&xStack_a8), iVar5 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
             (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
            (*pcVar11)(xRam000000011d7881f0,xStack_a8,xRam000000011d7881e8,0xb15,xRam000000011d788268);
          }
          *(int2 *)*pxRam000000011d7881f8 = *(int2 *)*pxRam000000011d7881f8 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d788208,0xb15,xRam000000011d788200,xRam000000011d788268);
        xVar13 = 0xd;
      }
    }
    else {
      if ((*(uint2 *)*pxRam000000011d7881d0 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7881d8 >> 1 & 1) != 0) &&
            (iVar5 = func_0x00011da31800(&xStack_a8), iVar5 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0))))
        {
          (*pcVar11)(xRam000000011d788228,xStack_a8,xRam000000011d7881e8,0xac9,xRam000000011d788220);
        }
        *(int2 *)*pxRam000000011d7881f8 = *(int2 *)*pxRam000000011d7881f8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d788208,0xac9,xRam000000011d788230,xRam000000011d788220);
      xVar13 = 3;
    }
  }
  return xVar13;
}
