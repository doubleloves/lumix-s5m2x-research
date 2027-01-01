
xunknown8 F_CEC550(char param_1,uint2 *param_2,xunknown4 *param_3,int4 *param_4,int4 *param_5,int4 *param_6,
                  int4 *param_7)

{
  xunknown8 *pxVar1;
  int4 iVar2;
  code *pcVar3;
  xunknown8 xVar4;
  xunknown8 xVar5;
  xunknown8 xVar6;
  int4 iVar7;
  xunknown8 xStack_8;
  
  if (*param_5 == 0) {
    if (*param_4 == 0) {
      *param_2 = 1;
      return 0;
    }
    *param_2 = 2;
  }
  else {
    *param_2 = 3;
  }
  *param_3 = 0x40;
  pxVar1 = pxRam000000011d722820;
  iVar2 = *param_4;
  iVar7 = *param_6;
  if (iVar2 != iVar7) {
    if ((*(uint2 *)*pxRam000000011d722820 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d722828 >> 1 & 1) != 0) && (iVar2 = func_0x00011da31800(&xStack_8), iVar2 == 0)
           ) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
        if (param_1 == '\0') {
          xVar5 = xRam000000011d722800;
          xVar6 = xRam000000011d722808;
        }
        else {
          xVar5 = xRam000000011d722810;
          xVar6 = xRam000000011d722818;
        }
        (*pcVar3)(xRam000000011d722838,xStack_8,xRam000000011d722830,0x420,xVar5,*param_4,xVar6,*param_6);
      }
      *(int2 *)*pxRam000000011d722840 = *(int2 *)*pxRam000000011d722840 + 1;
      iVar2 = *param_4;
      iVar7 = *param_6;
    }
    if (param_1 == '\0') {
      xVar5 = xRam000000011d722800;
      xVar6 = xRam000000011d722808;
    }
    else {
      xVar5 = xRam000000011d722810;
      xVar6 = xRam000000011d722818;
    }
    xVar4 = 0x420;
code_r0x00011d7226ac:
    func_0x00011ca37134(0,xRam000000011d722850,xVar4,xRam000000011d722848,xVar5,iVar2,xVar6,iVar7);
    return 3;
  }
  if (2 < *param_2) {
    iVar2 = *param_5;
    iVar7 = *param_7;
    if (iVar2 != iVar7) {
      if ((*(uint2 *)*pxRam000000011d722820 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d722828 >> 1 & 1) != 0) &&
            (iVar2 = func_0x00011da31800(&xStack_8), iVar2 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)))) {
          if (param_1 == '\0') {
            xVar5 = xRam000000011d722800;
            xVar6 = xRam000000011d722808;
          }
          else {
            xVar5 = xRam000000011d722810;
            xVar6 = xRam000000011d722818;
          }
          (*pcVar3)(xRam000000011d722838,xStack_8,xRam000000011d722830,0x425,xVar5,*param_5,xVar6,*param_7);
        }
        *(int2 *)*pxRam000000011d722840 = *(int2 *)*pxRam000000011d722840 + 1;
        iVar2 = *param_5;
        iVar7 = *param_7;
      }
      if (param_1 == '\0') {
        xVar5 = xRam000000011d722800;
        xVar6 = xRam000000011d722808;
      }
      else {
        xVar5 = xRam000000011d722810;
        xVar6 = xRam000000011d722818;
      }
      xVar4 = 0x425;
      goto code_r0x00011d7226ac;
    }
  }
  return 0;
}
