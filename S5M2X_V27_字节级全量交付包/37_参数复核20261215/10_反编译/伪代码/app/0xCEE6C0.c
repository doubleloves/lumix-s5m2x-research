
xunknown8 F_CEE6C0(char param_1,uint2 param_2,int8 param_3,uint4 *param_4,uint4 *param_5,uint4 param_6,char param_7)

{
  xunknown8 *pxVar1;
  uint4 uVar2;
  int4 iVar3;
  code *pcVar4;
  xunknown8 xVar5;
  xunknown8 xVar6;
  xunknown8 xVar7;
  xunknown8 xVar8;
  uint4 uVar9;
  uint4 uVar10;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  pxVar1 = pxRam000000011d724de0;
  uVar2 = *(uint4 *)(param_3 + 8);
  if (1 < param_2) {
    uVar9 = *(uint4 *)(param_3 + 0x10);
    if (uVar2 <= uVar9) {
      if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) &&
             (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
           (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          xVar8 = xRam000000011d724dc0;
          if (param_1 != '\0') {
            xVar8 = xRam000000011d724dc8;
          }
          (*pcVar4)(xRam000000011d724df8,xStack_8,xRam000000011d724df0,0x43c,xVar8,*(xunknown4 *)(param_3 + 0x10),
                    *(xunknown4 *)(param_3 + 8));
        }
        *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
        uVar2 = *(uint4 *)(param_3 + 8);
        uVar9 = *(uint4 *)(param_3 + 0x10);
      }
      xVar8 = xRam000000011d724dc0;
      if (param_1 != '\0') {
        xVar8 = xRam000000011d724dc8;
      }
      xVar5 = 0x43c;
      xVar7 = xRam000000011d724e08;
      goto code_r0x00011d724810;
    }
    if ((param_2 != 2) && (uVar9 = *(uint4 *)(param_3 + 0x14), uVar2 <= uVar9)) {
      if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) &&
            (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)))) {
          xVar8 = xRam000000011d724dc0;
          if (param_1 != '\0') {
            xVar8 = xRam000000011d724dc8;
          }
          (*pcVar4)(xRam000000011d724e18,xStack_8,xRam000000011d724df0,0x442,xVar8,*(xunknown4 *)(param_3 + 0x14),
                    *(xunknown4 *)(param_3 + 8));
        }
        *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
        uVar2 = *(uint4 *)(param_3 + 8);
        uVar9 = *(uint4 *)(param_3 + 0x14);
      }
      xVar8 = xRam000000011d724dc0;
      if (param_1 != '\0') {
        xVar8 = xRam000000011d724dc8;
      }
      xVar5 = 0x442;
      xVar7 = xRam000000011d724e20;
      goto code_r0x00011d724810;
    }
  }
  if (uVar2 < 0x41) {
    uVar9 = *(uint4 *)(param_3 + 0xc);
    if (uVar9 <= param_6) {
      uVar10 = *param_4;
      if (uVar10 == uVar2) {
        uVar10 = *param_5;
        if (uVar9 == uVar10) {
          if (param_7 != '\0') {
            return 0;
          }
          if ((uVar9 & 1 < param_2) == 0) {
            return 0;
          }
          if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) &&
                 (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
               (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
              xVar8 = xRam000000011d724dc0;
              if (param_1 != '\0') {
                xVar8 = xRam000000011d724dc8;
              }
              (*pcVar4)(xRam000000011d724e68,xStack_8,xRam000000011d724df0,0x458,xVar8,*(xunknown4 *)(param_3 + 0xc),
                        *(xunknown4 *)(param_3 + 0x10));
            }
            *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
            uVar10 = *(uint4 *)(param_3 + 0xc);
          }
          xVar8 = xRam000000011d724dc0;
          if (param_1 != '\0') {
            xVar8 = xRam000000011d724dc8;
          }
          xVar5 = 0x458;
          xVar7 = xRam000000011d724e70;
          uVar9 = uVar10;
          uVar2 = *(uint4 *)(param_3 + 0x10);
          goto code_r0x00011d724810;
        }
        if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) &&
              (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) &&
             (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0))))
          {
            if (param_1 == '\0') {
              xVar8 = xRam000000011d724dc0;
              xVar7 = xRam000000011d724dd0;
            }
            else {
              xVar8 = xRam000000011d724dc8;
              xVar7 = xRam000000011d724dd8;
            }
            (*pcVar4)(xRam000000011d724e58,CONCAT44(xStack_4,xStack_8),xRam000000011d724df0,0x453,xVar8,
                      *(xunknown4 *)(param_3 + 0xc),xVar7,*param_5);
          }
          *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
          uVar9 = *(uint4 *)(param_3 + 0xc);
          uVar10 = *param_5;
        }
        if (param_1 == '\0') {
          xVar8 = xRam000000011d724dc0;
          xVar7 = xRam000000011d724dd0;
        }
        else {
          xVar8 = xRam000000011d724dc8;
          xVar7 = xRam000000011d724dd8;
        }
        xVar6 = 0x453;
        xVar5 = xRam000000011d724e60;
        uVar2 = uVar9;
      }
      else {
        if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) &&
              (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) &&
             (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0))))
          {
            if (param_1 == '\0') {
              xVar8 = xRam000000011d724dc0;
              xVar7 = xRam000000011d724dd0;
            }
            else {
              xVar8 = xRam000000011d724dc8;
              xVar7 = xRam000000011d724dd8;
            }
            (*pcVar4)(xRam000000011d724e48,CONCAT44(xStack_4,xStack_8),xRam000000011d724df0,0x44f,xVar8,
                      *(xunknown4 *)(param_3 + 8),xVar7,*param_4);
          }
          *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
          uVar2 = *(uint4 *)(param_3 + 8);
          uVar10 = *param_4;
        }
        if (param_1 == '\0') {
          xVar8 = xRam000000011d724dc0;
          xVar7 = xRam000000011d724dd0;
        }
        else {
          xVar8 = xRam000000011d724dc8;
          xVar7 = xRam000000011d724dd8;
        }
        xVar6 = 0x44f;
        xVar5 = xRam000000011d724e50;
      }
      func_0x00011ca37134(0,xRam000000011d724e10,xVar6,xVar5,xVar8,uVar2,xVar7,uVar10);
      return 3;
    }
    if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) && (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)
           ) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        xVar8 = xRam000000011d724dc0;
        if (param_1 != '\0') {
          xVar8 = xRam000000011d724dc8;
        }
        (*pcVar4)(xRam000000011d724e38,xStack_8,xRam000000011d724df0,1099,xVar8,*(xunknown4 *)(param_3 + 0xc),param_6)
        ;
      }
      *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
      uVar9 = *(uint4 *)(param_3 + 0xc);
    }
    xVar8 = xRam000000011d724dc0;
    if (param_1 != '\0') {
      xVar8 = xRam000000011d724dc8;
    }
    xVar5 = 1099;
    xVar7 = xRam000000011d724e40;
    uVar2 = param_6;
  }
  else {
    if ((*(uint2 *)*pxRam000000011d724de0 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d724de8 >> 1 & 1) != 0) && (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0))
         && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0))))
      {
        xVar8 = xRam000000011d724dc0;
        if (param_1 != '\0') {
          xVar8 = xRam000000011d724dc8;
        }
        (*pcVar4)(xRam000000011d724e28,xStack_8,xRam000000011d724df0,0x447,xVar8,*(xunknown4 *)(param_3 + 8),0x40);
      }
      *(int2 *)*pxRam000000011d724e00 = *(int2 *)*pxRam000000011d724e00 + 1;
      uVar2 = *(uint4 *)(param_3 + 8);
    }
    xVar8 = xRam000000011d724dc0;
    if (param_1 != '\0') {
      xVar8 = xRam000000011d724dc8;
    }
    xVar5 = 0x447;
    xVar7 = xRam000000011d724e30;
    uVar9 = uVar2;
    uVar2 = 0x40;
  }
code_r0x00011d724810:
  func_0x00011ca37134(0,xRam000000011d724e10,xVar5,xVar7,xVar8,uVar9,uVar2);
  return 3;
}
