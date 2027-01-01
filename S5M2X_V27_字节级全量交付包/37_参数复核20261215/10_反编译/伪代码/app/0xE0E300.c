
xunknown8 F_E0E300(char param_1,int4 param_2,xunknown2 *param_3,xunknown1 *param_4,xunknown8 param_5,xunknown8 param_6
                  ,int8 param_7)

{
  uint4 uVar1;
  uint1 uVar2;
  xunknown8 *pxVar3;
  int4 iVar4;
  int4 iVar5;
  xunknown8 xVar6;
  int4 *piVar7;
  int8 iVar8;
  int4 *piVar9;
  code *pcVar10;
  uint8 uVar11;
  xunknown1 xStack_9;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  pxVar3 = pxRam000000011d844ac0;
  xStack_9 = 0;
  if (param_3 == (xunknown2 *)0x0) {
    if ((*(uint2 *)*pxRam000000011d844ac0 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d844ac8 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&xStack_8), iVar4 == 0)
           ) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
         (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d844ae0,xStack_8,xRam000000011d844ad8,0x713,param_2,xRam000000011d844ad0);
      }
      *(int2 *)*pxRam000000011d844ae8 = *(int2 *)*pxRam000000011d844ae8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d844af8,0x713,xRam000000011d844af0,param_2,xRam000000011d844ad0);
    return 0xd;
  }
  iVar4 = func_0x00011d4ec370(param_2,param_1);
  pxVar3 = pxRam000000011d844ac0;
  if (iVar4 != 0) {
    if ((*(uint2 *)*pxRam000000011d844ac0 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d844ac8 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0))
         && (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 && (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))
         ) {
        if (iVar4 == 1) {
          xVar6 = xRam000000011d844a50;
        }
        else if (iVar4 == 2) {
          xVar6 = xRam000000011d844a48;
        }
        else if (iVar4 == 3) {
          xVar6 = xRam000000011d844a58;
        }
        else if (iVar4 == 4) {
          xVar6 = xRam000000011d844a60;
        }
        else if (iVar4 == 5) {
          xVar6 = xRam000000011d844a68;
        }
        else if (iVar4 == 6) {
          xVar6 = xRam000000011d844a70;
        }
        else if (iVar4 == 7) {
          xVar6 = xRam000000011d844a78;
        }
        else if (iVar4 == 8) {
          xVar6 = xRam000000011d844a80;
        }
        else if (iVar4 == 9) {
          xVar6 = xRam000000011d844a88;
        }
        else if (iVar4 == 10) {
          xVar6 = xRam000000011d844a90;
        }
        else if (iVar4 == 0x101) {
          xVar6 = xRam000000011d844a98;
        }
        else if (iVar4 == 0x102) {
          xVar6 = xRam000000011d844aa0;
        }
        else if (iVar4 == 0x103) {
          xVar6 = xRam000000011d844aa8;
        }
        else {
          xVar6 = xRam000000011d844ab8;
          if (iVar4 != 0x104) {
            xVar6 = xRam000000011d844ab0;
          }
        }
        (*pcVar10)(xRam000000011d844b00,CONCAT44(xStack_4,xStack_8),xRam000000011d844ad8,0x71a,param_2,xVar6,
                   xRam000000011d844ad0);
      }
      *(int2 *)*pxRam000000011d844ae8 = *(int2 *)*pxRam000000011d844ae8 + 1;
    }
    if (iVar4 == 1) {
      xVar6 = xRam000000011d844a50;
    }
    else if (iVar4 == 2) {
      xVar6 = xRam000000011d844a48;
    }
    else if (iVar4 == 3) {
      xVar6 = xRam000000011d844a58;
    }
    else if (iVar4 == 4) {
      xVar6 = xRam000000011d844a60;
    }
    else if (iVar4 == 5) {
      xVar6 = xRam000000011d844a68;
    }
    else if (iVar4 == 6) {
      xVar6 = xRam000000011d844a70;
    }
    else if (iVar4 == 7) {
      xVar6 = xRam000000011d844a78;
    }
    else if (iVar4 == 8) {
      xVar6 = xRam000000011d844a80;
    }
    else if (iVar4 == 9) {
      xVar6 = xRam000000011d844a88;
    }
    else if (iVar4 == 10) {
      xVar6 = xRam000000011d844a90;
    }
    else if (iVar4 == 0x101) {
      xVar6 = xRam000000011d844a98;
    }
    else if (iVar4 == 0x102) {
      xVar6 = xRam000000011d844aa0;
    }
    else if (iVar4 == 0x103) {
      xVar6 = xRam000000011d844aa8;
    }
    else {
      xVar6 = xRam000000011d844ab8;
      if (iVar4 != 0x104) {
        xVar6 = xRam000000011d844ab0;
      }
    }
    func_0x00011ca37134(0,xRam000000011d844af8,0x71a,xRam000000011d844b08,param_2,xVar6,xRam000000011d844ad0);
    return 0xd;
  }
  if (param_2 - 0x24U < 0x27) {
    func_0x00011d4ec770(*param_3);
    piVar7 = (int4 *)func_0x00011d4ec7a0();
    if (param_2 - 0x33U < 0x15) {
      iVar8 = func_0x00011d742790();
    }
    else if (param_2 - 0x48U < 2) {
      iVar8 = func_0x00011d7427b0();
    }
    else {
      if (0xe < param_2 - 0x24U) {
        return 0xd;
      }
      iVar8 = func_0x00011d7427d0(0xd);
    }
    uVar11 = 0;
    iVar4 = *piVar7;
    pxVar3 = pxRam000000011d844ac0;
    while (pxRam000000011d844ac0 = pxVar3, 1 < iVar4 - 0x16U) {
      if (iVar4 - 0x11U < 5) {
        while (iVar4 = (int4)uVar11, *(char *)(param_7 + iVar4) == '\0') {
          uVar1 = iVar4 + 1U & 0xff;
          uVar11 = (uint8)uVar1;
          if (3 < uVar1) {
            if ((*(uint2 *)*pxVar3 >> 0xc & 1) != 0) {
              if ((((*(uint2 *)*pxRam000000011d844ac8 >> 1 & 1) != 0) &&
                  (iVar4 = func_0x00011da31800(&xStack_8), iVar4 == 0)) &&
                 (((*(uint2 *)*pxVar3 >> 1 & 1) != 0 &&
                  (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
                (*pcVar10)(xRam000000011d844b10,xStack_8,xRam000000011d844ad8,0x740,uVar1,xRam000000011d844ad0);
              }
              *(int2 *)*pxRam000000011d844ae8 = *(int2 *)*pxRam000000011d844ae8 + 1;
            }
            func_0x00011ca37134(0,xRam000000011d844af8,0x740,xRam000000011d844b18,uVar1,xRam000000011d844ad0);
            return 0xd;
          }
        }
        uVar2 = *(uint1 *)(iVar8 + uVar11);
        if (4 < uVar2) {
          if ((*(uint2 *)*pxVar3 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d844ac8 >> 1 & 1) != 0) &&
                 (iVar4 = func_0x00011da31800(&xStack_8), iVar4 == 0)) && ((*(uint2 *)*pxVar3 >> 1 & 1) != 0)) &&
               (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
              (*pcVar10)(xRam000000011d844b20,xStack_8,xRam000000011d844ad8,0x749,uVar11,(uint4)uVar2,
                         xRam000000011d844ad0);
            }
            *(int2 *)*pxRam000000011d844ae8 = *(int2 *)*pxRam000000011d844ae8 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d844af8,0x749,xRam000000011d844b28,uVar11,uVar2,xRam000000011d844ad0);
          return 0xd;
        }
        *piVar7 = uVar2 + 0x11;
        if (((param_2 - 0x33U < 0x15) &&
            (piVar9 = (int4 *)func_0x00011d4ec7a0(*(xunknown2 *)((int8)piVar7 + 0xe)), piVar9 != (int4 *)0x0)) &&
           (*piVar9 == 0xf)) {
          *(int2 *)((int8)piVar9 + (uint8)uVar2 * 2 + 0x16) = (int2)piVar7[1];
        }
        uVar11 = (uint8)(iVar4 + 1U & 0xff);
      }
      piVar7 = piVar7 + 0xb4;
      pxVar3 = pxRam000000011d844ac0;
      iVar4 = *piVar7;
    }
  }
  xVar6 = 0;
  if (param_1 == '\0') {
    func_0x00011d848930(*param_3,param_5,param_6);
    func_0x00011d743e20(param_5,param_6);
    xVar6 = func_0x00011d8408a0(*param_3,&xStack_9);
    if (param_4 != (xunknown1 *)0x0) {
      *param_4 = xStack_9;
    }
  }
  return xVar6;
}
