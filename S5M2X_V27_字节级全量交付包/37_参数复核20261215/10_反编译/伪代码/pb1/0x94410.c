
xunknown8 F_94410(int8 param_1,xunknown4 *param_2,char param_3)

{
  int8 iVar1;
  int8 iVar2;
  xunknown8 *pxVar3;
  uint4 uVar4;
  int4 iVar5;
  xunknown8 xVar6;
  xunknown8 xVar7;
  xunknown8 xVar8;
  uint4 uStack_1c;
  xunknown8 xStack_18;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  
  if (param_3 == '\0') {
    if (*(int4 *)(param_1 + 0x1d5fc) == 1) {
      func_0x00011edb61dc(&xStack_10,0,8);
      xVar6 = func_0x00011ee49a90(param_1);
      if ((int4)xVar6 == 0) {
        iVar5 = func_0x00011fc50f90(&xStack_18,&uStack_1c,&xStack_10);
        xVar6 = func_0x00011ee022d0();
        if (iVar5 == 0) {
          *(xunknown8 *)(param_1 + 0x1bb78) = xStack_18;
          *(xunknown8 *)(param_1 + 0xc0) = xStack_18;
          *(uint4 *)(param_1 + 0x1bb80) = uStack_1c;
          *(xunknown4 *)(param_1 + 0x1bba8) = 0;
          *(uint8 *)(param_1 + 0x1bbb0) = (uint8)uStack_1c;
          *(uint4 *)(param_1 + 0x1bbb8) = uStack_1c;
          *(xunknown4 *)(param_1 + 0x1bbbc) = 0;
          *(xunknown4 *)(param_1 + 0x1bbfc) = 0;
          *param_2 = xStack_10;
          param_2[1] = xStack_c;
        }
      }
    }
    else {
      iVar1 = param_1 + 0x1ba30;
      iVar2 = param_1 + 0x1ba58;
      iVar5 = func_0x00011d3123f0();
      if ((iVar5 != 0) || (iVar5 = func_0x00011ee118b0(), iVar5 != 0)) {
        xVar7 = func_0x00011ee4a3d0();
        func_0x00011edb61dc(&xStack_10,0,0x10);
        xVar6 = xRam000000011ee4a698;
        pxVar3 = pxRam000000011ee4a690;
        *pxRam000000011ee4a690 = 0;
        pxVar3[1] = xVar6;
        func_0x00011f860e40(*(xunknown8 *)(param_1 + 0x18),0,iVar1,iVar2);
        func_0x00011f8615a0(*(xunknown8 *)(param_1 + 0x18),&xStack_10);
        xVar6 = func_0x00011ee11c50(*(xunknown8 *)(param_1 + 0x18),&xStack_10,iVar1,iVar2,param_1 + 0x1bb68,
                                    param_1 + 0x1bba8,param_1 + 0x1bc00,param_1 + 0x1d160,pxVar3,1,xVar7);
        return xVar6;
      }
      xVar6 = func_0x00011ee27920(*(xunknown8 *)(param_1 + 0x18),iVar1,iVar2,param_1 + 0x1bb68,param_1 + 0x1bba8,
                                  param_1 + 0x1bc00,1,0);
    }
  }
  else {
    xVar6 = F_8A670();
    xVar8 = *(xunknown8 *)(param_1 + 0x1bb78);
    uVar4 = F_8A690();
    xVar7 = func_0x00011d1feb10(xVar8,1);
    func_0x00011edb626c(xVar7,xVar6,(uint8)uVar4);
    *(xunknown4 *)(param_1 + 0x1bba8) = 0;
    *(uint8 *)(param_1 + 0x1bbb0) = (uint8)uVar4;
    *(uint4 *)(param_1 + 0x1bbb8) = uVar4;
    *(xunknown4 *)(param_1 + 0x1bbbc) = 0;
    *(xunknown4 *)(param_1 + 0x1bbfc) = 0;
    *(xunknown8 *)(param_1 + 0x1bc08) = 0xffffffffffffffff;
    uStack_1c = 1;
    xStack_18 = 0;
    xVar6 = func_0x00011d1feb10(xVar8);
    iVar5 = func_0x00011d18e390(xVar6,&xStack_10,&xStack_18,&uStack_1c);
    if (iVar5 == 0) {
      *param_2 = xStack_10;
      param_2[1] = xStack_c;
    }
    xVar6 = 0;
  }
  return xVar6;
}
